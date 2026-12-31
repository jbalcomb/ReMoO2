/* MAINSCR2.C - main screen helpers (Master of Orion II 1.31, D:\MOX\OTHERS\MAINSCR2.C). Draft reconstructed
   from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#pragma pack(1)
struct s_saved_boxes {
    char f0[6];
    short f6;                           /* +6 */
    char f8;                            /* +8 */
};
struct s_box_off_flag {
    char f0[4];
    short f4;                           /* +4 */
};
struct s_moveable_box {
    char f00[4];
    short f4;                           /* +0x04 */
    short f6;                           /* +0x06 */
    char f08[0x3a - 8];
    short f3a;                          /* +0x3a */
    char f3c[4];
    short f40;                          /* +0x40 */
    short f42;                          /* +0x42 */
};
struct s_fleet_box_m {
    char f00[0x0c];
    short count;                        /* +0x0c */
};
struct s_planet {                       /* 17 bytes */
    short colony;                       /* +0x00 */
    char f02[0x11 - 2];
};
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01[0x169 - 1];
};
struct s_cship {                        /* 129 bytes */
    char f00[0x11];
    unsigned char type;                 /* +0x11 */
    char f12[0x64 - 0x12];
    unsigned char status;               /* +0x64 */
    char f65[0x81 - 0x65];
};
struct s_star_ms2 {                     /* 113 bytes */
    char f00[0x1f];
    char f1f[0x71 - 0x1f];              /* +0x1f bit field */
};
#pragma pack()

