/* NEWGAME.C - the new game setup screen (Master of Orion II 1.31, D:\MOX\OTHERS\NEWGAME.C).
   Reconstructed from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */
extern unsigned char settings[];
extern char RACEOPT_LBX[];
extern char NEWGAME_LBX[];
extern char *screen_seg;
extern char mouse_list_blank[];
char *background_seg;
char *button_seg;
char *cancel_button_seg;
char *newgame_accept_button_seg;
unsigned char color_ken[8];
static char *anims[7];
char *gal_size_anims[4];
char *tech_level_anims[3];
char *num_players_anims[7];
char *gal_age_anims[3];
char *difficulty_anims[5];
static char *diff_button_strings[5];
static short fields[10];
short g_x = 15;
short g_y = 5;
static char strings_been_loaded = 0;
static short gal_age_button_variable;
static short xenon_attacks_button_variable;
static short combat_button_variable;
static short gal_size_button_variable;
static short diff_button_variable;
static short civ_button_variable;
static short random_events_button_variable;
static short opp_button_variable;
extern char mouse_list_arrow[];
static char *combat_button_strings[2];
static char *gal_size_button_strings[4];
static char *gal_age_button_strings[3];
static char *civ_button_strings[3];
static char *opp_button_strings[7];
static char hack_msg[20];

extern char *star, *planet, *colony, *ship, *leaders;
struct s_player {
    char f00[0x28];
    unsigned char f28;
    char f29[0xea9 - 0x29];
};
extern struct s_player *player;
extern char color_flag[];
extern char race_flag[];
extern short current_screen;
extern short return_screen;
extern char net[];
extern char full_draw;
extern unsigned char game_type;

char *Far_Reload(char *file_name, int entry_num, char *base_seg);
char *Far_Reload_Next(char *file_name, short entry_num, char *base_seg);
void Mox_Update(void);
void Draw(short x, short y, char *pict);
char *E_Strings(short n);
void *memset(void *p, int c, unsigned n);
void Clear_Structure(void *p, int n);
void Set_Mouse_List(struct s_mouse_list *list, short count);
void Load_Palette(short entry, short first, short last);
void Darken_Palette(int percent);
void Clear_Palette_Changes(short first, short last);
void Fast_Fade_In(void);
void Fast_Fade_Out(void);
short Race_Selection_Screen(struct s_player *new_player);
void Evaluate_Click_Thru_Fields(short field);
void Set_New_Game_Screen_Help_List(short civ);
void Set_Refresh_Stencil(void);
void Assign_Auto_Function(void (*function)(void), short delay);
void Deactivate_Help_List(void);
void Deactivate_Auto_Function(void);
void _TOGGLE_PAGES(void);
short Get_Input(void);
void Draw_Newgame_Screen(void);
static void Temps_To_Globals(void);
static void Globals_To_Temps(void);
char *strcpy(char *d, const char *s);
#pragma intrinsic(strcpy)
void Clear_Fields(void);
void Clear_Click_Thru_Fields(void);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
short Add_Click_Thru_Field(short x1, short y1, short x2, short y2, char **strings, short n_states, short *state, unsigned char box_color, char *hotkey, unsigned short button_sound, short alt_field);
short Add_Radio_Button_Field(short x, short y, char *help, char *pict, short *state, char *help2, short hotkey);
short Add_Continuous_String_Input_Field(short xmin, short ymin, short width, short height, char *string, short max_characters, short fill_color, char *marker_picture, short button_sound, int shadow);
short Add_Button_Field(short x, short y, char *help, char *picture, char *key, short a);
short Add_Hot_Key(char *key);
static void Add_Fields(void);
int sprintf(char *buf, const char *fmt, ...);
void Set_Font_Style_Shadow_Down(short style, unsigned char *colors);
void Set_Font_Style(long style_num, unsigned char *colors);
void Set_Outline_Color(short a, short color);
void Set_Alias_Color(short color);
void Set_Page_Off(void);
void Copy_Off_To_Back(void);
void Fill(short x1, short y1, short x2, short y2, short color);
void Draw_Click_Thru_Fields(void);
static void Draw_Pictures(void);

