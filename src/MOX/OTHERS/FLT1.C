/* FLT1.C - fleet screen (Master of Orion II 1.31, D:\MOX\OTHERS\FLT1.C). Draft reconstructed from ORION2.EXE:
   function and global names are Simtex's (debug info), the rest ours. */

#include <stdio.h>
#include <string.h>

#pragma pack(1)
struct s_big_icon {                     /* 13 bytes */
    char f00[4];
    char selected;                      /* +0x04 */
    short x;                            /* +0x05 */
    short y;                            /* +0x07 */
    short field;                        /* +0x09 */
    short ship;                         /* +0x0b */
};
struct s_ship {                         /* 129 bytes */
    char name[0x10];                    /* +0x00 */
    char f10[3];
    unsigned char drive;                /* +0x13 */
    char f14;
    unsigned char computer;             /* +0x15 */
    unsigned char armor;                /* +0x16 */
    char specials[0x1c - 0x17];         /* +0x17: bit field */
    struct {
        short type;
        char f2[6];
    } weapon[8];                        /* +0x1c */
    char f5c;
    signed char original_owner;         /* +0x5d (ours) */
    char f5e[0x63 - 0x5e];
    signed char owner;                  /* +0x63 */
    char f64;
    short location;                     /* +0x65 */
    short x;                            /* +0x67 */
    short y;                            /* +0x69 */
    char f6b[0x74 - 0x6b];
    short officer;                      /* +0x74 */
    char f76[0x81 - 0x76];
};
struct s_fl_fuel { char f00[6]; short tech; char f08[2]; };              /* 10 bytes */
struct s_fl_drive { char f00[6]; short tech; char f08[0x2e - 8]; };      /* 46 bytes */
struct s_fl_computer { char f00[6]; short tech; char f08[0x16 - 8]; };   /* 22 bytes */
struct s_fl_armor { char f00[6]; short tech; char f08[0xf - 8]; };       /* 15 bytes */
struct s_fl_weapon { char f00[0xa]; short app; char f0c[0x1c - 0xc]; };  /* 28 bytes */
struct s_fl_special { char f00[6]; short tech; char f08[0x2f - 8]; };    /* 47 bytes */
struct s_fl_tapp {                      /* 13 bytes */
    char *name;
    char f04[9];
};
struct s_leaders {                      /* 59 bytes */
    char f00[0x31];
    unsigned char picture;              /* +0x31 */
    char f32[3];
    short f35;                          /* +0x35 */
    char f37;                           /* +0x37 */
    char f38;
    signed char status;                 /* +0x39 */
    signed char owner;                  /* +0x3a */
};
struct s_star {                         /* 113 bytes */
    char name[0x16];
    unsigned char kind;                 /* +0x16 */
    char f17[0x1f - 0x17];
    char relocation[0x71 - 0x1f];       /* +0x1f: bit per star (ours) */
};
struct s_ship_icon {                    /* 12 bytes */
    short f00;
    short node;                         /* +0x02 */
    char f04[4];
    short x;                            /* +0x08 */
    short y;                            /* +0x0a */
};
struct s_ship_node {                    /* 5 bytes */
    short ship;
    short next;
    signed char selected;               /* +4 */
};
struct s_player {                       /* 3753 bytes */
    char f00[0x15];
    char race_name[0x26 - 0x15];        /* +0x15 (ours) */
    unsigned char color;                /* +0x26 (ours) */
    char f27[0x32 - 0x27];
    long bc;                            /* +0x32 */
    char f36[0xea9 - 0x36];
};
struct s_scroll_bar {
    short f0;
    short f2;
    char f4[2];
    short f6;
    short count;                        /* +8 */
    short fa;
    short top;                          /* +0x0c */
    short fe;
    short f10;                          /* +0x10 */
    short f12;                          /* +0x12 */
    char f14[4];
    char b18;
    char f19;
    char b1a;
};
#pragma pack()

struct s_mouse_list {                   /* fields.c */
    short image_num;
    short center_offset;
    short x1;
    short y1;
    short x2;
    short y2;
};

static char *fleet_lbx_name = "FLEET.LBX";
static struct s_mouse_list mouse_list_from[4] = {
    { 2, 0, 0, 0, 639, 479 }, { 17, 0, 15, 52, 319, 233 },
    { 17, 0, 447, 383, 517, 405 }, { 1, 0, 345, 428, 625, 458 }
};
static struct s_mouse_list mouse_list_to[4] = {
    { 2, 0, 0, 0, 639, 479 }, { 18, 0, 15, 52, 319, 233 },
    { 1, 0, 447, 383, 517, 405 }, { 1, 0, 345, 428, 625, 458 }
};
static struct s_mouse_list mouse_list_all_to[4] = {
    { 2, 0, 0, 0, 639, 479 }, { 16, 0, 15, 52, 319, 233 },
    { 1, 0, 447, 383, 517, 405 }, { 1, 0, 345, 428, 625, 458 }
};
static char *multi_button_combat_seg;
static char *multi_button_support_seg;
static short support_filter_button;
static short combat_filter_button;
static short fleet_screen_bad_ship_id;
static short n_player_ships;
static char merging_relocations;
static char relocate_button_mode;
char skip_draw_fltscrn_ship_pictures;
extern unsigned char big_icon_display_rows;
short *Get_Ship_Id_Picture_Seg(short ship_id);
void Get_Fltscrn_Big_Icon_XY(short n, short *x, short *y);
extern short scanned_big_ship;
static void Draw_Box_Around_Scanned_Ship(short icon);
void Allocate_First_Screen_Seg(short n);
extern char **temp_officers_pict;
extern char *fleet_background_seg;
extern char *up_scroll_button_seg;
extern char *prev_fleet_button_seg;
extern char *next_fleet_button_seg;
extern char *down_scroll_button_seg;
extern char *fleet_all_button_seg;
extern char *relocate_fleet_button_seg;
extern char *scrap_button_seg;
extern char *officers_button_seg;
extern char *fleet_return_button_seg;
static char At_Least_One_Officer(short player_num);
extern short n_big_icons_selected;
extern unsigned char n_fltscrn_rows;
extern short debug_field;
extern short fltscrn_support_button_status;
extern short fltscrn_combat_button_status;
extern short galaxy_map_star_field[];
extern short galaxy_map_grid_field;
short Add_Button_Field(short x, short y, char *help, char *pict, char *key, short a);
short Add_Hidden_Field(short x1, short y1, short x2, short y2, char *help, unsigned short hot);
short Add_Radio_Button_Field(short x, short y, char *help, char *pict, short *state, char *help2, short hotkey);
void Add_Galaxy_Map_Fields_2(short x, short y, short width, short height, short a, short b, short c, short d,
                             short e, short *name_field, short *star_fields, short *grid_field);
void Fleet_Screen_Big_Icon_Fields(short *field, int x, short y, short w, short h);
void Add_Fltscrn_Small_Icon_Fields(void);
extern char *dimmed_all_button_seg;
extern char *dimmed_relocate_button_seg;
extern char *dimmed_scrap_button_seg;
extern char *dimmed_officers_button_seg;
extern short FULL_DRAW_SCREEN_FLAG;
void Fill(short x1, short y1, short x2, short y2, short color);
void Copy_Off_To_Back(void);
extern short galaxy_map_scanned_star;
void Print_Fltscrn_Scanned_Star_Name(void);
void Print_Scanned_Ship_Data(short ship_id);
void Draw_Fltscrn_Ship_Destination_Lines(short mode);
void Draw_Galaxy_Map_Box(char *box, char *frame, short a, short b, short width, short height, short c, short d,
  short e, short f, short g, short h);
