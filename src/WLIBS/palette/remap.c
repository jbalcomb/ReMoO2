#include <stdio.h>
#include "l:\simtex\wsimtex.h"
#include "..\mouse.h"
#include "..\video.h"
#include "..\ani_head.h"

/* F:\WLIBS\palette\remap.c - glass (tint) remap tables and picture palette remapping (MoO2 1.31): palette_reds is
   the palette sorted by red, palette_list[r] its first entry with red r, and Find_Closest_Color searches a
   widening RGB box. Names Simtex's (debug info); layout ours. */

struct s_glass_colors { char percent_tint; char red; char green; char blue; };
extern struct s_glass_colors glass_colors[16];
extern unsigned char glass_remap_colors[16][256];
extern unsigned char palette_reds[256];
extern unsigned char *palette_list[65];

unsigned char picture_remap_color_list[256];

short Find_Closest_Color(char red, char green, char blue);




void Update_Glass_Remap_Colors(void)
{
    int i, j, tint_red, tint_green, tint_blue, red, green, blue;

    glass_colors[0].percent_tint = 50;
    glass_colors[0].red = 0;
    glass_colors[0].green = 0;
    glass_colors[0].blue = 0;

    Sort_Palette_List();

    for (i = 0; i < 256; i++) {



        for (j = 0; j < 16; j++) {

            if (glass_colors[j].percent_tint != 0 && glass_colors[j].percent_tint != 100) {


                tint_red = glass_colors[j].red * glass_colors[j].percent_tint;
                tint_green = glass_colors[j].green * glass_colors[j].percent_tint;
                tint_blue = glass_colors[j].blue * glass_colors[j].percent_tint;
                red = current_palette[i][1] * (100 - glass_colors[j].percent_tint);
                green = current_palette[i][2] * (100 - glass_colors[j].percent_tint);
                blue = current_palette[i][3] * (100 - glass_colors[j].percent_tint);

                red = (red + tint_red) / 100;
                green = (green + tint_green) / 100;
                blue = (blue + tint_blue) / 100;

                glass_remap_colors[j][i] = Find_Closest_Color(red, green, blue);

            } else {

                if (glass_colors[j].percent_tint == 0)

                    glass_remap_colors[j][i] = i;

                if (glass_colors[j].percent_tint == 100)

                    glass_remap_colors[j][i] = Find_Closest_Color(glass_colors[j].red, glass_colors[j].green, glass_colors[j].blue);
            }

        }

    }
}







void Update_Glass_Remap_Color_Range(short start_color, short end_color)
{
    int i, j, tint_red, tint_green, tint_blue, red, green, blue;

    Sort_Palette_List();

    if (end_color > 15) end_color = 15;

    for (i = 0; i < 256; i++) {

        if (current_palette[i][0] != 0) {

            for (j = start_color; j <= end_color; j++) {

                if (glass_colors[j].percent_tint != 0) {

                    if (glass_colors[j].percent_tint != 100) {

                        tint_red = glass_colors[j].red * glass_colors[j].percent_tint;
                        tint_green = glass_colors[j].green * glass_colors[j].percent_tint;
                        tint_blue = glass_colors[j].blue * glass_colors[j].percent_tint;
                        red = current_palette[i][1] * (100 - glass_colors[j].percent_tint);
                        green = current_palette[i][2] * (100 - glass_colors[j].percent_tint);
                        blue = current_palette[i][3] * (100 - glass_colors[j].percent_tint);

                        red = (red + tint_red) / 100;
                        green = (green + tint_green) / 100;
                        blue = (blue + tint_blue) / 100;

                        glass_remap_colors[j][i] = Find_Closest_Color(red, green, blue);

                    } else {

                        glass_remap_colors[j][i] = Find_Closest_Color(glass_colors[j].red, glass_colors[j].green, glass_colors[j].blue);
                    }

                } else {

                    glass_remap_colors[j][i] = i;
                }

            }
        }
    }
}








void Sort_Palette_List()
{
    int i, j, count, index;
    char found;

    count = 0;
    while (count != 255) {

        found = 0;
        index = count;
        for (i = 0; i < count && found != 1; i++) {

            if (current_palette[palette_reds[i]][1] > current_palette[count][1]) {

                index = i;
                found = 1;
            }
        }
        if (index != count) {

            for (i = count; i >= index; i--) {

                palette_reds[i + 1] = palette_reds[i];
            }
            palette_reds[index] = count;
            ++count;

        } else {

            palette_reds[index] = count;
            ++count;
        }
    }

    palette_list[0] = palette_reds;

    for (i = 1; i < 64; i++) {

        found = 0;
        for (j = 0; j < 256 && found != 1; j++) {

            if (current_palette[palette_reds[j]][1] == i) {

                found = 1;
                palette_list[i] = &palette_reds[j];
            }
        }
        if (found == 0)

            palette_list[i] = palette_list[i - 1];


    }

    palette_list[64] = &palette_reds[255];
}



