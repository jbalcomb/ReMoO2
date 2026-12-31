#include "..\wsimtex.h"
#include "..\video.h"

/* F:\WLIBS\graphics\line.c - lines by Michael Abrash's run-length slice algorithm ("Zen of Graphics
   Programming" / Black Book, ch. 36-37: Line, DrawHorizontalRun, DrawVerticalRun) in four colourings - plain,
   a colour array cycled by `rotation`, anti-aliased edges and plasma - plus clipping to the screen window and
   the plasma box. Lines drawn while screen_refresh_flag >= 2 also go to the refresh scan list.
   Names Simtex's (debug info); layout ours. */

extern short screen_window_x1, screen_window_x2, screen_window_y1, screen_window_y2;
extern int screen_pixel_width, screen_refresh_flag;
extern char *current_video_page; extern unsigned short clipping_flag;

short Clip_Line(short *x1, short *y1, short *x2, short *y2);
void Draw_Horizontal_Run(unsigned char **long_current_video_page, short x_advance, short run_length, short color);
void Draw_Vertical_Run(unsigned char **long_current_video_page, short x_advance, short run_length, short color);
void Draw_Horizontal_Run_Multi(unsigned char **long_current_video_page, short x_advance, short run_length, char *color_array, short *rotation);
void Draw_Vertical_Run_Multi(unsigned char **long_current_video_page, short x_advance, short run_length, char *color_array, short *rotation);
void Draw_Horizontal_Run_Alias(unsigned char **long_current_video_page, short x_advance, short run_length, short color, short alias_color);
void Draw_Vertical_Run_Alias(unsigned char **long_current_video_page, short x_advance, short run_length, short color, short alias_color);
void Create_Plasma_Line(short seed, short starting_level, char *color_array);
void Draw_Horizontal_Run_Plasma(unsigned char **long_current_video_page, short x_advance, short run_length, char *color_array, short *rotation);
void Draw_Vertical_Run_Plasma(unsigned char **long_current_video_page, short x_advance, short run_length, char *color_array, short *rotation);
extern unsigned char graphics_buffer[];









