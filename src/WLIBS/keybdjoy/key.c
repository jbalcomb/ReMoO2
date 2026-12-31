#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>
#include <malloc.h>
#include <conio.h>
#include <io.h>
#include <sys\stat.h>
#include <time.h>
#include "..\wsimtex.h"

int last_key_pressed[10];
short *lastbioschar;
short *nextbioschar;
void (__interrupt __far *Old_Int09)();
char key_write;
char key_read;
char key_pressed;

void __interrupt __far New09_Handler(void);














int Read_Key(void)
{
    int return_key;

    return_key = last_key_pressed[key_read];
    key_read++;
    key_read = key_read % 10;
    if (key_read == key_write)
    {
        key_pressed = 0;
    }
    else
    {
        key_pressed = 1;
    }
    return return_key;
}

int Check_Key(void)
{
    return last_key_pressed[key_read];
}

char Keyboard_Status(void)
{

    if (key_pressed == 1)
    {
        key_pressed = 0;
        return 1;
    }
    else
    {
        return 0;
    }

}

char Key_Waiting(void)
{
    short start_buffer; short end_buffer;
    start_buffer = *nextbioschar;
    end_buffer = *lastbioschar;

    if (start_buffer != end_buffer)
    {
        return 1;
    }
    else
        return 0;
}

void Init_Keyboard(void)
{
    _disable();
    Old_Int09 = _dos_getvect(9);
    _dos_setvect(9, New09_Handler);
    nextbioschar = (short *)0x41a;
    lastbioschar = (short *)0x41c;
    _enable();
}

void Disable_Keyboard(void)
{
    _disable();
    _dos_setvect(9, Old_Int09);
    _enable();
}


void __interrupt __far New09_Handler(void)
{
    char code;
    short *get_the_key;
    (*Old_Int09)();

    _disable();

    if (Key_Waiting())
    {
        key_pressed = 1;
        get_the_key = (short *)(0x400 + *nextbioschar);
        last_key_pressed[key_write] = *get_the_key;
        key_write++;
        key_write %= 10;
    }

    *nextbioschar = 30;
    *lastbioschar = 30;

    _enable();
}



int getch()
{
    while (!Keyboard_Status());
    return (char)Read_Key();
}


short Scan_Key()
{
    short key_num;
    if (Keyboard_Status() == 1)
    {
        key_num = Read_Key();
        if (key_num == (short)0xe00d) key_num = 0x1c0d;
        return key_num;
    }
    return 0;
}

/* key.c - keyboard driver: INT 09h handler and a 10-key ring buffer (Master of Orion II 1.31 engine,
   F:\WLIBS\keybdjoy\key.c). Names, types, locals and line numbers are Simtex's (debug info); the text
   between the numbered lines is ours. */
