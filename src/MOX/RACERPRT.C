/* RACERPRT.C - the race report screen: an opponent's portrait, banner, personality / objective, spies, allies and
   wars, over the tech review subscreen (Master of Orion II 1.31, D:\MOX\RACERPRT.C). Reconstructed from
   ORION2.EXE; function and variable names are Simtex's (debug info), record fields, parameter and local names
   ours. */

#include <stdio.h>
#include <string.h>

struct s_player {                       /* 3753 bytes (ours) */
    char f000;
    char pname[0x14];                   /* +0x01 */
    char name[0x25 - 0x15];             /* +0x15 */
    unsigned char race;                 /* +0x25 */
    unsigned char color;                /* +0x26 */
    unsigned char personality;          /* +0x27 */
    unsigned char objective;            /* +0x28 */
    char f029[0x627 - 0x29];
    signed char treaty[8];              /* +0x627 */
    char f62f[0xea9 - 0x62f];
};

struct s_icon_def {                     /* 14 bytes (RACESCRN) */
    short x, y, f4, f6, f8;
    void (*callback)(void);             /* +0x0a */
};

struct s_icon_group {                   /* 32 bytes (RACESCRN) */
    char f00[0x20];
};

extern struct s_player *player;
extern struct s_player *cur_plyr_ptr;
extern short PLAYER_NUM;
extern short NUM_PLAYERS;
extern short FULL_DRAW_SCREEN_FLAG;
extern short g_exit_field;
extern char first_time;
extern char *screen_seg;
extern char *personality_labels[];
extern char *objective_labels[];
extern unsigned char banner_color_high[];
extern unsigned char banner_color_low[];

void Set_Paragraph_Integer_Pointer(unsigned short n, int *p);
void Clear_Fields(void);
void Report_Help(void);
void Enable_Draw_All_Fields(void);
void Mox_Update(void);
char *Far_Reload(char *file_name, short entry_num, char *base_seg);
char *Far_Reload_Next(char *file_name, short entry_num, char *base_seg);
short Get_Their_Spy_Number(short player_num, short other);
void Setup_Icon_Group_Data(struct s_icon_group *g, struct s_icon_def *def, short count, char *pict,
                           char *bitmap);
void Get_Text_Message(char *file_name, short entry, char *message, short max_length);
short Add_Button_Field(short x, short y, char *help, char *picture, char *key, short a);
void Clear_Fields_Above(short field);
void Set_Page_Off(void);
void Fill(short x1, short y1, short x2, short y2, short color);
void Tri_Interlaced_Fill(short x1, short y1, short x2, short y2, short a, short b, short color);
void Draw(short x, short y, char *pict);
void Turn_Off_Palettes(short start_color, short end_color);
void Box(short x, short y, short w, short h, short a, short color);
void Set_Font_Style(long style_num, unsigned char *colors);
void Squeeze_Paragraph_Centered(short x, short y, short w, short h, char *text, short j);
void Draw_Icon_Group(struct s_icon_group *g);
void Decode_Text_Stat(char *text, short stat, short max_length);
void Squeeze_Centered_Print(short x, short y, char *s, short w);
void Squeeze_Formatted_Paragraph_Centered(short x, short y, short w, short h, char *text, short j);
void Copy_Off_To_Back(void);
void Fast_Fade_In(void);
void Fast_Fade_Out(void);
void Mark_Block(char *block);
void Release_Block(char *block);
short _Tech_Review_Subscreen(char **pics, short field, short player_num);

char TREATIES_FMT[] = "%s\n%s\n%s\n%s";
char PERSONALITY_FMT[] = "%s\r%s";
unsigned char report_normal_color[8] = { 0x14, 0xb9, 0xb8, 0xb6, 0xb8, 0xb9, 0xb9, 0xba };
char race_report_jim_hack = 0;
static struct s_icon_def spy_group_data = { 24, 216, 187, 239, 24, 0 };