short Find_Closest_Color(char red, char green, char blue)
{
    int i, pos, closest_value;
    int dd_red, dd_green, dd_blue;
    int value, count;
    int min_red, max_red, min_green, max_green, min_blue, max_blue;
    int closest_distance, distance;
    unsigned short hits[255];
    short hit_count, total_hits;
    int closest_color;
    char found_color;


    min_red = red;
    max_red = red;
    min_green = green;
    max_green = green;
    min_blue = blue;
    max_blue = blue;
    count = 0;

    found_color = 0;

    while (found_color == 0) {

        if (min_red > 10)
            min_red -= 10;
        else
            min_red = 0;
        if (max_red < 53)
            max_red += 10;
        else
            max_red = 64;

        if (min_green > 10)
            min_green -= 10;
        else
            min_green = 0;
        if (max_green < 53)
            max_green += 10;
        else
            max_green = 63;
        if (min_blue > 10)
            min_blue -= 10;
        else
            min_blue = 0;
        if (max_blue < 53)
            max_blue += 10;
        else
            max_blue = 63;

        closest_distance = 13000;
        closest_color = -1;
        hit_count = 0;

        hit_count = palette_list[max_red] - palette_list[min_red];












        for (i = 0; i < hit_count; i++) {

            if (current_palette[palette_list[min_red][i]][2] >= min_green && current_palette[palette_list[min_red][i]][2] <= max_green) {
                if (current_palette[palette_list[min_red][i]][3] >= min_blue && current_palette[palette_list[min_red][i]][3] <= max_blue) {

                    dd_red = current_palette[palette_list[min_red][i]][1] - red;
                    dd_green = current_palette[palette_list[min_red][i]][2] - green;
                    dd_blue = current_palette[palette_list[min_red][i]][3] - blue;

                    distance = dd_red * dd_red + dd_green * dd_green + dd_blue * dd_blue;

                    if (distance < closest_distance && palette_list[min_red][i] != 0) {

                        closest_distance = distance;
                        closest_color = palette_list[min_red][i];
                    }
                } }
        }
        ++count;
        if (closest_color != -1)

            return(closest_color);

        if (count >= 25)

            return(0);

    }
    return(0);
}
void Get_Palette_Animation_Color(char *picture, int color_index, char *red, char *green, char *blue)
{
    int start_color;
    int index;
    char *new_palette;
    animation_header = (struct s_animation_header *) picture;

    if ((animation_header->mask & 0x10) == 0)
        Exit_With_Message("Get_Picture_Color  Picture Must Have Palette");

    palette_header = (struct s_palette_header *)((char *)animation_header + 16 + animation_header->total_frames * 4);


    start_color = palette_header->start;
    new_palette = (char *) palette_header->palette_data;

    if (color_index >= palette_header->start && color_index < palette_header->start + palette_header->count) {

        index = color_index - start_color;
        index <<= 2;

        *red = new_palette[index + 1];
        *green = new_palette[index + 2];
        *blue = new_palette[index + 3];

    } else {

        Exit_With_Message("Error: GetColor color_index is out of range");
    }
}

void Calculate_Picture_Remap_Colors(char *picture)
{
    animation_header = (struct s_animation_header *) picture;

    if ((animation_header->mask & 0x10) == 0)
        Exit_With_Message("Remapped Picture Must Have Palette");

    palette_header = (struct s_palette_header *)((char *)animation_header + 16 + animation_header->total_frames * 4);


    Create_Picture_Remap_Palette((char *) palette_header->palette_data, picture_remap_color_list);
}

void Create_Picture_Remap_Palette(char *new_palette, char *remaped_palette_colors)
{
    char green, blue, red;
    int i;
    int color, index;
    Sort_Palette_List();

    for (i = 0; i < 256; i++) remaped_palette_colors[i] = i;

    for (i = 0; i < palette_header->count; i++) {

        index = i * 4;
        red = new_palette[index + 1];
        green = new_palette[index + 2];
        blue = new_palette[index + 3];

        color = Find_Closest_Color(red, green, blue);
        remaped_palette_colors[palette_header->start + i] = color;
    }
}

char Get_Remap_Palette_Color(char color_num)
{
    return(picture_remap_color_list[color_num]);
}
void Get_Palette_RGB(char palette_num, char *red, char *green, char *blue)
{
    *red = current_palette[palette_num][1];
    *green = current_palette[palette_num][2];
    *blue = current_palette[palette_num][3];
}
