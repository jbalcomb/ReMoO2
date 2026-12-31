#include "..\wsimtex.h"
#include "..\video.h"

SWORD clipping_flag = 0;
SWORD dot_stencil_flag = 0;

#include "..\ani_head.h"

/* F:\WLIBS\animate\animate.c - drawing of the engine's animation (picture) files: Draw / Draw_No_Glass pick the
   frame, clip against the screen window and dispatch on the picture's mask (0 run-length sprite, 1 bitmap,
   2 screen background, 3 refresh mask; 8 glassed, 0x10 has a palette, 0x20 loops), then advance the frame;
   the sprite decoders, background copies, palette loading and gray-scale / remap variants follow.
   Names Simtex's (debug info); layout ours. */

extern short screen_window_x1, screen_window_x2, screen_window_y1, screen_window_y2;
extern int screen_refresh_flag, screen_pixel_width;
extern short copy_to_on_page_flag;
extern char *back_page_buffer, *current_video_page, *video_memory;
extern void (*Set_Bank_Write)(int);
extern short draw_page_num;
extern unsigned char glass_remap_colors[16][256];
extern unsigned char picture_remap_color_list[256];
extern unsigned char *palette_color_list, graphics_buffer[2048];
void Establish_Color_Gradient(short color_count, short reverse_flag);

struct s_palette_header *palette_header;
struct s_animation_header *animation_header;












void Draw_No_Glass(SWORD x, SWORD y, void *picture)
{
    SDWORD i;
    SWORD x2, y2;

    SDWORD clip = 0;
    SDWORD frame_list;
    UBYTE *frame_offset;
    SDWORD *frame_offset_table;

    animation_header = picture;

    x2 = x + animation_header->ddx - 1;
    y2 = y + animation_header->ddy - 1;

    if (animation_header->mask & 0x10)
        Set_Animation_Palette();

    frame_offset_table = (SDWORD *)animation_header->frame_offsets;


    frame_offset = (UBYTE *)animation_header + frame_offset_table[animation_header->current_frame];


    if (clipping_flag) {

        if (x > screen_window_x2 || y > screen_window_y2 || x2 < screen_window_x1 || y2 < screen_window_y1)

            goto next_frame;

        if (x < screen_window_x1 || y < screen_window_y1 || x2 > screen_window_x2 || y2 > screen_window_y2)

            clip = 1;
    }


    if (clip == 0) {

        if (screen_refresh_flag >= 2)
            Add_Square_To_Scan_List(x, y, x + animation_header->ddx - 1, y + animation_header->ddy - 1);

        if (animation_header->mask & 8) {

            switch (animation_header->mask & 3) {

                case 0:
                    Draw_No_Glassed_Animated_Sprite(x, y, frame_offset);
                    break;

                case 1:
                    Draw_No_Glassed_Bitmap_Sprite(x, y, frame_offset);
                    break;

                case 2:
                    if (copy_to_on_page_flag == 1)
                        Draw_Glassed_Screen_Background_On(frame_offset);
                    else
                        Draw_Glassed_Screen_Background_Off(frame_offset);

                    if (screen_refresh_flag >= 2)
                        Add_Square_To_Scan_List(0, 0, 639, 479);
                    break;

                case 3:
                    Exit_With_Message("Refresh Mask can't be drawn");
            }


        } else {

            switch (animation_header->mask & 3) {

                case 0:
                    Draw_Animated_Sprite(x, y, frame_offset);
                    break;

                case 1:
                    Draw_Bitmap_Sprite(x, y, frame_offset);
                    break;

                case 2:
                    if (copy_to_on_page_flag == 1)
                        Draw_Screen_Background_On(frame_offset);
                    else
                        Draw_Screen_Background_Off(frame_offset);

                    if (screen_refresh_flag >= 2)
                        Add_Square_To_Scan_List(0, 0, 639, 479);
                    break;

                case 3:
                    Exit_With_Message("Refresh Mask can't be drawn");
            }
        }


    } else {

        if (dot_stencil_flag == 0) {

            if (screen_refresh_flag >= 2)
                Add_Square_To_Scan_List(x, y, x2, y2);

            switch (animation_header->mask & 3) {

                case 0:
                    if (animation_header->mask & 8)
                        Clipped_Draw_Glassed_Animated_Sprite(x, y, frame_offset);
                    else
                        Clipped_Draw_Animated_Sprite(x, y, frame_offset);
                    break;

                case 1:
                    if (animation_header->mask & 8)
                        Clipped_Draw_Glassed_Bitmap_Sprite(x, y, frame_offset);
                    else
                        Clipped_Draw_Bitmap_Sprite(x, y, frame_offset);
                    break;

                case 2:
                    Exit_With_Message("Screen Background can't be clipped");
                    break;

                case 3:
                    Exit_With_Message("Refresh Mask can't be drawn");
            }


        } else {

            switch (animation_header->mask & 3) {

                case 0:
                    Clipped_Draw_Stenciled_Animated_Sprite(x, y, frame_offset);
            }
        }
    }







next_frame: animation_header->current_frame++;



    if (animation_header->mask & 0x20) {

        if (animation_header->repeat_frame < animation_header->current_frame) {

            if (animation_header->current_frame == (short)animation_header->repeat_frame + 1)
                animation_header->current_frame = 0;
            else
                if (animation_header->current_frame >= animation_header->total_frames)
                    animation_header->current_frame = animation_header->total_frames - 1;
        }

    } else {
        if (animation_header->current_frame >= animation_header->total_frames)
            animation_header->current_frame = animation_header->repeat_frame;
    }


}




