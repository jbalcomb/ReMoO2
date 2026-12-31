#include <stdio.h>
#include <bios.h>
#include <conio.h>
#include <dos.h>
#include <string.h>
#include <fcntl.h>
#include <sys\stat.h>
#include "l:\simtex\wsimtex.h"

/* F:\WLIBS\flicplay\capture.c - the debug screen capture: Screen_Flic_Capture writes the 640 x 480 VESA screen
   to the next free SCRnn.PCX (run-length encoded, bank by bank, then the 256-colour palette) and beeps;
   Release_Version disables it. Names Simtex's (debug info); layout ours. */

struct s_pcx_header {
    char id;
    char version;
    char format;
    char bitspixelplane;
    short xmin;
    short ymin;
    short xmax;
    short ymax;
    short hdpi;
    short vdpi;
    char egapalette[48];
    char reserved;
    char numberofplanes;
    short charslineplane;
    short paletteinfo;
    short hscreensize;
    short vscreensize;
    char filler[54];
};

extern unsigned char *video_memory;
extern void (*Set_Bank_Read)(int);
extern void (*Restore_Mouse)(void);
extern char toggle_flag;
extern short draw_page_num;
extern unsigned char current_palette[256][4];
void Save_Mouse_State(void);
void Restore_Mouse_State(void);

short Check_Release_Version();
static void B_Key(void);

short release_flag = 0;

























































































































































































































































































































