#define VIDEO_C
#include <stdio.h>
#include <dos.h>
#include "..\wsimtex.h"
#include "..\video.h"
#include "..\mouse.h"
#include "..\ani_head.h"

/* F:\WLIBS\video\video.c - the engine's video layer: screen modes (VGA 320x200 / mode X / X240 / Y, VESA
   640x480 in 64 KB banks), the off-page / back-page buffers, the refresh scan and stencil lists (one
   x_start / x_end pair per screen row, in dwords), page toggling with the mouse, and the per-card driver
   function pointers. Names Simtex's (debug info); layout ours. */

struct s_glass_colors {
    char percent_tint;
    char red;
    char green;
    char blue;
};

struct struct_scan_list {
    short x_start;
    short x_end;
};

/* The globals' order below is the compiler's symbol-handle order (25 per buffer), which decides the debug list
   and _BSS layout - the prototypes between the groups are placed for that (layout ours). */
short page[20];
int screen_refresh_flag;
int screen_pixel_width = 640;
int screen_pixel_height = 480;
int screen_pixel_size = 640 * 480;
short video_card;
unsigned short video_granularity;
short vesa_read_bank, old_bank_number;
unsigned short video_bank_increment;
short vesa_write_bank, w_bank_selector, total_video_memory, old_bank_mode, draw_page_num, video_mode;
char last_on_page_saved_flag, current_page_flag;
void Create_Screen_Buffers(int size, int height); void Assign_Video_Function_Pointers(); void Set_Video_Mode(); int Get_Video_Card();

struct s_glass_colors glass_colors[16];
unsigned char glass_remap_colors[16][256];
unsigned char current_palette[256][4];
unsigned char palette_reds[256];
unsigned int *video_mask;
struct struct_scan_list *refresh_stencil_list;
union REGS outregs, inregs;
char *back_page_buffer;
struct s_mouse_palette *mouse_palette;
char *current_video_page;
struct struct_scan_list *refresh_scan_list;
char *off_page_buffer, *video_memory;
unsigned char *palette_list[65];
unsigned char *mouse_image_asm;
struct SREGS sregs;
short copy_to_on_page_flag, old_mouse_x, old_mouse_y, multiple_video_pages;
short screen_window_x1, screen_window_x2, screen_window_y1, screen_window_y2;

char mouse_background_buffer[624], mouse_off_page_buffer[624];
int ds_number;
char *mouse_background_buffer_pointer;
int count_it;
char *mouse_off_page_buffer_pointer;
int screen_dump_flag = 0;
short last_off_page_mouse_x, last_off_page_mouse_y, mouse_y, mouse_x, current_mouse_list_ptr, current_mouse_shape;
short es_number, last_on_page_mouse_y, last_on_page_mouse_x;
int Get_Video_Total_Memory(); int Get_Video_Granularity(); void Set_Page_Off(); void Clear_Stencil_List();
void Stencil_Out_Background(); void Full_Screen_Dump_Hi_Res(); void Masked_Screen_Dump_Hi_Res(); void Partial_Screen_Dump_Hi_Res();
void Copy_Off_To_On_Hi_Res(short x1, short y1, short x2, short y2);

void (*Switch_Video_Pages)();
void (*Masked_Screen_Dump)();
void (*Full_Screen_Dump)();
void (*Partial_Screen_Dump)();
void (*Set_Bank_Write)(int);
void (*Set_Bank_Read)(int);
short hi_res_bank;
void Save_Video_State_Hi_Res(); void Restore_Video_State_Hi_Res();
extern char toggle_flag;
extern void (*Save_Mouse)(); extern void (*Restore_Mouse)(); extern void (*Draw_Mouse)();
char *Allocate_Space(int size);
void Full_Screen_Dump_Lo_Res(); void Partial_Screen_Dump_Lo_Res(); void Masked_Screen_Dump_Lo_Res(); void Copy_Off_To_On_Lo_Res(short x1, short y1, short x2, short y2);
void Save_Mouse_Lo_Res(); void Restore_Mouse_Lo_Res(); void Draw_Mouse_Lo_Res(); void Save_Video_State_Lo_Res();
void Restore_Video_State_Lo_Res(); void Set_Video_Mode_Lo_Res(); void Full_Screen_Dump_Mode_X();

