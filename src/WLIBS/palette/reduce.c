#include <stdio.h>
#include "l:\simtex\wsimtex.h"
#include "..\mouse.h"
#include "..\video.h"
#include "..\ani_head.h"

/* F:\WLIBS\palette\reduce.c - median-cut palette reduction (MoO2 1.31). Names Simtex's (debug info); layout ours. */

struct s_cube {
    short lower;
    short upper;
    short level;
    unsigned char rmin, rmax, gmin, gmax, bmin, bmax;
};

unsigned char color_weight[512];
struct s_cube cube_list[256];
unsigned short HistPtr[512];
unsigned char reduced_palette_list[512][4];
unsigned short ncubes;
short reduced_palette_count;

void Split_Cube(unsigned char palette_list[][4], short split_pos, short axis, short total_color_count);
void Sort_Cube_Points(unsigned char palette_list[][4], short *points, short count, short axis);
short Find_Longest_Axis(short split_pos);
void Initial_Cube(unsigned char palette_list[][4], short total_color_count);
short Find_Next_Lowest_Cube_Level(void);
void Shrink_Cube(struct s_cube *cube, unsigned char palette_list[][4]);
























void Reduce_Palette(unsigned char palette_list[][4], short start_color, short total_color_count, short reduced_color_count)
{
    short split_cube, i, j, axis;
    short color_error, best_color, dr, db, dg, best_error;

    if (total_color_count > 512)
        Exit_With_Message("Too many colors to reduce from (Max 512)");

    if (reduced_color_count > 256)
        Exit_With_Message("Too many colors to reduce to (Max 256)");

    Initial_Cube(palette_list, total_color_count);

    while (ncubes < reduced_color_count) {

        split_cube = Find_Next_Lowest_Cube_Level();
        if (split_cube == -1) break;

        axis = Find_Longest_Axis(split_cube);

        Sort_Cube_Points(palette_list, &HistPtr[cube_list[split_cube].lower], cube_list[split_cube].upper - cube_list[split_cube].lower + 1, axis);

        Split_Cube(palette_list, split_cube, axis, total_color_count);
    }

    for (i = 0; i < ncubes; i++) {

        palette_list[start_color + i][0] = 1;
        palette_list[start_color + i][1] = (cube_list[i].rmin + cube_list[i].rmax) / 2;
        palette_list[start_color + i][2] = (cube_list[i].gmin + cube_list[i].gmax) / 2;
        palette_list[start_color + i][3] = (cube_list[i].bmin + cube_list[i].bmax) / 2;
    }

    while (i < reduced_color_count) {

        palette_list[start_color + i][0] = 1;
        palette_list[start_color + i][1] = palette_list[start_color + i - 1][1];
        palette_list[start_color + i][2] = palette_list[start_color + i - 1][2];
        palette_list[start_color + i][3] = palette_list[start_color + i - 1][3];
        ++i;
    }
}

