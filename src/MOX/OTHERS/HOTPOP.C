/* HOTPOP.C - the hotseat setup popup: add human players one by one (each picks a race), then begin or cancel
   (Master of Orion II 1.31, D:\MOX\OTHERS\HOTPOP.C). Reconstructed from ORION2.EXE; function and variable names
   are Simtex's (debug info), the engine prototypes are Simtex's; record fields, parameter and local names ours. */

#include <stdio.h>
#include <string.h>

struct s_mouse_list {                   /* fields.c */
    short image_num;
    short center_offset;
    short x1;
    short y1;
    short x2;
    short y2;
};

struct s_picture {                      /* ours: the head of an LBX picture */
    short width;
    short height;
};

struct s_player {                       /* ours */
    char f000[0x28];
    char type;                          /* +0x28: 100 = human */
    char f029[0xea9 - 0x29];
};

extern char *multigm_lbx_name;
extern char *screen_seg;
extern char *global_data_seg;
extern char settings[];                 /* MOX.C; [0xd4..0xd9] = the new game's options, [0xd5] = players - ours */
extern struct s_mouse_list mouse_list_arrow[];
extern short hot_seat_flag;
extern short current_screen;
extern short PLAYER_NUM;
extern unsigned char game_type;
extern struct s_player *player;

char *add_human_seg;
char *grid_background;

char *Far_Reload(char *file_name, int entry_num, char *base_seg);
char *Far_Reload_Next(char *file_name, int entry_num, char *base_seg);
void Fast_Fade_Out(void);
void Fast_Fade_In(void);
void Load_Palette(short entry, short start_color, short end_color);
void Set_Palette_Changes(short start_color, short end_color);
void Clear_Palette_Changes(short start_color, short end_color);
void Refresh_Palette(void);
void Darken_Palette(int percent);
void Set_Mouse_List(struct s_mouse_list *list, short count);
void Set_Page_Off(void);
void Set_Page_Back(void);
void Copy_Back_To_Off(void);
void _TOGGLE_PAGES(void);
void Draw(short x, short y, void *picture);
unsigned char *Font_Colors2(short style, short color1, short color2);
void Set_Font_Style_Shadow_Down(short style_num, unsigned char *colors);
void Print_Integer(short x, short y, long val);
void Clear_Fields(void);
short Add_Button_Field(short xmin, short ymin, char *string, char *pict_seg, char *hotkey, short button_sound);
void Assign_Auto_Function(void (*function_name)(), short delay);
void Deactivate_Auto_Function(void);
short Get_Input(void);
char *H_Message(short n);
short Confirmation_Box(char *message);
void Push_Block(char *block);
void Pop_Block(char *block);
char *Allocate_Next_Block(char *block, int size);
void Clear_Structure(void *structure, int size);
void Copy_Structure(void *destination, void *source, int size);
short Race_Selection_Screen(struct s_player *new_player);
void Set_Hotseat_Setup_Screen_Help_List(short x, short y);
void Init_New_Game(short a, short b, short c, short d, short e, short f);
void Reload_Hotseat_Screen(void);
static void Fade_Into_Hotseat_Screen(void);
void Draw_Hotseat_Screen(void);
static void Init_Hotseat_Screen(short *add_field, short *begin_field, short *cancel_field);

short hotseat_human_players;
char *begin_seg;
char *cancel_seg;
char *hot_pop_background_seg;

void Reload_Hotseat_Screen(void)
{
    grid_background = Far_Reload(multigm_lbx_name, 0, screen_seg);
    hot_pop_background_seg = Far_Reload_Next(multigm_lbx_name, 11, screen_seg);
    add_human_seg = Far_Reload_Next(multigm_lbx_name, 12, screen_seg);
    begin_seg = Far_Reload_Next(multigm_lbx_name, 13, screen_seg);
    cancel_seg = Far_Reload_Next(multigm_lbx_name, 14, screen_seg);
}

static void Fade_Into_Hotseat_Screen(void)
{
    Fast_Fade_Out();
    Load_Palette(11, 0, 255);
    Set_Palette_Changes(0, 255);
    Refresh_Palette();
    Darken_Palette(100);
    Set_Mouse_List(mouse_list_arrow, 1);
    Set_Page_Off();
    Draw(0, 0, grid_background);
    Clear_Palette_Changes(0, 255);
    _TOGGLE_PAGES();
    Fast_Fade_In();
    Set_Page_Back();
    Draw(0, 0, grid_background);
    Copy_Back_To_Off();
}

