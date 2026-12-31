/* NAMESTAR.C - the star name input box (Master of Orion II 1.31, D:\MOX\OTHERS\NAMESTAR.C). Draft
   reconstructed from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */
#include <string.h>
#include <stdlib.h>

struct s_star {                         /* 113 bytes */
    char name[0x4a];                    /* +0x00 (the rest ours) */
    short planets[5];                   /* +0x4a */
    char f54[0x71 - 0x54];
};

struct s_planet {                       /* 17 bytes */
    short colony;                       /* +0x00 (ours) */
    char f02[0x11 - 0x02];
};

extern struct s_star *star;
extern struct s_planet *planet;
extern short NUM_STARS;
extern short FULL_DRAW_SCREEN_FLAG;
extern char *screen_seg;
extern char *global_cache_seg;
extern char *moveable_box_pict;

void Mox_Update(void);
void Pop_Block(char *block);
char *H_Message(short id);
void Set_Font_Style(int style_num, unsigned char *colors);
short Get_String_Width(char *s);
short Get_Font_Height(void);
char *Buffer_Reload(char *file_name, int entry_num, char *base_seg);
void Get_Star_Name_Info(short star_num, short *x, short *y, short *w);

#pragma pack(1)
struct s_input_box {                    /* 216 bytes (ours) */
    char *pict;                         /* +0x00 */
    char *bg;                           /* +0x04 */
    unsigned char colors[8];            /* +0x08 */
    unsigned char colors2[8];           /* +0x10 */
    char title[60];                     /* +0x18 */
    short f54;                          /* +0x54 */
    char remap;                         /* +0x56 */
    short f57;                          /* +0x57 */
    short f59;                          /* +0x59 */
    short f5b;                          /* +0x5b */
    short f5d;                          /* +0x5d */
    short f5f;                          /* +0x5f */
    short x;                            /* +0x61 */
    short y;                            /* +0x63 */
    short max_len;                      /* +0x65 */
    short width;                        /* +0x67 */
    short f69;                          /* +0x69 */
    short f6b;                          /* +0x6b */
    char text[100];                     /* +0x6d */
    short ok_field;                     /* +0xd1 */
    short cancel_field;                 /* +0xd3 */
    char fd5[3];
};
#pragma pack()
static struct s_input_box input_box;
void Save_Help_List(void);
void Save_Auto_Function(void);
void Set_Input_Box_Help_List(void);
unsigned char *Font_Colors2(short style, short a, short b);
extern unsigned char mox_font_colors_offset;
extern short current_screen;
short Get_Input(void);
void Set_Page_Off(void);
void _TOGGLE_PAGES(void);
void Set_Animation_Frame(struct s_animation_header *picture, long frame_num);
void Remap_Draw(short x, short y, char *picture);
void Trim(char *s);
void Clear_Fields(void);
void Deactivate_Auto_Function(void);
void Restore_Help_List(void);
void Restore_Auto_Function(void);
void Invoke_Saved_Auto_Function(void);
void Copy_Off_To_Back(void);
void Set_Refresh_Stencil(void);
void Calculate_Picture_Remap_Colors(char *pict);
void Reset_Animation_Frame(char *pict);
void Draw(short x, short y, char *pict);
void Set_Fitted_Font_Style(char *text, unsigned char *colors, short a, short b, short c, short width, short d);
short Get_Font_Style(void);
short Get_Font_Spacing(void);
void Set_Remap_Font_Style(long style_num, unsigned char *colors);
void Set_Font_Spacing(short n);
void Print(short x, short y, char *text);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
short Add_Button_Field(short x, short y, char *help, char *picture, char *key, short a);
short Add_Continuous_String_Input_Field(short xmin, short ymin, short width, short height, char *string, short max_characters, short fill_color, char *marker_picture, short button_sound, int shadow);
extern short input_field_active;
extern short cursor_count;
extern short cursor_on;
extern short active_input_field_number;
extern char continuous_string[];
extern char active_input_field_first;
void Assign_Auto_Function(void (*f)(void), short n);
void Push_Block(char *seg);
char *Far_Reload_Next(char *file_name, int entry_num, char *base_seg);

