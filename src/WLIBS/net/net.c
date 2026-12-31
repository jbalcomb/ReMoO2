#include <sys\types.h>
#include "apitypes.h"
#include "netapi.h"
#include "core.h"
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
#include <dos.h>
#include <malloc.h>
#include <conio.h>
#include <io.h>
#include <sys\stat.h>
#define time_t unsigned long     /* ours: no qualified time_t type record (OQ10) */
#include <time.h>
/* F:\WLIBS\net\net.c - the IPX network API over Novell's real-mode packet kernel RKERNEL.COM (loaded into DOS
   memory through DPMI and driven through the assembler kernel interface: KernelVector + CallKernel): NetOpen /
   NetSend / NetPoll / NetEnd, the station table (stations: a list sorted by station id), and EnterNet, which
   listens for keep-alives and claims the first free station id by broadcasting "assert station" PDUs.
   Compiled from F:\WLIBS as net\net.c (assert's __FILE__). Names Simtex's (debug info); layout ours. */

#define NET_MAXIMUM_STATIONS 64

void OutputDebugString(const uchar *fmt, ...);

extern int KernelVector, PacketSize, DestNet, DestNde1;
extern short DestNde2, realModeSegment, realModeSelector;
extern char *FirstPara, *kernelfilename;
extern long fileSize;
int CallKernel(void);
void LoadTxStart(void);
void LoadRxStart(void);
void XferPDU(void);
int NCheck(void);
int GetPDU(void);

extern union REGS inregs, outregs;
extern struct SREGS sregs;
extern char *io_buffer;
extern unsigned int io_buffer_seg;
extern char secondary_drive_path[];
extern char globalGameID[20];
extern int netGameOpen;
extern NetPollRequest pollReq;
extern NetSendRequest sendReq;
extern long commsInitTime;

struct s_regs_for_dpmi {
    long edi;
    long esi;
    long ebp;
    long reserver_for_system;
    long ebx;
    long edx;
    long ecx;
    long eax;
    short flags;
    short es;
    short ds;
    short fs;
    short gs;
    short ip;
    short cs;
    short sp;
    short ss;
};

int NetPoll(NetPollRequest *pollReq);
static int EnterNet(void);
static uint SendAssertStationPDU(int stationid);
void AddHostToDescStation(ushort stationID, long timeinit, ushort open, char *gameID, int network, int network_node1, short network_node2);
void AddThisHostToDescStation(ushort stationID, long timeinit, ushort groupID, char *gameID);
ushort GetTempStationID(ushort hostID);
void Get_Network_Address(int *network, int *node1, short *node2);
void Load_Kernel(char *filename);

ushort thisHost = 0;
short kernel_selector = 0;
short kernel_segment = 0;
DosStationDesc *HostDescPtr = NULL;
char MultiPlayerStatus = 0;
char kernelLoaded = 0;
int mynetwork = 0;
int mynetwork_node1 = 0;
short mynetwork_node2 = 0;

unsigned long sendTimer;
DosStationTable stations;
static uchar inCommsInit;
unsigned char compBuff[1024];
















static int StartNovellConnection(NetOpenRequest *openReq)
{
    char fullfilename[120];

    if (!kernelLoaded) {

        strcpy(fullfilename, "rkernel.com");
        if (!File_Exists("rkernel.com")) {

            strcpy(fullfilename, secondary_drive_path);
            strcat(fullfilename, "rkernel.com");

            if (!File_Exists(fullfilename))
                Exit_With_Message("\nRKERNEL.COM not found\n");
        }

        kernelfilename = fullfilename;

        Load_Kernel(fullfilename);


        KernelVector = 0;

        CallKernel();

        LoadTxStart();
        LoadRxStart();


        KernelVector = 1;
        CallKernel();
    }




    while (NetPoll(&pollReq) == 3);

    inCommsInit = 1;


    stations.numstations = 0;
    stations.stationTable = NULL;

    openReq->stationId = EnterNet();
    inCommsInit = 0;
    return 0;
}














int NetOpen(NetOpenRequest *openReq)
{
    switch (MultiPlayerStatus) {

        case 0:
            return 0;

        case 1:
            return StartNovellConnection(openReq);
    }

    return 0;
}




