extern short fleet_box_ship_stack;
extern short PLAYER_NUM;
extern short current_screen;
extern short return_screen;
void Deactivate_Help_List(void);
void Assign_Auto_Function(void (*f)(void), short n);
void Draw_Mini_Main_Screen(void);
void Clear_Fields(void);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
void Disable_Draw_All_Fields(void);
void Enable_Draw_All_Fields(void);
void Set_Page_Off(void);
extern short ship_stack_start[];
short Ship_Stack_Star_Id(short node);
char Can_Change_Star_Name(short star_num);
short New_Colony_Selection_Popup(short star_num, char a);
short Fleet_Movement_Ship_Id(short n);
extern struct s_cship *ship;
extern struct s_fleet_box_m fleet_box;
void Make_New_Colony(short planet_id, short player_num);
void Make_New_Outpost(short planet_id, short player_num);
short New_Outpost_Selection_Popup(short star_num);
short Drop_Troops_Selection_Popup(short star_num);
extern struct s_planet *planet;
extern struct s_colony *colony;
short Get_Fleet_Box_Selected_Ship_Ids(short *ids, short max, short type);
short Unload_Transports(struct s_colony *c, short *ships, int n);
void Update_Ship_Icons_In_Between_Turns(void);
void Set_Window(short x1, short y1, short x2, short y2);
void Clip_On(void);
void Clip_Off(void);
void Reset_Window(void);
void Add_Star_Fields(void);
short Add_Hot_Key(char *key);
static void Redraw_Main_Screen_After_Popups(char redraw);
static void Check_Fleet_Movement_Box_Status(void);
static void Restore_Fleet_Box_Palette(void);
static void Draw_Main_Screen_For_Star_Distances(void);
void _Darken_Fill(short x1, short y1, short x2, short y2);
void Copy_Off_To_Back(void);
void Mark_Time(void);
void Release_Time(short n);
short Get_Input(void);
short Scan_Input(void);
extern short scanned_field;
struct s_mouse_list {                   /* fields.c */
    short image_num;
    short center_offset;
    short x1;
    short y1;
    short x2;
    short y2;
};
static struct s_mouse_list mouse_list_from[5] = {
    { 17, 0, 0, 0, 639, 479 }, { 1, 0, 0, 21, 0, 479 }, { 1, 0, 0, 0, 639, 21 },
    { 1, 0, 527, 0, 639, 479 }, { 1, 0, 11, 434, 617, 479 }
};
static struct s_mouse_list mouse_list_to[5] = {
    { 18, 0, 0, 0, 639, 479 }, { 1, 0, 0, 21, 0, 479 }, { 1, 0, 0, 0, 639, 21 },
    { 1, 0, 527, 0, 639, 479 }, { 1, 0, 11, 434, 617, 479 }
};
char main_screen_fade_in_flag;
char in_reports_phase;
char force_main_screen_fade;
extern short star_button[];
extern short NUM_STARS;
extern short first_node_ptr_in_stack;
extern short fleet_icon_buttons_added;
extern short screen_data[];
short Planet_Orbit(short planet_id);
void Colony_Landing_Screen(void);
extern char draw_main_screen_to_back;
void Fade_Into_Screen(void (*draw)(void), char *flag, short palette);
void Draw_Main_Screen_Filled(short copy);
void Load_Player_Ship_Palette(short player_num);
void Deactivate_Auto_Function(void);
void Set_Mouse_List(void *list, short count);
extern char mouse_list_arrow[];
void Set_Refresh_Stencil(void);
extern char previous_screen;
void Fast_Fade_Out(void);
void Add_Map_Fields(void);
static void Do_Begin_Of_Turn(void);
extern char reloaded_ship_palette;
extern signed char global_var;
extern struct s_star_ms2 *star;
void Draw_Main_Main_Screen(void);
void Highlight_Star(short star_num);
void Get_Star_Draw_Coords(short star_num, short *x, short *y);
unsigned Parsecs_Between_Stars(short a, short b);
short Test_Bit_Field(char *bits, short bit);
void Set_Outline_Color(short a, short b);
void Set_Font_Style_Outline(short style, unsigned char *colors);
void Change_Font_Style(short style);
void Print_Right(short x, short y, char *text);
void Draw_Directional_Multi_Colored_Line(short x1, short y1, short x2, short y2, unsigned char *colors, short start);
extern unsigned char ship_direction_line_green_colors[];
extern short multi_colored_line_start;
extern char officer_screen_return_screen;
char Enemy_Ship_Going_To_My_Colony(void);
extern char something_interesting_happened[];
extern char next_turn_hit;
extern short animated_star;
extern char check_next_turn_exit_field;
void Get_Player_Font_Colors(short player_num, short style, unsigned char *colors, char selected);
void Set_Font_Style(long style_num, unsigned char *colors);
char *H_Message(short n);
struct s_player_m {                     /* 3753 bytes */
    char f000[0x15];
    char name[0x36 - 0x15];             /* +0x15 */
    short freighters;                   /* +0x36 */
    short f38;                          /* +0x38 */
    char f3a[0xea9 - 0x3a];
};
extern struct s_player_m *player;
short N_Freighters_Player_Can_Scrap(short player_num);
int Slider_Popup(short a, short b, short c, char *title, short d);
short User_Box(char *flag, char *text, short type);
void Set_Scrap_Freighters_Help_List(void);
void Do_Player_Colony_Calculations(short player_num);
char *strcpy(char *d, const char *s);
#pragma intrinsic(strcpy)
int sprintf(char *buf, const char *fmt, ...);
short Get_String_Width(char *s);
short Get_Font_Height(void);
void Set_Palette_Changes(short start, short end);
void Update_Glass_Remap_Colors(void);
void Draw_Darkened_Box(short x, short y, short width, short height, char color);
void Print(short x, short y, char *s);
void Do_Next_Turn(short *done, char auto_mode);
void Fill(short x1, short y1, short x2, short y2, short color);
void _TOGGLE_PAGES(void);
void Show_Command_Points(int player_num);
extern struct s_saved_boxes saved_boxes;
extern struct s_box_off_flag box_off_flag;
extern struct s_moveable_box moveable_box;

