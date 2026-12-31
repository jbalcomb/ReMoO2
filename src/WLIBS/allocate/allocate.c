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

/* F:\WLIBS\allocate\allocate.c - the engine's memory allocator: blocks with a 12-byte header (used, size, mark),
   sub-allocation inside blocks, DOS memory through DPMI, the mark-block stack, out-of-memory reports. Names
   Simtex's (debug info); layout ours. Compiled with the DOS-hosted 10.0a compiler (OQ8, tools/doscc.py). */

struct s_mark_stack {
    void *block;
    int mark;
};

struct s_mark_stack mark_stack[40];
int mark_stack_pos = 0;
int called = 0;

void Reset_System();
char *Allocate_Dos_Space(int size);
char *Allocate_Next_Block(long *block, int size);
char *Allocate_Far_Space(int size);
char *Allocate_Dos_Data_Space(int size);
void Allocation_Error(int size);
void Reallocation_Error(int size, int short_by, int max);
int Check_Free();
int Dos_Free();
char *Allocate_Next_Block_No_Header(long *block, int size);




char *Allocate_Space(int size)
{
    char *name;
    long *header;
    int lsize;

    lsize = size;
    if (lsize & 3) lsize = ((lsize >> 2) << 2) + 4;

    name = Allocate_Far_Space(lsize + 12);
    if (name == NULL) name = Allocate_Dos_Space(lsize + 12);
    if (name == NULL) Allocation_Error(size);

    header = (long *)name;

    header[0] = 0;
    header[1] = size;
    header[2] = 0;

    return name + 12;
}






int Get_Max_Block_Space(long *block)
{
    long *header;
    header = block - 3;

    return header[1];
}



char *Allocate_Dos_Space(int size)
{
    char *name;
    long *header;
    int lsize;

    lsize = size;

    if (lsize & 3) lsize = ((lsize >> 2) << 2) + 4;


    name = Allocate_Dos_Data_Space(lsize + 12);

    if (name == NULL) Allocation_Error(size);

    header = (long *)name;

    header[0] = 0;
    header[1] = size;
    header[2] = 0;

    return name + 12;
}





char *Allocate_First_Block(long *block, int size)
{
    char *name;
    long *header;

    header = block - 3;

    header[0] = 0;

    name = Allocate_Next_Block(block, size);
    return name;
}








char *Allocate_Next_Block(long *block, int size)
{
    char *name;
    long *header;
    long *block_header;
    int lsize;
    lsize = size;
    if (lsize & 3) lsize = ((lsize >> 2) << 2) + 4;

    block_header = block - 3;

    if (block_header[0] + lsize + 12 > block_header[1]) Reallocation_Error(size, block_header[0] + size - block_header[1], block_header[1]);

    name = (char *)block;
    name += block_header[0];

    block_header[0] += lsize + 12;

    header = (long *)name;

    header[0] = 0;
    header[1] = size;
    header[2] = 0;

    return name + 12;
}


char *Allocate_Far_Space(int size)
{
    char *name;


    name = malloc(size);


    return name;
}

char *Allocate_Dos_Data_Space(int size)
{
    char *name;
    int i;
    union REGS inregs;
    union REGS outregs;



    if ((size & 0xf) == 0) size >>= 4;
    else size = (size >> 4) + 1;

    if (size > 0xffff) return 0;

    inregs.x.eax = 0x100;
    inregs.x.ebx = size;


    int386(0x31, &inregs, &outregs);

    if (outregs.x.cflag)
        name = 0;
    else
        name = (char *)(outregs.x.eax << 4);

    return name;
}

void Allocation_Error(int size)
{
    int i;
    int max_far_size;
    char *temp;
    Reset_System();

    printf("Insufficient Memory!\n\n");
    printf("Attempted to allocate %d bytes\n");
    printf("Linear space remaining %d bytes\n", Check_Free());
    printf("Dos space remaining %d bytes\n", Dos_Free());
    exit(1);
}

void Reallocation_Error(int size, int short_by, int max)
{
    int i;
    int max_far_size;
    char *temp;
    Reset_System();

    printf("Unable to Allocate %d bytes (short by %d bytes) in a block size of %d!\n\n", size, short_by, max);
    exit(1);
}

