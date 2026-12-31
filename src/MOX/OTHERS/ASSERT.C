/* ASSERT.C - the game's assert handler: message on screen, then a key decides (Master of Orion II 1.31,
   D:\MOX\OTHERS\ASSERT.C). Reconstructed from ORION2.EXE; function names are Simtex's (debug info), the engine
   prototypes are Simtex's (fonts.c, exit.c, capture.c, key.c); __assertha takes the arguments of Watcom's
   __assert(int, char *, char *, int); parameter / local names and the Debug_Break pragma name are ours. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void PSTRS(long x, long y, unsigned char *s);
void Exit_With_Message(char *msg);
void Exit_With_Size(void);
void Screen_Flic_Capture(void);
int getch(void);

extern char global_var;                 /* 'u' while the assert message waits for a key */

void Debug_Break(void);
#pragma aux Debug_Break = 0xcc;         /* int 3 */

char hgetch(void);

void __assertha(int value, char *expr, char *file, int line)
{
    char blank[64];
    char num[8];
    short i;
    static char msg[200];               /* no symbol in the debug info: a function-local static */

    for (i = 0; i < 64; i++) {
        blank[i] = ' ';
    }
    blank[63] = 0;
    PSTRS(0, 0, blank);
    itoa(line, num, 10);
    if ((short)(strlen(expr) + strlen(file) + strlen(num)) > 56) {
        sprintf(msg, "Assert failed in %s at %d", file, line);
    } else {
        sprintf(msg, "Assert (%s) failed in %s at %d", expr, file, line);
    }
    PSTRS(0, 0, msg);
    global_var = 'u';
    switch (hgetch()) {
    case 'Q':
    case 'q':
    case 27:
        Exit_With_Message(msg);
        break;
    case 9:
        Screen_Flic_Capture();
        break;
    case 'D':
    case 'd':
        Debug_Break();
        break;
    }
    global_var = 0;
}

char hgetch(void)
{
    int c;

    PSTRS(0, 24, "*");
    c = getch();
    if ((c == 27 || c == 'Q' || c == 'q') && global_var != 'u') {
        Exit_With_Size();
    }
    if (c == 9) {
        Screen_Flic_Capture();
    }
    PSTRS(0, 24, "    ");
    return c;
}
