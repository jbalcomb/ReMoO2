/* netapi.h - the IPX network API of net.c (F:\WLIBS\netapi.h: name and place from the include lists; structs
   from the type tables of net.c / comcore.c; the rest ours). It opens apitypes.h first (comcore.c's include list
   has netapi.h before apitypes.h). */
#ifndef NETAPI_H
#define NETAPI_H
#include "apitypes.h"

typedef struct {
    uchar stationId;
    uchar open;
    uchar gameId[10];
    int network;
    int network_node1;
    short network_node2;
} NetStationDesc;

typedef struct {
    int stationCount;
    NetStationDesc *stationTablePtr;
} NetInqRequest;

typedef struct {
    int messageDestination;
    char *messageDataBuffer;
    int messageDataCount;
    int messagePriority;
} NetSendRequest;

typedef struct {
    int messageOriginator;
    char *messageDataBuffer;
    int messageDataCount;
    int messageCount;
} NetPollRequest;

typedef struct {
    int stationId;
    char gameId[10];
    int maxMessageSize;
} NetOpenRequest;

#endif