long current_palette_address;
void (*Save_Video_State)();
void (*Copy_Off_To_On_Page)(short, short, short, short);
int (*Get_Bank_Write)();
void (*Restore_Video_State)();
short old_screen_dump_flag, old_screen_refresh_flag;
void Partial_Screen_Dump_Mode_X(); void Masked_Screen_Dump_Mode_X(); void Copy_Off_To_On_Mode_X(short x1, short y1, short x2, short y2); void Save_Mouse_Mode_X(); void Restore_Mouse_Mode_X();
void Draw_Mouse_Mode_X(); void Save_Video_State_Mode_X(); void Restore_Video_State_Mode_X(); void Set_Video_Mode_Mode_X(); void Full_Screen_Dump_Mode_X240();
void Partial_Screen_Dump_Mode_X240(); void Masked_Screen_Dump_Mode_X240(); void Copy_Off_To_On_Mode_X240(short x1, short y1, short x2, short y2); void Save_Mouse_Mode_X240(); void Restore_Mouse_Mode_X240();
void Draw_Mouse_Mode_X240(); void Save_Video_State_Mode_X240(); void Restore_Video_State_Mode_X240(); void Set_Video_Mode_Mode_X240(); void Full_Screen_Dump_Mode_Y();
void Partial_Screen_Dump_Mode_Y(); void Masked_Screen_Dump_Mode_Y(); void Copy_Off_To_On_Mode_Y(short x1, short y1, short x2, short y2); void Save_Mouse_Mode_Y(); void Restore_Mouse_Mode_Y();
void Draw_Mouse_Mode_Y(); void Save_Video_State_Mode_Y(); void Restore_Video_State_Mode_Y(); void Set_Video_Mode_Mode_Y(); void Set_Bank_Write_Vesa(int bank);
void Set_Bank_Read_Vesa(int bank); void Switch_Video_Pages_Vesa(); int Get_Bank_Write_Vesa(); void Save_Mouse_Hi_Res(); void Restore_Mouse_Hi_Res();
void Draw_Mouse_Hi_Res(); void Set_Video_Mode_Vesa(); int Test_For_Vesa(); int Get_Vesa_Total_Memory(); int Get_Vesa_Granularity();







void Init_Video_Drivers(int mode_num)
{
    current_palette_address = (long)current_palette;

    video_mode = mode_num;

    switch (video_mode) {

        case 0: screen_pixel_width = 320; screen_pixel_height = 200; break;
        case 1: screen_pixel_width = 320; screen_pixel_height = 200; break;
        case 2: screen_pixel_width = 320; screen_pixel_height = 240; break;
        case 3: screen_pixel_width = 320; screen_pixel_height = 480; break;
        case 4: screen_pixel_width = 640; screen_pixel_height = 480; break;
    }
    screen_pixel_size = screen_pixel_width * screen_pixel_height;

    Create_Screen_Buffers(screen_pixel_size, screen_pixel_height);

    if (video_mode == 4) {

        video_card = Get_Video_Card();
        if (video_card == -1) Exit_With_Message("You must run VESA.COM.");

    } else video_card = video_mode;


    draw_page_num = 0;

    video_memory = (char *)0xa0000;
    total_video_memory = Get_Video_Total_Memory();
    if (total_video_memory >= screen_pixel_size * 2 / 1024) multiple_video_pages = 1;
    else multiple_video_pages = 0;

    video_granularity = Get_Video_Granularity();
    video_bank_increment = 64 / video_granularity;

    current_video_page = 0;
    current_video_page = off_page_buffer;

    Assign_Video_Function_Pointers();
    Set_Video_Mode();

    Set_Page_Off();
    Clear_Scan_List();
    Clear_Stencil_List();
    screen_refresh_flag = 0;
    Reset_Window();
}

char Get_Current_Video_Page_Flag(void)
{
    return current_page_flag;
}




void Reset_Video()
{
    union REGS inregs, outregs;


    inregs.x.eax = 3;
    int386(0x10, &inregs, &outregs);
}






void Cls()
{
    Set_Memory(off_page_buffer, screen_pixel_size, 0);
}






void New_Screen()
{
    screen_dump_flag = 0;
    Clear_Scan_List();
}





void Set_Refresh_Full()
{
    screen_refresh_flag = 0;
    screen_dump_flag = 0;
}




void Save_Refresh()
{
    old_screen_refresh_flag = screen_refresh_flag;
    old_screen_dump_flag = screen_dump_flag;
}

