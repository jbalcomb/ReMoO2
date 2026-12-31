/* ERIC.C - small helpers: list searches, a string builder, Max / Min, refresh mode, palette fades, centered
   drawing, pulsing boxes, paragraph centering, random colony / player picks, mind-control checks and the cinematic
   flic players (Master of Orion II 1.31, D:\MOX\OTHERS\ERIC.C). Reconstructed from ORION2.EXE; function and global
   names are Simtex's (debug info), record layouts and member / parameter / local names are ours. */

#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>

#pragma pack(1)
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x000 */
    char f001;
    short planet;                       /* +0x002 */
    char f004[0x13f - 0x004];
    char capitol;                       /* +0x13f */
    char f140[0x169 - 0x140];
};

struct s_planet {                       /* 17 bytes */
    short colony;
    unsigned char star;                 /* +2 */
    char f3[0x11 - 3];
};

struct s_player {                       /* 3753 bytes */
    char f000[0x24];
    char eliminated;                    /* +0x024 */
    char f025[0x8b8 - 0x025];
    char telepathic;                    /* +0x8b8 */
    char f8b9[0xea9 - 0x8b9];
};

struct s_ship {                         /* 129 bytes */
    char f00[0x10];
    unsigned char size;                 /* +0x10 */
    char f11[0x63 - 0x11];
    signed char owner;                  /* +0x63 */
    char status;                        /* +0x64 */
    short location;                     /* +0x65 */
    char f67[0x81 - 0x67];
};

struct s_leader {                       /* 59 bytes */
    char f00[0x23];
    char location_type;                 /* +0x23: 0 = aboard a ship, 1 = at a star */
    char f24[0x35 - 0x24];
    short location;                     /* +0x35: ship or star */
    char busy;                          /* +0x37 */
    char f38;
    char status;                        /* +0x39: 1 = hired */
    signed char owner;                  /* +0x3a */
};

struct s_settings {
    char f000[0x11];
    unsigned char sound_on;             /* +0x11 */
    unsigned char sound_volume;         /* +0x12 */
    unsigned char music_on;             /* +0x13 */
    unsigned char music_volume;         /* +0x14 */
};
#pragma pack()

extern struct s_colony *colony;
extern struct s_planet *planet;
extern struct s_player *player;
extern struct s_ship *ship;
extern struct s_leader *leaders;
extern struct s_settings settings;
extern short NUM_COLONIES, NUM_PLAYERS, current_screen, FULL_DRAW_SCREEN_FLAG;
extern char previous_screen, dont_draw_main_screen_to_back;
extern unsigned char mouse_list_arrow[], mouse_list_none[];
extern long *screen_seg;
extern char MAINPUPS_LBX[], AMEBAFIN_LBX[], PLNTDFIN_LBX[], DIMTVFIN_LBX[];

char *E_Strings(short n);
void Exit_With_Message(char *string);
void Message_Box(char *message);
void Set_Refresh_Full(void);
void Set_Refresh_Differential(void);
void Set_Refresh_Stencil(void);
void Set_Mouse_List(void *list, short count);
short Check_Release_Version(void);
void Darken_Palette(short percent);
void Mox_Update(void);
void Set_Page_Back(void);
void Set_Page_Off(void);
void Fill(short x1, short y1, short x2, short y2, short color);
void Copy_Back_To_Off(void);
void Copy_Off_To_Back(void);
void Clear_Palette_Changes(short start, short end);
void _TOGGLE_PAGES(void);
void Draw(short x, short y, char *picture);
void Remap_Draw(short x, short y, char *picture);
void Draw_No_Glass(int x, int y, char *picture);
void Print_Integer(short x, short y, short n);
void Box(short x1, short y1, short x2, short y2, short color, short fill);
void Cycle_Palette_Color(short color, short r1, short g1, short b1, short r2, short g2, short b2, short step);
void Line(short x1, short y1, short x2, short y2, short color);
short _Get_Paragraph_Max_Height(short width, char *string);
void _Print_Paragraph(short x, short y, short width, char *string, short align);
void Init_Colonies(void);
void Init_Events(void);
int Random(int n);
char Officer_Has_General_Skill(short player_num, short officer, short skill);
char *Far_Reload_Next(char *file_name, int entry_num, long *base_seg);
void Draw_Mini_Main_Screen(void);
void Get_Auto_Function(void (**function)());
void Put_Auto_Function(void (**function)());
void Deactivate_Auto_Function(void);
void Assign_Auto_Function(void (*function)(), short count);
void Push_Block(long *block);
void Pop_Block(long *block);
void Play_Cinematic(char *file_name, short flags, short mode);
short Pick_Random_Colony(short player_num);
void Play_Antaran_Win_Flic(void);