void Draw(SWORD x, SWORD y, void *picture)
{
    SDWORD i;
    SWORD x2, y2;

    SDWORD clip = 0;
    SDWORD frame_list;
    UBYTE *frame_offset;
    SDWORD *frame_offset_table;

    animation_header = picture;

    x2 = x + animation_header->ddx - 1;
    y2 = y + animation_header->ddy - 1;

    if (animation_header->mask & 0x10)
        Set_Animation_Palette();

    frame_offset_table = (SDWORD *)animation_header->frame_offsets;


    frame_offset = (UBYTE *)animation_header + frame_offset_table[animation_header->current_frame];


    if (clipping_flag) {

        if (x > screen_window_x2 || y > screen_window_y2 || x2 < screen_window_x1 || y2 < screen_window_y1)

            goto next_frame;

        if (x < screen_window_x1 || y < screen_window_y1 || x2 > screen_window_x2 || y2 > screen_window_y2)

            clip = 1;
    }


    if (clip == 0) {

        if (screen_refresh_flag >= 2) {

            if (animation_header->ddx == 0 || animation_header->ddy == 0)

                return;




            Add_Square_To_Scan_List(x, y, x + animation_header->ddx - 1, y + animation_header->ddy - 1);
        }



        if (animation_header->mask & 8) {

            switch (animation_header->mask & 3) {

                case 0:
                    Draw_Glassed_Animated_Sprite(x, y, frame_offset);
                    break;

                case 1:
                    Draw_Glassed_Bitmap_Sprite(x, y, frame_offset);
                    break;

                case 2:
                    if (copy_to_on_page_flag == 1)
                        Draw_Glassed_Screen_Background_On(frame_offset);
                    else
                        Draw_Glassed_Screen_Background_Off(frame_offset);

                    if (screen_refresh_flag >= 2)
                        Add_Square_To_Scan_List(0, 0, 639, 479);
                    break;

                case 3:
                    Exit_With_Message("Refresh Mask can't be drawn");
            }


        } else {

            switch (animation_header->mask & 3) {

                case 0:
                    Draw_Animated_Sprite(x, y, frame_offset);
                    break;

                case 1:
                    Draw_Bitmap_Sprite(x, y, frame_offset);
                    break;

                case 2:
                    if (copy_to_on_page_flag == 1)
                        Draw_Screen_Background_On(frame_offset);
                    else
                        Draw_Screen_Background_Off(frame_offset);

                    if (screen_refresh_flag >= 2)
                        Add_Square_To_Scan_List(0, 0, 639, 479);
                    break;

                case 3:
                    Exit_With_Message("Refresh Mask can't be drawn");
            }
        }


    } else {

        if (dot_stencil_flag == 0) {

            if (screen_refresh_flag >= 2)
                Add_Square_To_Scan_List(x, y, x2, y2);

            switch (animation_header->mask & 3) {

                case 0:
                    if (animation_header->mask & 8)
                        Clipped_Draw_Glassed_Animated_Sprite(x, y, frame_offset);
                    else
                        Clipped_Draw_Animated_Sprite(x, y, frame_offset);
                    break;

                case 1:
                    if (animation_header->mask & 8)
                        Clipped_Draw_Glassed_Bitmap_Sprite(x, y, frame_offset);
                    else
                        Clipped_Draw_Bitmap_Sprite(x, y, frame_offset);
                    break;

                case 2:
                    Exit_With_Message("Screen Background can't be clipped");
                    break;

                case 3:
                    Exit_With_Message("Refresh Mask can't be drawn");
            }


        } else {

            switch (animation_header->mask & 3) {

                case 0:
                    Clipped_Draw_Stenciled_Animated_Sprite(x, y, frame_offset);
            }
        }
    }







next_frame: animation_header->current_frame++;



    if (animation_header->mask & 0x20) {

        if (animation_header->repeat_frame < animation_header->current_frame) {

            if (animation_header->current_frame == (short)animation_header->repeat_frame + 1)
                animation_header->current_frame = 0;
            else
                if (animation_header->current_frame >= animation_header->total_frames)
                    animation_header->current_frame = animation_header->total_frames - 1;
        }

    } else {
        if (animation_header->current_frame >= animation_header->total_frames)
            animation_header->current_frame = animation_header->repeat_frame;
    }

}