short Ship_Stack_From_Saved_Array(void);
void Vanish_Fleet_Movement_Box(void);
void Fade_Into_Main_Screen(void);
short Moveable_Box_Selected(short n);
extern char skip_draw_system_planets;
static void Main_Screen_Report_Handler(char *flag);
char Must_Display_Reports(short player_num);
extern long stardate_at_beg_of_turn;
extern long stardate;
extern char already_faded_into_main_screen;
extern char at_least_one_report;
extern char mainscr_palette;
char Is_Main_Screen_Palette(void);
void Clear_System_Display_Ship_Fields(void);
void Clear_System_Display_Loaded_Flag(void);
char Display_Report(short player_num);
extern char previous_report;
extern char settings[];
extern char at_least_one_tactical_combat;
void Set_Page_Off(void);
extern short global_esc;
void Allocate_First_Screen_Seg(short n);
extern short ship_icon_player_id;
extern short eta_star_id;
extern short icon_overlay_x;
extern short icon_overlay_y;
void Clear_Main_Screen_Fields(void);
void Update_Star_Owners(void);
void Build_Ship_Icons(void);
extern char game_type;
char Box_Was_Open(short n);
void Draw_Main_Screen(void);
void Restore_Boxes(void);
void Reload_Ship_Selection_Status(void);

static void Begin_Of_Turn(char *flag)
{
    char open;
    char redraw;

    *flag = 0;
    redraw = 1;
    Main_Screen_Report_Handler(flag);
    if (global_esc == 1)
        return;
    Allocate_First_Screen_Seg(5);
    ship_icon_player_id = -1;
    eta_star_id = -1;
    icon_overlay_x = -1;
    icon_overlay_y = -1;
    Clear_Main_Screen_Fields();
    Update_Star_Owners();
    Build_Ship_Icons();
    if (game_type != 1 && (Box_Was_Open(2) || Moveable_Box_Selected(2)))
        Check_Fleet_Movement_Box_Status();
    Disable_Draw_All_Fields();
    Assign_Auto_Function(Draw_Main_Screen, 2);
    Box_Was_Open(0);
    open = Box_Was_Open(2);
    Restore_Boxes();
    if (open || Moveable_Box_Selected(2))
        Reload_Ship_Selection_Status();
    if (open)
        Restore_Fleet_Box_Palette();
    Enable_Draw_All_Fields();
    if (flag || redraw)                 /* no effect, but the game keeps both values up to here */
        redraw = 0;
}

void Building_Outposts_In_Main_Screen(void)
{
    char done_all;
    short saved;
    short ship_id;
    short s;
    short planet_id;
    char found;
    short i;
    short star_id;
    short node;
    short x;
    short y;

    saved = settings[4];
    found = 0;
    done_all = 0;
    node = ship_stack_start[fleet_box_ship_stack];
    star_id = Ship_Stack_Star_Id(node);
    if (settings[4])
        settings[4] = 0;
    Assign_Auto_Function(Draw_Mini_Main_Screen, 1);
    Clear_Fields();
    x = moveable_box.f40;
    y = moveable_box.f42;
    if (x + moveable_box.f6 > 0x20f) {
        found = 0;
    }
    if (y + moveable_box.f4 > 0x1a5) {
        found = 0;
    }
    Vanish_Fleet_Movement_Box();
    Disable_Draw_All_Fields();
    Set_Page_Off();
    Fill(0, 0, 639, 479, 0);
    Draw_Mini_Main_Screen();
    _TOGGLE_PAGES();
    Enable_Draw_All_Fields();
    planet_id = New_Outpost_Selection_Popup(star_id);
    if (planet_id > -1) {
        found = 0;
        for (i = 0; i < fleet_box.count && !found; i++) {
            s = Fleet_Movement_Ship_Id(i);
            if (ship[s].type == 4) {
                found = 1;
                ship_id = s;
            }
        }
        if (found) {
            Make_New_Outpost(planet_id, PLAYER_NUM);
            ship[ship_id].status = 5;
            if (fleet_box.count == 1)
                done_all = 1;
            first_node_ptr_in_stack = -1;
            fleet_icon_buttons_added--;
        }
    }
    if (!done_all) {
        Set_Page_Off();
        Draw_Main_Screen_Filled(1);
        Draw_Main_Screen();
        _TOGGLE_PAGES();
        Load_Player_Ship_Palette(PLAYER_NUM);
        moveable_box.f3a = 1;
        Build_Ship_Icons();
        eta_star_id = -1;
        fleet_box_ship_stack = Ship_Stack_From_Saved_Array();
        if (fleet_box_ship_stack == -1)
            Vanish_Fleet_Movement_Box();
    }
    settings[4] = saved;
    current_screen = return_screen;
    Clear_Fields();
    Deactivate_Auto_Function();
    Clear_System_Display_Loaded_Flag();
}

