#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "..\netapi.h"
#include "..\apitypes.h"
#include "..\core.h"
#include "..\transprt.h"

/* F:\WLIBS\net\comcore.c - the communications core over the IPX API (net.c): ComInit opens the network and
   the transport layer, ComDoComms is the per-frame pump (keep-alive broadcasts, dropping silent stations,
   transport update, polling incoming PDUs), ComSendUserMessage sends a user message (large ones through the
   transport layer). Names Simtex's (debug info); layout ours. */

void OutputDebugString(const uchar *fmt, ...);

NetOpenRequest openReq;
ushort recBufferLength;

void GetMessages(void);
uchar HandleUserMessage(uchar *messageBuffer);
void SendKeepAlive();
void HandleKeepAlive(PDUKeepAliveType *pduptr);
void CheckKeepAlive();
DosStationDesc *hostInDescStation(ushort hostID);
void setHostLastKeepAlive(ushort hostID);

extern DosStationDesc *HostDescPtr;
extern int mynetwork, mynetwork_node1;
extern short mynetwork_node2;
extern char MultiPlayerStatus;
extern ulong sendTimer;
extern char globalGameID[20];
extern int netGameOpen;

void AddHostToDescStation(ushort stationID, long timeinit, ushort open, char *gameId, int network, int node1, short node2);
void AddThisHostToDescStation(ushort stationID, long timeinit, ushort groupID, char *gameId);
void RemoveHostFromDescStation(ushort stationID);
ushort GetTempStationID(ushort hostID);

void (*recFunc)(ushort, ushort, uchar *);
ulong keepAliveTime;
uchar *userReceiveBuffer;
uint cBuffLength;
uchar *pollBuffer;
ulong commsInitTime;
ulong checkAliveTime = 0;
uchar *sendBuffer;

NetInqRequest inqReq;
NetSendRequest sendReq;
NetPollRequest pollReq;
NetStationDesc netStations[64] = { { 0, 1, "         " } };











































short ComInit(ushort maxMessageLength, uchar *gameID, char mode, void (*receiveFunc)(ushort, ushort, ushort, uchar *))
{
    int status;






    if (!InitTransportLayer(32768))
        exit(1);

    if (receiveFunc != NULL) {

        recFunc = ReceiveLargeUserMessage;
        userRecFunc = receiveFunc;

    } else
        return -203;

    recBufferLength = maxMessageLength + 10;

    userReceiveBuffer = malloc(recBufferLength);
    if (userReceiveBuffer == NULL)
        return -202;

    sendBuffer = malloc(recBufferLength);
    if (sendBuffer == NULL)
        return -202;

    sendReq.messageDataBuffer = sendBuffer;
    sendReq.messagePriority = 0;

    pollBuffer = malloc(recBufferLength);
    if (pollBuffer == NULL)
        return -202;

    pollReq.messageDataBuffer = pollBuffer;

    commsInitTime = time(NULL);

    MultiPlayerStatus = mode;

    sendTimer = 0;

    strcpy(openReq.gameId, gameID);
    openReq.maxMessageSize = maxMessageLength;

    if (NetOpen(&openReq) != 0) {

        NetEnd();
        return -201;
    }

    thisHost = openReq.stationId;

    keepAliveTime = 0;
    checkAliveTime = keepAliveTime;
    SendKeepAlive();

    return 1;
}


void ComEnd(void)
{
    recFunc = NULL;
    recBufferLength = 0;

    free(sendBuffer);
    sendBuffer = NULL;
    sendReq.messageDataBuffer = NULL;

    free(pollBuffer);
    pollBuffer = NULL;
    pollReq.messageDataBuffer = NULL;

    free(userReceiveBuffer);
    userReceiveBuffer = NULL;

    commsInitTime = 0;

    NetEnd();
    openReq.gameId[0] = 0;
    openReq.maxMessageSize = 0;

    UninitTransportLayer();

    thisHost = 0;
}


short ComDoComms(void)
{
    SendKeepAlive();

    CheckKeepAlive();

    UpdateTransportLayer();

    GetMessages();

    return 1;
}




































short ComSendUserMessage(uchar *messageData, ushort messageLength, ushort whoTo, ushort userMessageNum, uchar messagePriority, ushort userType)
{
    PDUUserType pdu;
    char *source;
    char *dest;
    ushort dx;
    int netStatus;






    if (userMessageNum < 100)
        return -205;

    if (messageLength > 350 || messagePriority == 2)
        return SendLargeUserMessage(userType, messageData, messageLength, whoTo);

    pdu.hdr.PDUType = 99;
    pdu.hdr.PDULength = messageLength;
    pdu.hdr.sourceHost = thisHost;
    pdu.hdr.destinationType = whoTo;
    pdu.userEventType = userMessageNum;
    memcpy(pdu.hdr.gameName, globalGameID, 10);

    sendReq.messageDestination = whoTo;
    sendReq.messagePriority = 0;
    dest = sendReq.messageDataBuffer;

    dx = 0;
    source = (char *)&pdu;

    memcpy(dest + dx, source, sizeof(PDUUserType));
    dx += sizeof(PDUUserType);

    if (dx % 4) dx += 4 - dx % 4;

    source = (char *)messageData;

    memcpy(dest + dx, source, messageLength);
    dx += messageLength;

    sendReq.messageDataCount = dx;

    while ((netStatus = NetSend(&sendReq)) == 5);

    if (netStatus == 1)
        exit(1);

    return 1;
}