void Draw_Animated_Sprite_Back_Diff(SWORD x_start, SWORD y_start, UBYTE *frame_data)
{
    SDWORD bitmap_size, pos, screen_pos, x, y, i, screen_start, buffer_pos, buffer_pos_word, packet_end;
    SWORD height, data_count, skip_count, store_type, line_skip;
    UDWORD data, copy_size;
    UWORD *frame_data_word;
    int square_x, square_y, square_x2;

    height = animation_header->ddy;

    frame_data_word = (UWORD *)frame_data;

    store_type = frame_data_word[0];
    y = frame_data_word[1];
    screen_start = (y_start + y) * screen_pixel_width + x_start;
    screen_pos = screen_start;

    buffer_pos_word = 2;
    square_x = x_start;
    square_x2 = x_start;
    square_y = y + y_start;

    while (y < height) {

        data_count = frame_data_word[buffer_pos_word];
        skip_count = frame_data_word[buffer_pos_word + 1];

        buffer_pos_word += 2;

        if (data_count == 0) {

            square_y += skip_count;

            y += skip_count;
            screen_start += skip_count * 640;
            screen_pos = screen_start;
            square_x2 = square_x;

        } else {


            square_x2 += skip_count;
            screen_pos += skip_count;
            buffer_pos = buffer_pos_word + buffer_pos_word;
            packet_end = screen_pos + data_count;
            Add_Square_To_Scan_List(square_x2, square_y, data_count + square_x2, square_y);

            while (screen_pos < packet_end) {









                copy_size = packet_end - screen_pos;
                memcpy(back_page_buffer + screen_pos, frame_data + buffer_pos, copy_size);
                memcpy(current_video_page + screen_pos, frame_data + buffer_pos, copy_size);


                buffer_pos += copy_size;
                screen_pos += copy_size;
                square_x2 += copy_size;
            }
            buffer_pos_word += (data_count + 1) / 2;
        }
    }
}


void Draw_No_Glassed_Animated_Sprite(SWORD x_start, SWORD y_start, UBYTE *frame_data)
{
    SDWORD bitmap_size, pos, screen_pos, x, y, i, screen_start, buffer_pos, buffer_pos_word, packet_end;
    SWORD height, data_count, skip_count, store_type, line_skip;
    UDWORD data;
    UWORD *frame_data_word;
    UBYTE data_byte, screen_byte;

    height = animation_header->ddy;

    frame_data_word = (UWORD *)frame_data;

    store_type = frame_data_word[0];
    y = frame_data_word[1];
    screen_start = (y_start + y) * screen_pixel_width + x_start;
    screen_pos = screen_start;

    buffer_pos_word = 2;

    while (y < height) {

        data_count = frame_data_word[buffer_pos_word];
        skip_count = frame_data_word[buffer_pos_word + 1];

        buffer_pos_word += 2;

        if (data_count == 0) {

            y += skip_count;
            screen_start += skip_count * 640;
            screen_pos = screen_start;

        } else {

            screen_pos += skip_count;
            buffer_pos = buffer_pos_word + buffer_pos_word;
            packet_end = screen_pos + data_count;

            while (screen_pos < packet_end) {

                data_byte = frame_data[buffer_pos];
                if (data_byte < 0xf0) {





                    current_video_page[screen_pos] = data_byte;
                }
                ++buffer_pos;
                ++screen_pos;
            }
            buffer_pos_word += (data_count + 1) / 2;
        }
    }
}
void Draw_No_Glassed_Bitmap_Sprite(SWORD x_start, SWORD y_start, UBYTE *frame_data)
{
    SDWORD bitmap_size, pos, screen_pos, line_add, x, y, i;
    SWORD height, width;
    UBYTE data, screen_data;

    width = animation_header->ddx;
    height = animation_header->ddy;

    pos = 0;
    screen_pos = y_start * screen_pixel_width + x_start;
    line_add = screen_pixel_width - width;

    for (y = 0; y < height; y++) {

        for (x = 0; x < width; x++, ++pos, ++screen_pos) {

            if ((data = frame_data[pos]) != 0) {

                if (data < 0xf0)





                    current_video_page[screen_pos] = data;
            }
        }
        screen_pos += line_add;
    }
}

