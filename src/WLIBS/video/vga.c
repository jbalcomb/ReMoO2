#include <stdio.h>
#include <dos.h>
#include "l:\simtex\wsimtex.h"
#include "..\video.h"

void Set_Video_Mode_Lo_Res() { }
void Set_Video_Mode_Mode_X() { }
void Set_Video_Mode_Mode_X240() { }
void Set_Video_Mode_Mode_Y() { }

void Full_Screen_Dump_Lo_Res() { }
void Full_Screen_Dump_Mode_X() { }
void Full_Screen_Dump_Mode_X240() { }
void Full_Screen_Dump_Mode_Y() { }

void Partial_Screen_Dump_Lo_Res() { }
void Partial_Screen_Dump_Mode_X() { }
void Partial_Screen_Dump_Mode_X240() { }
void Partial_Screen_Dump_Mode_Y() { }

void Masked_Screen_Dump_Lo_Res() { }
void Masked_Screen_Dump_Mode_X() { }
void Masked_Screen_Dump_Mode_X240() { }
void Masked_Screen_Dump_Mode_Y() { }

void Copy_Off_To_On_Lo_Res(short x1, short y1, short x2, short y2) { }
void Copy_Off_To_On_Mode_X(short x1, short y1, short x2, short y2) { }
void Copy_Off_To_On_Mode_X240(short x1, short y1, short x2, short y2) { }
void Copy_Off_To_On_Mode_Y(short x1, short y1, short x2, short y2) { }

void Save_Mouse_Lo_Res() { }
void Save_Mouse_Mode_X() { }
void Save_Mouse_Mode_X240() { }
void Save_Mouse_Mode_Y() { }

void Restore_Mouse_Lo_Res() { }
void Restore_Mouse_Mode_X() { }
void Restore_Mouse_Mode_X240() { }
void Restore_Mouse_Mode_Y() { }

void Draw_Mouse_Lo_Res() { }
void Draw_Mouse_Mode_X() { }
void Draw_Mouse_Mode_X240() { }
void Draw_Mouse_Mode_Y() { }

void Save_Video_State_Lo_Res() { }
void Save_Video_State_Mode_X() { }
void Save_Video_State_Mode_X240() { }
void Save_Video_State_Mode_Y() { }

void Restore_Video_State_Lo_Res() { }
void Restore_Video_State_Mode_X() { }
void Restore_Video_State_Mode_X240() { }
void Restore_Video_State_Mode_Y() { }

/* F:\WLIBS\video\vga.c - empty per-mode video driver entry points (MoO2 1.31): every routine is a stub.
   Names Simtex's (debug info); one routine per line, as the line table shows. */