unsigned char fade_percent = 0;
unsigned char fade_speed_in_percent = 10;
char hacky_need_to_fade_to_colony_palette_flag = 0;
short saved_sfx_l = 0;
short saved_music_l = 0;
static clock_t g_old_time;
static clock_t g_time;
long old_cycle;

char Sint_Is_In_List(short value, short *list, unsigned short count)
{
    unsigned short i;

    for (i = 0; i < count; i++) {
        if (list[i] == value)
            return 1;
    }
    return 0;
}

short Get_Sint_Index_From_List(short value, short *list, unsigned short count)
{
    unsigned short i;

    for (i = 0; i < count; i++) {
        if (list[i] == value)
            return i;
    }
    return -1;
}

void String_Builder2(char *dest, short mode, char *format, ...)
{
    char buffer[1000];
    va_list args;

    va_start(args, format);
    if (mode >= 0) {
        if (vsprintf(buffer, format, args) > sizeof(buffer))
            Exit_With_Message(E_Strings(0x198));
        else if (mode == 0)
            strcpy(dest, buffer);
        else
            sprintf(dest, E_Strings(0x47), dest, 13, buffer);
    }
    va_end(args);
}

int Max(int a, int b)
{
    return (a < b) ? b : a;
}

int Min(int a, int b)
{
    return (a > b) ? b : a;
}

void Help(char *message)
{
    Message_Box(message);
}

void Set_Refresh_Mode(unsigned short mode)
{
    switch (mode) {
        case 0:
            Set_Refresh_Full();
            break;
        case 2:
            Set_Refresh_Differential();
            break;
        case 3:
            Set_Refresh_Stencil();
            break;
    }
}

void Set_Fade_Speed_Percent(unsigned char percent)
{
    fade_speed_in_percent = percent;
}

short Get_Fade_Speed_Percent(void)
{
    return fade_speed_in_percent;
}

void Set_Fade_Percent(short percent)
{
    fade_percent = percent;
    if (percent == 0)
        Set_Mouse_List(mouse_list_arrow, 1);
}

short Get_Fade_Percent(void)
{
    return fade_percent;
}

void Fast_Fade_Out(void)
{
    char faded;
    short limit;
    short percent;

    faded = 0;
    if (Check_Release_Version())
        limit = 100;
    else
        limit = 100;
    if (fade_percent == 0) {
        Set_Refresh_Full();
        for (percent = fade_percent; percent <= limit; percent += fade_speed_in_percent) {
            Darken_Palette(percent);
            fade_percent = percent;
            Mox_Update();
            faded = 1;
        }
        if (faded) {
            Set_Page_Back();
            Fill(0, 0, 639, 479, 0);
            Copy_Back_To_Off();
            Clear_Palette_Changes(0, 255);
            _TOGGLE_PAGES();
        }
        Set_Refresh_Stencil();
    }
}

void Fast_Fade_In(void)
{
    short percent;

    if (fade_percent != 0) {
        Set_Refresh_Full();
        for (percent = fade_percent; percent >= 0; percent -= 10) {
            Darken_Palette(percent);
            fade_percent = percent;
            Mox_Update();
        }
    }
    Set_Refresh_Stencil();
}

void Force_Fade_To_Colony_Palette(char flag)
{
    hacky_need_to_fade_to_colony_palette_flag = flag;
}

char Fast_Fade_Out_Needed_For_Colony_Palette(void)
{
    if (hacky_need_to_fade_to_colony_palette_flag)
        return 1;
    switch (current_screen) {
        case 1:
            return !(previous_screen == 25 || previous_screen == 33);
        case 20:
            return previous_screen != 25;
        case 25:
            return !(previous_screen == 1 || previous_screen == 33 || previous_screen == 20);
        case 33:
            return 1;
    }
    return 1;
}

void Draw_Centered(int x, int y, short *picture)
{
    int x1, y1;

    x1 = x - picture[0] / 2;
    y1 = y - picture[1] / 2;
    Draw(x1, y1, (char *)picture);
}

void Remap_Draw_Centered(int x, int y, short *picture)
{
    int x1, y1;

    x1 = x - picture[0] / 2;
    y1 = y - picture[1] / 2;
    Remap_Draw(x1, y1, (char *)picture);
}

void Draw_Bottom_Centered(int x, int y, short *picture)
{
    int x1, y1;

    x1 = x - picture[0] / 2;
    y1 = y - picture[1];
    Draw(x1, y1, (char *)picture);
}

void Draw_Bottom_Centered_No_Glass(int x, int y, short *picture)
{
    x = x - picture[0] / 2;
    Draw_No_Glass(x, y - picture[1], (char *)picture);
}

short Global_Cycler(short period, short count)
{
    return clock() / period % count;
}

void Print_Clicks(void)
{
    g_old_time = g_time;
    g_time = clock();
    Print_Integer(0, 0, (short)g_time - (short)g_old_time);
}