int NetSend(NetSendRequest *sendReq)
{
    int ReturnValue;
    ulong timeNow;

    if (sendReq == NULL)

        return -2;


    PacketSize = sendReq->messageDataCount + 4;

    if (PacketSize > 500)


        return -2;


    timeNow = clock();

    if (MultiPlayerStatus == 1) {
        int i; DosStationDesc *st;
        i = 0;
        st = stations.stationTable;

        DestNet = 0;
        DestNde1 = -1;
        DestNde2 = -1;

        if (sendReq->messageDestination != 0x7fff && sendReq->messageDestination != 0x7ffe) {

            while (st != NULL) {

                if (strcmp(st->stationdesc.gameId, globalGameID) == 0) {

                    if (st->stationdesc.stationId == sendReq->messageDestination) {

                        DestNet = st->stationdesc.network;
                        DestNde1 = st->stationdesc.network_node1;
                        DestNde2 = st->stationdesc.network_node2;

                        break;
                    }

                    i++;
                }
                st = st->next;
            }
        }






        FirstPara = sendReq->messageDataBuffer;
        XferPDU();
        KernelVector = 2;
        ReturnValue = CallKernel(); }
    return 0;


}




















int NetPoll(NetPollRequest *pollReq)
{
    int ECB_Status = 2000;
    int gp = 1;
    int compSize;

    if (MultiPlayerStatus == 1)
        ECB_Status = NCheck();

    if (ECB_Status == 0) {

        if (MultiPlayerStatus == 1) {

            FirstPara = pollReq->messageDataBuffer;

            gp = GetPDU();

            if (gp == 0)
                return 0;



            pollReq->messageDataCount = PacketSize;

            return 3;
        }
    }


    return 0;
}






















int NetEnd()
{
    DosStationDesc *st = stations.stationTable;
    DosStationDesc *next = stations.stationTable;
    union REGS regs;

    if (kernelLoaded) {

        KernelVector = 3;
        CallKernel();
        kernelLoaded = 0;

        memset(&regs, 0, sizeof(regs));
        regs.x.eax = 0x101;
        regs.w.dx = realModeSelector;
        int386(0x31, &regs, &regs);

        if (regs.x.cflag)
            Exit_With_Message("Memory release error\n");
    }

    while (st != NULL) {

        next = st->next;
        free(st);
        st = next;
    }

    stations.stationTable = NULL;


    return 0;
}


static int EnterNet(void)
{
    long othertime;
    PDUHeaderType *pduhdr;
    PDUKeepAliveType *pdukeepalive;
    int status;
    int assertMsgCnt = 0;
    ushort stationrequest;
    ushort tempstationid;
    unsigned long wait;
    char *cptr;
    unsigned long lastTime = 0;
    unsigned long curTime;
    unsigned long startTime = clock();
    tempstationid = 0;




    wait = 0;
    lastTime = clock();

    while (clock() < startTime + 500) {

        status = NetPoll(&pollReq);

        if (status == 3) {

            pduhdr = (PDUHeaderType *)pollReq.messageDataBuffer;

            if (pduhdr->PDUType == 0x40) {

                pdukeepalive = (PDUKeepAliveType *)pollReq.messageDataBuffer;
                AddHostToDescStation(pduhdr->sourceHost, pdukeepalive->commInitTime, pdukeepalive->open, pduhdr->gameName,
                                     pduhdr->network, pduhdr->network_node1, pduhdr->network_node2);


                if (pdukeepalive->commInitTime == commsInitTime)
                    ++commsInitTime;
            }
        }
    }


    tempstationid = GetTempStationID(tempstationid);
    assert(tempstationid <= NET_MAXIMUM_STATIONS);



    curTime = lastTime = clock();

    while (assertMsgCnt < 5) {

        status = NetPoll(&pollReq);

        if (status == 3) {

            pduhdr = (PDUHeaderType *)pollReq.messageDataBuffer;

            if (pduhdr->PDUType == 0x40) {

                pdukeepalive = (PDUKeepAliveType *)pollReq.messageDataBuffer;
                AddHostToDescStation(pduhdr->sourceHost, pdukeepalive->commInitTime, 0, pduhdr->gameName,
                                     pduhdr->network, pduhdr->network_node1, pduhdr->network_node2);

                if (pduhdr->sourceHost == tempstationid) {

                    assertMsgCnt = 0;
                    tempstationid = GetTempStationID(tempstationid);
                    if (tempstationid > NET_MAXIMUM_STATIONS) {

                        assert(0);
                        exit(1);
                    }
                }

            } else if (pduhdr->PDUType == 0x43) {

                cptr = (char *)pduhdr;

                stationrequest = *(ushort *)(cptr + 32);

                if (stationrequest == tempstationid) {

                    cptr = (char *)pduhdr;
                    othertime = *(long *)(cptr + 28);
                    if (othertime != commsInitTime)

                        if (othertime < commsInitTime) {

                            assertMsgCnt = 0;
                            tempstationid = GetTempStationID(tempstationid);
                            if (tempstationid > NET_MAXIMUM_STATIONS) {

                                assert(0);
                                exit(1);
                            }
                        }
                }
            }
        }



        curTime = clock();
        wait = curTime - lastTime;
        if (wait > 50) {

            lastTime = curTime;
            wait = 0;
            assertMsgCnt++;
            SendAssertStationPDU(tempstationid);
        }
    }

    AddThisHostToDescStation(tempstationid, commsInitTime, 0, globalGameID);

    return tempstationid;
}








