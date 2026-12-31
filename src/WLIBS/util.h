/* util.h - file helpers of the sound library (F:\WLIBS\util.h: the name and place are Simtex's from
   util.c's include list; the content is ours: util.c's own declarations). */
#include <stdio.h>

long File_Size(FILE *f);
int fileExists(char *filename);
extern char scratchBuffer[4096];