void Line(short x1, short y1, short x2, short y2, short color)
{
    short temp, adj_up, adj_down, error_term, x_advance, x_delta, y_delta;
    short whole_step, initial_pixel_count, final_pixel_count, i, j, run_length;
    unsigned char *long_current_video_page;

    if (clipping_flag == 1) {

        if (Clip_Line(&x1, &y1, &x2, &y2) == 1) return;
    }

    if (y1 > y2) {

        Swap_Short(&y1, &y2);
        Swap_Short(&x1, &x2);
    }

    long_current_video_page = current_video_page + (y1 * screen_pixel_width + x1);

    x_delta = x2 - x1;
    if (x_delta < 0) {

        x_advance = -1;
        x_delta = -x_delta;

    } else {

        x_advance = 1;
    }

    y_delta = y2 - y1;

    if (x_delta == 0) {

        for (i = 0; i <= y_delta; i++) {

            *long_current_video_page = color;
            long_current_video_page += screen_pixel_width;
        }
        if (screen_refresh_flag >= 2)
            for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1, i);
        return;
    }

    if (y_delta == 0) {

        for (i = 0; i <= x_delta; i++) {

            *long_current_video_page = color;
            long_current_video_page += x_advance;
        }
        if (screen_refresh_flag >= 2) {

            if (x2 < x1) Swap_Short(&x1, &x2);
            Add_Square_To_Scan_List(x1, y1, x2, y1);
        }
        return;
    }

    if (x_delta == y_delta) {

        for (i = 0; i <= x_delta; i++) {

            *long_current_video_page = color;
            long_current_video_page += x_advance + screen_pixel_width;
        }
        if (screen_refresh_flag >= 2) {

            if (x1 < x2)
                for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1 + (i - y1), i);
            else
                for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1 - (i - y1), i);
        }
        return;
    }

    if (x_delta >= y_delta) {

        whole_step = x_delta / y_delta;
        adj_up = (x_delta % y_delta) * 2;
        adj_down = y_delta * 2;
        error_term = (x_delta % y_delta) - (y_delta * 2);
        initial_pixel_count = (whole_step >> 1) + 1;
        final_pixel_count = initial_pixel_count;
        if (adj_up == 0 && (whole_step & 0x01) == 0)

            --initial_pixel_count;

        if ((whole_step & 0x01) != 0)

            error_term += y_delta;

        Draw_Horizontal_Run(&long_current_video_page, x_advance, initial_pixel_count, color);

        if (screen_refresh_flag >= 2) {

            if (x_advance > 0) {

                Add_Square_To_Scan_List(x1, y1, x1 + initial_pixel_count, y1);
                x1 += initial_pixel_count;

            } else {

                Add_Square_To_Scan_List(x1 - initial_pixel_count, y1, x1, y1);
                x1 -= initial_pixel_count;
            }
            ++y1;
        }

        for (i = 0; i < (y_delta - 1); i++) {

            run_length = whole_step;
            error_term += adj_up;
            if (error_term > 0) {

                ++run_length;
                error_term -= adj_down;
            }
            Draw_Horizontal_Run(&long_current_video_page, x_advance, run_length, color);

            if (screen_refresh_flag >= 2) {

                if (x_advance > 0) {

                    Add_Square_To_Scan_List(x1, y1, x1 + run_length, y1);
                    x1 += run_length;

                } else {

                    Add_Square_To_Scan_List(x1 - run_length, y1, x1, y1);
                    x1 -= run_length;
                }
                ++y1;
            }
        }

        Draw_Horizontal_Run(&long_current_video_page, x_advance, final_pixel_count, color);

        if (screen_refresh_flag >= 2) {

            if (x_advance > 0)
                Add_Square_To_Scan_List(x1, y1, x1 + final_pixel_count, y1);
            else
                Add_Square_To_Scan_List(x1 - final_pixel_count, y1, x1, y1);
        }

        return;
    }


    whole_step = y_delta / x_delta;
    adj_up = (y_delta % x_delta) * 2;
    adj_down = x_delta * 2;
    error_term = (y_delta % x_delta) - (x_delta * 2);
    initial_pixel_count = (whole_step >> 1) + 1;
    final_pixel_count = initial_pixel_count;

    if (adj_up == 0 && (whole_step & 0x01) == 0)

        --initial_pixel_count;

    if ((whole_step & 0x01) != 0)

        error_term += x_delta;

    Draw_Vertical_Run(&long_current_video_page, x_advance, initial_pixel_count, color);

    if (screen_refresh_flag >= 2) {

        for (i = 0; i < initial_pixel_count; i++)
            Add_Dot_To_Scan_List(x1, y1 + i);
        y1 += initial_pixel_count;
        x1 += x_advance;
    }


    for (i = 0; i < (x_delta - 1); i++) {

        run_length = whole_step;
        error_term += adj_up;
        if (error_term > 0) {

            ++run_length;
            error_term -= adj_down;
        }
        Draw_Vertical_Run(&long_current_video_page, x_advance, run_length, color);

        if (screen_refresh_flag >= 2) {

            for (j = 0; j < run_length; j++) Add_Dot_To_Scan_List(x1, y1 + j);
            y1 += run_length;
            x1 += x_advance;
        }
    }

    Draw_Vertical_Run(&long_current_video_page, x_advance, final_pixel_count, color);
    if (screen_refresh_flag >= 2) {

        for (i = 0; i < final_pixel_count; i++)
            Add_Dot_To_Scan_List(x1, y1 + i);
        y1 += final_pixel_count;
        x1 += x_advance;
    }


}