short Mouse_Button(void);
short Auto_Input(void);
extern signed char fleet_ship_selection_status;
extern char draw_main_screen_to_back;
extern short scanned_small_ship;
void Print_Galmap_Scanned_Ship(void);
char Draw_Generic_Vertical_Scroll_Bar(struct s_scroll_bar *sb, void (*draw)(void));
extern short fltscrn_stack_owner;
extern char skip_draw_ships;
void Set_Animation_Frame(char *pict, int frame);
extern char add_scrap_button;
extern char add_all_button;
extern char add_officers_button;
extern short multi_colored_line_start;
void Fill_FltScrn_Scroll_Bar(void);
extern char *selected_box_seg;
char Is_Combat_Ship(short ship_num);
void Draw_Damage_Bars(int x, short y, short w, short h, short mode, short ship);
char Star_Has_Relocation(short star_num, short player_num);
short Relocation(short star_num, short player_num);
void Get_Galaxy_Map_Star_XY(short star_num, short x0, short y0, short w, short h, short a, short b, short big, short *px, short *py);
void Draw_Ship_Destination_Line(short x2, short y2, short x, short y, unsigned char *colors);
extern short NUM_STARS;
extern char *screen_seg;
extern struct s_big_icon *fltscrn_big_icon;
extern char *fltscrn_icon_selection_status;
extern char *fltscrn_ship_icon_selection_list;
extern short *officer_id_list;
extern struct s_scroll_bar *scroll_bar;
void Set_Window(short x1, short y1, short x2, short y2);
void Clip_On(void);
void Clip_Off(void);
void Reset_Window(void);
void Line(short x1, short y1, short x2, short y2, short color);
extern char *fleet_scroll_anim_seg;
extern short n_fltscrn_big_icons;
extern struct s_ship *ship;
extern struct s_leaders *leaders;
extern struct s_star *star;
extern char *fleet_galaxy_star_seg[];
extern char draw_fleet_screen_to_back;
extern short current_screen;
extern char *scanned_box_seg;
extern short PLAYER_NUM;
extern struct s_ship_icon ship_icon[];
extern short ship_icon_count;
short Best_Ship_Fuel(short player_num);
char Player_Has_Tech(short tech, short player_num);
void Player_Gets_Tech_App(struct s_player *p, short app);
void Get_LBX_Message(short id, char *buffer);
int Random(int n);
extern char temp_string[];
extern struct s_fl_tapp technology_applications[];
extern struct s_fl_fuel fuel[];
extern struct s_fl_drive drives[];
extern struct s_fl_computer computers[];
extern struct s_fl_armor armor[];
extern struct s_fl_weapon weapons[];
extern struct s_fl_special specials[];
char Player_Has_Colony(short player_num, short star_id);
char Is_Vowel(unsigned char c);
char *Leader_Name(short officer, char full);
void Kill_Ship(short ship_num);
void Do_Player_Colony_Calculations(short player_num);
short XY_To_Star_Id(short x, short y);
static int Get_Scrap_Ship_Value(void);
static void Plunder_Ships_For_Tech(short *ships, short n, unsigned char x);
short Ship_Icon_Ship_Id(short icon);
short Absolute_Location(short location);
void Actual_Star_Id(short star, short *sid);
extern unsigned char g_ship_move_info[16];
extern unsigned char ship_direction_line_green_colors[8];
extern unsigned char ship_direction_line_red_colors[8];
char Enemy_Ship_Heading_Toward_Our_Colony(short node);
static short First_Selected_Ship(void);
extern unsigned char big_icon_display_columns;
extern struct s_ship_node ship_node[];
extern short ship_stack_start[];
extern short small_ship_stack_ptr;
extern short ship_stack_count;
extern struct s_player *player;
extern char *fltscrn_flashing_ship_pict_seg[];
extern char *fltscrn_small_ship_icon_seg[];
extern char *fltscrn_monster_ship_icon[];
extern char *fltscrn_flashing_monster_ship_icon[];
extern short screen_data[];
extern char mouse_list_arrow[];
extern short cur_map_scale;
extern short big_icon_y_offset;
extern unsigned char big_icon_display_max_icons;
extern char drawing_officer_popup;
extern char using_colony_screen_palette;
extern short n_fltscrn_big_icons_added;
extern char galaxy_star_anim_count;
extern char global_var;
extern short return_screen;
extern char reloaded_ship_palette;
void Clear_System_Display_Loaded_Flag(void);
void Assign_Auto_Function(void (*f)(void), short n);
short N_Player_Ships(short player_num);
void Set_Fltscrn_Small_Ship_Icon_XYs(short x1, short y1, short x2, short y2);
void Set_Initial_Stack_Pointer(void);
void Clear_Fields(void);
static void Add_Fleet_Screen_Fields(short *a, short *b, short *c, short *d, short *e, short *f, short *g, short *h, short *i, short *j);
void Set_Fleet_Screen_Help_List(short n);
void Disable_Draw_All_Fields(void);
void Set_Refresh_Stencil(void);
void Fast_Fade_Out(void);
void Load_Palette(short entry, short first, short last);
void Set_Palette_Changes(short start, short end);
void Load_Player_Ship_Palette(short player_num);
void Darken_Palette(short percent);
void Set_Page_Off(void);
void Clear_Palette_Changes(short start, short end);
void _TOGGLE_PAGES(void);
void Fast_Fade_In(void);
void Enable_Draw_All_Fields(void);
void Mark_Time(void);
short Get_Input(void);
short Scan_Input(void);
void Clear_All_Star_Relocations(short player_num);
short Scan_Fltscrn_Big_Icons(short scan, short input, short *a, short *b);
void Deactivate_Help_List(void);
void Detailed_View_Ship(short ship_num);
short Scan_Galaxy_Map_Fields(short scanned, short input, short *star_id, short *star2);
void Set_All_Star_Relocations(short star_id, short player_num);
char Player_Can_Order_Ship(short player_num, char *s);
void Fltscrn_Move_Ships(short star_id);
void Deactivate_Auto_Function(void);
void Move_From_Limbo_To_Pool(void);
void Build_Ship_Icons(void);
void Set_Small_Ship_Stack_Pointer(char n);
void Scroll_Down_One_Item(struct s_scroll_bar *sb);
void Scroll_Up_One_Item(struct s_scroll_bar *sb);
void Fix_Palette(short player_num);
void Release_Time(short n);
short Moveable_Box_Selected(short box);
void Clear_Fleet_Box_Selected_Ship_Status(void);
void Vanish_Fleet_Movement_Box(void);
short Scan_Small_Ship_Icons(short stack_node, short node, short *a, short *b);
void Set_Fltscrn_Big_Icons(short on);
static short N_Fltscrn_Ships_Selected(void);
void Next_Ship_Icon(void);
void Previous_Ship_Icon(void);
short Update_Selection_Flags(void);
static void Star_Relocation(short *from, short *to, short star_id);
char Scrap_Ships(short player_num, short *ships, short n, char confirm);
void Reload_Fleet_Screen(void);
int sprintf(char *buf, const char *fmt, ...);
void Fleet_Screen(void);
extern short big_icon_x_offset;
extern char fix_palette;
extern short system_star_id;
extern char mouse_list_none[];
extern short icon_overlay_x, icon_overlay_y;
extern char refresh_mode;
extern short fleet_box_ship_stack;
extern short old_small_ship_stack_ptr;

char *Allocate_Next_Block(char *block, int size);
int Get_Remaining_Block_Space(char *block);
int Ship_Scrap_Value(struct s_ship *s);
short Get_Vertical_Scroll_Bar_Height(struct s_scroll_bar *s);
char *H_Message(short id);
char User_Box(char *flag, char *text, short type);
void Draw(short x, short y, char *pict);
void Reset_Animation_Frame(char *pict);
char *Far_Reload(char *file_name, int entry_num, char *base_seg);
char *Far_Reload_Next(char *file_name, int entry_num, char *base_seg);
void Get_Technology_From_Scrapped_Ship(struct s_ship *s, short player_num, char verbose);
static char Okay_To_Set_Relocate_Star(short star_id, char verbose);
char Player_Has_Visited(int player_num, short star_id);
char Star_Guarded_By_Monster(short star_id, short *monster);
void Race_Name(short race, char *buf);
char Player_Has_Colony_In_System(short player_num, short star_id);
void Set_Mouse_List(void *list, short count);
void Clear_Star_Relocation(short star_id, short player_num);
short Ship_Owner(short ship_num);
short Test_Bit_Field(char *bits, short bit);
static short F_Ship_Icon_From_Node_Ptr(short node);
short Ship_Stack_Owner(short stack);
short Fltscrn_Ships_To_Be_Displayed(short stack);
void Set_Relocation(short from_star, short player_num, short to_star);
void Overlapped_Ship_Icon_Button(short *icon, short a, short b);
short Ship_Stack_From_Ship_Icon(short icon);
static void Cancel_Star_Relocation(short star_id);
static char Okay_To_Set_Relocate_To_Star(short from_star, short to_star);

