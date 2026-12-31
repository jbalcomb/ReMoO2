/* HAROLD.C - star / planet / colony queries, map-scale and zoom helpers, the main screen's defaults, user boxes,
   mouse-list save / restore and the language-dependent string and font loaders (Master of Orion II 1.31,
   D:\MOX\OTHERS\HAROLD.C). Reconstructed from ORION2.EXE; function and global names are Simtex's (debug info),
   record layouts and member / parameter / local names are ours. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#pragma pack(1)
struct s_star {                         /* 113 bytes */
    char name[0x0f];                    /* +0x00 */
    short x;                            /* +0x0f */
    short y;                            /* +0x11 */
    char f13[3];
    unsigned char spectral_class;       /* +0x16 */
    char f17[0x28 - 0x17];
    char special;                       /* +0x28: 9 = a monster guards it */
    char f29[0x33 - 0x29];
    unsigned char visited;              /* +0x33: bit per player */
    char f34[0x38 - 0x34];
    char colony_bits[5];                /* +0x38: Test_Bit_Field per player */
    unsigned char stargate;             /* +0x3d: bit per player */
    unsigned char jumpgate;             /* +0x3e */
    unsigned char artemis_net;          /* +0x3f */
    unsigned char dimensional_portal;   /* +0x40 */
    char f41[0x4a - 0x41];
    short planets[5];                   /* +0x4a */
    char f54[0x71 - 0x54];
};

struct s_planet {                       /* 17 bytes */
    short colony;                       /* +0x00 */
    unsigned char star;                 /* +0x02 */
    unsigned char orbit;                /* +0x03 */
    unsigned char type;                 /* +0x04: 3 = a planet (not a belt / gas giant) */
    char f05[0x0b - 0x05];
    unsigned char food;                 /* +0x0b */
    char f0c[0x11 - 0x0c];
};

struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01;
    short planet;                       /* +0x02 */
    char f04[2];
    char outpost;                       /* +0x06 */
    char f07[0x169 - 0x07];
};

struct s_player {                       /* 3753 bytes */
    char f000[0x15];
    char race_name[0x24 - 0x15];        /* +0x15 */
    char eliminated;                    /* +0x24 */
    unsigned char race;                 /* +0x25 */
    unsigned char color;                /* +0x26 */
    char f027;
    char type;                          /* +0x28: 100 = human */
    short home_planet;                  /* +0x29 */
    char f02b[0x584 - 0x2b];
    char contact[8];                    /* +0x584 */
    char f58c[0x8ba - 0x58c];
    char omniscient;                    /* +0x8ba */
    char f8bb[0xea9 - 0x8bb];
};

struct s_ship {                         /* 129 bytes */
    char f00[0x63];
    signed char owner;                  /* +0x63: >= 8 = a monster */
    signed char status;                 /* +0x64 */
    short location;                     /* +0x65 */
    char f67[0x81 - 0x67];
};

struct s_ship_node {                    /* 5 bytes */
    short ship;
    short next;
    char f4;
};

struct s_moveable_box {                 /* 28 bytes */
    short id;                           /* +0x00 */
    short off_flag;                     /* +0x02 */
    short height;                       /* +0x04 */
    short width;                        /* +0x06 */
    short x;                            /* +0x08 */
    short y;                            /* +0x0a */
    char f0c[0x14 - 0x0c];
    short f14;                          /* +0x14 */
    short f16;                          /* +0x16 */
    char f18[0x1c - 0x18];
};

struct s_saved_box {                    /* 3 bytes */
    short value;
    char flag;
};

struct s_hotseat_box {                  /* 8 bytes */
    char f0[4];
    short off_flag;                     /* +4 */
    char f6[2];
};

struct s_ship_icon {                    /* 12 bytes */
    char f0[4];
    short location;                     /* +4 */
    char f6[6];
};

struct s_leader {                       /* 59 bytes */
    char f00[0x0f];
    char title[0x3b - 0x0f];            /* +0x0f */
};

struct s_settings {
    char f000[0x11];
    unsigned char sound_on;             /* +0x11 */
    unsigned char sound_volume;         /* +0x12 */
    unsigned char music_on;             /* +0x13 */
    unsigned char music_volume;         /* +0x14 */
    char f015[0xd2 - 0x15];
    unsigned char language;             /* +0xd2 */
    char f0d3[3];
    unsigned char galaxy_size;          /* +0xd6 */
};
#pragma pack()

