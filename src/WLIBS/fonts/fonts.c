#include "..\wsimtex.h"
#include "..\video.h"
#include "..\mouse.h"
#include "..\ani_head.h"
#define FONTS_C
#include "fonts.h"
extern SWORD PSTR_style; extern UBYTE glass_colors[]; extern UBYTE picture_remap_color_list[]; void *Farload(UBYTE *file_name, SWORD entry);
#include <string.h>
extern SWORD print_ypos, font_background_color, outline_color, current_font_color, current_font_style,
    draw_alias_flag, print_xpos, alias_outline_color;
#include <stdio.h>

/* E:\WLIBS\fonts\fonts.c - the engine's proportional fonts: loading FONTS.LBX style data, font styles / colours /
   shadows, the string printers (screen and bitmap, clipped), PSTR debug printers. Names Simtex's (debug info);
   layout on the original line numbers ours. */

UBYTE current_font_color_array[10];
void *Far_Reload(UBYTE *file_name, SWORD entry, void *buffer); void *Allocate_Space(UDWORD size); void Print(SWORD x, SWORD y, UBYTE *string);
void Print_Display(SWORD x, SWORD y, UBYTE *string, SWORD full_flag); SWORD Print_String(SWORD x, SWORD y, UBYTE *string, SWORD change_color_ok_flag, SWORD full_flag); SWORD Clipped_Print_String(SWORD x, SWORD y, UBYTE *string, SWORD change_color_ok_flag, SWORD full_flag);
SWORD Print_Character(SWORD x, SWORD y, UBYTE character); SWORD Print_Character_No_Alias(SWORD x, SWORD y, UBYTE character); void Set_Normal_Colors_On(void);
UBYTE *palette_block;
struct s_font_header font_header;
void Set_Highlight_Colors_On(void); void Set_Special_Colors_On(void); SWORD Print_Clipped_Character(SWORD x, SWORD y, UBYTE character); void Print_Clipped_Letter(SWORD x, SWORD y, UBYTE char_num, SWORD skip_x, SWORD width, SWORD skip_y, SWORD max_y);
void Print_To_Bitmap(SWORD x, SWORD y, UBYTE *string, void *bitmap); void Print_Display_To_Bitmap(SWORD x, SWORD y, UBYTE *string, SWORD full_flag, void *bitmap); void Print_String_To_Bitmap(SWORD x, SWORD y, UBYTE *string, SWORD change_color_ok_flag, SWORD full_flag, void *bitmap); void Print_Character_To_Bitmap(SWORD x, SWORD y, UBYTE character, void *bitmap);
void Print_Clipped_Letter_To_Bitmap(SWORD x, SWORD y, UBYTE char_num, SWORD skip_x, SWORD width, SWORD skip_y, SWORD max_y, void *bitmap); void Exit_With_Message(char *msg); extern SWORD clipping_flag; extern int screen_pixel_width, screen_pixel_height, screen_refresh_flag;
extern UBYTE *current_video_page; extern char toggle_flag; extern SWORD screen_window_x1, screen_window_x2, screen_window_y1, screen_window_y2; void Disp_PSTR(SDWORD x, SDWORD y, UBYTE *buffer);
void Find_Closest_PSTR_Color(); void Print_Character_ASM(UBYTE *screen, UBYTE *data, UBYTE *colors, SDWORD height);
UBYTE *font_data;
void Print_Character_No_Alias_ASM(UBYTE *screen, UBYTE *data, UBYTE *colors, SDWORD height); void Set_Window(SWORD x1, SWORD y1, SWORD x2, SWORD y2); void Fill(SWORD x1, SWORD y1, SWORD x2, SWORD y2, SWORD color); void Copy_Off_To_On(SWORD x1, SWORD y1, SWORD x2, SWORD y2);
void Set_Page_Off(); SWORD Check_Release_Version(); void Load_Palette(SWORD, SWORD, SWORD); SWORD Get_String_Width(UBYTE *);
void Set_Font(SDWORD, SDWORD); void Set_Font_Solid(SDWORD, SDWORD); void Set_Remap_Font_Style(SDWORD, UBYTE *); void Set_Remap_Font_Style_Shadow_Down(SWORD, UBYTE *);
void Set_Remap_Font_Style_Shadow_Up(SWORD, UBYTE *); void Set_Remap_Font_Style_Shadow_Heavy(SWORD, UBYTE *); void Set_Remap_Font_Style_Outline(SWORD, UBYTE *); void Set_Remap_Font_Style_Outline_Heavy(SWORD, UBYTE *);
void Set_Font_Style(SDWORD, UBYTE *); void Set_Font_Style_Shadow_Down(SWORD, UBYTE *); void Set_Font_Style_Shadow_Up(SWORD, UBYTE *); void Set_Font_Style_Shadow_Heavy(SWORD, UBYTE *);
void Set_Font_Style_Outline(SWORD, UBYTE *); void Set_Font_Style_Outline_Heavy(SWORD, UBYTE *); void Set_Outline_Color(SWORD, SWORD); void Set_Font_LF(SWORD);
UBYTE old_alias_colors[4];
void Set_Font_Spacing_Width(SWORD); void Set_Font_Spacing(SWORD); void Set_Font_Highlight_Colors(UBYTE *); void Set_Font_Special_Colors(UBYTE *);
void Set_Alias_Color(SWORD); void Save_Alias_Colors(); void Restore_Alias_Colors(); void Print_Integer(SWORD, SWORD, SDWORD);
void Print_Unsigned(SWORD, SWORD, UDWORD); void Print_Right(SWORD, SWORD, UBYTE *); void Print_Centered(SWORD, SWORD, UBYTE *); void Print_Integer_Right(SWORD, SWORD, SDWORD);
void Print_Integer_Centered(SWORD, SWORD, SDWORD); void Print_Unsigned_Centered(SWORD, SWORD, UDWORD); void Print_Unsigned_Right(SWORD, SWORD, UDWORD); void Print_Full(SWORD, SWORD, UBYTE *, SDWORD);
void No_Print_Alias(); void PSTRM(SDWORD, SDWORD, SDWORD, UBYTE *); void PSTRS(SDWORD, SDWORD, UBYTE *); void PSTR(SDWORD, SDWORD, SDWORD);
void PSTRL(SDWORD, SDWORD, long); void PSTRU(SDWORD, SDWORD, UDWORD); void Set_Background_Color(SWORD); void Set_Foreground_Color(SWORD);