void GetMessages(void)
{
    PDUHeaderType *pduhdr;
    ushort loopcount = 40;
    int count = -1;
    int start = clock();

    while (loopcount--) {

        if (NetPoll(&pollReq) != 3) break;


        if (count == -1)


            count = 0;


        count++;

        pduhdr = (PDUHeaderType *)pollReq.messageDataBuffer;

        switch (pduhdr->PDUType) {

            case 0x40:
                HandleKeepAlive((PDUKeepAliveType *)pduhdr);

                break;

            case 0x42:
                SendKeepAlive();

                break;

            default:
                if (pduhdr->sourceHost == thisHost) {


                    count--;

                    break;
                }
                setHostLastKeepAlive(pduhdr->sourceHost);

                if (pduhdr->destinationType != 0x7fff && strcmp(pduhdr->gameName, globalGameID) != 0)
                    break;

                if (pduhdr->PDUType == 99)


                    HandleUserMessage((uchar *)pduhdr);
        }



    }



}









uchar HandleUserMessage(uchar *messageBuffer)
{
    uchar *source;
    ushort sx;
    PDUUserType *pdu = (PDUUserType *)messageBuffer;

    if (pdu->hdr.sourceHost == thisHost)
        return 1;

    if (pdu->hdr.destinationType != 0x7fff && pdu->hdr.destinationType != 0x7ffe && pdu->hdr.destinationType != thisHost)


        return 1;

    source = messageBuffer;
    sx = sizeof(PDUUserType);
    if (sx % 4) sx += 4 - sx % 4;

    memcpy(userReceiveBuffer, source + sx, pdu->hdr.PDULength);

    if (recFunc != NULL)
        recFunc(pdu->userEventType, pdu->hdr.PDULength, userReceiveBuffer);

    return 0;
}


void ComReleaseComms(void)
{
    free(sendBuffer);
    free(pollBuffer);
    free(userReceiveBuffer);

    NetEnd();
}


void SendKeepAlive()
{
    int netstatus;
    PDUKeepAliveType *pduptr;

    if (clock() >= keepAliveTime) {


        keepAliveTime = clock() + 100;


        pduptr = (PDUKeepAliveType *)sendReq.messageDataBuffer;
        memcpy(pduptr->hdr.gameName, globalGameID, 10);
        pduptr->hdr.sourceHost = HostDescPtr->stationdesc.stationId;
        pduptr->open = netGameOpen;
        pduptr->hdr.network = mynetwork;
        pduptr->hdr.network_node1 = mynetwork_node1;
        pduptr->hdr.network_node2 = mynetwork_node2;

        pduptr->hdr.PDUType = 0x40;
        pduptr->commInitTime = commsInitTime;
        pduptr->hdr.PDULength = sizeof(PDUKeepAliveType);
        pduptr->hdr.destinationType = 0x7fff;

        sendReq.messageDestination = 0x7fff;
        sendReq.messageDataCount = pduptr->hdr.PDULength;
        sendReq.messagePriority = 0;
        while ((netstatus = NetSend(&sendReq)) == 5);

        if (netstatus == 1)
            exit(1); }
}


void HandleKeepAlive(PDUKeepAliveType *pduptr)
{
    DosStationDesc *st;

    if (pduptr->hdr.sourceHost != thisHost) {

        st = hostInDescStation(pduptr->hdr.sourceHost);

        if (st == NULL) {

            AddHostToDescStation(pduptr->hdr.sourceHost, pduptr->commInitTime, pduptr->open, pduptr->hdr.gameName,
                                 pduptr->hdr.network, pduptr->hdr.network_node1, pduptr->hdr.network_node2);

        } else {

            st->lastKeepAliveMsg = clock();
            strcpy(st->stationdesc.gameId, pduptr->hdr.gameName);
            st->stationdesc.open = pduptr->open;

            if (pduptr->open >= netGameOpen && strcmp(globalGameID, pduptr->hdr.gameName) == 0)
                netGameOpen = pduptr->open;
        }

    } else if (pduptr->commInitTime < commsInitTime) {

        HostDescPtr->stationinittime = pduptr->commInitTime;
        HostDescPtr->lastKeepAliveMsg = clock();
        thisHost = GetTempStationID(thisHost);
        AddThisHostToDescStation(thisHost, commsInitTime, 0, globalGameID);
    }
}


void CheckKeepAlive()
{
    DosStationDesc *st = stations.stationTable;

    if (clock() > checkAliveTime + 3000) {

        checkAliveTime = clock();

        while (st != NULL) {

            if (st->stationdesc.stationId != thisHost) {

                if (clock() - st->lastKeepAliveMsg > 6000)
                    RemoveHostFromDescStation(st->stationdesc.stationId);
            }

            st = st->next;
        }
    }
}


void SendPDU(char *buffer, ushort PDUType, ushort compression, ushort size, int destination, int priority)
{
    PDUHeaderType *pduptr;
    pduptr = (PDUHeaderType *)buffer;

    pduptr->PDUType = PDUType;
    pduptr->sourceHost = thisHost;
    pduptr->PDULength = size;
    pduptr->destinationType = destination;
    memcpy(pduptr->gameName, globalGameID, 10);

    sendReq.messageDestination = destination;
    sendReq.messageDataCount = size;
    sendReq.messagePriority = priority;

    while (NetSend(&sendReq) == 5);
}


DosStationDesc *hostInDescStation(ushort hostID)
{
    DosStationDesc *st = stations.stationTable;

    while (st != NULL) {

        if (st->stationdesc.stationId == hostID)
            return st;

        st = st->next;
    }

    return NULL;
}


void setHostLastKeepAlive(ushort hostID)
{
    DosStationDesc *st = stations.stationTable;

    while (st != NULL) {

        if (st->stationdesc.stationId == hostID) {

            st->lastKeepAliveMsg = clock();
            break;
        }

        st = st->next;
    }
}