void Draw_Fltscrn_Small_Ship_Icons(void);
static void Draw_Fltscrn_Relocation_Lines(short screen);
void Draw_Fltscrn_Big_Ship_Icons(short screen);
void Reload_Small_Ship_Icons(void);

static void Add_Fleet_Screen_Fields(short *relocate, short *scrap, short *ret, short *up, short *down, short *next,
                             short *prev, short *officers, short *all, short *icons)
{
    short y;
    short x;
    short w;
    short name_field;
    short h;

    x = 0x25d;
    y = 0x56;
    w = 0xe;
    h = 0xea;
    if (n_big_icons_selected > 0 && fltscrn_stack_owner == PLAYER_NUM && relocate_button_mode != 1) {
        add_scrap_button = 1;
        *scrap = Add_Button_Field(0x225, 0x17c, "", scrap_button_seg, "S", 0x28);
    } else {
        add_scrap_button = 0;
        *scrap = -1000;
    }
    if (n_fltscrn_big_icons > 0 && fltscrn_stack_owner == PLAYER_NUM && relocate_button_mode != 1) {
        add_all_button = 1;
        *all = Add_Button_Field(0x15c, 0x17c, "", fleet_all_button_seg, "A", 0x28);
    } else {
        add_all_button = 0;
        *all = -1000;
    }
    *ret = Add_Button_Field(0x22c, 0x1ae, "", fleet_return_button_seg, "\x1b", 0x28);
    *up = -1000;
    *down = -1000;
    *prev = -1000;
    *next = -1000;
    if (n_player_ships > 0) {
        if (n_fltscrn_big_icons > 20) {
            *up = Add_Button_Field(0x25e, 0x3b, "", up_scroll_button_seg, "-", 0x28);
            *down = Add_Button_Field(0x25d, 0x145, "", down_scroll_button_seg, "+", 0x28);
        }
        *prev = Add_Button_Field(0x13, 0xf9, "", prev_fleet_button_seg, ",", 0x28);
        *next = Add_Button_Field(0x11b, 0xf9, "", next_fleet_button_seg, ".", 0x28);
    }
    scroll_bar->f12 = *down;
    scroll_bar->f10 = *up;
    if (relocate_button_mode != 2)
        *relocate = Add_Hidden_Field(0x1b9, 0x17c, ((short *)relocate_fleet_button_seg)[0] + 0x1b9,
                                     ((short *)relocate_fleet_button_seg)[1] + 0x17c, "R", 0x29);
    else {
        relocate_button_mode = 2;
        *relocate = 0;
    }
    if (At_Least_One_Officer(PLAYER_NUM)) {
        *officers = Add_Button_Field(0x156, 0x1ae, "", officers_button_seg, "L", 0x28);
        add_officers_button = 1;
    } else {
        *officers = Add_Hidden_Field(0x156, 0x1ae, ((short *)officers_button_seg)[0] + 0x156,
                                     ((short *)officers_button_seg)[1] + 0x1ae, "", 0x29);
        add_officers_button = 0;
    }
    Add_Fltscrn_Small_Icon_Fields();
    if (small_ship_stack_ptr > -1) {
        Fleet_Screen_Big_Icon_Fields(icons, x, y, w, h);
        scroll_bar->count = n_fltscrn_rows;
    }
    Add_Galaxy_Map_Fields_2(0xf, 0x34, 0x131, 0xb6, 0, 0, 0, 0, 1, &name_field, galaxy_map_star_field,
                            &galaxy_map_grid_field);
    debug_field = Add_Hidden_Field(0, 0x1d6, 0xa, 0x1df, "", 0x29);
    if (n_player_ships > 0) {
        support_filter_button = Add_Radio_Button_Field(0x1a9, 0x1b3, "", multi_button_support_seg,
                                                       &fltscrn_support_button_status, "U", 0x29);
        combat_filter_button = Add_Radio_Button_Field(0x1e7, 0x1b3, "", multi_button_combat_seg,
                                                      &fltscrn_combat_button_status, "C", 0x29);
    } else {
        support_filter_button = -1000;
        combat_filter_button = -1000;
    }
    Add_Hidden_Field(0, 0, 0x27f, 0x1df, "", 0);
}

int Allocate_Fltscrn_Next_Screen_Seg(void)
{
    fltscrn_big_icon = (struct s_big_icon *)Allocate_Next_Block(screen_seg, 3250);
    fltscrn_icon_selection_status = Allocate_Next_Block(screen_seg, 250);
    fltscrn_ship_icon_selection_list = Allocate_Next_Block(screen_seg, 500);
    officer_id_list = (short *)Allocate_Next_Block(screen_seg, 134);
    scroll_bar = (struct s_scroll_bar *)Allocate_Next_Block(screen_seg, 29);
    memset(scroll_bar, 0, 29);
    return Get_Remaining_Block_Space(screen_seg);
}

void Build_Scrap_List(short *list, short *n)
{
    short i;

    *n = 0;
    for (i = 0; i < n_fltscrn_big_icons; i++) {
        if (fltscrn_big_icon[i].ship > -1 && fltscrn_big_icon[i].ship < 500 && fltscrn_big_icon[i].selected) {
            list[*n] = fltscrn_big_icon[i].ship;
            (*n)++;
        }
    }
}

void Get_Technology_From_Scrapped_Ship(struct s_ship *s, short player_num, char verbose)
{
    short t;
    char *bits;
    char text[500];
    short got[25];
    short techs[25];
    short f;
    short n;
    short pick = 0;
    short n_got;
    char msg[200];
    short k;

    n_got = 0;
    n = 0;
    memset(techs, -1, 0x32);
    memset(got, 0, 0x32);
    f = Best_Ship_Fuel(s->owner);
    if (f > -1 && f < 6) {
        t = fuel[f].tech;
        if (!Player_Has_Tech(t, player_num)) {
            n = 1;
            techs[0] = t;
        }
    }
    if (!Player_Has_Tech(drives[s->drive].tech, player_num))
        techs[n++] = drives[s->drive].tech;
    if (!Player_Has_Tech(computers[s->computer].tech, player_num))
        techs[n++] = computers[s->computer].tech;
    if (!Player_Has_Tech(armor[s->armor].tech, player_num))
        techs[n++] = armor[s->armor].tech;
    for (f = 0; f < 8; f++) {
        if (s->weapon[f].type > 0 && !Player_Has_Tech(weapons[s->weapon[f].type].app, player_num))
            techs[n++] = weapons[s->weapon[f].type].app;
    }
    bits = s->specials;
    for (f = 1; f < 0x27; f++) {
        if (Test_Bit_Field(bits, f) && !Player_Has_Tech(specials[f].tech, player_num))
            techs[n++] = specials[f].tech;
    }
    if (n > 0) {
        short i = 0;

        Get_LBX_Message(0x74, msg);
        sprintf(text, msg, s);
        pick = Random(n) - 1;
        got[n_got++] = techs[pick];
        for (k = 0; k < n; k++) {
            if (k != pick && Random(100) - 1 < 25 - (n_got - 1) * 5)
                got[n_got++] = techs[k];
        }
        for (i = 0; i < n_got; i++) {
            if (got[i] != 0) {
                short app;

                app = got[i];
                Player_Gets_Tech_App(&player[player_num], app);
                strcat(text, "\x1a" "0");
                strcat(text, "^ ");
                strcat(text, technology_applications[app].name);
                strcat(text, "\n");
            }
        }
        strcpy(temp_string, s->name);
        if (verbose)
            User_Box(&draw_fleet_screen_to_back, text, 2);
    }
}