extern struct s_star *star;
extern struct s_planet *planet;
extern struct s_colony *colony;
extern struct s_player *player;
extern struct s_ship *ship;
extern struct s_ship_node ship_node[];
extern struct s_moveable_box moveable_box[];
extern struct s_saved_box saved_boxes[];
extern struct s_hotseat_box hotseat_system_box[];
extern char hotseat_fleet_box[], hotseat_map_scale[];
extern struct s_ship_icon ship_icon[];
extern struct s_leader *leaders;
extern struct s_settings settings;
extern short NUM_STARS, NUM_PLAYERS, PLAYER_NUM, NUM_SHIPS, planet_count, ship_stack_count, ship_icon_count;
extern short ship_stack_start[];
extern short zoom_count, max_zoom_count, max_map_scale, cur_map_scale;
extern short far_star_x, far_star_y, mid_star_x, mid_star_y, near_star_x, near_star_y;
extern signed char selected_star_color_offset;
extern char selected_star_color_mod;
extern unsigned char __based(__segname("_CODE")) main_palette_player_colors[8];
extern char remap_gray_percentages[];
extern short multi_colored_line_start, multi_colored_box_color_start, box_off_flag[];
extern char game_type, previous_report, already_faded_into_main_screen, star_bg_index, mainscr_palette;
extern signed char global_var;
extern char draw_expanding_box, just_moved_stack, draw_system_display_without_button, player_has_ship_in_system;
extern char next_turn_hit, officer_scrn_type, main_screen_fade_in_flag, draw_ship_icons_flag, add_help_fields;
extern char blue_color1, blue_color2, red_color1, red_color2, red_color_pulse_value, red_color_pulse_incr;
extern char get_distance_between_stars, given_chance_to_rename_home_star[], fleet_icon_selection_status[];
extern char rot_plan_dim[], black_hole_anim_count[];
extern short galaxy_map_scanned_star, officer_star_displayed, screen_data[], animated_star, animated_star_frame_count;
extern short first_fleet_movement_icon, first_node_ptr_in_stack, eta_star_id, stencil_box_id;
extern short draw_main_screen_stencilled, fleet_movement_bar_value, fleet_ship_scanned, system_icon_scanned;
extern short fltscrn_support_button_status, fltscrn_combat_button_status, main_screen_ship_icon_scanned;
extern short fleet_box_ships_saved, star_fields_dim[], system_display_ring_radius[], galaxy_map_width;
extern short galaxy_map_height, moveable_box_order[], h_string_ix[];
extern long stardate_at_beg_of_turn;
extern char *moveable_box_pict, *global_cache_seg, *global_bitmap_seg, temp_string[];
extern char h_strings[16500];
extern long *screen_seg;
extern char *race_names[];
extern char language_ini[];
extern char *current_mouse_list;
extern short current_mouse_list_count;

void PFMT(int x, int y, char *format, ...);
char Planet_Number(short planet_id);
char hgetch(void);
char Contact_With_Player(short player_num, short other);
signed char Map_Scale_To_Zoom_Level(void);
void Init_Moving_Boxes(void);
void Init_Fleet_Movement_Box(void);
void Init_System_Display_Box(void);
short Players_Home_Star(short star_id);
short Ship_Owner(short ship_id);
char N_Planets_In_System(short star_id);
void Ships_Try_To_Move_To(short *from, short star_id, char *result);
char One_Leader_With_Galactic_Lore(short player_num);
short Test_Bit_Field(char *bits, short n);
void Get_Mox_Font_Colors(short style, short color1, short color2, unsigned char *colors);
void Get_Player_Font_Colors(short player_num, short style, unsigned char *colors, char selected);
void Set_Font_Style(int style_num, unsigned char *colors);
void Clear_Twinkling_Star_Data(void);
char *Buffer_Reload(char *file_name, int entry_num, char *base_seg);
unsigned long Get_Random_Seed(void);
int Random(int n);
void Set_Random_Seed(unsigned long n);
void Stream_On(void);
void Stream_Off(void);
void Set_Stream_Max_Volume(long volume_percent);
void Set_Stream_Volume(int volume);
void Stop_All_Sounds(void);
void Sound_On(void);
void Resume_Sound(int handle);
void Set_Sound_Max_Volume(long volume_percent);
void Set_Refresh_Full(void);
void Set_Refresh_Stencil(void);
int Confirmation_Box(char *message);
void Text_Box(char *title, char *text);
void Warning_Box(char *message);
void Timed_Text_Box(char *title, char *message, short time);
void Message_Box(char *message);
void Push_Block(long *block);
void Pop_Block(long *block);
int Get_Bitmap_Size(short width, short height);
char *Allocate_Next_Block(long *block, int size);
void Create_Blank_Bitmap(short width, short height, char *bitmap);
void Draw_Picture_To_Bitmap(char *destination_bitmap, char *source_picture);
void Get_Bitmap_Actual_Size(char *bitmap_addr, short *x1, short *y1, short *width, short *height);
void Multi_Colored_Line(short x1, short y1, short x2, short y2, char *colors, short start);
void Set_Mouse_List(void *list, short count);
char *Farload_Data_Static(char *file_name, int entry_num, char *base_seg, int start_rec, int num_recs, int record_size);
void Exit_With_Message(char *string);
void Load_Russ_Strings(void);
void Load_E_Strings(void);
void Get_Font_File(char *font_file);
void Load_Font_File(char *font_file);
void Load_Leader_Titles(void);
static void Set_Language_Race_Names(void);
void Load_Tech_Names(void);
void Update_Ship_Names_To_New_Language(void);
char *Far_Reload_Next_Data(char *file_name, int entry_num, long *base_seg, int start_rec, int num_recs, int record_size);
void Get_Officer_Data_LBX_Name(char *name);

unsigned char alt_colors[8] = { 0x81, 0x7b, 0x79, 0x1b, 0x46, 0x8f, 0x84, 0x7e };
static FILE *fptr_trace = 0;
short flic_offset_x[12];
short flic_offset_y[12];
static char prev_mouse_list[12];
static short prev_mouse_list_count;
char set_fade_for_first_fltpop;

short Absolute_Location(short id)
{
    if (id >= 500 && id < 1000)
        return id - 500;
    if (id >= 1000 && id < 1072)
        return id - 1000;
    return id;
}

short Actual_Star_Id(short id, short *star_id)
{
    short type;

    type = 0;
    if (id >= 500 && id < 1000) {
        type = 1;
        id -= 500;
    } else if (id >= 1000 && id < 1500) {
        type = 2;
        id -= 1000;
    }
    *star_id = id;
    return type;
}

void Confirm_Planet_And_Star_Index_Link(void)
{
    short i;
    short used[5];
    short j;
    short planet_id;
    short orbit;
    struct s_star *sp;

    for (i = 0; i < planet_count; i++)
        Planet_Number(i);
    for (i = 0; i < NUM_STARS; i++) {
        memset(used, 0, 10);
        for (j = 0; j < 5; j++) {
            sp = &star[i];
            planet_id = sp->planets[j];
            if (planet_id != -1) {
                orbit = planet[planet_id].orbit;
                if (used[orbit]) {
                    PFMT(0, 1, "orbit %d of star %d has more than 1 planet in it", orbit, i);
                    PFMT(0, 2, "relate game conditions EXACTLY as they just happened");
                    PFMT(0, 3, "(%s)", star[i].name);
                    hgetch();
                }
                used[j] = 1;            /* original slip: the test above reads used[orbit] */
            }
        }
    }
}

