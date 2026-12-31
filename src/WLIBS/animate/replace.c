#include "..\wsimtex.h"
#include "..\video.h"
#include "..\ani_head.h"
#include <stdio.h>
/* F:\WLIBS\animate\replace.c - colour replacement inside pictures (one colour, all colours, through a gradient /
   a gradient range / a colour range, for all three storage types), the grey-scale gradient table and the
   grey-scale / interlaced grey-scale off-page fills (MoO2 1.31). Names Simtex's (debug info); layout ours. */

unsigned char graphics_buffer[2048];
unsigned char *palette_color_list;

extern int screen_pixel_width, screen_pixel_height;
extern char *current_video_page;
void No_Replace_Mask_Msg();
void Establish_Color_Gradient(short color_count, short reverse_flag);









void Replace_Color(void *picture, short color_to_replace, short replacement_color)
{
    int palette_num, start, count, palette_pos, pict_size;
    short frame_num;
    long *current_palette_long; long palette_data;
    char *frame_offset;
    long *frame_offset_table;
    int bitmap_size, pos, screen_pos, line_add, i;
    short height, width;
    unsigned char data, screen_data;
    int x, y, buffer_pos_word, buffer_pos, packet_pos;
    short data_count, skip_count, store_type, line_skip;
    unsigned short *frame_data_word;
    short bank_num;
    char *frame_data;


    animation_header = picture;

    for (frame_num = 0; frame_num < animation_header->total_frames; frame_num++) {

        frame_offset_table = (long *)animation_header->frame_offsets;

        frame_offset = (char *)animation_header + frame_offset_table[frame_num];


        switch (animation_header->mask & 3) {

            case 0: height = animation_header->ddy;
                    frame_data_word = (unsigned short *)frame_offset;
                    store_type = frame_data_word[0];
                    y = frame_data_word[1];
                    buffer_pos_word = 2;

                    while (height > y) {

                        data_count = frame_data_word[buffer_pos_word];
                        skip_count = frame_data_word[buffer_pos_word + 1];

                        buffer_pos_word += 2;

                        if (data_count == 0) y += skip_count;
                        else {

                            buffer_pos = buffer_pos_word + buffer_pos_word;
                            packet_pos = 0;

                            while (data_count > packet_pos) {

                                 if (frame_offset[buffer_pos] == color_to_replace)
                                     frame_offset[buffer_pos] = replacement_color;

                                ++buffer_pos;
                                ++packet_pos;
                            }
                            buffer_pos_word += (data_count + 1) / 2;
                         }
                    }
                    break;

            case 1: bitmap_size = animation_header->ddx * animation_header->ddy;


                    for (i = 0; i < bitmap_size; i++)
                         if (frame_offset[i] == (char)color_to_replace)
                             frame_offset[i] = replacement_color;
                    break;


            case 2: buffer_pos = 0;

                    for (bank_num = 0; bank_num < 5; bank_num++) {

                        frame_data_word = (unsigned short *)(frame_offset + buffer_pos);
                        skip_count = frame_data_word[0];
                        data_count = frame_data_word[2];

                        buffer_pos += 8;

                        while (data_count != 0 || skip_count != 0) {

                            frame_data = frame_offset + buffer_pos;

                            data_count <<= 2;
                            for (i = 0; i < data_count; i++)
                                 if (frame_data[i] == color_to_replace)
                                     frame_data[i] = replacement_color;

                            buffer_pos += data_count;

                            frame_data_word = (unsigned short *)(frame_offset + buffer_pos);
                            skip_count = frame_data_word[0];
                            data_count = frame_data_word[2];

                            buffer_pos += 8;
                        }
                    }
                    break;

            case 3: No_Replace_Mask_Msg();
         }
    }
}


