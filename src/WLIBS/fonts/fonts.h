/* fonts.h - the engine's font interface (F:\WLIBS\fonts\fonts.h: name and place Simtex's, from the include lists;
   struct s_font_header from the type records of fonts.c; the rest ours: what the recovered modules need). */
struct s_font_header {
    char current_colors[8];
    short height;
    short shadow_flag;
    char normal_colors[8];
    char highlight_colors[8];
    char special_colors[8];
    short current_base_height;
    short current_line_feed;
    short current_vertical_spacing;
    short current_horizontal_spacing;
    char current_font_widths[256];
    unsigned int current_data_offsets[256];
    short base_height[8];
    short horizontal_spacing[8];
    short vertical_spacing[8];
    char font_widths[6][256];
    unsigned int data_offsets[6][256];
};

#ifndef FONTS_C     /* fonts.c defines these in its own symbol-handle order (an early extern would fix their
                       debug / _BSS place); every other includer sees the same declarations as before */
extern unsigned char *font_data;
extern struct s_font_header font_header;
#endif

void Load_System_Font();
