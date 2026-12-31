/* COLXPORT.C - colony transport popup (Master of Orion II 1.31, D:\MOX\OTHERS\COLXPORT.C). Draft reconstructed
   from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#pragma pack(1)
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01;
    short planet;                       /* +0x02 */
    char f04[2];
    char outpost;                       /* +0x06 */
    char f07[0x169 - 7];
};
struct s_xplanet {                      /* 17 bytes */
    short colony;
    unsigned char star;                 /* +0x02 */
    char f03[0x11 - 3];
};
struct s_xstar {                        /* 113 bytes */
    char f00[0x2a];
    unsigned char f2a;                  /* +0x2a */
    char f2b[0x71 - 0x2b];
};
#pragma pack()
extern struct s_xplanet *planet;
extern struct s_xstar *star;
short Event_Check_Plague(short colony_id);
void Set_Colony_Font_To_Red(unsigned char a, unsigned char b);
void Set_Colony_Font_To(char a);
char *Get_Planet_Name(short planet_id);
void Squeeze_Print_Paragraph(short x, short y, short w, short h, char *text, short a);

extern struct s_colony *colony;
extern short NUM_COLONIES;
extern short NUM_PLAYERS;
extern short PLAYER_NUM;
extern char COLPUPS_LBX[];
extern char *screen_seg;
void Set_Colony_Font(void);
extern unsigned char font_color_array[];
extern short FULL_DRAW_SCREEN_FLAG;
void Set_Font_Style_Shadow_Down(short style, unsigned char *colors);
void Get_Auto_Function(void (**f)(void));
void Put_Auto_Function(void (**f)(void));
void Deactivate_Auto_Function(void);
void Assign_Auto_Function(void (*function_name)(), short delay);
void Set_Transport_Popup_Help_List(void);
void Set_Refresh_Stencil(void);
void _TOGGLE_PAGES(void);
short Get_Input(void);
void Deactivate_Help_List(void);
void Increment_First(short n);
void Decrement_First(short n);
static void Draw_Xport_Popup(void);
void Dot(short x, short y, short color);
void Line(short x1, short y1, short x2, short y2, short color);
void Fill(short x1, short y1, short x2, short y2, short color);
extern char full_draw;
extern char g_hacky_dont_draw_cluster_flag;
static void (*saved_autofunction)(void);
void Execute_Auto_Function(void (**f)(void));
extern char *global_cache_seg;
char *Buffer_Reload(char *file_name, int entry_num, char *base_seg);
void Draw(short x, short y, char *pict);
void Copy_Off_To_Back(void);
extern short first;
void Update_First(short n, short *slider, short *top);
static void Draw_Bar_Indicator(void);
short Pointer_Y(void);
short Pointer_X(void);
void Draw_Cluster(short x, short y);

static char *anims[4] = { 0 };
static char cheezy_hack_col_count_state = 0;
static short x_fields[4];
static short list_col_pop_ref[6][42];
static short list_col_coord_vars[6];
static short list_col[6];
static short list_col_prod_fields[6];
static short list_col_pop_count[6];
static short list_fields[6];
static short cheezy_hack_col_count[8];
static short list_col_job_fields[6];
short *g_colony_list_ptr;
extern short slider_bar_position;

char *Far_Reload_Next(char *file_name, int entry_num, char *base_seg);
short N_Colonies(short player_num);
char *E_Strings(short n);
void Clear_Fields(void);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
short Add_Button_Field(short x, short y, char *help, char *picture, char *key, short a);
short Add_Scroll_Field(short a, short b, short c, short d, short e, short f, short g, short h,
                       short *pos, char *help, short hot);
static void Add_Fields(void);
void Do_Colony_Info_Pop_Stuff_For_Pop(short colony_id, short a, int b, short c, short y, short d, int e,
    short *pop_ref, short *pop_count, short *coord, short *job);

void Load_Xport_Anims(void)
{
    anims[3] = Far_Reload_Next(COLPUPS_LBX, 17, screen_seg);
    anims[1] = Far_Reload_Next(COLPUPS_LBX, 19, screen_seg);
    anims[2] = Far_Reload_Next(COLPUPS_LBX, 20, screen_seg);
}

static void Update_Fields(void)
{
    Clear_Fields();
    Add_Fields();
}


static void Clear_List_Col_Array(void)
{
    short i;

    for (i = 0; i < 6; i++)
        list_col[i] = -1;
}

static void Draw_Info_Pop_For(short n)
{
    short c;

    c = list_col[n];
    Do_Colony_Info_Pop_Stuff_For_Pop(c, -1, 0, 148, n * 38 + 54, 441, 0, list_col_pop_ref[n],
        &list_col_pop_count[n], &list_col_coord_vars[n], &list_col_job_fields[n]);
}

static void Draw_Colony_Summary_For_Colony(short c, short row)
{
    list_col[row] = c;
    if (((star[planet[colony[c].planet].star].f2a >> PLAYER_NUM) & 1) || Event_Check_Plague(c))
        Set_Colony_Font_To_Red(4, 0);
    else
        Set_Colony_Font_To(4);
    Squeeze_Print_Paragraph(15, row * 38 + 0x36, 0x82, 0x1c, Get_Planet_Name(colony[c].planet), 0);
    Draw_Info_Pop_For(row);
}