SWORD default_font_colors[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
SWORD outline_color = 0;
SWORD alias_outline_color = 0;
SWORD draw_alias_flag = 1;
SWORD font_background_color = 0;
UBYTE font_name[80];
SWORD print_ypos, current_font_color, current_font_style, print_xpos, PSTR_style;
void Set_PSTR_Color(int); SWORD Get_Current_Font_Style(); void *Get_Current_Font_Color(); SWORD Get_Font_Height();
SWORD Get_Font_Vertical_Spacing(); char *Get_Current_Highlight_Color(); char *Get_Current_Special_Color(); void Print_Right_To_Bitmap(SWORD, SWORD, UBYTE *, void *);
void Print_Centered_To_Bitmap(SWORD, SWORD, UBYTE *, void *); void Print_Full_To_Bitmap(SWORD, SWORD, UBYTE *, SWORD, void *); void Set_PSTR_Style(SWORD);




void Load_Font_File(UBYTE *font_file)
{
    static UBYTE *font_ptr = 0;
    UBYTE *style_data;

    if (font_ptr == 0)
    {
        style_data = Farload(font_file, 0);
        palette_block = Allocate_Space(0x3164);
        font_ptr = style_data;

    } else {

        free(font_ptr);
        font_ptr = 0;
        style_data = Farload(font_file, 0);
        font_ptr = style_data;
    }


    Copy_Structure(glass_colors, style_data, 0x40);

    style_data += 0x40;

    Copy_Structure(&font_header, style_data, 0x235c);

    style_data += 0x235c;

    font_data = style_data;


    strcpy(font_name, font_file);
}


void Load_Palette(SWORD entry, SWORD start_color, SWORD end_color)
{
    UBYTE *palette_data;
    SDWORD i;
    UBYTE *buffer[10];


    palette_data = Far_Reload(font_name, entry + 1, palette_block);

    Copy_Structure(current_palette[start_color], palette_data + start_color * 4, (end_color - start_color) * 4 + 4);


    mouse_palette = (struct s_mouse_palette *)(palette_data + 0x400);

    Set_Palette_Changes(start_color, end_color);
}






SWORD Get_String_Width(UBYTE *string)
{   SWORD pos, width, char_num, horizontal_spacing;
    pos = 0;
    width = 0;

    horizontal_spacing = font_header.current_horizontal_spacing;

    while (string[pos] != 0 && string[pos] != 0x15)
    {
        char_num = string[pos];
        if (char_num >= 32)
            width += font_header.current_font_widths[char_num] + horizontal_spacing;

        pos++;
    }

    return width;
}





void Set_Font(SDWORD style_num, SDWORD color_num)
{
    SDWORD i;

    current_font_style = style_num;
    current_font_color = color_num;

    for (i = 0; i < 8; i++)
    {
        font_header.normal_colors[i] = default_font_colors[color_num];
        font_header.current_colors[i] = default_font_colors[color_num];
    }

    font_header.current_base_height = font_header.base_height[style_num];
    font_header.shadow_flag = 0;


    font_header.current_vertical_spacing = font_header.vertical_spacing[style_num];
    font_header.current_horizontal_spacing = font_header.horizontal_spacing[style_num];
    font_header.height = font_header.current_base_height;
    font_header.current_line_feed = font_header.current_base_height + font_header.current_vertical_spacing;

    for (i = 0; i < 255; i++)
    {
        font_header.current_font_widths[i] = font_header.font_widths[style_num][i];
        font_header.current_data_offsets[i] = font_header.data_offsets[style_num][i];
    }
}







void Set_Font_Solid(SDWORD style_num, SDWORD color_num)
{
    SDWORD i;

    current_font_style = style_num;
    current_font_color = color_num;

    for (i = 0; i < 8; i++)
    {
        font_header.normal_colors[i] = color_num;
        font_header.current_colors[i] = color_num;
    }

    font_header.current_base_height = font_header.base_height[style_num];
    font_header.current_vertical_spacing = font_header.vertical_spacing[style_num];
    font_header.current_horizontal_spacing = font_header.horizontal_spacing[style_num];
    font_header.height = font_header.current_base_height;
    font_header.current_line_feed = font_header.current_base_height + font_header.current_vertical_spacing;

    for (i = 0; i < 255; i++)
    {
        font_header.current_font_widths[i] = font_header.font_widths[style_num][i];
        font_header.current_data_offsets[i] = font_header.data_offsets[style_num][i];
    }
}




void Set_Remap_Font_Style(SDWORD style_num, UBYTE *colors)
{
    SDWORD i;

    current_font_style = style_num;

    for (i = 0; i < 8; i++)
    {
        font_header.normal_colors[i] = picture_remap_color_list[colors[i]];
        font_header.current_colors[i] = picture_remap_color_list[colors[i]];
        current_font_color_array[i] = picture_remap_color_list[colors[i]];
    }

    font_header.current_base_height = font_header.base_height[style_num];
    font_header.height = font_header.base_height[style_num];
    font_header.shadow_flag = 0;

    font_header.current_vertical_spacing = font_header.vertical_spacing[style_num];
    font_header.current_horizontal_spacing = font_header.horizontal_spacing[style_num];
    font_header.current_line_feed = font_header.height + font_header.current_vertical_spacing;

    for (i = 0; i < 255; i++)
    {
        font_header.current_font_widths[i] = font_header.font_widths[style_num][i];
        font_header.current_data_offsets[i] = font_header.data_offsets[style_num][i];
    }
}




void Set_Remap_Font_Style_Shadow_Down(SWORD style_num, UBYTE *colors)
{
    Set_Remap_Font_Style(style_num, colors);
    font_header.shadow_flag = 1;
}




void Set_Remap_Font_Style_Shadow_Up(SWORD style_num, UBYTE *colors)
{
    Set_Remap_Font_Style(style_num, colors);
    font_header.shadow_flag = 2;
}




void Set_Remap_Font_Style_Shadow_Heavy(SWORD style_num, UBYTE *colors)
{
    Set_Remap_Font_Style(style_num, colors);
    font_header.shadow_flag = 3;
}




void Set_Remap_Font_Style_Outline(SWORD style_num, UBYTE *colors)
{
    Set_Remap_Font_Style(style_num, colors);
    font_header.shadow_flag = 4;
}




void Set_Remap_Font_Style_Outline_Heavy(SWORD style_num, UBYTE *colors)
{
    Set_Remap_Font_Style(style_num, colors);
    font_header.shadow_flag = 5;
}





void Set_Font_Style(SDWORD style_num, UBYTE *colors)
{
    SDWORD i;

    for (i = 0; i < 8; i++)
    {
        font_header.normal_colors[i] = colors[i];
        font_header.current_colors[i] = colors[i];
        current_font_color_array[i] = colors[i];
    }


    current_font_style = style_num;

    font_header.current_base_height = font_header.base_height[style_num];
    font_header.height = font_header.base_height[style_num];
    font_header.shadow_flag = 0;

    font_header.current_vertical_spacing = font_header.vertical_spacing[style_num];
    font_header.current_horizontal_spacing = font_header.horizontal_spacing[style_num];
    font_header.current_line_feed = font_header.height + font_header.current_vertical_spacing;




    memcpy(font_header.current_font_widths, font_header.font_widths[style_num], 256);
    memcpy(font_header.current_data_offsets, font_header.data_offsets[style_num], 1024);

}






void Set_Font_Style_Shadow_Down(SWORD style_num, UBYTE *colors)
{
    Set_Font_Style(style_num, colors);
    font_header.shadow_flag = 1;
}





void Set_Font_Style_Shadow_Up(SWORD style_num, UBYTE *colors)
{
    Set_Font_Style(style_num, colors);
    font_header.shadow_flag = 2;
}






void Set_Font_Style_Shadow_Heavy(SWORD style_num, UBYTE *colors)
{
    Set_Font_Style(style_num, colors);
    font_header.shadow_flag = 3;
}





void Set_Font_Style_Outline(SWORD style_num, UBYTE *colors)
{
    Set_Font_Style(style_num, colors);
    font_header.shadow_flag = 4;
}





void Set_Font_Style_Outline_Heavy(SWORD style_num, UBYTE *colors)
{
    Set_Font_Style(style_num, colors);
    font_header.shadow_flag = 5;
}






void Set_Outline_Color(SWORD color_num, SWORD alias_color)
{
    outline_color = color_num;
    alias_outline_color = alias_color;
}





void Set_Font_LF(SWORD spacing)
{
    font_header.current_line_feed = spacing;
    font_header.height = font_header.current_base_height + spacing;
}





void Set_Font_Spacing_Width(SWORD spacing)
{
    font_header.current_font_widths[32] = spacing;
}







void Set_Font_Spacing(SWORD spacing)
{
    font_header.current_horizontal_spacing = spacing;
}





void Set_Font_Highlight_Colors(UBYTE *colors)
{
    SDWORD i;

    for (i = 0; i < 8; i++) font_header.highlight_colors[i] = colors[i];
}






void Set_Font_Special_Colors(UBYTE *colors)
{
    SDWORD i;

    for (i = 0; i < 8; i++)
        font_header.special_colors[i] = colors[i];
}






void Set_Alias_Color(SWORD palette_num)
{
    SDWORD i, start_offset;


    font_header.normal_colors[0] = palette_num;
    font_header.highlight_colors[0] = palette_num;
    font_header.special_colors[0] = palette_num;
    font_header.current_colors[0] = palette_num;
}


void Save_Alias_Colors()
{
    SDWORD i;

    old_alias_colors[0] = font_header.normal_colors[0];
    old_alias_colors[1] = font_header.highlight_colors[0];
    old_alias_colors[2] = font_header.special_colors[0];
    old_alias_colors[3] = font_header.current_colors[0];

}

void Restore_Alias_Colors()
{
    SDWORD i;
    font_header.normal_colors[0] = old_alias_colors[0];
    font_header.highlight_colors[0] = old_alias_colors[1];
    font_header.special_colors[0] = old_alias_colors[2];
    font_header.current_colors[0] = old_alias_colors[3];
}





void Print_Integer(SWORD x, SWORD y, SDWORD val)
{
    UBYTE buffer[10];
    SDWORD next_x;

    itoa(val, buffer, 10);
    Print(x, y, buffer);
}





void Print_Unsigned(SWORD x, SWORD y, UDWORD val)
{
    UBYTE buffer[10];
    SDWORD next_x;

    utoa(val, buffer, 10);
    Print(x, y, buffer);
}






void Print_Right(SWORD x, SWORD y, UBYTE *string)
{
    SDWORD string_len, next_x;


    string_len = Get_String_Width(string) - 1;
    Print(x - string_len, y, string);
}




void Print_Centered(SWORD x, SWORD y, UBYTE *string)
{
    SDWORD string_len, next_x;


    string_len = Get_String_Width(string);
    Print(x - string_len / 2, y, string);
}




void Print_Integer_Right(SWORD x, SWORD y, SDWORD val)
{
    UBYTE buffer[10];
    SDWORD next_x;

    itoa(val, buffer, 10);
    Print_Right(x, y, buffer);
}




void Print_Integer_Centered(SWORD x, SWORD y, SDWORD val)
{
    UBYTE buffer[10];
    SDWORD next_x;

    itoa(val, buffer, 10);
    Print_Centered(x, y, buffer);
}




void Print_Unsigned_Centered(SWORD x, SWORD y, UDWORD val)
{
    UBYTE buffer[10];
    SDWORD next_x;

    utoa(val, buffer, 10);
    Print_Centered(x, y, buffer);
}




void Print_Unsigned_Right(SWORD x, SWORD y, UDWORD val)
{
    UBYTE buffer[10];
    SDWORD next_x;

    utoa(val, buffer, 10);
    Print_Right(x, y, buffer);
}




void Print_Full(SWORD x, SWORD y, UBYTE *string, SDWORD right_side)
{
    if (right_side < 0)
        right_side = 0;

    Print_Display(x, y, string, right_side);
}





void Print(SWORD x, SWORD y, UBYTE *string)
{


    Print_Display(x, y, string, 0);
}

void Print_Display(SWORD x, SWORD y, UBYTE *string, SWORD full_flag)
{
    SDWORD outline_style, current_color_set, i, ddx, x1, x2, y1, y2;

    outline_style = font_header.shadow_flag;

    ddx = 0;

    if (outline_style != 0)
    {
        for (i = 1; i < 8; i++) font_header.current_colors[i] = outline_color;
        font_header.current_colors[0] = alias_outline_color;

        draw_alias_flag = 1;

        if (outline_style == 3 || outline_style == 5) ddx = 2;
        else ddx = 1;

        if (outline_style != 2)
        {
            if (clipping_flag == 1)
            {
                Clipped_Print_String(x + 1, y + 1, string, 0, full_flag);
                Clipped_Print_String(x, y + 1, string, 0, full_flag);
                Clipped_Print_String(x + 1, y, string, 0, full_flag);

            } else {

                Print_String(x + 1, y + 1, string, 0, full_flag);
                Print_String(x, y + 1, string, 0, full_flag);
                Print_String(x + 1, y, string, 0, full_flag);
            }
        }
        if (outline_style != 1 && outline_style != 3)
        {
            if (clipping_flag == 1)
            {
                Clipped_Print_String(x - 1, y, string, 0, full_flag);
                Clipped_Print_String(x - 1, y - 1, string, 0, full_flag);
                Clipped_Print_String(x, y - 1, string, 0, full_flag);

            } else {

                Print_String(x - 1, y, string, 0, full_flag);
                Print_String(x - 1, y - 1, string, 0, full_flag);
                Print_String(x, y - 1, string, 0, full_flag);
            }
        }

        if (outline_style == 3 || outline_style == 5)
        {
            if (clipping_flag == 1)
            {
                Clipped_Print_String(x + 2, y + 2, string, 0, full_flag);
                Clipped_Print_String(x + 1, y + 2, string, 0, full_flag);
                Clipped_Print_String(x + 2, y + 1, string, 0, full_flag);

            } else {

                Print_String(x + 2, y + 2, string, 0, full_flag);
                Print_String(x + 1, y + 2, string, 0, full_flag);
                Print_String(x + 2, y + 1, string, 0, full_flag);
            }
        }


        if (outline_style > 3)
        {
            if (clipping_flag == 1)
            {
                Clipped_Print_String(x + 1, y - 1, string, 0, full_flag);
                Clipped_Print_String(x - 1, y + 1, string, 0, full_flag);

            } else {

                Print_String(x + 1, y - 1, string, 0, full_flag);
                Print_String(x - 1, y + 1, string, 0, full_flag);
            }
        }

        if (outline_style == 5)
        {
            if (clipping_flag == 1)
            {
                Clipped_Print_String(x + 2, y, string, 0, full_flag);
                Clipped_Print_String(x, y + 2, string, 0, full_flag);

            } else {

                Print_String(x + 2, y, string, 0, full_flag);
                Print_String(x, y + 2, string, 0, full_flag);
            }
        }

        for (i = 0; i < 8; i++)
            font_header.current_colors[i] = font_header.normal_colors[i];
    }

    draw_alias_flag = 0;



    if (clipping_flag == 1)
        Clipped_Print_String(x, y, string, 1, full_flag);
    else
        Print_String(x, y, string, 1, full_flag);

    x1 = x - ddx;
    y1 = y - ddx;

    if (full_flag != 0)
    {
        x2 = x + ddx + full_flag;

    } else {

        x2 = x + ddx + Get_String_Width(string);
    }
    y2 = y + ddx + font_header.height;

    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 >= screen_pixel_width) x2 = screen_pixel_width - 1;
    if (y2 >= screen_pixel_height) y2 = screen_pixel_height - 1;

    if (screen_refresh_flag >= 2)
        Add_Square_To_Scan_List(x1, y1, x2, y2);

}



