#include "..\wsimtex.h"
#include "..\video.h"
#include "..\ani_head.h"
/* F:\WLIBS\animate\clipped.c - sprites clipped to the screen window: bitmap, glassed bitmap, animated (run-length),
   glassed animated and stenciled (MoO2 1.31). Names Simtex's (debug info); layout ours. */
extern short screen_window_x1, screen_window_x2, screen_window_y1, screen_window_y2; extern int screen_pixel_width;
extern char *current_video_page; extern unsigned char glass_remap_colors[16][256];
#define MIN(a, b) (((a) > (b)) ? (b) : (a))
#define MAX(a, b) (((a) < (b)) ? (b) : (a))

void Clipped_Draw_Bitmap_Sprite(SWORD x1, SWORD y1, UBYTE *src)
{
    SDWORD i; UBYTE *dst; SDWORD cwidth, cheight;
    dst = current_video_page + y1 * 640 + x1;
    cwidth = MIN(x1 + animation_header->ddx - 1, screen_window_x2) - MAX(x1, screen_window_x1) + 1;
    cheight = MIN(y1 + animation_header->ddy - 1, screen_window_y2) - MAX(y1, screen_window_y1) + 1;

    if (x1 < screen_window_x1) {

        src += screen_window_x1 - x1;
        dst += screen_window_x1 - x1;
    }

    if (y1 < screen_window_y1) {

        src += (screen_window_y1 - y1) * animation_header->ddx;
        dst += (screen_window_y1 - y1) * 640;
    }

    for (i = 0; i < cheight; i++) {

        Color_Stream_Copy(src, dst, cwidth);
        src += animation_header->ddx;
        dst += 640;
    }
}


void Clipped_Draw_Glassed_Bitmap_Sprite(SDWORD x1, SDWORD y1, UBYTE *src)
{
    SDWORD i, j;
    UBYTE *ts, *td;
    UBYTE *dst;
    SDWORD cwidth, cheight;
    dst = current_video_page + y1 * 640 + x1;
    cwidth = MIN(x1 + animation_header->ddx, screen_window_x2) - MAX(x1, screen_window_x1);
    cheight = MIN(y1 + animation_header->ddy, screen_window_y2) - MAX(y1, screen_window_y1);

    if (x1 < screen_window_x1) {

        src += screen_window_x1 - x1;
        dst += screen_window_x1 - x1;
    }

    if (y1 < screen_window_y1) {

        src += (screen_window_y1 - y1) * animation_header->ddx;
        dst += (screen_window_y1 - y1) * 640;
    }

    for (i = 0; i < cheight; i++) {

        ts = src;
        td = dst;
        for (j = 0; j < cwidth; j++, td++, ts++) {
            if (*ts != 0)

                if (*ts < 240)
                    *td = *ts;
                else
                    *td = glass_remap_colors[*ts - 240][*td];
        }

        src += animation_header->ddx;
        dst += 640;
    }
}


void Clipped_Draw_Animated_Sprite(SDWORD x1, SDWORD y1, UBYTE *frame) {
    SDWORD x, y, cx1, cy1, cx2, cy2; UBYTE *dst, *src, *line_ptr; SDWORD data, skip, bottom;
    x = x1;
    y = y1;
    cx1 = x1;
    cy1 = y1;
    cx2 = 639;
    cy2 = 479;
    dst = current_video_page;
    src = frame + 4;





    if (x1 < screen_window_x1)
        cx1 = screen_window_x1;

    if (y1 < screen_window_y1)
        cy1 = screen_window_y1;

    if (screen_window_x2 < x1 + animation_header->ddx)
        cx2 = screen_window_x2;

    if (screen_window_y2 < y1 + animation_header->ddy)
        cy2 = screen_window_y2;

    x = x1;
    y = y1 + ((SWORD *)frame)[1];

    dst = line_ptr = current_video_page + y * 640 + x;

    bottom = (animation_header->ddy + y1 < cy2) ? animation_header->ddy + y1 : cy2;

    while (y <= bottom) {

        data = *(SWORD *)src;
        src += 2;
        skip = *(SWORD *)src;
        src += 2;

        if (data == 0) {

            line_ptr += skip * 640;
            dst = line_ptr;
            x = x1;
            y += skip;

        } else if (y >= cy1 && x < cx2) {

            dst += skip;
            x += skip;

            if (x < cx1) {

                src += cx1 - x;
                dst += cx1 - x;
                data -= cx1 - x;
                x += cx1 - x;
            }

            if (x + data > cx2) {

                if (cx2 - x > 0)
                    Color_Stream_Copy(src, dst, cx2 - x + 1);

            } else if (data > 0)
                Color_Stream_Copy(src, dst, data);

            x += data;
            src += data;
            dst += data;

        } else
            src += data;

        if ((long)src & 1)
            src++;
    }
}


