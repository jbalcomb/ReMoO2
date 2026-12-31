/* video.h - the engine's video interface (F:\WLIBS\video.h: name and place Simtex's, from the include
   lists; content ours: the declarations the recovered modules need). */
extern unsigned int vsync_speed_flag;
void Set_Palette_Changes(short start_color, short end_color);
void Clear_Palette_Changes(short start_color, short end_color);
void Refresh_Palette(void);

/* the mouse shape records (tags / members from sysfont.c's type records; here, not in mouse.h, because
   they use wsimtex.h types; fields.c is the one includer that reads video.h BEFORE wsimtex.h - it skips them and
   declares s_mouse_list itself) */
#ifdef WSIMTEX_H
struct s_mouse_palette {
    char mouse_images[20][576];
};

struct s_mouse_list {
    SWORD image_num;
    SWORD center_offset;
    SWORD x1;
    SWORD y1;
    SWORD x2;
    SWORD y2;
};
#endif

void Save_Refresh(void);
void Restore_Refresh(void);
void Set_Refresh_Differential_No_Full(void);
void Clear_Scan_List(void);
void Add_Square_To_Scan_List(int x1, int y1, int x2, int y2);   /* setvesa.asm: int arithmetic reaches it untruncated (line.c) */
void Toggle_Pages(void);

#ifndef VIDEO_C     /* video.c defines these in its own symbol-handle order (an early extern would fix their
                       debug / _BSS place); every other includer sees the same declarations as before */
extern unsigned char current_palette[256][4];
extern struct s_mouse_palette *mouse_palette;
extern short video_card;
#endif
