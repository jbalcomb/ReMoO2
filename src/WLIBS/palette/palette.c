#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>
#include <malloc.h>
#include <conio.h>
#include <math.h>
#include <io.h>
#include <sys\stat.h>
#include <sys\types.h>
#include "..\fonts\fonts.h"
#include "..\mouse.h"
#include "..\wsimtex.h"
#include "..\video.h"

/* F:\WLIBS\palette\palette.c - palette changes, gradients, colour cycling, glass remap blocks, RGB <-> HLS
   (MoO2 1.31). Names Simtex's (debug info); layout ours. */

struct s_glass_colors { char percent_tint; char red; char green; char blue; };
extern struct s_glass_colors glass_colors[16];
extern unsigned char glass_remap_colors[16][256];
void Store_Single_Palette_Color(short color_num, char red, char green, char blue);

void Set_Palette_Colors(short start_color, short color_count, char *color_array);
void Set_Palette_Gradient(int start_color, int color_count, int red_1, int green_1, int blue_1, int red_2, int green_2, int blue_2);
void Set_Glass_Remap_Color(short remap_color, short red, short green, short blue, short intensity);
void Cycle_Palette_Color(short color_num, short red_min, short green_min, short blue_min, short red_max, short green_max, short blue_max, short step_value);
void Update_Cycle(short *color_min, short *color_max);
char Value(int n1, int n2, int hue);

unsigned char saved_palette[1024];
int cycle_color_value;
int cycle_direction_flag = -1;
int cycle_step_value;
unsigned int vsync_speed_flag;
void Set_Palette_Colors(short start_color, short color_count, char *color_array)
{
    short i, color_pos;

    color_pos = 0;
    for (i = start_color; i < color_count + start_color; i++) {

        current_palette[i][0] = 1;
        current_palette[i][1] = color_array[color_pos];
        ++color_pos;
        current_palette[i][2] = color_array[color_pos];
        ++color_pos;
        current_palette[i][3] = color_array[color_pos];
        ++color_pos;
    }
}





void Set_Palette_Changes(short start_color, short end_color)
{
    int i;

    for (i = start_color; i <= end_color; i++)
        current_palette[i][0] = 1;
}





void Clear_Palette_Changes(short start_color, short end_color)
{
    int i;

    for (i = start_color; i <= end_color; i++)
        current_palette[i][0] = 0;
}







void Save_Palette()
{
    Copy_Structure_Aligned(saved_palette, current_palette, 1024);
}






void Restore_Palette()
{
    int i;
    Copy_Structure_Aligned(current_palette, saved_palette, 1024);
    Set_Palette_Changes(0, 255);
}







void Set_Palette_Gradient(int start_color, int color_count, int red_1, int green_1, int blue_1, int red_2, int green_2, int blue_2)
{
    int data_segment, i, red, green, blue, pos;


    for (i = 0; i < color_count; i++) {

        red = red_1 + ((red_2 - red_1) * i) / (color_count - 1);
        green = green_1 + ((green_2 - green_1) * i) / (color_count - 1);
        blue = blue_1 + ((blue_2 - blue_1) * i) / (color_count - 1);

        current_palette[i + start_color][0] = 1;
        current_palette[i + start_color][1] = red;
        current_palette[i + start_color][2] = green;
        current_palette[i + start_color][3] = blue;
    }
}







void Set_Glass_Remap_Color(short remap_color, short red, short green, short blue, short intensity)
{

    glass_colors[remap_color].percent_tint = intensity;
    glass_colors[remap_color].red = red;
    glass_colors[remap_color].blue = blue;
    glass_colors[remap_color].green = green;
}













void Reset_Cycle_Palette_Color() { cycle_direction_flag = -1; }





void Cycle_Palette_Color(short color_num, short red_min, short green_min, short blue_min, short red_max, short green_max, short blue_max, short step_value)
{
    int delta_red, delta_green, delta_blue;
    int primary_color;
    int store_red, store_blue, store_green;


    delta_red = red_max - red_min;
    delta_green = green_max - green_min;
    delta_blue = blue_max - blue_min;
    if (delta_red < 0) delta_red = -delta_red;
    if (delta_green < 0) delta_green = -delta_green;
    if (delta_blue < 0) delta_blue = -delta_blue;

    cycle_step_value = step_value;

    primary_color = 2;

    if (delta_red >= delta_green && delta_red >= delta_blue) primary_color = 0;
    else
    if (delta_green >= delta_red && delta_green >= delta_blue) primary_color = 1;

    if (cycle_direction_flag == -1) {

        cycle_direction_flag = 0;
        switch (primary_color) {

            case 0: cycle_color_value = red_min; break;
            case 1: cycle_color_value = green_min; break;
            case 2: cycle_color_value = blue_min;
        }
    }

    switch (primary_color) {
        case 0:
            store_red = cycle_color_value;
            store_green = ((green_max - green_min) * (cycle_color_value - red_min)) / (red_max - red_min) + green_min;

            store_blue = ((blue_max - blue_min) * (cycle_color_value - red_min)) / (red_max - red_min) + blue_min;

            break;
        case 1:     store_green = cycle_color_value;
            store_red = ((red_max - red_min) * (cycle_color_value - green_min)) / (green_max - green_min) + red_min;

            store_blue = ((blue_max - blue_min) * (cycle_color_value - green_min)) / (green_max - green_min) + blue_min;

            break;
        case 2:     store_blue = cycle_color_value;
            store_green = ((green_max - green_min) * (cycle_color_value - blue_min)) / (blue_max - blue_min) + green_min;

            store_red = ((red_max - red_min) * (cycle_color_value - blue_min)) / (blue_max - blue_min) + red_min;
    }



    switch (primary_color) {

        case 0: Update_Cycle(&red_min, &red_max); break;
        case 1: Update_Cycle(&green_min, &green_max); break;
        case 2: Update_Cycle(&blue_min, &blue_max);
    }

    Store_Single_Palette_Color(color_num, store_red, store_green, store_blue);
    current_palette[color_num][1] = store_red;
    current_palette[color_num][2] = store_green;
    current_palette[color_num][3] = store_blue;
}

