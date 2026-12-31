/* radmal.i - stand-in for RAD's radmal.i (F:\WLIBS\radmal.i: smckplay.c includes it, and its two routines are
   compiled into smckplay.c). Ours, not RAD's text: the code from the original's instructions (16-byte aligned
   blocks, the offset kept in the byte before). The original's code starts on line 28 - the debug info's
   include table keeps that first line (0x1c) and the line records count from it - and malloc.h is opened
   from here, before the code. */

#include <malloc.h>




















RADDEFFUNC void PTR4 *RADLINK radmalloc(u32 numbytes)
{
    u8 PTR4 *temp;
    u8 i;

    if (numbytes == 0)
        return 0;
    temp = (u8 PTR4 *)((numbytes != 0xffffffff) ? malloc(numbytes + 16) : 0);

    i = (u8)(16 - ((u32)temp & 15));
    temp += i;
    temp[-1] = i;

    return temp;
}

RADDEFFUNC void RADLINK radfree(void PTR4 *ptr)
{
    free(((u8 PTR4 *)ptr) - ((u8 PTR4 *)ptr)[-1]);
}