static void Check_Fleet_Movement_Box_Status(void)
{
    fleet_box_ship_stack = Ship_Stack_From_Saved_Array();
    if (fleet_box_ship_stack == -1) {
        Vanish_Fleet_Movement_Box();
        saved_boxes.f8 = 0;
        saved_boxes.f6 = box_off_flag.f4;
    }
}

void Distance_Between_Stars_Screen(void)
{
    short map_field;
    short esc_key;
    short full;
    short done;
    short input;
    short i;

    done = 0;
    Clear_Fields();
    Clear_Main_Screen_Fields();
    Set_Window(22, 22, 527, 421);
    Clip_On();
    Add_Star_Fields();
    Clip_Off();
    Reset_Window();
    esc_key = Add_Hot_Key("\x1b");
    map_field = Add_Hidden_Field(22, 22, 506, 400, "", 41);
    full = Add_Hidden_Field(0, 0, 639, 479, "", 0);
    Assign_Auto_Function(Draw_Main_Screen_For_Star_Distances, 2);
    screen_data[3] = -1;
    screen_data[4] = -1;
    Set_Page_Off();
    Draw_Main_Screen_Filled(0);
    Set_Palette_Changes(0, 255);
    Update_Glass_Remap_Colors();
    _Darken_Fill(0, 0, 21, 479);
    _Darken_Fill(0, 0, 639, 21);
    _Darken_Fill(527, 0, 639, 479);
    _Darken_Fill(21, 421, 527, 479);
    Copy_Off_To_Back();
    global_var = -1;
    while (!done) {
        Mark_Time();
        input = Get_Input();
        scanned_field = Scan_Input();
        if (screen_data[3] == -1)
            Set_Mouse_List(mouse_list_from, 5);
        else
            Set_Mouse_List(mouse_list_to, 5);
        for (i = 0; i < NUM_STARS; i++) {
            if (input == star_button[i])
                screen_data[3] = i;
            else if (input == -star_button[i])
                done = 1;
        }
        if (input == full || input == -full || input == -map_field || input == -1009 || input == esc_key)
            done = 1;
        if (!done) {
            Set_Page_Off();
            Draw_Main_Screen_For_Star_Distances();
            _TOGGLE_PAGES();
        }
        Release_Time(1);
    }
    Set_Mouse_List(mouse_list_arrow, 1);
    current_screen = 0;
}

