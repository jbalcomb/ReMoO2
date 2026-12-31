#include "..\transprt.h"
#include "..\apitypes.h"
#include "..\netapi.h"
#include "..\core.h"
#include <malloc.h>
#include <stdio.h>
#include <stdarg.h>

/* F:\WLIBS\net\transprt.c - the transport layer for messages larger than one PDU: a message is cut into
   numbered packets of 338 bytes (350 - the 12-byte LargeMessageHeader), sent in bursts and re-sent until every
   receiver has acknowledged each packet (ack messages carry the receiver's packet list); the receiver collects
   the packets, acks every fifth and the complete message, and hands it to userRecFunc. Names Simtex's (debug
   info); layout ours. */

void OutputDebugString(const uchar *fmt, ...);
extern uchar inCommsInit;
extern char globalGameID[20];

typedef struct {
    unsigned long messageNum;
    unsigned short totalBytes;
    unsigned char packetNum;
    unsigned char totalPackets;
    unsigned char sourceID;
    unsigned short userType;
    unsigned char burst;
} LargeMessageHeader;

#define PACKET_DATA_SIZE (350 - sizeof(LargeMessageHeader))    /* ours: 338 bytes of message per packet */

void ResetSending();
void ResetReceiving();
void SendPacket(int num, int id, unsigned short userType);
int PacketAcked(int packet);
int UserIsValid(int id);
void SendPacketBurst(int numPackets);
void SendAck(uchar id, ulong messageNum, int messageDone);
int NumUsers();
int AllAcknowledged();

/* ours: the other net modules' globals, declared but unused here - with the second block below they place this
   module's globals in the original's symbol-handle buffers (debug list / _BSS order) */
extern NetStationDesc netStations[64]; extern NetOpenRequest openReq; extern NetSendRequest sendReq;
extern NetPollRequest pollReq; extern NetInqRequest inqReq; extern ushort recBufferLength;
extern ulong keepAliveTime, commsInitTime, checkAliveTime;

int tpInitialized = 0; char *tpReceptionBuffer = NULL; ushort tpReceptionBufferSize = 0;
char *tpMessageData = NULL; ushort tpMessageLength = 0; int tpDestID = 0; int tpPacketsSent = 0;
ulong tpMessageStamp = 1; int tpSending = 0; int tpRecNum = 0; int tpRecSrc = 0; int tpLastSendSuccessful = 0;
ushort tpCurrentUserType = 0;
int tpTotalPackets = 0; ulong tpTimerValue = 0; ulong tpBlockReceiving = 0; ulong tpNumRecdPackets = 0;
int tpSendPosition = 0; int tpSendImmediateBurst = 1; int tpAckClockValue = 0; int tpSendClock = 0;
char *tpFullSendBuffer = NULL; int tpBurstNum = 0; int tpRecBurst = 0; int tpNumReceivers = 0;
int num_net_players = 0;

extern uchar *userReceiveBuffer, *pollBuffer, *sendBuffer; extern uint cBuffLength;
extern DosStationDesc *HostDescPtr; extern int mynetwork, mynetwork_node1; extern short mynetwork_node2;
extern char MultiPlayerStatus; extern ulong sendTimer; extern int connection_type, netInitialized;

void (*userRecFunc)(ushort, ushort, ushort, uchar *);
char tpSendBuffer[350];
char tpAckBuffer[512];
char tpPacketsReceived[256];
char tpSentPackets[256][16];
ulong tpOldMessages[128];
char tpAckFlags[128];
char tpReceivers[128];





int InitTransportLayer(ushort receptionBufferSize)
{
    if (receptionBufferSize == 0)
        return 0;

    tpReceptionBuffer = malloc(receptionBufferSize);
    tpFullSendBuffer = malloc(receptionBufferSize);

    if (tpReceptionBuffer == NULL)
        return 0;

    tpReceptionBufferSize = receptionBufferSize;
    tpInitialized = 1;
    memset(tpOldMessages, 0, sizeof(tpOldMessages));
    ResetSending();
    ResetReceiving();

    return 1;
}