void Replace_Color_All(void *picture, short replacement_color)
{
    int palette_num, start, count, palette_pos, pict_size;
    short frame_num;
    long *current_palette_long; long palette_data;
    char *frame_offset;
    long *frame_offset_table;
    int bitmap_size, pos, screen_pos, line_add, i;
    short height, width;
    unsigned char data, screen_data;
    int x, y, buffer_pos_word, buffer_pos, packet_pos;
    short data_count, skip_count, store_type, line_skip;
    unsigned short *frame_data_word;
    short bank_num;
    char *frame_data;



    animation_header = picture;

    for (frame_num = 0; frame_num < animation_header->total_frames; frame_num++) {

        frame_offset_table = (long *)animation_header->frame_offsets;

        frame_offset = (char *)animation_header + frame_offset_table[frame_num];


        switch (animation_header->mask & 3) {

            case 0: height = animation_header->ddy;
                    frame_data_word = (unsigned short *)frame_offset;
                    store_type = frame_data_word[0];
                    y = frame_data_word[1];
                    buffer_pos_word = 2;

                    while (height > y) {

                        data_count = frame_data_word[buffer_pos_word];
                        skip_count = frame_data_word[buffer_pos_word + 1];

                        buffer_pos_word += 2;

                        if (data_count == 0) y += skip_count;
                        else {

                            buffer_pos = buffer_pos_word + buffer_pos_word;
                            packet_pos = 0;

                            while (data_count > packet_pos) {

                                 if (frame_offset[buffer_pos] != 0)
                                     frame_offset[buffer_pos] = replacement_color;

                                ++buffer_pos;
                                ++packet_pos;
                            }
                            buffer_pos_word += (data_count + 1) / 2;
                         }
                    }
                    break;

            case 1: bitmap_size = animation_header->ddx * animation_header->ddy;

                    for (i = 0; i < bitmap_size; i++)
                         if (frame_offset[i] != 0)
                             frame_offset[i] = replacement_color;
                    break;


            case 2: buffer_pos = 0;

                    for (bank_num = 0; bank_num < 5; bank_num++) {

                        frame_data_word = (unsigned short *)(frame_offset + buffer_pos);
                        skip_count = frame_data_word[0];
                        data_count = frame_data_word[2];

                        buffer_pos += 8;

                        while (data_count != 0 || skip_count != 0) {

                            frame_data = frame_offset + buffer_pos;

                            data_count <<= 2;
                            for (i = 0; i < data_count; i++)
                                 if (frame_data[i] != 0)
                                     frame_data[i] = replacement_color;

                            buffer_pos += data_count;

                            frame_data_word = (unsigned short *)(frame_offset + buffer_pos);
                            skip_count = frame_data_word[0];
                            data_count = frame_data_word[2];

                            buffer_pos += 8;
                        }
                    }
                    break;

            case 3: No_Replace_Mask_Msg();
         }
    }
}


void No_Replace_Mask_Msg()
{
    Exit_With_Message("Cannot color replace refresh mask.");
}



void Replace_Color_Gradient(void *picture, char *color_array, short color_count, short reverse_flag)
{
    int palette_num, start, count, palette_pos, pict_size;
    short frame_num;
    long *current_palette_long; long palette_data;
    char *frame_offset;
    long *frame_offset_table;
    int bitmap_size, pos, screen_pos, line_add, i;
    short height, width;
    unsigned char data, screen_data;
    int x, y, buffer_pos_word, buffer_pos, packet_pos;
    short data_count, skip_count, store_type, line_skip;
    unsigned short *frame_data_word;
    short bank_num;
    char *frame_data;


    animation_header = picture;

    Establish_Color_Gradient(color_count, reverse_flag);

    for (frame_num = 0; frame_num < animation_header->total_frames; frame_num++) {

        frame_offset_table = (long *)animation_header->frame_offsets;

        frame_offset = (char *)animation_header + frame_offset_table[frame_num];


        switch (animation_header->mask & 3) {

            case 0: height = animation_header->ddy;
                    frame_data_word = (unsigned short *)frame_offset;
                    store_type = frame_data_word[0];
                    y = frame_data_word[1];
                    buffer_pos_word = 2;

                    while (height > y) {

                        data_count = frame_data_word[buffer_pos_word];
                        skip_count = frame_data_word[buffer_pos_word + 1];

                        buffer_pos_word += 2;

                        if (data_count == 0) y += skip_count;
                        else {

                            buffer_pos = buffer_pos_word + buffer_pos_word;
                            packet_pos = 0;

                            while (data_count > packet_pos) {

                                 if (frame_offset[buffer_pos] != 0)
                                     frame_offset[buffer_pos] = color_array[palette_color_list[frame_offset[buffer_pos]]];

                                ++buffer_pos;
                                ++packet_pos;
                            }
                            buffer_pos_word += (data_count + 1) / 2;
                         }
                    }
                    break;

            case 1: bitmap_size = animation_header->ddx * animation_header->ddy;


                    for (i = 0; i < bitmap_size; i++)
                         if (frame_offset[i] != 0)
                             frame_offset[i] = color_array[palette_color_list[frame_offset[i]]];
                    break;


            case 2: buffer_pos = 0;

                    for (bank_num = 0; bank_num < 5; bank_num++) {

                        frame_data_word = (unsigned short *)(frame_offset + buffer_pos);
                        skip_count = frame_data_word[0];
                        data_count = frame_data_word[2];

                        buffer_pos += 8;

                        while (data_count != 0 || skip_count != 0) {

                            frame_data = frame_offset + buffer_pos;

                            data_count <<= 2;
                            for (i = 0; i < data_count; i++)
                                 if (frame_data[i] != 0)
                                     frame_data[i] = color_array[palette_color_list[frame_data[i]]];

                            buffer_pos += data_count;

                            frame_data_word = (unsigned short *)(frame_offset + buffer_pos);
                            skip_count = frame_data_word[0];
                            data_count = frame_data_word[2];

                            buffer_pos += 8;
                        }
                    }
                    break;

            case 3: No_Replace_Mask_Msg();
         }
    }
}