static int Get_Scrap_Ship_Value(void)
{
    short i;
    int value;

    value = 0;
    for (i = 0; i < n_fltscrn_big_icons; i++) {
        if (fltscrn_big_icon[i].selected)
            value += Ship_Scrap_Value(&ship[fltscrn_big_icon[i].ship]);
    }
    return value;
}

static void Initialize_Scroll_Bar(struct s_scroll_bar *s)
{
    s->fa = 5;
    s->fe = 234;
    s->f6 = Get_Vertical_Scroll_Bar_Height(s);
    s->f0 = s->fe - s->f6 / 2;
    s->f2 = -1;
    s->b18 = 0;
    s->b1a = 1;
}

static void Cant_Order_Ship_Message(char *name)
{
    char buf[80];

    sprintf(buf, H_Message(117), name);
    User_Box(&draw_fleet_screen_to_back, buf, 0);
    fleet_screen_bad_ship_id = -1;
}

void Draw_Flashing_Small_Ship_Icon(void)
{
    short node, ship_id, owner, i, y;
    char *pict;

    node = ship_stack_start[small_ship_stack_ptr];
    ship_id = ship_node[node].ship;
    owner = Ship_Owner(ship_id);
    if (owner < 8)
        pict = fltscrn_flashing_ship_pict_seg[player[owner].color];
    else {
        owner -= 8;
        pict = fltscrn_flashing_monster_ship_icon[owner];
    }
    i = F_Ship_Icon_From_Node_Ptr(node);
    if (i != -1) {
        y = ship_icon[i].y;
        Draw(ship_icon[i].x, y, pict);
    }
}

void Draw_Fleet_Screen(void)
{
    char done;
    short i;
    short k;
    short input;
    short cur;

    if (draw_fleet_screen_to_back != 0 || FULL_DRAW_SCREEN_FLAG != 0) {
        Reset_Window();
        Fill(0, 0, 639, 479, 0);
        Draw(0, 0, fleet_background_seg);
        Draw_Fltscrn_Small_Ship_Icons();
        Copy_Off_To_Back();
        if (draw_fleet_screen_to_back != 0)
            draw_fleet_screen_to_back = 0;
        if (FULL_DRAW_SCREEN_FLAG != 0)
            FULL_DRAW_SCREEN_FLAG = 0;
    }
    if (galaxy_map_scanned_star > -1)
        Print_Fltscrn_Scanned_Star_Name();
    if (scanned_big_ship > -1 && scanned_big_ship < 250 && current_screen == 4) {
        Set_Window(15, 282, 320, 465);
        Clip_On();
        Print_Scanned_Ship_Data(fltscrn_big_icon[scanned_big_ship].ship);
        Clip_Off();
        Reset_Window();
    }
    Draw_Fltscrn_Relocation_Lines(4);
    Draw_Fltscrn_Ship_Destination_Lines(4);
    Draw_Galaxy_Map_Box(0, 0, 15, 52, 305, 182, 0, 0, 0, 0, 1, -1);
    if (relocate_button_mode != 1 && Mouse_Button() == 1) {
        done = 0;
        k = 0;
        for (i = big_icon_display_columns * scroll_bar->top; i < n_fltscrn_big_icons && !done; i++) {
            input = Auto_Input();
            cur = i;
            if (input == fltscrn_big_icon[i].field) {
                if (fleet_ship_selection_status == -1)
                    fleet_ship_selection_status = fltscrn_big_icon[i].selected ? 0 : 1;
                fltscrn_big_icon[cur].selected = fleet_ship_selection_status;
                if (!fleet_ship_selection_status)
                    draw_main_screen_to_back = 1;
                Draw_Box_Around_Scanned_Ship(cur);
            }
            k++;
            if (k >= big_icon_display_columns * big_icon_display_rows)
                done = 1;
        }
    }
    if (scanned_small_ship > -1)
        Print_Galmap_Scanned_Ship();
    if (small_ship_stack_ptr > -1)
        Draw_Flashing_Small_Ship_Icon();
    if (n_fltscrn_big_icons > 0 && Draw_Generic_Vertical_Scroll_Bar(scroll_bar, Fill_FltScrn_Scroll_Bar))
        scanned_big_ship = -1;
    if (fltscrn_stack_owner > -1 && skip_draw_ships == 0 && small_ship_stack_ptr > -1)
        Draw_Fltscrn_Big_Ship_Icons(4);
    else
        skip_draw_ships = 0;
    if (relocate_button_mode == 2) {
        Draw(441, 380, dimmed_relocate_button_seg);
    } else if (relocate_button_mode == 0) {
        Reset_Animation_Frame(relocate_fleet_button_seg);
        Draw(441, 380, relocate_fleet_button_seg);
    } else {
        Set_Animation_Frame(relocate_fleet_button_seg, 1);
        Draw(441, 380, relocate_fleet_button_seg);
    }
    if (add_scrap_button == 0)
        Draw(549, 380, dimmed_scrap_button_seg);
    if (add_all_button == 0)
        Draw(348, 380, dimmed_all_button_seg);
    if (add_officers_button == 0)
        Draw(342, 430, dimmed_officers_button_seg);
    multi_colored_line_start = (multi_colored_line_start + 1) % 8;
}

void Draw_Fltscrn_Big_Ship_Icons(short screen)
{
    short *pict;
    short ox;
    short first;
    short y;
    short x;
    short bw;
    short pw;
    short cur;
    short ph;
    char done;
    short n;
    short ship_num;
    short oy;
    short bh;
    short mode;
    short i;

    done = 0;
    n = 0;
    if (screen == 0x1d) {
        bw = 0x39;
        bh = 0x39;
        mode = 3;
    } else {
        bw = 0x38;
        bh = 0x39;
        mode = 1;
    }
    first = scroll_bar->top * big_icon_display_columns;
    for (i = first; i < n_fltscrn_big_icons && !done; i++) {
        pict = Get_Ship_Id_Picture_Seg(fltscrn_big_icon[i].ship);
        pw = pict[0];
        ph = pict[1];
        Get_Fltscrn_Big_Icon_XY(n, &x, &y);
        ox = (0x39 - pw) / 2;
        oy = (0x39 - ph) / 2;
        cur = i;
        ship_num = fltscrn_big_icon[i].ship;
        Ship_Owner(ship_num);
        if (i == scanned_big_ship && current_screen == 4)
            Draw_Box_Around_Scanned_Ship(i);
        if (fltscrn_big_icon[cur].selected) {
            if (current_screen == 4)
                Draw(x - 2, y + 1, selected_box_seg);
            else
                Draw(x - 1, y - 1, selected_box_seg);
        }
        Draw(x + ox + 1, y + oy + 2, (char *)Get_Ship_Id_Picture_Seg(fltscrn_big_icon[cur].ship));
        if (Is_Combat_Ship(fltscrn_big_icon[cur].ship))
            Draw_Damage_Bars(x, y, bw, bh, mode, fltscrn_big_icon[cur].ship);
        n++;
        if (n >= big_icon_display_columns * big_icon_display_rows)
            done = 1;
    }
}

static void Draw_Box_Around_Scanned_Ship(short icon)
{
    short x, y;

    x = fltscrn_big_icon[icon].x;
    y = fltscrn_big_icon[icon].y;
    if (current_screen == 4)
        Draw(x - 3, y - 1, scanned_box_seg);
    else
        Draw(x - 2, y - 2, scanned_box_seg);
}