short Clip_Line(short *x1, short *y1, short *x2, short *y2)
{
    int clipped_flag, tempx, tempy, clipped_difference, x_clipped, y_clipped;
    long delta_x, delta_y;

    clipped_flag = 0;
    clipped_difference = 0;

    if (*x1 == *x2) {

        if (*x1 < screen_window_x1 || *x2 > screen_window_x2) clipped_flag = 1;
        else {


            if (*y2 < *y1) {

                tempy = *y2;
                *y2 = *y1;
                *y1 = tempy;
            }
            if (*y2 < screen_window_y1 || *y1 > screen_window_y2) clipped_flag = 1;
            else {

                if (*y1 < screen_window_y1)

                    *y1 = screen_window_y1;

                if (*y2 > screen_window_y2)

                    *y2 = screen_window_y2;
            }
        }


    } else {

        if (*x2 < *x1) {

            tempx = *x2;
            *x2 = *x1;
            *x1 = tempx;

            tempy = *y2;
            *y2 = *y1;
            *y1 = tempy;
        }

        delta_y = *y2 - *y1;
        delta_x = *x2 - *x1;

        if (*x1 < screen_window_x1) {

            clipped_difference = screen_window_x1 - *x1;
            *y1 = ((screen_window_x1 - *x1) * delta_y) / delta_x + *y1;
            *x1 = screen_window_x1;
        }

        if (*x1 > *x2) clipped_flag = 1;
        else {

            if (*x2 > screen_window_x2) {

                *y2 = ((screen_window_x2 - *x1) * delta_y) / delta_x + *y1;
                *x2 = screen_window_x2;
            }
            if (*x2 < *x1) clipped_flag = 1;
        }
    }


    if (*y1 == *y2) {

        if (*y1 < screen_window_y1 || *y2 > screen_window_y2) clipped_flag = 1;
        else {

            if (*x2 < *x1) {

                tempx = *x2;
                *x2 = *x1;
                *x1 = tempx;
            }
            if (*x2 < screen_window_x1 || *x1 > screen_window_x2) clipped_flag = 1;
            else {

                if (*x1 < screen_window_x1) {

                    clipped_difference = screen_window_x1 - *x1;
                    *x1 = screen_window_x1;
                }
                if (*x2 > screen_window_x2)

                    *x2 = screen_window_x2;
            }
        }


    } else {

        if (*y2 < *y1) {

            tempy = *y2;
            *y2 = *y1;
            *y1 = tempy;

            tempx = *x2;
            *x2 = *x1;
            *x1 = tempx;
        }
        delta_x = *x2 - *x1;
        delta_y = *y2 - *y1;

        if (*y1 < screen_window_y1) {

            *x1 = ((screen_window_y1 - *y1) * delta_x) / delta_y + *x1;
            *y1 = screen_window_y1;
        }
        if (*y1 > *y2) clipped_flag = 1;
        else {

            if (*y2 > screen_window_y2) {

                *x2 = ((screen_window_y2 - *y1) * delta_x) / delta_y + *x1;
                *y2 = screen_window_y2;
            }
            if (*y2 < *y1) clipped_flag = 1;
        }
    }
    return(clipped_flag);
}


void Draw_Horizontal_Run(unsigned char **long_current_video_page, short x_advance, short run_length, short color)
{
    int i;
    unsigned char *working_screen;
    working_screen = *long_current_video_page;

    for (i = 0; i < run_length; i++) {

        *working_screen = color;
        working_screen += x_advance;
    }
    working_screen += screen_pixel_width;
    *long_current_video_page = working_screen;
}

void Draw_Vertical_Run(unsigned char **long_current_video_page, short x_advance, short run_length, short color)
{
    int i;
    unsigned char *working_screen;
    working_screen = *long_current_video_page;

    for (i = 0; i < run_length; i++) {

        *working_screen = color;
        working_screen += screen_pixel_width;
    }
    working_screen += x_advance;
    *long_current_video_page = working_screen;
}








