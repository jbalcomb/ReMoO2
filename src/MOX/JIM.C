/* JIM.C - background / combat music streams, text-message decoding and the start-up logos (Master of Orion II
   1.31, D:\MOX\JIM.C). Reconstructed from ORION2.EXE; function and variable names are Simtex's (debug info),
   parameter / local names are ours. */
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#pragma pack(1)
struct s_player {                       /* 3753 bytes */
    char f000;
    char name[20];                      /* +0x001 */
    char race_name[19];                 /* +0x015 */
    char personality;                   /* +0x028: 'd' = the debug cheat's target */
    char f029[0x584 - 0x029];
    char contact[8];                    /* +0x584 */
    char f58c[0xea9 - 0x58c];
};

struct s_star {                         /* 113 bytes */
    char name[0x71];                    /* +0x00 (name first) */
};

struct s_settings {
    char f000[0x13];
    unsigned char music_on;             /* +0x13 */
    char f014[0xd2 - 0x14];
    unsigned char language;             /* +0xd2 */
};
#pragma pack()

extern struct s_player *player;
extern struct s_settings settings;
extern short NUM_PLAYERS;
extern struct s_star *star;
extern int stardate;
extern char *mouse_bitm;
extern unsigned char mouse_list_arrow[];
extern char secondary_drive_path[];
extern long *global_screen_seg;

short jim_current_stream = -1;
short jim_fade_music_flag = -1;
short jim_old_music_id = -1;
short jim_old_transition_id = -1;
short logo_mouse_list[6] = { 0, 0, 0, 0, 639, 479 };
short darken_palette_value;

short Check_Release_Version(void);
void PSTRM(long x, long y, long value, char *string);
void Fade_Stream_Down(int ticks);
void Fade_Stream_Up(int ticks);
short Get_Stream_Volume(void);
void Stop_Stream(void);
void Set_Stream_Filename(char *file_name);
void Play_Stream(int entry);
void Loop_Stream(int count);
void Set_Stream_Volume(int volume);
int Is_Stream_Playing(void);
void Mox_Update(void);
void Fade_Down_Background_Music(void);
char *Farload_Data_Static(char *file_name, int entry, char *buffer, int start_rec, int num_recs, int record_size);
void Exit_With_Message(char *message);
char *Technology_Applications_Name(short tech, short player_num);
char *Technology_Fields_Name(short field);
char *Get_Planet_Name(short planet_id);
void Decode_Text_Message(char *text, short player_num, short star_id, short tech, short stat, short other_player,
                         short other_tech, short field, short max_length);
void Decode_Text_Race(char *text, int player_num, int max_length);
void Decode_Text_Race_And_Name(char *text, int player_num, int max_length);
void Decode_Text_Name(char *text, int player_num, int max_length);
void Draw_Picture_To_Bitmap(char *bitmap, char *picture);
void Clear_Mouse_Image(short entry);
void Draw_Bitmap_To_Mouse(short x, short y, char *bitmap, short entry);
void Set_Mouse_List(void *list, short count);
void Set_Refresh_Full(void);
void Set_Refresh_Stencil(void);
void Darken_Palette(short percent);
void Set_Page_Back(void);
void Fill(short x1, short y1, short x2, short y2, short color);
void Copy_Back_To_Off(void);
void Clear_Palette_Changes(short start, short end);
void _TOGGLE_PAGES(void);
int Keyboard_Status(void);
int Read_Key(void);
short Mouse_Button(void);
long DIR(char *pattern, char *file_name);
void Deactivate_Auto_Function(void);
void Clear_Fields(void);
void Set_Page_Off(void);
void Push_Block(long *block);
void Pop_Block(long *block);
int Get_Remaining_Block_Space(long *block);
char *Allocate_Next_Block(long *block, int size);
void Set_File_Animation_Buffer(char *buffer);
void Reset_File_Animation_Buffer(void);
void Open_File_Animation(char *file_name, short entry);
short Get_File_Animation_Total_Frames(void);
short Get_File_Animation_Frame(void);
void Draw_File_Animation(void);
void Draw_File_Animation_Stencil(void);
void Toggle_Pages(void);
void Copy_Off_To_Back(void);
void Fast_Fade_In(void);
void Mark_Time(void);
void Release_Time(short ticks);
void Play_Cinematic(char *name, unsigned int flags, char fade);
short Slow_Fade_In(void);
short Check_For_Simtex_Logo(void);
void Logo_Fade_Out(void);