void Update_Cycle(short *color_min, short *color_max)
{
    if (cycle_direction_flag == 0) {

        if (*color_max > *color_min) {

            cycle_color_value += cycle_step_value;
            if (*color_max < cycle_color_value) {

                cycle_color_value = *color_max - 1;
                cycle_direction_flag = 1;
            }

        } else {

            cycle_color_value -= cycle_step_value;
            if (*color_min > cycle_color_value) {

                cycle_color_value = *color_min + 1;
                cycle_direction_flag = 1;
            }
        }

    } else {

        if (*color_max > *color_min) {

            cycle_color_value -= cycle_step_value;
            if (*color_min > cycle_color_value) {

                cycle_color_value = *color_min + 1;
                cycle_direction_flag = 0;
            }

        } else {

            cycle_color_value += cycle_step_value;
            if (*color_max < cycle_color_value) {

                cycle_color_value = *color_max - 1;
                cycle_direction_flag = 0;
            }
        }
    }
}



void Refresh_Palette(void)
{
    int i, pal_num, start_color, color_count, pal_pos, already_stored_count, pass;


    pal_num = 0;
    already_stored_count = 0;

    while (pal_num < 256) {

        while (current_palette[pal_num][0] == 0 && pal_num < 256) ++pal_num;

        if (pal_num < 256) {

            start_color = pal_num;
            color_count = 1;
            pal_pos = start_color + 1;

            while (current_palette[pal_pos][0] != 0 && pal_pos < 256) {

                ++color_count;
                ++pal_pos;
            }

            if (already_stored_count + color_count >= 128)

                color_count = 128 - already_stored_count;


            Wait_For_Vsync();
            Store_Palette_Block(current_palette[start_color], start_color, color_count);

            pal_num += color_count;
        }
    }

    Clear_Palette_Changes(0, 255);
}



char *Allocate_Glass_Remap_Next_Block(char *block)
{
    return(Allocate_Next_Block(block, 0x1040));
}

void Save_Glass_Remap_Block(char *block)
{
    Copy_Structure(block, glass_remap_colors, 0x1000);
    Copy_Structure(block + 0x1000, glass_colors, 0x40);

}

void Restore_Glass_Remap_Block(char *block)
{
    Copy_Structure(glass_remap_colors, block, 0x1000);
    Copy_Structure(glass_colors, block + 0x1000, 0x40);
}

































































































































































void RGB_To_HLS(char red, char green, char blue, int *hue, int *lum, int *sat)
{
    int max_value, min_value, delta;
    int fred, fgreen, fblue;

    fred = (red * 1000) / 63;
    fgreen = (green * 1000) / 63;
    fblue = (blue * 1000) / 63;

    max_value = (fred < fgreen) ? fgreen : fred;
    max_value = (fblue < max_value) ? max_value : fblue;

    min_value = (fred > fgreen) ? fgreen : fred;
    min_value = (fblue > min_value) ? min_value : fblue;


    *lum = (max_value + min_value) / 2;

    if (max_value == min_value) {

        *sat = 0;
        *hue = -1;
        return;
    }


    if (*lum <= 500)

        *sat = ((max_value - min_value) * 1000) / (max_value + min_value);

    else

        *sat = ((max_value - min_value) * 1000) / (2000 - max_value - min_value);




    delta = max_value - min_value;

    if (fred == max_value)

        *hue = ((fgreen - fblue) * 1000) / delta;

    else if (fgreen == max_value)

        *hue = 2000 + ((fblue - fred) * 1000) / delta;

    else if (fblue == max_value)

        *hue = 4000 + ((fred - fgreen) * 1000) / delta;


    *hue = *hue * 60;

    if (*hue < 0)

        *hue += 360;

    *hue = *hue / 1000;
}



void HLS_To_RGB(int hue, int lum, int sat, char *red, char *green, char *blue)
{
    int m2, m1;


    if (lum <= 500)

        m2 = (lum * (1000 + sat)) / 1000;

    else

        m2 = lum + sat - (lum * sat) / 1000;

    m1 = 2 * lum - m2;

    if (sat == 0) {

        if (hue == -1) {

            *red = *green = *blue = (lum * 63) / 1000;

        } else {

            *red = *green = *blue = 0;
            return;
        }

    } else {

        *red = Value(m1, m2, hue + 120);
        *green = Value(m1, m2, hue);
        *blue = Value(m1, m2, hue - 120);
    }


}
char Value(int n1, int n2, int hue)
{
    char return_value;
    int x, y;
    if (hue > 360)

        hue -= 360;

    else if (hue < 0)

        hue += 360;


    if (hue < 60) {

        x = (hue * 1000) / 60;
        x = x * (n2 - n1);
        x = x / 1000;
        x += n1;

        return_value = (x * 63) / 1000;

    } else if (hue < 180) {

        return_value = (n2 * 63) / 1000;

    } else if (hue < 240) {

        x = ((240 - hue) * 1000) / 60;
        x = x * (n2 - n1);
        x = x / 1000;
        x += n1;

        return_value = (x * 63) / 1000;

    } else {

        return_value = (n1 * 63) / 1000;
    }


    return(return_value);
}
