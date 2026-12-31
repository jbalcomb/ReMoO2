/* COLLAND.C - the colony landing screen: colony pods land (animation with sounds), then the planet's data is
   printed (Master of Orion II 1.31, D:\MOX\OTHERS\COLLAND.C). Reconstructed from ORION2.EXE; function and variable
   names are Simtex's (debug info), record layouts and parameter / local names ours. */

#include <stdio.h>

#pragma pack(1)
struct s_animation_header {
    short ddx;
    short ddy;
    short current_frame;
    short total_frames;
};

struct s_planet {                       /* 17 bytes */
    short colony;                       /* +0x0 */
    unsigned char star;                 /* +0x2 */
    unsigned char orbit;                /* +0x3 */
    unsigned char type;                 /* +0x4: 3 = asteroids */
    unsigned char size;                 /* +0x5 */
    unsigned char gravity;              /* +0x6 */
    char f7;
    unsigned char climate;              /* +0x8 */
    char f9;
    unsigned char minerals;             /* +0xa */
    char fb[4];
    signed char special;                /* +0xf */
    char f10;
};

struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01;
    short planet;                       /* +0x02 */
    char f04[0xe2 - 4];
    unsigned char climate;              /* +0xe2 */
    char fe3[0x12f - 0xe3];
    char f12f;                          /* +0x12f */
    char f130[0x169 - 0x130];
};

struct s_player {                       /* 3753 bytes */
    char f000[0x15];
    char race_name[0xea9 - 0x15];       /* +0x15 */
};
#pragma pack()

static int pod1l_sfx;
static int pod2d_sfx;
static struct s_animation_header *l_anims;
static int pod1d_sfx;
static int pod2l_sfx;
static short fields;

extern struct s_planet *planet;
extern struct s_colony *colony;
extern struct s_player *player;
extern char *screen_seg;
extern char COLONY_LBX[];
extern char full_draw;
extern int planet_handle;
extern int star_handle;
extern int orbit_n;
extern int colony_handle;
extern int sys_disp_star_handle;
extern char using_colony_screen_palette;
extern char valid_colony;
extern char drawing_display;
extern short screen_data[];
extern char settings[];
extern short PLAYER_NUM;
extern short current_screen;
extern char *planet_climate_string[];
extern char *planet_size_string[];
extern char *mineral_class_string[];
extern char *planet_gravity_string[];
extern char *planet_special_string[];

char *E_Strings(short string_num);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
char *Far_Reload_Next(char *file_name, int entry_num, char *base_seg);
void Clear_Fields(void);
void Set_Page_Off(void);
void Fill(short x1, short y1, short x2, short y2, short color);
void *C_Anims(short n);
void Draw(short x, short y, void *pict);
void Set_Colony_Font_To(char style);
char *Get_Planet_Name(short planet_id);
void Print_Centered(short x, short y, char *string);
void Print(short x, short y, char *string);
void _Print_Paragraph(short x, short y, short max_width, char *string, short print_type);
void Copy_Off_To_Back(void);
void Set_Refresh_Stencil(void);
int Mox_Play_Sound(short sound);
void Fadeout_Sound(int s, int dec_val);
short Planet_Max_Population_For_Player(struct s_planet *p, short player_num);
void Set_Colony_Font(void);
void Load_Colony_Screen_Seg(void);
void Clip_Off(void);
short Planet_Index(short star_id, short orbit);
void Load_Local_Colony_Anims(void);
char Fast_Fade_Out_Needed_For_Colony_Palette(void);
void Fast_Fade_Out(void);
void Update_Colony_Palette(void);
void Darken_Palette(int percent);
void Clear_Palette_Changes(short start_color, short end_color);
void Refresh_Palette(void);
void Reset_Field_Arrays(void);
void Get_Auto_Function(void (**function)(void));
void Assign_Auto_Function(void (*function_name)(), short delay);
void Put_Auto_Function(void (**function)(void));
void Deactivate_Auto_Function(void);
void Fast_Fade_In(void);
short Sum_Colonists(short colony_id, short a, short b, short c, short d, short e);
void Occupation_Policy_Popup(void);
void Col_Calc_Wrapper(short colony_id);
void Mark_Time(void);
void _TOGGLE_PAGES(void);
short Get_Input(void);
short Scan_Input(void);
void Release_Time(short ticks);
void Reset_Field_Mode(void);
short N_Colonies_And_Outposts_At_Star(short star_id);
short Star_Name_Popup_Screen_Center_X(void);
short Star_Name_Popup_Screen_Center_Y(void);
void Change_Star_Name_Popup(short x, short y, short star_id, short flag);

static void Draw_Colony_Landing_Screen(void);
static void Print_Planet_Data(short planet_id);

static void Add_Fields(void)
{
    fields = Add_Hidden_Field(0, 0, 639, 479, E_Strings(12), 0);
}

static void Load_Landing_Anims(void)
{
    l_anims = (struct s_animation_header *)Far_Reload_Next(COLONY_LBX, 6, screen_seg);
}

static void Update_Fields(void)
{
    Clear_Fields();
    fields = Add_Hidden_Field(0, 0, 639, 479, E_Strings(12), 0);
}

