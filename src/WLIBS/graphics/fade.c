#include "..\wsimtex.h"
#include "..\video.h"

void Blinds_Fade(short x1, short y1, short x2, short y2, short blind_size)
{
    short pass;
    short y;
    if (blind_size < 1) return;

    Save_Refresh();

    Set_Refresh_Differential_No_Full();

    for (pass = 0; pass < blind_size; pass++) {

        Clear_Scan_List();

        for (y = y1 + pass; y <= y2; y += blind_size)
            Add_Square_To_Scan_List(x1, y, x2, y);

        Toggle_Pages();
    }
    Restore_Refresh();
}

/* fade.c - blinds fade (Master of Orion II 1.31 engine, F:\WLIBS\graphics\fade.c). Names, types,
   locals and line numbers are Simtex's (debug info); the text between the numbered lines is ours. */
