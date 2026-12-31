/* TURNSUM.C - the turn summary popup: this turn's messages in a paged list (Master of Orion II 1.31,
   D:\MOX\TURNSUM.C). Reconstructed from ORION2.EXE; function and variable names are Simtex's (debug info), the
   engine prototypes are Simtex's; the list header and entry record tags (LIST.C's), their field names and
   parameter / local names are ours. */

struct s_list_entry {                   /* ours: LIST.C's 158-byte entries */
    char f00[0x47];
    unsigned char msg_index;            /* +0x47: index into msgs */
    char f48[0x9e - 0x48];
};

struct s_list_header {                  /* ours: LIST.C's list description */
    short x;
    short y;
    short width;
    short bottom;
    short *indent_y;                    /* +0x08 */
    short *indent_y2;                   /* +0x0c */
    short *field_y2;                    /* +0x10 */
    unsigned char per_page;             /* +0x14 */
    unsigned char n_pages;              /* +0x15 */
    struct s_list_entry *entries;       /* +0x16 */
    struct s_list_entry *page;          /* +0x1a */
    unsigned char page_num;             /* +0x1e */
    unsigned char f1f;
    unsigned char font;                 /* +0x20 */
    unsigned char selected_font;        /* +0x21 */
    void (*print)(short x, short y, unsigned char msg_index);    /* +0x22 */
    unsigned char line_height;          /* +0x26 */
    unsigned char f27;
    unsigned char *colors[6];           /* +0x28 */
};                                      /* 64 bytes: g_turn_sum_header ends the module's _DATA (LIST.C's own
                                           view has 20 more bytes) */

struct s_msg { char data[0x12]; };      /* ours: MSG.C's 18-byte messages */

extern struct s_msg msgs[];
extern char *screen_seg;
extern short current_screen;
extern short return_screen;
extern short PLAYER_NUM;
extern short FULL_DRAW_SCREEN_FLAG;
extern short g_first_list_field;
extern short g_last_list_field;

void Set_Font_LF(short spacing);
void sprintf_msg(char *buffer, struct s_msg *msg);
void Print(short x, short y, char *string);
void Print_Formatted_Paragraph(short x, short y, short max_width, char *string, short print_type);
void Init_Turn_Summary_List(struct s_list_header *list, short n_entries, short a, short b);
short Scan_Input(void);
void Set_Selected_List_Entry(struct s_list_header *list, short field);
struct s_list_entry *Get_Selected_List_Entry(struct s_list_header *list);
void Display_List_Text(struct s_list_header *list, struct s_list_entry *entry);
struct s_list_entry *Select_And_Page_By_Head_ID(struct s_list_header *list, short id);
short Add_Fields_To_List_Page(struct s_list_header *list);
void Display_List_Page(struct s_list_header *list);
void Set_List_Up_Down_Field_Drawing(struct s_list_header *list, short up_field, short down_field);
char Next_List_Page(struct s_list_header *list);
char Previous_List_Page(struct s_list_header *list);
short N_Msgs_For_Player(short player_num);
char Goto_Msg_Colony(struct s_msg *msg);
void Fast_Fade_Out(void);
void Fast_Fade_In(void);
void Load_Palette(short entry, short start_color, short end_color);
void Turn_Off_Palettes(short start_color, short end_color);
void Clear_Mouse_Buffer(void);
void Deactivate_Help_List(void);
void Get_Auto_Function(void (**function)(void));
void Put_Auto_Function(void (**function)(void));
void Assign_Auto_Function(void (*function_name)(), short delay);
void Clear_Fields(void);
void Clear_Fields_Above(short field_num);
short Get_Field_Counter(void);
void Set_Refresh_Stencil(void);
char *Far_Reload(char *file_name, int entry_num, char *base_seg);
char *Far_Reload_Next(char *file_name, int entry_num, char *base_seg);
short Add_Button_Field(short xmin, short ymin, char *string, char *pict_seg, char *hotkey, short button_sound);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
short Get_Input(void);
void Draw(short x, short y, void *picture);
void Draw_Mini_Main_Screen(void);
void Turn_Summary_Popup_Help(void);
void Copy_Off_To_Back(void);
void Clear_Palette_Changes(short start_color, short end_color);
void _TOGGLE_PAGES(void);
void Mark_Time(void);
void Release_Time(short ticks);
static void Print_Turn_Summary_Popup_Message(short x, short y, unsigned char msg_index);
void Draw_Turn_Summary_Popup(void);

unsigned char turn_sum_normal_color[8] = { 110, 114, 113, 113, 113, 114, 114, 115 };
unsigned char turn_sum_high_color[8] = { 110, 117, 116, 115, 116, 116, 117, 118 };
static short turn_indent_y[15] = { 0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140 };
static short turn_field_y2[15] = { 9, 19, 29, 39, 49, 59, 69, 79, 89, 99, 109, 119, 129, 139, 149 };
struct s_list_header g_turn_sum_header = {
    92, 103, 320, 373, turn_indent_y, turn_indent_y, turn_field_y2, 8, 0, 0, 0, 0, 0, 4, 4,
    Print_Turn_Summary_Popup_Message, 13, 0,
    { turn_sum_high_color, turn_sum_normal_color, turn_sum_normal_color, turn_sum_normal_color,
      turn_sum_normal_color, turn_sum_normal_color }
};
static struct s_list_entry *g_selected_msg_p;
static unsigned char g_turn_message_ix;