int Linear_Free()
{
    int i;
    union REGS inregs;
    union REGS outregs;
    int buffer[15];


    memset(buffer, 0, 60);

    inregs.x.eax = 0x500;
    inregs.x.edi = (int)buffer;

    int386(0x31, &inregs, &outregs);

    return (_memavl() + buffer[0]) / 1024;
}
























int Check_Free()
{
    int i;
    int max_far_size;
    char *temp;
    max_far_size = 0x2000;
    temp = malloc(max_far_size);
    free(temp);

    while (temp != NULL)
    {
        max_far_size += 0x2000;
        temp = malloc(max_far_size);
        free(temp);
    }
    max_far_size += 0x400;
    temp = malloc(max_far_size);
    free(temp);

    while (temp != NULL)
    {
        max_far_size += 0x400;
        temp = malloc(max_far_size);
        free(temp);
    }

    return max_far_size + _memavl();
}



int Dos_Free()
{
    int select;
    int i;
    union REGS inregs;
    union REGS outregs;

    for (i = 1; i < 0xfa00; i += 0x40)
    {
        inregs.x.eax = 0x100;
        inregs.x.ebx = i;

        int386(0x31, &inregs, &outregs);
        select = outregs.x.edx;
        if (outregs.x.cflag)
        {
            return (i - 1) / 64;
        }


        inregs.x.eax = 0x101;
        inregs.x.edx = select;
        int386(0x31, &inregs, &outregs);


    }
    return -1000;
}



char *Allocate_Space_No_Header(int size)
{
    char *name;

    name = Allocate_Far_Space(size);
    if (name == NULL) name = Allocate_Dos_Space(size);
    if (name == NULL) Allocation_Error(size);

    return name;
}




char *Allocate_First_Block_No_Header(long *block, int size)
{
    char *name;
    long *header;

    header = block - 3;

    header[0] = 0;

    name = Allocate_Next_Block_No_Header(block, size);
    return name;
}

char *Allocate_Next_Block_No_Header(long *block, int size)
{
    char *name;
    long *header;
    long *block_header;
    int lsize;
    lsize = size;
    if (lsize & 3) lsize = ((lsize >> 2) << 2) + 4;

    block_header = block - 3;

    if (block_header[0] + lsize > block_header[1]) return 0;

    name = (char *)block;
    name += block_header[0];

    block_header[0] += lsize;

    header = (long *)name;

    header[0] = 0;
    header[1] = size;
    header[2] = 0;

    return name;
}







void Mark_Block(long *block)
{
    long *header;

    header = block - 3;
    header[2] = header[0];
}





void Release_Block(long *block)
{
    long *header;

    header = block - 3;
    header[0] = header[2];
}






void Push_Block(long *block)
{
    long *header;

    if (mark_stack_pos >= 40)
        Exit_With_Message("Mark Block Stack Size Exceeded");

    header = block - 3;
    mark_stack[mark_stack_pos].block = block;
    mark_stack[mark_stack_pos].mark = header[0];

    mark_stack_pos++;
}
void Save_Pushed_Blocks(void *saved_blocks)
{
    memcpy(saved_blocks, mark_stack, mark_stack_pos * 8);
}
void Restore_Pushed_Blocks(void *saved_blocks)
{
    memcpy(mark_stack, saved_blocks, mark_stack_pos * 8);
}






void Pop_Block(long *block)
{
    long *header;

    if (mark_stack_pos <= 0)
        Exit_With_Message("Mark Block Stack Empty");

    mark_stack_pos--;

    header = (long *)mark_stack[mark_stack_pos].block - 3;
    header[0] = mark_stack[mark_stack_pos].mark;
}

short Check_For_Pushed_Block(long *block)
{
    short i;

    for (i = 0; i < mark_stack_pos; i++)
        if (mark_stack[mark_stack_pos].block == block) return 1;

    return 0;
}






int Get_Remaining_Block_Space(long *block)
{
    long *header;
    header = block - 3;






    return header[1] - header[0];
}
