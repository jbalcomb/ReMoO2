#include <stdio.h>
#include <dos.h>
#include "l:\simtex\wsimtex.h"
#include "..\video.h"

/* F:\WLIBS\video\vesa.c - VESA BIOS queries through DPMI (Master of Orion II 1.31). Function, local, struct tag
   and member names are Simtex's (debug info); the layout on the original line numbers is ours. */

struct s_regs_for_dpmi {
    long edi; long esi; long ebp; long reserver_for_system; long ebx; long edx; long ecx; long eax;
    short flags; short es; short ds; short fs; short gs; short ip; short cs; short sp; short ss;
};

struct VesaInfoBlock {
    char VESAsignature[4]; short VESAversion; unsigned short OEMptroff; unsigned short OEMptrseg;
    char capabilities[4]; unsigned short videomodeptroff; unsigned short videomodeptrseg; short total_memory;
    char dummy[238];
};

struct VESAModeinfoblock {
    unsigned short ModeAttributes; char WinAAttributes; char WinBAttributes; unsigned short WinGranularity;
    unsigned short WinSize; unsigned short WinASegment; unsigned short WinBSegment; unsigned short WinFuncPtroff;
    unsigned short WinFuncPtrseg; unsigned short BytesPerScanLine; unsigned short Xresolution;
    unsigned short Yresolution; char Xcharsize; char Ycharsize; char NumberOfPlanes; char BitsPerPixel;
    char NumberOfBanks; char MemoryModel; char BankSize; char NumberOfImagePages; char dummy[227];
};

extern union REGS inregs, outregs;
extern struct SREGS sregs;
extern unsigned int io_buffer_seg;
extern char *io_buffer;
extern short vesa_read_bank;
extern short vesa_write_bank;



















int Test_For_Vesa()
{
    int i;
    struct s_regs_for_dpmi regs_for_dpmi;
    struct VesaInfoBlock *VesaInfo;


    Set_Memory(&inregs, sizeof(inregs), 0);
    Set_Memory(&sregs, sizeof(sregs), 0);

    VesaInfo = (struct VesaInfoBlock *)io_buffer;
    Set_Memory(VesaInfo, sizeof(struct VesaInfoBlock), 0);
    Set_Memory(&regs_for_dpmi, sizeof(regs_for_dpmi), 0);

    regs_for_dpmi.eax = 0x4F00;
    regs_for_dpmi.es = io_buffer_seg;
    regs_for_dpmi.edi = 0;

    inregs.w.ax = 0x0300;
    inregs.h.bl = 0x10;
    inregs.h.bh = 0;
    inregs.w.cx = 0;
    sregs.es = FP_SEG(&regs_for_dpmi);
    inregs.x.edi = FP_OFF(&regs_for_dpmi);
    int386x(0x31, &inregs, &inregs, &sregs);

    if (regs_for_dpmi.eax != 0x004F) return(0);
    return(1);
}

int Get_Vesa_Total_Memory()
{
    int i;
    struct s_regs_for_dpmi regs_for_dpmi;
    struct VesaInfoBlock *VesaInfo;

    Set_Memory(&inregs, sizeof(inregs), 0);
    Set_Memory(&sregs, sizeof(sregs), 0);

    VesaInfo = (struct VesaInfoBlock *)io_buffer;
    Set_Memory(VesaInfo, sizeof(struct VesaInfoBlock), 0);
    Set_Memory(&regs_for_dpmi, sizeof(regs_for_dpmi), 0);

    regs_for_dpmi.eax = 0x4F00;
    regs_for_dpmi.es = io_buffer_seg;
    regs_for_dpmi.edi = 0;

    inregs.w.ax = 0x0300;
    inregs.h.bl = 0x10;
    inregs.h.bh = 0;
    inregs.w.cx = 0;
    sregs.es = FP_SEG(&regs_for_dpmi);
    inregs.x.edi = FP_OFF(&regs_for_dpmi);
    int386x(0x31, &inregs, &inregs, &sregs);


    inregs.w.ax = 0x4F07;
    inregs.w.bx = 0;
    inregs.w.cx = 0;
    inregs.w.dx = 0;
    int386(0x10, &inregs, &inregs);
    if (regs_for_dpmi.eax != 0x004F) return(512);


    return(VesaInfo->total_memory * 64);
}








int Get_Vesa_Granularity()
{
    int i;
    struct s_regs_for_dpmi regs_for_dpmi;
    struct VESAModeinfoblock *VesaModeInfo;

    Set_Memory(&inregs, sizeof(inregs), 0);
    Set_Memory(&sregs, sizeof(sregs), 0);
    VesaModeInfo = (struct VESAModeinfoblock *)io_buffer;
    Set_Memory(VesaModeInfo, 256, 0);
    Set_Memory(&regs_for_dpmi, sizeof(regs_for_dpmi), 0);

    regs_for_dpmi.eax = 0x4F01;
    regs_for_dpmi.ecx = 0x101;
    regs_for_dpmi.es = io_buffer_seg;
    regs_for_dpmi.edx = 0;

    inregs.w.ax = 0x0300;
    inregs.h.bl = 0x10;
    inregs.h.bh = 0;
    inregs.w.cx = 0;
    sregs.es = FP_SEG(&regs_for_dpmi);
    inregs.x.edi = FP_OFF(&regs_for_dpmi);
    int386x(0x31, &inregs, &inregs, &sregs);

    if ((VesaModeInfo->WinAAttributes & 5) == 5) vesa_write_bank = 0;
    if ((VesaModeInfo->WinAAttributes & 3) == 3) vesa_read_bank = 0;
    if ((VesaModeInfo->WinBAttributes & 5) == 5) vesa_write_bank = 1;
    if ((VesaModeInfo->WinBAttributes & 3) == 3) vesa_read_bank = 1;

    return(VesaModeInfo->WinGranularity);
}



void Set_Video_Mode_Vesa()
{
    int i;

    Set_Memory(&inregs, sizeof(inregs), 0);
    Set_Memory(&outregs, sizeof(outregs), 0);

    inregs.h.al = 0x02;
    inregs.h.ah = 0x4F;
    inregs.x.ebx = 0x101;
    int386(0x10, &inregs, &outregs);
}
