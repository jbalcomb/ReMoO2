#include <stdio.h>

void Exit_With_Size()
{
    int i;
    char *hello;

    Reset_System();
    printf("Linear Free = %dk   Dos Free = %dk\n", Linear_Free(), Dos_Free());
    exit(1);
}

void Exit_With_Message(char *string)
{
    Reset_System();
    printf("%s\n", string);
    exit(1);
}

void Exit_With_Value(int value)
{
    char string[40];

    itoa(value, string, 10);
    Reset_System();
    printf("%s\n", string);
    exit(1);
}

/* exit.c - leaving the program with a report (Master of Orion II 1.31 engine, F:\WLIBS\dos\exit.c).
   Names, types, locals and line numbers are Simtex's (debug info); the text between the numbered lines is
   ours. Only stdio.h is included (include list): Reset_System, Linear_Free, Dos_Free, exit and itoa are
   called without prototypes, as in the original. */