static void Do_Begin_Of_Turn(void)
{
    char flag;
    short done;
    unsigned char colors[8];
    char buf[80];
    char enemy;
    short x;
    short y;
    short w;
    short h;

    in_reports_phase = 1;
    global_var = 0;
    Begin_Of_Turn(&flag);
    officer_screen_return_screen = 0x27;
    enemy = Enemy_Ship_Going_To_My_Colony();
    if (!settings[1] && !flag && !something_interesting_happened[PLAYER_NUM] && next_turn_hit && game_type == 0
        && !enemy) {
        animated_star = -1;
        check_next_turn_exit_field = 1;
        Disable_Draw_All_Fields();
        Assign_Auto_Function(Draw_Mini_Main_Screen, 1);
        Set_Page_Off();
        Draw_Mini_Main_Screen();
        Get_Player_Font_Colors(PLAYER_NUM, 3, colors, 0);
        Set_Font_Style(3, colors);
        sprintf(buf, H_Message(0xe9), player[PLAYER_NUM].name, stardate / 10, stardate % 10);
        w = Get_String_Width(buf) + 8;
        h = Get_Font_Height() + 4;
        x = (506 - w) / 2 + 21;
        y = (400 - h) / 2 + 21;
        Set_Palette_Changes(0, 255);
        Update_Glass_Remap_Colors();
        Draw_Darkened_Box(x, y, w, h, colors[1]);
        Print(x + 8, y + 6, buf);
        _TOGGLE_PAGES();
        Enable_Draw_All_Fields();
        Do_Next_Turn(&done, 1);
    } else {
        check_next_turn_exit_field = 0;
        Set_Mouse_List(mouse_list_arrow, 1);
        next_turn_hit = 0;
        Clear_Fields();
    }
    in_reports_phase = 0;
}

static void Draw_Main_Screen_For_Star_Distances(void)
{
    short sy2;
    short sx2;
    unsigned char colors1[8] = { 112, 114, 113, 114, 114, 114, 114, 114 };
    unsigned char colors2[8] = { 76, 80, 78, 80, 80, 80, 80, 80 };
    short sy1;
    short i;
    char buf[80];
    short from;
    short sx1;
    char done;
    short width;
    unsigned d;

    from = screen_data[3];
    Draw_Mini_Main_Screen();
    Draw_Main_Main_Screen();
    Set_Window(22, 22, 527, 421);
    Clip_On();
    global_var = screen_data[4];
    if (from > -1) {
        Highlight_Star(from);
        done = 0;
        for (i = 0; i < NUM_STARS && !done; i++) {
            if (star_button[i] == scanned_field && i != from) {
                done = 1;
                screen_data[4] = i;
            }
            if (screen_data[4] > -1 && from != screen_data[4] && global_var == screen_data[4]) {
                Get_Star_Draw_Coords(from, &sx1, &sy1);
                Get_Star_Draw_Coords(screen_data[4], &sx2, &sy2);
                d = Parsecs_Between_Stars(from, screen_data[4]);
                if (Test_Bit_Field(star[from].f1f, screen_data[4])) {
                    Set_Outline_Color(0, 0);
                    Set_Font_Style_Outline(2, colors2);
                    strcpy(buf, H_Message(0xea));
                    Change_Font_Style(1);
                } else {
                    Set_Outline_Color(0, 0);
                    Set_Font_Style_Outline(2, colors1);
                    sprintf(buf, H_Message(0xeb), d);
                }
                width = Get_String_Width(buf);
                if (sx2 + 10 + width > 522)
                    Print_Right(522, sy2, buf);
                else
                    Print(sx2 + 10, sy2, buf);
                Draw_Directional_Multi_Colored_Line(sx1, sy1, sx2, sy2, ship_direction_line_green_colors,
                                                    multi_colored_line_start);
            }
        }
    }
    multi_colored_line_start = (multi_colored_line_start + 1) % 8;
    Clip_Off();
    Reset_Window();
}