char Contact_With_One_Colony(short star_id)
{
    short planet_id;
    char found;
    short j;
    short colony_id;

    found = 0;
    for (j = 0; j < 5 && !found; j++) {
        planet_id = star[star_id].planets[j];
        if (planet_id > -1) {
            colony_id = planet[planet_id].colony;
            if (colony_id > -1) {
                if (Contact_With_Player(PLAYER_NUM, colony[colony_id].owner))
                    found = 1;
            }
        }
    }
    return found;
}

char Contact_With_Player(short player_num, short other)
{
    if (other < 0 || other >= NUM_PLAYERS)
        return 0;
    return player[player_num].contact[other];
}

void Decrement_Zoom_Count(void)
{
    zoom_count--;
    if (zoom_count <= 0)
        zoom_count = 0;
}

char Empty_System(short star_id)
{
    char n;
    short j;
    short s;

    s = star_id;
    n = 0;
    for (j = 0; j < 5; j++) {
        if (star[s].planets[j] != (short)-1)
            n++;
    }
    return n == 0;
}

char Enemy_Has_Colony_At_Star(short star_id)
{
    char found;
    short j;
    short planet_id;
    short colony_id;

    found = 0;
    for (j = 0; j < 5 && !found; j++) {
        planet_id = star[star_id].planets[j];
        if (planet_id > -1) {
            colony_id = planet[planet_id].colony;
            if (colony_id > -1) {
                if (colony[colony_id].owner != PLAYER_NUM)
                    found = 1;
            }
        }
    }
    return found;
}

short Get_Map_Scale(short galaxy_size)
{
    short scale;

    if (galaxy_size == 0)
        scale = (max_map_scale < 10) ? max_map_scale : 10;
    else if (galaxy_size == 1)
        scale = (max_map_scale < 15) ? max_map_scale : 15;
    else if (galaxy_size == 2)
        scale = (max_map_scale < 20) ? max_map_scale : 20;
    else
        scale = (max_map_scale < 30) ? max_map_scale : 30;
    if (scale == max_map_scale) {
        far_star_x = 0;
        far_star_y = 0;
        mid_star_x = 0;
        mid_star_y = 0;
        near_star_x = 0;
        near_star_y = 0;
    }
    return scale;
}

void Get_Player_Font_Colors(short player_num, short style, unsigned char *colors, char selected)
{
    char mode;
    short blue;
    short offset;
    short color2;
    short i;
    short color1;
    short brown;

    blue = 11;
    color2 = 14;
    color1 = 1;
    mode = 0;
    brown = 22;
    if (selected)
        offset = selected_star_color_offset;
    else
        offset = 0;
    if (player_num >= 8 && player_num < 15) {
        color1 = 4;
        mode = 1;
        color2 = blue;
    } else if (player[player_num].color == 3) {
        color1 = 12;
        mode = 2;
        color2 = brown;
    } else if (player_num < 8) {
        short base;
        base = main_palette_player_colors[player[player_num].color];
        color1 = base + 1;
        color2 = base + 6;
        if (player_num < 8 && player[player_num].color == 4)
            color2 = base + 5;
    }
    Get_Mox_Font_Colors(style, color1, color2, colors);
    for (i = 1; i < 8; i++) {
        if (mode == 1) {
            colors[i] += offset;
        } else if (mode == 2) {
            colors[i] += offset * 7 / 4;
        } else {
            colors[i] += offset * 3 / 2;
        }
        colors[i] = colors[i] > color2 + 8 ? color2 + 8 : colors[i];
    }
}

int Get_Scaled_Value(short value)
{
    return value * 10 / cur_map_scale;
}

int Get_Up_Scaled_Value(short value)
{
    return value * cur_map_scale / 10;
}

int Get_Zoom_Ratio_Value(short value)
{
    return value * cur_map_scale / max_map_scale;
}

short Habitable_Spectral_Class(short star_id)
{
    return star[star_id].spectral_class < 6;
}