static uint SendAssertStationPDU(int stationid)
{
    char *dest;
    PDUHeaderType *pduptr;

    pduptr = (PDUHeaderType *)sendReq.messageDataBuffer;
    pduptr->PDUType = 0x43;
    pduptr->PDULength = 36;
    pduptr->sourceHost = 0xffff;

    sendReq.messageDestination = 0x7fff;
    sendReq.messageDataCount = pduptr->PDULength;
    sendReq.messagePriority = 0;

    dest = (char *)pduptr + sizeof(PDUHeaderType);

    memcpy(dest, &commsInitTime, 4);

    dest += 4;

    memcpy(dest, &stationid, 4);

    while (NetSend(&sendReq) == 5);

    return 0;
}


void AddHostToDescStation(ushort stationID, long timeinit, ushort open, char *gameID, int network, int network_node1, short network_node2)
{
    DosStationDesc *st, *temp, *t2;
    int done;
    st = stations.stationTable;






    if (stations.stationTable == NULL) {

        stations.stationTable = malloc(sizeof(DosStationDesc));

        if (stations.stationTable == NULL)
            exit(1);

        st = stations.stationTable;
        st->next = NULL;
        st->stationdesc.stationId = stationID;
        st->stationdesc.open = open;
        strcpy(st->stationdesc.gameId, gameID);
        st->stationdesc.network = network;
        st->stationdesc.network_node1 = network_node1;
        st->stationdesc.network_node2 = network_node2;
        st->stationinittime = timeinit;
        st->lastKeepAliveMsg = clock();
        stations.numstations = 1;

        return;
    }

    temp = st;
    while (temp != NULL) {

        if (temp->stationdesc.stationId == stationID) {

            temp->lastKeepAliveMsg = clock();
            return;
        }
        temp = temp->next;
    }


    if ((temp = malloc(sizeof(DosStationDesc))) == NULL)

        exit(1);

    temp->next = NULL;
    temp->stationdesc.stationId = stationID;
    temp->stationdesc.open = open;
    temp->stationdesc.network = network;
    temp->stationdesc.network_node1 = network_node1;
    temp->stationdesc.network_node2 = network_node2;
    strcpy(temp->stationdesc.gameId, gameID);
    temp->stationinittime = timeinit;
    temp->lastKeepAliveMsg = clock();

    stations.numstations++;



    if (temp->stationdesc.stationId < st->stationdesc.stationId) {

        temp->next = st;
        stations.stationTable = temp;
        return;
    }

    done = 0;

    while (!done) {

        if (st->next != NULL) {

            if (temp->stationdesc.stationId < st->next->stationdesc.stationId) {

                t2 = st->next;
                st->next = temp;
                temp->next = t2;
                done = 1;
            }

        } else {

            st->next = temp;
            done = 1;
        }
        st = st->next;
    }

}