void Draw_Fltscrn_Ship_Destination_Lines(short screen)
{
    short y0;
    short i;
    char ok;
    short h;
    short top;
    unsigned char colors[8];
    short dest;
    short px;
    unsigned char red[8];
    short owner;
    char draw;
    short off;
    short x0;
    short w;
    short s;
    short py;
    short icon;
    unsigned char green[8];

    off = 0;
    icon = -1;
    memcpy(green, ship_direction_line_green_colors, 8);
    memcpy(red, ship_direction_line_red_colors, 8);
    draw = 0;
    if (screen == 4) {
        if (small_ship_stack_ptr > -1 && First_Selected_Ship() != -1 && galaxy_map_scanned_star > -1
          && galaxy_map_scanned_star < NUM_STARS) {
            top = ship_stack_start[small_ship_stack_ptr];
            icon = F_Ship_Icon_From_Node_Ptr(top);
            if (icon > -1)
                draw = 1;
        }
        x0 = 0xf;
        y0 = 0x34;
        w = 0x131;
        h = 0xb6;
    } else {
        x0 = 0x132;
        y0 = 0xeb;
        w = 0x13e;
        h = 0xa9;
    }
    if (draw) {
        if (g_ship_move_info[5] && star[galaxy_map_scanned_star].kind != 6)
            memcpy(colors, green, 8);
        else
            memcpy(colors, red, 8);
        Get_Galaxy_Map_Star_XY(galaxy_map_scanned_star, x0, y0, w, h, 0, 0, 1, &px, &py);
        Draw_Ship_Destination_Line(px + 3, py + 3, ship_icon[icon].x, ship_icon[icon].y + off, colors);
    }
    for (i = 0; i < ship_icon_count; i++) {
        s = Ship_Icon_Ship_Id(i);
        ok = 0;
        owner = Ship_Owner(s);
        if (owner == PLAYER_NUM && Absolute_Location(ship[s].location) != NUM_STARS && ship[s].location >= 500
          && ship[s].location < 1500) {
            memcpy(colors, green, 8);
            ok = 1;
        } else if (owner != PLAYER_NUM && Enemy_Ship_Heading_Toward_Our_Colony(ship_icon[i].node)) {
            memcpy(colors, red, 8);
            ok = 1;
        }
        if (ok) {
            Actual_Star_Id(ship[s].location, &dest);
            Get_Galaxy_Map_Star_XY(dest, x0, y0, w, h, 0, 0, 1, &px, &py);
            Draw_Ship_Destination_Line(px + 3, py + 3 + off, ship_icon[i].x, ship_icon[i].y + off, colors);
        }
    }
}

void Draw_Fltscrn_Small_Ship_Icons(void)
{
    short i, owner, s, color, n, y;
    int m;

    for (i = ship_icon_count; --i > -1; ) {
        owner = Ship_Stack_Owner(ship_icon[i].node);
        n = ship_icon[i].node;
        s = ship_node[n].ship;
        if (owner < 8) {
            color = player[owner].color;
            Reset_Animation_Frame(fltscrn_small_ship_icon_seg[color]);
            y = ship_icon[i].y;
            Draw(ship_icon[i].x, y, fltscrn_small_ship_icon_seg[color]);
        } else {
            m = ship[s].owner - 8;
            Reset_Animation_Frame(fltscrn_monster_ship_icon[m]);
            y = ship_icon[i].y;
            Draw(ship_icon[i].x, y, fltscrn_monster_ship_icon[m]);
        }
    }
}

void Fill_FltScrn_Scroll_Bar(void)
{
    short bar_h;
    short i;
    short y;
    short h;
    short w;
    short ax;
    short ay;
    short scr;
    short off;
    int x;
    short color;

    h = scroll_bar->f6;
    scr = current_screen;
    off = scroll_bar->fe - (h / 2 + scroll_bar->f0);
    if (scr == 4) {
        x = 606;
        y = 86;
        w = 12;
        color = 166;
        ax = 605;
        ay = y;
    } else {
        x = 613;
        y = 45;
        w = 10;
        color = 175;
        ax = 612;
        ay = y;
    }
    bar_h = scroll_bar->fe;
    Set_Window(x, y, x + w, y + bar_h);
    Clip_On();
    for (i = 0; i < w; i++) {
        short y1;

        y1 = y + off + 1;
        Line(x, y1, x, y + off + h, color);
        if (i % 2 == 0)
            color--;
        x++;
    }
    Clip_Off();
    Reset_Window();
    Draw(ax, ay, fleet_scroll_anim_seg);
}

