/* net.h - the game's network interface, netcode.c (F:\WLIBS\net.h: name and place from netcode.c's include
   list; NetGameData from its type table; the rest ours). */
#ifndef NET_H
#define NET_H

typedef struct {
    char name[10];
    char open;
} NetGameData;

#endif
