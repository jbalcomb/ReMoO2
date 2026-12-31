/* transprt.h - the large-message transport layer of transprt.c (F:\WLIBS\transprt.h: name and place from the
   include lists of transprt.c / comcore.c; prototypes from transprt.c's debug info; the rest ours). The three
   ushort externs come first: transprt.c's debug list has them in its earliest symbol-handle buffer (typedefs
   take no handles). */
#ifndef TRANSPRT_H
#define TRANSPRT_H

#include "apitypes.h"

extern ushort tpMessageLength;
extern ushort tpCurrentUserType;
extern ushort tpReceptionBufferSize;

extern void (*userRecFunc)(ushort, ushort, ushort, uchar *);
extern char tpSendBuffer[350];

int InitTransportLayer(ushort receptionBufferSize);
void UninitTransportLayer();
void UpdateTransportLayer();
void ReceiveLargeUserMessage(ushort messageType, ushort dataSize, char *data);
int SendLargeUserMessage(unsigned short userType, char *messageData, ushort messageLength, ushort whoTo);

#endif