void Restore_Refresh()
{
    screen_refresh_flag = old_screen_refresh_flag;
    screen_dump_flag = old_screen_dump_flag;
}





void Set_Refresh_Stencil()
{
    screen_refresh_flag = 3;
    screen_dump_flag = 0;
}

short Get_Refresh_Mode()
{
    return screen_refresh_flag;

}





void Set_Refresh_Stencil_No_Full()
{
    screen_refresh_flag = 3;
    screen_dump_flag = 2;
}







void Set_Refresh_Differential()
{
    screen_refresh_flag = 2;
    screen_dump_flag = 0;
}





void Set_Refresh_Differential_No_Full()
{
    screen_refresh_flag = 2;
    screen_dump_flag = 2;
}






void Set_Refresh_Masked(char *mask)
{
    screen_refresh_flag = 1;
    video_mask = (unsigned int *)mask;
    screen_dump_flag = 0;
}




void Set_Page_Off()
{
    current_page_flag = 1;
    current_video_page = off_page_buffer;
    copy_to_on_page_flag = 0;
}




void Set_Page_Back()
{
    current_page_flag = 2;
    current_video_page = back_page_buffer;
    copy_to_on_page_flag = 0;
}





void Set_Page_On()
{
    current_page_flag = 0;
    current_video_page = off_page_buffer;
    copy_to_on_page_flag = 1;
}





void Copy_Off_To_Back()
{

    Fast_Screen_Block_Copy(back_page_buffer, off_page_buffer, screen_pixel_size / 1024);
}




void Copy_Back_To_Off()
{

    Fast_Screen_Block_Copy(off_page_buffer, back_page_buffer, screen_pixel_size / 1024);
}





void Copy_Off_To_On(short x1, short y1, short x2, short y2)
{
    toggle_flag = 1;
    (*Copy_Off_To_On_Page)(x1, y1, x2, y2);
    toggle_flag = 0;
}













































































































































void Toggle_Pages()
{
    int i;
    toggle_flag = 1;
    Disable_Mouse();

    old_mouse_x = mouse_x;
    old_mouse_y = mouse_y;

    Draw_Visible_Fields();

    if (screen_dump_flag == 0) {

        if (multiple_video_pages == 1) draw_page_num = 1 - draw_page_num;



        (*Full_Screen_Dump)();

        if (multiple_video_pages == 1) (*Switch_Video_Pages)();

        if (screen_refresh_flag == 3 || screen_refresh_flag == 2)

            screen_dump_flag = 2;

        if (screen_refresh_flag == 1)
            screen_dump_flag = 1;

        (*Save_Mouse)();
        (*Draw_Mouse)();


    } else {

        Add_Square_To_Scan_List(last_on_page_mouse_x, last_on_page_mouse_y, last_on_page_mouse_x + 26, last_on_page_mouse_y + 24);
        Save_Mouse_Off_Page();
        Draw_Mouse_Off_Page();
        Add_Square_To_Scan_List(last_on_page_mouse_x, last_on_page_mouse_y, last_on_page_mouse_x + 26, last_on_page_mouse_y + 24);
        if (screen_dump_flag == 1)

            (*Masked_Screen_Dump)();

        else

            (*Partial_Screen_Dump)();


        Restore_Mouse_Off_Page();
    }


    Refresh_Palette();

    Enable_Mouse();
    if (screen_refresh_flag == 3) {

        Stencil_Out_Background();
        Copy_Structure(refresh_scan_list, refresh_stencil_list, screen_pixel_height * 4);
        Clear_Stencil_List();



    } else
        Clear_Scan_List();

    Set_Page_Off();
    toggle_flag = 0;
}




