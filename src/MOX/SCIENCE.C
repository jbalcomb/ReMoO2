/* SCIENCE.C - science room animations (Master of Orion II 1.31, D:\MOX\SCIENCE.C). Draft reconstructed from
   ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <string.h>

extern char *screen_seg;
extern char *global_cache_seg;
extern short PLAYER_NUM;
extern char settings[553];
char science_room_lbx[] = "SCIENCE.LBX";
char tech_item_anim_fmt[] = "TANM_%03hi.LBX";
char scientist_anim_fmt[] = "SR_R%x_SC.LBX";
char spy_anim_fmt[] = "SR_R%x_SP.LBX";
char trooper_anim_fmt[] = "SR_R%x_TR.LBX";
char scientist_anim_find_pat[] = "SR_R?_SC.LBX";
char spy_anim_find_pat[] = "SR_R?_SP.LBX";
char trooper_anim_find_pat[] = "SR_R?_TR.LBX";
unsigned char science_high_color[8] = { 0xf0, 0xf6, 0xf3, 0xf4, 0xf4, 0xf5, 0xf6, 0xf7 };
unsigned char science_normal_color[8] = { 0xf2, 0xf5, 0xf4, 0xf4, 0xf4, 0xf4, 0xf5, 0xf6 };
static short bm_scale_x[6] = { 6, 21, 37, 60, 85, 100 };
static short bm_scale_y[6] = { 6, 20, 37, 58, 85, 100 };
static short bm_scaled_x1[5] = { 373, 349, 320, 283, 239 };
static short bm_scaled_y1[5] = { 203, 179, 149, 113, 69 };
char *science_mouse_bitmap;

#pragma pack(1)
struct s_technology_fields {            /* 23 bytes */
    char *name;                         /* +0x00 (ours) */
    char f04[4];
    short next;                         /* +0x08 (ours) */
    short apps[4];                      /* +0x0a (ours) */
    char f12[0x17 - 0x12];
};
struct s_player {                       /* 3753 bytes */
    char f000[0x25];
    unsigned char race;                 /* +0x25 */
    char f026[0x117 - 0x26];
    unsigned char apps[0x321 - 0x117];  /* +0x117 */
    unsigned char researching;          /* +0x321 */
    char f322[0xea9 - 0x322];
};
#pragma pack()
extern struct s_technology_fields technology_fields[];
extern struct s_player *player;
extern struct s_player *cur_plyr_ptr;
char *Technology_Fields_Name(short field);
void Decode_Text_Field(char *text, short field, short max_length);
int sprintf(char *buf, const char *fmt, ...);
void Clear_Fields(void);
void Fast_Fade_Out(void);
void Push_Block(char *block);
void Pop_Block(char *block);
char *Allocate_First_Block(char *block, long size);
void Set_File_Animation_Buffer(char *buffer);
void Reset_File_Animation_Buffer(void);
void Get_Text_Message(char *file_name, short entry, char *message, short max_length);
int Decode_Text_Tech_And_Other_Name(char *msg, short player_num, short other, short tech, short size);
int Decode_Text_System(char *msg, short system, short size);
int Decode_Text_Name_And_Tech(char *msg, short player_num, short tech, short size);
char *Cache_Player_Spy_Anim(void);
char *Cache_Player_Trooper_Anim(void);
char *Cache_Other_Scientist_Anim(short player_num);
static void Science_Room(char *anim, unsigned short count, unsigned short *techs, char *msg);
void Get_Auto_Function(char *af);
void Put_Auto_Function(char *af);
void Deactivate_Help_List(void);
void Clip_Off(void);
void Mox_Update(void);
char *Far_Reload_Next(char *file_name, int entry, char *seg);
char *Allocate_Next_Block(char *block, int size);
int Get_Bitmap_Size(short w, short h);
unsigned int Flush_Buffer_Space(char *base_seg);
void Set_Animation_Frame(struct s_animation_header *picture, long frame_num);
void Create_Blank_Bitmap(short w, short h, char *bitmap);
void Set_Outline_Color(short a, short b);
void Set_Font_Style_Outline(short style, unsigned char *colors);
void Set_Font_Style(long style_num, unsigned char *colors);
void Set_Mouse_List(void *list, short n);
extern char mouse_list_none[];
extern char mouse_list_arrow[];
void Open_Multi_File_Animation(char *file, short entry, short a);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
short Add_Hot_Key(char *key);
void Set_Page_Off(void);
void Assign_Auto_Function(void (*f)(void), short n);
void Clear_Mouse_Picture(void);
void Clear_Mouse_Image(short entry);
void Draw_Picture_To_Bitmap(char *bitmap, char *picture);
void Draw_Bitmap_To_Mouse(short x, short y, char *bitmap, short entry);
void Set_Palette_Changes(short start, short end);
void Draw_Palette(char *pal);
void Turn_Off_Palettes(short start, short end);
void Set_Refresh_Stencil(void);
void Fill(short x1, short y1, short x2, short y2, short color);
void Copy_Off_To_Back(void);
void Disable_Mouse_Wait(void);
void Enable_Mouse_Wait(void);
void Clear_Mouse_Buffer(void);
void Play_Streaming_Music(short music_id, short transition_id, short loop);
void Mark_Time(void);
void Darken_Palette(short percent);
void Clear_Palette_Changes(short start, short end);
void _TOGGLE_PAGES(void);
void Release_Time(short n);
void Set_Fade_Percent(short percent);
short Get_Input(void);
void Draw_Multi_File_Animation_Palette(int file_num);
void Refresh_Palette(void);
void Copy_Bitmap_To_Bitmap(char *dst, char *src);
void Get_Help_Lbx_Name(char *name);
char *Far_Reload_Data(char *file_name, int entry, char *seg, int rec, int n, int size);
void Print_Formatted_Paragraph_To_Bitmap(short x, short y, short width, char *text, short justify, char *bitmap);
short Get_Formatted_Paragraph_Max_Height(short width, char *text);
void Set_Font_LF(short n);
void Print_To_Bitmap(short x, short y, char *text, char *bitmap);
struct s_weapon_mod_sc {
    char *name;
    char f4[0x0f - 4];
};
extern struct s_weapon_mod_sc weapon_modifications[];
short Mouse_Button(void);
void Jumble_Bitmap(char *dst, char *src, short amount, short step);
void Print_Formatted_Paragraph(short x, short y, short width, char *text, short justify);
void Scale_Bitmap(char *dst, char *src, short sx, short sy);
void Draw_Science_Room(void);
void Update_Science_Anims(int unused, char anim, char top, char bottom);
void Reset_Mouse_Picture(void);
void Play_Background_Music(void);
void Draw_Multi_File_Animation_Stencil(short file_num);
void Draw_Multi_File_Animation(short file_num);
void Set_File_Animation_Frame(short frame);
char *Buffer_Reload(char *file_name, int entry_num, char *base_seg);
void Draw(short x, short y, char *picture);

