#include "..\wsimtex.h"
#include "..\video.h"

/* F:\WLIBS\graphics\graphics.c - clip window, rectangle fills (plain / interlaced / gray-scale / tint), dots and
   boxes (MoO2 1.31). Names Simtex's (debug info); layout ours. */

unsigned int fill_mask_data[4] = { 0x00000000, 0x000000ff, 0x0000ffff, 0x00ffffff };
short old_screen_window_x1, old_screen_window_x2, old_screen_window_y1, old_screen_window_y2;

extern short screen_window_x1, screen_window_x2, screen_window_y1, screen_window_y2;
extern int screen_pixel_width, screen_pixel_height, screen_refresh_flag;
extern char *current_video_page; extern unsigned short clipping_flag;
extern unsigned char glass_remap_colors[16][256];
extern unsigned char *palette_color_list; extern unsigned char graphics_buffer[2048];
void Line(short x1, short y1, short x2, short y2, short color);
void Tint_Fill(short x1, short y1, short x2, short y2, short color);
void Gray_Scale_Fill(short x1, short y1, short x2, short y2, char *color_array, short color_count, short inverse_flag);








void Set_Window(short x1, short y1, short x2, short y2)
{
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 >= screen_pixel_width) x2 = screen_pixel_width - 1;
    if (y2 >= screen_pixel_height) y2 = screen_pixel_height - 1;

    screen_window_x1 = x1;
    screen_window_y1 = y1;
    screen_window_x2 = x2;
    screen_window_y2 = y2;
}

void Save_Window()
{
    old_screen_window_x1 = screen_window_x1;
    old_screen_window_y1 = screen_window_y1;
    old_screen_window_x2 = screen_window_x2;
    old_screen_window_y2 = screen_window_y2;
}
void Restore_Window()
{
    screen_window_x1 = old_screen_window_x1;
    screen_window_y1 = old_screen_window_y1;
    screen_window_x2 = old_screen_window_x2;
    screen_window_y2 = old_screen_window_y2;
}


void Reset_Window()
{
    screen_window_x1 = 0;
    screen_window_y1 = 0;
    screen_window_x2 = screen_pixel_width - 1;
    screen_window_y2 = screen_pixel_height - 1;
}




void Fill(short x1, short y1, short x2, short y2, short color)
{
    int y, pos, line_add, center_columns, start_x, end_x, x;
    unsigned int long_color, start_mask, end_mask, start_color, end_color, column_mask, value;
    unsigned int *long_current_video_page;
    int start_width, center_width, end_width, line_start, column_height;

    long_current_video_page = current_video_page;

    if (x1 > x2) Swap_Short(&x1, &x2);
    if (y1 > y2) Swap_Short(&y1, &y2);

    if (clipping_flag == 1) {

        if (x1 >= screen_window_x2 || x2 <= screen_window_x1)

            return;

        if (y1 >= screen_window_y2 || y2 <= screen_window_y1)

            return;


        if (x1 < screen_window_x1) x1 = screen_window_x1;
        if (y1 < screen_window_y1) y1 = screen_window_y1;
        if (x2 > screen_window_x2) x2 = screen_window_x2;
        if (y2 > screen_window_y2) y2 = screen_window_y2;
    }

    if (screen_refresh_flag >= 2) Add_Square_To_Scan_List(x1, y1, x2, y2);

    long_color = color;
    long_color += long_color << 8;
    long_color += long_color << 16;

    start_x = x1 / 4;
    end_x = x2 / 4;

    if (start_x != end_x) {

        center_columns = end_x - start_x - 1;

        start_width = 4 - (x1 & 3);
        center_width = end_x - start_x - 1;
        end_width = (x2 & 3) + 1;

        if (start_width == 4) {

            start_width = 0;
            ++center_width;
        }

        if (end_width == 4) {

            end_width = 0;
            ++center_width;
        }

        line_start = y1 * screen_pixel_width;
        column_height = y2 - y1 + 1;

        if (start_width != 0) {

            Fill_Column(color, &current_video_page[x1 + line_start], start_width, column_height);
            Fill_Region(color, &current_video_page[start_x * 4 + line_start + 4], center_width, column_height);

        } else {

            if (center_width != 0)
                Fill_Region(color, &current_video_page[start_x * 4 + line_start], center_width, column_height);
        }

        if (end_width != 0)
            Fill_Column(color, &current_video_page[end_x * 4 + line_start], end_width, column_height);

    } else {

        pos = y1 * screen_pixel_width + x1;

        Fill_Column(color, &current_video_page[pos], x2 - x1 + 1, y2 - y1 + 1);
    }
}







