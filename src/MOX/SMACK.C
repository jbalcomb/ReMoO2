/* SMACK.C - plays a Smacker cinematic full screen (Master of Orion II 1.31, D:\MOX\SMACK.C). Reconstructed from
   ORION2.EXE; function and variable names are Simtex's (debug info), struct s_mouse_list and the engine prototypes
   are Simtex's (fields.c, video.c, smckplay.c, ...); parameter / local names ours. The game declares some engine
   routines with other return types than the engine defines them (Keyboard_Status int, the Smacker frame getters
   short): written as the calls compile. */

struct s_mouse_list {                   /* fields.c */
    short image_num;
    short center_offset;
    short x1;
    short y1;
    short x2;
    short y2;
};

extern int global_cache_size;
extern char *global_cache_seg;
extern short jim_current_stream;
extern short FULL_DRAW_SCREEN_FLAG;
extern char settings[];                 /* MOX.C; settings[19] = the sound flag passed to Smacker - ours */

void Free_Buffer_Space(void);
char *Allocate_Buffer_Space(int size);
void Set_Page_Off(void);
void Toggle_Pages(void);
void Copy_Off_To_Back(void);
void Set_Refresh_Stencil(void);
void Set_Refresh_Differential(void);
void Fade_Stream_Down(int dec_val);
void Stop_Stream(void);
void Set_Mouse_List(struct s_mouse_list *list, short count);
short Mouse_Button(void);
void Get_Auto_Function(void (**function)(void));
void Put_Auto_Function(void (**function)(void));
void Assign_Auto_Function(void (*function_name)(), short delay);
void Deactivate_Auto_Function(void);
void Enable_Draw_All_Fields(void);
void Draw_Visible_Fields(void);
void Clear_Fields(void);
void Deactivate_Help_List(void);
void Set_Window(short x1, short y1, short x2, short y2);
void Clip_On(void);
void Fill(short x1, short y1, short x2, short y2, short color);
void Refresh_Palette(void);
void Darken_Palette(int percent);
void Clear_Palette_Changes(short start_color, short end_color);
int Keyboard_Status(void);
int Read_Key(void);
char Open_Smacker_Animation(char *name, char sound_flag, unsigned int user_flags);
int Get_Smacker_Animation_Width(void);
int Get_Smacker_Animation_Height(void);
int Get_Smacker_Animation_Total_Frames(void);
short Get_Smacker_Animation_Frame(void);
void Draw_Smacker_Animation(int x, int y);
void Close_Smacker_Animation(void);
short Get_Fade_Percent(void);
void Set_Fade_Percent(short percent);
void Set_Fade_Speed_Percent(short percent);
void Fast_Fade_Out(void);
void Mox_Update(void);
void Play_Background_Music(void);
void Smack_Fade(short mode);
void Draw_Smack_Screen(void);

struct s_mouse_list smack_mouse = { 0, 0, 0, 0, 639, 479 };
void (*smack_auto_function)(void);
short smack_y;
short smack_x;

void Play_Cinematic(char *name, unsigned int flags, char fade)
{
    short frames;
    short done;
    short frame;

    Free_Buffer_Space();
    Set_Page_Off();
    Fade_Stream_Down(25);
    if (fade == 1)
    {
        Smack_Fade(4);
        Set_Mouse_List(&smack_mouse, 1);
    }
    else
    {
        Get_Auto_Function(&smack_auto_function);
        Deactivate_Auto_Function();
        Set_Refresh_Stencil();
        Enable_Draw_All_Fields();
        Draw_Visible_Fields();
        Copy_Off_To_Back();
    }
    Set_Refresh_Differential();
    Assign_Auto_Function(Draw_Smack_Screen, 0);
    Clear_Fields();
    Deactivate_Help_List();
    Set_Window(0, 0, 639, 479);
    Clip_On();
    Stop_Stream();
    Open_Smacker_Animation(name, settings[19], flags);
    if (flags & 0x100000)
    {
        smack_x = (640 - Get_Smacker_Animation_Width()) / 2;
        smack_y = (480 - Get_Smacker_Animation_Height()) / 4;
    }
    else
    {
        smack_x = (640 - Get_Smacker_Animation_Width()) / 2;
        smack_y = (480 - Get_Smacker_Animation_Height()) / 2;
    }
    if (fade == 1)
    {
        Set_Page_Off();
        Fill(0, 0, 639, 479, 0);
        Toggle_Pages();
        Fill(0, 0, 639, 479, 0);
        Draw_Smacker_Animation(smack_x, smack_y);
        Refresh_Palette();
        Darken_Palette(100);
        Toggle_Pages();
        Set_Fade_Percent(100);
        Smack_Fade(3);
    }
    frames = Get_Smacker_Animation_Total_Frames();
    done = 0;
    while (done == 0)
    {
        if (Keyboard_Status() == 1)
        {
            Read_Key();
            done = 1;
        }
        if (Mouse_Button())
            done = 1;
        Set_Page_Off();
        Draw_Smacker_Animation(smack_x, smack_y);
        Toggle_Pages();
        Mox_Update();
        frame = Get_Smacker_Animation_Frame();
        if (frame == frames - 1)
            done = 1;
    }
    Deactivate_Auto_Function();
    if (fade == 1)
    {
        Smack_Fade(4);
        Set_Page_Off();
        Fill(0, 0, 639, 479, 0);
        Toggle_Pages();
        Set_Fade_Percent(0);
        Set_Fade_Speed_Percent(10);
        Fast_Fade_Out();
    }
    Close_Smacker_Animation();
    global_cache_seg = Allocate_Buffer_Space(global_cache_size);
    Mox_Update();
    jim_current_stream = -1;
    Play_Background_Music();
    if (fade == 0)
    {
        FULL_DRAW_SCREEN_FLAG = 1;
        Put_Auto_Function(&smack_auto_function);
    }
    Set_Refresh_Stencil();
}

void Smack_Fade(short mode)
{
    short percent;
    short step;
    short current;

    if (mode == 3)
    {
        current = Get_Fade_Percent();
        step = -10;
        percent = 100;
        if (current == 0)
            return;
    }
    else
    {
        current = Get_Fade_Percent();
        step = 10;
        percent = 0;
        if (current == 100)
            return;
    }
    do
    {
        if (percent >= 0 && percent < 100)
            Darken_Palette(percent);
        percent += step;
    } while (percent != 110 && percent != -10);
    Clear_Palette_Changes(0, 255);
}

void Draw_Smack_Screen(void)
{
    Draw_Smacker_Animation(smack_x, smack_y);
}
