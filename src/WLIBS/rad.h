/* rad.h - stand-in for RAD Game Tools' rad.h (F:\WLIBS\rad.h in smckplay.c's include list). Ours, not RAD's text:
   only what smckplay.c and radmal.i need, from smckplay.c's debug info. The sized types are macros (the type
   records have no u8 / u32 typedefs); the Smacker entry points are __pascal (upper-case link names, arguments
   pushed left to right, callee pops). */
#ifndef RAD_H
#define RAD_H
#define u8 unsigned char
#define u16 unsigned short
#define u32 unsigned long
#define s32 signed long
#define PTR4
#define RADLINK __pascal
#define RADEXPLINK __pascal
#define RADEXPFUNC
#define RADDEFFUNC
#endif