void Split_Cube(unsigned char palette_list[][4], short split_pos, short axis, short total_color_count)
{
    unsigned short slice_point, i, running_total;
    int total_weight;
    unsigned char temp_weight1, temp_weight2;


    switch (axis) {
        case 0:
            for (i = cube_list[split_pos].lower; i <= cube_list[split_pos].upper; i++) {

                if (i == cube_list[split_pos].lower) color_weight[i] = palette_list[HistPtr[i + 1]][1] - palette_list[HistPtr[i]][1];
                else
                    if (i == cube_list[split_pos].upper)
                        color_weight[i] = palette_list[HistPtr[i]][1] - palette_list[HistPtr[i - 1]][1];
                    else {

                        temp_weight1 = palette_list[HistPtr[i]][1] - palette_list[HistPtr[i - 1]][1];
                        temp_weight2 = palette_list[HistPtr[i + 1]][1] - palette_list[HistPtr[i]][1];
                        if (temp_weight1 >= temp_weight2) color_weight[i] = temp_weight1;
                        else color_weight[i] = temp_weight2;
                    }
                if (color_weight[i] == 0) color_weight[i] = 1;
            }
            break;
        case 1:
            for (i = cube_list[split_pos].lower; i <= cube_list[split_pos].upper; i++) {

                if (i == cube_list[split_pos].lower) color_weight[i] = palette_list[HistPtr[i + 1]][2] - palette_list[HistPtr[i]][2];
                else
                    if (i == cube_list[split_pos].upper)
                        color_weight[i] = palette_list[HistPtr[i]][2] - palette_list[HistPtr[i - 1]][2];
                    else {

                        temp_weight1 = palette_list[HistPtr[i]][2] - palette_list[HistPtr[i - 1]][2];
                        temp_weight2 = palette_list[HistPtr[i + 1]][2] - palette_list[HistPtr[i]][2];
                        if (temp_weight1 >= temp_weight2) color_weight[i] = temp_weight1;
                        else color_weight[i] = temp_weight2;
                    }
                if (color_weight[i] == 0) color_weight[i] = 1;
            }
            break;
        case 2:
            for (i = cube_list[split_pos].lower; i <= cube_list[split_pos].upper; i++) {

                if (i == cube_list[split_pos].lower) color_weight[i] = palette_list[HistPtr[i + 1]][3] - palette_list[HistPtr[i]][3];
                else
                    if (i == cube_list[split_pos].upper)
                        color_weight[i] = palette_list[HistPtr[i]][3] - palette_list[HistPtr[i - 1]][3];
                    else {

                        temp_weight1 = palette_list[HistPtr[i]][3] - palette_list[HistPtr[i - 1]][3];
                        temp_weight2 = palette_list[HistPtr[i + 1]][3] - palette_list[HistPtr[i]][3];
                        if (temp_weight1 >= temp_weight2) color_weight[i] = temp_weight1;
                        else color_weight[i] = temp_weight2;
                    }
                if (color_weight[i] == 0) color_weight[i] = 1;
            }
    }


    total_weight = 0;
    for (i = cube_list[split_pos].lower; i <= cube_list[split_pos].upper; i++)
        total_weight += (unsigned short)color_weight[i];

    total_weight /= 2;

    slice_point = cube_list[split_pos].lower;
    total_weight -= color_weight[slice_point];

    while (total_weight > 0 && slice_point < cube_list[split_pos].upper) {

        ++slice_point;
        total_weight -= color_weight[slice_point];

    }

    cube_list[ncubes].lower = slice_point + 1;
    cube_list[ncubes].upper = cube_list[split_pos].upper;
    cube_list[ncubes].level = cube_list[split_pos].level + 1;

    cube_list[split_pos].upper = slice_point;
    ++cube_list[split_pos].level;

    Shrink_Cube(&cube_list[split_pos], palette_list);
    Shrink_Cube(&cube_list[ncubes], palette_list);

    ++ncubes;
}

void Sort_Cube_Points(unsigned char palette_list[][4], short *points, short count, short axis)
{
    short i, j, changed_flag;

    switch (axis) {
        case 0:
            changed_flag = 1;
            for (i = 0; i < count && changed_flag == 1; i++) {

                changed_flag = 0;
                for (j = 0; j < count - 1; j++) {

                    if (palette_list[points[j]][1] > palette_list[points[j + 1]][1]) {

                        Swap_Short(&points[j], &points[j + 1]);
                        changed_flag = 1;
                    }
                }
            }
            break;
        case 1:
            changed_flag = 1;
            for (i = 0; i < count && changed_flag == 1; i++) {

                changed_flag = 0;
                for (j = 0; j < count - 1; j++) {

                    if (palette_list[points[j]][2] > palette_list[points[j + 1]][2]) {

                        Swap_Short(&points[j], &points[j + 1]);
                        changed_flag = 1;
                    }
                }
            }
            break;
        case 2:
            changed_flag = 1;
            for (i = 0; i < count && changed_flag == 1; i++) {

                changed_flag = 0;
                for (j = 0; j < count - 1; j++) {

                    if (palette_list[points[j]][3] > palette_list[points[j + 1]][3]) {

                        Swap_Short(&points[j], &points[j + 1]);
                        changed_flag = 1;
                    }
                }
            }
    }



}