void Interlaced_Fill(short x1, short y1, short x2, short y2, short color1, short color2)
{
    int y, pos, line_add, center_columns, start_x, end_x, x;
    unsigned int long_color, start_mask, end_mask, start_color, end_color, column_mask, value;
    unsigned int *long_current_video_page;
    int start_width, center_width, end_width, line_start, column_height;
    unsigned int combined_color;


    combined_color = color1 + (color2 << 8);

    long_current_video_page = current_video_page;


    if (clipping_flag == 1) {

        if (x1 < screen_window_x1) x1 = screen_window_x1;
        if (y1 < screen_window_y1) y1 = screen_window_y1;
        if (x2 > screen_window_x2) x2 = screen_window_x2;
        if (y2 > screen_window_y2) y2 = screen_window_y2;
    }
    if (x1 > x2) return;

    if (y1 > y2) return;




    if (screen_refresh_flag >= 2) Add_Square_To_Scan_List(x1, y1, x2, y2);





    start_x = x1 / 4;
    end_x = x2 / 4;

    if (start_x != end_x) {

        center_columns = end_x - start_x - 1;

        start_width = 4 - (x1 & 3);
        center_width = end_x - start_x - 1;
        end_width = (x2 & 3) + 1;

        if (start_width == 4) {

            start_width = 0;
            ++center_width;
        }

        if (end_width == 4) {

            end_width = 0;
            ++center_width;
        }

        line_start = y1 * screen_pixel_width;
        column_height = y2 - y1 + 1;

        if (start_width != 0) {

            Interlaced_Fill_Column(combined_color, &current_video_page[x1 + line_start], start_width, column_height);
            Interlaced_Fill_Region(combined_color, &current_video_page[start_x * 4 + line_start + 4], center_width, column_height);

        } else {

            if (center_width != 0)
                Interlaced_Fill_Region(combined_color, &current_video_page[start_x * 4 + line_start], center_width, column_height);
        }

        if (end_width != 0)
            Interlaced_Fill_Column(combined_color, &current_video_page[end_x * 4 + line_start], end_width, column_height);

    } else {

        pos = y1 * screen_pixel_width + x1;

        Interlaced_Fill_Column(combined_color, &current_video_page[pos], x2 - x1 + 1, y2 - y1 + 1);
    }
}








void Tri_Interlaced_Fill(short x1, short y1, short x2, short y2, short color1, short color2, short color3)
{
    int y, pos, line_add, center_columns, start_x, end_x, x;
    unsigned int long_color, start_mask, end_mask, start_color, end_color, column_mask, value;
    unsigned int *long_current_video_page;
    int start_width, center_width, end_width, line_start, column_height;
    unsigned int combined_color;


    combined_color = color1 + (color2 << 8) + (color3 << 16);

    long_current_video_page = current_video_page;

    if (x1 > x2) Swap_Short(&x1, &x2);
    if (y1 > y2) Swap_Short(&y1, &y2);

    if (clipping_flag == 1) {

        if (x1 < screen_window_x1) x1 = screen_window_x1;
        if (y1 < screen_window_y1) y1 = screen_window_y1;
        if (x2 > screen_window_x2) x2 = screen_window_x2;
        if (y2 > screen_window_y2) y2 = screen_window_y2;
    }

    if (screen_refresh_flag >= 2) Add_Square_To_Scan_List(x1, y1, x2, y2);

    start_x = x1 / 4;
    end_x = x2 / 4;

    if (start_x != end_x) {

        center_columns = end_x - start_x - 1;

        start_width = 4 - (x1 & 3);
        center_width = end_x - start_x - 1;
        end_width = (x2 & 3) + 1;

        if (start_width == 4) {

            start_width = 0;
            ++center_width;
        }

        if (end_width == 4) {

            end_width = 0;
            ++center_width;
        }

        line_start = y1 * screen_pixel_width;
        column_height = y2 - y1 + 1;

        if (start_width != 0) {

            Tri_Interlaced_Fill_Column(combined_color, &current_video_page[x1 + line_start], start_width, column_height);
            Tri_Interlaced_Fill_Region(combined_color, &current_video_page[start_x * 4 + line_start + 4], center_width, column_height);

        } else {

            if (center_width != 0)
                Tri_Interlaced_Fill_Region(combined_color, &current_video_page[start_x * 4 + line_start], center_width, column_height);
        }

        if (end_width != 0)
            Tri_Interlaced_Fill_Column(combined_color, &current_video_page[end_x * 4 + line_start], end_width, column_height);

    } else {

        pos = y1 * screen_pixel_width + x1;

        Tri_Interlaced_Fill_Column(combined_color, &current_video_page[pos], x2 - x1 + 1, y2 - y1 + 1);
    }
}








