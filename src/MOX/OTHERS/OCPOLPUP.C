/* OCPOLPUP.C - the occupation policy popup of a conquered colony (Master of Orion II 1.31, D:\MOX\OTHERS\OCPOLPUP.C).
   Reconstructed from ORION2.EXE; function and variable names are Simtex's (debug info), the engine prototypes are
   Simtex's (farload.c, fonts.c, fields.c, video.c); record fields, parameter and local names are ours. */

struct s_screen_data {                  /* ours: MOX.C's screen_data (10 bytes) */
    short star_num;
    short orbit;
    char f04[6];
};

struct s_planet {                       /* ours: 17-byte planet records */
    short colony;
    char f02[0x11 - 2];
};

struct s_colony {                       /* ours: 361-byte colony records */
    signed char owner;
    char f001[0x12f - 1];
    unsigned char occupation_policy;    /* +0x12f */
    char f130[0x169 - 0x130];
};

struct s_player {
    char f000[0x89f];
    char f89f;                          /* +0x89f: 4 or 5 = no confirmation asked - ours, meaning unknown */
    char f8a0[0xea9 - 0x8a0];
};

extern char COLPUPS_LBX[];
extern char *screen_seg;
extern struct s_screen_data screen_data;
extern struct s_planet *planet;
extern struct s_colony *colony;
extern struct s_player *player;

char *Far_Reload_Next(char *file_name, int entry_num, char *base_seg);
void Set_Font_Style_Shadow_Down(short style_num, unsigned char *colors);
void Copy_Off_To_Back(void);
void Copy_Back_To_Off(void);
void Deactivate_Auto_Function(void);
void Deactivate_Help_List(void);
short Planet_Index(short star_num, short orbit);
short Confirmation_Box(char *message);
char *E_Strings(short string_num);
void Set_Occupation_Policy_Popup_Help_List(void);
void Get_Auto_Function(void (**function)(void));
void Put_Auto_Function(void (**function)(void));

static char *anims[5] = { 0 };
static void (*saved_autofunction)(void);
static short value;

void Load_Oc_Pol_Anims(void)
{
    anims[0] = Far_Reload_Next(COLPUPS_LBX, 0, screen_seg);
    anims[1] = Far_Reload_Next(COLPUPS_LBX, 12, screen_seg);
    anims[2] = Far_Reload_Next(COLPUPS_LBX, 13, screen_seg);
    anims[3] = Far_Reload_Next(COLPUPS_LBX, 14, screen_seg);
    anims[4] = Far_Reload_Next(COLPUPS_LBX, 15, screen_seg);
}

void Occupation_Policy_Popup(void)
{
    unsigned char colors[4] = { 0x9f, 0xa0, 0xa1, 0xa2 };
    int ask;

    value = colony[planet[Planet_Index(screen_data.star_num, screen_data.orbit)].colony].occupation_policy;
    Set_Font_Style_Shadow_Down(1, colors);
    Copy_Off_To_Back();
    Set_Occupation_Policy_Popup_Help_List();
    Get_Auto_Function(&saved_autofunction);
    Deactivate_Auto_Function();
    ask = player[colony[planet[Planet_Index(screen_data.star_num, screen_data.orbit)].colony].owner].f89f != 4
       && player[colony[planet[Planet_Index(screen_data.star_num, screen_data.orbit)].colony].owner].f89f != 5;
    if (ask && Confirmation_Box(E_Strings(180)))
        value = 0;
    else
        value = 3;
    colony[planet[Planet_Index(screen_data.star_num, screen_data.orbit)].colony].occupation_policy = value;
    Deactivate_Help_List();
    Put_Auto_Function(&saved_autofunction);
    Copy_Back_To_Off();
}