short Find_Longest_Axis(short split_pos)
{
    unsigned char lr, lg, lb;

    lr = cube_list[split_pos].rmax - cube_list[split_pos].rmin;
    lb = cube_list[split_pos].bmax - cube_list[split_pos].bmin;
    lg = cube_list[split_pos].gmax - cube_list[split_pos].gmin;

    if ((lr >= lg) && (lr >= lb)) return(0);
    if ((lg >= lr) && (lg >= lb)) return(1);

    return(2);
}



void Initial_Cube(unsigned char palette_list[][4], short total_color_count)
{
    short i;

    for (i = 0; i < total_color_count; i++) HistPtr[i] = i;

    cube_list[0].lower = 0;
    cube_list[0].upper = total_color_count - 1;
    cube_list[0].level = 0;

    Shrink_Cube(&cube_list[0], palette_list);
    ncubes = 1;

}

short Find_Next_Lowest_Cube_Level(void)
{
    short level, i, next_split, largest_cube;
    unsigned char lr, lg, lb;

    level = 30000; next_split = -1; largest_cube = 0;

    for (i = 0; i < ncubes; i++) {
        if (cube_list[i].lower != cube_list[i].upper)
            if (cube_list[i].level < level) {


            lr = cube_list[i].rmax - cube_list[i].rmin;
            lb = cube_list[i].bmax - cube_list[i].bmin;
            lg = cube_list[i].gmax - cube_list[i].gmin;

            if (lr > largest_cube) {

                largest_cube = lr;
                next_split = i;
            }
            if (lg > largest_cube) {

                largest_cube = lg;
                next_split = i;
            }
            if (lb > largest_cube) {

                largest_cube = lb;
                next_split = i;
            }
        }   }

    return(next_split);

}

void Shrink_Cube(struct s_cube *cube, unsigned char palette_list[][4])
{
    unsigned char r, g, b;
    short i, color_num;

    cube->rmin = 255; cube->rmax = 0;
    cube->gmin = 255; cube->gmax = 0;
    cube->bmin = 255; cube->bmax = 0;

    for (i = cube->lower; i <= cube->upper; i++) {

        color_num = HistPtr[i];

        r = palette_list[color_num][1];
        if (r < cube->rmin) cube->rmin = r;
        if (r > cube->rmax) cube->rmax = r;

        g = palette_list[color_num][2];
        if (g < cube->gmin) cube->gmin = g;
        if (g > cube->gmax) cube->gmax = g;

        b = palette_list[color_num][3];
        if (b < cube->bmin) cube->bmin = b;
        if (b > cube->bmax) cube->bmax = b;
    }
}




void Clear_Reduced_Palette_Groups()
{
    reduced_palette_count = 0;
}

void Add_Reduced_Palette_Group(char *picture)
{
    short index, i;
    char *palette_data;

    animation_header = (struct s_animation_header *)picture;

    if ((animation_header->mask & 0x10) == 0)
        Exit_With_Message("Palette Reduction Pictures Must Have Palette");

    palette_header = (struct s_palette_header *)((char *)animation_header + 16 + animation_header->total_frames * 4);


    palette_data = (char *)palette_header->palette_data;

    for (i = 0; i < palette_header->count; i++) {

        index = i * 4;
        reduced_palette_list[reduced_palette_count][1] = palette_data[index + 1];
        reduced_palette_list[reduced_palette_count][2] = palette_data[index + 2];
        reduced_palette_list[reduced_palette_count][3] = palette_data[index + 3];
        ++reduced_palette_count;

        if (reduced_palette_count >= 512)
            Exit_With_Message("Too many colors to reduce from (Max 512)");
    }
}

void Compress_Reduced_Palette_Groups(short start_color, short color_count)
{
    short i;

    if (reduced_palette_count > color_count)
        Reduce_Palette(reduced_palette_list, 0, reduced_palette_count, color_count);

    for (i = 0; i < color_count; i++) {

        current_palette[i + start_color][0] = 1;
        current_palette[i + start_color][1] = reduced_palette_list[i][1];
        current_palette[i + start_color][2] = reduced_palette_list[i][2];
        current_palette[i + start_color][3] = reduced_palette_list[i][3];
    }
}