void Race_Report_Screen(short player_num)
{
    char treaties[256];
    char personality[128];
    int par;
    int color;
    char wars[128];
    char text2[40];
    char text1[40];
    char *pics[10];
    struct s_icon_group spies;
    char *race_pic;
    char allies[128];
    short n_wars;
    unsigned short n_spies;
    unsigned short i;
    short n_allies;
    char *spy_pic;
    unsigned short t;
    short choice;

    cur_plyr_ptr = &player[player_num];
    if ((cur_plyr_ptr->objective != 100 ? 1 : 0))
        sprintf(personality, PERSONALITY_FMT, personality_labels[cur_plyr_ptr->personality],
                objective_labels[cur_plyr_ptr->objective]);
    else
        strcpy(personality, personality_labels[cur_plyr_ptr->personality]);
    Set_Paragraph_Integer_Pointer(0, &par);
    Clear_Fields();
    Report_Help();
    Enable_Draw_All_Fields();
    Mox_Update();
    race_pic = Far_Reload("races.lbx", cur_plyr_ptr->race + 0x20, screen_seg);
    spy_pic = Far_Reload_Next("races.lbx", player[player_num].race + 0x2e, screen_seg);
    Mox_Update();
    for (i = 0; i < 10; i++) {
        pics[i] = Far_Reload_Next("racerprt.lbx", i, screen_seg);
        Mox_Update();
    }
    n_spies = Get_Their_Spy_Number(player_num, PLAYER_NUM);
    Setup_Icon_Group_Data(&spies, &spy_group_data, n_spies, spy_pic, 0);
    allies[0] = 0;
    wars[0] = 0;
    i = 0;
    n_wars = 0;
    n_allies = 0;
    while (i < NUM_PLAYERS) {
        if (i != player_num) {
            t = cur_plyr_ptr->treaty[i];
            if (t == 2) {
                strcat(allies, player[i].name);
                strcat(allies, "\n");
                n_allies++;
            } else if (t >= 4) {
                strcat(wars, player[i].name);
                strcat(wars, "\n");
                n_wars++;
            }
        }
        i++;
    }
    if (n_allies == 0) {
        Get_Text_Message("billtext.lbx", 0x1d, allies, 40);
        strcat(allies, "\n");
    }
    if (n_wars == 0) {
        Get_Text_Message("billtext.lbx", 0x1e, wars, 40);
        strcat(wars, "\n");
    }
    Mox_Update();
    Get_Text_Message("billtext.lbx", 0x1f, text1, 40);
    Get_Text_Message("billtext.lbx", 0x20, text2, 40);
    Mox_Update();
    sprintf(treaties, TREATIES_FMT, text1, allies, text2, wars);
    g_exit_field = Add_Button_Field(0x216, 0x1b1, "", pics[1], "\x1b", 0x28);
    first_time = 1;
    do {
        if (FULL_DRAW_SCREEN_FLAG == 1)
            Clear_Fields_Above(g_exit_field);
        FULL_DRAW_SCREEN_FLAG = 0;
        Set_Page_Off();
        Fill(0, 0, 0x27f, 0x1df, 0);
        Tri_Interlaced_Fill(0xd4, 0x17, 0x26c, 0x1c9, 0xb2, 0xb3, 0xb3);
        Draw(0, 0, pics[0]);
        if (first_time)
            Turn_Off_Palettes(0, 0xff);
        Draw(0x46, 0x1c, race_pic);
        Box(0x46, 0x1c, 0x4c, 0x58, 1, banner_color_high[player[player_num].color]);
        Mox_Update();
        color = player[player_num].color;
        Box(0x47, 0x1d, 0x4a, 0x56, 1, banner_color_low[color]);
        Set_Font_Style(3, report_normal_color);
        Squeeze_Paragraph_Centered(0x2a, 0x87, 0x80, 0x1a, cur_plyr_ptr->pname, 2);
        Set_Font_Style(4, report_normal_color);
        Squeeze_Paragraph_Centered(0x18, 0xa7, 0xa4, 0x2a, personality, 2);
        if (n_spies > 0) {
            Draw_Icon_Group(&spies);
            Set_Font_Style(2, report_normal_color);
            if (n_spies > 1) {
                Get_Text_Message("billtext.lbx", 0x4a, text1, 40);
                Decode_Text_Stat(text1, n_spies, 40);
            } else {
                Get_Text_Message("billtext.lbx", 0x4b, text1, 40);
            }
            Squeeze_Centered_Print(0x18, 0xde, text1, 0xa4);
        } else {
            Set_Font_Style(3, report_normal_color);
            Get_Text_Message("billtext.lbx", 0x1c, text1, 40);
            Squeeze_Centered_Print(0x18, 0xde, text1, 0xa4);
        }
        Mox_Update();
        Set_Font_Style(4, report_normal_color);
        Squeeze_Formatted_Paragraph_Centered(0x18, 0x123, 0xa4, 0xaa, treaties, 2);
        Copy_Off_To_Back();
        Fast_Fade_In();
        first_time = 0;
        race_report_jim_hack = 1;
        Mark_Block(screen_seg);
        choice = _Tech_Review_Subscreen(&pics[2], g_exit_field + 1, player_num);
        Release_Block(screen_seg);
        Mox_Update();
        race_report_jim_hack = 0;
    } while (choice != g_exit_field);
    Fast_Fade_Out();
    cur_plyr_ptr = &player[PLAYER_NUM];
}
