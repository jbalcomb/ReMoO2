/* core.h - the network core's station list and message (PDU) headers (F:\WLIBS\core.h: name and place from the
   include lists; structs from the type tables of net.c / comcore.c; the rest ours). It opens netapi.h
   (netcode.c's include list has core.h before netapi.h). */
#ifndef CORE_H
#define CORE_H
#include "netapi.h"

struct dosdesc {
    NetStationDesc stationdesc;
    ulong lastKeepAliveMsg;
    long stationinittime;
    struct dosdesc *next;
};
typedef struct dosdesc DosStationDesc;

struct dosstationtable {
    unsigned short numstations;
    DosStationDesc *stationTable;
};
typedef struct dosstationtable DosStationTable;

struct pduheader {
    ushort PDUType;
    ushort PDULength;
    ushort sourceHost;
    ushort destinationType;
    uchar gameName[10];
    int network;
    int network_node1;
    short network_node2;
};
typedef struct pduheader PDUHeaderType;

struct userpdu {
    PDUHeaderType hdr;
    ushort userEventType;
};
typedef struct userpdu PDUUserType;

struct keepalivepdu {
    PDUHeaderType hdr;
    ushort open;
    long commInitTime;
};
typedef struct keepalivepdu PDUKeepAliveType;

extern DosStationTable stations;
extern unsigned short thisHost;

#endif