SWORD Print_String(SWORD x, SWORD y, UBYTE *string, SWORD change_color_ok_flag, SWORD full_flag)
{
    SDWORD ptr, button_flag, tab, character, space_count, current_space, space_remainder, space_add, i;
    char tab_string[4];



    ptr = 0;
    print_xpos = x;
    print_ypos = y;

    if (full_flag != 0)
    {
        current_space = 0;
        space_remainder = 0;

        i = 0;
        space_count = 0;
        while (string[i] != 0 && string[i] != 13 && string[i] != 20 && string[i] != 25 && string[i] != 21 && string[i] != 29)
        {
            if (string[i] == ' ') ++space_count;
            ++i;
        }
        if (space_count == 0) full_flag = 0;

        full_flag -= Get_String_Width(string);
        if (full_flag <= 0) full_flag = 0;
        else
        {
            space_remainder = full_flag % space_count;
            space_add = full_flag / space_count;
        }
    }

    while ((character = string[ptr]) != 0)
    {
        switch (character)
        {
                case 1: if (change_color_ok_flag != 0) Set_Normal_Colors_On();
                break;

                case 2: if (change_color_ok_flag != 0) Set_Highlight_Colors_On();
                break;

                case 3: if (change_color_ok_flag != 0) Set_Special_Colors_On();
                break;

                case 4: if (change_color_ok_flag != 0) Set_Highlight_Colors_On();
                break;



                case 13: case 20: print_ypos += font_header.current_line_feed;
                print_xpos = x;
                break;










                case 25: case 29: print_xpos = x + string[ptr + 1];
                ++ptr;
                break;

                case 8: break;



                case 21: return print_xpos;

                default: if (draw_alias_flag == 0)
                    print_xpos = Print_Character(print_xpos, print_ypos, character);
                else
                    print_xpos = Print_Character_No_Alias(print_xpos, print_ypos, character);

                if (full_flag != 0 && character == ' ')
                {
                    print_xpos += space_add;
                    if (current_space < space_remainder) ++print_xpos;
                    ++current_space;
                }
        }


        ++ptr;
    }


    return print_xpos;
}