void Gray_Scale_Fill(short x1, short y1, short x2, short y2, char *color_array, short color_count, short inverse_flag)
{
    int y, pos, line_add, center_columns, start_x, end_x, x, i;
    unsigned int long_color, start_mask, end_mask, start_color, end_color, column_mask, value;
    unsigned int *long_current_video_page;
    int start_width, center_width, end_width, line_start, column_height;


    long_current_video_page = current_video_page;

    if (x1 > x2) Swap_Short(&x1, &x2);
    if (y1 > y2) Swap_Short(&y1, &y2);

    if (clipping_flag == 1) {

        if (x1 < screen_window_x1) x1 = screen_window_x1;
        if (y1 < screen_window_y1) y1 = screen_window_y1;
        if (x2 > screen_window_x2) x2 = screen_window_x2;
        if (y2 > screen_window_y2) y2 = screen_window_y2;
    }
    if (screen_refresh_flag >= 2) Add_Square_To_Scan_List(x1, y1, x2, y2);
    palette_color_list = graphics_buffer;


    Establish_Color_Gradient(color_count, inverse_flag);

    line_add = screen_pixel_width - (x2 - x1 + 1);

    for (i = 0; i < 256; i++)
        palette_color_list[i] = color_array[palette_color_list[i]];

    Gray_Scale_Fill_Pixels(&current_video_page[y1 * screen_pixel_width + x1], palette_color_list, line_add, x2 - x1 + 1, y2 - y1 + 1);

}








void Interlaced_Gray_Scale_Fill(short x1, short y1, short x2, short y2, char *color_array1, char *color_array2, short color_count, short inverse_flag)
{
    int y, pos, line_add, center_columns, start_x, end_x, x, i;
    unsigned int long_color, start_mask, end_mask, start_color, end_color, column_mask, value;
    unsigned int *long_current_video_page;
    int start_width, center_width, end_width, line_start, column_height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;
    int width, height;



    if (x1 > x2) Swap_Short(&x1, &x2);
    if (y1 > y2) Swap_Short(&y1, &y2);

    if (clipping_flag == 1) {

        if (x1 < screen_window_x1) x1 = screen_window_x1;
        if (y1 < screen_window_y1) y1 = screen_window_y1;
        if (x2 > screen_window_x2) x2 = screen_window_x2;
        if (y2 > screen_window_y2) y2 = screen_window_y2;
    }
    if (screen_refresh_flag >= 2) Add_Square_To_Scan_List(x1, y1, x2, y2);
    palette_color_list = graphics_buffer;

    palette_color_list = graphics_buffer;

    Establish_Color_Gradient(color_count, inverse_flag);

    width = x2 - x1 + 1;
    height = y2 - y1 + 1;

    line_add = screen_pixel_width * 2 - (short)width;

    for (i = 0; i < 256; i++)
        palette_color_list[i + 256] = color_array1[palette_color_list[i]];
    Gray_Scale_Fill_Pixels(&current_video_page[y1 * screen_pixel_width + x1], &palette_color_list[256], line_add, width, height / 2);


    for (i = 0; i < 256; i++)
        palette_color_list[i + 256] = color_array2[palette_color_list[i]];
    Gray_Scale_Fill_Pixels(&current_video_page[(y1 + 1) * screen_pixel_width + x1], &palette_color_list[256], line_add, width, height / 2 + (height & 1));

}