void Fleet_Screen(void)
{
    short done;
    char b5[80];
    short f56;
    short scan;
    short ship_id;
    short f46;
    char b3[80];
    short n_scrap;
    short s3e;
    short s3a;
    char b2[200];
    char all;
    short relo_src;
    char skip_draw;
    short f62;
    short f5e;
    short saved_scale;
    short f72;
    short f2e;
    short f76;
    short sh;
    short input;
    short f5a;
    short relo_dst;
    short r;
    short s26;
    short f4a;
    char reset_scroll;
    short s32;
    char ok;
    short old;
    short node;
    short f42;
    char b1[200];

    relo_src = -1;
    relo_dst = -1;
    saved_scale = cur_map_scale;
    Clear_System_Display_Loaded_Flag();
    scroll_bar = 0;
    big_icon_x_offset = 0x15b;
    big_icon_y_offset = 0x35;
    big_icon_display_columns = 4;
    big_icon_display_rows = 5;
    big_icon_display_max_icons = 0x14;
    relocate_button_mode = 0;
    Reload_Fleet_Screen();
    Assign_Auto_Function(Draw_Fleet_Screen, 1);
    drawing_officer_popup = 0;
    icon_overlay_x = -1;
    icon_overlay_y = -1;
    using_colony_screen_palette = 0;
    n_fltscrn_big_icons_added = 0;
    n_fltscrn_big_icons = 0;
    n_fltscrn_rows = 0;
    n_big_icons_selected = 0;
    scanned_small_ship = -1;
    scanned_big_ship = -1;
    galaxy_star_anim_count = 0;
    n_player_ships = N_Player_Ships(PLAYER_NUM);
    Set_Fltscrn_Small_Ship_Icon_XYs(0xf, 0x34, 0x131, 0xb6);
    Set_Initial_Stack_Pointer();
    old_small_ship_stack_ptr = -1;
    global_var = 0;
    skip_draw_ships = 1;
    fleet_screen_bad_ship_id = -1;
    Clear_Fields();
    skip_draw = done = reset_scroll = 0;
    Add_Fleet_Screen_Fields(&f5a, &f72, &f4a, &f76, &f46, &f42, &f2e, &f5e, &f62, &f56);
    Initialize_Scroll_Bar(scroll_bar);
    Set_Fleet_Screen_Help_List(n_fltscrn_big_icons_added);
    Disable_Draw_All_Fields();
    refresh_mode = 2;
    Set_Refresh_Stencil();
    draw_fleet_screen_to_back = 1;
    Set_Mouse_List(mouse_list_none, 1);
    Fast_Fade_Out();
    Load_Palette(8, 0, 0xff);
    Set_Palette_Changes(0, 0xff);
    if (n_player_ships > 0)
        Load_Player_Ship_Palette(ship[fltscrn_big_icon[0].ship].owner);
    Darken_Palette(100);
    Set_Page_Off();
    Draw_Fleet_Screen();
    if (n_player_ships > 0) {
        Set_Animation_Frame(multi_button_support_seg, 1);
        Draw(0x1a9, 0x1b3, multi_button_support_seg);
        Set_Animation_Frame(multi_button_combat_seg, 1);
        Draw(0x1e7, 0x1b3, multi_button_combat_seg);
        Clear_Palette_Changes(0, 0xff);
        _TOGGLE_PAGES();
    } else {
        Clear_Palette_Changes(0, 0xff);
        _TOGGLE_PAGES();
    }
    Set_Mouse_List(mouse_list_arrow, 1);
    Fast_Fade_In();
    Enable_Draw_All_Fields();
    while (!done) {
        fleet_ship_selection_status = -1;
        Clear_Fields();
        Add_Fleet_Screen_Fields(&f5a, &f72, &f4a, &f76, &f46, &f42, &f2e, &f5e, &f62, &f56);
        Mark_Time();
        fix_palette = 0;
        input = Get_Input();
        scan = Scan_Input();
        if (input < 0 && relocate_button_mode == 1) {
            relo_src = -1;
            relo_dst = -1;
            relocate_button_mode = 0;
            Set_Mouse_List(mouse_list_arrow, 1);
        } else if (input == -0x451) {
            Clear_All_Star_Relocations(PLAYER_NUM);
            strcpy(b1, H_Message(0x76));
            User_Box(&draw_fleet_screen_to_back, b1, 0);
        } else if (input == -0x3ed) {
            if (merging_relocations) {
                merging_relocations = relocate_button_mode = 0;
                Set_Mouse_List(mouse_list_arrow, 1);
            } else {
                relocate_button_mode = 2;
                merging_relocations = 1;
                Set_Mouse_List(mouse_list_all_to, 4);
            }
        }
        if (fltscrn_stack_owner == PLAYER_NUM) {
            r = Scan_Fltscrn_Big_Icons(scan, input, &s32, &s3a);
            if (s32 > -1) {
                scanned_big_ship = s32;
                galaxy_map_scanned_star = -1;
                scanned_small_ship = -1;
            }
            if (r == 1) {
                Deactivate_Help_List();
                Detailed_View_Ship(fltscrn_big_icon[s3a].ship);
                Set_Fleet_Screen_Help_List(n_fltscrn_big_icons_added);
                draw_fleet_screen_to_back = 1;
            }
        }
        r = Scan_Galaxy_Map_Fields(scan, input, &s3e, &s26);
        if (s3e > -1) {
            scanned_small_ship = -1;
            galaxy_map_scanned_star = s3e;
        }
        if (r == 1 && relocate_button_mode == 1)
            Cancel_Star_Relocation(s26);
        else if (r == 0) {
            if (merging_relocations) {
                merging_relocations = 0;
                Set_Mouse_List(mouse_list_arrow, 1);
                relocate_button_mode = 0;
                Set_All_Star_Relocations(s26, PLAYER_NUM);
                sprintf(b3, H_Message(0x77), star[s26].name);
                User_Box(&draw_fleet_screen_to_back, b3, 0);
                relo_dst = relo_src = -1;
            } else if (relocate_button_mode == 1)
                Star_Relocation(&relo_src, &relo_dst, s26);
            else if (star[s26].kind == 6) {
                sprintf(b5, H_Message(0x78));
                User_Box(&draw_fleet_screen_to_back, b5, 3);
            } else {
                sh = First_Selected_Ship();
                if (sh > -1 && Player_Can_Order_Ship(PLAYER_NUM, (char *)&ship[sh]))
                    Fltscrn_Move_Ships(s26);
                else if (sh > -1)
                    Cant_Order_Ship_Message(ship[sh].name);
            }
        }
        r = Scan_Small_Ship_Icons(scan, input, &s32, &s3a);
        if (r == 0) {
            draw_fleet_screen_to_back = 1;
            scroll_bar->f0 = scroll_bar->fe;
            if (small_ship_stack_ptr != old_small_ship_stack_ptr) {
                if (old_small_ship_stack_ptr != -1 && small_ship_stack_ptr != -1) {
                    short owner;

                    owner = Ship_Stack_Owner(ship_stack_start[old_small_ship_stack_ptr]);
                    if (Ship_Stack_Owner(ship_stack_start[small_ship_stack_ptr]) != owner)
                        skip_draw_ships = 1;
                } else {
                    skip_draw_ships = draw_fleet_screen_to_back = 1;
                }
                scanned_big_ship = -1;
            }
        } else if (r == 4 && s32 > -1) {
            galaxy_map_scanned_star = -1;
            scanned_small_ship = s32;
        }
        if (input == f62 && n_fltscrn_big_icons > 0) {
            ship_id = fltscrn_big_icon[0].ship;
            if (Ship_Owner(ship_id) == PLAYER_NUM)
                Set_Fltscrn_Big_Icons((char)(n_big_icons_selected != n_fltscrn_big_icons));
        }
        if (input == f4a) {
            current_screen = 0;
            done = 1;
            Clear_Fields();
            Deactivate_Auto_Function();
            galaxy_map_scanned_star = -1;
            Move_From_Limbo_To_Pool();
        }
        if (input == f72) {
            short scrap[500];

            Build_Scrap_List(scrap, &n_scrap);
            ok = Scrap_Ships(PLAYER_NUM, scrap, n_scrap, 1);
            all = N_Fltscrn_Ships_Selected() == n_fltscrn_big_icons;
            old_small_ship_stack_ptr = -1;
            draw_fleet_screen_to_back = 1;
            if (all && ok) {
                n_fltscrn_big_icons = 0;
                galaxy_map_scanned_star = -1;
                Build_Ship_Icons();
                Set_Fltscrn_Small_Ship_Icon_XYs(0xf, 0x34, 0x131, 0xb6);
                Set_Small_Ship_Stack_Pointer(0);
            }
            scanned_big_ship = -1;
            n_player_ships = N_Player_Ships(PLAYER_NUM);
        }
        if (input == f5e) {
            if (!add_officers_button) {
                strcpy(b2, H_Message(0x79));
                User_Box(&draw_fleet_screen_to_back, b2, 0);
            } else {
                current_screen = 0x1d;
                return_screen = 4;
                done = 1;
                screen_data[4] = system_star_id;
            }
        }
        if (input == f46)
            Scroll_Down_One_Item(scroll_bar);
        else if (input == f76)
            Scroll_Up_One_Item(scroll_bar);
        if (input == f5a && relocate_button_mode != 2) {
            if (relocate_button_mode == 0) {
                Set_Mouse_List(mouse_list_from, 4);
                relocate_button_mode = 1;
            } else if (relocate_button_mode == 1) {
                Set_Mouse_List(mouse_list_arrow, 1);
                relocate_button_mode = 0;
                relo_src = -1;
                relo_dst = -1;
            }
        }
        if (input == f42 || input == -0x3ea) {
            old = small_ship_stack_ptr;
            Next_Ship_Icon();
            if (old != small_ship_stack_ptr) {
                skip_draw_ships = 1;
                scroll_bar->f0 = -1;
                scanned_big_ship = -1;
                draw_fleet_screen_to_back = 1;
                if (old != small_ship_stack_ptr)
                    scanned_big_ship = -1;
                reset_scroll = 1;
            }
        }
        if (input == f2e || input == -0x3e9) {
            old = small_ship_stack_ptr;
            Previous_Ship_Icon();
            if (old != small_ship_stack_ptr) {
                scanned_big_ship = -1;
                scroll_bar->f0 = -1;
                skip_draw_ships = 1;
                draw_fleet_screen_to_back = 1;
                if (old != small_ship_stack_ptr)
                    scanned_big_ship = -1;
                reset_scroll = 1;
            }
        }
        if (input == support_filter_button || input == combat_filter_button) {
            if (input == support_filter_button && !fltscrn_support_button_status && !fltscrn_combat_button_status)
                fltscrn_combat_button_status = 1;
            if (input == combat_filter_button && !fltscrn_support_button_status && !fltscrn_combat_button_status)
                fltscrn_support_button_status = 1;
            if (small_ship_stack_ptr > -1 && small_ship_stack_ptr < ship_stack_count
             && !Fltscrn_Ships_To_Be_Displayed(ship_stack_start[small_ship_stack_ptr]))
                Next_Ship_Icon();
            scroll_bar->f0 = scroll_bar->fe;
            skip_draw = 1;
            skip_draw_ships = 1;
            draw_fleet_screen_to_back = 1;
            scroll_bar->top = -1;
        }
        if (reset_scroll) {
            Initialize_Scroll_Bar(scroll_bar);
            reset_scroll = 0;
        }
        Set_Fleet_Screen_Help_List(n_fltscrn_big_icons_added);
        if (fix_palette) {
            node = ship_stack_start[small_ship_stack_ptr];
            ship_id = ship_node[node].ship;
            Fix_Palette(Ship_Owner(ship_id));
        }
        if (!done) {
            if (small_ship_stack_ptr > -1)
                n_big_icons_selected = Update_Selection_Flags();
            if (skip_draw)
                skip_draw = 0;
            else {
                Set_Page_Off();
                Draw_Fleet_Screen();
                _TOGGLE_PAGES();
            }
        }
        Release_Time(1);
    }
    if (!Moveable_Box_Selected(2)) {
        Set_Mouse_List(mouse_list_arrow, 1);
    } else {
        fleet_box_ship_stack = small_ship_stack_ptr;
        if (fleet_box_ship_stack == -1) {
            Clear_Fleet_Box_Selected_Ship_Status();
            Vanish_Fleet_Movement_Box();
        }
        Set_Mouse_List(mouse_list_arrow, 1);
    }
    reloaded_ship_palette = 0;
    cur_map_scale = saved_scale;
}