void Load_New_Game_Strings(void)
{
    short i;

    diff_button_strings[0] = E_Strings(0x221);
    diff_button_strings[1] = E_Strings(0x118);
    diff_button_strings[2] = E_Strings(0xbe);
    diff_button_strings[3] = E_Strings(0x13e);
    diff_button_strings[4] = E_Strings(0x148);
    i = 0;
    gal_size_button_strings[i] = E_Strings(0x1e0);
    if (settings[0xd2] == 4) {
        sprintf(hack_msg, "Piccola");
        gal_size_button_strings[i] = hack_msg;
    }
    i++;
    gal_size_button_strings[i++] = E_Strings(0x173);
    if (settings[0xd2] == 2) {
        sprintf(hack_msg, "%sen", E_Strings(0x173));
        gal_size_button_strings[i] = hack_msg;
    } else if (settings[0xd2] == 4) {
        sprintf(hack_msg, "Media");
        gal_size_button_strings[i] = hack_msg;
    }
    gal_size_button_strings[i] = E_Strings(0x168);
    i++;
    gal_size_button_strings[i] = E_Strings(0x143);
    gal_age_button_strings[0] = E_Strings(0x179);
    gal_age_button_strings[1] = E_Strings(0xbe);
    gal_age_button_strings[2] = E_Strings(0x192);
    combat_button_strings[0] = E_Strings(0x1f7);
    combat_button_strings[1] = E_Strings(0x1f0);
    opp_button_strings[0] = E_Strings(0x94);
    opp_button_strings[1] = E_Strings(0x96);
    opp_button_strings[2] = E_Strings(0x98);
    opp_button_strings[3] = E_Strings(0x9a);
    opp_button_strings[4] = E_Strings(0x9c);
    opp_button_strings[5] = E_Strings(0x9d);
    opp_button_strings[6] = E_Strings(0x9e);
    civ_button_strings[0] = E_Strings(0x1ad);
    civ_button_strings[1] = E_Strings(0xbe);
    civ_button_strings[2] = E_Strings(0xa9);
}

void Reload_Newgame_Screen(void)
{
    int i, entry;

    entry = 1;
    background_seg = Far_Reload(RACEOPT_LBX, 0, screen_seg);
    Mox_Update();
    for (i = 0; i < 3; i++)
        gal_age_anims[i] = Far_Reload_Next(NEWGAME_LBX, i + 1, screen_seg);
    entry += i;
    Mox_Update();
    for (i = 0; i < 5; i++)
        difficulty_anims[i] = Far_Reload_Next(NEWGAME_LBX, entry + i, screen_seg);
    entry += i;
    Mox_Update();
    for (i = 0; i < 4; i++)
        gal_size_anims[i] = Far_Reload_Next(NEWGAME_LBX, entry + i, screen_seg);
    entry += i;
    Mox_Update();
    for (i = 0; i < 7; i++)
        num_players_anims[i] = Far_Reload_Next(NEWGAME_LBX, entry + i, screen_seg);
    entry += i;
    Mox_Update();
    for (i = 0; i < 3; i++)
        tech_level_anims[i] = Far_Reload_Next(NEWGAME_LBX, entry + i, screen_seg);
    Mox_Update();
    entry += i;
    i = 0;
    anims[1] = Far_Reload_Next(NEWGAME_LBX, i + entry, screen_seg);
    i++;
    anims[0] = Far_Reload_Next(NEWGAME_LBX, i + entry, screen_seg);
    i++;
    anims[2] = Far_Reload_Next(NEWGAME_LBX, i + entry, screen_seg);
    i++;
    anims[3] = Far_Reload_Next(NEWGAME_LBX, i + entry, screen_seg);
    i++;
    anims[4] = Far_Reload_Next(NEWGAME_LBX, i + entry, screen_seg);
    i++;
    anims[6] = Far_Reload_Next(NEWGAME_LBX, i + entry, screen_seg);
    i++;
    anims[5] = Far_Reload_Next(NEWGAME_LBX, i + entry, screen_seg);
    Mox_Update();
    Load_New_Game_Strings();
}

