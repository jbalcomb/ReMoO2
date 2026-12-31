#include <stdio.h>
#include "..\wsimtex.h"
/* F:\WLIBS\graphics\bolt.c - lightning / laser bolts: anti-aliased head, side + centre colour lines (Plasma_Line),
   wide bolts with 4 side lines per direction (MoO2 1.31). Names Simtex's (debug info); layout ours. */

struct s_wide_bolts {
    short side_1_x, side_1_y, side_2_x, side_2_y, side_3_x, side_3_y, side_4_x, side_4_y;
    short edge_1_x, edge_1_y, edge_2_x, edge_2_y;
};

struct s_wide_bolts head_wide_bolts[16] = { { 0, -1, 0, 1, -1, -1, -1, 1, -1, -2, -1, 2 }, { -1, -1, 0, 1, -1, 0, -1, 1, -2, -1, -1, 2 }, { -1, 0, 1, 0, -1, 0, 0, 1, 1, 1, -1, -1 }, { -1, 0, 1, 1, -1, 1, 0, 1, -2, 1, 1, 2 }, { -1, 0, 0, 1, -1, 1, 1, 1, -2, 1, 2, 1 }, { 1, 0, -1, 1, 1, 1, 0, 1, 2, 1, -1, 2 }, { 1, 0, -1, 0, 1, 0, 0, 1, -1, 1, 1, -1 }, { 1, -1, 0, 1, 1, 0, 1, 1, 2, -1, 1, 2 }, { 0, -1, 0, 1, 1, -1, 1, 1, 1, -2, 1, 2 }, { 1, 1, 0, -1, 1, 0, 1, -1, 2, 1, 1, -2 }, { 1, 0, -1, 0, 1, 0, 0, -1, -1, -1, 1, 1 }, { 1, 0, -1, -1, 1, -1, 0, -1, 2, -1, -1, -2 }, { 1, 0, -1, -1, -1, -1, 1, -1, 2, -1, -1, -2 }, { -1, 0, 1, -1, -1, -1, 0, -1, -2, -1, 1, -2 }, { -1, 0, 1, 0, -1, 0, 0, -1, 1, -1, -1, 1 }, { -1, 1, 0, -1, -1, 0, -1, -1, -2, 1, -1, -2 } };
struct s_wide_bolts tail_wide_bolts[16] = { { 0, 1, 0, -1, 1, -1, 1, 1, 1, 2, 1, -2 }, { 0, -1, 1, 1, 1, 0, 1, -1, 1, -2, 2, 1 }, { -1, 0, 1, 0, 1, 0, 0, -1, 1, 1, -1, -1 }, { -1, -1, 1, 0, 1, -1, 0, -1, -1, -2, 2, -1 }, { -1, -1, 1, 0, -1, -1, 1, -1, -1, -2, 2, -1 }, { 1, -1, -1, 0, -1, -1, 0, -1, 1, -2, -2, -1 }, { 1, 0, -1, 0, -1, 0, 0, -1, -1, 1, 1, -1 }, { 0, -1, -1, 1, -1, 0, -1, -1, -1, -2, -2, 1 }, { 0, 1, 0, -1, -1, -1, -1, 1, -1, 2, -1, -2 }, { 0, 1, -1, -1, -1, 0, -1, 1, -1, 2, -2, -1 }, { 1, 0, -1, 0, -1, 0, 0, 1, -1, -1, 1, 1 }, { 1, 1, -1, 0, -1, 1, 0, 1, 1, 2, -2, 1 }, { 0, 1, -1, 0, -1, 1, 1, 1, 2, 1, -2, 1 }, { -1, 1, 1, 0, 1, 1, 0, 1, -1, 2, 2, 1 }, { -1, 0, 1, 0, 1, 0, 0, 1, 1, -1, -1, 1 }, { 0, 1, 1, -1, 1, 0, 1, 1, 1, 2, 2, -1 } };

extern unsigned char graphics_buffer[];
void Dot(short x, short y, short color);