void Draw_Glassed_Animated_Sprite(SWORD x_start, SWORD y_start, UBYTE *frame_data)
{
    SDWORD bitmap_size, pos, screen_pos, x, y, i, screen_start, buffer_pos, buffer_pos_word, packet_end;
    SWORD height, data_count, skip_count, store_type, line_skip;
    UDWORD data;
    UWORD *frame_data_word;
    UBYTE data_byte, screen_byte;

    height = animation_header->ddy;

    frame_data_word = (UWORD *)frame_data;

    store_type = frame_data_word[0];
    y = frame_data_word[1];
    screen_start = (y_start + y) * screen_pixel_width + x_start;
    screen_pos = screen_start;

    buffer_pos_word = 2;

    while (y < height) {

        data_count = frame_data_word[buffer_pos_word];
        skip_count = frame_data_word[buffer_pos_word + 1];

        buffer_pos_word += 2;

        if (data_count == 0) {

            y += skip_count;
            screen_start += skip_count * 640;
            screen_pos = screen_start;

        } else {

            screen_pos += skip_count;
            buffer_pos = buffer_pos_word + buffer_pos_word;
            packet_end = screen_pos + data_count;

            while (screen_pos < packet_end) {

                data_byte = frame_data[buffer_pos];
                if (data_byte >= 0xf0) {

                    screen_byte = current_video_page[screen_pos];
                    current_video_page[screen_pos] = glass_remap_colors[data_byte - 0xf0][screen_byte];

                } else
                    current_video_page[screen_pos] = data_byte;

                ++buffer_pos;
                ++screen_pos;
            }
            buffer_pos_word += (data_count + 1) / 2;
        }
    }
}


void Set_Animation_Palette()
{
    SDWORD palette_num, start, count, palette_pos;
    SDWORD *current_palette_SDWORD;
    SDWORD palette_data;
    palette_header = (struct s_palette_header *)((UBYTE *)animation_header + 16 + animation_header->total_frames * 4);


    current_palette_SDWORD = (SDWORD *)current_palette;

    start = palette_header->start;
    count = palette_header->count;

    for (palette_num = 0; palette_num < count; ++palette_num) {

        palette_data = palette_header->palette_data[palette_num];
        if (current_palette_SDWORD[palette_num + start] != palette_data) {

            current_palette_SDWORD[palette_num + start] = palette_data + 1;
            current_palette[palette_num + start][0] = 1;
        }
    }
}
































void Draw_Glassed_Bitmap_Sprite(SWORD x_start, SWORD y_start, UBYTE *frame_data)
{
    SDWORD bitmap_size, pos, screen_pos, line_add, x, y, i;
    SWORD height, width;
    UBYTE data, screen_data;

    width = animation_header->ddx;
    height = animation_header->ddy;

    pos = 0;
    screen_pos = y_start * screen_pixel_width + x_start;
    line_add = screen_pixel_width - width;

    for (y = 0; y < height; y++) {

        for (x = 0; x < width; x++, ++pos, ++screen_pos) {

            if ((data = frame_data[pos]) != 0) {

                if (data >= 0xf0) {

                    screen_data = current_video_page[screen_pos];
                    current_video_page[screen_pos] = glass_remap_colors[data - 0xf0][screen_data];

                } else
                    current_video_page[screen_pos] = data;
            }
        }
        screen_pos += line_add;
    }
}








