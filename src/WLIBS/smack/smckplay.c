#include <stdio.h>
#include "..\smack.h"
#include "..\radmal.i"
#include <malloc.h>
#include <time.h>
#include "..\ail.h"
#include "..\smckplay.h"

Smack PTR4 *smk = 0;
unsigned int lastkey = 0;

extern char secondary_drive_path[];
extern DIG_DRIVER *AIL_dig_driver;
extern char *current_video_page;
extern unsigned char current_palette[256][4];

/* F:\WLIBS\smack\smckplay.c - the engine's Smacker movie player over RAD's library (open with sound through
   Miles, draw frames into the off-screen page with dirty rectangles, palette). Names Simtex's (debug info);
   layout ours. */


char Open_Smacker_Animation(char *name, char sound_flag, unsigned int user_flags)
{
    int flags;
    char filename[100];

    strcpy(filename, name);
    SmackSoundUseMSS(AIL_dig_driver, 60);

    if (sound_flag == 1)
    {
        flags = 0xfe040;
    }
    else
    {
        flags = 0;
    }

    flags |= user_flags;

    smk = SmackOpen(filename, flags, -1);
    if (smk == 0)
    {
        if (secondary_drive_path[0] == 0)
        {
            return 0;
        }


        strcpy(filename, secondary_drive_path);
        strcat(filename, name);
        smk = SmackOpen(filename, flags, -1);
    }


    if (smk != 0 && sound_flag == 1)
    {
        SmackVolumePan(smk, 1, 0x8000, 0x8000);
    }


    if (smk == 0)
    {
        return 0;
    }
    return 1;
}
void Set_Smacker_Animation_Frame(int frame_num)
{

}
int Get_Smacker_Animation_Height(void)
{
    if (smk == 0)
        return 0;
    return smk->Height;
}
int Get_Smacker_Animation_Width(void)
{
    if (smk == 0)
        return 0;
    return smk->Width;
}
int Get_Smacker_Animation_Total_Frames(void)
{
    if (smk == 0)
        return 0;
    else
        return smk->Frames;

}
int Get_Smacker_Animation_Frame(void)
{
    if (smk == 0)
        return 0;
    else
        return smk->FrameNum;
}
void Draw_Smacker_Animation(int x, int y)
{

    if (smk != 0)
    {

        while (SmackWait(smk));


        if (smk->NewPalette)
        {
            Set_Smacker_Palette();
        }



        SmackToBuffer(smk, x, y, 640, smk->Height, current_video_page, 0);
        SmackDoFrame(smk);


        while (SmackToBufferRect(smk, 0))
        {
            Add_Square_To_Scan_List(smk->LastRectx, smk->LastRecty, smk->LastRectx + smk->LastRectw, smk->LastRecty + smk->LastRecth);
            if (smk->LastRectx == 0 && smk->LastRecty == 0 && smk->LastRectw == smk->Width && smk->LastRecth == smk->Height)
            {
                lastkey = smk->FrameNum + 1;
            }
        }
        if (smk->Frames - 1 != smk->FrameNum)

            SmackNextFrame(smk);
    }
}
void Close_Smacker_Animation(void)
{
    if (smk != 0)
    {
        SmackClose(smk);
        smk = 0; }
}

void Set_Smacker_Palette(void)
{
    int i;
    unsigned char *c;

    c = smk->Palette + 30;
    for (i = 10; i < 246; i++)
    {
        current_palette[i][0] = 1;
        current_palette[i][1] = *c++;
        current_palette[i][2] = *c++;
        current_palette[i][3] = *c++;




    }


}