void UninitTransportLayer()
{
    if (tpReceptionBuffer != NULL)
        free(tpReceptionBuffer);

    if (tpFullSendBuffer != NULL)
        free(tpFullSendBuffer);

    tpReceptionBufferSize = 0;
    tpInitialized = 0;
}


int PacketAcked(int packet)
{
    int retval = 1;

    DosStationDesc *st = stations.stationTable;

    while (st != NULL) {

        if (st->stationdesc.stationId != thisHost && strcmp(st->stationdesc.gameId, globalGameID) == 0)
            retval = retval && tpSentPackets[packet][st->stationdesc.stationId];

        st = st->next;
    }

    return retval;
}


int UserIsValid(int id)
{
    int i;
    int found;
    DosStationDesc *st = stations.stationTable;

    if (id == 0x7fff) {

        for (i = 0; i < tpNumReceivers; i++) {

            found = 0;
            while (st != NULL) {

                if (tpReceivers[i] == st->stationdesc.stationId) {

                    found = 1;
                    break;
                }

                st = st->next;
            }

            if (!found)
                return 0;
        }

        return 1;

    } else if (id == 0x7ffe) {

        for (i = 0; i < tpNumReceivers; i++) {

            found = 0;
            while (st != NULL) {

                if (strcmp(st->stationdesc.gameId, globalGameID) == 0 && tpReceivers[i] == st->stationdesc.stationId) {

                    found = 1;
                    break;
                }

                st = st->next;
            }

            if (!found)
                return 0;
        }

        return 1;
    }

    while (st != NULL) {

        if (strcmp(st->stationdesc.gameId, globalGameID) == 0 && st->stationdesc.stationId == id)
            return 1;

        st = st->next;
    }

    return 0;
}


void SendPacketBurst(int numPackets)
{
    int i = 0;
    int first = tpSendPosition;
    int canSend;


    if (clock() < tpSendClock) {




        tpSendImmediateBurst = 1;
        return;
    }

    tpSendClock = clock() + 2;


    if (!UserIsValid(tpDestID)) {

        ResetSending();
        Exit_With_Message("Unable to send.");
        tpLastSendSuccessful = 0;
        return;
    }






    do {
        if (!PacketAcked(tpSendPosition)) {

            SendPacket(tpSendPosition, tpDestID, tpCurrentUserType);
            i++;
        }

        if (tpSendPosition == tpTotalPackets - 1)
            tpSendPosition = 0;
        else
            ++tpSendPosition;

        if (tpSendPosition == first && i == 0)
            break;

    } while (i < numPackets);

    if (i == 0)
        SendPacket(0, tpDestID, tpCurrentUserType);
}


void UpdateTransportLayer()
{
    if (tpSending && tpSendImmediateBurst) {

        tpSendImmediateBurst = 0;
        SendPacketBurst(10);
        tpTimerValue = clock() + 40;

    } else if (clock() > tpTimerValue) {

        if (tpSending)





            SendPacketBurst(5);


        tpTimerValue = clock() + 40;
    }
}


void ResetSending()
{
    tpMessageData = NULL;
    tpMessageLength = 0;
    tpDestID = 0;
    tpPacketsSent = 0;
    tpSending = 0;
    tpTotalPackets = 0;
    tpSendPosition = 0;
    memset(tpAckFlags, 0, sizeof(tpAckFlags));
    memset(tpSentPackets, 0, sizeof(tpSentPackets));
    ++tpMessageStamp;
    tpSendClock = 0;
    tpBurstNum = 0;
    tpSendImmediateBurst = 1;




}


void ResetReceiving()
{
    tpRecNum = 0;
    tpRecSrc = 0;
    tpNumRecdPackets = 0;
    tpAckClockValue = 0;
    tpRecBurst = 0;

    memset(tpPacketsReceived, 0, sizeof(tpPacketsReceived));




}