void Draw_Screen_Background_Off(SDWORD *frame_offset)
{
    SDWORD bank_num, buffer_pos, screen_pos, i, buffer_end, data, skip_count, data_count;
    SDWORD *video_memory_SDWORD;

    buffer_pos = 0;

    video_memory_SDWORD = (SDWORD *)current_video_page;

    for (bank_num = 0; bank_num < 5; bank_num++) {

        skip_count = frame_offset[buffer_pos];
        data_count = frame_offset[buffer_pos + 1];
        screen_pos = bank_num * 16384;

        buffer_pos += 2;

        while (data_count != 0 || skip_count != 0) {

            screen_pos += skip_count;
            buffer_end = buffer_pos + data_count;

            while (buffer_pos < buffer_end && screen_pos < 0x12c00) {

                video_memory_SDWORD[screen_pos] = frame_offset[buffer_pos];
                ++screen_pos;
                ++buffer_pos;
            }

            skip_count = frame_offset[buffer_pos];
            data_count = frame_offset[buffer_pos + 1];

            buffer_pos += 2;
        }
    }
}

void Draw_Animated_Sprite_On_Page(SWORD x_start, SWORD y_start, UBYTE *frame_data)
{
    SDWORD bank_pos, bank_num, bitmap_size, pos, screen_pos, x, y, i, screen_start, buffer_pos, buffer_pos_word;
    SDWORD packet_end;
    SWORD height, data_count, skip_count, store_type, line_skip;
    UDWORD data;
    UWORD *frame_data_word;
    SDWORD *video_memory_SDWORD;
    int square_x, square_y, square_x2, copy_size;

    video_memory_SDWORD = (SDWORD *)video_memory;

    bank_num = 0;

    Set_Bank_Write(draw_page_num * 5 + bank_num);

    height = animation_header->ddy;

    frame_data_word = (UWORD *)frame_data;

    store_type = frame_data_word[0];
    y = frame_data_word[1];
    screen_start = (y_start + y) * screen_pixel_width + x_start;
    screen_pos = screen_start;

    buffer_pos_word = 2;
    square_x = x_start;
    square_x2 = x_start;
    square_y = y + y_start;

    while (y < height) {

        data_count = frame_data_word[buffer_pos_word];
        skip_count = frame_data_word[buffer_pos_word + 1];

        buffer_pos_word += 2;

        if (data_count == 0) {

            square_y += skip_count;

            y += skip_count;
            screen_start += skip_count * 640;
            screen_pos = screen_start;
            square_x2 = square_x;

        } else {


            square_x2 += skip_count;
            screen_pos += skip_count;
            buffer_pos = buffer_pos_word + buffer_pos_word;
            packet_end = screen_pos + data_count;
            Add_Square_To_Scan_List(square_x2, square_y, data_count + square_x2, square_y);
            bank_pos = screen_pos % 0x10000;
            if (screen_pos / 0x10000 != bank_num) {

                bank_num = screen_pos / 0x10000;
                bank_pos = screen_pos % 0x10000;
                Set_Bank_Write(draw_page_num * 5 + bank_num);
            }

            if (screen_pos / 0x10000 == (screen_pos + packet_end) / 0x10000) {
            }




























            copy_size = packet_end - screen_pos;
            memcpy(video_memory + bank_pos, frame_data + buffer_pos, copy_size);

            buffer_pos += copy_size;
            screen_pos += copy_size;
            bank_pos += copy_size;
            square_x2 += copy_size;










            buffer_pos_word += (data_count + 1) / 2;
        }
    }
}

void Draw_Screen_Background_On(SDWORD *frame_offset)
{
    SDWORD bank_num, buffer_pos, screen_pos, i, buffer_end, data, skip_count, data_count;
    SDWORD *video_memory_SDWORD;

    buffer_pos = 0;

    video_memory_SDWORD = (SDWORD *)video_memory;

    for (bank_num = 0; bank_num < 5; bank_num++) {

        skip_count = frame_offset[buffer_pos];
        data_count = frame_offset[buffer_pos + 1];
        screen_pos = 0;

        buffer_pos += 2;

        while (data_count != 0 || skip_count != 0) {

            Set_Bank_Write(draw_page_num * 5 + bank_num);

            while (data_count != 0 || skip_count != 0) {

                screen_pos += skip_count;
                buffer_end = buffer_pos + data_count;

                while (buffer_pos < buffer_end) {

                    video_memory_SDWORD[screen_pos] = frame_offset[buffer_pos];
                    ++screen_pos;
                    ++buffer_pos;
                }

                skip_count = frame_offset[buffer_pos];
                data_count = frame_offset[buffer_pos + 1];

                buffer_pos += 2;
            }
        }
    }
}


