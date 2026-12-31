#include "..\wsimtex.h"
#include "..\video.h"
#include "..\mouse.h"
#include "..\ani_head.h"
#include <math.h>

/* F:\WLIBS\animate\bitmap.c - bitmaps (single-frame pictures with mask 1): create / size, shear, flip, copy,
   screen capture, mouse images, scale, vanish, outline, aura, transpose, tint, brighten palettes, darken,
   jumble, masks, gray scale, pictures drawn into bitmaps, rotation, line drawing, animation blocks and
   texture mapping. The pixel loops are the assembler helpers (Shear_Y_Negative, Flip_Bitmap_Left_Same, ...).
   Names Simtex's (debug info); layout ours. */

char brighten_palette_levels;

int left_edge_x_start, left_edge_x_add, left_edge_u_start, left_edge_u_add, left_edge_v_start, left_edge_v_add;
int right_edge_x_start, right_edge_x_add, right_edge_u_start, right_edge_u_add, right_edge_v_start, right_edge_v_add;

int brighten_start_color;
char *brighten_palette_seg = 0;

extern int screen_pixel_width;
extern char *current_video_page;
extern unsigned char glass_remap_colors[16][256];
char *Allocate_Next_Block(char *block, int size);
extern unsigned char *palette_color_list, graphics_buffer[2048];
void Establish_Color_Gradient(short color_count, short reverse_flag);

void Create_Bitmap_Header(short width, short height, char *bitmap);
void Create_Multi_Frame_Bitmap_Header(short width, short height, char *bitmap, short frames);
void Copy_Bitmap_To_Bitmap(char *target_bitmap, char *source_bitmap);
void Create_Blank_Bitmap(short width, short height, char *bitmap);
void Form_Texture_Map_Edge_List(short edge1_start_vertice, short edge1_end_vertice, short edge2_start_vertice, short edge2_end_vertice, short y_start, short *x, short *y, short *u, short *v);
void Texture_Map_Block(short screen_width, char *video, short scan_line_height, short y_start, char *bitmap, short bitmap_width);
extern int screen_refresh_flag;
extern SWORD clipping_flag;
void Line_Texture_Map(short width, short bitmap_width, int left_u, int left_v, int right_u, int right_v, int screen_pos, char *video, char *bitmap, int u_add, int v_add);
SDWORD isqrt(UDWORD n);
short Get_Angle(int x, int y);
void Rotate_Coordinates(short angle, int *x, int *y);
extern short screen_window_x1, screen_window_x2, screen_window_y1, screen_window_y2;
void Get_Rotated_Pixels(short angle, short width, short height, short *x1, short *y1, short *x2, short *y2, short *x3, short *y3, short *x4, short *y4);
void Draw_Bitmap_Animation_Block(short x1, short y1, short x2, short y2, short x3, short y3, short x4, short y4, char *bitmap, short height, short width);
int Sin(short angle, int length);
int Cos(short angle, int length);
























void Create_Blank_Bitmap(short width, short height, char *bitmap)
{
    Create_Bitmap_Header(width, height, bitmap);

    Set_Memory(bitmap + 16, width * height, 0);

}

void Create_Bitmap_Header(short width, short height, char *bitmap)
{
    animation_header = (struct s_animation_header *)bitmap;

    animation_header->ddx = width;
    animation_header->ddy = height;

    animation_header->current_frame = 0;
    animation_header->total_frames = 1;
    animation_header->repeat_frame = 0;

    animation_header->multi_frame_full_store = 0;
    animation_header->group_count = 0;

    animation_header->mask = 1;

    animation_header->frame_offsets[0] = (char *)16;
}



void Create_Multi_Frame_Blank_Bitmap(short width, short height, char *bitmap, short frames)
{


    Set_Memory(bitmap + 16, width * height * frames, 0);

}

void Create_Multi_Frame_Bitmap_Header(short width, short height, char *bitmap, short frames)
{
    animation_header = (struct s_animation_header *)bitmap;

    animation_header->ddx = width;
    animation_header->ddy = height;

    animation_header->current_frame = 0;
    animation_header->total_frames = 2;
    animation_header->repeat_frame = 0;

    animation_header->multi_frame_full_store = 0;
    animation_header->group_count = 0;

    animation_header->mask = 1;

    animation_header->frame_offsets[0] = (char *)16;
}






int Get_Bitmap_Size(short width, short height)
{
    int length;

    length = width * height + 16;

    length = (length + 3) / 4 * 4;
    return length;
}





void Set_Picture_Glassed(char *bitmap)
{
    animation_header = (struct s_animation_header *)bitmap;
    animation_header->mask = animation_header->mask | 8;
}





void Shear_Bitmap_Y(short x1, short shear1, short x2, short shear2, char *bitmap)
{
    short width, height;
    short x, i;
    long shear_add, shear;
    short current_shear;
    char *bitmap_array;
    char *frame_offset;
    long *frame_offset_table;
    animation_header = (struct s_animation_header *)bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    if (x1 < 0) x1 = 0;
    if (x2 > width) x2 = width;

    if (x1 > x2) { Swap_Short(&x1, &x2); Swap_Short(&shear1, &shear2); }

    shear = shear1 << 16;
    if (x2 == x1) shear_add = 0;
    else shear_add = ((shear2 - shear1) << 16) / (x2 - x1);

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    bitmap_array = frame_offset;

    for (x = x1; x <= x2; x++) {

        current_shear = shear >> 16;

        if (current_shear < 0)
            Shear_Y_Negative(bitmap_array + x, width, current_shear, height);

        if (current_shear > 0)
            Shear_Y_Positive(bitmap_array + x, width, current_shear, height);

        shear += shear_add;
    }
}








void Shear_Array_Bitmap_Y(signed char *shear_array, char *bitmap)
{
    short width, height;
    short x, i;
    long shear_add, shear;
    short current_shear;
    char *bitmap_array;
    char *frame_offset;
    long *frame_offset_table;
    animation_header = (struct s_animation_header *)bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    bitmap_array = frame_offset;

    for (x = 0; x < width; x++) {

        current_shear = shear_array[x];

        if (current_shear < 0)
            Shear_Y_Negative(bitmap_array + x, width, current_shear, height);

        if (current_shear > 0)
            Shear_Y_Positive(bitmap_array + x, width, current_shear, height);
    }
}








void Shear_Bitmap_X(short y1, short shear1, short y2, short shear2, char *bitmap)
{
    short width, height;
    short x, i, y, ypos;
    long shear_add, shear;
    short current_shear;
    char *bitmap_array;
    char *frame_offset;
    long *frame_offset_table;
    animation_header = (struct s_animation_header *)bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    if (y1 < 0) y1 = 0;
    if (y2 > height) y2 = height;

    if (y1 > y2) { Swap_Short(&y1, &y2); Swap_Short(&shear1, &shear2); }

    shear = shear1 << 16;
    if (y2 == y1) shear_add = 0;
    else shear_add = ((shear2 - shear1) << 16) / (y2 - y1);

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    bitmap_array = frame_offset;

    ypos = y1 * width;

    for (y = y1; y <= y2; y++) {

        current_shear = shear >> 16;

        if (current_shear < 0)
            Shear_X_Negative(bitmap_array + ypos, width, current_shear);

        if (current_shear > 0)
            Shear_X_Positive(bitmap_array + ypos, width, current_shear);

        shear += shear_add;
        ypos += width;
    }
}








