/* ANTAROOM.C - the Antarans' room: an animated full screen with a random message (Master of Orion II 1.31,
   D:\MOX\ANTAROOM.C). Reconstructed from ORION2.EXE; function and variable names are Simtex's (debug info),
   struct s_mouse_list and the engine prototypes are Simtex's (fields.c, fonts.c, ...); parameter / local names
   ours. The game's own wrappers (_Print_Paragraph, _TOGGLE_PAGES, ...) are MOX2.C's. */

#include <string.h>

struct s_mouse_list {                   /* fields.c */
    short image_num;
    short center_offset;
    short x1;
    short y1;
    short x2;
    short y2;
};

extern char *screen_seg;
extern char settings[];                 /* MOX.C; [6] = animations on, [0xd2] = the language - ours */
extern char auto_turn_exit;
extern struct s_mouse_list mouse_list_arrow[];
extern void (*jim_saved_autofunction)(void);

void Clear_Fields(void);
void Deactivate_Help_List(void);
void Enable_Draw_All_Fields(void);
void Reset_Window(void);
void Clip_Off(void);
void Set_Mouse_List(struct s_mouse_list *list, short count);
void Play_Streaming_Music(short stream, short loops, short flag);
void Play_Background_Music(void);
void Set_Fade_Percent(short percent);
void Set_Fade_Speed_Percent(short percent);
void Fast_Fade_Out(void);
void Set_Refresh_Stencil(void);
void Get_Auto_Function(void (**function)(void));
void Put_Auto_Function(void (**function)(void));
void Assign_Auto_Function(void (*function_name)(), short delay);
void Deactivate_Auto_Function(void);
void Mark_Time(void);
void Release_Time(short ticks);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
short Get_Input(void);
int Keyboard_Status(void);
void _TOGGLE_PAGES(void);
void Reset_File_Animation_Buffer(void);
void Release_All_Blocks(char *block);
void Set_Page_Off(void);
void Set_Outline_Color(short color_num, short alias_color);
void Set_Font_Style_Outline(short style_num, unsigned char *colors);
void Draw_File_Animation_Stencil(void);
short _Get_Paragraph_Max_Height(short max_width, char *string);
void _Print_Paragraph(short x, short y, short max_width, char *string, short print_type);
char *Allocate_First_Block(char *block, int size);
char *Allocate_Next_Block(char *block, int size);
int Get_Remaining_Block_Space(char *block);
char *Far_Reload_Next(char *file_name, int entry_num, char *base_seg);
char *Farload_Data_Static(char *file_name, short entry_num, char *base_seg, int start_rec, int num_recs, int record_size);
void Clear_Mouse_Image(short mouse_entry);
void Create_Blank_Bitmap(short width, short height, char *bitmap);
void Draw_Picture_To_Bitmap(char *destination_bitmap, char *source_picture);
void Draw_Palette(void *picture);
void Set_Palette_Changes(short start_color, short end_color);
void Fill(short x1, short y1, short x2, short y2, short color);
void Set_File_Animation_Buffer(char *buffer);
void Open_File_Animation(char *file_name, short entry_num);
void Draw_File_Animation(void);
void Refresh_Palette(void);
void Copy_Off_To_Back(void);
void Draw_Bitmap_To_Mouse(short x, short y, char *bitmap, short mouse_entry);
short Random(short n);
void Draw_Main_Antaran_Room_Screen(void);
void Reload_Main_Antaran_Room_Screen(void);
void Get_Antaran_Room_Message(short type);

struct s_mouse_list antaran_room_blank_mouse = { 0, 0, 0, 0, 639, 479 };
unsigned char antaran_room_normal_colors[8] = { 250, 254, 255, 251, 252, 253, 254, 255 };
char *antaran_room_mouse_bitmap;
char *antaran_room_message;

void Main_Antaran_Room_Screen(short type)
{
    short done;
    short field;

    Clear_Fields();
    Deactivate_Help_List();
    Enable_Draw_All_Fields();
    Reset_Window();
    Clip_Off();
    Set_Mouse_List(&antaran_room_blank_mouse, 1);
    Play_Streaming_Music(120, -1, 1);
    Set_Fade_Percent(0);
    Set_Fade_Speed_Percent(10);
    Fast_Fade_Out();
    Clear_Fields();
    Set_Refresh_Stencil();
    Get_Auto_Function(&jim_saved_autofunction);
    Deactivate_Auto_Function();
    Clear_Fields();
    Reload_Main_Antaran_Room_Screen();
    Get_Antaran_Room_Message(1 - type);
    Assign_Auto_Function(Draw_Main_Antaran_Room_Screen, 2);
    done = 0;
    while (done == 0)
    {
        Mark_Time();
        Clear_Fields();
        field = Add_Hidden_Field(0, 0, 639, 479, "", 0);
        if (Get_Input() == field || Keyboard_Status() == 1)
            done = 1;
        if (done == 0)
        {
            Draw_Main_Antaran_Room_Screen();
            _TOGGLE_PAGES();
            Release_Time(2);
        }
    }
    auto_turn_exit = 1;
    Deactivate_Auto_Function();
    Clear_Fields();
    Reset_File_Animation_Buffer();
    Set_Mouse_List(&antaran_room_blank_mouse, 1);
    Play_Background_Music();
    Set_Fade_Percent(0);
    Set_Fade_Speed_Percent(10);
    Fast_Fade_Out();
    Release_All_Blocks(screen_seg);
    Put_Auto_Function(&jim_saved_autofunction);
}

void Draw_Main_Antaran_Room_Screen(void)
{
    short height;

    Set_Page_Off();
    Set_Outline_Color(250, 250);
    if (settings[6] == 1)
        Draw_File_Animation_Stencil();
    Set_Outline_Color(0, 250);
    Set_Font_Style_Outline(4, antaran_room_normal_colors);
    height = _Get_Paragraph_Max_Height(550, antaran_room_message);
    _Print_Paragraph(55, 470 - height, 550, antaran_room_message, 2);
    Play_Streaming_Music(120, -1, 1);
}

void Reload_Main_Antaran_Room_Screen(void)
{
    char *picture;

    antaran_room_mouse_bitmap = Allocate_First_Block(screen_seg, 917);
    picture = Far_Reload_Next("antaroom.LBX", 0, screen_seg);
    Clear_Mouse_Image(0);
    Create_Blank_Bitmap(30, 30, antaran_room_mouse_bitmap);
    Draw_Picture_To_Bitmap(antaran_room_mouse_bitmap, picture);
    Set_Page_Off();
    Draw_Palette(picture);
    Set_Palette_Changes(0, 255);
    Fill(0, 0, 639, 479, 0);
    antaran_room_message = Allocate_Next_Block(screen_seg, 210);
    Set_File_Animation_Buffer(Allocate_Next_Block(screen_seg, Get_Remaining_Block_Space(screen_seg) - 100));
    Set_Refresh_Stencil();
    Open_File_Animation("antaroom.LBX", 1);
    Set_Page_Off();
    Draw_File_Animation();
    Refresh_Palette();
    Copy_Off_To_Back();
    Draw_Bitmap_To_Mouse(0, 0, antaran_room_mouse_bitmap, 0);
    Set_Mouse_List(mouse_list_arrow, 1);
}

void Get_Antaran_Room_Message(short type)
{
    char text[200];
    short n;

    n = Random(4) - 1;
    Farload_Data_Static("antarmsg.LBX", settings[0xd2] * 8 + type * 4 + n, text, 0, 1, 200);
    strcpy(antaran_room_message, text);
}

short Check_Show_Main_Antaran_Room_Screen(void)
{
    return Random(100) < 11;
}