void Draw_Glassed_Screen_Background_Off(UBYTE *frame_offset)
{
    SDWORD bank_num, buffer_pos, screen_pos, i, buffer_end, data, skip_count, data_count;
    UBYTE screen_byte, data_byte;



    buffer_pos = 0;

    for (bank_num = 0; bank_num < 5; bank_num++) {

        skip_count = frame_offset[buffer_pos];
        data_count = frame_offset[buffer_pos + 1];
        screen_pos = bank_num * 65536;

        buffer_pos += 2;

        if (data_count != 0) {


            while (data_count != 0) {

                screen_pos += skip_count;
                buffer_end = buffer_pos + data_count * 4;

                while (buffer_pos < buffer_end) {

                    data_byte = frame_offset[buffer_pos];

                    if (data_byte >= 0xf0) {

                        screen_byte = current_video_page[screen_pos];
                        current_video_page[screen_pos] = glass_remap_colors[data_byte - 0xf0][screen_byte];

                    } else
                        current_video_page[screen_pos] = data_byte;

                    ++screen_pos;
                    ++buffer_pos;
                }

                skip_count = frame_offset[buffer_pos];
                data_count = frame_offset[buffer_pos + 1];

                buffer_pos += 2;
            }
        }
    }
}


void Draw_Glassed_Screen_Background_On(UBYTE *frame_offset)
{
    SDWORD bank_num, buffer_pos, screen_pos, i, buffer_end, data, skip_count, data_count;
    SDWORD data_byte_SDWORD, screen_data_SDWORD;
    UBYTE screen_byte, data_byte;

    buffer_pos = 0;

    for (bank_num = 0; bank_num < 5; bank_num++) {

        skip_count = frame_offset[buffer_pos];
        data_count = frame_offset[buffer_pos + 1];
        screen_pos = 0;

        buffer_pos += 2;

        if (data_count != 0) {

            Set_Bank_Write(draw_page_num * 5 + bank_num);

            while (data_count != 0) {

                screen_pos += skip_count;
                buffer_end = buffer_pos + data_count * 4;

                while (buffer_pos < buffer_end) {

                    data_byte = frame_offset[buffer_pos];
                    if (data_byte >= 0xf0) {

                        screen_byte = current_video_page[screen_pos];
                        current_video_page[screen_pos] = glass_remap_colors[data_byte - 0xf0][screen_byte];

                    } else
                        current_video_page[screen_pos] = data_byte;

                    ++screen_pos;
                    ++buffer_pos;
                }

                skip_count = frame_offset[buffer_pos];
                data_count = frame_offset[buffer_pos + 1];

                buffer_pos += 2;
            }
        }
    }
}


void Clip_On()
{
    clipping_flag = 1;
}


void Clip_Off()
{
    clipping_flag = 0;
}


void Dot_Stencil_On()
{
    dot_stencil_flag = 1;
}


void Dot_Stencil_Off()
{
    dot_stencil_flag = 0;
}


SWORD Get_Full_Store_Flag(void *picture)
{
    animation_header = picture;

    if (animation_header->mask & 4)
        return 1;
    return 0;
}


void Reset_Animation_Frame(struct s_animation_header *picture)
{
    picture->current_frame = 0;
}


void Set_Animation_Frame(struct s_animation_header *picture, SDWORD frame_num)
{
    if (frame_num >= picture->total_frames)
        frame_num = picture->total_frames - 1;

    picture->current_frame = frame_num;
}


void Draw_Palette(void *picture)
{
    animation_header = picture;
    if (animation_header->mask & 0x10)
        Set_Animation_Palette();
}




























































