void Assign_Video_Function_Pointers()
{
    switch (video_card) {

        case 0: Full_Screen_Dump = Full_Screen_Dump_Lo_Res;
            Partial_Screen_Dump = Partial_Screen_Dump_Lo_Res;
            Masked_Screen_Dump = Masked_Screen_Dump_Lo_Res;
            Copy_Off_To_On_Page = Copy_Off_To_On_Lo_Res;
            Save_Mouse = Save_Mouse_Lo_Res;
            Restore_Mouse = Restore_Mouse_Lo_Res;
            Draw_Mouse = Draw_Mouse_Lo_Res;
            Save_Video_State = Save_Video_State_Lo_Res;
            Restore_Video_State = Restore_Video_State_Lo_Res;
            break;
        case 1: Full_Screen_Dump = Full_Screen_Dump_Mode_X;
            Partial_Screen_Dump = Partial_Screen_Dump_Mode_X;
            Masked_Screen_Dump = Masked_Screen_Dump_Mode_X;
            Copy_Off_To_On_Page = Copy_Off_To_On_Mode_X;
            Save_Mouse = Save_Mouse_Mode_X;
            Restore_Mouse = Restore_Mouse_Mode_X;
            Draw_Mouse = Draw_Mouse_Mode_X;
            Save_Video_State = Save_Video_State_Mode_X;
            Restore_Video_State = Restore_Video_State_Mode_X;
            break;
        case 2: Full_Screen_Dump = Full_Screen_Dump_Mode_X240;
            Partial_Screen_Dump = Partial_Screen_Dump_Mode_X240;
            Masked_Screen_Dump = Masked_Screen_Dump_Mode_X240;
            Copy_Off_To_On_Page = Copy_Off_To_On_Mode_X240;
            Save_Mouse = Save_Mouse_Mode_X240;
            Restore_Mouse = Restore_Mouse_Mode_X240;
            Draw_Mouse = Draw_Mouse_Mode_X240;
            Save_Video_State = Save_Video_State_Mode_X240;
            Restore_Video_State = Restore_Video_State_Mode_X240;
            break;
        case 3: Full_Screen_Dump = Full_Screen_Dump_Mode_Y;
            Partial_Screen_Dump = Partial_Screen_Dump_Mode_Y;
            Masked_Screen_Dump = Masked_Screen_Dump_Mode_Y;
            Copy_Off_To_On_Page = Copy_Off_To_On_Mode_Y;
            Save_Mouse = Save_Mouse_Mode_Y;
            Restore_Mouse = Restore_Mouse_Mode_Y;
            Draw_Mouse = Draw_Mouse_Mode_Y;
            Save_Video_State = Save_Video_State_Mode_Y;
            Restore_Video_State = Restore_Video_State_Mode_Y;
            break;
        case 5: Full_Screen_Dump = Full_Screen_Dump_Hi_Res;
            Partial_Screen_Dump = Partial_Screen_Dump_Hi_Res;
            Masked_Screen_Dump = Masked_Screen_Dump_Hi_Res;
            Copy_Off_To_On_Page = Copy_Off_To_On_Hi_Res;
            Set_Bank_Write = Set_Bank_Write_Vesa;
            Set_Bank_Read = Set_Bank_Read_Vesa;
            Switch_Video_Pages = Switch_Video_Pages_Vesa;
            Save_Mouse = Save_Mouse_Hi_Res;
            Restore_Mouse = Restore_Mouse_Hi_Res;
            Draw_Mouse = Draw_Mouse_Hi_Res;
            Save_Video_State = Save_Video_State_Hi_Res;
            Restore_Video_State = Restore_Video_State_Hi_Res;
            Get_Bank_Write = Get_Bank_Write_Vesa;
    }

}


int Get_Video_Card()
{
    if (Test_For_Vesa() == 1) return 5;
    return -1;
}


void Set_Video_Mode()
{
    switch (video_card) {

        case 0: Set_Video_Mode_Lo_Res(); break;
        case 1: Set_Video_Mode_Mode_X(); break;
        case 2: Set_Video_Mode_Mode_X240(); break;
        case 3: Set_Video_Mode_Mode_Y(); break;
        case 5: Set_Video_Mode_Vesa(); break;
    }
}

void Create_Screen_Buffers(int size, int height)
{
    off_page_buffer = Allocate_Space(size + 46);
    back_page_buffer = Allocate_Space(size + 46);
    Set_Memory(off_page_buffer, screen_pixel_size, 0);
    Set_Memory(back_page_buffer, screen_pixel_size, 0);

    refresh_scan_list = (struct struct_scan_list *)Allocate_Space(height * 4);

    refresh_stencil_list = (struct struct_scan_list *)Allocate_Space(height * 4);

    Set_Memory(refresh_scan_list, height * 4, 0);
    Set_Memory(refresh_stencil_list, height * 4, 0);
}


int Get_Video_Total_Memory()
{
    switch (video_card) {

        case 0: return 512;
        case 1: return 512;
        case 2: return 512;
        case 3: return 512;
        case 5: return Get_Vesa_Total_Memory();
    }
    return 512;
}