void Shear_Array_Bitmap_X(signed char *shear_array, char *bitmap)
{
    short width, height;
    short x, i, ypos, y;
    long shear_add, shear;
    short current_shear;
    char *bitmap_array;
    char *frame_offset;
    long *frame_offset_table;
    animation_header = (struct s_animation_header *)bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    bitmap_array = frame_offset;

    ypos = 0;

    for (y = 0; y < height; y++) {

        current_shear = shear_array[y];

        if (current_shear < 0)
            Shear_X_Negative(bitmap_array + ypos, width, current_shear);

        if (current_shear > 0)
            Shear_X_Positive(bitmap_array + ypos, width, current_shear);

        ypos += width;
    }
}






void Flip_Bitmap(char *target_bitmap, char *source_bitmap, short direction)
{
    short width, height;
    short x, i;
    long shear_add, shear;
    short current_shear;
    char *target_frame_offset;
    long *target_frame_offset_table;
    char *source_frame_offset;
    long *source_frame_offset_table;
    char *frame_offset;
    long *frame_offset_table;
    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    if (direction == 0 || direction == 1) {

        if (source_bitmap == target_bitmap)
            Flip_Bitmap_Left_Same(frame_offset, width, height);
        else {

            Create_Bitmap_Header(width, height, target_bitmap);
            Flip_Bitmap_Left_Different(frame_offset, width, height, target_bitmap + 16);
        }

    } else {

        if (source_bitmap == target_bitmap)
            Flip_Bitmap_Down_Same(frame_offset, width, height);
        else {

            Create_Bitmap_Header(width, height, target_bitmap);
            Flip_Bitmap_Down_Different(frame_offset, width, height, target_bitmap + 16);
        }
    }
}








void Copy_Bitmap_To_Bitmap(char *target_bitmap, char *source_bitmap)
{
    short width, height;
    short x, i;
    char *frame_offset;
    long *frame_offset_table;
    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    Create_Bitmap_Header(width, height, target_bitmap);
    Copy_Structure(target_bitmap + 16, frame_offset, width * height);
}










void Screen_Bitmap_Capture(short x1, short y1, short x2, short y2, char *bitmap)
{
    short width, height;
    short x, i;
    long shear_add, shear;
    short current_shear;
    char *frame_offset;
    long *frame_offset_table;

    if (x2 < x1) { Swap_Short(&x1, &x2); Swap_Short(&y1, &y2); }

    width = x2 - x1 + 1;
    height = y2 - y1 + 1;

    Create_Bitmap_Header(width, height, bitmap);

    Capture_Screen_Block(current_video_page + (y1 * screen_pixel_width + x1), width, height, bitmap + 16);

}













void Draw_Bitmap_To_Mouse(short x, short y, char *bitmap, short mouse_entry)
{
    int bitmap_size;
    int pos, screen_pos, line_add;
    short height, width, data_add;
    unsigned char data, screen_data;
    char *frame_offset;
    long *frame_offset_table;
    animation_header = (struct s_animation_header *)bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    if (width + x > 24) {

        data_add = width + x - 24;
        width = 24 - x;

    } else data_add = 0;


    if (height + y > 24) height = 24 - y;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    pos = 0;
    screen_pos = y * 24 + x;
    line_add = 24 - width;

    for (y = 0; y < height; y++) {

        for (x = 0; x < width; x++, ++pos, ++screen_pos) {

            data = frame_offset[pos];
            if (data != 0) mouse_palette->mouse_images[mouse_entry][screen_pos] = data;
        }
        pos += data_add;
        screen_pos += line_add;
    }
}





void Clear_Mouse_Image(short mouse_entry)
{
    int bitmap_size;
    int pos, screen_pos, line_add;
    short height, width, data_add;
    Set_Memory(mouse_palette->mouse_images[mouse_entry], 576, 0);
}










void Scale_Bitmap(char *target_bitmap, char *source_bitmap, short scale_x, short scale_y)
{
    int initial_x_scale, initial_y_scale;
    int pict_x, pict_y, new_x, new_y;
    short width, height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;
    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    new_x = width * scale_x / 100;
    new_y = height * scale_y / 100;

    if (new_x <= 0 || new_y <= 0) {
        Create_Bitmap_Header(1, 1, target_bitmap);
        return;
    }
    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    source_start = frame_offset;

    if (source_bitmap != target_bitmap) {

        Create_Bitmap_Header(new_x, new_y, target_bitmap);
        target_start = target_bitmap + 16;

    } else {
        target_start = source_start;
    }
    initial_x_scale = scale_x;
    initial_y_scale = scale_y;

    if (scale_x < 100 && scale_y > 100) scale_x = 100;
    if (scale_x > 100 && scale_y < 100) scale_y = 100;

    if (scale_x > 100 || scale_y > 100)
        Enlarge_Bitmap(source_start, scale_x, scale_y, target_start, width, height, new_x, new_y);


    if (initial_x_scale > 100) initial_x_scale = 100;
    if (initial_y_scale > 100) initial_y_scale = 100;

    if (initial_x_scale < 100 || initial_y_scale < 100)
        Reduce_Bitmap(source_start, scale_x, scale_y, target_start, width, height, new_x, new_y);


    if (source_bitmap == target_bitmap) {

        animation_header->ddx = new_x;
        animation_header->ddy = new_y;
    }

}





void Vanish_Bitmap(char *target_bitmap, char *source_bitmap, short percent)
{
    short width, height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;


    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    source_start = frame_offset;

    if (source_bitmap != target_bitmap) {

        Create_Bitmap_Header(width, height, target_bitmap);
        target_start = target_bitmap + 16;

    } else {
        target_start = source_start;
    }
    if (percent >= 100) {
        Set_Memory(target_bitmap, width * height, 0);
    } else {

        if (percent == 0) {

            if (source_bitmap != target_bitmap)
                Copy_Structure(target_start, source_start, width * height);

        } else
            Vanish_Bitmap_Pixels(source_start, percent, 0, target_start, width, height);
    }
}










void Outline_Bitmap(char *target_bitmap, char *source_bitmap, short outline_color, short ignore_glass_colors)
{
    short width, height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;



    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    source_start = frame_offset;

    if (source_bitmap != target_bitmap) {

        Create_Bitmap_Header(width, height, target_bitmap);
        target_start = target_bitmap + 16;
        Copy_Bitmap_To_Bitmap(target_bitmap, source_bitmap);

    } else {
        target_start = source_start;
    }
    if (ignore_glass_colors == 0)
        Outline_Bitmap_Pixels(source_start, outline_color, 0, target_start, width, height);
    else
        Outline_Bitmap_Pixels_No_Glass(source_start, outline_color, 0, target_start, width, height);
}