void Pulsing_Box(short x1, short y1, short x2, short y2, short color, short unused, short step)
{
    Box(x1, y1, x2, y2, color, 255);
    Cycle_Palette_Color(255, 19, 16, 9, 32, 40, 21, step);
}

void Pulsing_Rect(short *xs, short *ys, short unused, short step)
{
    short i;

    for (i = 0; i < 4; i++)
        Line(xs[i], ys[i], xs[(i + 1) % 4], ys[(i + 1) % 4], 255);
    Cycle_Palette_Color(255, 19, 16, 9, 32, 40, 21, step);
}

void Eric_Defaults(void)
{
}

void Pulsing_Rect_to_Bitmap(short *xs, short *ys, short unused, short step, char *bitmap)
{
    short i;

    for (i = 0; i < 4; i++) {
    }
    Cycle_Palette_Color(255, 19, 16, 9, 32, 40, 21, step);
}

void Print_Paragraph_Centered_Vertically(short x, int y, short width, unsigned short height, char *string,
                                         short align)
{
    _Print_Paragraph(x, y + height / 2 - _Get_Paragraph_Max_Height(width, string) / 2, width, string, align);
}

void Print_Paragraph_Centered(short x, int y, short width, unsigned short height, char *string)
{
    _Print_Paragraph(x, y + height / 2 - _Get_Paragraph_Max_Height(width, string) / 2, width, string, 2);
}

void Eric_Init(void)
{
    Init_Colonies();
    Init_Events();
}

short Pick_Random_Colony(short player_num)
{
    short pick;
    short n;
    short i;

    pick = -1;
    n = 0;
    for (i = 0; i < NUM_COLONIES; i++) {
        if (colony[i].owner == player_num) {
            n++;
            if (Random(n) == 1)
                pick = i;
        }
    }
    return pick;
}

short Player_Capitol_World(short player_num)
{
    short i;

    for (i = 0; i < NUM_COLONIES; i++) {
        if (colony[i].capitol && colony[i].owner == player_num)
            return i;
    }
    return Pick_Random_Colony(player_num);
}

short Pick_Random_Player(void)
{
    short pick;
    short n;
    short i;

    pick = -1;
    n = 0;
    for (i = 0; i < NUM_PLAYERS; i++) {
        if (player[i].eliminated == 0) {
            n++;
            if (Random(n) == 1)
                pick = i;
        }
    }
    return pick;
}

char *Red_If_Negative_Fmt_String(short value)
{
    if (value >= 0)
        return E_Strings(12);
    return "\x1b" "2";
}

char Player_Has_Leader_With_General_Skill_At_Star(short player_num, short skill, short star_id)
{
    short i;

    for (i = 0; i < 67; i++) {
        if (leaders[i].owner == player_num && leaders[i].status == 1 && leaders[i].busy == 0) {
            if ((leaders[i].location_type == 0 && ship[leaders[i].location].location == star_id) ||
                (leaders[i].location_type == 1 && leaders[i].location == star_id)) {
                if (Officer_Has_General_Skill(player_num, i, skill))
                    return 1;
            }
        }
    }
    return 0;
}

char Player_Has_Ship_Size_Or_Larger_At_Star(short player_num, short size, short star_id)
{
    short i;

    for (i = 0; i < 500; i++) {
        if (ship[i].location == star_id && ship[i].status == 0 && player_num == ship[i].owner &&
            ship[i].size >= size)
            return 1;
    }
    return 0;
}

char Player_Can_Mind_Control_Colony_With_Help(short player_num, short colony_id)
{
    if (!player[player_num].telepathic) {
        Message_Box(E_Strings(0x233));
        return 0;
    }
    if (!Player_Has_Ship_Size_Or_Larger_At_Star(player_num, 2, planet[colony[colony_id].planet].star)) {
        Message_Box(E_Strings(0x24c));
        return 0;
    }
    if (Player_Has_Leader_With_General_Skill_At_Star(colony[colony_id].owner, 0, planet[colony[colony_id].planet].star) ||
        Player_Has_Leader_With_General_Skill_At_Star(colony[colony_id].owner, 0, planet[colony[colony_id].planet].star)) {
        Message_Box(E_Strings(0x200));
        return 0;
    }
    if (player[colony[colony_id].owner].telepathic) {
        Message_Box(E_Strings(0x201));
        return 0;
    }
    return 1;
}

char Player_Can_Mind_Control_Colony(short player_num, short colony_id)
{
    int no_defense;

    if (player[player_num].telepathic &&
        Player_Has_Ship_Size_Or_Larger_At_Star(player_num, 2, planet[colony[colony_id].planet].star)) {
        no_defense = !Player_Has_Leader_With_General_Skill_At_Star(colony[colony_id].owner, 0,
                                                                    planet[colony[colony_id].planet].star) &&
                     !Player_Has_Leader_With_General_Skill_At_Star(colony[colony_id].owner, 0,
                                                                    planet[colony[colony_id].planet].star);
        if (no_defense && !player[colony[colony_id].owner].telepathic)
            return 1;
    }
    return 0;
}