static void Main_Screen_Report_Handler(char *flag)
{
    char redraw;
    char must;
    char last;

    *flag = Must_Display_Reports(PLAYER_NUM);
    if (stardate_at_beg_of_turn && stardate_at_beg_of_turn != stardate)
        already_faded_into_main_screen = 0;
    if (*flag) {
        at_least_one_report = 1;
        mainscr_palette = 0xff;
        Assign_Auto_Function(Draw_Mini_Main_Screen, 1);
        if (stardate_at_beg_of_turn != stardate) {
            if (!Is_Main_Screen_Palette()) {
                Fade_Into_Main_Screen();
            } else {
                Set_Page_Off();
                Draw_Mini_Main_Screen();
                _TOGGLE_PAGES();
            }
            stardate_at_beg_of_turn = stardate;
        }
        do {
            already_faded_into_main_screen = 0;
            Clear_System_Display_Ship_Fields();
            Clear_System_Display_Loaded_Flag();
            Allocate_First_Screen_Seg(5);
            previous_report = Display_Report(PLAYER_NUM);
            if (previous_report == 2 || previous_report == 5 || previous_report == 6
                || (previous_report == 7 && settings[9]))
                redraw = 1;
            else
                redraw = 0;
            if (global_esc == 1)
                return;
            must = Must_Display_Reports(PLAYER_NUM);
            last = must == 3;
            if (redraw && !last) {
                skip_draw_system_planets = Moveable_Box_Selected(0);
                Fade_Into_Main_Screen();
                already_faded_into_main_screen = 1;
            }
        } while (must);
        Assign_Auto_Function(Draw_Main_Screen, 1);
    } else if (at_least_one_tactical_combat) {
        if (Moveable_Box_Selected(2) || Moveable_Box_Selected(0))
            force_main_screen_fade = 1;
        at_least_one_tactical_combat = 0;
    }
}

void Planet_Colonization_In_Main_Screen(void)
{
    short s;
    char done_all;
    char landing;
    short saved;
    short i;
    short ship_id;
    char found;
    short planet_id;
    short star_id;

    saved = settings[4];
    found = 0;
    done_all = 0;
    i = ship_stack_start[fleet_box_ship_stack];
    star_id = Ship_Stack_Star_Id(i);
    landing = 0;
    Can_Change_Star_Name(star_id);
    if (settings[4])
        settings[4] = 0;
    Assign_Auto_Function(Draw_Mini_Main_Screen, 1);
    Clear_Fields();
    i = moveable_box.f40;
    s = moveable_box.f42;
    if (i + moveable_box.f6 > 0x20f) {
        found = 0;
    }
    if (moveable_box.f4 + s > 0x1a5) {
        found = 0;
    }
    Vanish_Fleet_Movement_Box();
    Disable_Draw_All_Fields();
    Set_Page_Off();
    Fill(0, 0, 639, 479, 0);
    Draw_Mini_Main_Screen();
    _TOGGLE_PAGES();
    Enable_Draw_All_Fields();
    planet_id = New_Colony_Selection_Popup(star_id, 1);
    if (planet_id > -1) {
        found = 0;
        for (i = 0; i < fleet_box.count && !found; i++) {
            s = Fleet_Movement_Ship_Id(i);
            if (ship[s].type == 1) {
                found = 1;
                ship_id = s;
            }
        }
        if (found) {
            if (settings[6])
                landing = 1;
            Make_New_Colony(planet_id, PLAYER_NUM);
            ship[ship_id].status = 5;
            if (fleet_box.count == 1)
                done_all = 1;
            first_node_ptr_in_stack = -1;
            fleet_icon_buttons_added--;
        }
    }
    if (landing) {
        screen_data[0] = star_id;
        screen_data[1] = Planet_Orbit(planet_id);
        Colony_Landing_Screen();
        Fade_Into_Screen(Draw_Mini_Main_Screen, &draw_main_screen_to_back, 0);
    }
    if (!done_all) {
        Set_Page_Off();
        Draw_Main_Screen_Filled(1);
        Draw_Main_Screen();
        _TOGGLE_PAGES();
        Load_Player_Ship_Palette(PLAYER_NUM);
        moveable_box.f3a = 1;
        Build_Ship_Icons();
        fleet_box_ship_stack = Ship_Stack_From_Saved_Array();
        if (fleet_box_ship_stack == -1)
            Vanish_Fleet_Movement_Box();
    }
    settings[4] = saved;
    current_screen = return_screen;
    Clear_Fields();
    Deactivate_Auto_Function();
    Clear_System_Display_Loaded_Flag();
}