void Bitmap_Aura(char *target_bitmap, char *source_bitmap, short aura_color, char *color_list, short rotation)
{
    short width, height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;



    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    source_start = frame_offset;

    if (source_bitmap != target_bitmap) {

        Create_Bitmap_Header(width, height, target_bitmap);
        target_start = target_bitmap + 16;
        Copy_Bitmap_To_Bitmap(target_bitmap, source_bitmap);

    } else {
        target_start = source_start;
    }
    Bitmap_Aura_Pixels(source_start, aura_color, color_list, target_start, width, height, rotation);
}







void Transpose_Bitmap(char *target_bitmap, char *source_bitmap, short direction)
{
    short width, height;
    short x, i;
    long shear_add, shear;
    short current_shear;
    char *target_frame_offset;
    long *target_frame_offset_table;
    char *source_frame_offset;
    long *source_frame_offset_table;
    char *frame_offset;
    long *frame_offset_table;
    if (source_bitmap == target_bitmap)
        Exit_With_Message("Source/Destination must be different w/transpose");

    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    Create_Blank_Bitmap(height, width, target_bitmap);

    if (direction == 0)
        Transpose_Bitmap_Clockwise(frame_offset, 0, 0, target_bitmap + 16, width, height);
    else
        Transpose_Bitmap_Counter(frame_offset, 0, 0, target_bitmap + 16, width, height);
}







void Tint_Bitmap(char *target_bitmap, char *source_bitmap, short tint_color)
{
    short width, height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;


    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    source_start = frame_offset;

    if (source_bitmap != target_bitmap) {

        Create_Bitmap_Header(width, height, target_bitmap);
        target_start = target_bitmap + 16;
        Copy_Bitmap_To_Bitmap(target_bitmap, source_bitmap);

    } else {
        target_start = source_start;
    }
    Tint_Bitmap_Pixels(source_start, glass_remap_colors[tint_color], 0, target_start, width, height);
}






void Create_Brighten_Bitmap_Palettes(char *palette_seg, signed char *brighten_percent, signed char levels)
{
    int i, j;
    int tint_red, tint_green, tint_blue;
    unsigned char red, green, blue;
    int hue, sat, lum, temp_lum;

    brighten_palette_levels = levels;


    brighten_palette_seg = Allocate_Next_Block(palette_seg, levels * 256 + 4);

    if (brighten_palette_seg == 0)

        Exit_With_Message("Not Enough Space For Brighten Palette Block");




    for (j = 0; j < 256; j++) {


        RGB_To_HLS(current_palette[j][1], current_palette[j][2], current_palette[j][3], &hue, &lum, &sat);


        for (i = 0; i < levels; i++) {

            if (brighten_percent[i] >= 0 && brighten_percent[i] <= 100) {

                temp_lum = lum + brighten_percent[i] * 10 * lum / 1000;

                if (temp_lum > 1000)

                    temp_lum = 1000;


                HLS_To_RGB(hue, temp_lum, sat, &red, &green, &blue);

                brighten_palette_seg[i * 256 + j] = Find_Closest_Color(red, green, blue);

            } else

                Exit_With_Message("Brighten perecnt needs to be between 0 - 100");

        }
        Sound_Update();

    }

}


void Mask_Brighten_Bitmap(int x, int y, char *target_bitmap, char *mask_bitmap, char start_color)
{
    int width, height, mask_line_add, target_line_add, target_x, target_y, mask_x, mask_y;
    int mask_width, mask_height, skip_x, x1, y1, x2, y2;
    short target_width, target_height;
    char *frame_offset;
    long *frame_offset_table;
    char *mask_start, *true_mask_start;
    char *target_start, *true_target_start;



    brighten_start_color = start_color;

    animation_header = (struct s_animation_header *)mask_bitmap;
    mask_width = animation_header->ddx;
    mask_height = animation_header->ddy;
    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    if (x < 0) {

        if ((x < 0 ? -x : x) >= mask_width) return;
    }

    if (y < 0) {

        if ((y < 0 ? -y : y) >= mask_height) return;
    }




    true_mask_start = frame_offset;
    if (x >= 0 && y >= 0) {

        mask_start = frame_offset;

    } else {

        if (x < 0) {

            if (y < 0) {

                mask_start = frame_offset + (-y * mask_width - x);

            } else {

                mask_start = frame_offset - x;
            }

        } else {

            mask_start = frame_offset + -y * mask_width;
        }
    }


    animation_header = (struct s_animation_header *)target_bitmap;
    target_width = animation_header->ddx;
    target_height = animation_header->ddy;
    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    true_target_start = frame_offset;

    if (y > target_height || x > target_width) {

        return;
    }

    if (x < 0 && y < 0) {

        target_start = frame_offset;

    } else {

        if (x >= 0) {

            if (y >= 0) {

                target_start = frame_offset + (target_width * y + x);

            } else {

                target_start = frame_offset + x;
            }

        } else {

            target_start = frame_offset + target_width * y;
        }
    }

    if (x < 0)

        skip_x = -x;

    else

        skip_x = 0;


    if (x + mask_width > target_width)

        skip_x += x + mask_width - target_width;


    mask_line_add = skip_x;

    if (x >= 0)

        skip_x = x;

    else

        skip_x = 0;


    if (x + mask_width < target_width)

        skip_x += target_width - x - mask_width;


    target_line_add = skip_x;

    if (x < 0)

        x1 = 0;

    else

        x1 = x;

    if (x + mask_width < target_width)

        x2 = x + mask_width;

    else

        x2 = target_width;


    width = x2 - x1;

    if (y < 0)

        y1 = 0;

    else

        y1 = y;

    if (y + mask_width < target_height)

        y2 = y + mask_height;

    else

        y2 = target_height;


    height = y2 - y1;

    if (mask_start < true_mask_start)

        mask_start = true_mask_start;

    if (target_start < true_target_start)

        target_start = true_target_start;

    Mask_Brighten_Bitmap_Pixels(mask_start, mask_line_add, target_line_add, target_start, width, height);

}





void Darken_Bitmap(char *target_bitmap, char *source_bitmap)
{
    short width, height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;


    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    source_start = frame_offset;

    if (source_bitmap != target_bitmap) {

        Create_Bitmap_Header(width, height, target_bitmap);
        target_start = target_bitmap + 16;
        Copy_Bitmap_To_Bitmap(target_bitmap, source_bitmap);

    } else {
        target_start = source_start;
    }
    Tint_Bitmap_Pixels(source_start, glass_remap_colors[0], 0, target_start, width, height);
}