void Bolt_Line(short x1, short y1, short x2, short y2, short start_color, short color_count, short random_color_change_chance, short max_random_color_change, short rotation, short anti_alias_head_flag, short triangular_shape_flag, short glowing_head_flag, short fading_intensity_flag, short laser_inter_locking_flag, short no_line_anti_alias_flag, short BOLT_CENTER_MAX_INTENSITY, short BOLT_CENTER_MIN_INTENSITY, short BOLT_SIDE_MAX_INTENSITY, short BOLT_SIDE_MIN_INTENSITY)
{
    short side_color_count, side_color_start;
    short cardinal_color, corner_color;
    short center_color_count, center_color_start;
    short line1_x1, line2_x1, line1_y1, line2_y1, line1_x2, line2_x2, line1_y2, line2_y2;
    short delta_x_add, delta_y_add;















    if (anti_alias_head_flag == 1) {

        cardinal_color = start_color + 1;
        corner_color = start_color;

        if (glowing_head_flag == 1) {

            cardinal_color += 3;
            ++corner_color;

            if (cardinal_color > color_count) {

                cardinal_color = color_count;
            }
            if (corner_color > color_count) {

                corner_color = color_count;
            }
        }

        Dot(x2, y2, BOLT_CENTER_MAX_INTENSITY + start_color);
        Dot(x2, y2 - 1, cardinal_color);
        Dot(x2, y2 + 1, cardinal_color);
        Dot(x2 - 1, y2, cardinal_color);
        Dot(x2 + 1, y2, cardinal_color);
        Dot(x2 - 1, y2 - 1, corner_color);
        Dot(x2 - 1, y2 + 1, corner_color);
        Dot(x2 + 1, y2 - 1, corner_color);
        Dot(x2 + 1, y2 + 1, corner_color);

        if (fading_intensity_flag == 0) {

            Dot(x1, y1, BOLT_CENTER_MAX_INTENSITY + start_color);
            Dot(x1, y1 - 1, cardinal_color);
            Dot(x1, y1 + 1, cardinal_color);
            Dot(x1 - 1, y1, cardinal_color);
            Dot(x1 + 1, y1, cardinal_color);
            Dot(x1 - 1, y1 - 1, corner_color);
            Dot(x1 - 1, y1 + 1, corner_color);
            Dot(x1 + 1, y1 - 1, corner_color);
            Dot(x1 + 1, y1 + 1, corner_color);
        }
    }



    if (abs(x2 - x1) > abs(y2 - y1)) { delta_x_add = 0; delta_y_add = 1; }
    else { delta_x_add = 1; delta_y_add = 0; }












    line1_x1 = x1 - delta_x_add; line1_y1 = y1 - delta_y_add;
    line1_x2 = x2 - delta_x_add; line1_y2 = y2 - delta_y_add;
    line2_x1 = x1 + delta_x_add; line2_y1 = y1 + delta_y_add;
    line2_x2 = x2 + delta_x_add; line2_y2 = y2 + delta_y_add;

    side_color_start = start_color + BOLT_SIDE_MIN_INTENSITY; side_color_count = BOLT_SIDE_MAX_INTENSITY - BOLT_SIDE_MIN_INTENSITY;



    if (glowing_head_flag == 1) side_color_count += 3;









    if (no_line_anti_alias_flag == 0) {

        Bolt_Segment(line1_x1, line1_y1, line1_x2, line1_y2,
            side_color_start, side_color_count,
            random_color_change_chance, max_random_color_change / 2,
            start_color, start_color + color_count - 1,
            0, laser_inter_locking_flag, rotation, 0);

        Bolt_Segment(line2_x1, line2_y1, line2_x2, line2_y2,
            side_color_start, side_color_count,
            random_color_change_chance, max_random_color_change / 2,
            start_color, start_color + color_count - 1,
            0, laser_inter_locking_flag, rotation, 0);
    }



    center_color_start = start_color + BOLT_CENTER_MIN_INTENSITY;
    center_color_count = BOLT_CENTER_MAX_INTENSITY - BOLT_CENTER_MIN_INTENSITY;

    if (fading_intensity_flag == 0) {

        center_color_start = (center_color_count * 3) / 4 + center_color_start;
        center_color_count = 0;
    }

    Bolt_Segment(x1, y1, x2, y2, center_color_start, center_color_count,
        random_color_change_chance, max_random_color_change, start_color, start_color + color_count - 1,
        fading_intensity_flag, laser_inter_locking_flag, rotation, glowing_head_flag);

}