void Harold_Defaults(void)
{
    short i;

    remap_gray_percentages[0] = 0;
    remap_gray_percentages[1] = 4;
    remap_gray_percentages[2] = 9;
    remap_gray_percentages[3] = 15;
    remap_gray_percentages[4] = 22;
    remap_gray_percentages[5] = 30;
    remap_gray_percentages[6] = 39;
    remap_gray_percentages[7] = 48;
    remap_gray_percentages[8] = 56;
    remap_gray_percentages[9] = 64;
    multi_colored_line_start = 0;
    multi_colored_box_color_start = 0;
    far_star_x = 0;
    far_star_y = 0;
    mid_star_x = 0;
    mid_star_y = 0;
    near_star_x = 0;
    near_star_y = 0;
    box_off_flag[0] = -1;
    box_off_flag[1] = 0;
    box_off_flag[2] = 0;
    box_off_flag[3] = 0;
    box_off_flag[4] = 0;
    if (game_type == 1) {
        memset(hotseat_fleet_box, 0, 64);
        memset(hotseat_system_box, 0, 64);
        memset(hotseat_map_scale, 0, 8);
    }
    selected_star_color_offset = 0;
    selected_star_color_mod = 1;
    for (i = 0; i < 8; i++)
        hotseat_system_box[i].off_flag = box_off_flag[0];
    for (i = 0; i < 5; i++) {
        saved_boxes[i].value = -1000;
        saved_boxes[i].flag = 0;
        moveable_box[i].off_flag = box_off_flag[i];
    }
    galaxy_map_scanned_star = -1;
    officer_star_displayed = -1;
    previous_report = 0;
    already_faded_into_main_screen = 0;
    screen_data[0] = 0;
    animated_star = -1;
    animated_star_frame_count = 0;
    star_bg_index = 2;
    first_fleet_movement_icon = 0;
    first_node_ptr_in_stack = -1;
    eta_star_id = -1;
    stencil_box_id = -1;
    draw_main_screen_stencilled = 0;
    fleet_movement_bar_value = 102;
    fleet_ship_scanned = -1;
    system_icon_scanned = -1;
    global_var = 0;
    mainscr_palette = -1;
    draw_expanding_box = 0;
    just_moved_stack = 0;
    draw_system_display_without_button = 0;
    stardate_at_beg_of_turn = 0;
    player_has_ship_in_system = 0;
    next_turn_hit = 0;
    fltscrn_support_button_status = 1;
    fltscrn_combat_button_status = 1;
    officer_scrn_type = 1;
    main_screen_fade_in_flag = 0;
    set_fade_for_first_fltpop = 1;
    draw_ship_icons_flag = 1;
    main_screen_ship_icon_scanned = -1;
    add_help_fields = -1;
    fleet_box_ships_saved = 0;
    star_fields_dim[0] = 33;
    star_fields_dim[1] = 29;
    star_fields_dim[2] = 25;
    star_fields_dim[3] = 23;
    star_fields_dim[4] = 21;
    star_fields_dim[5] = 17;
    system_display_ring_radius[0] = 21;
    system_display_ring_radius[1] = 33;
    system_display_ring_radius[2] = 45;
    system_display_ring_radius[3] = 57;
    system_display_ring_radius[4] = 69;
    rot_plan_dim[0] = 19;
    rot_plan_dim[1] = 20;
    rot_plan_dim[2] = 22;
    rot_plan_dim[3] = 22;
    rot_plan_dim[4] = 24;
    galaxy_map_width = 160;
    galaxy_map_height = 117;
    blue_color1 = 59;
    blue_color2 = 61;
    red_color1 = 73;
    red_color2 = 76;
    cur_map_scale = max_map_scale;
    red_color_pulse_value = 0;
    red_color_pulse_incr = 1;
    for (i = 0; i < 10; i++)
        black_hole_anim_count[i] = i * 2;
    get_distance_between_stars = 0;
    Clear_Twinkling_Star_Data();
    memset(fleet_icon_selection_status, 0, 63);
}

void Harold_Init(void)
{
    box_off_flag[0] = -1;
    box_off_flag[1] = 0;
    box_off_flag[2] = -1;
    box_off_flag[3] = 0;
    box_off_flag[4] = 0;
    Init_Moving_Boxes();
    memset(given_chance_to_rename_home_star, 0, 8);
}

short Has_Colony(short star_id)
{
    short found;
    short j;

    found = 0;
    for (j = 0; j < 5 && !found; j++) {
        if (star[star_id].planets[j] > -1 && planet[star[star_id].planets[j]].colony > -1)
            found = 1;
    }
    return found;
}

void Increment_Zoom_Count(void)
{
    zoom_count++;
    if (zoom_count >= max_zoom_count)
        zoom_count = max_zoom_count;
}

int Increment_Zoom_Count_With_Limit(void)
{
    short limit;

    zoom_count = (max_zoom_count > zoom_count + 1) ? zoom_count + 1 : max_zoom_count;
    limit = Map_Scale_To_Zoom_Level();
    if (limit <= zoom_count) {
        zoom_count = limit;
        return 0;
    }
    return 1;
}

void Init_Fleet_Movement_Box(void)
{
    moveable_box[2].width = 200;
    moveable_box[2].height = 272;
    moveable_box[2].x = 22;
    moveable_box[2].y = 22;
    moveable_box[2].f14 = 200;
    moveable_box[2].f16 = 39;
}

void Init_Moving_Boxes(void)
{
    short i;

    memset(moveable_box, 0, 140);
    moveable_box[0].id = 0;
    moveable_box[1].id = 1;
    moveable_box[2].id = 2;
    moveable_box[3].id = 3;
    moveable_box[4].id = 4;
    for (i = 0; i < 5; i++) {
        moveable_box_order[i] = i;
        moveable_box[i].x = -1;
        moveable_box[i].y = -1;
        moveable_box[i].off_flag = box_off_flag[i];
    }
    Init_Fleet_Movement_Box();
    Init_System_Display_Box();
}

void Init_System_Display_Box(void)
{
    short box;

    box = 0;
    moveable_box_pict = Buffer_Reload("BUFFER0.LBX", 0, global_cache_seg);
    moveable_box[0].width = ((short *)moveable_box_pict)[0];
    moveable_box[0].height = ((short *)moveable_box_pict)[1];
    if (moveable_box[0].x < 0)
        moveable_box[0].x = 22;
    if (moveable_box[box].y < 0)
        moveable_box[box].y = 22;
}

short Inverse_Map_Scale_Ratio(void)
{
    short ratio;

    ratio = 10;
    switch (max_map_scale) {
        case 10:
            ratio = 30;
            break;
        case 15:
            ratio = 20;
            break;
        case 20:
            ratio = 15;
            break;
        case 30:
            ratio = 10;
            break;
    }
    return ratio;
}

char Is_Colony_Star(short star_id)
{
    char found;
    short j;
    short planet_id;

    found = 0;
    for (j = 0; j < 5; j++) {
        planet_id = star[star_id].planets[j];
        if (planet_id > -1) {
            if (planet[planet_id].colony != -1)
                found = 1;
        }
    }
    return found;
}

char Is_Home_Star(short star_id)
{
    return Players_Home_Star(star_id) != -1;
}

