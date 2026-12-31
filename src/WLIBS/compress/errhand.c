/* errhand.c - fatal error report (Master of Orion II 1.31 engine, F:\WLIBS\compress\errhand.c). Names, types,
   locals and line numbers are Simtex's (debug info); the text between the numbered lines is ours. */
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "errhand.h"


void Exit_With_Message(char *msg);


void fatal_error(char *fmt, ...)
{
    char error_msg[40];
    va_list argptr;


    va_start(argptr, fmt);
    sprintf(error_msg, "Fatal error: ");
    vsprintf(error_msg, fmt, argptr);
    va_end(argptr);
    Exit_With_Message(error_msg);
}