void Remap_Draw(SWORD x, SWORD y, void *picture)
{
    SDWORD i;
    SWORD x2, y2, clip;
    SDWORD frame_list;
    UBYTE *frame_offset;

    animation_header = picture;
    x2 = x + animation_header->ddx - 1;
    y2 = y + animation_header->ddy - 1;
    clip = 0;
    if (clipping_flag == 1) {

        if (x > screen_window_x2) return;
        if (y > screen_window_y2) return;
        if (x2 < screen_window_x1) return;
        if (y2 < screen_window_y1) return;

        if (x < screen_window_x1 || y < screen_window_y1 || x2 > screen_window_x2 || y2 > screen_window_y2) {




            clip = 1;
            if (x2 > screen_window_x2)
                x2 = screen_window_x2;
            if (y2 > screen_window_y2)
                y2 = screen_window_y2;
        }
    }


    frame_offset = (UBYTE *)animation_header + (SDWORD)animation_header->frame_offsets[animation_header->current_frame];


    if (clip == 0) {

        if (screen_refresh_flag >= 2)
            Add_Square_To_Scan_List(x, y, x2, y2);
        switch (animation_header->mask & 3) {
            case 0:

                Remap_Draw_Animated_Sprite(x, y, frame_offset); break;
            case 1: Exit_With_Message("Remap draw not support bitmaps"); break;
            case 2: Exit_With_Message("Remap draw not support screen"); break;
            case 3: Exit_With_Message("Remap draw not support map");
        }

    } else {

        if (dot_stencil_flag == 0) {

            if (screen_refresh_flag >= 2)
                Add_Square_To_Scan_List(x, y, x2, y2);

            switch (animation_header->mask & 3) {
                case 0:
                    Remap_Clipped_Draw_Animated_Sprite(x, y, frame_offset);
                    break;
                case 1: Exit_With_Message("Remap draw not support bitmaps");
                case 2: Exit_With_Message("Remap draw not support screen");
                case 3: Exit_With_Message("Remap draw not support map");
            }
        }
    }


    animation_header->current_frame++;
    if (animation_header->mask & 0x20) {

        if (animation_header->repeat_frame < animation_header->current_frame) {

            if (animation_header->current_frame == (short)animation_header->repeat_frame + 1)
                animation_header->current_frame = 0;
            else
                if (animation_header->current_frame >= animation_header->total_frames)
                    animation_header->current_frame = animation_header->total_frames - 1;
        }

    } else {
        if (animation_header->current_frame >= animation_header->total_frames)
            animation_header->current_frame = animation_header->repeat_frame;
    }

}


void Remap_Draw_Animated_Sprite(SWORD x_start, SWORD y_start, UBYTE *frame_data)
{
    SDWORD bitmap_size, pos, screen_pos, x, y, i, screen_start, buffer_pos, buffer_pos_word, packet_end;
    SWORD height, data_count, skip_count, store_type, line_skip;
    UDWORD data;
    UWORD *frame_data_word;

    height = animation_header->ddy;

    frame_data_word = (UWORD *)frame_data;

    store_type = frame_data_word[0];
    y = frame_data_word[1];
    screen_start = (y_start + y) * screen_pixel_width + x_start;
    screen_pos = screen_start;

    buffer_pos_word = 2;

    while (y < height) {

        data_count = frame_data_word[buffer_pos_word];
        skip_count = frame_data_word[buffer_pos_word + 1];

        buffer_pos_word += 2;

        if (data_count == 0) {

            y += skip_count;
            screen_start += skip_count * 640;
            screen_pos = screen_start;

        } else {

            screen_pos += skip_count;
            buffer_pos = buffer_pos_word + buffer_pos_word;
            packet_end = screen_pos + data_count;

            while (screen_pos < packet_end) {

                current_video_page[screen_pos] = picture_remap_color_list[frame_data[buffer_pos]];
                ++buffer_pos;
                ++screen_pos;
            }
            buffer_pos_word += (data_count + 1) / 2;
        }
    }
}




void Remap_Clipped_Draw_Animated_Sprite(short x1, short y1, unsigned char *frame_data)
{
    int screen_pos, y, screen_start, buffer_pos, buffer_pos_word, packet_end;
    short height, data_count, skip_count, store_type, width, x2, y2;
    short skip_x, start_x, skip_y, start_y, actual_width, actual_height, skip_add, clipped_count;
    unsigned short *frame_data_word;
    int buffer_add, screen_line_add, screen_line_start, screen_line_end;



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

    while (y < skip_y) {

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

    while (y < actual_height) {

        data_count = frame_data_word[buffer_pos_word];
        skip_count = frame_data_word[buffer_pos_word + 1];

        buffer_pos_word += 2;

        if (data_count == 0) {

            y += skip_count;
            screen_start += skip_count * 640;
            screen_pos = screen_start;
            screen_line_start = screen_start + skip_x;
            screen_line_end = screen_start + (actual_width + skip_x);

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

                if (clipped_count + screen_pos >= packet_end)
                    clipped_count = packet_end - screen_pos;

                packet_end = screen_pos + clipped_count;

                while (screen_pos < packet_end) {

                    current_video_page[screen_pos] = picture_remap_color_list[frame_data[buffer_pos]];

                    ++buffer_pos;
                    ++screen_pos;
                }
            }

            buffer_pos_word += (data_count + 1) / 2;
        }
    }
}















































































































