void Replace_Gradient_Range(void *picture, char *color_array, short color_count, short reverse_flag, short min_color, short max_color)
{
    int palette_num, start, count, palette_pos, pict_size;
    short frame_num;
    short color_pos;
    long *current_palette_long; long palette_data;
    char *frame_offset;
    long *frame_offset_table;
    int bitmap_size, pos, screen_pos, line_add, i;
    short height, width;
    unsigned char data, screen_data;
    int x, y, buffer_pos_word, buffer_pos, packet_pos;
    short data_count, skip_count, store_type, line_skip;
    unsigned short *frame_data_word;
    short bank_num;
    char *frame_data;

    animation_header = picture;

    Establish_Color_Gradient(color_count, reverse_flag);

    for (frame_num = 0; frame_num < animation_header->total_frames; frame_num++) {

        frame_offset_table = (long *)animation_header->frame_offsets;

        frame_offset = (char *)animation_header + frame_offset_table[frame_num];


        switch (animation_header->mask & 3) {

            case 0: height = animation_header->ddy;
                    frame_data_word = (unsigned short *)frame_offset;
                    store_type = frame_data_word[0];
                    y = frame_data_word[1];
                    buffer_pos_word = 2;

                    while (height > y) {

                        data_count = frame_data_word[buffer_pos_word];
                        skip_count = frame_data_word[buffer_pos_word + 1];

                        buffer_pos_word += 2;

                        if (data_count == 0) y += skip_count;
                        else {

                            buffer_pos = buffer_pos_word + buffer_pos_word;
                            packet_pos = 0;

                            while (data_count > packet_pos) {

                                 if (frame_offset[buffer_pos] != 0) {

                                     color_pos = palette_color_list[frame_offset[buffer_pos]];
                                     if (color_pos >= min_color && color_pos <= max_color)
                                         frame_offset[buffer_pos] = color_array[color_pos]; }

                                ++buffer_pos;
                                ++packet_pos;
                            }
                            buffer_pos_word += (data_count + 1) / 2;
                         }
                    }
                    break;

            case 1: bitmap_size = animation_header->ddx * animation_header->ddy;


                    for (i = 0; i < bitmap_size; i++) {
                         if (frame_offset[i] != 0) {

                             color_pos = palette_color_list[frame_offset[i]];
                             if (color_pos >= min_color && color_pos <= max_color)
                                 frame_offset[i] = color_array[color_pos]; }
                    }
                    break;


            case 2: buffer_pos = 0;

                    for (bank_num = 0; bank_num < 5; bank_num++) {

                        frame_data_word = (unsigned short *)(frame_offset + buffer_pos);
                        skip_count = frame_data_word[0];
                        data_count = frame_data_word[2];

                        buffer_pos += 8;

                        while (data_count != 0 || skip_count != 0) {

                            frame_data = frame_offset + buffer_pos;

                            data_count <<= 2;
                            for (i = 0; i < data_count; i++) {
                                 if (frame_data[i] != 0) {

                                     color_pos = palette_color_list[frame_data[i]];
                                     if (color_pos >= min_color && color_pos <= max_color)
                                         frame_data[i] = color_array[color_pos]; }
                            }

                            buffer_pos += data_count;

                            frame_data_word = (unsigned short *)(frame_offset + buffer_pos);
                            skip_count = frame_data_word[0];
                            data_count = frame_data_word[2];

                            buffer_pos += 8;
                        }
                    }

                    break;

            case 3: No_Replace_Mask_Msg();
         }
    }
}