void No_Print_Alias() { draw_alias_flag = 1; }


void Set_Normal_Colors_On(void)
{
    SDWORD i;

    for (i = 0; i < 8; i++)
        font_header.current_colors[i] = font_header.normal_colors[i];
}


void Set_Highlight_Colors_On(void)
{
    SDWORD i;

    for (i = 0; i < 8; i++)
        font_header.current_colors[i] = font_header.highlight_colors[i];
}


void Set_Special_Colors_On(void)
{
    SDWORD i;

    for (i = 0; i < 8; i++)
        font_header.current_colors[i] = font_header.special_colors[i];
}


void PSTRM(SDWORD x, SDWORD y, SDWORD val, UBYTE *string)
{
    UBYTE buffer[15];
    SDWORD i, j, old_color, old_style;


    i = 0;
    while (string[i] != 0) i++;

    old_style = current_font_style;
    old_color = current_font_color;
    Set_Font(PSTR_style, 15);

    Disp_PSTR(x, y, string);
    j = (Get_String_Width(string) + 2) / 10;
    itoa(val, buffer, 10);
    Disp_PSTR(x + j + 1, y, buffer);

    Set_Font(old_style, old_color);
}


void PSTRS(SDWORD x, SDWORD y, UBYTE *string)
{
    Disp_PSTR(x, y, string);
}