void Multi_Colored_Line(short x1, short y1, short x2, short y2, char *color_array, short rotation)
{
    short temp, adj_up, adj_down, error_term, x_advance, x_delta, y_delta;
    short whole_step, initial_pixel_count, final_pixel_count, i, j, run_length;
    unsigned char *long_current_video_page;

    if (clipping_flag == 1) {

        if (Clip_Line(&x1, &y1, &x2, &y2) == 1) return;
    }

    if (y1 > y2) {

        Swap_Short(&y1, &y2);
        Swap_Short(&x1, &x2);
    }

    long_current_video_page = current_video_page + (y1 * screen_pixel_width + x1);

    x_delta = x2 - x1;
    if (x_delta < 0) {

        x_advance = -1;
        x_delta = -x_delta;

    } else {

        x_advance = 1;
    }

    y_delta = y2 - y1;

    if (x_delta == 0) {

        for (i = 0; i <= y_delta; i++) {

            *long_current_video_page = color_array[rotation & 7];
            ++rotation;
            long_current_video_page += screen_pixel_width;
        }
        if (screen_refresh_flag >= 2)
            for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1, i);
        return;
    }

    if (y_delta == 0) {

        for (i = 0; i <= x_delta; i++) {

            *long_current_video_page = color_array[rotation & 7];
            ++rotation;
            long_current_video_page += x_advance;
        }
        if (screen_refresh_flag >= 2) {

            if (x2 < x1) Swap_Short(&x1, &x2);
            Add_Square_To_Scan_List(x1, y1, x2, y1);
        }
        return;
    }

    if (x_delta == y_delta) {

        for (i = 0; i <= x_delta; i++) {

            *long_current_video_page = color_array[rotation & 7];
            ++rotation;
            long_current_video_page += x_advance + screen_pixel_width;
        }
        if (screen_refresh_flag >= 2) {

            if (x1 < x2)
                for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1 + (i - y1), i);
            else
                for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1 - (i - y1), i);
        }
        return;
    }

    if (x_delta >= y_delta) {

        whole_step = x_delta / y_delta;
        adj_up = (x_delta % y_delta) * 2;
        adj_down = y_delta * 2;
        error_term = (x_delta % y_delta) - (y_delta * 2);
        initial_pixel_count = (whole_step >> 1) + 1;
        final_pixel_count = initial_pixel_count;
        if (adj_up == 0 && (whole_step & 0x01) == 0)

            --initial_pixel_count;

        if ((whole_step & 0x01) != 0)

            error_term += y_delta;

        Draw_Horizontal_Run_Multi(&long_current_video_page, x_advance, initial_pixel_count, color_array, &rotation);

        if (screen_refresh_flag >= 2) {

            if (x_advance > 0) {

                Add_Square_To_Scan_List(x1, y1, x1 + initial_pixel_count, y1);
                x1 += initial_pixel_count;

            } else {

                Add_Square_To_Scan_List(x1 - initial_pixel_count, y1, x1, y1);
                x1 -= initial_pixel_count;
            }
            ++y1;
        }

        for (i = 0; i < (y_delta - 1); i++) {

            run_length = whole_step;
            error_term += adj_up;
            if (error_term > 0) {

                ++run_length;
                error_term -= adj_down;
            }
            Draw_Horizontal_Run_Multi(&long_current_video_page, x_advance, run_length, color_array, &rotation);

            if (screen_refresh_flag >= 2) {

                if (x_advance > 0) {

                    Add_Square_To_Scan_List(x1, y1, x1 + run_length, y1);
                    x1 += run_length;

                } else {

                    Add_Square_To_Scan_List(x1 - run_length, y1, x1, y1);
                    x1 -= run_length;
                }
                ++y1;
            }
        }

        Draw_Horizontal_Run_Multi(&long_current_video_page, x_advance, final_pixel_count, color_array, &rotation);

        if (screen_refresh_flag >= 2) {

            if (x_advance > 0)
                Add_Square_To_Scan_List(x1, y1, x1 + final_pixel_count, y1);
            else
                Add_Square_To_Scan_List(x1 - final_pixel_count, y1, x1, y1);
        }

        return;
    }


    whole_step = y_delta / x_delta;
    adj_up = (y_delta % x_delta) * 2;
    adj_down = x_delta * 2;
    error_term = (y_delta % x_delta) - (x_delta * 2);
    initial_pixel_count = (whole_step >> 1) + 1;
    final_pixel_count = initial_pixel_count;

    if (adj_up == 0 && (whole_step & 0x01) == 0)

        --initial_pixel_count;

    if ((whole_step & 0x01) != 0)

        error_term += x_delta;

    Draw_Vertical_Run_Multi(&long_current_video_page, x_advance, initial_pixel_count, color_array, &rotation);

    if (screen_refresh_flag >= 2) {

        for (i = 0; i < initial_pixel_count; i++)
            Add_Dot_To_Scan_List(x1, y1 + i);
        y1 += initial_pixel_count;
        x1 += x_advance;
    }


    for (i = 0; i < (x_delta - 1); i++) {

        run_length = whole_step;
        error_term += adj_up;
        if (error_term > 0) {

            ++run_length;
            error_term -= adj_down;
        }
        Draw_Vertical_Run_Multi(&long_current_video_page, x_advance, run_length, color_array, &rotation);

        if (screen_refresh_flag >= 2) {

            for (j = 0; j < run_length; j++) Add_Dot_To_Scan_List(x1, y1 + j);
            y1 += run_length;
            x1 += x_advance;
        }

    }

    Draw_Vertical_Run_Multi(&long_current_video_page, x_advance, final_pixel_count, color_array, &rotation);
    if (screen_refresh_flag >= 2) {

        for (i = 0; i < final_pixel_count; i++)
            Add_Dot_To_Scan_List(x1, y1 + i);
        y1 += final_pixel_count;
        x1 += x_advance;
    }


}