static char *Load_Fltscrn_Officer_Picture(short unused, short officer, char *seg, char reload)
{
    short pic;

    pic = leaders[officer].picture + 45;
    if (reload)
        return Far_Reload(fleet_lbx_name, pic, seg);
    return Far_Reload_Next(fleet_lbx_name, pic, seg);
}

void Next_Ship_Icon(void)
{
    short start, owner, stack, i;
    char done;

    start = small_ship_stack_ptr;
    stack = ship_stack_start[start];
    done = 0;
    owner = Ship_Stack_Owner(stack);
    i = small_ship_stack_ptr;
    i++;
    do {
        if (i >= ship_stack_count)
            i = 0;
        if ((Ship_Stack_Owner(ship_stack_start[i]) == PLAYER_NUM && owner == PLAYER_NUM)
            || (Ship_Stack_Owner(ship_stack_start[i]) != PLAYER_NUM && owner != PLAYER_NUM)) {
            stack = ship_stack_start[i];
            if (Fltscrn_Ships_To_Be_Displayed(stack) > 0) {
                done = 1;
                small_ship_stack_ptr = i;
            }
        }
        if (i == start)
            done = 1;
        i++;
    } while (!done);
}

void Previous_Ship_Icon(void)
{
    short i, start, owner, stack;
    char done;

    start = small_ship_stack_ptr;
    stack = ship_stack_start[start];
    done = 0;
    owner = Ship_Stack_Owner(stack);
    i = small_ship_stack_ptr;
    i--;
    do {
        if (i < 0)
            i = ship_stack_count - 1;
        if ((Ship_Stack_Owner(ship_stack_start[i]) == PLAYER_NUM && owner == PLAYER_NUM)
            || (Ship_Stack_Owner(ship_stack_start[i]) != PLAYER_NUM && owner != PLAYER_NUM)) {
            stack = ship_stack_start[i];
            if (Fltscrn_Ships_To_Be_Displayed(stack) > 0) {
                done = 1;
                small_ship_stack_ptr = i;
            }
        }
        if (i == start)
            done = 1;
        i--;
    } while (!done);
}

void Reload_Fleet_Screen(void)
{
    short i;
    short n;
    short entry;

    Allocate_First_Screen_Seg(5);
    n = 0;
    entry = 0;
    fleet_background_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    fleet_scroll_anim_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    up_scroll_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    prev_fleet_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    next_fleet_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    down_scroll_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    fleet_all_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    relocate_fleet_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    scrap_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    multi_button_support_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    multi_button_combat_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    officers_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    fleet_return_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    dimmed_all_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    dimmed_relocate_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    dimmed_scrap_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    dimmed_officers_button_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    selected_box_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    scanned_box_seg = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
    temp_officers_pict = (char **)Allocate_Next_Block(screen_seg, 0x43);
    Allocate_Fltscrn_Next_Screen_Seg();
    for (i = 0; i < 0x43; i++) {
        if (leaders[i].owner == PLAYER_NUM && leaders[i].status == 1 && leaders[i].f00[0x23] == 0) {
            temp_officers_pict[n] = Load_Fltscrn_Officer_Picture(PLAYER_NUM, i, screen_seg, 0);
            officer_id_list[n] = i;
            n++;
        }
    }
    Reload_Small_Ship_Icons();
    entry = 34;
    for (i = 0; i < 11; i++)
        fleet_galaxy_star_seg[i] = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
}

void Reload_Fleet_Screen_Galaxy_Stars(void)
{
    short i, entry;

    entry = 34;
    for (i = 0; i < 11; i++)
        fleet_galaxy_star_seg[i] = Far_Reload_Next(fleet_lbx_name, entry++, screen_seg);
}

void Reload_Small_Ship_Icons(void)
{
    short e, i, j;

    e = 19;
    i = 0;
    Get_Remaining_Block_Space(screen_seg);
    do {
        fltscrn_small_ship_icon_seg[i] = Far_Reload_Next(fleet_lbx_name, e, screen_seg);
        fltscrn_flashing_ship_pict_seg[i] = Far_Reload_Next(fleet_lbx_name, e, screen_seg);
        e++;
        i++;
    } while (i < 8);
    for (i = 0; i < 7; i++) {
        fltscrn_monster_ship_icon[i] = Far_Reload_Next(fleet_lbx_name, e, screen_seg);
        fltscrn_flashing_monster_ship_icon[i] = Far_Reload_Next(fleet_lbx_name, e, screen_seg);
        e++;
    }
    Get_Remaining_Block_Space(screen_seg);
}

short Scan_Small_Ship_Icons(short stack_node, short node, short *a, short *b)
{
    char found;
    short ret;
    short i;

    ret = -1;
    *a = -1;
    *b = -1;
    found = 0;
    for (i = 0; i < ship_icon_count && !found; i++) {
        if (node == ship_icon[i].f00) {
            Overlapped_Ship_Icon_Button(&i, 7, 4);
            *b = i;
            ret = 0;
            small_ship_stack_ptr = Ship_Stack_From_Ship_Icon(i);
            if (small_ship_stack_ptr != old_small_ship_stack_ptr)
                old_small_ship_stack_ptr = -1;
            found = 1;
        }
    }
    if (ret == -1) {
        found = 0;
        for (i = 0; i < ship_icon_count && !found; i++) {
            if (stack_node == ship_icon[i].f00) {
                ret = 4;
                found = 1;
                *a = i;
            }
        }
    }
    return ret;
}

static void Plunder_Ships_For_Tech(short *ships, short n, unsigned char x)
{
    short sn;
    short i, k;
    struct s_ship *s;

    for (i = 0; i < n; i++) {
        k = sn = ships[i];
        s = &ship[k];
        if (s->original_owner != s->owner)
            Get_Technology_From_Scrapped_Ship(s, PLAYER_NUM, x);
    }
}

char Scrap_Ships(short player_num, short *ships, short n, char confirm)
{
    char text[300];
    short k = 0;
    short star_id;
    struct s_player *p_player;
    char msg[200];
    char officer;
    short leader_id;
    struct s_leaders *p_leaders;
    short j;
    short value;
    char at_colony;
    short s;

    at_colony = 1;
    star_id = XY_To_Star_Id(ship[ships[0]].x, ship[ships[0]].y);
    officer = 0;
    if (star_id == -1 || !Player_Has_Colony(player_num, star_id)) {
        at_colony = 0;
        if (confirm) {
            if (n == 1) {
                if (Is_Vowel(player[player_num].race_name[0]))
                    sprintf(text, H_Message(0x7b), player[player_num].race_name);
                else
                    sprintf(text, H_Message(0x7a), player[player_num].race_name);
            } else {
                if (Is_Vowel(player[player_num].race_name[0]))
                    sprintf(text, H_Message(0x7d), player[player_num].race_name);
                else
                    sprintf(text, H_Message(0x7c), player[player_num].race_name);
            }
            if (!User_Box(&draw_fleet_screen_to_back, text, 1)) {
                strcpy(msg, H_Message(0x7f));
                User_Box(&draw_fleet_screen_to_back, msg, 3);
                return 0;
            }
        }
    }
    for (j = 0; j < n; j++) {
        s = ships[j];
        if (ship[s].officer > -1) {
            leader_id = ship[s].officer;
            if (confirm) {
                char name[200];

                strcpy(name, Leader_Name(leader_id, 1));
                sprintf(text, H_Message(0x7e), ship[s].name, name);
                if (!User_Box(&draw_fleet_screen_to_back, text, 1)) {
                    strcpy(msg, H_Message(0x7f));
                    User_Box(&draw_fleet_screen_to_back, msg, 3);
                    return 0;
                }
            }
            officer = 1;
        }
    }
    value = Get_Scrap_Ship_Value();
    if (confirm && value > 0) {
        if (n == 1)
            sprintf(text, H_Message(0x80), value);
        else
            sprintf(text, H_Message(0x81), value);
        if (!User_Box(&draw_fleet_screen_to_back, text, 1)) {
            strcpy(msg, H_Message(0x7f));
            User_Box(&draw_fleet_screen_to_back, msg, 3);
            return 0;
        }
        if (at_colony) {
            p_player = &player[player_num];
            p_player->bc += value;
            Plunder_Ships_For_Tech(ships, n, confirm);
        }
    }
    if (officer) {
        for (j = 0; j < n; j++) {
            s = ships[j];
            if (ship[s].officer > -1) {
                leader_id = ship[s].officer;
                p_leaders = &leaders[leader_id];
                p_leaders->status = 0;
                p_leaders->f35 = -1;
                p_leaders->f37 = 0;
                ship[s].officer = -1;
            }
        }
    }
    for (k = 0; k < n; k++) {
        s = ships[k];
        Kill_Ship(s);
    }
    Do_Player_Colony_Calculations(player_num);
    return 1;
}