void PSTR(SDWORD x, SDWORD y, SDWORD val)
{
    UBYTE buffer[15];

    itoa(val, buffer, 10);
    Disp_PSTR(x, y, buffer);
}


void PSTRL(SDWORD x, SDWORD y, long val)
{
    UBYTE buffer[15];

    ltoa(val, buffer, 10);
    Disp_PSTR(x, y, buffer);
}


void PSTRU(SDWORD x, SDWORD y, UDWORD value)
{
    unsigned long val;
    UBYTE buffer[15];

    val = value;
    ultoa(val, buffer, 10);
    Disp_PSTR(x, y, buffer);
}


SWORD Print_Character(SWORD x, SWORD y, UBYTE char_num)
{
    SDWORD screen_pos, screen_start, line_num, i;
    SWORD height, pos, new_x;
    UBYTE data, skip_count;
    SDWORD data_offset;
    screen_start = y * screen_pixel_width + x;
    height = font_header.current_base_height;
    data_offset = font_header.current_data_offsets[char_num];

    Print_Character_ASM(current_video_page + screen_start, font_data + data_offset, font_header.current_colors, height);



    new_x = x + font_header.current_font_widths[char_num] + font_header.current_horizontal_spacing;

    return new_x;
}


SWORD Print_Character_No_Alias(SWORD x, SWORD y, UBYTE char_num)
{
    SDWORD screen_pos, screen_start, line_num, i;
    SWORD height, pos, new_x;
    UBYTE data, skip_count;
    SDWORD data_offset;

    screen_start = y * screen_pixel_width + x;
    height = font_header.current_base_height;
    data_offset = font_header.current_data_offsets[char_num];

    Print_Character_No_Alias_ASM(current_video_page + screen_start, font_data + data_offset, font_header.current_colors, height);



    new_x = x + font_header.current_font_widths[char_num] + font_header.current_horizontal_spacing;

    return new_x;
}