short Galaxy_Size_From_N_Stars(void)
{
    short size;

    size = settings.galaxy_size;
    if (NUM_STARS <= 20)
        size = 0;
    else if (NUM_STARS <= 36)
        size = 1;
    else if (NUM_STARS <= 54)
        size = 2;
    else if (NUM_STARS <= 72)
        size = 3;
    return size;
}

signed char Map_Scale_To_Zoom_Level(void)
{
    short level;

    if (cur_map_scale == 10)
        level = (max_zoom_count < 0) ? max_zoom_count : 0;
    else if (cur_map_scale == 15)
        level = (max_zoom_count < 1) ? max_zoom_count : 1;
    else if (cur_map_scale == 20)
        level = (max_zoom_count < 2) ? max_zoom_count : 2;
    else
        level = (max_zoom_count < 3) ? max_zoom_count : 3;
    return level;
}

short N_Colony_Owners(short star_id)
{
    char seen[8];
    short planet_id;
    short n;
    short j;
    short colony_id;
    short owner;

    n = 0;
    memset(seen, 0, 8);
    for (j = 0; j < 5; j++) {
        planet_id = star[star_id].planets[j];
        if (planet_id > -1) {
            colony_id = planet[planet_id].colony;
            if (colony_id > -1) {
                owner = colony[colony_id].owner;
                if (!seen[owner]) {
                    n++;
                    seen[owner] = 1;
                }
            }
        }
    }
    return n;
}

void Colony_Owners(short star_id, short *counts, short *n_owners, char contacted_only)
{
    short i;
    short j;
    short owner;
    short planet_id;
    short colony_id;
    char ok;

    *n_owners = 0;
    for (i = 0; i < 8; i++)
        counts[i] = 0;
    for (j = 0; j < 5; j++) {
        planet_id = star[star_id].planets[j];
        if (planet_id > -1) {
            colony_id = planet[planet_id].colony;
            if (colony_id > -1) {
                if (colony[colony_id].owner > -1) {
                    owner = colony[colony_id].owner;
                    if (!contacted_only || owner == PLAYER_NUM)
                        ok = 1;
                    else {
                        short player_num;
                        short other;
                        char result;

                        player_num = PLAYER_NUM;
                        other = owner;
                        if (other < 0 || other >= NUM_PLAYERS)
                            result = 0;
                        else
                            result = player[player_num].contact[other];
                        ok = result;
                    }
                    if (ok) {
                        if (counts[owner] == 0)
                            (*n_owners)++;
                        counts[owner]++;
                    }
                }
            }
        }
    }
    star_id = 0;    /* dead store: reproduces the original's register choice (refsearch), no natural spelling yet */
}

char N_Food_Planets_In_System(short star_id)
{
    short n;
    short j;
    short planet_id;

    n = 0;
    for (j = 0; j < 5; j++) {
        planet_id = star[star_id].planets[j];
        if (planet_id > -1) {
            if (planet[planet_id].food > 0)
                n++;
        }
    }
    return n;
}

char N_Planets_In_System(short star_id)
{
    char n;
    short j;
    short planet_id;

    n = 0;
    for (j = 0; j < 5; j++) {
        planet_id = star[star_id].planets[j];
        if (planet_id != -1) {
            if (planet[planet_id].type == 3)
                n++;
        }
    }
    return n;
}

short N_Player_Ships(short player_num)
{
    short n;
    short i;

    n = 0;
    for (i = 0; i < 500; i++) {
        if (Ship_Owner(i) == player_num && ship[i].status < 3)
            n++;
    }
    return n;
}

char N_Satellites(short star_id)
{
    char n;
    short j;

    n = 0;
    for (j = 0; j < 5; j++) {
        if (star[star_id].planets[j] != (short)-1)
            n++;
    }
    return n;
}

char No_Planets_In_System(short star_id)
{
    return N_Planets_In_System(star_id) == 0;
}

short N_Turns_To_Star(short from_star, short to_star)
{
    short from[2];
    char result[16];
    short turns;

    turns = -1;
    from[0] = from_star;
    from[1] = -1;
    Ships_Try_To_Move_To(from, to_star, result);
    if (result[5])
        turns = (unsigned char)result[4];
    return turns;
}

void Planet_Data_Screen(void)
{
}

char Planet_Has_Outpost(short planet_id)
{
    short colony_id;
    char found;

    found = 0;
    if (planet_id != -1) {
        colony_id = planet[planet_id].colony;
        if (colony_id != -1) {
            if (colony[colony_id].outpost)
                found = 1;
        }
    }
    return found;
}

short Planet_Index(short star_id, short slot)
{
    return star[star_id].planets[slot];
}

char Planet_Number(short planet_id)
{
    short star_id;
    short found;
    short j;
    char n;

    star_id = planet[planet_id].star;
    found = 0;
    j = 0;
    n = 0;
    for (j = 0; j < 5 && !found; j++) {
        if (planet_id == star[star_id].planets[j])
            found = 1;
        else if (star[star_id].planets[j] > -1)
            n++;
    }
    return n;
}

short Planet_Type(short star_id, short slot)
{
    short planet_id;

    planet_id = star[star_id].planets[slot];
    return planet[planet_id].type;
}

int Player_Has_Artemis_Net(struct s_player *p, struct s_star *s)
{
    short idx;

    idx = p - player;
    return (s->artemis_net >> idx) & 1;
}

char Player_Has_Colony(short player_num, short star_id)
{
    return Test_Bit_Field(star[star_id].colony_bits, player_num) != 0;
}

char Star_Has_Dimensional_Portal(struct s_star *s)
{
    return s->dimensional_portal != 0;
}

char Star_Has_Artemis_Net(struct s_star *s)
{
    return s->artemis_net != 0;
}

int Player_Has_Dimensional_Portal(struct s_player *p, struct s_star *s)
{
    short idx;

    idx = p - player;
    return (s->dimensional_portal >> idx) & 1;
}

