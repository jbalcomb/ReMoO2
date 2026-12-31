/* GENDRAW.C - the game's message box (an animated warning picture, any key closes it) and yes / no confirmation
   box (Master of Orion II 1.31, D:\MOX\OTHERS\GENDRAW.C). Reconstructed from ORION2.EXE; function and variable
   names are Simtex's (debug info), the engine prototypes and structs are Simtex's (fonts.h, fields.c, ...);
   parameter / local names ours. Message_Box_Exploding / Confirmation_Box(_Exploding) forward to the next routine
   and compile to nothing (the call becomes a fall-through), which is why the debug info gives them one address. */

struct s_mouse_list {                   /* fields.c */
    short image_num;
    short center_offset;
    short x1;
    short y1;
    short x2;
    short y2;
};

struct s_font_header {                  /* fonts.h (the fields up to current_base_height) */
    char current_colors[8];
    short height;
    short shadow_flag;
    char normal_colors[8];
    char highlight_colors[8];
    char special_colors[8];
    short current_base_height;
};

struct s_field_stats {                  /* FIELDSAV.C (ours), 18 bytes */
    short fields_count;
    short input_delay;
    short down_mouse_button;
    short auto_input_variable;
    short input_field_active;
    short active_input_field_number;
    short max_fields_count;
    void *fields;
};

struct s_animation_header;

/* The declarations below are laid out by symbol-handle buffer (25 handles each, 20 predefined; PLAYBOOK "DEBUG
   GLOBALS ORDER" / tools/bssplan.py) so that the compiler emits the uninitialized statics in the original order:
   handles 20-24 the colour tables and two externs, 25-49 gendraw_af .. message_box_y and 18 prototypes, from 50
   box_bitmap .. warning_box; <string.h> follows them. */
static unsigned char confirm_text_colors[8] = { 85, 86, 87, 88, 89, 90, 91, 92 };
static unsigned char message_text_colors[8] = { 160, 163, 163, 165, 171, 171, 171, 171 };
static unsigned char warning_text_colors[8] = { 176, 177, 180, 181, 182, 183, 184, 184 };
extern struct s_font_header font_header;
extern char *global_cache_seg;
static void (*gendraw_af)(void);
static char *image_seg[3];
static short animation_frame;
static short save_refresh_mode;
static short first_field;
static short direction;
static short message_box_y;
extern char *screen_seg;
extern struct s_mouse_list mouse_list_arrow[];
extern short help_list_active;
extern short draw_fields_flag;
extern short FULL_DRAW_SCREEN_FLAG;
void Do_Text_Box(short type, char *message, short flag);
void Set_Font_Style(int style_num, unsigned char *colors);
void Set_Remap_Font_Style(int style_num, unsigned char *colors);
void Set_Font_LF(short spacing);
char *Buffer_Reload(char *file_name, int entry_num, char *base_seg);
void Calculate_Picture_Remap_Colors(char *picture);
int Get_Bitmap_Size(short width, short height);
char *Allocate_Next_Block(char *block, int size);
void Create_Blank_Bitmap(short width, short height, char *bitmap);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
short Get_Formatted_Paragraph_Max_Height(short max_width, char *string);
void Get_Mox_Text_Box_Base_Colors(short type, unsigned char *color1, unsigned char *color2);
unsigned char *Font_Colors2(short style, short color1, short color2);
static char *box_bitmap;
static short old_help_list_active;
static short old_draw_fields_flag;
static struct s_field_stats message_field_save;
static char warning_box;
#include <string.h>
void Remap_Draw(short x, short y, void *picture);
void Draw(short x, short y, void *picture);
void Copy_Off_To_Back(void);
void Add_Square_To_Scan_List(short x1, short y1, short x2, short y2);
void _TOGGLE_PAGES(void);
void Screen_Bitmap_Capture(short x1, short y1, short x2, short y2, char *bitmap);
void Assign_Auto_Function(void (*function_name)(), short delay);
void Get_Auto_Function(void (**function)(void));
void Put_Auto_Function(void (**function)(void));
void Execute_Auto_Function(void (**function)(void));
short Get_Input(void);
short Auto_Input(void);
void Mark_Time(void);
void Release_Time(short ticks);
void Set_Animation_Frame(void *picture, long frame_num);
void Save_Mouse_List(void);
void Restore_Mouse_List(void);
void Set_Mouse_List(struct s_mouse_list *list, short count);
void Fast_Fade_In(void);
void Push_Block(char *block);
void Pop_Block(char *block);
void Enable_Draw_All_Fields(void);
void Disable_Draw_All_Fields(void);
void Draw_Visible_Fields(void);
void Save_Field_Stats(struct s_field_stats *s);
void Restore_Field_Stats(struct s_field_stats *s);
void Set_Page_Off(void);
short Get_Refresh_Mode(void);
void Set_Refresh_Full(void);
void Set_Refresh_Differential(void);
void Set_Refresh_Stencil(void);
void Clear_Mouse_Buffer(void);
void Set_Input_Delay(int delay);
void Print_Formatted_Paragraph(short x, short y, short max_width, char *string, short print_type);
void Print_Formatted_Paragraph_To_Bitmap(short x, short y, short max_width, char *string, short print_type,
                                         char *bitmap);