void Jim_Hot_Key(void)
{
    short i;
    short j;

    if (Check_Release_Version() != 1) {
        PSTRM(0, 0, settings.language, "");
        for (i = 0; i < NUM_PLAYERS; i++)
            if (player[i].personality == 'd')
                for (j = 0; j < NUM_PLAYERS; j++)
                    player[i].contact[j] = 1;
        Fade_Down_Background_Music();
    }
}

void Play_Streaming_Music(short music_id, short transition_id, short loop)
{
    if (settings.music_on != 1)
        return;
    if (music_id != jim_old_music_id) {
        jim_fade_music_flag = 1;
        jim_old_music_id = music_id;
        jim_old_transition_id = transition_id;
    }
    if (jim_fade_music_flag == 1) {
        Fade_Stream_Down(30);
        jim_fade_music_flag = 2;
        return;
    }
    if (jim_fade_music_flag == 2) {
        if (Get_Stream_Volume() != 0)
            return;
        Stop_Stream();
        if (jim_old_music_id > 100) {
            Set_Stream_Filename("STREAMHD.LBX");
            Play_Stream(jim_old_music_id - 100);
        } else {
            Set_Stream_Filename("STREAM.LBX");
            Play_Stream(jim_old_music_id);
        }
        jim_current_stream = jim_old_music_id;
        if (jim_old_transition_id == -1 && loop == 1)
            Loop_Stream(-1);
        Set_Stream_Volume(0);
        Fade_Stream_Up(30);
        if (jim_old_transition_id != -1) {
            jim_fade_music_flag = 3;
            return;
        }
    } else if (jim_fade_music_flag == 3) {
        if (Is_Stream_Playing() != 0)
            return;
        Stop_Stream();
        if (jim_old_transition_id == -2) {
            jim_current_stream = clock() % 3 + 1;
            Set_Stream_Filename("STREAM.LBX");
            Play_Stream(jim_current_stream);
        } else {
            if (jim_old_transition_id > 100) {
                Set_Stream_Filename("STREAMHD.LBX");
                Play_Stream(jim_old_transition_id - 100);
            } else {
                Set_Stream_Filename("STREAM.LBX");
                Play_Stream(jim_old_transition_id);
            }
            jim_current_stream = jim_old_transition_id;
        }
        if (loop == 1)
            Loop_Stream(-1);
        Set_Stream_Volume(0);
        Fade_Stream_Up(30);
    } else {
        return;
    }
    jim_fade_music_flag = 4;
}

void Stop_Background_Music(void)
{
    jim_old_music_id = -1;
    jim_current_stream = -1;
    Set_Stream_Volume(0);
    Stop_Stream();
}

void Play_Background_Music(void)
{
    short volume;

    if (settings.music_on == 1) {
        jim_old_music_id = -1;
        if (jim_current_stream != 1 && jim_current_stream != 2 && jim_current_stream != 3) {
            Fade_Stream_Down(1);
            volume = Get_Stream_Volume();
            while (volume > 0) {
                volume = Get_Stream_Volume();
                Mox_Update();
            }
            Stop_Stream();
            jim_current_stream = clock() % 3 + 1;
            Set_Stream_Filename("STREAM.LBX");
            Play_Stream(jim_current_stream);
            Loop_Stream(-1);
            jim_old_music_id = -1;
            Set_Stream_Volume(0);
            Fade_Stream_Up(30);
        }
    }
}

