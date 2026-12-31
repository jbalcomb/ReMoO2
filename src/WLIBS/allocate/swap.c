#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>
#include <malloc.h>
#include <conio.h>
#include <io.h>
#include <sys\stat.h>
#include <time.h>
#include "\WLIBS\\wsimtex.h"

char *swap_block_address;
int swap_saved_block_size;










void Save_Block_To_Drive(char *block, int reqd_memory)
{
    char *name;
    long *header;
    FILE *fptr;

    header = (long *)(block - 12);

    reqd_memory += 12;

    swap_saved_block_size = reqd_memory + 12;
    swap_block_address = block;

    if (swap_saved_block_size > header[1])
        Exit_With_Message("Drive swap reqd too large for block");

    if (Disk_Free() < swap_saved_block_size)
        Exit_With_Message("Insufficient disk space for swap");

    fptr = fopen("TEMP.TMP", "wb");
    if (fptr == NULL) Exit_With_Message("Error in swap file");

    fwrite(block - 12, swap_saved_block_size, 1, fptr);
    fclose(fptr);

    header = (long *)(block - 12);
    header[1] = reqd_memory;

}

void Restore_Block_From_Drive()
{
    char *name;
    char *block;
    long *header;
    FILE *fptr;
    block = swap_block_address;

    header = (long *)(block - 3);    /* sic: 3 bytes (the save side uses 12) */

    fptr = fopen("TEMP.TMP", "rb");
    if (fptr == NULL) Exit_With_Message("Error in swap file");
    fread(block - 12, swap_saved_block_size, 1, fptr);
    fclose(fptr);

}

/* swap.c - swapping a memory block to disk (Master of Orion II 1.31 engine, F:\WLIBS\allocate\swap.c).
   Names, types, locals and line numbers are Simtex's (debug info); the text between the numbered lines is ours;
   the include line names "\WLIBS\\wsimtex.h" (recorded as F:\WLIBS\\wsimtex.h). */
