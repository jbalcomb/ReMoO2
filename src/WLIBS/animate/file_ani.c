#include <stdio.h>
#include "..\wsimtex.h"
#include "..\video.h"
#include "..\ani_head.h"

/* F:\WLIBS\animate\file_ani.c - animations played straight from an LBX file: Open_File_Animation reads the LBX
   index and the entry's animation header into io_buffer, and each Draw_* call seeks to the current frame, reads
   it into file_animation_buffer (the back page by default) and draws it, then advances the frame. The Multi_
   variants keep up to three such animations, their headers 2730 bytes apart in io_buffer.
   Names Simtex's (debug info); layout ours. */

struct struct_lbx_header {
    short entries;
    unsigned short magic_number;
    short file_type;
    short dummy;
    long offsets[511];
};

extern char *io_buffer;
extern char *back_page_buffer;
extern char secondary_drive_path[50];
extern int screen_refresh_flag;
extern short copy_to_on_page_flag;

long file_animation_length;
char multi_file_animation_names[3][12];
FILE *file_animation_fptr_multi[3];
struct struct_lbx_header *file_lbx_header;
struct s_animation_header *file_animation_header;
char *file_animation_buffer;
long file_animation_start;
long file_animation_end_multi[3];
FILE *file_animation_fptr;
long file_animation_length_multi[3];
long file_animation_start_multi[3];
long file_animation_end;
short file_animation_opened_flag = 0;
short file_animation_opened_flag_multi[3] = {0};






























void Open_File_Animation(char *file_name, short entry_num)
{
    int i;
    short x2, y2, clip;
    long frame_list;
    char *frame_offset;
    long *frame_offset_table;
    int file_index, space_remaining, current_extended_flag;
    unsigned int num_blocks, current_seg, read_size;
    long foffset;
    long entry_start, entry_end, entry_length;
    char full_file_path[60];

    file_lbx_header = (struct struct_lbx_header *)io_buffer;

    if (entry_num < 0) Error_Handler(file_name, 4, entry_num);

    if (file_animation_opened_flag == 1) {

        fclose(file_animation_fptr);
        file_animation_fptr = NULL;
    }


    file_animation_fptr = fopen(file_name, "rb");


    if (file_animation_fptr == NULL) {

        if (secondary_drive_path[0] == 0)
            Error_Handler(file_name, 1, entry_num);

        strcpy(full_file_path, secondary_drive_path);
        strcat(full_file_path, file_name);

        file_animation_fptr = fopen(full_file_path, "rb");

        if (file_animation_fptr == NULL)

            Error_Handler(file_name, 1, entry_num);
    }


    file_animation_opened_flag = 1;
    fread(file_lbx_header, sizeof(struct struct_lbx_header), 1, file_animation_fptr);

    if (file_lbx_header->magic_number != 0xFEAD)
        Error_Handler(file_name, 7, entry_num);

    if (entry_num >= file_lbx_header->entries)
        Error_Handler(file_name, 8, entry_num);

    entry_start = file_lbx_header->offsets[entry_num];
    entry_end = file_lbx_header->offsets[entry_num + 1];
    entry_length = entry_end - entry_start;

    file_animation_start = entry_start;
    file_animation_end = entry_end;
    file_animation_length = entry_length;

    fseek(file_animation_fptr, entry_start, SEEK_SET);

    fread(file_lbx_header, 8192, 1, file_animation_fptr);
}