void Draw_Horizontal_Run_Multi(unsigned char **long_current_video_page, short x_advance, short run_length, char *color_array, short *rotation)
{
    int i;
    unsigned char *working_screen;
    working_screen = *long_current_video_page;

    for (i = 0; i < run_length; i++) {

        *working_screen = color_array[*rotation & 7];
        (*rotation)++;
        working_screen += x_advance;
    }
    working_screen += screen_pixel_width;
    *long_current_video_page = working_screen;
}

void Draw_Vertical_Run_Multi(unsigned char **long_current_video_page, short x_advance, short run_length, char *color_array, short *rotation)
{
    int i;
    unsigned char *working_screen;
    working_screen = *long_current_video_page;

    for (i = 0; i < run_length; i++) {

        *working_screen = color_array[*rotation & 7];
        (*rotation)++;
        working_screen += screen_pixel_width;
    }
    working_screen += x_advance;
    *long_current_video_page = working_screen;
}







void Anti_Alias_Line(short x1, short y1, short x2, short y2, short color, short alias_color)
{
    short temp, adj_up, adj_down, error_term, x_advance, x_delta, y_delta;
    short whole_step, initial_pixel_count, final_pixel_count, i, j, run_length;
    unsigned char *long_current_video_page;

    if (clipping_flag == 1) {

        if (Clip_Line(&x1, &y1, &x2, &y2) == 1) return;
    }

    if (y1 > y2) {

        Swap_Short(&y1, &y2);
        Swap_Short(&x1, &x2);
    }

    long_current_video_page = current_video_page + (y1 * screen_pixel_width + x1);

    x_delta = x2 - x1;
    if (x_delta < 0) {

        x_advance = -1;
        x_delta = -x_delta;

    } else {

        x_advance = 1;
    }

    y_delta = y2 - y1;

    if (x_delta == 0) {

        for (i = 0; i <= y_delta; i++) {

            *long_current_video_page = color;
            long_current_video_page += screen_pixel_width;
        }
        if (screen_refresh_flag >= 2)
            for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1, i);
        return;
    }

    if (y_delta == 0) {

        for (i = 0; i <= x_delta; i++) {

            *long_current_video_page = color;
            long_current_video_page += x_advance;
        }
        if (screen_refresh_flag >= 2) {

            if (x2 < x1) Swap_Short(&x1, &x2);
            Add_Square_To_Scan_List(x1, y1, x2, y1);
        }
        return;
    }

    if (x_delta == y_delta) {

        for (i = 0; i <= x_delta; i++) {

            long_current_video_page[-1] = alias_color;
            *long_current_video_page = color;
            long_current_video_page += x_advance + screen_pixel_width;
        }
        if (screen_refresh_flag >= 2) {

            if (x1 < x2)
                for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1 + (i - y1), i);
            else
                for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1 - (i - y1), i);
        }
        return;
    }

    if (x_delta >= y_delta) {

        whole_step = x_delta / y_delta;
        adj_up = (x_delta % y_delta) * 2;
        adj_down = y_delta * 2;
        error_term = (x_delta % y_delta) - (y_delta * 2);
        initial_pixel_count = (whole_step >> 1) + 1;
        final_pixel_count = initial_pixel_count;
        if (adj_up == 0 && (whole_step & 0x01) == 0)

            --initial_pixel_count;

        if ((whole_step & 0x01) != 0)

            error_term += y_delta;

        Draw_Horizontal_Run_Alias(&long_current_video_page, x_advance, initial_pixel_count, color, alias_color);

        if (screen_refresh_flag >= 2) {

            if (x_advance > 0) {

                Add_Square_To_Scan_List(x1, y1, x1 + initial_pixel_count, y1);
                x1 += initial_pixel_count;

            } else {

                Add_Square_To_Scan_List(x1 - initial_pixel_count, y1, x1, y1);
                x1 -= initial_pixel_count;
            }
            ++y1;
        }

        for (i = 0; i < (y_delta - 1); i++) {

            run_length = whole_step;
            error_term += adj_up;
            if (error_term > 0) {

                ++run_length;
                error_term -= adj_down;
            }
            Draw_Horizontal_Run_Alias(&long_current_video_page, x_advance, run_length, color, alias_color);

            if (screen_refresh_flag >= 2) {

                if (x_advance > 0) {

                    Add_Square_To_Scan_List(x1, y1, x1 + run_length, y1);
                    x1 += run_length;

                } else {

                    Add_Square_To_Scan_List(x1 - run_length, y1, x1, y1);
                    x1 -= run_length;
                }
                ++y1;
            }
        }

        Draw_Horizontal_Run_Alias(&long_current_video_page, x_advance, final_pixel_count, color, alias_color);

        if (screen_refresh_flag >= 2) {

            if (x_advance > 0)
                Add_Square_To_Scan_List(x1, y1, x1 + final_pixel_count, y1);
            else
                Add_Square_To_Scan_List(x1 - final_pixel_count, y1, x1, y1);
        }

        return;
    }


    whole_step = y_delta / x_delta;
    adj_up = (y_delta % x_delta) * 2;
    adj_down = x_delta * 2;
    error_term = (y_delta % x_delta) - (x_delta * 2);
    initial_pixel_count = (whole_step >> 1) + 1;
    final_pixel_count = initial_pixel_count;

    if (adj_up == 0 && (whole_step & 0x01) == 0)

        --initial_pixel_count;

    if ((whole_step & 0x01) != 0)

        error_term += x_delta;

    Draw_Vertical_Run_Alias(&long_current_video_page, x_advance, initial_pixel_count, color, alias_color);

    if (screen_refresh_flag >= 2) {

        for (i = 0; i < initial_pixel_count; i++)
            Add_Dot_To_Scan_List(x1, y1 + i);
        y1 += initial_pixel_count;
        x1 += x_advance;
    }


    for (i = 0; i < (x_delta - 1); i++) {

        run_length = whole_step;
        error_term += adj_up;
        if (error_term > 0) {

            ++run_length;
            error_term -= adj_down;
        }
        Draw_Vertical_Run_Alias(&long_current_video_page, x_advance, run_length, color, alias_color);

        if (screen_refresh_flag >= 2) {

            for (j = 0; j < run_length; j++) Add_Dot_To_Scan_List(x1, y1 + j);
            y1 += run_length;
            x1 += x_advance;
        }
    }

    Draw_Vertical_Run_Alias(&long_current_video_page, x_advance, final_pixel_count, color, alias_color);
    if (screen_refresh_flag >= 2) {

        for (i = 0; i < final_pixel_count; i++)
            Add_Dot_To_Scan_List(x1, y1 + i);
        y1 += final_pixel_count;
        x1 += x_advance;
    }


}

