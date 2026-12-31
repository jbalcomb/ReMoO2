/* smack.h - stand-in for RAD Game Tools' Smacker header (F:\WLIBS\smack.h in smckplay.c's include list). Ours, not
   RAD's text: the timer typedefs and struct SmackTag (25 fields, 916 bytes) from smckplay.c's type records, the
   entry points smckplay.c calls with the argument lists its calls show. */
#ifndef SMACK_H
#define SMACK_H
#include "rad.h"

typedef void (RADLINK PTR4 *SmackTimerSetupType)(void);
typedef u32 (RADLINK PTR4 *SmackTimerReadType)(void);
typedef void (RADLINK PTR4 *SmackTimerDoneType)(void);

typedef struct SmackTag {
    u32 Version;
    u32 Width;
    u32 Height;
    u32 Frames;
    u32 MSPerFrame;
    u32 SmackerType;
    u32 LargestInTrack[7];
    u32 tablesize;
    u32 codesize;
    u32 absize;
    u32 detailsize;
    u32 typesize;
    u32 TrackType[7];
    u32 extra;
    u32 NewPalette;
    u8 Palette[772];
    u32 FrameNum;
    u32 LastRectx;
    u32 LastRecty;
    u32 LastRectw;
    u32 LastRecth;
    u32 OpenFlags;
    u32 LeftOfs;
    u32 TopOfs;
    u32 addr32;
} Smack;

RADEXPFUNC Smack PTR4 *RADEXPLINK SmackOpen(const char PTR4 *name, u32 flags, u32 extrabuf);
RADEXPFUNC u32 RADEXPLINK SmackDoFrame(Smack PTR4 *smk);
RADEXPFUNC void RADEXPLINK SmackNextFrame(Smack PTR4 *smk);
RADEXPFUNC u32 RADEXPLINK SmackWait(Smack PTR4 *smk);
RADEXPFUNC void RADEXPLINK SmackClose(Smack PTR4 *smk);
RADEXPFUNC void RADEXPLINK SmackVolumePan(Smack PTR4 *smk, u32 trackflag, u32 volume, u32 pan);
RADEXPFUNC void RADEXPLINK SmackToBuffer(Smack PTR4 *smk, u32 left, u32 top, u32 Pitch, u32 destheight,
                                         void PTR4 *buf, u32 Flags);
RADEXPFUNC u32 RADEXPLINK SmackToBufferRect(Smack PTR4 *smk, u32 SmackSurface);
RADEXPFUNC u8 RADEXPLINK SmackSoundUseMSS(void PTR4 *DigDriver, u32 rate);
#endif