void Jumble_Bitmap(char *target_bitmap, char *source_bitmap, short percent, short range)
{
    short width, height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;
    UDWORD saved_seed;


    saved_seed = Get_Random_Seed();

    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    source_start = frame_offset;

    if (source_bitmap != target_bitmap) {

        Create_Bitmap_Header(width, height, target_bitmap);
        target_start = target_bitmap + 16;
        Copy_Bitmap_To_Bitmap(target_bitmap, source_bitmap);

    } else {
        target_start = source_start;
    }
    Jumble_Bitmap_Pixels(source_start, range, percent, target_start, width, height);
    Set_Random_Seed(saved_seed);
}






void Mask_Out_Bitmap_With_Bitmap(int x, int y, char *target_bitmap, char *mask_bitmap, short inverse_flag)
{
    int width, height, mask_line_add, target_line_add, target_x, target_y, mask_x, mask_y;
    int mask_width, mask_height, skip_x, x1, y1, x2, y2;
    short target_width, target_height;
    char *frame_offset;
    long *frame_offset_table;
    char *mask_start, *true_mask_start;
    char *target_start, *true_target_start;




    animation_header = (struct s_animation_header *)mask_bitmap;
    mask_width = animation_header->ddx;
    mask_height = animation_header->ddy;
    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];



    true_mask_start = frame_offset;
    if (x >= 0 && y >= 0) {

        mask_start = frame_offset;

    } else {

        if (x < 0) {

            if (y < 0) {

                mask_start = frame_offset + (-y * mask_width - x);

            } else {

                mask_start = frame_offset - x;
            }

        } else {

            mask_start = frame_offset + -y * mask_width;
        }
    }


    animation_header = (struct s_animation_header *)target_bitmap;
    target_width = animation_header->ddx;
    target_height = animation_header->ddy;
    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    true_target_start = frame_offset;

    if (y > target_height || x > target_width) {

        return;
    }

    if (x < 0 && y < 0) {

        target_start = frame_offset;

    } else {

        if (x >= 0) {

            if (y >= 0) {

                target_start = frame_offset + (target_width * y + x);

            } else {

                target_start = frame_offset + x;
            }

        } else {

            target_start = frame_offset + target_width * y;
        }
    }

    if (x < 0)

        skip_x = -x;

    else

        skip_x = 0;


    if (x + mask_width > target_width)

        skip_x += x + mask_width - target_width;


    mask_line_add = skip_x;

    if (x >= 0)

        skip_x = x;

    else

        skip_x = 0;


    if (x + mask_width < target_width)

        skip_x += target_width - x - mask_width;


    target_line_add = skip_x;

    if (x < 0)

        x1 = 0;

    else

        x1 = x;

    if (x + mask_width < target_width)

        x2 = x + mask_width;

    else

        x2 = target_width;


    width = x2 - x1;

    if (y < 0)

        y1 = 0;

    else

        y1 = y;

    if (y + mask_width < target_height)

        y2 = y + mask_height;

    else

        y2 = target_height;


    height = y2 - y1;

    if (inverse_flag == 1) {

        if (mask_start < true_mask_start)

            mask_start = true_mask_start;


        if (target_start < true_target_start)

            target_start = true_target_start;

        Mask_Bitmap_Pixels_Inverse(mask_start, mask_line_add, target_line_add, target_start, width, height);

    } else {

        if (mask_start < true_mask_start)

            mask_start = true_mask_start;

        if (target_start < true_target_start)

            target_start = true_target_start;

        Mask_Bitmap_Pixels(mask_start, mask_line_add, target_line_add, target_start, width, height);
    }
}








void Mask_Out_Colors(char *source_bitmap, short start_color, short end_color)
{
    short width, height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;


    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    source_start = frame_offset;

    Mask_Bitmap_Colors_Pixels(source_start, start_color, end_color, 0, width, height);
}








void Interlace_Gray_Scale_Bitmap(char *source_bitmap, short color_start, short color_count, char *color_array1, char *color_array2, short inverse_flag)
{
    int y, pos, line_add, center_columns, start_x, end_x, x, i;
    unsigned int long_color, start_mask, end_mask, start_color, end_color, column_mask, value;
    unsigned int *long_current_video_page;
    int start_width, center_width, end_width, line_start, column_height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;
    short width, height;



    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    source_start = frame_offset;
    palette_color_list = graphics_buffer;

    Establish_Color_Gradient(color_count, inverse_flag);

    for (i = 0; i < 256; i++)
        palette_color_list[i + 256] = color_array1[palette_color_list[i]];
    Gray_Scale_Fill_Pixels(source_start, palette_color_list + 256, width, width, height / 2);

    for (i = 0; i < 256; i++)
        palette_color_list[i + 256] = color_array2[palette_color_list[i]];
    Gray_Scale_Fill_Pixels(source_start + width, palette_color_list + 256, width, width, height / 2 + (height & 1));
}






void Gray_Scale_Bitmap(char *source_bitmap, short color_start, short color_count, char *color_array, short inverse_flag)
{
    int y, pos, line_add, center_columns, start_x, end_x, x, i;
    unsigned int long_color, start_mask, end_mask, start_color, end_color, column_mask, value;
    unsigned int *long_current_video_page;
    int start_width, center_width, end_width, line_start, column_height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;
    short width, height;



    animation_header = (struct s_animation_header *)source_bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    source_start = frame_offset;
    palette_color_list = graphics_buffer;

    Establish_Color_Gradient(color_count, inverse_flag);
    for (i = 0; i < 256; i++)
        palette_color_list[i] = color_array[palette_color_list[i]];

    Gray_Scale_Fill_Pixels(source_start, palette_color_list, width, width, height);
}