void Show_Off_Stolen_Tech(short other, short tech)
{
    char msg[256];

    Push_Block(screen_seg);
    Set_File_Animation_Buffer(Allocate_First_Block(screen_seg, 510000));
    Get_Text_Message("billtext.lbx", 2, msg, 256);
    Decode_Text_Tech_And_Other_Name(msg, PLAYER_NUM, other, tech, 256);
    Science_Room(Cache_Player_Spy_Anim(), 1, &other, msg);
    Reset_File_Animation_Buffer();
    Pop_Block(screen_seg);
    Reset_Mouse_Picture();
    Play_Background_Music();
}

void Show_Off_Captured_Tech(unsigned short *techs, unsigned short count, short system)
{
    char msg[256];

    Push_Block(screen_seg);
    Set_File_Animation_Buffer(Allocate_First_Block(screen_seg, 510000));
    Get_Text_Message("billtext.lbx", 3, msg, 256);
    Decode_Text_System(msg, system, 256);
    Science_Room(Cache_Player_Trooper_Anim(), count, techs, msg);
    Reset_File_Animation_Buffer();
    Pop_Block(screen_seg);
    Reset_Mouse_Picture();
    Play_Background_Music();
}

void Scientist_With_Tech(short player_num, short tech)
{
    char msg[256];

    Push_Block(screen_seg);
    Set_File_Animation_Buffer(Allocate_First_Block(screen_seg, 510000));
    Get_Text_Message("billtext.lbx", 0, msg, 256);
    Decode_Text_Name_And_Tech(msg, PLAYER_NUM, tech, 256);
    Science_Room(Cache_Other_Scientist_Anim(player_num), 1, &tech, msg);
    Reset_File_Animation_Buffer();
    Pop_Block(screen_seg);
    Reset_Mouse_Picture();
    Play_Background_Music();
}

