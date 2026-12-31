#include "..\util.h"
#include <stdio.h>
#include <dos.h>

char scratchBuffer[4096];

long File_Size(FILE *f)
{
    long size; long curpos;
    curpos = ftell(f);
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, curpos, SEEK_SET);
    return size;
}


int fileExists(char *filename)
{
    struct find_t ffblk;

    return _dos_findfirst(filename, _A_NORMAL, &ffblk) == 0;
}

/* util.c - file size / existence helpers (Master of Orion II 1.31 engine, F:\WLIBS\sound\util.c).
   Names, types, locals and line numbers are Simtex's (debug info); text between the numbered lines ours. */