void Draw_Picture_To_Bitmap(char *destination_bitmap, char *source_picture)
{
    int y, pos, line_add, center_columns, start_x, end_x, x, i, frame_num;
    unsigned int long_color, start_mask, end_mask, start_color, end_color, column_mask, value;
    unsigned int *long_current_video_page;
    int start_width, center_width, end_width, line_start, column_height;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;
    short width, height, frame_start;
    int bitmap_size, screen_pos, screen_start, buffer_pos, buffer_pos_word, packet_end;
    short data_count, skip_count, store_type, line_skip;
    unsigned long data;
    unsigned short *frame_data_word;


    animation_header = (struct s_animation_header *)source_picture;
    width = animation_header->ddx;
    height = animation_header->ddy;

    Create_Blank_Bitmap(width, height, destination_bitmap);

    animation_header = (struct s_animation_header *)source_picture;

    if ((animation_header->mask & 3) == 1) {

        frame_offset_table = (long *)animation_header->frame_offsets;

        frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


        source_start = frame_offset;
        target_start = destination_bitmap + 16;

        Copy_Structure(target_start, source_start, width * height);

    } else {

        if (animation_header->multi_frame_full_store == 0) frame_start = 0;
        else

            frame_start = animation_header->current_frame / (short)animation_header->multi_frame_full_store * (short)animation_header->multi_frame_full_store;




        for (frame_num = frame_start; frame_num <= animation_header->current_frame; frame_num++) {

            frame_offset_table = (long *)animation_header->frame_offsets;

            frame_offset = (char *)animation_header + frame_offset_table[frame_num];


            source_start = frame_offset;
            target_start = destination_bitmap + 16;

            frame_data_word = (unsigned short *)source_start;

            store_type = frame_data_word[0];
            y = frame_data_word[1];
            screen_start = y * width;
            screen_pos = screen_start;

            buffer_pos_word = 2;

            while (y < height) {

                data_count = frame_data_word[buffer_pos_word];
                skip_count = frame_data_word[buffer_pos_word + 1];

                buffer_pos_word += 2;

                if (data_count == 0) {

                    y += skip_count;
                    screen_start += skip_count * width;
                    screen_pos = screen_start;

                } else {

                    screen_pos += skip_count;
                    buffer_pos = buffer_pos_word + buffer_pos_word;
                    packet_end = screen_pos + data_count;

                    while (screen_pos < packet_end) {

                        *(target_start + screen_pos) = *(source_start + buffer_pos);
                        ++buffer_pos;
                        ++screen_pos;
                    }
                    buffer_pos_word += (data_count + 1) / 2;
                }
            }
        }
    }
}









void Add_Picture_To_Bitmap(short xx, short yy, char *source_picture, char *destination_bitmap)
{
    int y, pos, line_add, center_columns, start_x, end_x, x, i, frame_num, max_width, max_height;
    unsigned int long_color, start_mask, end_mask, start_color, end_color, column_mask, value;
    unsigned int *long_current_video_page;
    int start_width, center_width, end_width, line_start, column_height, screen_line_start, screen_line_end;
    char *frame_offset;
    long *frame_offset_table;
    char *source_start, *target_start;
    short width, height;
    int bitmap_size, screen_pos, screen_start, buffer_pos, buffer_pos_word, screen_line_add, packet_end, buffer_add, skip_add, clipped_count;
    short data_count, skip_count, store_type, line_skip, x1, y1, x2, y2;
    unsigned long data;
    unsigned short *frame_data_word;
    short xx1, yy1, skip_x, skip_y, start_y, actual_width, actual_height;




    animation_header = (struct s_animation_header *)destination_bitmap;
    max_width = animation_header->ddx;
    max_height = animation_header->ddy;
    if ((animation_header->mask & 3) != 1)
        Exit_With_Message("Add_Picture_To_Bitmap targetmust be a bitmap.");

    animation_header = (struct s_animation_header *)source_picture;
    width = animation_header->ddx;
    height = animation_header->ddy;

    x1 = xx;
    y1 = yy;
    x2 = xx + width - 1;
    y2 = yy + height - 1;

    if (x1 >= max_width || y1 >= max_height || x2 < 0 || y2 < 0) {
        return;
    }
    frame_offset_table = (long *)animation_header->frame_offsets;


    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    if (x1 >= 0) {

        skip_x = 0;
        start_x = x1;

    } else {

        skip_x = -x1;
        start_x = 0;
    }

    if (y1 >= 0) {

        skip_y = 0;
        start_y = y1;

    } else {

        skip_y = -y1;
        start_y = 0;
    }

    if (x2 < max_width - 1)
        actual_width = x2 - start_x + 1;
    else
        actual_width = max_width - 1 - start_x + 1;

    if (y2 < max_height - 1)
        actual_height = y2 - start_y + 1;
    else
        actual_height = max_height - 1 - start_y + 1;

    if ((animation_header->mask & 3) == 1) {

        source_start = frame_offset;
        target_start = destination_bitmap + 16;

        buffer_pos = skip_x + skip_y * width;
        buffer_add = width - actual_width;

        screen_line_add = max_width - actual_width;
        screen_pos = start_y * max_width + start_x;

        for (y = 0; y < actual_height; y++) {

            for (x = 0; x < actual_width; x++, ++buffer_pos, ++screen_pos) {
                data = source_start[buffer_pos]; if (data != 0)
                    target_start[screen_pos] = data; }
            buffer_pos += buffer_add;
            screen_pos += screen_line_add;
        }

    } else {

        frame_offset_table = (long *)animation_header->frame_offsets;

        frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


        source_start = frame_offset;
        target_start = destination_bitmap + 16;

        frame_data_word = (unsigned short *)source_start;

        buffer_pos = skip_x + skip_y * width;
        buffer_add = width - actual_width;

        screen_line_add = max_width - actual_width;

        store_type = frame_data_word[0];
        y = frame_data_word[1];

        screen_start = max_width * start_y + x1;
        screen_pos = screen_start;

        buffer_pos_word = 2;

        while (y < skip_y) {

            data_count = frame_data_word[buffer_pos_word];

            if (data_count == 0) y += frame_data_word[buffer_pos_word + 1];
            else buffer_pos_word += (data_count + 1) / 2;

            buffer_pos_word += 2;
        }

        if (y > skip_y) {

            screen_start += (y - skip_y) * max_width;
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
                screen_start += skip_count * max_width;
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
                        if (data_count < skip_add) skip_add = data_count;

                        buffer_pos += skip_add;
                        screen_pos += skip_add;
                    }

                    clipped_count = screen_line_end - screen_pos;

                    if (screen_pos + clipped_count >= packet_end)
                        clipped_count = packet_end - screen_pos;

                    packet_end = screen_pos + clipped_count;

                    while (screen_pos < packet_end) {

                        *(target_start + screen_pos) = *(source_start + buffer_pos);
                        ++buffer_pos;
                        ++screen_pos;
                    }
                }

                buffer_pos_word += (data_count + 1) / 2;
            }
        }
    }
}







void Draw_Bitmap_Rotated(short x1, short y1, short angle, char *bitmap)
{
    short x2, y2, x3, y3, x4, y4;
    short ddy, ddx, i, j, temp;
    short height, width;
    animation_header = (struct s_animation_header *)bitmap;
    width = animation_header->ddx;
    height = animation_header->ddy;

    Get_Rotated_Pixels(angle, width, height, &x1, &y1, &x2, &y2, &x3, &y3, &x4, &y4);

    Draw_Bitmap_Animation_Block(x1, y1, x2, y2, x3, y3, x4, y4, bitmap + 16, height, width);

}