void (*cinematic_saved_autofunction)();

static void Cinematic_Autofunction(void)
{
    short x;
    short y;

    Set_Page_Off();
    x = (640 - ((short *)Far_Reload_Next(MAINPUPS_LBX, 83, screen_seg))[0]) / 2;
    y = (480 - ((short *)Far_Reload_Next(MAINPUPS_LBX, 83, screen_seg))[1]) / 2;
    x += 3;
    FULL_DRAW_SCREEN_FLAG = 1;
    dont_draw_main_screen_to_back = 1;
    Draw_Mini_Main_Screen();
    y++;
    Draw(x, y, Far_Reload_Next(MAINPUPS_LBX, 83, screen_seg));
    Clear_Palette_Changes(0, 255);
}

static void Do_Cinematic_Popup_Setup(void)
{
    Get_Auto_Function(&cinematic_saved_autofunction);
    Deactivate_Auto_Function();
    if (settings.sound_on || settings.music_on) {
        saved_sfx_l = settings.sound_volume;
        saved_music_l = settings.music_volume;
        settings.music_volume = (settings.music_volume >= settings.sound_volume) ? settings.music_volume
                                                                                 : settings.sound_volume;
    } else {
        saved_sfx_l = 0;
        saved_music_l = 0;
    }
    Set_Mouse_List(mouse_list_none, 1);
    Cinematic_Autofunction();
    Assign_Auto_Function(Cinematic_Autofunction, 1);
    Push_Block(screen_seg);
    Copy_Off_To_Back();
}

static void Do_Cinematic_Popup_Cleanup(void)
{
    Set_Mouse_List(mouse_list_arrow, 1);
    Deactivate_Auto_Function();
    Put_Auto_Function(&cinematic_saved_autofunction);
    Pop_Block(screen_seg);
    if (saved_sfx_l || saved_music_l) {
        settings.sound_volume = saved_sfx_l;
        settings.music_volume = saved_music_l;
    }
}

void Play_Amoeba_Flic(void)
{
    Do_Cinematic_Popup_Setup();
    Play_Cinematic(AMEBAFIN_LBX, 0, 0);
    Do_Cinematic_Popup_Cleanup();
}

void Play_Planetary_Destruction_Flic(void)
{
    Do_Cinematic_Popup_Setup();
    Play_Cinematic(PLNTDFIN_LBX, 0, 0);
    Do_Cinematic_Popup_Cleanup();
}

void Play_Dimensional_Portal_Flic(void)
{
    Do_Cinematic_Popup_Setup();
    Play_Cinematic(DIMTVFIN_LBX, 0, 0);
    Do_Cinematic_Popup_Cleanup();
}

void Play_Antarans_Attack_Flic(void)
{
    Do_Cinematic_Popup_Setup();
    Play_Cinematic(E_Strings(0xae), 0, 0);
    Do_Cinematic_Popup_Cleanup();
}

void Play_Take_Orion_Flic(void)
{
    Do_Cinematic_Popup_Setup();
    Play_Cinematic(E_Strings(0x194), 0, 0);
    Do_Cinematic_Popup_Cleanup();
}

void Play_Diplomatic_Win_Flic(void)
{
    Set_Mouse_List(mouse_list_none, 1);
    Play_Cinematic(E_Strings(0x22c), 0, 1);
    Set_Mouse_List(mouse_list_none, 1);
    Play_Cinematic(E_Strings(0x136), 0, 1);
    Set_Mouse_List(mouse_list_arrow, 1);
}

void Play_Normal_Win_Flic(void)
{
    Set_Mouse_List(mouse_list_none, 1);
    Play_Cinematic(E_Strings(0x136), 0x400, 1);
    Set_Mouse_List(mouse_list_arrow, 1);
}

void Play_All_Flics(void)
{
    Play_Antaran_Win_Flic();
}

void Play_Antaran_Win_Flic(void)
{
    Set_Mouse_List(mouse_list_none, 1);
    Play_Cinematic(E_Strings(0xb7), 0x400, 1);
    Set_Mouse_List(mouse_list_none, 1);
    Play_Cinematic(E_Strings(0x136), 0, 1);
    Set_Mouse_List(mouse_list_arrow, 1);
}

void Play_Loose_Flic(void)
{
    Set_Mouse_List(mouse_list_none, 1);
    Play_Cinematic(E_Strings(0x16b), 0, 1);
    Set_Mouse_List(mouse_list_arrow, 1);
}