void Show_Off_Researched_Tech(short player_num)
{
    char text[256];
    char anim[64];
    short apps[4];
    short *list;
    unsigned short n;
    unsigned short i;

    cur_plyr_ptr = &player[player_num];
    n = 0;
    if (cur_plyr_ptr->researching) {
        Technology_Fields_Name(cur_plyr_ptr->researching);
        list = technology_fields[cur_plyr_ptr->researching].apps;
        for (i = 0; i < 4; i++) {
            if (list[i] > 0 && cur_plyr_ptr->apps[list[i]] == 3)
                apps[n++] = list[i];
        }
    }
    if (n) {
        Get_Text_Message("billtext.lbx", 1, text, 250);
        Decode_Text_Field(text, cur_plyr_ptr->researching, 250);
    } else {
        text[0] = 0;
    }
    if (n > 0) {
        sprintf(anim, scientist_anim_fmt, player[player_num].race);
        Science_Room(anim, n, apps, text);
    } else {
        Clear_Fields();
        Fast_Fade_Out();
    }
}

static void Science_Room(char *anim, unsigned short count, unsigned short *techs, char *msg)
{
    char *d;
    char *pic;
    unsigned short left;
    char *bm1;
    char *bm2;
    char helpname[20];
    char af[4];
    unsigned short i;
    char title[80];
    char names[4][64];
    short hotkey;
    unsigned short b;
    short jumble;
    short jumble_amt;
    char anim_done;
    char *desc_buf;
    char *bm3;
    unsigned short idx;
    int mods;
    char first = 0;
    short k = 0;
    short fade = 0;
    unsigned short *p = 0;
    short input = 0;
    short h = 0;

    Get_Auto_Function(af);
    Deactivate_Help_List();
    Clip_Off();
    left = count;
    Push_Block(screen_seg);
    Clear_Fields();
    for (i = 0; i < left; i++)
        sprintf(names[i], tech_item_anim_fmt, techs[i] & 0x1ff);
    Mox_Update();
    pic = Far_Reload_Next(science_room_lbx, 0, screen_seg);
    science_mouse_bitmap = Allocate_Next_Block(screen_seg, 0x395);
    desc_buf = Allocate_Next_Block(screen_seg, 0x57c);
    bm1 = Allocate_Next_Block(screen_seg, Get_Bitmap_Size(0xaf, 0xc3));
    bm2 = Allocate_Next_Block(screen_seg, Get_Bitmap_Size(0xaf, 0xc3));
    bm3 = Allocate_Next_Block(screen_seg, Get_Bitmap_Size(600, 0x3c));
    Flush_Buffer_Space(global_cache_seg);
    if (!settings[6])
        Set_Animation_Frame(Buffer_Reload(science_room_lbx, 1, global_cache_seg), 5);
    Create_Blank_Bitmap(0xaf, 0xc3, bm1);
    Create_Blank_Bitmap(0xaf, 0xc3, bm2);
    Create_Blank_Bitmap(600, 0x3c, bm3);
    Set_Outline_Color(0, 0xf0);
    Set_Font_Style_Outline(4, science_normal_color);
    Set_Mouse_List(mouse_list_none, 1);
    Fast_Fade_Out();
    Open_Multi_File_Animation(anim, 0, 1);
    Add_Hidden_Field(0, 0, 639, 479, "", 0);
    hotkey = Add_Hot_Key("\x1b");
    Set_Page_Off();
    Assign_Auto_Function(Draw_Science_Room, 2);
    Clear_Mouse_Picture();
    Clear_Mouse_Image(0);
    Create_Blank_Bitmap(30, 30, science_mouse_bitmap);
    Draw_Picture_To_Bitmap(science_mouse_bitmap, pic);
    Draw_Bitmap_To_Mouse(0, 0, science_mouse_bitmap, 0);
    Set_Mouse_List(mouse_list_arrow, 1);
    Get_Text_Message("billtext.lbx", 4, title, 80);
    Buffer_Reload(science_room_lbx, 1, global_cache_seg);
    Set_Palette_Changes(0, 255);
    Draw_Palette(pic);
    Turn_Off_Palettes(0, 255);
    Set_Refresh_Stencil();
    Fill(0, 0, 639, 479, 0);
    Draw_Multi_File_Animation(1);
    Copy_Off_To_Back();
    Turn_Off_Palettes(0, 255);
    Disable_Mouse_Wait();
    Clear_Mouse_Buffer();
    fade = 100;
    while (fade > 0) {
        Play_Streaming_Music(0x75, -2, 1);
        fade -= 20;
        Mark_Time();
        if (fade < 0)
            fade = 0;
        Set_Palette_Changes(0, 255);
        Darken_Palette(fade);
        Clear_Palette_Changes(0, 255);
        Draw(0, 0, Buffer_Reload(science_room_lbx, 2, global_cache_seg));
        _TOGGLE_PAGES();
        Release_Time(1);
    }
    Set_Fade_Percent(0);
    if (count > 0) {
        idx = 0;
        first = 1;
        anim_done = 0;
        for (;;) {
            char modbuf[256];
            short entry;

            Play_Streaming_Music(0x75, -2, 1);
            Mark_Time();
            input = Get_Input();
            if (input != 0 || first == 1) {
                if (left == 0 || input == hotkey)
                    break;
                Update_Science_Anims(1, 0, 1, 1);
                _TOGGLE_PAGES();
                Open_Multi_File_Animation(names[idx], 0, 0);
                Set_Page_Off();
                Draw_Multi_File_Animation_Palette(0);
                Refresh_Palette();
                Copy_Bitmap_To_Bitmap(bm2, bm1);
                p = &techs[idx];
                Get_Help_Lbx_Name(helpname);
                entry = *p & 0x1ff;
                d = Far_Reload_Data(helpname, 0, desc_buf, entry, 1, 0x57b);
                Create_Blank_Bitmap(0xaf, 0xc3, bm1);
                Set_Font_Style(3, science_high_color);
                Print_Formatted_Paragraph_To_Bitmap(2, 1, 0xab, d, 2, bm1);
                h = Get_Formatted_Paragraph_Max_Height(0xab, d) + 1;
                Set_Font_Style(2, science_high_color);
                Set_Font_LF(1);
                if (*p & 0x4000) {
                    idx++;
                    Print_To_Bitmap(2, h, title, bm1);
                    mods = techs[idx];
                    b = 1;
                    modbuf[0] = 0;
                    for (; mods; b++) {
                        if (mods & 1) {
                            strcat(modbuf, weapon_modifications[b].name);
                            strcat(modbuf, "\r");
                        }
                        mods >>= 1;
                    }
                    Print_Formatted_Paragraph_To_Bitmap(2, h + 0xf, 0xab, modbuf, 2, bm1);
                } else
                    Print_Formatted_Paragraph_To_Bitmap(2, h, 0xab, d + 0x67, 2, bm1);
                first = 0;
                idx++;
                left--;
                jumble_amt = settings[6] ? 100 : 0;
                jumble = 6;
                do
                    Update_Science_Anims(1, 0, 1, 1);
                while (Mouse_Button());
                Clear_Mouse_Buffer();
            } else
                Update_Science_Anims(1, 1, 1, 1);
            if (anim_done) {
                if (jumble_amt <= 0)
                    Draw(0xdd, 0x2c, bm1);
                else {
                    Jumble_Bitmap(bm2, bm1, jumble_amt, jumble);
                    Draw(0xdd, 0x2c, bm2);
                    jumble_amt -= 20;
                    if (jumble > 1)
                        jumble--;
                }
            } else
                anim_done = ((short *)Buffer_Reload(science_room_lbx, 1, global_cache_seg))[2] >= 5;
            Set_Outline_Color(0, 0xf2);
            Set_Font_Style_Outline(4, science_normal_color);
            Print_Formatted_Paragraph(0x91, 0x1a4, 0x17c, msg, 2);
            Release_Time(1);
            _TOGGLE_PAGES();
        }
        k = ((short *)Buffer_Reload(science_room_lbx, 1, global_cache_seg))[2] - 1;
        while (k >= 0 && settings[6]) {
            Mark_Time();
            Set_Animation_Frame(Buffer_Reload(science_room_lbx, 1, global_cache_seg), k);
            Update_Science_Anims(0, 0, 1, 1);
            if (k < 5) {
                Scale_Bitmap(bm2, bm1, bm_scale_x[k], bm_scale_y[k]);
                Draw(bm_scaled_x1[k], bm_scaled_y1[k], bm2);
            } else
                Draw(0xdd, 0x2c, bm1);
            Release_Time(1);
            _TOGGLE_PAGES();
            Play_Streaming_Music(0x75, -2, 1);
            k -= 1;
        }
        Update_Science_Anims(0, 0, 0, 0);
        _TOGGLE_PAGES();
    }
    Pop_Block(screen_seg);
    Clear_Fields();
    Clear_Mouse_Buffer();
    Enable_Mouse_Wait();
    Put_Auto_Function(af);
    Set_Fade_Percent(0);
}

void Update_Science_Anims(int unused, char anim, char top, char bottom)
{
    if (settings[6])
        Draw_Multi_File_Animation_Stencil(1);
    else
        Set_File_Animation_Frame(18);
    if (top == 1)
        Draw(0, 0, Buffer_Reload(science_room_lbx, 2, global_cache_seg));
    if (anim)
        Draw_Multi_File_Animation(0);
    if (bottom == 1)
        Draw(0, 0, Buffer_Reload(science_room_lbx, 1, global_cache_seg));
}

void Draw_Science_Room(void)
{
}