void Draw_Hotseat_Screen(void)
{
    short y;
    short print_y;
    unsigned char shadow_colors[8];
    short print_x;
    unsigned char highlight_colors[8];
    short x;
    unsigned char normal_colors[8];
    short i;

    x = (640 - ((struct s_picture *)hot_pop_background_seg)->width) / 2;
    y = (480 - ((struct s_picture *)hot_pop_background_seg)->height) / 2;
    for (i = 0; i < 8; i++)
        shadow_colors[i] = 167;
    Draw(x, y, hot_pop_background_seg);
    memcpy(normal_colors, Font_Colors2(1, 154, 156), 8);
    memcpy(highlight_colors, Font_Colors2(1, 154, 159), 8);
    Set_Font_Style_Shadow_Down(1, highlight_colors);
    for (i = 0; i < settings[0xd5]; i++)
    {
        print_x = x + 14;
        print_y = y + 70 + i * 9;
        if (i < hotseat_human_players)
            Set_Font_Style_Shadow_Down(1, highlight_colors);
        else
            Set_Font_Style_Shadow_Down(1, normal_colors);
        Print_Integer(print_x, print_y, i + 1);
    }
}

static void Init_Hotseat_Screen(short *add_field, short *begin_field, short *cancel_field)
{
    short x;
    short y;

    Reload_Hotseat_Screen();
    if (hotseat_human_players > 0)
        Fade_Into_Hotseat_Screen();
    Clear_Fields();
    x = (640 - ((struct s_picture *)hot_pop_background_seg)->width) / 2;
    y = (480 - ((struct s_picture *)hot_pop_background_seg)->height) / 2;
    if (hotseat_human_players < 8)
        *add_field = Add_Button_Field(x + 125, y + 99, "", add_human_seg, "", 40);
    else
        *add_field = -1000;
    *begin_field = Add_Button_Field(x + 125, y + 136, "", begin_seg, "", 40);
    *cancel_field = Add_Button_Field(x + 140, y + 200, "", cancel_seg, "\x1b", 40);
    Assign_Auto_Function(Draw_Hotseat_Screen, 2);
}

void Hotseat_Screen(void)
{
    short y;
    short x;
    short input;
    short cancel_field;
    char message[200];
    short begin_field;
    short done;
    short add_field;
    char computers_word[20];
    char players_word[20];
    short player_num;
    short result;
    struct s_player *new_player;

    hot_seat_flag = 3;
    Init_Hotseat_Screen(&add_field, &begin_field, &cancel_field);
    x = (640 - ((struct s_picture *)hot_pop_background_seg)->width) / 2;
    y = (480 - ((struct s_picture *)hot_pop_background_seg)->height) / 2;
    player_num = 0;
    hotseat_human_players = 0;
    Push_Block(global_data_seg);
    new_player = (struct s_player *)Allocate_Next_Block(global_data_seg, sizeof(struct s_player));
    done = 0;
    Clear_Structure(new_player, sizeof(struct s_player));
    while (done == 0)
    {
        input = Get_Input();
        if (hotseat_human_players == 0)
            input = add_field;
        if (input == cancel_field)
        {
            current_screen = 15;
            done = 1;
        }
        if (input == begin_field)
        {
            if (hotseat_human_players == 1)
            {
                if (Confirmation_Box(H_Message(162)))
                {
                    game_type = 0;
                    done = 2;
                }
                else
                {
                    Set_Page_Back();
                    Draw(0, 0, grid_background);
                    Copy_Back_To_Off();
                }
            }
            else
            {
                if (hotseat_human_players == 1)
                    strcpy(players_word, H_Message(164));
                else
                    strcpy(players_word, H_Message(165));
                if (settings[0xd5] - hotseat_human_players == 1)
                    strcpy(computers_word, H_Message(164));
                else
                    strcpy(computers_word, H_Message(165));
                sprintf(message, H_Message(163), hotseat_human_players, players_word,
                        settings[0xd5] - hotseat_human_players, computers_word);
                if (Confirmation_Box(message))
                    done = 2;
                else
                {
                    Set_Page_Back();
                    Draw(0, 0, grid_background);
                    Copy_Back_To_Off();
                }
            }
        }
        if (input == add_field)
        {
            PLAYER_NUM = player_num;
            result = Race_Selection_Screen(new_player);
            Set_Hotseat_Setup_Screen_Help_List(x, y);
            if (result != 0)
            {
                Copy_Structure(&player[player_num], new_player, sizeof(struct s_player));
                player[player_num].type = 100;
                player_num++;
                hotseat_human_players++;
            }
            else if (result == 0 && hotseat_human_players == 0)
            {
                done = 1;
                current_screen = 15;
            }
            Init_Hotseat_Screen(&add_field, &begin_field, &cancel_field);
            if (settings[0xd5] == hotseat_human_players)
                done = 2;
        }
        if (done == 0)
        {
            Set_Page_Off();
            Draw_Hotseat_Screen();
            _TOGGLE_PAGES();
        }
    }
    Clear_Fields();
    Pop_Block(global_data_seg);
    Deactivate_Auto_Function();
    if (done == 2)
    {
        Init_New_Game(settings[0xd4], settings[0xd6], settings[0xd7], settings[0xd5], settings[0xd8], settings[0xd9]);
        current_screen = 17;
    }
}