void _Print_1_Or_More_Formatted_Lines_Centered(short x, short y, short max_width, char *text, char *bitmap);
void Message_Box_Exploding(char *message);
static void Do_Message_Box(char *message);
short Confirmation_Box_Exploding(char *message);
static short Do_Confirmation_Box(char *message);
static void Draw_Animating_Message_Box(void);
static void Draw_Confirm_Box(void);
static void Message_Box_Startup(void);
static void Message_Box_Cleanup(void);

void Message_Box(char *message)
{
    Do_Text_Box(0, message, 0);
}

void Warning_Box(char *message)
{
    warning_box = 1;
    Message_Box_Exploding(message);
}

void Message_Box_Exploding(char *message)
{
    Do_Message_Box(message);
}

static void Do_Message_Box(char *message)
{
    unsigned char colors[8];
    unsigned char color2;
    unsigned char color1;
    short style;
    short y1, y2;

    Message_Box_Startup();
    Set_Font_Style(4, message_text_colors);
    Set_Font_LF(18);
    image_seg[0] = Buffer_Reload("warning.lbx", 0, global_cache_seg);
    Calculate_Picture_Remap_Colors(image_seg[0]);
    box_bitmap = Allocate_Next_Block(screen_seg, Get_Bitmap_Size(331, 191));
    Create_Blank_Bitmap(331, 191, box_bitmap);
    message_box_y = 144;
    first_field = Add_Hidden_Field(0, 0, 639, 479, "\x1b", 41);
    Set_Remap_Font_Style(4, colors);
    Set_Font_LF(18);
    style = 4;
    if (Get_Formatted_Paragraph_Max_Height(226, message) > 120)
    {
        Set_Remap_Font_Style(3, colors);
        Set_Font_LF(18);
        style = 3;
    }
    Get_Mox_Text_Box_Base_Colors(1, &color1, &color2);
    memcpy(colors, Font_Colors2(style, color1, color2), 8);
    Set_Remap_Font_Style(style, colors);
    Set_Font_LF(18);
    image_seg[0] = Buffer_Reload("warning.lbx", 0, global_cache_seg);
    Remap_Draw(154, message_box_y, image_seg[0]);
    _Print_1_Or_More_Formatted_Lines_Centered(208, 232, 226, message, 0);
    Copy_Off_To_Back();
    Add_Square_To_Scan_List(0, 0, 639, 479);
    _TOGGLE_PAGES();
    y1 = message_box_y + 37;
    y2 = message_box_y + 157;
    Screen_Bitmap_Capture(208, y1, 434, y2, box_bitmap);
    Assign_Auto_Function(Draw_Animating_Message_Box, 2);
    while (Get_Input() == 0)
    {
        Mark_Time();
        Draw_Animating_Message_Box();
        Add_Square_To_Scan_List(5, 20, 589, 459);
        _TOGGLE_PAGES();
        Release_Time(2);
    }
    Message_Box_Cleanup();
}

short Confirmation_Box(char *message)
{
    return Confirmation_Box_Exploding(message);
}

short Confirmation_Box_Exploding(char *message)
{
    return Do_Confirmation_Box(message);
}