int Get_Video_Granularity()
{
    switch (video_card) {

        case 0: return 1;
        case 1: return 1;
        case 2: return 1;
        case 3: return 1;
        case 5: return Get_Vesa_Granularity();
    }
    return 1;
}


void Cls_On()
{
    int i, pos;

    pos = 0;

    for (i = 0; i < 4; i++) {

        (*Set_Bank_Write)(draw_page_num * 5 + i);
        Set_Memory(video_memory, 65536, 0);
    }
    (*Set_Bank_Write)(draw_page_num * 5 + 4);
    Set_Memory(video_memory, 0xb000, 0);
}




void Full_Screen_Dump_Hi_Res()
{
    int i, pos;

    pos = 0;

    for (i = 0; i < 4; i++, pos += 65536) {

        (*Set_Bank_Write)(draw_page_num * 5 + i);
        Fast_Screen_Block_Copy(video_memory, off_page_buffer + pos, 64);

    }
    (*Set_Bank_Write)(draw_page_num * 5 + 4);
    Fast_Screen_Block_Copy(video_memory, off_page_buffer + pos, 44);


}








































































































































































































































void Masked_Screen_Dump_Hi_Res()
{
    int i, pos, vpos, draw_pos, y, mask_pos, current_bank, off_pos, copy_count;
    int old_bank, new_bank, skip_count, copy_count1, copy_count2;
    long *long_video_memory, *long_off_page_buffer;

    long_video_memory = (long *)video_memory;
    long_off_page_buffer = (long *)off_page_buffer;

    draw_pos = draw_page_num * 5;

    vpos = 0;
    off_pos = 0;
    mask_pos = 0;

    current_bank = 0;
    (*Set_Bank_Write)(draw_pos + current_bank);

    while (video_mask[mask_pos] != -1) {

        skip_count = video_mask[mask_pos];
        vpos += skip_count;
        off_pos += skip_count;
        ++mask_pos;

        if (vpos >= 0x4000) {

            ++current_bank;
            (*Set_Bank_Write)(draw_pos + current_bank);
            vpos -= 0x4000;
        }

        copy_count = video_mask[mask_pos];
        if (vpos + copy_count >= 0x4000) {

            copy_count1 = 0x4000 - vpos;
            copy_count2 = copy_count - (0x4000 - vpos);

            if (copy_count1 != 0)
                Copy_Structure_DW(long_video_memory + vpos, long_off_page_buffer + off_pos, copy_count1);

            vpos += copy_count1;
            off_pos += copy_count1;

            ++current_bank;
            (*Set_Bank_Write)(draw_pos + current_bank);
            vpos = 0;

            Copy_Structure_DW(long_video_memory + vpos, long_off_page_buffer + off_pos, copy_count2);
            vpos += copy_count2;
            off_pos += copy_count2;

        } else {

            Copy_Structure_DW(long_video_memory + vpos, long_off_page_buffer + off_pos, copy_count);

            vpos += copy_count;
            off_pos += copy_count;
        }
        ++mask_pos;
    }
}