void Fade_Down_Background_Music(void)
{
    short volume;
    short i;

    if (settings.music_on == 1) {
        jim_old_music_id = -1;
        Fade_Stream_Down(1);
        volume = Get_Stream_Volume();
        i = 0;
        while (volume > 0) {
            volume = Get_Stream_Volume();
            if (i % 18 == 0)
                Mox_Update();
            i++;
        }
        Stop_Stream();
        jim_current_stream = -1;
    }
}

void Play_Combat_Music(void)
{
    short volume;

    if (settings.music_on == 1) {
        jim_old_music_id = -1;
        Fade_Stream_Down(1);
        volume = Get_Stream_Volume();
        while (volume > 0) {
            volume = Get_Stream_Volume();
            Mox_Update();
        }
        Stop_Stream();
        jim_current_stream = clock() % 3 + 4;
        Set_Stream_Filename("STREAM.LBX");
        Play_Stream(jim_current_stream);
        Loop_Stream(-1);
        Set_Stream_Volume(0);
        Fade_Stream_Up(30);
    }
}

void Get_Text_Message(char *file_name, short entry, char *message, short max_length)
{
    short language;
    short length;
    char buffer[100];

    length = settings.language;
    if (length > 5 || length < 0)
        length = 0;
    language = length + entry * 6;
    Mox_Update();
    Farload_Data_Static(file_name, language, buffer, 0, 1, 100);
    Mox_Update();
    length = strlen(buffer);
    if (length >= max_length - 1 || length >= 99) {
        sprintf(buffer, "Message #%d in %s too long (%d).", entry, file_name, length);
        Exit_With_Message(buffer);
    } else {
        strcpy(message, buffer);
    }
}

void Decode_Text_Message(char *text, short player_num, short star_id, short tech, short stat, short other_player,
                         short other_tech, short field, short max_length)
{
    char result[200];
    char word[40];
    short in;
    short out;

    out = 0;
    for (in = 0; in < 200 && text[in] != '\0'; in++) {
        switch ((unsigned char)text[in]) {
        case 0x80:
            result[out] = '\0';
            strcat(result, player[player_num].name);
            out = strlen(result);
            break;
        case 0x86:
            result[out] = '\0';
            strcat(result, player[player_num].race_name);
            out = strlen(result);
            break;
        case 0x81:
            result[out] = '\0';
            strcat(result, star[star_id].name);
            out = strlen(result);
            break;
        case 0x82:
            result[out] = '\0';
            itoa(stat, word, 10);
            strcat(result, word);
            out = strlen(result);
            break;
        case 0x83:
            result[out] = '\0';
            strcpy(word, Technology_Applications_Name(tech, player_num));
            strcat(result, word);
            out = strlen(result);
            break;
        case 0x85:
            result[out] = '\0';
            strcpy(word, Technology_Applications_Name(other_tech, other_player));
            strcat(result, word);
            out = strlen(result);
            break;
        case 0x84:
            result[out] = '\0';
            strcat(result, player[other_player].name);
            out = strlen(result);
            break;
        case 0x87:
            result[out] = '\0';
            strcat(result, player[other_player].race_name);
            out = strlen(result);
            break;
        case 0x88:
            result[out] = '\0';
            {
                int year = stardate / 10;
                int tenth = stardate % 10;

                if (settings.language == 0)
                    sprintf(word, "%d.%d", year, tenth);
                else
                    sprintf(word, "%d,%d", year, tenth);
            }
            strcat(result, word);
            out = strlen(result);
            break;
        case 0x89:
            result[out] = '\0';
            strcpy(word, Technology_Fields_Name(field));
            strcat(result, word);
            out = strlen(result);
            break;
        case 0x8a:
            result[out] = '\0';
            strcpy(word, Get_Planet_Name(star_id));
            strcat(result, word);
            out = strlen(result);
            break;
        default:
            result[out++] = text[in];
            break;
        }
    }
    result[out] = '\0';
    if (strlen(result) >= max_length - 1) {
        sprintf(result, "Decode message too long (%d).\n%s", max_length, text);
        Exit_With_Message(result);
    } else {
        strcpy(text, result);
    }
}