static void Draw_Colony_Landing_Screen(void)
{
    char buffer[500];
    short frame;

    Set_Page_Off();
    if (full_draw) {
        Fill(0, 0, 639, 479, 0);
        Draw(0, 0, C_Anims(1));
        Draw(0, 0, C_Anims(0));
        Set_Colony_Font_To(4);
        sprintf(buffer, E_Strings(229), Get_Planet_Name(planet_handle));
        Print_Centered(319, 10, buffer);
    }
    if (full_draw) {
        Copy_Off_To_Back();
        Set_Refresh_Stencil();
        full_draw = 0;
    }
    Draw(0, 0, l_anims);
    frame = l_anims->current_frame;
    if (frame >= (short)(l_anims->total_frames - 1) - 1) Print_Planet_Data(planet_handle);
    if (frame == 1) {
        pod1d_sfx = Mox_Play_Sound(58);
    } else if (frame == 2) {
        pod2d_sfx = Mox_Play_Sound(58);
    } else if (frame == 57) {
        Fadeout_Sound(pod1d_sfx, 2);
        pod1l_sfx = Mox_Play_Sound(57);
    } else if (frame == 62) {
        Fadeout_Sound(pod2d_sfx, 2);
        pod2l_sfx = Mox_Play_Sound(57);
    }
}

static void Print_Planet_Data(short planet_id)
{
    char buffer[500];
    short line;
    int colony_id;
    struct s_planet *p;

    Set_Colony_Font_To(4);
    line = 0;
    if (planet[planet_id].colony == -1) {
        sprintf(buffer, E_Strings(70), Get_Planet_Name(planet_id));
    } else {
        sprintf(buffer, E_Strings(40), Get_Planet_Name(planet_id),
                player[colony[planet[planet_id].colony].owner].race_name);
    }
    Print(20, (line + 2) * 20, buffer);
    line++;
    p = &planet[planet_id];
    colony_id = planet[planet_id].colony;
    if (colony_id != -1) {
        if (settings[210] == 4) {
            sprintf(buffer, "%s, %s", planet_size_string[p->size], planet_climate_string[colony[colony_id].climate]);
        } else {
            sprintf(buffer, E_Strings(45), planet_size_string[p->size], planet_climate_string[colony[colony_id].climate]);
        }
    } else if (p->type == 3) {
        if (settings[210] == 4) {
            sprintf(buffer, "%s, %s", planet_size_string[p->size], planet_climate_string[p->climate]);
        } else {
            sprintf(buffer, E_Strings(45), planet_size_string[planet[planet_id].size], planet_climate_string[p->climate]);
        }
    } else {
        sprintf(buffer, E_Strings(306));
        Print(20, (line + 2) * 20, buffer);
        return;
    }
    _Print_Paragraph(20, (line + 2) * 20, 619, buffer, 0);
    line++;
    sprintf(buffer, E_Strings(31), Planet_Max_Population_For_Player(&planet[planet_id], PLAYER_NUM));
    Print(20, (line + 2) * 20, buffer);
    line++;
    sprintf(buffer, E_Strings(374), mineral_class_string[planet[planet_id].minerals]);
    Print(20, (line + 2) * 20, buffer);
    line++;
    Print(20, (line + 2) * 20, planet_gravity_string[planet[planet_id].gravity]);
    line++;
    if (planet[planet_id].special != 0) {
        sprintf(buffer, E_Strings(70), planet_special_string[planet[planet_id].special]);
        _Print_Paragraph(20, (line + 2) * 20, 619, buffer, 0);
    }
}

void Colony_Landing_Screen(void)
{
    void (*af)(void);
    short input;

    Set_Colony_Font();
    Load_Colony_Screen_Seg();
    Clip_Off();
    star_handle = screen_data[0];
    orbit_n = screen_data[1];
    using_colony_screen_palette = 1;
    planet_handle = Planet_Index(star_handle, orbit_n);
    valid_colony = 1;
    colony_handle = planet[planet_handle].colony;
    sys_disp_star_handle = star_handle;
    drawing_display = 0;
    l_anims = (struct s_animation_header *)Far_Reload_Next(COLONY_LBX, 6, screen_seg);
    Load_Local_Colony_Anims();
    if (Fast_Fade_Out_Needed_For_Colony_Palette()) {
        Fast_Fade_Out();
        Fill(0, 0, 639, 479, 0);
        Update_Colony_Palette();
    }
    if (Fast_Fade_Out_Needed_For_Colony_Palette()) {
        Darken_Palette(100);
        Clear_Palette_Changes(0, 255);
    }
    Refresh_Palette();
    Reset_Field_Arrays();
    Clear_Fields();
    Add_Fields();
    full_draw = 1;
    Get_Auto_Function(&af);
    Assign_Auto_Function(Draw_Colony_Landing_Screen, 1);
    Draw_Colony_Landing_Screen();
    Fast_Fade_In();
    Set_Refresh_Stencil();
    if (colony[colony_handle].f12f == 4 && (char)(Sum_Colonists(colony_handle, -1, -1, -1, -1, 1) != 0)) {
        Occupation_Policy_Popup();
        Col_Calc_Wrapper(colony_handle);
    }
    input = 0;
    do {
        Mark_Time();
        Clear_Fields();
        Add_Fields();
        Draw_Colony_Landing_Screen();
        if (l_anims->current_frame == l_anims->total_frames) _TOGGLE_PAGES();
        else
        _TOGGLE_PAGES();
        input = Get_Input();
        Scan_Input();
        Release_Time(1);
    } while (input == 0);
    Reset_Field_Mode();
    Clear_Fields();
    Deactivate_Auto_Function();
    Fadeout_Sound(pod1d_sfx, 10);
    Fadeout_Sound(pod2d_sfx, 10);
    Fadeout_Sound(pod1l_sfx, 10);
    Fadeout_Sound(pod2l_sfx, 10);
    if (N_Colonies_And_Outposts_At_Star(planet[colony[colony_handle].planet].star) == 1 && settings[6] != 0) {
        Change_Star_Name_Popup(Star_Name_Popup_Screen_Center_X(), Star_Name_Popup_Screen_Center_Y(),
                               planet[colony[colony_handle].planet].star, 1);
    }
    Put_Auto_Function(&af);
    using_colony_screen_palette = 0;
    current_screen = 1;
}