int Player_Has_Jumpgate(short player_num, short star_id)
{
    return (star[star_id].jumpgate >> player_num) & 1;
}

char Player_Has_Outpost(short player_num, short star_id)
{
    char found;
    short planet_id;
    short j;
    short colony_id;

    found = 0;
    for (j = 0; j < 5 && !found; j++) {
        planet_id = star[star_id].planets[j];
        if (planet_id > -1) {
            colony_id = planet[planet_id].colony;
            if (colony_id > -1) {
                if (colony[colony_id].outpost)
                    found = 1;
            }
        }
    }
    return found;
}

int Player_Has_Stargate(short player_num, short star_id)
{
    return (star[star_id].stargate >> player_num) & 1;
}

char Player_Is_Omniscient(short player_num)
{
    return One_Leader_With_Galactic_Lore(player_num) || player[player_num].omniscient;
}

char Player_Has_Visited(short player_num, short star_id)
{
    return star[star_id].visited & (1 << player_num);
}

char Player_Sighted_Monster(short player_num, short star_id)
{
    char monster;
    char visited;

    monster = (star[star_id].special == 9);
    visited = star[star_id].visited & (1 << player_num);
    if (monster && visited)
        return 1;
    return 0;
}

short Players_Home_Star(short star_id)
{
    short home;
    short j;
    short p;
    short planet_id;

    home = -1;
    for (j = 0; j < 5 && home == -1; j++) {
        planet_id = star[star_id].planets[j];
        if (planet_id > -1) {
            for (p = 0; p < NUM_PLAYERS; p++) {
                if (player[p].home_planet == planet_id)
                    home = p;
            }
        }
    }
    return home;
}

int Random_With_Restore(int n)
{
    unsigned long seed;
    short r;

    seed = Get_Random_Seed();
    r = Random(n);
    Set_Random_Seed(seed);
    return r;
}

void Randomize_List(short *list, short count, char use_clock)
{
    short i;
    short a;
    short b;

    for (i = 0; i < count * 3 / 2; i++) {
        if (use_clock) {
            a = clock() % count;
            b = clock() % count;
        } else {
            a = Random(count) - 1;
            b = Random(count) - 1;
        }
        if (a != b) {
            short t;

            t = list[a];
            list[a] = list[b];
            list[b] = t;
        }
    }
}

long Read_Random_Seed(void)
{
    FILE *fp;
    long seed;

    fp = fopen("seed", "rt");
    fscanf(fp, "%ld", &seed);
    fclose(fp);
    return seed;
}

void Set_All_Visited_Flags(void)
{
    short i;

    for (i = 0; i < NUM_STARS; i++)
        star[i].visited |= 1 << PLAYER_NUM;
}

void Set_Player_Font_Style(short player_num, unsigned char selected)
{
    unsigned char colors[8];
    unsigned char style;
    short zoom_style;                   /* Zoom_Level_Font_Style() written out (the original's code is inline) */

    if (cur_map_scale == 10)
        zoom_style = 3;
    else if (cur_map_scale == 15)
        zoom_style = 2;
    else if (cur_map_scale == 20)
        zoom_style = 2;
    else if (cur_map_scale == 30)
        zoom_style = 1;
    style = zoom_style;
    Get_Player_Font_Colors(player_num, style, colors, selected);
    Set_Font_Style(style, colors);
}

void Set_Sound_Volume_To_Settings(void)
{
    short volume;

    volume = (settings.music_volume < 100) ? settings.music_volume : 100;
    if (settings.music_on)
        Stream_On();
    else
        Stream_Off();
    Set_Stream_Max_Volume(volume);
    Set_Stream_Volume(volume);
    if (!settings.sound_on) {
        Stop_All_Sounds();
    } else {
        Sound_On();
        Resume_Sound(-1);
    }
    Set_Sound_Max_Volume(settings.sound_volume);
}

short Star_Id_From_Colony_Id(short colony_id)
{
    short star_id;
    short planet_id;

    star_id = -1;
    if (colony_id > -1) {
        planet_id = colony[colony_id].planet;
        if (planet_id > -1)
            star_id = planet[planet_id].star;
    }
    return star_id;
}

char Star_Is_Orion(short star_id)
{
    return strcmp(star[star_id].name, "Orion") == 0;
}

char Star_Is_Outpost_Star(short star_id)
{
    unsigned char n_outposts;
    unsigned char n_colonies;
    short j;
    short planet_id;
    short colony_id;

    n_outposts = 0;
    n_colonies = 0;
    for (j = 0; j < 5; j++) {
        planet_id = star[star_id].planets[j];
        if (planet_id != -1) {
            colony_id = planet[planet_id].colony;
            if (colony_id != -1) {
                if (colony[colony_id].outpost)
                    n_outposts++;
                else
                    n_colonies++;
            }
        }
    }
    if (n_outposts > 0 && n_colonies == 0)
        return 1;
    return 0;
}

short Star_Owner(short star_id, short player_num)
{
    short counts[8];
    short n_owners;
    short owner;
    short best;
    short most;
    short i;
    char omniscient;                    /* Player_Is_Omniscient written out (the original's code is inline) */

    owner = -1;
    omniscient = One_Leader_With_Galactic_Lore(player_num) || player[player_num].omniscient;
    Colony_Owners(star_id, counts, &n_owners, !omniscient);
    if (counts[PLAYER_NUM] > 0) {
        owner = PLAYER_NUM;
    } else {
        best = -1;
        most = 0;
        for (i = 0; i < NUM_PLAYERS; i++) {
            if (most < counts[i]) {
                best = i;
                most = counts[i];
            }
        }
        if (best > -1)
            owner = best;
    }
    return owner;
}