void Replace_Color_Range(void *picture, char *color_array, short start_color, short color_count)
{
    int palette_num, start, count, palette_pos, pict_size;
    short frame_num;
    short color_pos;
    long *current_palette_long; long palette_data;
    char *frame_offset;
    long *frame_offset_table;
    int bitmap_size, pos, screen_pos, line_add, i;
    short height, width;
    unsigned char data, screen_data;
    int x, y, buffer_pos_word, buffer_pos, packet_pos;
    short data_count, skip_count, store_type, line_skip;
    unsigned short *frame_data_word;
    short bank_num;
    short end_color;
    char *frame_data;
    end_color = start_color + color_count - 1;
    animation_header = picture;

    for (frame_num = 0; frame_num < animation_header->total_frames; frame_num++) {

        frame_offset_table = (long *)animation_header->frame_offsets;

        frame_offset = (char *)animation_header + frame_offset_table[frame_num];


        switch (animation_header->mask & 3) {

            case 0: height = animation_header->ddy;
                    frame_data_word = (unsigned short *)frame_offset;
                    store_type = frame_data_word[0];
                    y = frame_data_word[1];
                    buffer_pos_word = 2;

                    while (height > y) {

                        data_count = frame_data_word[buffer_pos_word];
                        skip_count = frame_data_word[buffer_pos_word + 1];

                        buffer_pos_word += 2;

                        if (data_count == 0) y += skip_count;
                        else {

                            buffer_pos = buffer_pos_word + buffer_pos_word;
                            packet_pos = 0;

                            while (data_count > packet_pos) {

                                 if (frame_offset[buffer_pos] != 0) {

                                     color_pos = frame_offset[buffer_pos];
                                     if (color_pos >= start_color)
                                         if (color_pos <= end_color)
                                             frame_offset[buffer_pos] = color_array[color_pos - start_color]; }

                                ++buffer_pos;
                                ++packet_pos;
                            }
                            buffer_pos_word += (data_count + 1) / 2;
                         }
                    }
                    break;

            case 1: bitmap_size = animation_header->ddx * animation_header->ddy;


                    for (i = 0; i < bitmap_size; i++) {
                         if (frame_offset[i] != 0) {

                             color_pos = frame_offset[i];
                             if (color_pos >= start_color)
                                 if (color_pos <= end_color)
                                     frame_offset[i] = color_array[color_pos - start_color]; }
                    }
                    break;


            case 2: buffer_pos = 0;

                    for (bank_num = 0; bank_num < 5; bank_num++) {

                        frame_data_word = (unsigned short *)(frame_offset + buffer_pos);
                        skip_count = frame_data_word[0];
                        data_count = frame_data_word[2];

                        buffer_pos += 8;

                        while (data_count != 0 || skip_count != 0) {

                            frame_data = frame_offset + buffer_pos;

                            data_count <<= 2;
                            for (i = 0; i < data_count; i++) {
                                 if (frame_data[i] != 0) {

                                     color_pos = frame_data[i];
                                     if (color_pos >= start_color)
                                         if (color_pos <= end_color)
                                             frame_data[i] = color_array[color_pos - start_color]; }
                            }

                            buffer_pos += data_count;

                            frame_data_word = (unsigned short *)(frame_offset + buffer_pos);
                            skip_count = frame_data_word[0];
                            data_count = frame_data_word[2];

                            buffer_pos += 8;
                        }
                    }

                    break;

            case 3: No_Replace_Mask_Msg();
         }
    }
}


void Establish_Color_Gradient(short color_count, short reverse_flag)
{
    int i;
    char color_value;

    palette_color_list = graphics_buffer;

    for (i = 0; i < 256; i++) {

        color_value = current_palette[i][1] + current_palette[i][2] + current_palette[i][3] / 2;



        palette_color_list[i] = ((short)color_value * color_count) / 158;

        if (reverse_flag == 1)
            palette_color_list[i] = (color_count - 1) - palette_color_list[i];
    }
}


void Shift_Palette_Range(void *picture, int new_start)
{
    int palette_num, start, count, palette_pos;
    long *current_palette_long;
    long palette_data;

    animation_header = picture;

    palette_header = (struct s_palette_header *)((char *)animation_header + 16 + animation_header->total_frames * 4);


    if (palette_header->count + new_start > 256)
        Exit_With_Message("Shift_Palette_Range() exceeds 256 colors");

    palette_header->start = new_start;
}


void Gray_Scale_Off_Page(short start_color, short color_count, short inverse_flag)
{
    int i;

    palette_color_list = graphics_buffer;

    Establish_Color_Gradient(color_count, inverse_flag);

    for (i = 0; i < 256; i++)
        palette_color_list[i] += start_color;

    Gray_Scale_Off_Page_ASM(current_video_page, palette_color_list, (screen_pixel_width * screen_pixel_height) / 4);


}

void Interlaced_Gray_Scale_Off_Page(short start_color1, short color_count1, short start_color2, short color_count2, short inverse_flag)
{
    int i;


    palette_color_list = graphics_buffer;

    Establish_Color_Gradient(color_count1, inverse_flag);

    for (i = 0; i < 256; i++)
        palette_color_list[i] += start_color1;

    Interlace_Scale_Off_Page_ASM(current_video_page, palette_color_list);

    Establish_Color_Gradient(color_count2, inverse_flag);

    for (i = 0; i < 256; i++)
        palette_color_list[i] += start_color2;

    Interlace_Scale_Off_Page_ASM(current_video_page + 640, palette_color_list);
}