static void Setup_Input_Box_Popup(void);
char Input_Box_Popup(char *text, short max_len, short width, char *title, short x, short y, char remap);
static char Do_Change_Star_Name(short x, short y, short star_num, char remap, char *title);
short Max_Pixel_Width_Star_Name_Can_Be(short star_num);

static char g_remap_colors[8];

static void Draw_Input_Box_Popup(void)
{
    if (FULL_DRAW_SCREEN_FLAG) {
        Pop_Block(screen_seg);
        Setup_Input_Box_Popup();
        FULL_DRAW_SCREEN_FLAG = 0;
    }
    Mox_Update();
}

char Remapped_Input_Box_Popup(char *text, short max_len, short width, char *title, short x, short y)
{
    return Input_Box_Popup(text, max_len, width, title, x, y, 1);
}

static void Setup_Input_Box_Popup(void)
{
    short x;
    short spacing;
    short w;
    short style;

    Clear_Fields();
    Push_Block(screen_seg);
    input_box.bg = Far_Reload_Next("inbox.lbx", 0, screen_seg);
    input_box.pict = Far_Reload_Next("inbox.lbx", 1, screen_seg);
    Set_Page_Off();
    Invoke_Saved_Auto_Function();
    Copy_Off_To_Back();
    _TOGGLE_PAGES();
    Set_Refresh_Stencil();
    Set_Page_Off();
    w = *(short *)input_box.bg;
    if (input_box.remap) {
        Calculate_Picture_Remap_Colors(input_box.bg);
        Calculate_Picture_Remap_Colors(input_box.pict);
        Remap_Draw(input_box.x, input_box.y, input_box.bg);
        Reset_Animation_Frame(input_box.pict);
        Remap_Draw(input_box.f59, input_box.f5b, input_box.pict);
    } else {
        Draw(input_box.x, input_box.y, input_box.bg);
        memcpy(input_box.colors2, input_box.colors, 8);
    }
    Set_Fitted_Font_Style(input_box.title, input_box.colors, 4, 2, 0, w - 0x36, 1);
    style = Get_Font_Style();
    spacing = Get_Font_Spacing();
    if (current_screen == 0xd) {
        mox_font_colors_offset = 0x14;
        memcpy(input_box.colors2, Font_Colors2(style, 0xa, 0x1a), 8);
    } else {
        mox_font_colors_offset = 0x13;
        memcpy(input_box.colors2, Font_Colors2(style, 0xc, 0x18), 8);
    }
    if (input_box.remap) {
        Set_Remap_Font_Style(4, input_box.colors2);
        Set_Font_Spacing(spacing);
    } else {
        Set_Font_Style(style, input_box.colors2);
        Set_Font_Spacing(spacing);
    }
    x = (w - Get_String_Width(input_box.title)) / 2 + input_box.x;
    Print(x, (input_box.f54 - Get_Font_Height()) / 2 + input_box.f57, input_box.title);
    Copy_Off_To_Back();
    _TOGGLE_PAGES();
    Set_Page_Off();
    input_box.colors2[0] = 1;
    if (input_box.remap)
        Set_Remap_Font_Style(3, input_box.colors);
    else
        Set_Font_Style(3, input_box.colors);
    if (input_box.remap)
        input_box.cancel_field = Add_Hidden_Field(input_box.f59, input_box.f5b, input_box.f59 + ((short *)input_box.pict)[0],
          input_box.f5b + ((short *)input_box.pict)[1], "", 0x28);
    else
        input_box.cancel_field = Add_Button_Field(input_box.f59, input_box.f5b, "", input_box.pict, "", 0x28);
    input_box.ok_field = Add_Continuous_String_Input_Field(input_box.f5d, input_box.f5f, input_box.f69, input_box.f6b, input_box.text,
      input_box.max_len, 0, 0, 0x29, 0);
    input_field_active = 1;
    cursor_count = 0;
    cursor_on = 0;
    active_input_field_number = input_box.ok_field;
    strcpy(continuous_string, input_box.text);
    active_input_field_first = 1;
    FULL_DRAW_SCREEN_FLAG = 0;
    Assign_Auto_Function(Draw_Input_Box_Popup, 1);
}