int User_Box(char *flag, char *message, short type)
{
    char text[100];
    int result;

    result = -1;
    switch (type) {
        case 1:
            Set_Refresh_Full();
            *flag = 1;
            result = Confirmation_Box(message);
            break;
        case 2:
            strcpy(text, temp_string);
            Set_Refresh_Full();
            *flag = 1;
            Text_Box(text, message);
            break;
        case 3:
            Set_Refresh_Full();
            *flag = 1;
            Warning_Box(message);
            break;
        case 4:
            if (global_var < 0)
                global_var = 126;
            Set_Refresh_Full();
            *flag = 1;
            Timed_Text_Box(text, message, global_var);
            break;
        case 5:
            if (global_var < 0)
                global_var = 126;
            Set_Refresh_Full();
            *flag = 1;
            Timed_Text_Box(0, message, global_var);
            *flag = 1;
            Set_Refresh_Stencil();
            global_var = 0;
            return result;
        default:
        case 0:
            Set_Refresh_Full();
            *flag = 1;
            Message_Box(message);
            break;
    }
    *flag = 1;
    Set_Refresh_Stencil();
    return result;
}

int First_Ship_Orbiting_Star(struct s_star *s)
{
    int count;
    int ids;

    count = 2;
    Star_XY_To_Ship_Id(s, &ids, &count);
    return ids;
}

Star_XY_To_Ship_Id(struct s_star *s, short *ids, short *count)
{
    short max;
    short i;

    max = *count;
    if (max < 1 || max > NUM_SHIPS)
        max = NUM_SHIPS;
    *count = 0;
    for (i = 0; i < NUM_SHIPS; i++) {
        if (max < *count)
            break;
        if (star[i].x == s->x && star[i].y == s->y) {
            ids[*count] = i;
            (*count)++;
        }
    }
}

short XY_To_Star_Id(short x, short y)
{
    short id;
    short found;
    short i;

    id = -1;
    found = 0;
    for (i = 0; i < NUM_STARS + 1 && !found; i++) {
        if (star[i].x == x && star[i].y == y) {
            found = 1;
            id = i;
        }
    }
    return id;
}

short Zoom_Level_Font_Style(void)
{
    short style;

    if (cur_map_scale == 10)
        style = 3;
    else if (cur_map_scale == 15)
        style = 2;
    else if (cur_map_scale == 20)
        style = 2;
    else if (cur_map_scale == 30)
        style = 1;
    return style;
}

char Star_Guarded_By_Monster(short star_id, short *monster)
{
    char found;
    short i;
    short node;
    short ship_id;
    struct s_ship *s;

    *monster = 0;
    found = 0;
    for (i = 0; i < ship_stack_count && !found; i++) {
        node = ship_stack_start[i];
        ship_id = ship_node[node].ship;
        do {
            s = &ship[ship_id];
            if (s->status == 0 && s->owner >= 8 && s->location == star_id) {
                *monster = s->owner;
                found = 1;
                break;
            }
            node = ship_node[node].next;
            if (node != -1)
                ship_id = ship_node[node].ship;
        } while (node != -1);
    }
    return found;
}

char At_Least_One_Ship_At_Location(short location)
{
    char found;
    short i;

    found = 0;
    for (i = 0; i < ship_icon_count; i++) {
        if (ship_icon[i].location == location)
            found = 1;
    }
    return found;
}

short Get_N_Remaining_Humans(void)
{
    short n;
    short i;

    n = 0;
    for (i = 0; i < NUM_PLAYERS; i++) {
        if (player[i].type == 100 && player[i].eliminated == 0)
            n++;
    }
    return n;
}

void Get_Picture_Actual_Size(char *picture, short width, short height, short *actual_width, short *actual_height)
{
    short x1;
    short y1;

    Push_Block(screen_seg);
    global_bitmap_seg = Allocate_Next_Block(screen_seg, Get_Bitmap_Size(width, height) + 100);
    Create_Blank_Bitmap(width, height, global_bitmap_seg);
    Draw_Picture_To_Bitmap(global_bitmap_seg, picture);
    Get_Bitmap_Actual_Size(global_bitmap_seg, &x1, &y1, actual_width, actual_height);
    Pop_Block(screen_seg);
}

void Draw_Multi_Colored_Box(short x1, short y1, short x2, short y2, char *colors, short start)
{
    short reversed_start;
    short i;
    short j;
    short rotation;
    char reversed[8];

    reversed_start = (7 - start > 0) ? 7 - start : 0;
    rotation = start;
    for (i = 0, j = 7; i < 8; i++) {
        reversed[j] = colors[i];
        --j;
    }
    Multi_Colored_Line(x1, y1, x2, y1, colors, rotation);
    Multi_Colored_Line(x1 + 1, y1 + 1, x2 - 1, y1 + 1, colors, reversed_start);
    Multi_Colored_Line(x1 + 2, y1 + 2, x2 - 2, y1 + 2, colors, rotation);
    Multi_Colored_Line(x2, y1, x2, y2, colors, rotation);
    Multi_Colored_Line(x2 - 1, y1 + 1, x2 - 1, y2 - 1, colors, reversed_start);
    Multi_Colored_Line(x2 - 2, y1 + 2, x2 - 2, y2 - 2, colors, rotation);
    Multi_Colored_Line(x1, y2, x2, y2, reversed, rotation);
    Multi_Colored_Line(x1 + 1, y2 - 1, x2 - 1, y2 - 1, reversed, reversed_start);
    Multi_Colored_Line(x1 + 2, y2 - 2, x2 - 2, y2 - 2, reversed, rotation);
    Multi_Colored_Line(x1, y1, x1, y2, reversed, rotation);
    Multi_Colored_Line(x1 + 1, y1 + 1, x1 + 1, y2 - 1, reversed, reversed_start);
    Multi_Colored_Line(x1 + 2, y1 + 2, x1 + 2, y2 - 2, reversed, rotation);
}