void Decode_Text_Race(char *text, int player_num, int max_length)
{
    Decode_Text_Race_And_Name(text, player_num, max_length);
}

void Decode_Text_Race_And_Name(char *text, int player_num, int max_length)
{
    Decode_Text_Name(text, player_num, max_length);
}

void Decode_Text_Name(char *text, int player_num, int max_length)
{
    Decode_Text_Message(text, player_num, -1, -1, -1, -1, -1, -1, max_length);
}

void Decode_Text_Name_And_Stat(char *text, short player_num, short stat, short max_length)
{
    Decode_Text_Message(text, player_num, -1, -1, stat, -1, -1, -1, max_length);
}

void Decode_Text_Name_And_System(char *text, short player_num, short star_id, short max_length)
{
    Decode_Text_Message(text, player_num, star_id, -1, -1, -1, -1, -1, max_length);
}

void Decode_Text_Name_And_Tech(char *text, short player_num, short tech, short max_length)
{
    Decode_Text_Message(text, player_num, -1, tech, -1, -1, -1, -1, max_length);
}

void Decode_Text_Name_And_Other_Tech(char *text, short player_num, short other_player, short other_tech, short max_length)
{
    Decode_Text_Message(text, player_num, -1, -1, -1, other_player, other_tech, -1, max_length);
}

void Decode_Text_Name_Tech_And_Other_Tech(char *text, short player_num, short other_player, short tech, short other_tech, short max_length)
{
    Decode_Text_Message(text, player_num, -1, tech, -1, other_player, other_tech, -1, max_length);
}

void Decode_Text_Name_And_Name(char *text, short player_num, short other_player, short max_length)
{
    Decode_Text_Message(text, player_num, -1, -1, -1, other_player, -1, -1, max_length);
}

void Decode_Text_Stat(char *text, short stat, short max_length)
{
    Decode_Text_Message(text, -1, -1, -1, stat, -1, -1, -1, max_length);
}

void Decode_Text_System(char *text, short star_id, short max_length)
{
    Decode_Text_Message(text, -1, star_id, -1, -1, -1, -1, -1, max_length);
}

void Decode_Text_Field(char *text, short field, short max_length)
{
    Decode_Text_Message(text, -1, -1, -1, -1, -1, -1, field, max_length);
}

void Decode_Text_Year(char *text, short max_length)
{
    Decode_Text_Message(text, -1, -1, -1, -1, -1, -1, -1, max_length);
}

void Decode_Text_Tech_And_Other_Name(char *text, short player_num, short tech, short other_player, short max_length)
{
    Decode_Text_Message(text, player_num, -1, tech, -1, other_player, -1, -1, max_length);
}

void Bill_Picture_To_Mouse(char *picture)
{
    short mouse_entry;

    Draw_Picture_To_Bitmap(mouse_bitm, picture);
    mouse_entry = 0;
    Clear_Mouse_Image(0);
    Draw_Bitmap_To_Mouse(0, 0, mouse_bitm, mouse_entry);
    Set_Mouse_List(mouse_list_arrow, 1);
}

