#include <stdio.h>
#include "..\wsimtex.h"
#include <stdlib.h>

unsigned int io_buffer_seg;
char *io_buffer;
short io_buffer_selector;

void Reset_System();
void Create_IO_Buffer();





void Init_Drivers(int video_mode, char *font_file)
{
    Create_IO_Buffer();

    Init_Video_Drivers(video_mode);
    Sort_Palette_List();
    Init_Keyboard();
    Init_Mouse_Keyboard();

    Audio_Init();

    if (font_file[0] == 0)
        Load_System_Font();
    else
        Load_Font_File(font_file);

    Reset_File_Animation_Buffer();

    atexit(Reset_System);
    Vsync_Speed_Test();
    Init_Mouse_Driver();

}





void Reset_System()
{
    static int re_entrant_reset_system_flag = 0;

    if (re_entrant_reset_system_flag == 0) {


        Reset_System_Mouse();
        Reset_Video();
        Disable_Keyboard();
        Audio_Uninit();
        Net_Uninit();
    }
    re_entrant_reset_system_flag = 1;
}


void Create_IO_Buffer()
{
    int seg_start;

    io_buffer_seg = (unsigned int)Allocate_Dos_Space(8192) >> 4;
    io_buffer = (char *)(io_buffer_seg << 4);

    io_buffer_selector = io_buffer_seg;
    Set_Memory(io_buffer, 8192, 0);
}

/* init.c - engine start-up and shutdown (Master of Orion II 1.31 engine, F:\WLIBS\init\init.c). Names,
   types, locals and line numbers are Simtex's (debug info); the text between the numbered lines is ours. The
   drivers are called without prototypes, as the original's type table shows. */