void Bolt_Segment(short x1, short y1, short x2, short y2, short start_color, short color_count, short random_color_change_chance, short max_random_color_change, short first_color, short last_color, short fading_intensity_flag, short laser_inter_locking_flag, short rotation, short head_flag)
{
    int i, length, delta_x, delta_y, delta_add, delta_sum;
    int random_add, min_random, max_random, end_color, random_range, random_sub;
    int head_color, max_color;
    unsigned long old_random_seed;




    old_random_seed = Get_Random_Seed();

    random_range = max_random_color_change * 2 + 1;
    random_sub = max_random_color_change;

    delta_x = x2 - x1;
    delta_y = y2 - y1;

    if (delta_x < 0) delta_x = -delta_x;
    if (delta_y < 0) delta_y = -delta_y;

    if (delta_x > delta_y) length = delta_x + 1;
    else length = delta_y + 1;

    delta_add = (color_count << 16) / length;
    delta_sum = 32000 / length;

    random_add = 0;

    if (y2 < y1) {

        for (i = 0; i <= length; i++) {

            graphics_buffer[length - i + 1] = (delta_sum >> 16) + start_color + random_add;
            delta_sum += delta_add;

            if (Random(100) < random_color_change_chance)
                random_add = Random(random_range) - random_sub;
            else random_add = 0;
        }
        graphics_buffer[length] = start_color;
        graphics_buffer[0] = start_color + color_count - 1;

    } else {

        for (i = 0; i <= length; i++) {

            graphics_buffer[i + 1] = (delta_sum >> 16) + start_color + random_add;
            delta_sum += delta_add;

            if (Random(100) < random_color_change_chance)
                random_add = Random(random_range) - random_sub;
            else random_add = 0;
        }
        graphics_buffer[0] = start_color;
        graphics_buffer[length] = start_color + color_count - 1;
    }

    if (laser_inter_locking_flag == 1) {

        for (i = rotation % 8; i < length + 2; i += 8)
            graphics_buffer[i] += 3;
    }


    for (i = 0; i < length + 2; i++) {

        if (graphics_buffer[i] < first_color) graphics_buffer[i] = first_color;
        if (graphics_buffer[i] > last_color) graphics_buffer[i] = last_color;
    }


    if (head_flag != 0) {

        if (y2 >= y1) {

            if (length > 5) {

                for (i = 0; i <= 5; i++)
                    graphics_buffer[length - i - 1] += 3 / head_flag;
            }

        } else {

            for (i = 0; i <= 5; i++)
                graphics_buffer[i + 1] += 3 / head_flag;
        }
    }

    max_color = start_color + color_count;
    for (i = 0; i < length + 2; i++)
        if (graphics_buffer[i] > max_color) graphics_buffer[i] = max_color;

    Plasma_Line(x1, y1, x2, y2, graphics_buffer, 0);

    Set_Random_Seed(old_random_seed);
}



















