void Draw_Horizontal_Run_Alias(unsigned char **long_current_video_page, short x_advance, short run_length, short color, short alias_color)
{
    int i;
    unsigned char *working_screen;
    working_screen = *long_current_video_page;

    *working_screen = alias_color;
    working_screen += x_advance;

    for (i = 1; i < run_length; i++) {

        *working_screen = color;
        working_screen += x_advance;
    }

    working_screen += screen_pixel_width;
    *long_current_video_page = working_screen;
}

void Draw_Vertical_Run_Alias(unsigned char **long_current_video_page, short x_advance, short run_length, short color, short alias_color)
{
    int i;
    unsigned char *working_screen;
    working_screen = *long_current_video_page;

    *working_screen = alias_color;
    working_screen += screen_pixel_width;

    for (i = 1; i < run_length; i++) {

        *working_screen = color;
        working_screen += screen_pixel_width;
    }
    working_screen += x_advance;
    *long_current_video_page = working_screen;
}


void Plasma_Box(short x, short y, short width, short height, short thickness, short seed, short starting_level, char *color_array)
{
    int i, j;
    char temp;



    Create_Plasma_Line(seed, starting_level, color_array);

    for (i = 0; i < thickness; i++) {

        Plasma_Line(x + i, y + i, x + width - 1 - i, y + i, graphics_buffer, 0);
        Plasma_Line(x + width - 1 - i, y + i, x + width - 1 - i, y + height - 1 - i, graphics_buffer, width);

        for (j = 0; j < 511; j++) {

            temp = graphics_buffer[j];
            graphics_buffer[j] = graphics_buffer[1022 - j];
            graphics_buffer[1022 - j] = temp;
        }

        Plasma_Line(x + i, y + i, x + i, y + height - 1 - i, graphics_buffer, width + height);
        Plasma_Line(x + i, y + height - 1 - i, x + width - 1 - i, y + height - 1 - i, graphics_buffer, width + height + width);
    }
}