void Get_Rotated_Pixels(short angle, short width, short height, short *x1, short *y1, short *x2, short *y2, short *x3, short *y3, short *x4, short *y4)
{
    short xr, yr, ddx, ddy, true_angle, cos_mult, sin_mult, xold;




    xr = *x1 + width / 2;
    yr = height / 2 + *y1;

    *x2 = *x1 + width - 1;
    *y2 = *y1;

    *x3 = *x1 + width - 1;
    *y3 = *y1 + height - 1;

    *x4 = *x1;
    *y4 = *y1 + height - 1;

    xold = *x1;
    *x1 = xr + Cos(angle, *x1 - xr) - Sin(angle, *y1 - yr);
    *y1 = yr + Cos(angle, *y1 - yr) + Sin(angle, xold - xr);


    xold = *x2;
    *x2 = xr + Cos(angle, *x2 - xr) - Sin(angle, *y2 - yr);
    *y2 = yr + Cos(angle, *y2 - yr) + Sin(angle, xold - xr);

    xold = *x3;
    *x3 = xr + Cos(angle, *x3 - xr) - Sin(angle, *y3 - yr);
    *y3 = yr + Cos(angle, *y3 - yr) + Sin(angle, xold - xr);

    xold = *x4;
    *x4 = xr + Cos(angle, *x4 - xr) - Sin(angle, *y4 - yr);
    *y4 = yr + Cos(angle, *y4 - yr) + Sin(angle, xold - xr);
}













































void Draw_Bitmap_Line(SWORD x1, SWORD y1, SWORD x2, SWORD y2, UBYTE *image)
{
    int i, j, rx, ry;
    SDWORD cx, cy, sx1, sy1, sx2, sy2;
    SDWORD bx1, by1, bx2, by2;
    SDWORD nx1, nx2, theta;
    UBYTE *target, *dst;
    SDWORD new_width, scale_percentage;
    struct s_animation_header *hdr;
    UBYTE *frame_offset_table, *src;
    UBYTE temp;
    BOOL glassing;
    bx1 = 639;
    by1 = 479;
    bx2 = 0;
    by2 = 0;




    dst = (UBYTE *)current_video_page;
    new_width = isqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));

    hdr = (struct s_animation_header *)image;
    frame_offset_table = image + 12;
    src = image + frame_offset_table[hdr->current_frame];

    glassing = hdr->mask & 8;

    if (x1 == x2 && y1 == y2) {

        return;
    }

    cx = (x1 + x2) / 2;
    cy = (y1 + y2) / 2;

    sx1 = cx - hdr->ddx / 2;
    sy1 = cy - hdr->ddy / 2;
    sx2 = cx + hdr->ddx / 2;
    sy2 = cy + hdr->ddy / 2;

    while (sx2 - sx1 >= hdr->ddx)
        sx2--;

    while (sy2 - sy1 >= hdr->ddy)
        sy2--;

    theta = -Get_Angle(x2 - x1, y2 - y1);

    nx1 = sx1 - (new_width - hdr->ddx) / 2;
    nx2 = sx2 + (new_width - hdr->ddx) / 2;

    scale_percentage = new_width * 100 / hdr->ddx;

    i = nx1 - cx;
    j = sy1 - cy;
    Rotate_Coordinates(theta, &i, &j);
    i += cx;
    j += cy;
    if (i < bx1)
        bx1 = i;
    if (j < by1)
        by1 = j;
    if (i > bx2)
        bx2 = i;
    if (j > by2)
        by2 = j;

    i = nx1 - cx;
    j = sy2 - cy;
    Rotate_Coordinates(theta, &i, &j);
    i += cx;
    j += cy;
    if (i < bx1)
        bx1 = i;
    if (j < by1)
        by1 = j;
    if (i > bx2)
        bx2 = i;
    if (j > by2)
        by2 = j;

    i = nx2 - cx;
    j = sy1 - cy;
    Rotate_Coordinates(theta, &i, &j);
    i += cx;
    j += cy;
    if (i < bx1)
        bx1 = i;
    if (j < by1)
        by1 = j;
    if (i > bx2)
        bx2 = i;
    if (j > by2)
        by2 = j;

    i = nx2 - cx;
    j = sy2 - cy;
    Rotate_Coordinates(theta, &i, &j);
    i += cx;
    j += cy;
    if (i < bx1)
        bx1 = i;
    if (j < by1)
        by1 = j;
    if (i > bx2)
        bx2 = i;
    if (j > by2)
        by2 = j;

    i = nx1 - cx;
    j = sy1 - cy;
    Rotate_Coordinates(-theta, &i, &j);
    i += cx;
    j += cy;
    if (i < bx1)
        bx1 = i;
    if (j < by1)
        by1 = j;
    if (i > bx2)
        bx2 = i;
    if (j > by2)
        by2 = j;

    i = nx1 - cx;
    j = sy2 - cy;
    Rotate_Coordinates(-theta, &i, &j);
    i += cx;
    j += cy;
    if (i < bx1)
        bx1 = i;
    if (j < by1)
        by1 = j;
    if (i > bx2)
        bx2 = i;
    if (j > by2)
        by2 = j;

    i = nx2 - cx;
    j = sy1 - cy;
    Rotate_Coordinates(-theta, &i, &j);
    i += cx;
    j += cy;
    if (i < bx1)
        bx1 = i;
    if (j < by1)
        by1 = j;
    if (i > bx2)
        bx2 = i;
    if (j > by2)
        by2 = j;

    i = nx2 - cx;
    j = sy2 - cy;
    Rotate_Coordinates(-theta, &i, &j);
    i += cx;
    j += cy;
    if (i < bx1)
        bx1 = i;
    if (j < by1)
        by1 = j;
    if (i > bx2)
        bx2 = i;
    if (j > by2)
        by2 = j;

    bx1 = bx1 > screen_window_x1 ? bx1 : screen_window_x1;
    by1 = by1 > screen_window_y1 ? by1 : screen_window_y1;
    bx2 = bx2 < screen_window_x2 ? bx2 : screen_window_x2;
    by2 = by2 < screen_window_y2 ? by2 : screen_window_y2;

    Add_Square_To_Scan_List(bx1, by1, bx2, by2);

    if (!glassing) {

        for (j = by1; j <= by2; j++) {
            for (i = bx1; i <= bx2; i++) {

                rx = i - cx;
                ry = j - cy;
                Rotate_Coordinates(theta, &rx, &ry);
                rx += cx;
                ry += cy;
                if (rx >= nx1 && rx <= nx2 && ry >= sy1 && ry <= sy2) {

                    rx = cx + (rx - cx) * 100 / scale_percentage;
                    temp = *(src + (ry - sy1) * hdr->ddx + rx - sx1);
                    if (temp != 0)
                        *(dst + j * 640 + i) = temp;
                }
            } }

    } else {

        for (j = by1; j <= by2; j++) {
            for (i = bx1; i <= bx2; i++) {

                rx = i - cx;
                ry = j - cy;
                Rotate_Coordinates(theta, &rx, &ry);
                rx += cx;
                ry += cy;
                if (rx >= nx1 && rx <= nx2 && ry >= sy1 && ry <= sy2) {

                    rx = cx + (rx - cx) * 100 / scale_percentage;
                    temp = *(src + (ry - sy1) * hdr->ddx + rx - sx1);
                    if (temp != 0) {

                        if (temp < 240)
                            *(dst + j * 640 + i) = temp;
                        else {

                            target = dst + j * 640 + i;
                            *target = glass_remap_colors[temp - 240][*target];
                        }
                    }
                }
            } }
    }
}