static void Redraw_Main_Screen_After_Popups(char redraw)
{
    if (redraw) {
        skip_draw_system_planets = Moveable_Box_Selected(0);
        Fade_Into_Main_Screen();
    }
}

static void Restore_Fleet_Box_Palette(void)
{
    fleet_box_ship_stack = Ship_Stack_From_Saved_Array();
    if (fleet_box_ship_stack == -1) {
        moveable_box.f3a = box_off_flag.f4;
    } else {
        moveable_box.f3a = 1;
        Fade_Into_Main_Screen();
        force_main_screen_fade = 0;
    }
}

void Scrap_Freighters(void)
{
    char buf2[200];
    short n;
    char open;
    short ok;

    open = ((char (*)(short))Moveable_Box_Selected)(2);
    ok = 1;
    n = N_Freighters_Player_Can_Scrap(PLAYER_NUM);
    if (n <= 0) {
        char msg[200];

        strcpy(msg, H_Message(0xe6));
        User_Box(&draw_main_screen_to_back, msg, 3);
    } else {
        int bottom;
        short k;
        short x;
        short y;

        Assign_Auto_Function(Draw_Mini_Main_Screen, 1);
        Set_Scrap_Freighters_Help_List();
        Clear_Fields();
        x = moveable_box.f40;
        y = moveable_box.f42;
        if (x + moveable_box.f6 > 0x20f)
            x = 0x20f - moveable_box.f6;
        bottom = y + moveable_box.f4;
        if (bottom > 0x1a5)
            y = 0x1a5 - moveable_box.f4;
        moveable_box.f3a = 0;
        Disable_Draw_All_Fields();
        Set_Page_Off();
        Fill(0, 0, 639, 479, 0);
        Draw_Mini_Main_Screen();
        _TOGGLE_PAGES();
        Enable_Draw_All_Fields();
        k = Slider_Popup(0, n, 0, H_Message(0xed), 0);
        if (k >= 0 && (player[PLAYER_NUM].freighters - k <= 0 || player[PLAYER_NUM].f38 - k <= 0)) {
            char buf[200];

            sprintf(buf, H_Message(0xee), player[PLAYER_NUM].f38, (player[PLAYER_NUM].f38 == 1 ? H_Message(0xf0) : H_Message(0xf1)),
                    k, (k == 1 ? H_Message(0xf0) : H_Message(0xf1)));
            ok = User_Box(&draw_main_screen_to_back, buf, 1);
        }
        if (ok && k > 0) {
            short left;

            sprintf(buf2, H_Message(0xef), k, (k == 1 ? H_Message(0xf0) : H_Message(0xf1)));
            User_Box(&draw_main_screen_to_back, buf2, 0);
            left = player[PLAYER_NUM].freighters - k > 0 ? player[PLAYER_NUM].freighters - k : 0;
            player[PLAYER_NUM].freighters = left;
            Do_Player_Colony_Calculations(PLAYER_NUM);
        }
    }
    current_screen = return_screen;
    if (open)
        moveable_box.f3a = 1;
    Clear_Fields();
    Deactivate_Auto_Function();
}