void Partial_Screen_Dump_Hi_Res()
{
    int i, pos, vpos, draw_pos, y;
    short x_start;
    long *long_video_memory, *long_off_page_buffer;

    long_video_memory = (long *)video_memory;
    long_off_page_buffer = (long *)off_page_buffer;

    draw_pos = draw_page_num * 5;

    pos = 0;
    (*Set_Bank_Write)(draw_pos);

    for (y = 0; y < 102; ++y, pos += 160) {

        x_start = refresh_scan_list[y].x_start;
        if (x_start != -1) {

            vpos = pos + x_start;
            Copy_Structure_DW(long_video_memory + vpos, long_off_page_buffer + vpos, refresh_scan_list[y].x_end - x_start + 1);
        }
    }

    if (refresh_scan_list[102].x_start != -1) {

        Copy_Structure_DW(long_video_memory + pos, long_off_page_buffer + pos, 64);

        pos = 0;
        (*Set_Bank_Write)(draw_pos + 1);
        Copy_Structure_DW(long_video_memory + pos, long_off_page_buffer + (pos + 0x4000), 96);

    } else
        (*Set_Bank_Write)(draw_pos + 1);

    pos = 96;
    for (y = 103; y < 204; y++, pos += 160) {

        x_start = refresh_scan_list[y].x_start;
        if (x_start != -1) {

            vpos = pos + x_start;
            Copy_Structure_DW(long_video_memory + vpos, long_off_page_buffer + (vpos + 0x4000), refresh_scan_list[y].x_end - x_start + 1);
        }
    }


    if (refresh_scan_list[204].x_start != -1) {

        Copy_Structure_DW(long_video_memory + pos, long_off_page_buffer + (pos + 0x4000), 128);

        pos = 0;
        (*Set_Bank_Write)(draw_pos + 2);
        Copy_Structure_DW(long_video_memory + pos, long_off_page_buffer + (pos + 0x8000), 32);

    } else
        (*Set_Bank_Write)(draw_pos + 2);


    pos = 32;
    for (y = 205; y < 307; y++, pos += 160) {

        x_start = refresh_scan_list[y].x_start;
        if (x_start != -1) {

            vpos = pos + x_start;
            Copy_Structure_DW(long_video_memory + vpos, long_off_page_buffer + (vpos + 0x8000), refresh_scan_list[y].x_end - x_start + 1);
        }
    }

    if (refresh_scan_list[307].x_start != -1) {

        Copy_Structure_DW(long_video_memory + pos, long_off_page_buffer + (pos + 0x8000), 32);

        pos = 0;
        (*Set_Bank_Write)(draw_pos + 3);
        Copy_Structure_DW(long_video_memory + pos, long_off_page_buffer + (pos + 0xc000), 128);

    } else
        (*Set_Bank_Write)(draw_pos + 3);


    pos = 128;
    for (y = 308; y < 409; y++, pos += 160) {

        x_start = refresh_scan_list[y].x_start;
        if (x_start != -1) {

            vpos = pos + x_start;
            Copy_Structure_DW(long_video_memory + vpos, long_off_page_buffer + (vpos + 0xc000), refresh_scan_list[y].x_end - x_start + 1);
        }
    }

    if (refresh_scan_list[409].x_start != -1) {

        Copy_Structure_DW(long_video_memory + pos, long_off_page_buffer + (pos + 0xc000), 96);

        pos = 0;
        (*Set_Bank_Write)(draw_pos + 4);
        Copy_Structure_DW(long_video_memory + pos, long_off_page_buffer + (pos + 0x10000), 64);

    } else
        (*Set_Bank_Write)(draw_pos + 4);


    pos = 64;
    for (y = 410; y < 480; y++, pos += 160) {

        x_start = refresh_scan_list[y].x_start;
        if (x_start != -1) {

            vpos = pos + x_start;
            Copy_Structure_DW(long_video_memory + vpos, long_off_page_buffer + (vpos + 0x10000), refresh_scan_list[y].x_end - x_start + 1);
        }
    }
}



void Clear_Scan_List()
{
    Set_Memory(refresh_scan_list, screen_pixel_height * 4, -1);
}

void Clear_Stencil_List()
{
    Set_Memory(refresh_stencil_list, screen_pixel_height * 4, -1);
}


void Stencil_Out_Background()
{
    int i, pos, vpos, draw_pos, y, line_add, x_start;
    long *long_back_page_buffer, *long_off_page_buffer;



    long_back_page_buffer = (long *)back_page_buffer;
    long_off_page_buffer = (long *)off_page_buffer;

    line_add = screen_pixel_width / 4;

    pos = 0;

    for (y = 0; y < screen_pixel_height; y++, pos += line_add) {

        x_start = refresh_stencil_list[y].x_start;
        if (x_start != -1)
            Copy_Structure_DW(long_off_page_buffer + (pos + x_start), long_back_page_buffer + (pos + x_start), refresh_stencil_list[y].x_end - x_start + 1);
    }
}



































