void Draw_Bitmap_Animation_Block(short x1, short y1, short x2, short y2, short x3, short y3, short x4, short y4, char *bitmap, short bitmap_height, short bitmap_width)
{
    short x[4], y[4], u[4], v[4];
    short i, j;
    short scan_line_height;
    short min_x, min_y, max_x, max_y;


    min_x = x1;
    max_x = x1;
    if (x2 < min_x) min_x = x2;
    if (x2 > max_x) max_x = x2;
    if (x3 < min_x) min_x = x3;
    if (x3 > max_x) max_x = x3;
    if (x4 < min_x) min_x = x4;
    if (x4 > max_x) max_x = x4;

    min_y = y1;
    max_y = y1;
    if (y2 < min_y) min_y = y2;
    if (y2 > max_y) max_y = y2;
    if (y3 < min_y) min_y = y3;
    if (y3 > max_y) max_y = y3;
    if (y4 < min_y) min_y = y4;
    if (y4 > max_y) max_y = y4;

    if (min_x < screen_window_x1) min_x = screen_window_x1;
    if (max_x > screen_window_x2) max_x = screen_window_x2;
    if (min_y < screen_window_y1) min_y = screen_window_y1;
    if (max_y > screen_window_y2) max_y = screen_window_y2;

    if (screen_refresh_flag >= 2)
        Add_Square_To_Scan_List(min_x, min_y, max_x, max_y);


    x[0] = x1; y[0] = y1; u[0] = 0; v[0] = 0;
    x[1] = x2; y[1] = y2; u[1] = bitmap_width - 1; v[1] = 0;
    x[2] = x3; y[2] = y3; u[2] = bitmap_width - 1; v[2] = bitmap_height - 1;
    x[3] = x4; y[3] = y4; u[3] = 0; v[3] = bitmap_height - 1;



    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {

            if (y[j + 1] < y[j]) {

                Swap_Short(&y[j + 1], &y[j]);
                Swap_Short(&x[j + 1], &x[j]);
                Swap_Short(&u[j + 1], &u[j]);
                Swap_Short(&v[j + 1], &v[j]);

            } else {

                if (y[j + 1] == y[j]) {

                    if (x[j + 1] < x[j]) {

                        Swap_Short(&y[j + 1], &y[j]);
                        Swap_Short(&x[j + 1], &x[j]);
                        Swap_Short(&u[j + 1], &u[j]);
                        Swap_Short(&v[j + 1], &v[j]);
                    }
                }
            }
        } }

    if (y[0] == y[1]) {

        Form_Texture_Map_Edge_List(0, 2, 1, 3, y[0], x, y, u, v);
        scan_line_height = y[3] - y[1] + 1;
        Texture_Map_Block(screen_pixel_width, current_video_page, scan_line_height, y[0], bitmap, bitmap_width);


    } else {

        if (y[1] == y[2]) {

            Form_Texture_Map_Edge_List(0, 1, 0, 2, y[0], x, y, u, v);
            scan_line_height = y[1] - y[0] + 1;
            Texture_Map_Block(screen_pixel_width, current_video_page, scan_line_height, y[0], bitmap, bitmap_width);


            Form_Texture_Map_Edge_List(1, 3, 2, 3, y[1], x, y, u, v);
            scan_line_height = y[3] - y[1] + 1;
            Texture_Map_Block(screen_pixel_width, current_video_page, scan_line_height, y[1], bitmap, bitmap_width);


        } else {

            Form_Texture_Map_Edge_List(0, 1, 0, 2, y[0], x, y, u, v);
            scan_line_height = y[1] - y[0] + 1;
            Texture_Map_Block(screen_pixel_width, current_video_page, scan_line_height, y[0], bitmap, bitmap_width);


            Form_Texture_Map_Edge_List(1, 3, 0, 2, y[1], x, y, u, v);
            scan_line_height = y[2] - y[1] + 1;
            Texture_Map_Block(screen_pixel_width, current_video_page, scan_line_height, y[1], bitmap, bitmap_width);


            Form_Texture_Map_Edge_List(1, 3, 2, 3, y[2], x, y, u, v);
            scan_line_height = y[3] - y[2] + 1;
            Texture_Map_Block(screen_pixel_width, current_video_page, scan_line_height, y[2], bitmap, bitmap_width);
        }
    }

}


void Form_Texture_Map_Edge_List(short edge1_start_vertice, short edge1_end_vertice, short edge2_start_vertice, short edge2_end_vertice, short y_start, short *x, short *y, short *u, short *v)
{
    int left_height, right_height;
    int i;



    if (edge1_start_vertice != edge2_start_vertice) {

        if (x[edge2_start_vertice] < x[edge1_start_vertice]) {

            Swap_Short(&edge1_start_vertice, &edge2_start_vertice);
            Swap_Short(&edge1_end_vertice, &edge2_end_vertice);
        }

    } else {

        if (x[edge2_end_vertice] < x[edge1_end_vertice]) {

            Swap_Short(&edge1_start_vertice, &edge2_start_vertice);
            Swap_Short(&edge1_end_vertice, &edge2_end_vertice);
        }
    }


    left_height = y[edge1_end_vertice] - y[edge1_start_vertice];
    left_edge_u_add = ((u[edge1_end_vertice] - u[edge1_start_vertice]) << 16) / left_height;
    left_edge_v_add = ((v[edge1_end_vertice] - v[edge1_start_vertice]) << 16) / left_height;
    left_edge_x_add = ((x[edge1_end_vertice] - x[edge1_start_vertice]) << 16) / left_height;

    if (y[edge1_start_vertice] == y_start) {

        left_edge_u_start = u[edge1_start_vertice];
        left_edge_v_start = v[edge1_start_vertice];
        left_edge_x_start = x[edge1_start_vertice];

    } else {

        left_edge_u_start = ((u[edge1_start_vertice] << 16) + (y_start - y[edge1_start_vertice]) * left_edge_u_add) >> 16;
        left_edge_v_start = ((v[edge1_start_vertice] << 16) + (y_start - y[edge1_start_vertice]) * left_edge_v_add) >> 16;
        left_edge_x_start = ((x[edge1_start_vertice] << 16) + (y_start - y[edge1_start_vertice]) * left_edge_x_add) >> 16;
    }

    right_height = y[edge2_end_vertice] - y[edge2_start_vertice];
    right_edge_u_add = ((u[edge2_end_vertice] - u[edge2_start_vertice]) << 16) / right_height;
    right_edge_v_add = ((v[edge2_end_vertice] - v[edge2_start_vertice]) << 16) / right_height;
    right_edge_x_add = ((x[edge2_end_vertice] - x[edge2_start_vertice]) << 16) / right_height;

    if (y[edge2_start_vertice] == y_start) {

        right_edge_u_start = u[edge2_start_vertice];
        right_edge_v_start = v[edge2_start_vertice];
        right_edge_x_start = x[edge2_start_vertice];

    } else {

        right_edge_u_start = ((u[edge2_start_vertice] << 16) + (y_start - y[edge2_start_vertice]) * right_edge_u_add) >> 16;
        right_edge_v_start = ((v[edge2_start_vertice] << 16) + (y_start - y[edge2_start_vertice]) * right_edge_v_add) >> 16;
        right_edge_x_start = ((x[edge2_start_vertice] << 16) + (y_start - y[edge2_start_vertice]) * right_edge_x_add) >> 16;
    }
































}