static void Print_Turn_Summary_Popup_Message(short x, short y, unsigned char msg_index)
{
    char buffer[256];

    if (msg_index <= 250)
    {
        Set_Font_LF(10);
        sprintf_msg(buffer, &msgs[msg_index]);
        Print(x, y, "^");
        Print_Formatted_Paragraph(x + 13, y, 320, buffer, 0);
    }
}

void Init_Turn_Summary_Popup_List(struct s_list_header *list, short n_entries)
{
    Init_Turn_Summary_List(list, n_entries, 4, 10);
}

void Draw_Turn_Summary_Popup(void)
{
    short field;

    g_turn_sum_header.colors[1] = turn_sum_high_color;
    field = Scan_Input();
    if (field >= g_first_list_field && field <= g_last_list_field)
        Set_Selected_List_Entry(&g_turn_sum_header, field);
    g_selected_msg_p = Get_Selected_List_Entry(&g_turn_sum_header);
    Display_List_Text(&g_turn_sum_header, g_selected_msg_p);
    g_turn_sum_header.colors[1] = turn_sum_normal_color;
}

void Turn_Summary_Popup(void)
{
    short down_field;
    short up_field;
    char *exit_picture;
    char *up_picture;
    char *down_picture;
    char *background;
    void (*saved_autofunction)(void);
    short exit_field;
    struct s_list_entry list[100];
    short n_msgs;
    short outside_field;
    short input;

    current_screen = 0;
    n_msgs = N_Msgs_For_Player(PLAYER_NUM);
    if (n_msgs > 0)
    {
        if (return_screen == 39)
            g_turn_message_ix = 0;
        else
        {
            Fast_Fade_Out();
            Load_Palette(0, 0, 255);
            Turn_Off_Palettes(0, 255);
        }
        Clear_Mouse_Buffer();
        Deactivate_Help_List();
        Get_Auto_Function(&saved_autofunction);
        Clear_Fields();
        Set_Refresh_Stencil();
        background = Far_Reload("turnsum.lbx", 0, screen_seg);
        up_picture = Far_Reload_Next("turnsum.lbx", 1, screen_seg);
        down_picture = Far_Reload_Next("turnsum.lbx", 2, screen_seg);
        exit_picture = Far_Reload_Next("turnsum.lbx", 3, screen_seg);
redraw:
        FULL_DRAW_SCREEN_FLAG = 0;
        Clear_Fields();
        Assign_Auto_Function(Draw_Turn_Summary_Popup, 2);
        up_field = Add_Button_Field(441, 95, "", up_picture, "", 0);
        down_field = Add_Button_Field(441, 353, "", down_picture, "", 0);
        g_turn_sum_header.entries = list;
        Init_Turn_Summary_List(&g_turn_sum_header, n_msgs, 4, 10);
        g_selected_msg_p = Select_And_Page_By_Head_ID(&g_turn_sum_header, g_turn_message_ix);
        Draw_Mini_Main_Screen();
        Turn_Summary_Popup_Help();
new_page:
        Clear_Fields_Above(down_field);
        g_first_list_field = Get_Field_Counter();
        g_last_list_field = Add_Fields_To_List_Page(&g_turn_sum_header);
        exit_field = Add_Button_Field(242, 374, "", exit_picture, "\x1b", 0);
        Add_Hidden_Field(84, 51, 464, 393, "\x1b", 0);
        outside_field = Add_Hidden_Field(0, 0, 639, 479, "\x1b", 0);
        Draw(84, 51, background);
        Display_List_Page(&g_turn_sum_header);
        Set_List_Up_Down_Field_Drawing(&g_turn_sum_header, up_field, down_field);
        Copy_Off_To_Back();
        Clear_Palette_Changes(0, 255);
        _TOGGLE_PAGES();
        Fast_Fade_In();
        do
        {
            input = Get_Input();
            if (FULL_DRAW_SCREEN_FLAG != 0)
                goto redraw;
            if (input >= g_first_list_field && input <= g_last_list_field)
            {
                if (Goto_Msg_Colony(&msgs[g_selected_msg_p->msg_index]))
                {
                    current_screen = 1;
                    return_screen = 40;
                    g_turn_message_ix = g_selected_msg_p->msg_index;
                    input = outside_field;
                }
            }
            else if (input > 0 && input < outside_field && input != exit_field)
            {
                if (input == down_field && Next_List_Page(&g_turn_sum_header))
                    goto new_page;
                if (input == up_field && Previous_List_Page(&g_turn_sum_header))
                    goto new_page;
            }
            else if (input == 0)
            {
                Mark_Time();
                Draw_Turn_Summary_Popup();
                _TOGGLE_PAGES();
                Release_Time(2);
            }
        } while (input < outside_field && input != exit_field);
        Put_Auto_Function(&saved_autofunction);
        Clear_Fields();
    }
    if (current_screen == 0)
        current_screen = 39;
}
