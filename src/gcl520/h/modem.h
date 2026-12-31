/* modem.h - stand-in for Greenleaf CommLib 5.20 modem.h (ours: the Hayes-modem routines the modem modules call,
   argument lists from the calls' code). */
#ifndef _MODEM_DOT_H
#define _MODEM_DOT_H
int HMSendString(PORT *port, char *string);
int HMWaitForOK(long milliseconds, char *response);
int HMSetDialingMethod(PORT *port, int method);
int HMDial(PORT *port, char *number);
int HMInputLine(PORT *port, long milliseconds, char *buffer, int length);
#endif