void Set_Background_Color(SWORD color_num)
{
    font_background_color = color_num;
}


void Set_Foreground_Color(SWORD color_num)
{
    Set_Font(0, color_num);
}


void Disp_PSTR(SDWORD x, SDWORD y, UBYTE *buffer)
{
    SDWORD old_color, old_style, base_height, old_x1, old_y1, old_x2, old_y2, old_page, old_screen_refresh_flag;



    if (Check_Release_Version() == 0)
    {

        toggle_flag = 1;
        old_screen_refresh_flag = screen_refresh_flag;
        screen_refresh_flag = 0;
        x = x * (screen_pixel_width / 80);
        y = y * (screen_pixel_height / 25);

        old_x1 = screen_window_x1;
        old_y1 = screen_window_y1;
        old_x2 = screen_window_x2;
        old_y2 = screen_window_y2;

        Set_Window(0, 0, 1000, 1000);
        old_style = current_font_style;
        old_color = current_font_color;
        Set_Font(PSTR_style, 0);


        Set_Page_Off();
        Fill(x, y, x + Get_String_Width(buffer), y + font_header.height, font_background_color);

        Set_Font(PSTR_style, 0);
        Find_Closest_PSTR_Color();
        Print(x, y, buffer);
        Copy_Off_To_On(x, y, x + Get_String_Width(buffer), y + font_header.height);

        Set_Window(old_x1, old_y1, old_x2, old_y2);
        Set_Font(old_style, old_color);
        screen_refresh_flag = old_screen_refresh_flag;
        toggle_flag = 0; }
}


void Find_Closest_PSTR_Color()
{
    SDWORD highest_value, value, i, pos;

    highest_value = 0;
    pos = 0;

    for (i = 0; i < 256; i++)
    {
        value = current_palette[i][1] + current_palette[i][2] + current_palette[i][3];


        if (value > highest_value)
        {
            pos = i;
            highest_value = value;
        }
    }

    for (i = 0; i < 8; i++)
        font_header.current_colors[i] = pos;
}


void Set_PSTR_Color(int color_num)
{
    default_font_colors[15] = color_num;
}


SWORD Get_Current_Font_Style()
{
    return current_font_style;
}


void *Get_Current_Font_Color()
{
    return current_font_color_array;
}


SWORD Get_Font_Height()
{
    return font_header.height;
}

SWORD Get_Font_Vertical_Spacing()
{
    return font_header.current_vertical_spacing;
}

char *Get_Current_Highlight_Color()
{
    return font_header.highlight_colors;
}
char *Get_Current_Special_Color()
{
    return font_header.special_colors;
}


SWORD Clipped_Print_String(SWORD x, SWORD y, UBYTE *string, SWORD change_color_ok_flag, SWORD full_flag)
{
    SDWORD ptr, button_flag, tab, height, character, space_count, current_space, space_remainder, space_add, i;
    char tab_string[4];



    height = font_header.height;

    if (screen_window_y2 < y || y + height < screen_window_y1)
    {
        return 1;
    }





    ptr = 0;
    print_xpos = x;
    print_ypos = y;

    if (full_flag != 0)
    {
        current_space = 0;
        space_remainder = 0;

        i = 0;
        space_count = 0;
        while (string[i] != 0 && string[i] != 13 && string[i] != 20 && string[i] != 25 && string[i] != 21 && string[i] != 29)
        {
            if (string[i] == ' ') ++space_count;
            ++i;
        }
        if (space_count == 0) full_flag = 0;

        full_flag -= Get_String_Width(string);
        if (full_flag <= 0) full_flag = 0;
        else
        {
            space_remainder = full_flag % space_count;
            space_add = full_flag / space_count;
        }
    }

    while ((character = string[ptr]) != 0)
    {
        switch (character)
        {
                case 1: if (change_color_ok_flag != 0) Set_Normal_Colors_On();
                break;

                case 2: if (change_color_ok_flag != 0) Set_Highlight_Colors_On();
                break;

                case 3: if (change_color_ok_flag != 0) Set_Special_Colors_On();
                break;

                case 4: if (change_color_ok_flag != 0) Set_Highlight_Colors_On();
                break;



                case 13: case 20: print_ypos += font_header.current_line_feed;
                print_xpos = x;
                break;










                case 25: case 29: print_xpos = x + string[ptr + 1];
                ++ptr;
                break;


                case 8: break;


                case 21: return print_xpos;



                default: print_xpos = Print_Clipped_Character(print_xpos, print_ypos, character);





                if (full_flag != 0 && character == ' ')
                {
                    print_xpos += space_add;
                    if (current_space < space_remainder) ++print_xpos;
                    ++current_space;
                }
        }


        ++ptr;
    }

    return print_xpos;
}


SWORD Print_Clipped_Character(SWORD x, SWORD y, UBYTE character)
{
    SWORD skip_x, height, width, spacing, cpos, skip_y, max_y, next_x;
    UBYTE stringer[2];


    if (character > 128) return x;

    width = font_header.current_font_widths[character];
    height = font_header.height;
    spacing = font_header.current_horizontal_spacing;

    if (x >= screen_window_x1 && x + width <= screen_window_x2 && y >= screen_window_y1 && y + height <= screen_window_y2)
    {
        next_x = Print_Character(x, y, character);
    } else {

        next_x = x + width + spacing;

        if (x < screen_window_x1)
        {
            skip_x = screen_window_x1 - x;
            if (skip_x >= width) return next_x;
            x = screen_window_x1;
            width -= skip_x;

        } else {
            skip_x = 0;
        }
        if (x + width > screen_window_x2)
        {
            width = screen_window_x2 + 1 - x;
            if (width < 1) return next_x;
        }

        if (y < screen_window_y1)
        {
            skip_y = screen_window_y1 - y;
            y = screen_window_y1;

        } else skip_y = 0;

        if (y + height > screen_window_y2) max_y = screen_window_y2 + 1 - y;
        else max_y = height;

        Print_Clipped_Letter(x, y, character, skip_x, width, skip_y, max_y);
    }

    next_x = x + width + spacing;
    return next_x;
}