void Clipped_Draw_Glassed_Animated_Sprite(SDWORD x1, SDWORD y1, UBYTE *frame)
{
    SDWORD i, x, y, cx1, cy1, cx2, cy2; UBYTE *dst, *src, *line_ptr, *ts, *td; SDWORD data, skip, bottom;
    x = x1;
    y = y1;
    cx1 = x1;
    cy1 = y1;
    cx2 = 639;
    cy2 = 479;
    dst = current_video_page;
    src = frame + 4;







    if (x1 < screen_window_x1)
        cx1 = screen_window_x1;

    if (y1 < screen_window_y1)
        cy1 = screen_window_y1;

    if (screen_window_x2 < x1 + animation_header->ddy)
        cx2 = screen_window_x2;

    if (screen_window_y2 < y1 + animation_header->ddy)
        cy2 = screen_window_y2;

    x = x1;
    y = y1 + ((SWORD *)frame)[1];

    dst = line_ptr = current_video_page + y * 640 + x;

    bottom = (animation_header->ddy + y1 < cy2) ? animation_header->ddy + y1 : cy2;

    while (y <= bottom) {

        data = *(SWORD *)src;
        src += 2;
        skip = *(SWORD *)src;
        src += 2;

        if (data == 0) {

            line_ptr += skip * 640;
            dst = line_ptr;
            x = x1;
            y += skip;

        } else if (y >= cy1 && x < cx2) {

            dst += skip;
            x += skip;

            if (x < cx1) {

                src += cx1 - x;
                dst += cx1 - x;
                data -= cx1 - x;
                x += cx1 - x;
            }

            ts = src;
            td = dst;

            if (x + data > cx2) {

                if (cx2 - x > 0) {

                    for (i = 0; i < cx2 - x + 1; i++, ts++, td++) {
                        if (*ts != 0)

                            if (*ts < 240)
                                *td = *ts;
                            else
                                *td = glass_remap_colors[*ts - 240][*td];
                    }
                }

            } else if (data > 0) {
                for (i = 0; i < data; i++, ts++, td++) {
                    if (*ts != 0)

                        if (*ts < 240)
                            *td = *ts;
                        else
                            *td = glass_remap_colors[*ts - 240][*td];
                }
            }
            x += data;
            src += data;
            dst += data;

        } else
            src += data;

        if ((long)src & 1)
            src++;
    }
}