static char saved_mouse_list[120];
static short saved_mouse_list_count;

void Save_Mouse_List(void)
{
    saved_mouse_list_count = (current_mouse_list_count > 10) ? 10 : current_mouse_list_count;
    memcpy(saved_mouse_list, current_mouse_list, saved_mouse_list_count * 12);
}

void Restore_Mouse_List(void)
{
    Set_Mouse_List(saved_mouse_list, saved_mouse_list_count);
    saved_mouse_list_count = 0;
}

void Clear_Saved_Mouse_List(void)
{
    saved_mouse_list_count = 0;
}

char Was_Mouse_List_Saved(void)
{
    return saved_mouse_list_count != 0;
}

void Read_Windows_Cmdline_File(void)
{
}

void Load_H_Strings(void)
{
    int start;
    short n;
    char file_name[20];
    short pos;
    char message[200];
    int size;
    int max_length;
    int length;
    char done;
    unsigned char language;

    pos = 0;
    n = 0;
    start = 0;
    language = settings.language;
    if (language >= 6) {
        settings.language = 0;
        language = 0;
    }
    switch (language) {
        default:
        case 0:
            strcpy(file_name, "HESTRNGS.LBX");
            size = 0x34d1;
            max_length = 385;
            break;
        case 1:
            strcpy(file_name, "HGSTRNGS.LBX");
            size = 0x3d01;
            max_length = 416;
            break;
        case 2:
            strcpy(file_name, "HFSTRNGS.LBX");
            size = 0x408d;
            max_length = 280;
            break;
        case 3:
            strcpy(file_name, "HSSTRNGS.LBX");
            size = 0x3ce8;
            max_length = 417;
            break;
        case 4:
            strcpy(file_name, "HISTRNGS.LBX");
            size = 0x36cf;
            max_length = 370;
            break;
    }
    memset(h_strings, 0, sizeof(h_strings));
    Farload_Data_Static(file_name, 0, h_strings, 0, 1, size);
    done = 0;
    while (!done) {
        length = 0;
        while (h_strings[pos] != 0 && pos < sizeof(h_strings)) {
            pos++;
            length++;
        }
        if (pos + 1 > 16500)
            break;
        if (length > max_length) {
            sprintf(message, "(%s) String #%d Too Long, check terminator (strlen: %i)", file_name, n, length);
            Exit_With_Message(message);
        }
        h_string_ix[n] = start;
        pos++;
        n++;
        start = pos;
        if (n == 397)
            done = 1;
    }
}

char *H_Message(short n)
{
    unsigned short ix;

    ix = 0;
    if (n >= 0 && n < 397)
        ix = h_string_ix[n];
    return h_strings + ix;
}

void Reload_Language_Strings(void)
{
    char font_file[20];

    if (settings.language == 1)
        settings.language = 0;
    settings.language = 0;
    Load_H_Strings();
    Load_Russ_Strings();
    Load_E_Strings();
    font_file[0] = 0;
    Get_Font_File(font_file);
    Load_Font_File(font_file);
    Load_Leader_Titles();
    Set_Language_Race_Names();
    Load_Tech_Names();
    Update_Ship_Names_To_New_Language();
}

void Load_Language_Fonts(void)
{
    char font_file[20];

    font_file[0] = 0;
    Get_Font_File(font_file);
    Load_Font_File(font_file);
}

void Get_Font_File(char *font_file)
{
    switch (settings.language) {
        default:
        case 0:
            strcpy(font_file, "fonts.lbx");
            break;
        case 1:
            strcpy(font_file, "fontsg.lbx");
            break;
        case 2:
            strcpy(font_file, "fontsf.lbx");
            break;
        case 4:
            strcpy(font_file, "fontsi.lbx");
            break;
        case 3:
            strcpy(font_file, "fontss.lbx");
            break;
    }
}

void Write_Language_Setting_File(void)
{
    char buffer[80];
    FILE *fp;

    fp = fopen(language_ini, "wt");
    if (fp) {
        itoa(settings.language, buffer, 10);
        fputs(buffer, fp);
        fclose(fp);
    }
}

void Get_Officer_Data_LBX_Name(char *name)
{
    switch (settings.language) {
        default:
        case 0:
            strcpy(name, "HERODATA.LBX");
            break;
        case 1:
            strcpy(name, "HERODATG.LBX");
            break;
        case 2:
            strcpy(name, "HERODATF.LBX");
            break;
        case 3:
            strcpy(name, "HERODATS.LBX");
            break;
        case 4:
            strcpy(name, "HERODATI.LBX");
            break;
    }
}

void Load_Leader_Titles(void)
{
    char file_name[20];
    short i;
    char *data;

    if (screen_seg == 0)
        return;
    i = 0;
    Get_Officer_Data_LBX_Name(file_name);
    do {
        Push_Block(screen_seg);
        data = Far_Reload_Next_Data(file_name, 0, screen_seg, i, 1, 59);
        strcpy(leaders[i].title, data + 0x0f);
        i++;
        Pop_Block(screen_seg);
    } while (i < 67);
}

void Get_Monetary_Unit_String(char *unit)
{
    switch (settings.language) {
        default:
        case 0:
        case 2:
        unit = unit;
        case 3:
            strcpy(unit, "BC");
            break;
        case 1:
            strcpy(unit, "MC");
            break;
        case 4:
            strcpy(unit, "BC");
            break;
    }
}

static void Set_Language_Race_Names(void)
{
    short i;
    short race;

    for (i = 0; i < NUM_PLAYERS; i++) {
        race = 0;
        if (player[i].type != 100) {
            race = player[i].race;
            if (race > -1 && race < 20)
                strcpy(player[i].race_name, race_names[race]);
        }
    }
}