void Draw_File_Animation()
{
    int i, x, y;
    short x2, y2, clip;
    long frame_list, frame_length;
    char *frame_offset;
    long *frame_offset_table;
    long file_offset;

    x = 0;
    y = 0;

    animation_header = (struct s_animation_header *)io_buffer;

    if (animation_header->mask & 0x10)
        Set_Animation_Palette();

    frame_offset_table = (long *)animation_header->frame_offsets;

    file_offset = file_animation_start + frame_offset_table[animation_header->current_frame];
    frame_length = frame_offset_table[animation_header->current_frame + 1] - frame_offset_table[animation_header->current_frame];


    if (Get_Max_Block_Space(file_animation_buffer) < frame_length) Exit_With_Message("File Animation Frame Too Large");

    frame_offset = file_animation_buffer;
    fseek(file_animation_fptr, file_offset, SEEK_SET);
    fread(frame_offset, frame_length, 1, file_animation_fptr);

    if (screen_refresh_flag >= 2)
        Add_Square_To_Scan_List(x, y, animation_header->ddx + x - 1, animation_header->ddy + y - 1);


    if (animation_header->mask & 8) {

        switch (animation_header->mask & 3) {

            case 0: Draw_Glassed_Animated_Sprite(x, y, frame_offset); break;
            case 1: Draw_Glassed_Bitmap_Sprite(x, y, frame_offset); break;
            case 2: if (copy_to_on_page_flag == 1)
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

            case 0: Draw_Animated_Sprite(x, y, frame_offset); break;
            case 1: Draw_Bitmap_Sprite(x, y, frame_offset); break;
            case 2: if (copy_to_on_page_flag == 1)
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



    animation_header->current_frame++;
    if (animation_header->mask & 0x20) {

        if (animation_header->current_frame >= animation_header->total_frames) {

            if (animation_header->repeat_frame + 1 == animation_header->total_frames)

                animation_header->current_frame = 0;

            else

                animation_header->current_frame = animation_header->repeat_frame;
        }



    } else {

        if (animation_header->current_frame >= animation_header->total_frames)
            animation_header->current_frame = animation_header->total_frames - 1;
    }

}






void Draw_Multi_File_Animation_Stencil(short file_num)
{
    int i, x, y;
    short x2, y2, clip;
    long frame_list, frame_length;
    char *frame_offset;
    long *frame_offset_table;
    long file_offset;

    x = 0;
    y = 0;

    animation_header = (struct s_animation_header *)(io_buffer + file_num * 2730);

    if (animation_header->total_frames >= 678)
        Exit_With_Message("Too many frames for multi file animation");

    if (animation_header->mask & 0x10)
        Set_Animation_Palette();

    frame_offset_table = (long *)animation_header->frame_offsets;

    file_offset = file_animation_start_multi[file_num] + frame_offset_table[animation_header->current_frame];
    frame_length = frame_offset_table[animation_header->current_frame + 1] - frame_offset_table[animation_header->current_frame];



    if (Get_Max_Block_Space(file_animation_buffer) < frame_length) Exit_With_Message("File Animation Frame Too Large");

    frame_offset = file_animation_buffer;

    fseek(file_animation_fptr_multi[file_num], file_offset, SEEK_SET);
    fread(frame_offset, frame_length, 1, file_animation_fptr_multi[file_num]);

    if (screen_refresh_flag >= 2)
        Add_Square_To_Scan_List(x, y, animation_header->ddx + x - 1, animation_header->ddy + y - 1);


    switch (animation_header->mask & 3) {

        case 0:
            Draw_Animated_Sprite_Back_Diff(x, y, frame_offset);
            break;
        case 1:
            Exit_With_Message("Differentail File Animation Can not be bitmap");
            break;

        case 2:
            Exit_With_Message("Differentail File Animation Can not be masked");
            break;

        case 3:
            Exit_With_Message("Refresh Mask can't be drawn");
    }




    animation_header->current_frame++;
    if (animation_header->mask & 0x20) {


        if (animation_header->current_frame >= animation_header->total_frames) {

            if (animation_header->repeat_frame + 1 == animation_header->total_frames)

                animation_header->current_frame = 0;

            else

                animation_header->current_frame = animation_header->repeat_frame;
        }



    } else {

        if (animation_header->current_frame >= animation_header->total_frames)
            animation_header->current_frame = animation_header->total_frames - 1;
    }
}


void Draw_File_Animation_Stencil()
{
    int i, x, y;
    short x2, y2, clip;
    long frame_list, frame_length;
    char *frame_offset;
    long *frame_offset_table;
    long file_offset;
    int saved_refresh;

    saved_refresh = screen_refresh_flag;

    screen_refresh_flag = 2;


    x = 0;
    y = 0;

    animation_header = (struct s_animation_header *)io_buffer;

    if (animation_header->current_frame + 1 == animation_header->total_frames)

        screen_refresh_flag = saved_refresh;


    if (animation_header->mask & 0x10)
        Set_Animation_Palette();

    frame_offset_table = (long *)animation_header->frame_offsets;

    file_offset = file_animation_start + frame_offset_table[animation_header->current_frame];
    frame_length = frame_offset_table[animation_header->current_frame + 1] - frame_offset_table[animation_header->current_frame];


    if (Get_Max_Block_Space(file_animation_buffer) < frame_length) Exit_With_Message("File Animation Frame Too Large");

    frame_offset = file_animation_buffer;
    fseek(file_animation_fptr, file_offset, SEEK_SET);
    fread(frame_offset, frame_length, 1, file_animation_fptr);





    if (animation_header->mask & 8) {

        Exit_With_Message("Differentail File Animation Can not be glassed");

    } else {

        switch (animation_header->mask & 3) {

            case 0:
                Draw_Animated_Sprite_Back_Diff(x, y, frame_offset);
                break;

            case 1:
                Exit_With_Message("Differentail File Animation Can not be bitmap");
                break;

            case 2:
                Exit_With_Message("Differentail File Animation Can not be masked");
                break;

            case 3:
                Exit_With_Message("Refresh Mask can't be drawn");
        }
    }




    animation_header->current_frame++;
    if (animation_header->mask & 0x20) {

        if (animation_header->current_frame >= animation_header->total_frames) {

            if (animation_header->repeat_frame + 1 == animation_header->total_frames)

                animation_header->current_frame = 0;

            else

                animation_header->current_frame = animation_header->repeat_frame;
        }



    } else {

        if (animation_header->current_frame >= animation_header->total_frames)
            animation_header->current_frame = animation_header->total_frames - 1;
    }

    screen_refresh_flag = saved_refresh;
}

void Draw_File_Animation_On()
{
    int i, x, y;
    short x2, y2, clip;
    long frame_list, frame_length;
    char *frame_offset;
    long *frame_offset_table;
    long file_offset;
    int saved_refresh;

    saved_refresh = screen_refresh_flag;

    screen_refresh_flag = 2;


    x = 0;
    y = 0;

    animation_header = (struct s_animation_header *)io_buffer;

    if (animation_header->current_frame + 1 == animation_header->total_frames)

        screen_refresh_flag = saved_refresh;


    if (animation_header->mask & 0x10)
        Set_Animation_Palette();

    frame_offset_table = (long *)animation_header->frame_offsets;

    file_offset = file_animation_start + frame_offset_table[animation_header->current_frame];
    frame_length = frame_offset_table[animation_header->current_frame + 1] - frame_offset_table[animation_header->current_frame];


    if (Get_Max_Block_Space(file_animation_buffer) < frame_length) Exit_With_Message("File Animation Frame Too Large");

    frame_offset = file_animation_buffer;
    fseek(file_animation_fptr, file_offset, SEEK_SET);
    fread(frame_offset, frame_length, 1, file_animation_fptr);





    if (animation_header->mask & 8) {

        Exit_With_Message("Differentail File Animation Can not be glassed");

    } else {

        switch (animation_header->mask & 3) {

            case 0:
                Draw_Animated_Sprite_On_Page(x, y, frame_offset);
                break;

            case 1:
                Exit_With_Message("Differentail File Animation Can not be bitmap");
                break;

            case 2:
                Exit_With_Message("Differentail File Animation Can not be masked");
                break;

            case 3:
                Exit_With_Message("Refresh Mask can't be drawn");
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
    screen_refresh_flag = saved_refresh;
}






void Open_Multi_File_Animation(char *file_name, short entry_num, short file_num)
{
    int i;
    short x2, y2, clip;
    long frame_list;
    char *frame_offset;
    long *frame_offset_table;
    int file_index, space_remaining, current_extended_flag;
    unsigned int num_blocks, current_seg, read_size;
    long foffset, entry_start, entry_end, entry_length;
    char full_file_path[60];

    if (file_num >= 3) Exit_With_Message("Max 3 file animations");

    file_lbx_header = (struct struct_lbx_header *)(io_buffer + file_num * 2730);

    if (entry_num < 0) Error_Handler(file_name, 4, entry_num);

    if (file_animation_opened_flag_multi[file_num] == 1) {

        fclose(file_animation_fptr_multi[file_num]);
    }

    file_animation_fptr_multi[file_num] = fopen(file_name, "rb");

    if (file_animation_fptr_multi[file_num] == NULL) {

        if (secondary_drive_path[0] == 0)
            Error_Handler(file_name, 1, entry_num);

        strcpy(full_file_path, secondary_drive_path);
        strcat(full_file_path, file_name);

        file_animation_fptr_multi[file_num] = fopen(full_file_path, "rb");

        if (file_animation_fptr_multi[file_num] == NULL)

            Error_Handler(file_name, 1, entry_num);
    }




    file_animation_opened_flag_multi[file_num] = 1;

    fread(file_lbx_header, sizeof(struct struct_lbx_header), 1, file_animation_fptr_multi[file_num]);

    if (file_lbx_header->magic_number != 0xFEAD)
        Error_Handler(file_name, 7, entry_num);

    if (entry_num >= file_lbx_header->entries)
        Error_Handler(file_name, 8, entry_num);

    entry_start = file_lbx_header->offsets[entry_num];
    entry_end = file_lbx_header->offsets[entry_num + 1];
    entry_length = entry_end - entry_start;

    file_animation_start_multi[file_num] = entry_start;
    file_animation_end_multi[file_num] = entry_end;
    file_animation_length_multi[file_num] = entry_length;

    fseek(file_animation_fptr_multi[file_num], entry_start, SEEK_SET);

    fread(file_lbx_header, 2730, 1, file_animation_fptr_multi[file_num]);

}







void Draw_Multi_File_Animation(short file_num)
{
    int i, x, y;
    short x2, y2, clip;
    long frame_list, frame_length;
    char *frame_offset;
    long *frame_offset_table;
    long file_offset;

    x = 0;
    y = 0;

    animation_header = (struct s_animation_header *)(io_buffer + file_num * 2730);

    if (animation_header->total_frames >= 678)
        Exit_With_Message("Too many frames for multi file animation");

    if (animation_header->mask & 0x10)
        Set_Animation_Palette();

    frame_offset_table = (long *)animation_header->frame_offsets;

    file_offset = file_animation_start_multi[file_num] + frame_offset_table[animation_header->current_frame];
    frame_length = frame_offset_table[animation_header->current_frame + 1] - frame_offset_table[animation_header->current_frame];



    if (Get_Max_Block_Space(file_animation_buffer) < frame_length) Exit_With_Message("File Animation Frame Too Large");

    frame_offset = file_animation_buffer;

    fseek(file_animation_fptr_multi[file_num], file_offset, SEEK_SET);
    fread(frame_offset, frame_length, 1, file_animation_fptr_multi[file_num]);

    if (screen_refresh_flag >= 2)
        Add_Square_To_Scan_List(x, y, animation_header->ddx + x - 1, animation_header->ddy + y - 1);


    switch (animation_header->mask & 3) {

        case 0: Draw_Animated_Sprite(x, y, frame_offset); break;
        case 1: Draw_Bitmap_Sprite(x, y, frame_offset); break;
        case 2: if (copy_to_on_page_flag == 1)
                    Draw_Screen_Background_On(frame_offset);
                else
                    Draw_Screen_Background_Off(frame_offset);
                if (screen_refresh_flag >= 2)
                    Add_Square_To_Scan_List(0, 0, 639, 479);
                break;
        case 3:
            Exit_With_Message("Refresh Mask can't be drawn");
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

    } else
        if (animation_header->current_frame >= animation_header->total_frames)
            animation_header->current_frame = animation_header->repeat_frame;
}









void Set_File_Animation_Frame(short frame_num)
{
    file_animation_header = (struct s_animation_header *)io_buffer;

    if (frame_num >= file_animation_header->total_frames)
        frame_num = file_animation_header->total_frames - 1;

    file_animation_header->current_frame = frame_num;
}

short Get_File_Animation_Frame(void)
{
    file_animation_header = (struct s_animation_header *)io_buffer;

    return file_animation_header->current_frame;
}

short Get_Multi_File_Animation_Frame(short file_num)
{

    file_animation_header = (struct s_animation_header *)(io_buffer + file_num * 2730);

    return file_animation_header->current_frame;
}


void Reset_File_Animation_Buffer()
{
    file_animation_buffer = back_page_buffer;
}

void Set_File_Animation_Buffer(char *buffer)
{
    file_animation_buffer = buffer;
}


void Draw_Multi_File_Animation_Palette(int file_num)
{
    animation_header = (struct s_animation_header *)(io_buffer + file_num * 2730);
    if (animation_header->total_frames >= 678)
        Exit_With_Message("Too many frames for multi file animation");

    if (animation_header->mask & 0x10)
        Set_Animation_Palette();

}
void Draw_File_Animation_Palette()
{
    animation_header = (struct s_animation_header *)io_buffer;
    if (animation_header->mask & 0x10)
        Set_Animation_Palette();
}

void Set_Multi_File_Animation_Frame(short file_num, short frame_num)
{
    file_animation_header = (struct s_animation_header *)(io_buffer + file_num * 2730);

    if (frame_num >= file_animation_header->total_frames)
        frame_num = file_animation_header->total_frames - 1;

    file_animation_header->current_frame = frame_num;
}