void Create_Plasma_Line(short seed, short starting_level, char *color_array)
{
    int i; signed char old_value, direction, direction_add, new_value;
    unsigned long old_random_seed;
    old_random_seed = Get_Random_Seed();

    starting_level &= 7;

    graphics_buffer[0] = starting_level;
    direction = Random(4) - 1;
    if (direction == 0) direction_add = -1;
    else direction_add = 1;

    for (i = 1; i < 1023; i++) {

        old_value = graphics_buffer[i - 1];

        if (Random(4) == 1) {

            direction = 1 - direction;
            if (direction == 0) direction_add = -1;
            else direction_add = 1;
        }

        new_value = old_value;

        if (Random(4) == 1) {

            new_value += direction_add;
            if (Random(4) == 1) {

                new_value += direction_add;
                if (Random(4) == 1) new_value += direction_add;
            }
        }
        if (new_value < 0) new_value = 0;
        if (new_value > 7) new_value = 7;
        graphics_buffer[i] = new_value;
    }

    for (i = 1; i < 1023; i++)
        graphics_buffer[i] = color_array[graphics_buffer[i]];

    Set_Random_Seed(old_random_seed);

}






void Plasma_Line(short x1, short y1, short x2, short y2, char *color_array, short rotation)
{
    short temp, adj_up, adj_down, error_term, x_advance, x_delta, y_delta;
    short whole_step, initial_pixel_count, final_pixel_count, i, j, run_length;
    unsigned char *long_current_video_page;

    if (clipping_flag == 1) {

        if (Clip_Line(&x1, &y1, &x2, &y2) == 1) return;
    }

    if (y1 > y2) {

        Swap_Short(&y1, &y2);
        Swap_Short(&x1, &x2);
    }

    long_current_video_page = current_video_page + (y1 * screen_pixel_width + x1);

    x_delta = x2 - x1;
    if (x_delta < 0) {

        x_advance = -1;
        x_delta = -x_delta;

    } else {

        x_advance = 1;
    }

    y_delta = y2 - y1;

    if (x_delta == 0) {

        for (i = 0; i <= y_delta; i++) {

            *long_current_video_page = color_array[rotation & 1023];
            ++rotation;
            long_current_video_page += screen_pixel_width;
        }
        if (screen_refresh_flag >= 2)
            for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1, i);
        return;
    }

    if (y_delta == 0) {

        for (i = 0; i <= x_delta; i++) {

            *long_current_video_page = color_array[rotation & 1023];
            ++rotation;
            long_current_video_page += x_advance;
        }
        if (screen_refresh_flag >= 2) {

            if (x2 < x1) Swap_Short(&x1, &x2);
            Add_Square_To_Scan_List(x1, y1, x2, y1);
        }
        return;
    }

    if (x_delta == y_delta) {

        for (i = 0; i <= x_delta; i++) {

            *long_current_video_page = color_array[rotation & 1023];
            ++rotation;
            long_current_video_page += x_advance + screen_pixel_width;
        }
        if (screen_refresh_flag >= 2)
        if (screen_refresh_flag >= 2) {

            if (x1 < x2)
                for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1 + (i - y1), i);
            else
                for (i = y1; i <= y2; i++) Add_Dot_To_Scan_List(x1 - (i - y1), i);
        }
        return;
    }

    if (x_delta >= y_delta) {

        whole_step = x_delta / y_delta;
        adj_up = (x_delta % y_delta) * 2;
        adj_down = y_delta * 2;
        error_term = (x_delta % y_delta) - (y_delta * 2);
        initial_pixel_count = (whole_step >> 1) + 1;
        final_pixel_count = initial_pixel_count;
        if (adj_up == 0 && (whole_step & 0x01) == 0)

            --initial_pixel_count;

        if ((whole_step & 0x01) != 0)

            error_term += y_delta;

        Draw_Horizontal_Run_Plasma(&long_current_video_page, x_advance, initial_pixel_count, color_array, &rotation);

        if (screen_refresh_flag >= 2) {

            if (x_advance > 0) {

                Add_Square_To_Scan_List(x1, y1, x1 + initial_pixel_count, y1);
                x1 += initial_pixel_count;

            } else {

                Add_Square_To_Scan_List(x1 - initial_pixel_count, y1, x1, y1);
                x1 -= initial_pixel_count;
            }
            ++y1;
        }

        for (i = 0; i < (y_delta - 1); i++) {

            run_length = whole_step;
            error_term += adj_up;
            if (error_term > 0) {

                ++run_length;
                error_term -= adj_down;
            }
            Draw_Horizontal_Run_Plasma(&long_current_video_page, x_advance, run_length, color_array, &rotation);

            if (screen_refresh_flag >= 2) {

                if (x_advance > 0) {

                    Add_Square_To_Scan_List(x1, y1, x1 + run_length, y1);
                    x1 += run_length;

                } else {

                    Add_Square_To_Scan_List(x1 - run_length, y1, x1, y1);
                    x1 -= run_length;
                }
                ++y1;
            }
        }

        Draw_Horizontal_Run_Plasma(&long_current_video_page, x_advance, final_pixel_count, color_array, &rotation);

        if (screen_refresh_flag >= 2) {

            if (x_advance > 0)
                Add_Square_To_Scan_List(x1, y1, x1 + final_pixel_count, y1);
            else
                Add_Square_To_Scan_List(x1 - final_pixel_count, y1, x1, y1);
        }

        return;
    }


    whole_step = y_delta / x_delta;
    adj_up = (y_delta % x_delta) * 2;
    adj_down = x_delta * 2;
    error_term = (y_delta % x_delta) - (x_delta * 2);
    initial_pixel_count = (whole_step >> 1) + 1;
    final_pixel_count = initial_pixel_count;

    if (adj_up == 0 && (whole_step & 0x01) == 0)

        --initial_pixel_count;

    if ((whole_step & 0x01) != 0)

        error_term += x_delta;

    Draw_Vertical_Run_Plasma(&long_current_video_page, x_advance, initial_pixel_count, color_array, &rotation);

    if (screen_refresh_flag >= 2) {

        for (i = 0; i < initial_pixel_count; i++)
            Add_Dot_To_Scan_List(x1, y1 + i);
        y1 += initial_pixel_count;
        x1 += x_advance;
    }


    for (i = 0; i < (x_delta - 1); i++) {

        run_length = whole_step;
        error_term += adj_up;
        if (error_term > 0) {

            ++run_length;
            error_term -= adj_down;
        }
        Draw_Vertical_Run_Plasma(&long_current_video_page, x_advance, run_length, color_array, &rotation);

        if (screen_refresh_flag >= 2) {

            for (j = 0; j < run_length; j++) Add_Dot_To_Scan_List(x1, y1 + j);
            y1 += run_length;
            x1 += x_advance;
        }

    }

    Draw_Vertical_Run_Plasma(&long_current_video_page, x_advance, final_pixel_count, color_array, &rotation);
    if (screen_refresh_flag >= 2) {

        for (i = 0; i < final_pixel_count; i++)
            Add_Dot_To_Scan_List(x1, y1 + i);
        y1 += final_pixel_count;
        x1 += x_advance;
    }


}

void Draw_Horizontal_Run_Plasma(unsigned char **long_current_video_page, short x_advance, short run_length, char *color_array, short *rotation)
{
    int i;
    unsigned char *working_screen;
    working_screen = *long_current_video_page;

    for (i = 0; i < run_length; i++) {

        *working_screen = color_array[*rotation & 1023];
        (*rotation)++;
        working_screen += x_advance;
    }
    working_screen += screen_pixel_width;
    *long_current_video_page = working_screen;
}

void Draw_Vertical_Run_Plasma(unsigned char **long_current_video_page, short x_advance, short run_length, char *color_array, short *rotation)
{
    int i;
    unsigned char *working_screen;
    working_screen = *long_current_video_page;

    for (i = 0; i < run_length; i++) {

        *working_screen = color_array[*rotation & 1023];
        (*rotation)++;
        working_screen += screen_pixel_width;
    }
    working_screen += x_advance;
    *long_current_video_page = working_screen;
}