void Print_Clipped_Letter(SWORD x, SWORD y, UBYTE char_num, SWORD skip_x, SWORD width, SWORD skip_y, SWORD max_y)
{
    SDWORD screen_pos, screen_start, line_num, i, screen_pos_start, screen_pos_end;
    SWORD data_offset, height, pos, new_x;
    UBYTE data, skip_count;


    screen_start = y * screen_pixel_width + x - skip_x;
    height = font_header.current_base_height;
    data_offset = font_header.current_data_offsets[char_num];

    if (max_y > height) max_y = height;

    for (line_num = 0; line_num < skip_y; line_num++)
    {
        while (font_data[data_offset] != 128) ++data_offset;
        ++data_offset;
    }

    max_y -= skip_y;

    for (line_num = 0; line_num < max_y; line_num++)
    {
        screen_pos = screen_start;
        screen_pos_start = screen_start + skip_x;
        screen_pos_end = screen_pos_start + width;

        data = font_data[data_offset];
        while (data != 128)
        {
            if (data > 128) screen_pos += data & 0x7f;
            else
            {
                if (screen_pos >= screen_pos_start && screen_pos < screen_pos_end)
                    current_video_page[screen_pos] = font_header.current_colors[data - 1];
                ++screen_pos;
            }
            ++data_offset;
            data = *(font_data + data_offset);
        }
        ++data_offset;
        screen_start += screen_pixel_width;
    }
    new_x = x + font_header.current_font_widths[char_num] + font_header.current_horizontal_spacing;
}






void Print_Right_To_Bitmap(SWORD x, SWORD y, UBYTE *string, void *bitmap)
{
    SDWORD string_len, next_x;


    string_len = Get_String_Width(string) - 1;
    Print_To_Bitmap(x - string_len, y, string, bitmap);
}




void Print_Centered_To_Bitmap(SWORD x, SWORD y, UBYTE *string, void *bitmap)
{
    SDWORD string_len, next_x;


    string_len = Get_String_Width(string);
    Print_To_Bitmap(x - string_len / 2, y, string, bitmap);
}





void Print_Full_To_Bitmap(SWORD x, SWORD y, UBYTE *string, SWORD right_side, void *bitmap)
{
    if (right_side < 0) right_side = 0;
    Print_Display_To_Bitmap(x, y, string, right_side, bitmap);
}






void Print_To_Bitmap(SWORD x, SWORD y, UBYTE *string, void *bitmap)
{
    Print_Display_To_Bitmap(x, y, string, 0, bitmap);
}


void Print_Display_To_Bitmap(SWORD x, SWORD y, UBYTE *string, SWORD full_flag, void *bitmap)
{
    SDWORD outline_style, current_color_set, i, ddx, x1, x2, y1, y2;

    animation_header = bitmap;
    if ((animation_header->mask & 3) != 1)
        Exit_With_Message("Print only works on bitmaps");

    outline_style = font_header.shadow_flag;

    ddx = 0;

    if (outline_style != 0)
    {
        font_header.current_colors[0] = alias_outline_color;
        for (i = 1; i < 8; i++) font_header.current_colors[i] = outline_color;

        draw_alias_flag = 1;

        if (outline_style == 3 || outline_style == 5) ddx = 2;
        else ddx = 1;

        if (outline_style != 2)
        {
            Print_String_To_Bitmap(x + 1, y + 1, string, 0, full_flag, bitmap);
            Print_String_To_Bitmap(x, y + 1, string, 0, full_flag, bitmap);
            Print_String_To_Bitmap(x + 1, y, string, 0, full_flag, bitmap);
        }
        if (outline_style != 1 && outline_style != 3)
        {
            Print_String_To_Bitmap(x - 1, y, string, 0, full_flag, bitmap);
            Print_String_To_Bitmap(x - 1, y - 1, string, 0, full_flag, bitmap);
            Print_String_To_Bitmap(x, y - 1, string, 0, full_flag, bitmap);
        }

        if (outline_style == 3 || outline_style == 5)
        {
            Print_String_To_Bitmap(x + 2, y + 2, string, 0, full_flag, bitmap);
            Print_String_To_Bitmap(x + 1, y + 2, string, 0, full_flag, bitmap);
            Print_String_To_Bitmap(x + 2, y + 1, string, 0, full_flag, bitmap);
        }

        if (outline_style > 3)
        {
            Print_String_To_Bitmap(x + 1, y - 1, string, 0, full_flag, bitmap);
            Print_String_To_Bitmap(x - 1, y + 1, string, 0, full_flag, bitmap);
        }

        if (outline_style == 5)
        {
            Print_String_To_Bitmap(x + 2, y, string, 0, full_flag, bitmap);
            Print_String_To_Bitmap(x, y + 2, string, 0, full_flag, bitmap);
        }

        for (i = 0; i < 8; i++)
            font_header.current_colors[i] = font_header.normal_colors[i];
    }
    draw_alias_flag = 0;

    Print_String_To_Bitmap(x, y, string, 1, full_flag, bitmap);
}