void Set_Fltscrn_Big_Icons(short on)
{
    short i;

    if (on) {
        for (i = 0; i < n_fltscrn_big_icons; i++)
            fltscrn_big_icon[i].selected = 1;
    } else {
        for (i = 0; i < n_fltscrn_big_icons; i++)
            fltscrn_big_icon[i].selected = 0;
    }
}

short Update_Selection_Flags(void)
{
    short i, n, ship_id;

    n = 0;
    ship_id = ship_node[ship_stack_start[small_ship_stack_ptr]].ship;
    if (Ship_Owner(ship_id) == PLAYER_NUM) {
        for (i = 0; i < n_fltscrn_big_icons; i++) {
            fltscrn_icon_selection_status[i] = fltscrn_big_icon[i].selected;
            if (fltscrn_big_icon[i].selected) {
                if (n == 0)
                    screen_data[3] = fltscrn_big_icon[i].ship;
                if (n == 1)
                    screen_data[4] = fltscrn_big_icon[i].ship;
                n++;
            }
        }
    }
    return n;
}

static short First_Selected_Ship(void)
{
    short i, s;

    s = -1;
    for (i = 0; i < n_fltscrn_big_icons && s == -1; i++)
        if (fltscrn_big_icon[i].selected)
            s = fltscrn_big_icon[i].ship;
    return s;
}

static char At_Least_One_Officer(short player_num)
{
    struct s_leaders *l;
    short i;
    char found;

    found = 0;
    for (i = 0; i < 67 && !found; i++) {
        l = &leaders[i];
        if (l->owner == PLAYER_NUM && l->status >= 0)
            found = 1;
    }
    return found;
}

static short F_Ship_Icon_From_Node_Ptr(short node)
{
    short i, result;
    char found;

    result = -1;
    found = 0;
    for (i = 0; i < ship_icon_count && !found; i++) {
        if (node == ship_icon[i].node) {
            found = 1;
            result = i;
        }
    }
    return result;
}

static char Okay_To_Set_Relocate_From_Star(short star_id)
{
    char ok;

    ok = Okay_To_Set_Relocate_Star(star_id, 0);
    Set_Mouse_List(mouse_list_from, 4);
    return ok;
}

static char Okay_To_Set_Relocate_To_Star(short from_star, short to_star)
{
    char buf[100];
    char ok;

    ok = Okay_To_Set_Relocate_Star(to_star, 1);
    Set_Mouse_List(mouse_list_to, 4);
    if (ok && Test_Bit_Field(star[from_star].relocation, to_star)) {
        sprintf(buf, H_Message(0x82), star[from_star].name, star[to_star].name);
        User_Box(&draw_fleet_screen_to_back, buf, 3);
        ok = 0;
    }
    return ok;
}

static char Okay_To_Set_Relocate_Star(short star_id, char verbose)
{
    char buf[120];
    char msg[80];
    char race[20];
    int monster;
    char ok;

    monster = 0;
    msg[0] = 0;
    ok = 1;
    if (star[star_id].kind == 6) {
        ok = 0;
        if (verbose)
            strcpy(msg, H_Message(0x83));
        else
            strcpy(msg, H_Message(0x84));
    } else if (!Player_Has_Visited(PLAYER_NUM, star_id)) {
        ok = 0;
        if (verbose)
            strcpy(msg, H_Message(0x85));
        else
            strcpy(msg, H_Message(0x86));
    } else if (Star_Guarded_By_Monster(star_id, (short *)&monster)) {
        Race_Name((short)monster, race);
        Set_Mouse_List(mouse_list_arrow, 1);
        if (verbose) {
            sprintf(buf, H_Message(0x87), star[star_id].name, race);
            ok = User_Box(&draw_fleet_screen_to_back, buf, 1);
        } else {
            ok = 0;
        }
    } else if (!verbose && !Player_Has_Colony_In_System(PLAYER_NUM, star_id)) {
        sprintf(msg, H_Message(0x88), star[star_id].name);
        ok = 0;
    }
    if (!ok && msg[0])
        User_Box(&draw_fleet_screen_to_back, msg, 3);
    return ok;
}

static void Star_Relocation(short *from, short *to, short star_id)
{
    char ok;

    if (*from == -1) {
        if (Okay_To_Set_Relocate_From_Star(star_id)) {
            *from = star_id;
            Set_Mouse_List(mouse_list_to, 4);
        }
    } else if (Okay_To_Set_Relocate_To_Star(*from, star_id)) {
        *to = star_id;
        Set_Mouse_List(mouse_list_arrow, 1);
        if (*to == *from)
            Cancel_Star_Relocation(*to);
        else
            Set_Relocation(*from, PLAYER_NUM, star_id);
        Set_Mouse_List(mouse_list_from, 4);
        *from = -1;
        *to = -1;
    }
}

static void Cancel_Star_Relocation(short star_id)
{
    char buf[100];

    sprintf(buf, H_Message(137), star[star_id].name);
    Clear_Star_Relocation(star_id, PLAYER_NUM);
    User_Box(&draw_fleet_screen_to_back, buf, 3);
}

static void Draw_Fltscrn_Relocation_Lines(short screen)
{
    static const unsigned char normal_colors[8] = { 2, 5, 5, 6, 6, 7, 7, 8 };    /* not used in the game either (name ours) */
    unsigned char colors[8] = { 6, 7, 7, 8, 8, 9, 9, 10 };
    short x1;
    short y1;
    short h;
    short i;
    short w;
    short y0;
    short x2;
    short dest;
    short x0;
    short y2;

    if (screen == 4) {
        x0 = 0xf;
        y0 = 0x34;
        w = 0x131;
        h = 0xb6;
    } else {
        x0 = 0x132;
        y0 = 0xeb;
        w = 0x13e;
        h = 0xa9;
    }
    for (i = 0; i < NUM_STARS; i++) {
        if (Star_Has_Relocation(i, PLAYER_NUM)) {
            dest = Relocation(i, PLAYER_NUM);
            Get_Galaxy_Map_Star_XY(i, x0, y0, w, h, 0, 0, 1, &x1, &y1);
            Get_Galaxy_Map_Star_XY(dest, x0, y0, w, h, 0, 0, 1, &x2, &y2);
            Draw_Ship_Destination_Line(x2 + 3, y2 + 3, x1, y1, colors);
        }
    }
}

static short N_Fltscrn_Ships_Selected(void)
{
    short top;
    short i;
    short n;

    top = scroll_bar->top;
    n = 0;
    for (i = top * big_icon_display_columns; i < n_fltscrn_big_icons; i++) {
        if (fltscrn_big_icon[i].selected)
            n++;
    }
    return n;
}