char Input_Box_Popup(char *text, short max_len, short width, char *title, short x, short y, char remap)
{
    char backup[100];
    short count;
    short done;
    char result;
    short input;

    Save_Help_List();
    Save_Auto_Function();
    Set_Input_Box_Help_List();
    done = 0;
    count = 1;
    memset(&input_box, 0, 0xd7);
    if (strlen(text) >= 100) {
        strncpy(input_box.text, text, 100);
        input_box.text[99] = 0;
    } else
        strcpy(input_box.text, text);
    if (strlen(title) >= 60) {
        strncpy(input_box.title, title, 60);
        input_box.title[59] = 0;
    } else
        strcpy(input_box.title, title);
    input_box.max_len = max_len;
    input_box.f57 = y + 3;
    input_box.remap = remap;
    input_box.f59 = x + 0x60;
    input_box.f5b = y + 0x64;
    input_box.f5d = x + 0x22;
    input_box.f54 = 0x36;
    input_box.f5f = y + 0x36;
    input_box.f69 = width == 0 ? 0xcd : (width > 0xcd ? 0xcd : width);
    input_box.x = x;
    input_box.y = y;
    input_box.f6b = 0x1a;
    input_box.width = width;
    if (current_screen == 0xd) {
        mox_font_colors_offset = 0x14;
        memcpy(input_box.colors, Font_Colors2(3, 0, 0x14), 8);
    } else {
        mox_font_colors_offset = 0x10;
        memcpy(input_box.colors, Font_Colors2(3, 0xc, 0x18), 8);
    }
    if (strlen(input_box.text) >= 100) {
        strncpy(backup, input_box.text, 100);
        backup[99] = 0;
    } else
        strcpy(backup, input_box.text);
    Setup_Input_Box_Popup();
    result = 1;
    while (done == 0) {
        input = Get_Input();
        if (input == input_box.ok_field) {
            if (count > 0)
                done = 1;
            count++;
        }
        if (input < 0) {
            done = 1;
            strcpy(input_box.text, backup);
            result = 0;
        }
        if (input == input_box.cancel_field)
            done = 2;
        if (done == 0) {
            Set_Page_Off();
            if (FULL_DRAW_SCREEN_FLAG) {
                Pop_Block(screen_seg);
                Setup_Input_Box_Popup();
                FULL_DRAW_SCREEN_FLAG = 0;
            }
            Mox_Update();
            _TOGGLE_PAGES();
        } else if (done == 2 && remap) {
            Set_Page_Off();
            Set_Animation_Frame(input_box.pict, 1);
            Remap_Draw(input_box.f59, input_box.f5b, input_box.pict);
            if (FULL_DRAW_SCREEN_FLAG) {
                Pop_Block(screen_seg);
                Setup_Input_Box_Popup();
                FULL_DRAW_SCREEN_FLAG = 0;
            }
            Mox_Update();
            _TOGGLE_PAGES();
        }
    }
    Trim(input_box.text);
    strcpy(text, input_box.text);
    Pop_Block(screen_seg);
    Clear_Fields();
    Deactivate_Auto_Function();
    Restore_Help_List();
    Restore_Auto_Function();
    FULL_DRAW_SCREEN_FLAG = 1;
    return result;
}

char Can_Change_Star_Name(short star_num)
{
    short pl;
    char ok;
    char found;
    short i;
    short p;

    ok = 1;
    found = 0;
    for (i = 0; i < 5 && !found; i++) {
        p = pl = star[star_num].planets[i];
        if (p > -1 && (p = planet[p].colony) > -1) {
            ok = 0;
            found = 1;
        }
    }
    return ok;
}