void Draw_Logos(void)
{
    short skip;
    short done;
    short n_frames;
    short hold;
    char *buffer;

    Deactivate_Auto_Function();
    skip = 0;
    Set_Mouse_List(logo_mouse_list, 1);
    darken_palette_value = 0;
    Clear_Fields();
    Set_Refresh_Stencil();
    Set_Page_Off();
    Fill(0, 0, 639, 479, 0);
    Push_Block(global_screen_seg);
    buffer = Allocate_Next_Block(global_screen_seg, Get_Remaining_Block_Space(global_screen_seg) - 100);
    Set_File_Animation_Buffer(buffer);
    if (Check_For_Simtex_Logo() == 0) {
        Open_File_Animation("logo.LBX", 0);
        Set_Page_Off();
        Darken_Palette(100);
        Set_Mouse_List(logo_mouse_list, 1);
        Clear_Palette_Changes(0, 255);
        Toggle_Pages();
        n_frames = Get_File_Animation_Total_Frames();
        Draw_File_Animation();
        Copy_Off_To_Back();
        Mox_Update();
        Toggle_Pages();
        darken_palette_value = 0;
        skip = Slow_Fade_In();
        hold = 15;
        Set_Mouse_List(logo_mouse_list, 1);
        done = 0;
        while (!done && !skip) {
            Mark_Time();
            if (Keyboard_Status() == 1) {
                done = 1;
                Read_Key();
                skip = done;
            }
            if (Mouse_Button() != 0) {
                skip = 1;
                done = skip;
            }
            if (!done) {
                Set_Page_Off();
                if (Get_File_Animation_Frame() == n_frames) {
                    hold--;
                    if (hold < 1)
                        done = 1;
                } else {
                    Draw_File_Animation();
                }
                Toggle_Pages();
                Mox_Update();
                Release_Time(1);
            }
        }
    } else {
        Play_Cinematic("simtex.lbx", 0, 0);
        Stop_Stream();
        jim_current_stream = -1;
    }
    if (!skip) {
        Logo_Fade_Out();
        Set_Page_Off();
        Fill(0, 0, 639, 479, 0);
        Open_File_Animation("logo.LBX", 1);
        n_frames = Get_File_Animation_Total_Frames();
        Draw_File_Animation();
        Copy_Off_To_Back();
        Mox_Update();
        Toggle_Pages();
        Fast_Fade_In();
        hold = 5;
        Set_Mouse_List(logo_mouse_list, 1);
        done = 0;
        while (!done) {
            Mark_Time();
            if (Keyboard_Status() == 1) {
                done = 1;
                Read_Key();
                skip = done;
            }
            if (Mouse_Button() != 0) {
                done = 1;
                skip = 1;
            }
            if (!done) {
                Set_Page_Off();
                if (Get_File_Animation_Frame() == n_frames) {
                    hold--;
                    if (hold < 1)
                        done = 1;
                } else {
                    Draw_File_Animation_Stencil();
                }
                Toggle_Pages();
                Mox_Update();
                Release_Time(1);
            }
        }
    }
    Pop_Block(global_screen_seg);
    Reset_File_Animation_Buffer();
    Logo_Fade_Out();
    Mox_Update();
    Set_Page_Off();
    Fill(0, 0, 639, 479, 0);
    Copy_Off_To_Back();
    if (!skip)
        Play_Cinematic("intro.lbx", 0, 1);
}

void Logo_Fade_Out(void)
{
    short percent;

    Set_Refresh_Full();
    for (percent = darken_palette_value; percent <= 100; percent += 10) {
        Darken_Palette(percent);
        Mox_Update();
    }
    Set_Page_Back();
    Fill(0, 0, 639, 479, 0);
    Copy_Back_To_Off();
    Clear_Palette_Changes(0, 255);
    _TOGGLE_PAGES();
    Set_Refresh_Stencil();
}

short Slow_Fade_In(void)
{
    short percent;
    short aborted;
    short done;

    aborted = 0;
    Set_Refresh_Full();
    aborted = 0;    /* repeated store: reproduces the original's register choice (refsearch), no natural spelling yet */
    done = 0;
    for (percent = 100; percent >= 0 && !done; percent--) {
        if (Keyboard_Status() == 1) {
            done = 1;
            Read_Key();
            aborted = done;
        }
        if (Mouse_Button() != 0) {
            done = 1;
            aborted = done;
        }
        Darken_Palette(percent);
        Mox_Update();
    }
    Set_Refresh_Stencil();
    if (aborted == 1)
        darken_palette_value = percent;
    return aborted;
}

short Check_For_Simtex_Logo(void)
{
    char found[80];
    char path[80];

    sprintf(path, "%ssimtex.lbx", secondary_drive_path);
    if (DIR("simtex.lbx", found) == 0 && DIR(path, found) == 0)
        return 0;
    return 1;
}