void Clipped_Draw_Stenciled_Animated_Sprite(short x1, short y1, unsigned char *frame_data)
{
    int bitmap_size, pos, screen_pos, x, y, i, screen_start, buffer_pos, buffer_pos_word, packet_end;
    short height, data_count, skip_count, store_type, line_skip, width, x2, y2, xx1, yy1;
    short skip_x, start_x, skip_y, start_y, actual_width, actual_height, skip_add, clipped_count, clipped_add;
    unsigned long data;
    unsigned short *frame_data_word;
    int buffer_add, screen_pixel_start, screen_pixel_end = 100000000, drawn_flag, screen_line_add, screen_line_start, screen_line_end;


    width = animation_header->ddx;
    height = animation_header->ddy;

    if (x1 >= screen_window_x1) {

        skip_x = 0;
        start_x = x1;

    } else {

        skip_x = screen_window_x1 - x1;
        start_x = screen_window_x1;
    }

    if (y1 >= screen_window_y1) {

        skip_y = 0;
        start_y = y1;

    } else {

        skip_y = screen_window_y1 - y1;
        start_y = screen_window_y1;
    }

    x2 = x1 + width - 1;
    y2 = y1 + height - 1;

    if (x2 < screen_window_x2) actual_width = x2 - start_x + 1;
    else actual_width = screen_window_x2 - start_x + 1;

    if (y2 < screen_window_y2) actual_height = y2 - start_y + 1;
    else actual_height = screen_window_y2 - start_y + 1;


    buffer_pos = skip_x + skip_y * width;
    buffer_add = width - actual_width;

    screen_line_add = screen_pixel_width - actual_width;



    frame_data_word = (unsigned short *)frame_data;

    store_type = frame_data_word[0];
    y = frame_data_word[1];


    screen_start = start_y * screen_pixel_width + x1;
    screen_pos = screen_start;

    buffer_pos_word = 2;

    while (skip_y > y) {

        data_count = frame_data_word[buffer_pos_word];

        if (data_count == 0) y += frame_data_word[buffer_pos_word + 1];
        else buffer_pos_word += (data_count + 1) / 2;

        buffer_pos_word += 2;
    }

    if (skip_y < y) {

        screen_start += (y - skip_y) * screen_pixel_width;
        screen_pos = screen_start;
    }
    y -= skip_y;

    screen_line_start = screen_start + skip_x;
    screen_line_end = screen_start + (actual_width + skip_x);

    screen_pixel_start = screen_pos;
    drawn_flag = 0;

    while (actual_height > y) {

        data_count = frame_data_word[buffer_pos_word];
        skip_count = frame_data_word[buffer_pos_word + 1];

        buffer_pos_word += 2;

        if (data_count == 0) {

            y += skip_count;
            if (drawn_flag == 1)
                Add_Line_To_Scan_List(screen_pixel_start % 640, screen_pixel_start / 640, screen_pixel_end % 640);
            screen_start += skip_count * 640;
            screen_pos = screen_start;
            screen_line_start = screen_start + skip_x;
            screen_line_end = screen_start + (actual_width + skip_x);
            screen_pixel_start = screen_pos;
            drawn_flag = 0;

        } else {

            screen_pos += skip_count;
            buffer_pos = buffer_pos_word + buffer_pos_word;
            packet_end = screen_pos + data_count;

            if (screen_pos < screen_line_end) {

                if (screen_pos < screen_line_start) {

                    skip_add = screen_line_start - screen_pos;
                    if (skip_add > data_count) skip_add = data_count;

                    buffer_pos += skip_add;
                    screen_pos += skip_add;
                }

                clipped_count = screen_line_end - screen_pos;

                if (screen_pos + clipped_count >= packet_end)
                    clipped_count = packet_end - screen_pos;

                packet_end = screen_pos + clipped_count;

                while (screen_pos < packet_end) {

                    if (drawn_flag == 0) {

                        screen_pixel_start = screen_pos;
                        drawn_flag = 1;
                    }
                    screen_pixel_end = screen_pos;

                    current_video_page[screen_pos] = frame_data[buffer_pos];
                    ++buffer_pos;
                    ++screen_pos;
                }
            }

            buffer_pos_word += (data_count + 1) / 2;
        }
    }
}