void Draw_Gray_Scaled(SWORD x, SWORD y, void *picture, SWORD start_color, SWORD color_count, SWORD inverse_flag)
{
    SDWORD i;
    SWORD x2, y2, clip;
    SDWORD frame_list;
    UBYTE *frame_offset;
    SDWORD *frame_offset_table;


    animation_header = picture;

    if (animation_header->mask & 0x10)
        Set_Animation_Palette();

    frame_offset_table = (SDWORD *)animation_header->frame_offsets;

    frame_offset = (UBYTE *)animation_header + frame_offset_table[animation_header->current_frame];


    clip = 0;

    if (clipping_flag == 1)
        Exit_With_Message("Draw Gray Scale Does Not Clip");

    if (screen_refresh_flag >= 2)
        Add_Square_To_Scan_List(x, y, x + animation_header->ddx - 1, y + animation_header->ddy - 1);

    if (animation_header->mask & 8)
        Exit_With_Message("Draw Gray Scale Does Not Allow Glass Capture Option");

    if ((animation_header->mask & 3) != 2)
        Exit_With_Message("Draw Gray Scale Only Supports Screen Backgrounds");

    if (copy_to_on_page_flag == 1)
        Exit_With_Message("Draw Gray Scale Does Not Support On Page Draws");


    Draw_Screen_Background_Off_Gray_Scale((SDWORD *)frame_offset, start_color, color_count, inverse_flag);




    animation_header->current_frame++;

    if (animation_header->mask & 0x20) {

        if (animation_header->repeat_frame < animation_header->current_frame) {

            if (animation_header->current_frame == (short)animation_header->repeat_frame + 1)
                animation_header->current_frame = 0;
            else
                if (animation_header->current_frame >= animation_header->total_frames)
                    animation_header->current_frame = animation_header->total_frames - 1;
        }

    } else {
        if (animation_header->current_frame >= animation_header->total_frames)
            animation_header->current_frame = animation_header->repeat_frame;
    }

}


void Draw_Screen_Background_Off_Gray_Scale(SDWORD *frame_offset, SWORD start_color, SWORD color_count, SWORD inverse_flag)
{
    SDWORD bank_num, buffer_pos, screen_pos, i, buffer_end, buffer_pos_UBYTE, data, skip_count, data_count;
    SDWORD *video_memory_SDWORD;
    UBYTE *video_memory_UBYTE, *frame_offset_UBYTE;


    buffer_pos = 0;

    video_memory_UBYTE = (UBYTE *)current_video_page;

    palette_color_list = graphics_buffer;

    Establish_Color_Gradient(color_count, inverse_flag);

    for (bank_num = 0; bank_num < 5; bank_num++) {

        skip_count = frame_offset[buffer_pos];
        data_count = frame_offset[buffer_pos + 1];
        screen_pos = bank_num * 65536;

        buffer_pos += 2;

        while (data_count != 0 || skip_count != 0) {

            screen_pos += skip_count * 4;
            buffer_end = buffer_pos + data_count;

            while (buffer_pos < buffer_end && screen_pos < 0x4b000) {

                frame_offset_UBYTE = (UBYTE *)(frame_offset + buffer_pos);

                video_memory_UBYTE[screen_pos] = palette_color_list[frame_offset_UBYTE[0]] + start_color;
                video_memory_UBYTE[screen_pos + 1] = palette_color_list[frame_offset_UBYTE[1]] + start_color;
                video_memory_UBYTE[screen_pos + 2] = *(frame_offset_UBYTE[2] + palette_color_list) + start_color;
                video_memory_UBYTE[screen_pos + 3] = *(frame_offset_UBYTE[3] + palette_color_list) + start_color;

                screen_pos += 4;
                ++buffer_pos;
            }

            skip_count = frame_offset[buffer_pos];
            data_count = frame_offset[buffer_pos + 1];

            buffer_pos += 2;
        }
    }
}