void Unloading_Transports_In_Main_Screen(void)
{
    short saved;
    char done_all;
    short ids[500];
    short star_id;
    short node;
    short c;
    short n;
    short planet_id;
    short x;
    short y;

    saved = settings[4];
    done_all = 0;
    node = ship_stack_start[fleet_box_ship_stack];
    star_id = Ship_Stack_Star_Id(node);
    if (settings[4])
        settings[4] = 0;
    Assign_Auto_Function(Draw_Mini_Main_Screen, 1);
    Clear_Fields();
    x = moveable_box.f40;
    y = moveable_box.f42;
    if (x + moveable_box.f6 > 0x20f)
        x -= x + moveable_box.f6 - 0x20f;
    if (moveable_box.f4 + y > 0x1a5)
        y -= y + moveable_box.f4 - 0x1a5;
    Vanish_Fleet_Movement_Box();
    Disable_Draw_All_Fields();
    Set_Page_Off();
    Fill(0, 0, 639, 479, 0);
    Draw_Mini_Main_Screen();
    _TOGGLE_PAGES();
    Enable_Draw_All_Fields();
    planet_id = Drop_Troops_Selection_Popup(star_id);
    if (planet_id > -1) {
        c = planet[planet_id].colony;
        if (c > -1 && colony[c].owner == PLAYER_NUM) {
            n = Get_Fleet_Box_Selected_Ship_Ids(ids, 500, 2);
            if (Unload_Transports(&colony[c], ids, n) == fleet_box.count)
                done_all = 1;
            first_node_ptr_in_stack = -1;
            fleet_icon_buttons_added--;
        }
    }
    if (!done_all) {
        Update_Ship_Icons_In_Between_Turns();
        Set_Page_Off();
        Draw_Main_Screen_Filled(1);
        Draw_Main_Screen();
        _TOGGLE_PAGES();
        Load_Player_Ship_Palette(PLAYER_NUM);
        moveable_box.f3a = 1;
        fleet_box_ship_stack = Ship_Stack_From_Saved_Array();
        if (fleet_box_ship_stack == -1)
            Vanish_Fleet_Movement_Box();
    }
    settings[4] = saved;
    current_screen = return_screen;
    Clear_Fields();
    Deactivate_Auto_Function();
    Clear_System_Display_Loaded_Flag();
}

void Reports_Screen(void)
{
    short must;
    char fade;

    current_screen = 0;
    must = (unsigned char)Must_Display_Reports(PLAYER_NUM);
    fade = 0;
    if (must)
        Set_Mouse_List(mouse_list_arrow, 1);
    Set_Refresh_Stencil();
    Assign_Auto_Function(Draw_Mini_Main_Screen, 1);
    if (stardate_at_beg_of_turn == 0) {
        if (must == 2 || must == 3 || must == 5 || must == 6 || (must == 7 && settings[9]))
            fade = 0;
        else
            fade = 1;
    } else if (previous_report == 3 && must != 3) {
        fade = 1;
    }
    if (must == 3 && previous_screen != 10)
        fade = 0;
    else if (at_least_one_tactical_combat && must)
        fade = 1;
    if (fade && !already_faded_into_main_screen) {
        at_least_one_tactical_combat = 0;
        Allocate_First_Screen_Seg(5);
        Clear_Fields();
        Clear_Main_Screen_Fields();
        Update_Star_Owners();
        Build_Ship_Icons();
        Fast_Fade_Out();
        Add_Map_Fields();
        Fade_Into_Main_Screen();
    }
    Do_Begin_Of_Turn();
    if (current_screen == 1)
        return_screen = 0x27;
    if (at_least_one_report) {
        main_screen_fade_in_flag = 1;
        Clear_System_Display_Loaded_Flag();
    } else {
        main_screen_fade_in_flag = 0;
    }
    if (Moveable_Box_Selected(2) && at_least_one_report) {
        force_main_screen_fade = 1;
        reloaded_ship_palette = 1;
    }
    if (!must)
        stardate_at_beg_of_turn = stardate;
    Deactivate_Auto_Function();
}

void Show_Command_Points_Screen(void)
{
    Deactivate_Help_List();
    Assign_Auto_Function(Draw_Mini_Main_Screen, 1);
    Clear_Fields();
    Add_Hidden_Field(0, 0, 639, 479, "\x1b", 0x29);
    Disable_Draw_All_Fields();
    Set_Page_Off();
    Fill(0, 0, 639, 479, 0);
    Draw_Mini_Main_Screen();
    _TOGGLE_PAGES();
    Enable_Draw_All_Fields();
    Show_Command_Points(PLAYER_NUM);
    current_screen = return_screen;
}