void AClipped_Draw_Stenciled_Animated_Sprite(short x1, short y1, unsigned char *frame_data)
{
    int bitmap_size, pos, screen_pos, x, y, i, screen_start, buffer_pos, buffer_pos_word, packet_end;
    short height, data_count, skip_count, store_type, line_skip, width, x2, y2, x_flag, xx1, yy1;
    short skip_x, start_x, skip_y, start_y, actual_width, actual_height, skip_add = 0, clipped_count, clipped_add;
    unsigned long data;
    unsigned short *frame_data_word;
    int buffer_add, x_pos1, y_pos, x_pos2, screen_line_add, screen_line_start, screen_line_end;


    width = animation_header->ddx;
    height = animation_header->ddy;

    if (x1 >= screen_window_x1) {

        skip_x = 0;
        start_x = x1;

    } else {

        skip_x = screen_window_x1 - x1;
        start_x = screen_window_x1;
    }

    if (y1 >= screen_window_y1) {

        skip_y = 0;
        start_y = y1;

    } else {

        skip_y = screen_window_y1 - y1;
        start_y = screen_window_y1;
    }

    x2 = x1 + width - 1;
    y2 = y1 + height - 1;

    if (x2 < screen_window_x2) actual_width = x2 - start_x + 1;
    else actual_width = screen_window_x2 - start_x + 1;

    if (y2 < screen_window_y2) actual_height = y2 - start_y + 1;
    else actual_height = screen_window_y2 - start_y + 1;


    buffer_pos = skip_x + skip_y * width;
    buffer_add = width - actual_width;

    screen_line_add = screen_pixel_width - actual_width;



    frame_data_word = (unsigned short *)frame_data;

    store_type = frame_data_word[0];
    y = frame_data_word[1];

    screen_start = start_y * screen_pixel_width + x1;
    screen_pos = screen_start;

    buffer_pos_word = 2;

    while (skip_y > y) {

        data_count = frame_data_word[buffer_pos_word];

        if (data_count == 0) y += frame_data_word[buffer_pos_word + 1];
        else buffer_pos_word += (data_count + 1) / 2;

        buffer_pos_word += 2;
    }

    if (skip_y < y) {

        screen_start += (y - skip_y) * screen_pixel_width;
        screen_pos = screen_start;
    }
    y -= skip_y;

    screen_line_start = screen_start + skip_x;
    screen_line_end = screen_start + (actual_width + skip_x);

    y_pos = screen_start / 640;

    x_pos1 = skip_x + x1;
    x_pos2 = x_pos1;
    x_flag = 0;

    while (actual_height > y) {

        data_count = frame_data_word[buffer_pos_word];
        skip_count = frame_data_word[buffer_pos_word + 1];

        buffer_pos_word += 2;

        if (data_count == 0) {

            y += skip_count;






            Add_Line_To_Scan_List(x_pos1, y_pos, x_pos2);











            screen_start += skip_count * 640;
            y_pos += skip_count;
            x_pos1 = skip_x + x1;
            x_pos2 = x_pos1;
            x_flag = 0;
            screen_pos = screen_start;
            screen_line_start = screen_start + skip_x;
            screen_line_end = screen_start + (actual_width + skip_x);

        } else {

            screen_pos += skip_count;
            buffer_pos = buffer_pos_word + buffer_pos_word;
            packet_end = screen_pos + data_count;

            if (x_flag == 0) x_pos1 += skip_add;
            x_pos2 += skip_add;

            if (screen_pos < screen_line_end) {

                if (screen_pos < screen_line_start) {

                    skip_add = screen_line_start - screen_pos;
                    if (skip_add > data_count) skip_add = data_count;

                    buffer_pos += skip_add;
                    screen_pos += skip_add;
                }

                clipped_count = screen_line_end - screen_pos;

                if (screen_pos + clipped_count >= packet_end)
                    clipped_count = packet_end - screen_pos;

                packet_end = screen_pos + clipped_count;

                if (screen_pos < packet_end) {

                    x_flag = 1;

                    while (screen_pos < packet_end) {

                        current_video_page[screen_pos] = frame_data[buffer_pos];
                        ++buffer_pos;
                        ++screen_pos;
                        ++x_pos2;
                    }
                }
            }
            buffer_pos_word += (data_count + 1) / 2;
        }
    }
}