void Cheezy_Col_Count_Hack(char state)
{
    short i;

    if (state == 1)
        for (i = 0; i < NUM_PLAYERS; i++)
            cheezy_hack_col_count[i] = N_Colonies(i);
    cheezy_hack_col_count_state = state;
}

short N_Colonies_And_Outposts(short player_num)
{
    short i, n;

    n = 0;
    if (cheezy_hack_col_count_state != 0)
        return cheezy_hack_col_count[player_num];
    for (i = 0; i < NUM_COLONIES; i++)
        if (colony[i].owner == player_num)
            n++;
    return n;
}

short N_Colonies(short player_num)
{
    short i, n;

    n = 0;
    if (cheezy_hack_col_count_state)
        return cheezy_hack_col_count[player_num];
    for (i = 0; i < NUM_COLONIES; i++)
        if (colony[i].owner == player_num && colony[i].outpost == 0)
            n++;
    return n;
}


static void Add_Fields(void)
{
    short n, i, y1, y2;

    n = N_Colonies(PLAYER_NUM);
    if (n >= 6)
        x_fields[0] = Add_Scroll_Field(449, 75, 0, n, 0, n - 6, 14, 164, &slider_bar_position, E_Strings(12), 0);
    else
        x_fields[0] = -1000;
    y1 = 52;
    x_fields[2] = Add_Button_Field(448, 52, E_Strings(12), anims[1], E_Strings(12), 40);
    y2 = 83;
    x_fields[3] = Add_Button_Field(447, 243, E_Strings(12), anims[2], E_Strings(12), 40);
    x_fields[1] = Add_Button_Field(352, 285, E_Strings(12), anims[3], E_Strings(12), 40);
    for (i = 0; i < 6; i++, y1 += 38, y2 += 38)
        if (list_col[i] != -1)
            list_fields[i] = Add_Hidden_Field(15, y1, 441, y2, E_Strings(12), 0);
}

static void Draw_Bar_Indicator(void)
{
    short n, top, bot;

    n = N_Colonies(PLAYER_NUM);
    Update_First(6, &first, &slider_bar_position);
    if (n >= 6) {
        top = first * 164 / n + 75;
        bot = (first + 6) * 164 / n + 75;
        Fill(449, top, 457, bot, 229);
        Line(449, top, 457, top, 230);
        Line(449, top, 449, bot, 230);
        Line(457, top, 457, bot, 228);
        Line(449, bot, 457, bot, 228);
        Dot(449, 75, 80);
        Dot(457, 75, 80);
        Dot(449, 239, 80);
        Dot(457, 239, 80);
    } else {
        Fill(449, 75, 457, 239, 80);
    }
}

static void Draw_Xport_Popup(void)
{
    short i;

    Set_Colony_Font();
    if (full_draw) {
        g_hacky_dont_draw_cluster_flag = 1;
        Execute_Auto_Function(&saved_autofunction);
        g_hacky_dont_draw_cluster_flag = 0;
        full_draw = 1;
        anims[0] = Buffer_Reload(COLPUPS_LBX, 16, global_cache_seg);
        Draw(0, 0, anims[0]);
        Copy_Off_To_Back();
        full_draw = 0;
    }
    for (i = 0; i < 6; i++)
        list_col[i] = -1;
    Update_First(6, &first, &slider_bar_position);
    for (i = 0; i < 6; i++) {
        if (g_colony_list_ptr[i + first] != -1)
            Draw_Colony_Summary_For_Colony(g_colony_list_ptr[i + first], i);
    }
    Draw_Bar_Indicator();
    Draw_Cluster(Pointer_X(), Pointer_Y());
}

void Build_Global_Colony_List(void)
{
    short i, n;

    n = 0;
    for (i = 0; i < NUM_COLONIES; i++)
        if (colony[i].owner == PLAYER_NUM && colony[i].outpost == 0)
            g_colony_list_ptr[n++] = i;
    for (i = n; i < 250; i++)
        g_colony_list_ptr[i] = -1;
}

short Xport_Popup(void)
{
    short list[250] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
    short i, sel, input;

    g_colony_list_ptr = list;
    full_draw = 1;
    Build_Global_Colony_List();
    Set_Font_Style_Shadow_Down(1, font_color_array);
    Get_Auto_Function(&saved_autofunction);
    Deactivate_Auto_Function();
    Assign_Auto_Function(Draw_Xport_Popup, 1);
    Set_Transport_Popup_Help_List();
    Draw_Xport_Popup();
    Set_Refresh_Stencil();
    Clear_Fields();
    Add_Fields();
    _TOGGLE_PAGES();
    sel = -1;
    do {
        input = Get_Input();
        if (input == x_fields[2]) {
            Increment_First(6);
        } else if (input == x_fields[3] && g_colony_list_ptr[first + 6] != -1) {
            Decrement_First(6);
        } else {
            for (i = 0; i < 6; i++)
                if (input == list_fields[i])
                    sel = list_col[i];
        }
        if (FULL_DRAW_SCREEN_FLAG) {
            full_draw = 1;
            FULL_DRAW_SCREEN_FLAG = 0;
            Set_Transport_Popup_Help_List();
        }
        Draw_Xport_Popup();
        Clear_Fields();
        Add_Fields();
        _TOGGLE_PAGES();
    } while (input != x_fields[1] && sel == -1);
    Clear_Fields();
    Deactivate_Help_List();
    Deactivate_Auto_Function();
    Put_Auto_Function(&saved_autofunction);
    return sel;
}