static void Draw_Pictures(void)
{
    short i, j;
    char *pic;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            if (j == 1 && i > j)
                continue;
            if (i == 0 && j == 0)
                pic = difficulty_anims[diff_button_variable];
            else if (i == 1 && j == 0)
                pic = gal_size_anims[gal_size_button_variable];
            else if (i == 2 && j == 0)
                pic = gal_age_anims[gal_age_button_variable];
            else if (i == 0 && j == 1)
                pic = num_players_anims[opp_button_variable];
            else if (i == 1 && j == i)
                pic = tech_level_anims[civ_button_variable];
            Draw(g_x + 121 + i * 155, g_y + 119 + j * 140, pic);
        }
    }
}

void Draw_Newgame_Screen(void)
{
    Set_Font_Style_Shadow_Down(4, color_ken);
    Set_Outline_Color(0, 0x40);
    Draw(g_x, g_y, anims[6]);
    Set_Font_Style(2, color_ken);
    Set_Page_Off();
    if (full_draw) {
        Fill(0, 0, 639, 479, 0);
        Draw(0, 0, background_seg);
        Set_Font_Style(3, color_ken);
        Copy_Off_To_Back();
        full_draw = 0;
    }
    Draw_Click_Thru_Fields();
    Draw_Pictures();
    if (game_type == 2)
        Draw(g_x + 217, g_y + 377, anims[5]);
    Set_Font_Style(3, color_ken);
    Set_Alias_Color(0x9a);
}

static void Update_Fields(void)
{
    Clear_Click_Thru_Fields();
    Clear_Fields();
    Add_Fields();
}

/* a setting box: the text strip below cycles through the strings, the picture above is the same button */
#define ADD_SETTING_FIELD(n, x, y, strings, n_states, state, pict_x, pict_y) \
    do { \
        fields[n] = Add_Click_Thru_Field(g_x + (x), g_y + (y), g_x + (x) + 100, g_y + (y) + 20, strings, n_states, \
                                         &state, 0, E_Strings(12), 0, \
                                         Add_Hidden_Field(g_x + (pict_x), g_y + (pict_y), g_x + (pict_x) + 67, \
                                                          g_y + (pict_y) + 65, E_Strings(12), 0)); \
    } while (0)

#define ADD_OPTION_FIELD(y, pict, state) \
    do { \
        Add_Radio_Button_Field(g_x + 380, g_y + (y), E_Strings(12), anims[pict], &state, E_Strings(12), 41); \
    } while (0)

static void Add_Fields(void)
{
    Set_Font_Style(3, color_ken);
    ADD_SETTING_FIELD(0, 105, 204, diff_button_strings, 5, diff_button_variable, 121, 119);
    ADD_SETTING_FIELD(1, 261, 204, gal_size_button_strings, 4, gal_size_button_variable, 276, 119);
    ADD_SETTING_FIELD(2, 417, 204, gal_age_button_strings, 3, gal_age_button_variable, 431, 119);
    ADD_SETTING_FIELD(3, 105, 349, opp_button_strings, 7, opp_button_variable, 121, 259);
    ADD_SETTING_FIELD(5, 261, 349, civ_button_strings, 3, civ_button_variable, 276, 259);
    ADD_OPTION_FIELD(295, 0, random_events_button_variable);
    ADD_OPTION_FIELD(330, 2, xenon_attacks_button_variable);
    ADD_OPTION_FIELD(259, 1, combat_button_variable);
    if (game_type == 2) {
        strcpy(&net[0x1be], (char *)&settings[0x17]);
        Add_Continuous_String_Input_Field(g_x + 225, g_y + 394, 168, 18, &net[0x1be], 8, 0, 0, 0, 0);
    }
    fields[6] = Add_Button_Field(g_x + 100, g_y + 386, E_Strings(12), anims[3], E_Strings(12), 40);
    fields[8] = Add_Button_Field(g_x + 418, g_y + 387, E_Strings(12), anims[4], E_Strings(12), 40);
    fields[7] = Add_Hot_Key(E_Strings(0x87));
}