void Screen_Flic_Capture()
{
    FILE *ronnie;
    union REGS inregs;
    union REGS outregs;
    int mode;
    unsigned char color;
    char old_bank;
    int start_x;
    int start_y;
    unsigned int dumb_number;
    unsigned long offset;
    long i;
    int new_bank;
    char flag;
    struct s_pcx_header header;
    char count;
    unsigned char palette[768];
    char file_name[30];
    char file_buffer2[15];
    int file_num;
    if (Check_Release_Version() != 1) {

        toggle_flag = 1;
        Restore_Mouse();
        Save_Mouse_State();

        file_num = 0;
        strcpy(file_name, "SCR00.PCX");
        while (DIR(file_name, palette)) {

            ++file_num;

            if (file_num < 10) {

                strcpy(palette, "0");
                itoa(file_num, file_buffer2, 10);
                strcat(palette, file_buffer2);

            } else
                itoa(file_num, palette, 10);

            strcpy(file_name, "SCR");
            strcat(file_name, palette);
            strcat(file_name, ".PCX");
        }



        ronnie = fopen(file_name, "wb");

        memset(&outregs, 0, sizeof(outregs));
        memset(&inregs, 0, sizeof(inregs));
        inregs.x.eax = 0x4f05;
        inregs.h.bl = 1;
        int386(0x10, &inregs, &outregs);
        old_bank = outregs.h.dl;
        new_bank = draw_page_num * 5;

        Set_Bank_Read(new_bank);


        header.id = 10;
        header.version = 5;
        header.format = 1;
        header.bitspixelplane = 8;
        header.xmin = 0;
        header.ymin = 0;
        header.xmax = 639;
        header.ymax = 479;
        header.hdpi = 640;
        header.vdpi = 480;
        memset(header.egapalette, 0, 48);
        header.reserved = 0;
        header.numberofplanes = 1;
        header.charslineplane = 640;
        header.paletteinfo = 0;
        header.hscreensize = 0;
        header.vscreensize = 0;
        memset(header.filler, 0, 54);
        fwrite(&header, 128, 1, ronnie);
        offset = 0;
        while (offset < 0x10000) {

            for (count = 1, color = video_memory[offset]; color == video_memory[offset + count] && count + offset < 0x10000 && count < 63 && (count + offset) % 640 != 0; count++)



                ;

            if (count > 1) {

                count |= 0xc0;
                fwrite(&count, 1, 1, ronnie);
                fwrite(&color, 1, 1, ronnie);

            } else {


                if ((color & 0xc0) != 0xc0) {

                    fwrite(&color, 1, 1, ronnie);
                    count |= 0xc0;

                } else {

                    count |= 0xc0;
                    fwrite(&count, 1, 1, ronnie);
                    fwrite(&color, 1, 1, ronnie);
            } }

            offset += count & 0x3f;
        }
        ++new_bank;
        Set_Bank_Read(new_bank);
        offset = 0;
        while (offset < 0x10000) {

            for (count = 1, color = video_memory[offset]; color == video_memory[offset + count] && count + offset < 0x10000 && count < 63 && ((offset + 256) + count) % 640 != 0; count++)



                ;

            if (count > 1) {

                count |= 0xc0;
                fwrite(&count, 1, 1, ronnie);
                fwrite(&color, 1, 1, ronnie);

            } else {


                if ((color & 0xc0) != 0xc0) {

                    fwrite(&color, 1, 1, ronnie);
                    count |= 0xc0;

                } else {

                    count |= 0xc0;
                    fwrite(&count, 1, 1, ronnie);
                    fwrite(&color, 1, 1, ronnie);
            } }

            offset += count & 0x3f;
        }
        ++new_bank;
        Set_Bank_Read(new_bank);
        offset = 0;
        while (offset < 0x10000) {

            for (count = 1, color = video_memory[offset]; color == video_memory[offset + count] && count + offset < 0x10000 && count < 63 && ((offset + 512) + count) % 640 != 0; count++)



                ;

            if (count > 1) {

                count |= 0xc0;
                fwrite(&count, 1, 1, ronnie);
                fwrite(&color, 1, 1, ronnie);

            } else {



                if ((color & 0xc0) != 0xc0) {

                    fwrite(&color, 1, 1, ronnie);
                    count |= 0xc0;

                } else {

                    count |= 0xc0;
                    fwrite(&count, 1, 1, ronnie);
                    fwrite(&color, 1, 1, ronnie);
            } }

            offset += count & 0x3f;
        }
        ++new_bank;
        Set_Bank_Read(new_bank);

        offset = 0;
        while (offset < 0x10000) {

            for (count = 1, color = video_memory[offset]; color == video_memory[offset + count] && count + offset < 0x10000 && count < 63 && ((offset + 768) + count) % 640 != 0; count++)



                ;
            if (count > 1) {

                count |= 0xc0;
                fwrite(&count, 1, 1, ronnie);
                fwrite(&color, 1, 1, ronnie);

            } else {


                if ((color & 0xc0) != 0xc0) {

                    fwrite(&color, 1, 1, ronnie);
                    count |= 0xc0;

                } else {

                    count |= 0xc0;
                    fwrite(&count, 1, 1, ronnie);
                    fwrite(&color, 1, 1, ronnie);
            } }

            offset += count & 0x3f;
        }
        ++new_bank;
        Set_Bank_Read(new_bank);

        offset = 0;
        while (offset < 0xb000) {

            for (count = 1, color = video_memory[offset]; color == video_memory[offset + count] && count + offset < 0xb000 && count < 63 && ((offset + 1024) + count) % 640 != 0; count++)



                ;
            if (count > 1) {

                count |= 0xc0;
                fwrite(&count, 1, 1, ronnie);
                fwrite(&color, 1, 1, ronnie);

            } else {



                if ((color & 0xc0) != 0xc0) {

                    fwrite(&color, 1, 1, ronnie);
                    count |= 0xc0;

                } else {

                    count |= 0xc0;
                    fwrite(&count, 1, 1, ronnie);
                    fwrite(&color, 1, 1, ronnie);
            } }


            offset += count & 0x3f;
        }

        for (i = 0; i < 256; i++) {

            palette[i * 3] = current_palette[i][1] << 2;
            palette[i * 3 + 1] = current_palette[i][2] << 2;
            palette[i * 3 + 2] = current_palette[i][3] << 2;
        }
        count = 12;
        fwrite(&count, 1, 1, ronnie);
        fwrite(palette, 768, 1, ronnie);
        fclose(ronnie);
        Restore_Mouse_State();
        B_Key();
        memset(&outregs, 0, sizeof(outregs));
        memset(&inregs, 0, sizeof(inregs));
        inregs.x.eax = 0x4f05;
        inregs.x.ebx = 0;
        inregs.x.edx = old_bank;
        int386(0x10, &inregs, &outregs);
        toggle_flag = 0;
    }
}

static void B_Key(void)
{
    sound(110);
    delay(250);
    nosound();
}


































































































































































void Release_Version()
{
    release_flag = 1;
}

short Check_Release_Version()
{
    return release_flag;
}
