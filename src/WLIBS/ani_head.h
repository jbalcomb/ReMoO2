/* ani_head.h - the engine's animation (picture) header (F:\WLIBS\ani_head.h: name and place Simtex's, from the
   include lists; structs from the type records of animate.c; the rest ours). */
struct s_palette_header {
    SWORD start;
    SWORD count;
    SDWORD palette_data[256];
};

struct s_animation_header {
    short ddx;
    short ddy;
    short current_frame;
    short total_frames;
    char repeat_frame;
    char multi_frame_full_store;
    char group_count;
    char mask;
    char *frame_offsets[510];
};

extern struct s_animation_header *animation_header;

extern unsigned char reduced_palette_list[512][4];
extern short reduced_palette_count;

/* animate.c's routines (prototypes from the debug info). Parameterless ones are K&R `()` (animate.c's own
   definitions are); the four draw routines file_ani.c calls with untruncated int x, y are K&R too. */
void Draw_No_Glass(SWORD, SWORD, void *);
void Draw(SWORD, SWORD, void *);
void Draw_Animated_Sprite_Back_Diff();
void Draw_No_Glassed_Animated_Sprite(SWORD, SWORD, UBYTE *);
void Draw_No_Glassed_Bitmap_Sprite(SWORD, SWORD, UBYTE *);
void Draw_Glassed_Animated_Sprite();
void Set_Animation_Palette();
void Draw_Glassed_Bitmap_Sprite();
void Draw_Screen_Background_Off(SDWORD *);
void Draw_Animated_Sprite_On_Page();
void Draw_Screen_Background_On(SDWORD *);
void Draw_Glassed_Screen_Background_Off(UBYTE *);
void Draw_Glassed_Screen_Background_On(UBYTE *);
void Clip_On();
void Clip_Off();
void Dot_Stencil_On();
void Dot_Stencil_Off();
SWORD Get_Full_Store_Flag(void *);
void Reset_Animation_Frame(struct s_animation_header *);
void Set_Animation_Frame(struct s_animation_header *, SDWORD);
void Draw_Palette(void *);
void Remap_Draw(SWORD, SWORD, void *);
void Remap_Draw_Animated_Sprite(SWORD, SWORD, UBYTE *);
void Remap_Clipped_Draw_Animated_Sprite(short, short, unsigned char *);
void Draw_Gray_Scaled(SWORD, SWORD, void *, SWORD, SWORD, SWORD);
void Draw_Screen_Background_Off_Gray_Scale(SDWORD *, SWORD, SWORD, SWORD);

extern struct s_palette_header *palette_header;   /* last: animate.c's debug list has it in a later
   symbol-handle buffer than animation_header and its own flags */