void SendAck(uchar id, ulong messageNum, int messageDone)
{
    LargeMessageHeader *lmh = (LargeMessageHeader *)tpAckBuffer;


    if (messageDone) {

        if (clock() < tpAckClockValue)
            return;






        tpAckClockValue = clock() + 2;
    }


    lmh->sourceID = thisHost;
    lmh->messageNum = messageNum;
    lmh->burst = messageDone ? 0xff : tpRecBurst;

    memcpy(tpAckBuffer + sizeof(LargeMessageHeader), tpPacketsReceived, sizeof(tpPacketsReceived));






    ComSendUserMessage(tpAckBuffer, 260, id, 1983, 1, 0);
}


int NumUsers()
{
    int i = 0;
    DosStationDesc *st = stations.stationTable;

    while (st != NULL) {

        if (strcmp(st->stationdesc.gameId, globalGameID) == 0)
            i++;
        st = st->next;
    }

    return i;
}


int AllAcknowledged()
{
    DosStationDesc *st = stations.stationTable;
    int allAcked = 1;

    if (tpDestID == 0x7fff) {

        while (st != NULL) {

            if (st->stationdesc.stationId != thisHost)
                allAcked = allAcked && tpAckFlags[st->stationdesc.stationId];

            st = st->next;
        }
        return allAcked;

    } else if (tpDestID == 0x7ffe) {

        while (st != NULL) {

            if (strcmp(st->stationdesc.gameId, globalGameID) == 0)

                if (st->stationdesc.stationId != thisHost)
                    allAcked = allAcked && tpAckFlags[st->stationdesc.stationId];


            st = st->next;
        }
        return allAcked;
    }
    if (tpAckFlags[tpDestID])
        return 1;

    return 0;
}


void ReceiveLargeUserMessage(ushort messageType, ushort dataSize, char *data)
{
    int i, j;
    int messageReceived;
    char *ackList;


    DosStationDesc *st = stations.stationTable;
    LargeMessageHeader *hdr = (LargeMessageHeader *)data;

    if (!tpInitialized || hdr->sourceID == thisHost || !(messageType == (ushort)1970 || messageType == (ushort)1983))

        return;

    if (messageType == (ushort)1983) {

        if (hdr->messageNum != tpMessageStamp)
            return;





        ackList = data + sizeof(LargeMessageHeader);

        for (i = 0; i < tpTotalPackets; i++)
            if (ackList[i] && tpSentPackets[i][hdr->sourceID] == 0)
                tpSentPackets[i][hdr->sourceID] = 1;

        if (hdr->burst == 0xff)
            tpAckFlags[hdr->sourceID] = 1;
        else if (hdr->burst == tpBurstNum) {





            ++tpBurstNum;

            tpSendImmediateBurst = 1;
        }

        if (AllAcknowledged()) {

            tpLastSendSuccessful = 1;





            ResetSending();
        }
        return;
    }

    if (tpBlockReceiving)
        return;

    if (hdr->messageNum < tpOldMessages[hdr->sourceID])
        return;





    if (hdr->messageNum == tpOldMessages[hdr->sourceID]) {




        SendAck(hdr->sourceID, hdr->messageNum, 1);
        return;
    }

    if (tpRecSrc == 0 && tpRecNum == 0) {

        ResetReceiving();
        tpRecSrc = hdr->sourceID;
        tpRecNum = hdr->messageNum;

    } else if (hdr->sourceID != tpRecSrc)
        return;





    else if (tpRecNum < hdr->messageNum) {

        ResetReceiving();
        tpRecSrc = hdr->sourceID;
        tpRecNum = hdr->messageNum;
    }

    if (tpPacketsReceived[hdr->packetNum] == 1)
        return;










    tpPacketsReceived[hdr->packetNum] = 1;
    ++tpNumRecdPackets;

    if (hdr->burst > tpRecBurst)
        tpRecBurst = hdr->burst;

    if (tpNumRecdPackets % 5 == 0)
        SendAck(hdr->sourceID, hdr->messageNum, 0);

    memcpy(tpReceptionBuffer + hdr->packetNum * PACKET_DATA_SIZE, data + sizeof(LargeMessageHeader), dataSize - sizeof(LargeMessageHeader));



    messageReceived = 1;
    for (i = 0; i < hdr->totalPackets; i++)
        messageReceived = messageReceived && tpPacketsReceived[i];

    if (messageReceived) {

        tpBlockReceiving = 1;
        SendAck(hdr->sourceID, hdr->messageNum, 1);



        userRecFunc(hdr->sourceID, hdr->userType, hdr->totalBytes, tpReceptionBuffer);
        ResetReceiving();
        tpOldMessages[hdr->sourceID] = hdr->messageNum;
        tpBlockReceiving = 0;
    }
}