void Wide_Bolt_Line(short x1, short y1, short x2, short y2, short start_color, short color_count, short random_color_change_chance, short max_random_color_change, short rotation, short anti_alias_head_flag, short triangular_shape_flag, short glowing_head_flag, short fading_intensity_flag, short laser_inter_locking_flag, short no_line_anti_alias_flag, short BOLT_CENTER_MAX_INTENSITY, short BOLT_CENTER_MIN_INTENSITY, short BOLT_SIDE_MAX_INTENSITY, short BOLT_SIDE_MIN_INTENSITY, short BOLT_EDGE_MAX_INTENSITY, short BOLT_EDGE_MIN_INTENSITY)
{
    short side_color_count, side_color_start;
    short cardinal_color, corner_color;
    short center_color_count, center_color_start;
    short line1_x1, line2_x1, line1_y1, line2_y1, line1_x2, line2_x2, line1_y2, line2_y2;
    short line3_x1, line3_x2, line3_y1, line3_y2, line4_x1, line4_x2, line4_y1, line4_y2;
    short delta_x_add, delta_y_add;
    short angle;

























































    angle = 360 - Get_Angle(x2 - x1, y2 - y1) + 11;

    angle = ((angle % 360) * 2) / 45;

    if (angle > 15)
        angle = 15;
    else if (angle < 0)
        angle = 0;



    if (triangular_shape_flag == 1) { line1_x1 = x1;
                                      line1_y1 = y1;
                                      line1_x2 = x2 + head_wide_bolts[angle].edge_1_x;
                                      line1_y2 = y2 + head_wide_bolts[angle].edge_1_y;
                                      line2_x1 = x1;
                                      line2_y1 = y1;
                                      line2_x2 = x2 + head_wide_bolts[angle].edge_2_x;
                                      line2_y2 = y2 + head_wide_bolts[angle].edge_2_y;
    }

    else { line1_x1 = x1 + tail_wide_bolts[angle].edge_1_x;
           line1_y1 = y1 + tail_wide_bolts[angle].edge_1_y;
           line1_x2 = x2 + head_wide_bolts[angle].edge_1_x;
           line1_y2 = y2 + head_wide_bolts[angle].edge_1_y;
           line2_x1 = x1 + tail_wide_bolts[angle].edge_2_x;
           line2_y1 = y1 + tail_wide_bolts[angle].edge_2_y;
           line2_x2 = x2 + head_wide_bolts[angle].edge_2_x;
           line2_y2 = y2 + head_wide_bolts[angle].edge_2_y;
    }
    side_color_start = start_color + BOLT_EDGE_MIN_INTENSITY; side_color_count = BOLT_EDGE_MAX_INTENSITY - BOLT_EDGE_MIN_INTENSITY;




    Bolt_Segment(line1_x1, line1_y1, line1_x2, line1_y2,
        side_color_start, side_color_count,
        random_color_change_chance, max_random_color_change / 2,
        start_color, start_color + color_count - 1,
        0, laser_inter_locking_flag, rotation, 0);

    Bolt_Segment(line2_x1, line2_y1, line2_x2, line2_y2,
        side_color_start, side_color_count,
        random_color_change_chance, max_random_color_change / 2,
        start_color, start_color + color_count - 1,
        0, laser_inter_locking_flag, rotation, 0);



    if (triangular_shape_flag == 1) { line1_x1 = x1;
                                      line1_y1 = y1;
                                      line1_x2 = x2 + head_wide_bolts[angle].side_1_x;
                                      line1_y2 = y2 + head_wide_bolts[angle].side_1_y;
                                      line2_x1 = x1;
                                      line2_y1 = y1;
                                      line2_x2 = x2 + head_wide_bolts[angle].side_2_x;
                                      line2_y2 = y2 + head_wide_bolts[angle].side_2_y;
                                      line3_x1 = x1;
                                      line3_y1 = y1;
                                      line3_x2 = x2 + head_wide_bolts[angle].side_3_x;
                                      line3_y2 = y2 + head_wide_bolts[angle].side_3_y;
                                      line4_x1 = x1;
                                      line4_y1 = y1;
                                      line4_x2 = x2 + head_wide_bolts[angle].side_4_x;
                                      line4_y2 = y2 + head_wide_bolts[angle].side_4_y;
    }

    else { line1_x1 = x1 + tail_wide_bolts[angle].side_1_x;
           line1_y1 = y1 + tail_wide_bolts[angle].side_1_y;
           line1_x2 = x2 + head_wide_bolts[angle].side_1_x;
           line1_y2 = y2 + head_wide_bolts[angle].side_1_y;
           line2_x1 = x1 + tail_wide_bolts[angle].side_2_x;
           line2_y1 = y1 + tail_wide_bolts[angle].side_2_y;
           line2_x2 = x2 + head_wide_bolts[angle].side_2_x;
           line2_y2 = y2 + head_wide_bolts[angle].side_2_y;
           line3_x1 = x1 + tail_wide_bolts[angle].side_3_x;
           line3_y1 = y1 + tail_wide_bolts[angle].side_3_y;
           line3_x2 = x2 + head_wide_bolts[angle].side_3_x;
           line3_y2 = y2 + head_wide_bolts[angle].side_3_y;
           line4_x1 = x1 + tail_wide_bolts[angle].side_4_x;
           line4_y1 = y1 + tail_wide_bolts[angle].side_4_y;
           line4_x2 = x2 + head_wide_bolts[angle].side_4_x;
           line4_y2 = y2 + head_wide_bolts[angle].side_4_y;
    }


    side_color_start = start_color + BOLT_SIDE_MIN_INTENSITY; side_color_count = BOLT_SIDE_MAX_INTENSITY - BOLT_SIDE_MIN_INTENSITY;




    Bolt_Segment(line1_x1, line1_y1, line1_x2, line1_y2,
        side_color_start, side_color_count,
        random_color_change_chance, max_random_color_change / 2,
        start_color, start_color + color_count - 1,
        0, laser_inter_locking_flag, rotation, glowing_head_flag);

    Bolt_Segment(line2_x1, line2_y1, line2_x2, line2_y2,
        side_color_start, side_color_count,
        random_color_change_chance, max_random_color_change / 2,
        start_color, start_color + color_count - 1,
        0, laser_inter_locking_flag, rotation, glowing_head_flag);


    Bolt_Segment(line3_x1, line3_y1, line3_x2, line3_y2,
        side_color_start, side_color_count,
        random_color_change_chance, max_random_color_change / 2,
        start_color, start_color + color_count - 1,
        0, laser_inter_locking_flag, rotation, glowing_head_flag);

    Bolt_Segment(line4_x1, line4_y1, line4_x2, line4_y2,
        side_color_start, side_color_count,
        random_color_change_chance, max_random_color_change / 2,
        start_color, start_color + color_count - 1,
        0, laser_inter_locking_flag, rotation, glowing_head_flag);






    center_color_start = start_color + BOLT_CENTER_MIN_INTENSITY;
    center_color_count = BOLT_CENTER_MAX_INTENSITY - BOLT_CENTER_MIN_INTENSITY;

    if (fading_intensity_flag == 0) {

        center_color_start = (center_color_count * 3) / 4 + center_color_start;
        center_color_count = 0;
    }

    Bolt_Segment(x1, y1, x2, y2, center_color_start, center_color_count,
        random_color_change_chance, max_random_color_change, start_color, start_color + color_count - 1,
        fading_intensity_flag, laser_inter_locking_flag, rotation, glowing_head_flag);


}