void Print_String_To_Bitmap(SWORD x, SWORD y, UBYTE *string, SWORD change_color_ok_flag, SWORD full_flag, void *bitmap)
{   SDWORD i, button_flag, tab, height, width, current_space, space_remainder, space_add, space_count; UBYTE character; UBYTE tab_string[4]; SDWORD ptr;
    i = 0;


    height = font_header.height;
    width = Get_String_Width(string);
    current_space = 0;
    space_remainder = 0;
    space_add = 0;
    space_count = 0;


    ptr = 0;

    print_xpos = x;
    print_ypos = y;

    if (!(y <= ((struct s_animation_header *)bitmap)->ddy && y + height > 0 && x <= ((struct s_animation_header *)bitmap)->ddx && x + width > 0))
    {
        return;
    }
    if (full_flag != 0)
    {
        while (string[i] != 0 && string[i] != 13 && string[i] != 20 && string[i] != 25 && string[i] != 21 && string[i] != 29)
        {
            if (string[i] == ' ')
                space_count++;

            i++;
        }

        if (space_count == 0)
            full_flag = 0;

        full_flag -= Get_String_Width(string);

        if (full_flag <= 0)
            full_flag = 0;
        else
        {
            space_remainder = full_flag % space_count;
            space_add = full_flag / space_count;
        }
    }

    while ((character = string[ptr]) != 0)
    {
        switch (character)
        {

                case 1: if (change_color_ok_flag != 0)
                    Set_Normal_Colors_On();
                break;


                case 2: if (change_color_ok_flag != 0)
                    Set_Highlight_Colors_On();
                break;


                case 3: if (change_color_ok_flag != 0)
                    Set_Special_Colors_On();
                break;


                case 4: if (change_color_ok_flag != 0)
                    Set_Highlight_Colors_On();
                break;






                case 13: case 20: case 21: case 25: case 29: return;


                case 8: break;

                default: Print_Character_To_Bitmap(print_xpos, print_ypos, character, bitmap);
                print_xpos += font_header.current_font_widths[character] + font_header.current_horizontal_spacing;

                if (full_flag != 0 && character == ' ')
                {
                    print_xpos += space_add;

                    if (current_space < space_remainder)
                        print_xpos++;

                    current_space++;
                }
        }



        ptr++;
    }
}


void Print_Character_To_Bitmap(SWORD x, SWORD y, UBYTE character, void *bitmap)
{
    SWORD next_x, skip_x, height, width, spacing, cpos, skip_y, max_y, bitmap_max_width, bitmap_max_height, new_x;



    if (character > 128) return;


    width = font_header.current_font_widths[character];
    height = font_header.height;
    spacing = font_header.current_horizontal_spacing;

    next_x = x + width + spacing;

    bitmap_max_width = ((struct s_animation_header *)bitmap)->ddx - 1;
    bitmap_max_height = ((struct s_animation_header *)bitmap)->ddy - 1;

    if (x < 0)
    {
        skip_x = -x;
        if (skip_x >= width) return;
        x = 0;
        width -= skip_x;

    } else {
        skip_x = 0;
    }

    if (x + width > bitmap_max_width)
    {
        width = bitmap_max_width + 1 - x;
        if (width < 1) return;
    }

    if (y < 0)
    {
        skip_y = -y;
        y = 0;

    } else skip_y = 0;

    if (y + height > bitmap_max_height) max_y = bitmap_max_height + 1 - y;
    else max_y = height;

    Print_Clipped_Letter_To_Bitmap(x, y, character, skip_x, width, skip_y, max_y, bitmap);
}



void Print_Clipped_Letter_To_Bitmap(SWORD x, SWORD y, UBYTE char_num, SWORD skip_x, SWORD width, SWORD skip_y, SWORD max_y, void *bitmap)
{
    SDWORD screen_pos, screen_start, line_num, i, screen_pos_start, screen_pos_end;
    SWORD data_offset, height, pos, new_x;
    UBYTE data, skip_count;
    SWORD bitmap_width, bitmap_height;
    UBYTE *frame_offset;
    long *frame_offset_table;



    animation_header = bitmap;

    frame_offset_table = (long *)((UBYTE *)animation_header + 12);


    frame_offset = (UBYTE *)animation_header + frame_offset_table[animation_header->current_frame];


    bitmap_width = animation_header->ddx;

    screen_start = bitmap_width * y + x - skip_x;
    height = font_header.current_base_height;
    data_offset = font_header.current_data_offsets[char_num];

    if (max_y > height) max_y = height;

    for (line_num = 0; line_num < skip_y; line_num++)
    {
        while (font_data[data_offset] != 128) ++data_offset;
        ++data_offset;
    }

    max_y -= skip_y;

    for (line_num = 0; line_num < max_y; line_num++)
    {
        screen_pos = screen_start;
        screen_pos_start = screen_start + skip_x;
        screen_pos_end = screen_pos_start + width;

        data = font_data[data_offset];
        while (data != 128)
        {
            if (data > 128)
                screen_pos += data & 0x7f;
            else
            {
                if (data != 0 && screen_pos >= screen_pos_start && screen_pos < screen_pos_end)
                    frame_offset[screen_pos] = font_header.current_colors[data - 1];

                screen_pos++;
            }
            ++data_offset;
            data = *(font_data + data_offset);
        }
        ++data_offset;
        screen_start += bitmap_width;
    }
    new_x = x + font_header.current_font_widths[char_num] + font_header.current_horizontal_spacing;
}


void Set_PSTR_Style(SWORD style)
{
    PSTR_style = style;
}