void SendPacket(int num, int id, unsigned short userType)
{
    LargeMessageHeader *hdr = (LargeMessageHeader *)tpSendBuffer;
    int totalPackets = tpMessageLength / PACKET_DATA_SIZE + (tpMessageLength % PACKET_DATA_SIZE ? 1 : 0);
    int bytesToSend = PACKET_DATA_SIZE;

    if (num >= totalPackets || !tpSending)
        return;

    hdr->messageNum = tpMessageStamp;
    hdr->totalBytes = tpMessageLength;
    hdr->packetNum = num;
    hdr->totalPackets = totalPackets;
    hdr->sourceID = thisHost;
    hdr->userType = userType;
    hdr->burst = tpBurstNum;


    if (num == totalPackets - 1) {

        bytesToSend = tpMessageLength % PACKET_DATA_SIZE;

        if (bytesToSend == 0)
            bytesToSend = PACKET_DATA_SIZE;
    }

    memcpy(tpSendBuffer + sizeof(LargeMessageHeader), tpMessageData + num * PACKET_DATA_SIZE, bytesToSend);



    ComSendUserMessage(tpSendBuffer, bytesToSend + sizeof(LargeMessageHeader), id, 1970, 1, 0);




    delay(3);

}


int SendLargeUserMessage(unsigned short userType, char *messageData, ushort messageLength, ushort whoTo)
{
    int i = 0;
    DosStationDesc *st = stations.stationTable;

    if (!tpInitialized || messageLength > tpReceptionBufferSize || tpSending || messageLength > 0x8000)

        return -204;

    if (whoTo == thisHost || NumUsers() == 1) {

        tpLastSendSuccessful = 1;
        return 1;
    }

    ++tpMessageStamp;

    memcpy(tpFullSendBuffer, messageData, messageLength);

    tpMessageData = tpFullSendBuffer;
    tpMessageLength = messageLength;
    tpDestID = whoTo;
    tpSending = 1;
    tpCurrentUserType = userType;
    tpTotalPackets = messageLength / PACKET_DATA_SIZE + (messageLength % PACKET_DATA_SIZE ? 1 : 0);
    tpSendImmediateBurst = 1;


    if (whoTo == 0x7fff) {

        while (st != NULL) {

            tpReceivers[i] = st->stationdesc.stationId;
            i++;
            st = st->next;
        }

        tpNumReceivers = i;

    } else if (whoTo == 0x7ffe) {

        while (st != NULL) {

            if (strcmp(st->stationdesc.gameId, globalGameID) == 0) {

                tpReceivers[i] = st->stationdesc.stationId;
                i++;
            }
            st = st->next;
        }

        tpNumReceivers = i;
    }








    UpdateTransportLayer();

    return 1;
}


void OutputDebugString(const uchar *fmt, ...)
{
    static FILE *trace_file = NULL;
    char buf[500];
    va_list argptr;


    va_start(argptr, fmt);


    if (trace_file == NULL)
        trace_file = fopen("lownet.log", "wt");

    vsprintf(buf, fmt, argptr);

    if (fprintf(trace_file, "%s", buf) == -1)
        Exit_With_Message("\nLOWNET.LOG error\n");

    fclose(trace_file);
    trace_file = fopen("lownet.log", "at");

    va_end(argptr);
}