void Texture_Map_Block(short screen_width, char *video, short scan_line_height, short y_start, char *bitmap, short bitmap_width)
{
    short y, x, width, i, skip_x, skip_y, start_x;
    int screen_pos, old_screen_pos;
    int left_x, right_x, left_u, left_v, right_u, right_v;
    int left_u_skip, left_v_skip, u_add, v_add;

    screen_pos = y_start * screen_width + left_edge_x_start;

    left_x = 0;
    right_x = (right_edge_x_start - left_edge_x_start) << 16;

    left_u = left_edge_u_start << 16;
    left_v = left_edge_v_start << 16;

    right_u = (right_edge_u_start << 16) + 32000;
    right_v = (right_edge_v_start << 16) + 32000;

    if (clipping_flag == 0) {

        for (y = 0; y < scan_line_height; y++) {

            old_screen_pos = screen_pos;
            screen_pos += left_x >> 16;

            width = (short)((right_x - left_x) >> 16) + 1;

            if (width == 1) {

                u_add = 0;
                v_add = 0;

            } else {

                u_add = (right_u - left_u) / (width - 1);
                v_add = (right_v - left_v) / (width - 1);
            }

            Line_Texture_Map(width, bitmap_width, left_u, left_v, right_u, right_v, screen_pos, video, bitmap, u_add, v_add);


            left_x += left_edge_x_add;
            right_x += right_edge_x_add;

            left_u += left_edge_u_add;
            right_u += right_edge_u_add;

            left_v += left_edge_v_add;
            right_v += right_edge_v_add;

            screen_pos = old_screen_pos + screen_width;
        }

    } else {

        if (y_start < screen_window_y1) skip_y = screen_window_y1 - y_start;
        else skip_y = 0;

        if (y_start + scan_line_height > screen_window_y2)
            scan_line_height = screen_window_y2 - y_start;

        for (y = 0; y < scan_line_height; y++) {

            old_screen_pos = screen_pos;
            screen_pos += left_x >> 16;

            width = (short)((right_x - left_x) >> 16) + 1;

            if (y >= skip_y) {


                start_x = ((left_edge_x_start << 16) + left_x) >> 16;

                if (start_x < screen_window_x1) skip_x = screen_window_x1 - start_x;
                else skip_x = 0;

                if (width == 1) {

                    u_add = 0;
                    v_add = 0;

                } else {

                    u_add = (right_u - left_u) / (width - 1);
                    v_add = (right_v - left_v) / (width - 1);
                }

                if (start_x + width > screen_window_x2)
                    width = screen_window_x2 - start_x;

                width -= skip_x;
                left_u_skip = u_add * skip_x;
                left_v_skip = v_add * skip_x;

                if (width > 0)
                    Line_Texture_Map(width, bitmap_width, left_u + left_u_skip, left_v + left_v_skip, right_u, right_v, screen_pos + skip_x, video, bitmap, u_add, v_add);
            }


            left_x += left_edge_x_add;
            right_x += right_edge_x_add;

            left_u += left_edge_u_add;
            right_u += right_edge_u_add;

            left_v += left_edge_v_add;
            right_v += right_edge_v_add;

            screen_pos = old_screen_pos + screen_width;
        }
    }
}


void Get_Bitmap_Actual_Size(char *bitmap_addr, short *x1, short *y1, short *width, short *height)
{
    int length;
    short bitmap_height, bitmap_width, y2, x2, x, y, offset;
    char *bitmap;


    animation_header = (struct s_animation_header *)bitmap_addr;
    bitmap_width = animation_header->ddx;
    bitmap_height = animation_header->ddy;

    length = bitmap_height * bitmap_width;
    bitmap = bitmap_addr + 16;

    *x1 = 1000; *y1 = 1000; x2 = 0; y2 = 0;

    offset = 0;

    for (y = 0; y < bitmap_height; y++) {
        for (x = 0; x < bitmap_width; x++) {

            if (bitmap[offset] != 0) {

                if (x < *x1) *x1 = x;
                if (y < *y1) *y1 = y;

                if (x2 < x) x2 = x;
                if (y2 < y) y2 = y;
            }
            ++offset;
        } }

    *height = y2 - *y1 + 1;
    *width = x2 - *x1 + 1;
}




void Line_Texture_Map(short width, short bitmap_width, int left_u, int left_v, int right_u, int right_v, int screen_pos, char *video, char *bitmap, int u_add, int v_add)
{
    int u_pos, v_pos, bitmap_pos;
    short x;



    if (u_add >= 0)
        u_pos = left_u & 0xffff;
    else
        u_pos = 0x10000 - (left_u & 0xffff);

    if (v_add >= 0)
        v_pos = left_v & 0xffff;
    else
        v_pos = 0x10000 - (left_v & 0xffff);

    bitmap_pos = (left_u >> 16) + (left_v >> 16) * bitmap_width;



























































    if (u_add < 0) {

        u_add = -u_add;

        if (v_add < 0) {

            v_add = -v_add;

            Texture_Map_Pixels_NUNV(v_pos, u_pos, bitmap + bitmap_pos, width, u_add, v_add, video + screen_pos, bitmap_width);





















        } else {

            Texture_Map_Pixels_NUPV(v_pos, u_pos, bitmap + bitmap_pos, width, u_add, v_add, video + screen_pos, bitmap_width);
        }




















    } else {

        if (v_add < 0) {

            v_add = -v_add;

            Texture_Map_Pixels_PUNV(v_pos, u_pos, bitmap + bitmap_pos, width, u_add, v_add, video + screen_pos, bitmap_width);




















        } else {

            Texture_Map_Pixels_PUPV(v_pos, u_pos, bitmap + bitmap_pos, width, u_add, v_add, video + screen_pos, bitmap_width);
        }
    }






































}

char Get_Bitmap_Pixel(char *bitmap, short x, short y)
{
    short width;
    char *frame_offset;
    long *frame_offset_table;

    animation_header = (struct s_animation_header *)bitmap;
    width = animation_header->ddx;

    frame_offset_table = (long *)animation_header->frame_offsets;

    frame_offset = (char *)animation_header + frame_offset_table[animation_header->current_frame];


    return frame_offset[y * width + x];
}