char Change_Star_Name_Popup(short x, short y, short star_num, char remap)
{
    return Do_Change_Star_Name(x, y, star_num, remap, H_Message(0x100));
}

char Change_Home_Star_Name_Popup(short x, short y, short star_num)
{
    return Do_Change_Star_Name(x, y, star_num, 0, H_Message(0x101));
}

static char Do_Change_Star_Name(short x, short y, short star_num, char remap, char *title)
{
    char old_name[20];
    short w;
    struct s_star *p_star;
    short max_w;
    unsigned char colors[8];
    short name_w;
    char result;

    Set_Font_Style(3, colors);
    name_w = Get_String_Width(star[star_num].name);
    max_w = Get_String_Width("WWWWWWW");
    w = Max_Pixel_Width_Star_Name_Can_Be(star_num);
    if (w < name_w)
        w = name_w;
    if (w > max_w)
        w = max_w;
    if (w > 205)
        w = 205;
    strcpy(old_name, star[star_num].name);
    if (remap) {
        p_star = &star[star_num];
        result = Input_Box_Popup(p_star->name, 15, w, title, x, y, 1);
    } else {
        result = Input_Box_Popup(star[star_num].name, 15, w, title, x, y, 0);
    }
    if (star[star_num].name[0] == 0)
        strcpy(star[star_num].name, old_name);
    Get_String_Width(star[star_num].name);
    return result;
}

short Star_Name_Popup_Screen_Center_X(void)
{
    return 177;
}

short Star_Name_Popup_Screen_Center_Y(void)
{
    return 125;
}

short Star_Name_Popup_Map_Center_X(void)
{
    return 131;
}

short Star_Name_Popup_Map_Center_Y(void)
{
    return 146;
}

short Star_Name_Popup_Main_X(void)
{
    short w;
    short x;

    moveable_box_pict = Buffer_Reload("BUFFER0.LBX", 73, global_cache_seg);
    w = ((short *)moveable_box_pict)[0];
    x = 320 - w / 2;
    x += (w - 285) / 2;
    return x;
}

short Star_Name_Popup_Main_Y(void)
{
    short h;
    short y;

    moveable_box_pict = Buffer_Reload("BUFFER0.LBX", 73, global_cache_seg);
    h = ((short *)moveable_box_pict)[1];
    y = 240 - h / 2;
    y += (h - 150) / 2;
    return y;
}

short Max_Pixel_Width_Star_Name_Can_Be(short star_num)
{
    short right;
    short left_star;
    short w;
    short left_w;
    short x;
    short sy;
    short r;
    short sx;
    short sw;
    short y;
    short left;
    short d;
    short right_star;
    short i;
    short fh;

    right = 999;
    right_star = -1;
    left_star = -1;
    left = right;
    Get_Star_Name_Info(star_num, &x, &y, &w);
    fh = Get_Font_Height() + 2;
    for (i = 0; i < NUM_STARS; i++) {
        if (i != star_num) {
            Get_Star_Name_Info(i, &sx, &sy, &sw);
            if (abs(sy - y) < fh) {
                d = sx - x;
                if (d < 0) {
                    if (abs(d) < left) {
                        left = abs(d);
                        left_star = i;
                        left_w = sw;
                    }
                } else if (abs(d) < right) {
                    right = abs(d);
                    right_star = i;
                }
            }
        }
        if (left_star == -1) {
            left = abs(x - 21);
            left_w = 0;
        }
        if (right_star == -1) {
            right = abs(x - 527);
            if (right < w)
                right = w;
        }
    }
    right = right < w ? w : right;
    d = left - left_w;
    r = right - w;
    r = w + (d > r ? r : d) * 2;
    if (r < w)
        r = w + 5;
    return r;
}