static void Temps_To_Globals(void)
{
    settings[0xd4] = diff_button_variable;
    settings[0xd6] = gal_size_button_variable;
    settings[0xd7] = gal_age_button_variable;
    settings[0xd5] = opp_button_variable + 2;
    settings[0xd8] = combat_button_variable == 0;
    settings[0xd9] = civ_button_variable;
    settings[2] = random_events_button_variable;
    settings[0xd3] = xenon_attacks_button_variable;
}

static void Globals_To_Temps(void)
{
    diff_button_variable = settings[0xd4];
    gal_size_button_variable = settings[0xd6];
    gal_age_button_variable = settings[0xd7];
    opp_button_variable = settings[0xd5] - 2;
    combat_button_variable = settings[0xd8] == 0;
    civ_button_variable = settings[0xd9];
    random_events_button_variable = settings[2];
    xenon_attacks_button_variable = settings[0xd3];
}

short Newgame_Screen(void)
{
    unsigned char colors[8];
    short k, input, result, done, old_civ;
    int j;

    color_ken[0] = 0x79;
    color_ken[1] = 0x7b;
    color_ken[2] = 0x7a;
    old_civ = civ_button_variable;
    for (k = 3; k < 8; k++)
        color_ken[k] = 0x7c;
    Clear_Structure(star, 0x1fc8);
    Clear_Structure(planet, 0x17e8);
    Clear_Structure(colony, 0x1608a);
    Clear_Structure(ship, 0xfbf4);
    Clear_Structure(player, 0x7548);
    Clear_Structure(leaders, 0xf71);
    Set_Mouse_List(mouse_list_blank, 1);
    Fast_Fade_Out();
    Load_Palette(9, 0, 255);
    result = 0;
    for (j = 0; j < 3; j++)
        colors[j] = j * 2 + 0xa7;
    for (j = 3; j < 8; j++)
        colors[j] = 0;
    if (game_type == 0 || game_type == 1) {
        memset(color_flag, 0, 8);
        memset(race_flag, 0, 14);
    }
    Reload_Newgame_Screen();
    Globals_To_Temps();
    Update_Fields();
    full_draw = 1;
    Set_Refresh_Stencil();
    Set_New_Game_Screen_Help_List(civ_button_variable);
    Assign_Auto_Function(Draw_Newgame_Screen, 2);
    Set_Page_Off();
    Draw_Newgame_Screen();
    Darken_Palette(100);
    Clear_Palette_Changes(0, 255);
    Fast_Fade_In();
    Set_Mouse_List(mouse_list_arrow, 1);
    done = 0;
    while (!done) {
        input = Get_Input();
        Evaluate_Click_Thru_Fields(input);
        if (input == fields[6] || input == fields[7]) {
            current_screen = return_screen;
            done = 1;
        }
        if (input == fields[8]) {
            Temps_To_Globals();
            if (game_type == 1 || game_type == 2 || game_type == 3) {
                if (game_type == 1)
                    current_screen = 16;
                else
                    current_screen = 21;
                result = 1;
                done = result;
            } else {
                result = Race_Selection_Screen(player);
                if (result == 1) {
                    player->f28 = 100;
                    done = 1;
                } else {
                    Reload_Newgame_Screen();
                    Set_Refresh_Stencil();
                    full_draw = 1;
                    Globals_To_Temps();
                    Update_Fields();
                    Assign_Auto_Function(Draw_Newgame_Screen, 2);
                    Set_New_Game_Screen_Help_List(civ_button_variable);
                }
            }
        }
        if (old_civ != civ_button_variable) {
            old_civ = civ_button_variable;
            Set_New_Game_Screen_Help_List(old_civ);
        }
        if (!done) {
            Set_Font_Style(3, color_ken);
            Draw_Newgame_Screen();
            Set_Font_Style(3, color_ken);
            _TOGGLE_PAGES();
        }
    }
    if (result == 1)
        Temps_To_Globals();
    Clear_Fields();
    Clear_Click_Thru_Fields();
    Deactivate_Help_List();
    Deactivate_Auto_Function();
    if (game_type == 2 || game_type == 3)
        strcpy((char *)&settings[0x17], &net[0x1be]);
    return result;
}