static short Do_Confirmation_Box(char *message)
{
    unsigned char colors[8];
    unsigned char color2;
    unsigned char color1;
    short style;
    short no_field;
    short i;
    short input;

    Get_Mox_Text_Box_Base_Colors(2, &color1, &color2);
    memcpy(colors, Font_Colors2(4, color1, color2), 8);
    Set_Remap_Font_Style(4, colors);
    Message_Box_Startup();
    for (i = 0; i < 3; i++)
    {
        image_seg[i] = Buffer_Reload("confirm.lbx", i, global_cache_seg);
        if (i == 0)
            Calculate_Picture_Remap_Colors(image_seg[0]);
    }
    first_field = Add_Hidden_Field(235, 302, 286, 323, "Y", 41);
    no_field = Add_Hidden_Field(345, 302, 396, 323, "N", 41);
    for (i = 0; i < 3; i++)
        image_seg[i] = Buffer_Reload("confirm.lbx", i, global_cache_seg);
    Remap_Draw(161, 117, image_seg[0]);
    style = 4;
    do
    {
        Get_Mox_Text_Box_Base_Colors(2, &color1, &color2);
        memcpy(colors, Font_Colors2(style, color1, color2), 8);
        Set_Remap_Font_Style(style, colors);
        Set_Font_LF(18);
        style--;
    } while (Get_Formatted_Paragraph_Max_Height(224, message) > 126 && style > 1);
    _Print_1_Or_More_Formatted_Lines_Centered(204, 208, 224, message, 0);
    Draw_Confirm_Box();
    Copy_Off_To_Back();
    Add_Square_To_Scan_List(0, 0, 639, 479);
    _TOGGLE_PAGES();
    Assign_Auto_Function(Draw_Confirm_Box, 2);
    do
    {
        Mark_Time();
        input = Get_Input();
        if (input == 0)
            _TOGGLE_PAGES();
        Release_Time(2);
    } while (input != first_field && input != no_field);
    Message_Box_Cleanup();
    FULL_DRAW_SCREEN_FLAG = 1;
    return input == first_field;
}

static void Draw_Animating_Message_Box(void)
{
    short x;
    short y;

    x = 208;
    y = message_box_y + 37;
    Set_Animation_Frame(image_seg[0], animation_frame);
    if (animation_frame == 0)
        direction = 1;
    if (animation_frame == 6)
        direction = -1;
    animation_frame += direction;
    Remap_Draw(154, message_box_y, image_seg[0]);
    Draw(x, y, box_bitmap);
}

static void Draw_Confirm_Box(void)
{
    short field;

    Set_Animation_Frame(image_seg[1], 0);
    Set_Animation_Frame(image_seg[2], 0);
    field = Auto_Input();
    if (field == first_field)
        Set_Animation_Frame(image_seg[1], 1);
    else if (field == first_field + 1)
        Set_Animation_Frame(image_seg[2], 1);
    Remap_Draw(235, 302, image_seg[1]);
    Remap_Draw(345, 302, image_seg[2]);
}

static void Message_Box_Startup(void)
{
    Save_Mouse_List();
    Set_Mouse_List(mouse_list_arrow, 1);
    Fast_Fade_In();
    Push_Block(screen_seg);
    Get_Auto_Function(&gendraw_af);
    old_help_list_active = help_list_active;
    help_list_active = 0;
    Execute_Auto_Function(&gendraw_af);
    old_draw_fields_flag = draw_fields_flag;
    Enable_Draw_All_Fields();
    Draw_Visible_Fields();
    Disable_Draw_All_Fields();
    Save_Field_Stats(&message_field_save);
    Set_Page_Off();
    save_refresh_mode = Get_Refresh_Mode();
    Set_Refresh_Stencil();
    animation_frame = 0;
    direction = 1;
}

static void Message_Box_Cleanup(void)
{
    Restore_Field_Stats(&message_field_save);
    Put_Auto_Function(&gendraw_af);
    Pop_Block(screen_seg);
    switch (save_refresh_mode)
    {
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
    draw_fields_flag = old_draw_fields_flag;
    help_list_active = old_help_list_active;
    Clear_Mouse_Buffer();
    Set_Input_Delay(3);
    Restore_Mouse_List();
}

void _Print_1_Or_More_Formatted_Lines_Centered(short x, short y, short max_width, char *text, char *bitmap)
{
    short line_feed;
    short height;

    line_feed = font_header.current_base_height;
    height = Get_Formatted_Paragraph_Max_Height(max_width, text);
    y -= (height - line_feed) / 2;
    if (bitmap == 0)
        Print_Formatted_Paragraph(x, y, max_width, text, 2);
    else
        Print_Formatted_Paragraph_To_Bitmap(x, y, max_width, text, 2, bitmap);
}

void Print_1_Or_More_Formatted_Lines_Centered(short x, short y, short max_width, char *text)
{
    _Print_1_Or_More_Formatted_Lines_Centered(x, y, max_width, text, 0);
}