void Dot(short x, short y, short color)
{
    if (clipping_flag == 1) {

        if (x < screen_window_x1) return;
        if (y < screen_window_y1) return;
        if (x > screen_window_x2) return;
        if (y > screen_window_y2) return;
    }
    if (screen_refresh_flag >= 2) Add_Dot_To_Scan_List(x, y);

    current_video_page[x + y * screen_pixel_width] = color;
}





void Box(short x, short y, short width, short height, short thickness, short color)
{
    int i;

    for (i = 0; i < thickness; i++) {

        Line(x + i, y + i, x + width - 1 - i, y + i, color);
        Line(x + i, y + i, x + i, y + height - 1 - i, color);

        Line(x + width - 1 - i, y + i, x + width - 1 - i, y + height - 1 - i, color);
        Line(x + i, y + height - 1 - i, x + width - 1 - i, y + height - 1 - i, color);
    }
}

void Darken_Fill(short x1, short y1, short x2, short y2)
{
    Tint_Fill(x1, y1, x2, y2, 0);
}





void Tint_Fill(short x1, short y1, short x2, short y2, short color)
{
    int y, pos, line_add, center_columns, start_x, end_x, x;
    unsigned int long_color, start_mask, end_mask, start_color, end_color, column_mask, value;
    unsigned int *long_current_video_page;
    int start_width, center_width, end_width, line_start, column_height;

    long_current_video_page = current_video_page;

    if (x1 > x2) Swap_Short(&x1, &x2);
    if (y1 > y2) Swap_Short(&y1, &y2);

    if (clipping_flag == 1) {

        if (x1 < screen_window_x1) x1 = screen_window_x1;
        if (y1 < screen_window_y1) y1 = screen_window_y1;
        if (x2 > screen_window_x2) x2 = screen_window_x2;
        if (y2 > screen_window_y2) y2 = screen_window_y2;
    }

    if (screen_refresh_flag >= 2) Add_Square_To_Scan_List(x1, y1, x2, y2);

    long_color = color;
    long_color += long_color << 8;
    long_color += long_color << 16;

    start_x = x1 / 4;
    end_x = x2 / 4;

    if (start_x != end_x) {

        center_columns = end_x - start_x - 1;

        start_width = 4 - (x1 & 3);
        center_width = end_x - start_x - 1;
        end_width = x2 & 3;

        line_start = y1 * screen_pixel_width;
        column_height = y2 - y1 + 1;

        if (start_width != 4) {

            Tint_Fill_Column(glass_remap_colors, &current_video_page[x1 + line_start], start_width, column_height);
            Tint_Fill_Region(glass_remap_colors, &current_video_page[start_x * 4 + line_start + 4], center_width, column_height);

        } else {

            if (center_width != 0)
                Tint_Fill_Region(glass_remap_colors, &current_video_page[start_x * 4 + line_start], center_width + 1, column_height, glass_remap_colors);
        }
        if (end_width != 0)
            Tint_Fill_Column(glass_remap_colors, &current_video_page[end_x * 4 + line_start], end_width, column_height, glass_remap_colors);


    } else {

        pos = y1 * screen_pixel_width + x1;

        Tint_Fill_Column(glass_remap_colors[color], &current_video_page[pos], x2 - x1 + 1, y2 - y1 + 1);
    }
}







void Gradient_Fill(int x1, int y1, int x2, int y2, int fill_type, char *color_array, int color_count, int ripple_count, int seed)
{

    switch (fill_type) {

        case 0: break;

        case 1: Fill(x1, y1, x2, y2, color_array[0]);
                break;

        case 3: Tint_Fill(x1, y1, x2, y2, 0);
                break;

        case 15: Tint_Fill(x1, y1, x2, y2, color_array[0]);
                break;


































        case 16: Gray_Scale_Fill(x1, y1, x2, y2, color_array, color_count, 0);
    }




}