void AddThisHostToDescStation(ushort stationID, long timeinit, ushort groupID, char *gameID)
{
    DosStationDesc *temp, *t2, *st;
    int done; int network, network_node1;
    short network_node2;
    st = stations.stationTable;





    temp = malloc(sizeof(DosStationDesc));

    if (temp == NULL)

        exit(1);


    Get_Network_Address(&network, &network_node1, &network_node2);
    mynetwork = network;
    mynetwork_node1 = network_node1;
    mynetwork_node2 = network_node2;


    HostDescPtr = temp;

    temp->next = NULL;
    temp->stationdesc.stationId = stationID;
    temp->stationdesc.open = netGameOpen;
    temp->stationdesc.network = network;
    temp->stationdesc.network_node1 = network_node1;
    temp->stationdesc.network_node2 = network_node2;

    strcpy(temp->stationdesc.gameId, gameID);
    temp->stationinittime = timeinit;

    stations.numstations++;



    if (st == NULL) {

        stations.stationTable = temp;
        return;
    }

    if (temp->stationdesc.stationId < st->stationdesc.stationId) {

        temp->next = st;
        stations.stationTable = temp;
        return;
    }

    done = 0;

    while (!done) {

        if (st->next != NULL) {

            if (temp->stationdesc.stationId < st->next->stationdesc.stationId) {

                t2 = st->next;
                st->next = temp;
                temp->next = t2;
                done = 1;
            }

        } else {

            st->next = temp;
            done = 1;
        }
        st = st->next;
    }
}


void RemoveHostFromDescStation(ushort stationID)
{
    DosStationDesc *pSt = stations.stationTable;
    DosStationDesc *pLastSt = NULL;

    while (pSt != NULL) {

        if (pSt->stationdesc.stationId == stationID) {

            if (pLastSt != NULL)
                pLastSt->next = pSt->next;
            else
                stations.stationTable = pSt->next;

            free(pSt);
            stations.numstations--;
            break;
        }

        pLastSt = pSt;
        pSt = pSt->next;
    }

}


ushort GetTempStationID(ushort hostID)
{
    int used;
    DosStationDesc *st;

    hostID++;

    while (hostID <= NET_MAXIMUM_STATIONS) {

        st = stations.stationTable;
        if (st == NULL) break;


        used = 0;
        while (st != NULL) {

            if (st->stationdesc.stationId == hostID)
                used = 1;

            st = st->next;
        }

        if (!used) break;


        hostID++;
    }

    return hostID;
}


void Get_Network_Address(int *network, int *node1, short *node2)
{
    struct s_regs_for_dpmi regs_for_dpmi;
    int *temp_int_ptr;
    short *temp_short_ptr;


    memset(&inregs, 0, sizeof(inregs));
    memset(&outregs, 0, sizeof(outregs));
    memset(&regs_for_dpmi, 0, sizeof(regs_for_dpmi));
    memset(io_buffer, 0, 100);

    regs_for_dpmi.eax = 0;
    regs_for_dpmi.ebx = 9;
    regs_for_dpmi.es = io_buffer_seg;
    regs_for_dpmi.esi = 0;

    inregs.w.ax = 0x300;
    inregs.h.bl = 0x7a;
    inregs.h.bh = 0;
    inregs.w.cx = 0;
    sregs.es = FP_SEG(&regs_for_dpmi);
    inregs.x.edi = FP_OFF(&regs_for_dpmi);

    int386x(0x31, &inregs, &outregs, &sregs);

    temp_int_ptr = (int *)io_buffer;
    temp_short_ptr = (short *)(temp_int_ptr + 2);

    *network = temp_int_ptr[0];
    *node1 = temp_int_ptr[1];
    *node2 = *temp_short_ptr;

    if (regs_for_dpmi.eax & 0xff)
        Exit_With_Message("Error: Getting Local Address");
}



void Load_Kernel(char *filename)
{
    FILE *f;
    int size;
    char *buffer;
    int i;
    short temp;
    union REGS inregs, outregs;


    f = fopen(filename, "rb");

    if (f == NULL)
        Exit_With_Message("Can't find rkernel.com\n");

    fseek(f, 0, SEEK_END);

    size = ftell(f);
    fileSize = size;

    fseek(f, 0, SEEK_SET);

    inregs.x.eax = 0x100;
    inregs.x.ebx = ((size + 256) >> 4) + 1;

    int386(0x31, &inregs, &outregs);

    if (outregs.x.cflag)
        Exit_With_Message("Error: DPMI int 0x31 function 0x100\n");

    buffer = (char *)(outregs.w.ax << 4);

    if (buffer == NULL) {

        OutputDebugString("NULL buffer\n");
        Exit_With_Message("NULL buffer\n");
    }

    temp = outregs.x.eax;
    realModeSegment = temp;

    temp = outregs.x.edx;
    realModeSelector = temp;

    memset(buffer, 0, 256);
    fread(buffer + 256, size, 1, f);

    fclose(f);

    kernelLoaded = 1;

}