void Add_Dot_To_Scan_List(int x1, int y1)
{
    short x, y, x_start, x_end;

    x1 >>= 2;

    if (screen_refresh_flag == 2) {

        x_start = refresh_scan_list[y1].x_start;
        if (x_start == -1) {

            refresh_scan_list[y1].x_start = x1;
            refresh_scan_list[y1].x_end = x1;

        } else {

            if (x_start > x1) refresh_scan_list[y1].x_start = x1;
            else
            if (refresh_scan_list[y1].x_end < x1) refresh_scan_list[y1].x_end = x1;
        }

    } else {

        x_start = refresh_scan_list[y1].x_start;
        if (x_start == -1) {

            refresh_scan_list[y1].x_start = x1;
            refresh_scan_list[y1].x_end = x1;

        } else {

            if (x_start > x1) refresh_scan_list[y1].x_start = x1;
            else
            if (refresh_scan_list[y1].x_end < x1)
                refresh_scan_list[y1].x_end = x1;
        }

        x_start = refresh_stencil_list[y1].x_start;
        if (x_start == -1) {

            refresh_stencil_list[y1].x_start = x1;
            refresh_stencil_list[y1].x_end = x1;

        } else {

            if (x_start > x1) refresh_stencil_list[y1].x_start = x1;
            else
            if (refresh_stencil_list[y1].x_end < x1)
                refresh_stencil_list[y1].x_end = x1;
        }
    }
}


void Add_Line_To_Scan_List(int x1, int y, int x2)
{
    short x, x_start, x_end;

    if (x1 < 0) x1 = 0;
    if (y < 0) y = 0;
    if (x2 >= screen_pixel_width) x2 = screen_pixel_width - 1;
    if (y >= screen_pixel_height) y = screen_pixel_height - 1;

    x1 >>= 2;
    x2 >>= 2;

    if (screen_refresh_flag == 2) {

        x_start = refresh_scan_list[y].x_start;
        if (x_start == -1) {

            refresh_scan_list[y].x_start = x1;
            refresh_scan_list[y].x_end = x2;

        } else {

            if (x_start > x1) refresh_scan_list[y].x_start = x1;
            if (refresh_scan_list[y].x_end < x2)
                refresh_scan_list[y].x_end = x2;
        }

    } else {

        x_start = refresh_scan_list[y].x_start;
        if (x_start == -1) {

            refresh_scan_list[y].x_start = x1;
            refresh_scan_list[y].x_end = x2;

        } else {

            if (x_start > x1) refresh_scan_list[y].x_start = x1;
            if (refresh_scan_list[y].x_end < x2)
                refresh_scan_list[y].x_end = x2;
        }

        x_start = refresh_stencil_list[y].x_start;
        if (x_start == -1) {

            refresh_stencil_list[y].x_start = x1;
            refresh_stencil_list[y].x_end = x2;

        } else {

            if (x_start > x1) refresh_stencil_list[y].x_start = x1;
            if (refresh_stencil_list[y].x_end < x2)
                refresh_stencil_list[y].x_end = x2;
        }
    }
}


void Copy_Off_To_On_Hi_Res(short x1, short y1, short x2, short y2)
{
    int start[5], range[5];
    int i, screen_pos, line_add, bank_pos, cur_bank, x, y, video_pos, draw_pos;
    long *long_video_buffer, *long_off_page_buffer;
    long_video_buffer = (long *)video_memory;
    long_off_page_buffer = (long *)off_page_buffer;

    draw_pos = draw_page_num * 5;

    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 >= screen_pixel_width) x2 = screen_pixel_width - 1;
    if (y2 >= screen_pixel_height) y2 = screen_pixel_height - 1;

    x1 = x1 >> 2;
    x2 = x2 >> 2;
    line_add = screen_pixel_width / 4 - (x2 - x1 + 1);

    screen_pos = y1 * screen_pixel_width / 4 + x1;
    video_pos = (y1 * screen_pixel_width / 4 + x1) % 0x4000;
    cur_bank = screen_pos / 0x4000;
    (*Set_Bank_Write)(draw_pos + cur_bank);

    for (y = y1; y <= y2; y++) {

        for (x = x1; x <= x2; x++) {

            long_video_buffer[video_pos] = long_off_page_buffer[screen_pos];
            ++video_pos;
            ++screen_pos;
            if (video_pos >= 0x4000) {

                ++cur_bank;
                (*Set_Bank_Write)(draw_pos + cur_bank);
                video_pos -= 0x4000;
            }
        }
        video_pos += line_add;
        screen_pos += line_add;
        if (video_pos >= 0x4000) {

            ++cur_bank;
            (*Set_Bank_Write)(draw_pos + cur_bank);
            video_pos -= 0x4000;
        }
    }
}

#pragma off (check_stack)
void Save_Video_State_Hi_Res()
{
    (*Get_Bank_Write)();
}





void Restore_Video_State_Hi_Res()
{
    (*Set_Bank_Write)(hi_res_bank);
}
