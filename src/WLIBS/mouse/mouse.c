#include <stdio.h>
#include <dos.h>
#include "..\wsimtex.h"
#include "..\video.h"
#include "..\mouse.h"
#include <io.h>
#include <sys\stat.h>
#include <time.h>
#include <malloc.h>
#include <conio.h>
/* F:\WLIBS\mouse\mouse.c - the mouse: INT 33h driver setup, the driver's event callback (a far __loadds routine
   on its own stack), the click buffer, pointer shapes by screen region, and the hi-res mouse save / restore /
   draw through the off-page buffer. Names Simtex's (debug info); layout ours (declaration order = the
   compiler's symbol-handle buffers, PLAYBOOK SYMBOL HANDLES). */
void (*Restore_Mouse)(); void __far (*Save_Mouse)(); void (*Draw_Mouse)();
unsigned char stck[12288]; char toggle_flag;
extern union REGS inregs, outregs; extern struct SREGS sregs; extern short mouse_x, mouse_y, old_mouse_x, old_mouse_y;
extern char mouse_background_buffer[624], *mouse_background_buffer_pointer, mouse_off_page_buffer[624];
extern char *mouse_off_page_buffer_pointer, *off_page_buffer; void Exit_With_Message(char *message);
static short mouse_buffer_flag;
short mouse_enabled = 1;
short mouse_interrupt_active = 0;
static short mouse_overide_flag = 0;
static short mouse_overide_left_button = 0;
static short mouse_overide_right_button = 0;
struct s_mouse_list default_mouse_list = { 0, 0, 0, 0, 0, 0 };
static short mouse_buffer_button2, mouse_buffer_x2, mouse_buffer_y2, mouse_buttons, mouse_buffer_x, mouse_buffer_y;
static short mouse_buffer_flag2, mouse_buffer_button; short current_mouse_list_count; static short mouse_state;
unsigned int sp, ss;
struct s_mouse_list *current_mouse_list;
extern char *video_memory; extern int screen_pixel_width, screen_pixel_height;
extern short current_mouse_list_ptr, current_mouse_shape;
int old_h_mickey_sensitivity, old_threshold, old_v_mickey_sensitivity;
extern unsigned char *mouse_image_asm;
void Set_User_Mouse_Handler(); void Set_Mouse_List(struct s_mouse_list *list, short count);
void Set_Pointer_Position(); void Set_Mouse_Position(short x, short y);
void Check_Mouse_Buffer(); void Check_Mouse_Shape(); int Mouse_Wait();
void Print_Integer(short x, short y, int val); void Draw_Mouse_Off_Page_Buffer(); void Draw_Mouse_Buffer();
void Enable_Mouse(); void Disable_Mouse(); void Save_Mouse_State(); void Restore_Mouse_State();
int Mouse_Active(); short Pointer_X(); short Pointer_Y(); short Mouse_Buffer_X(); short Mouse_Buffer_Y();
short Mouse_Buffer_Button(); short Mouse_Buffer(); short Mouse_Buffer2();
int num;









void Get_Mouse_Sensitivity()
{
    inregs.x.eax = 0;
    inregs.x.ebx = 0;
    inregs.x.ecx = 0;
    inregs.x.edx = 0;

    inregs.x.eax = 0x1b;
    int386(0x33, &inregs, &inregs);
    old_h_mickey_sensitivity = inregs.x.ebx;
    old_v_mickey_sensitivity = inregs.x.ecx;
    old_threshold = inregs.x.edx;
}
void Set_Old_Mouse_Sensitivity()
{
    inregs.w.ax = 0x1a; inregs.x.ebx = old_h_mickey_sensitivity; inregs.x.ecx = old_v_mickey_sensitivity; inregs.x.edx = old_threshold;
    int386(0x33, &inregs, &inregs);
}

void Init_Mouse_Driver()
{
    mouse_interrupt_active = 1;
    mouse_x = 0;
    old_mouse_x = 0;
    mouse_y = 0;
    old_mouse_y = 0;

    mouse_background_buffer_pointer = mouse_background_buffer;
    mouse_off_page_buffer_pointer = mouse_off_page_buffer;

    inregs.w.ax = 0; inregs.w.bx = 0; inregs.w.cx = 0; inregs.w.dx = 0;
    _disable();
    int386(0x33, &inregs, &inregs);

    if (inregs.w.ax == 0) {

        _enable();
        Exit_With_Message("Mouse Driver Required...");
    }
    Get_Mouse_Sensitivity();

    inregs.w.ax = 3; inregs.w.bx = 0; inregs.w.cx = 0; inregs.w.dx = 0;
    int386(0x33, &inregs, &inregs);


    inregs.w.ax = 7; inregs.w.bx = 0; inregs.w.cx = 0; inregs.w.dx = (screen_pixel_width - 1) * 2;
    int386(0x33, &inregs, &inregs);

    inregs.w.ax = 8; inregs.w.bx = 0; inregs.w.cx = 0; inregs.w.dx = screen_pixel_height - 1;
    int386(0x33, &inregs, &inregs);

    inregs.w.ax = 0x1a; inregs.w.bx = 100; inregs.w.cx = 100; inregs.w.dx = screen_pixel_height - 1;
    int386(0x33, &inregs, &inregs);




    Mouse_Wait();
    Set_User_Mouse_Handler();

    _disable();

    mouse_enabled = 0;
    mouse_buffer_flag = 0;
    mouse_buffer_flag2 = 0;

    _enable();

    default_mouse_list.x2 = screen_pixel_width - 1;
    default_mouse_list.y2 = screen_pixel_height - 1;
    Set_Mouse_List(&default_mouse_list, 1);
    Set_Pointer_Position(screen_pixel_width / 2, screen_pixel_height / 2);

    mouse_enabled = 1;
    mouse_interrupt_active = 0;

}

void __far *Get_Stack();
#pragma aux Get_Stack = "mov dx,ss" "mov eax,esp" value [dx eax];
void Set_Stack(void __far *stack);
#pragma aux Set_Stack = "mov ss,dx" "mov esp,eax" parm [dx eax];
void Clear_Direction();
#pragma aux Clear_Direction = "cld";

#pragma off (check_stack)
#pragma aux User_Mouse_Handler parm [eax] [ebx] [ecx] [edx];



















void __loadds __far User_Mouse_Handler(int max, int buttons, int mcx, int mdx)
{
    int last_mouse_event;
    int i;
    static char new_stack[3072];
    static void __far *old_stack;
    static int in_mouse_handeler = 0;
    if (in_mouse_handeler == 1) return;





    in_mouse_handeler = 1;




    _disable();

    Clear_Direction();

    last_mouse_event = max;


    if (mouse_interrupt_active == 0) {

        if (mouse_overide_flag == 0) {

            mouse_x = (short)mcx >> 1;
            mouse_y = mdx;
            mouse_buttons = buttons;

        } else
            mouse_buttons = mouse_overide_right_button + mouse_overide_left_button;

        old_stack = Get_Stack();
        Set_Stack((void __far *)(new_stack + 3072));

        Check_Mouse_Buffer();
        if (toggle_flag == 0) {

            mouse_interrupt_active = 1;
            Check_Mouse_Shape();

            if (mouse_enabled == 1) {



                (*Restore_Mouse)();
                (*Save_Mouse)();
                (*Draw_Mouse)();
            }


            mouse_interrupt_active = 0;
        }
        Set_Stack(old_stack);
    }
    _enable();


    in_mouse_handeler = 0;


}

#pragma on (check_stack)













void Set_User_Mouse_Handler()
{
    int (__far *function_ptr)(int, int, int, int);

    _disable();

    function_ptr = User_Mouse_Handler;
    inregs.w.ax = 0xc;
    inregs.w.cx = 1;
    inregs.x.edx = FP_OFF(function_ptr);
    sregs.es = FP_SEG(function_ptr);
    int386x(0x33, &inregs, &outregs, &sregs);

    _enable();
}

void Mouse_Button_Handler()
{
    int (__far *function_ptr)();

    _disable();

    function_ptr = (int (__far *)())User_Mouse_Handler;
    inregs.w.ax = 0x14;
    inregs.w.cx = 0x2b;
    inregs.x.edx = FP_OFF(function_ptr);
    sregs.es = FP_SEG(function_ptr);
    int386x(0x33, &inregs, &outregs, &sregs);

    mouse_enabled = 1;
    inregs.w.ax = 3; inregs.w.bx = 0; inregs.w.cx = 0; inregs.w.dx = 0;
    int386(0x33, &inregs, &inregs);

    _enable();
}

void Mouse_Movement_Handler()
{
    int (__far *function_ptr)();

    _disable();

    function_ptr = (int (__far *)())User_Mouse_Handler;
    inregs.w.ax = 0x14;
    inregs.w.cx = 1;
    inregs.x.edx = FP_OFF(function_ptr);
    sregs.es = FP_SEG(function_ptr);
    int386x(0x33, &inregs, &outregs, &sregs);

    mouse_enabled = 1;
    inregs.w.ax = 3; inregs.w.bx = 0; inregs.w.cx = 0; inregs.w.dx = 0;
    int386(0x33, &inregs, &inregs);

    _enable();
}


void Enable_Mouse() { mouse_enabled = 1; }
void Disable_Mouse() { mouse_enabled = 0; }
void Save_Mouse_State() { mouse_state = mouse_enabled; mouse_enabled = 0; }
void Restore_Mouse_State() { mouse_enabled = mouse_state; }
int Mouse_Active() { return 1; }
short Pointer_X() { return mouse_x; }
short Pointer_Y() { return mouse_y; }
void Set_Pointer_Position(short x, short y)
{
    mouse_x = x;
    mouse_y = y;
    Set_Mouse_Position(x, y);
}
void Set_Mouse_Position(short x, short y)
{

    inregs.w.ax = 4; inregs.w.bx = 0; inregs.w.cx = x * 2; inregs.w.dx = y;
    _disable();
    int386(0x33, &inregs, &inregs);
    _enable();
}
short Mouse_Buffer_X() { return mouse_buffer_x; }
short Mouse_Buffer_Y() { return mouse_buffer_y; }
short Mouse_Buffer_Button() { return mouse_buffer_button; }
short Mouse_Buffer()
{
    short value;
    value = mouse_buffer_flag;
    mouse_buffer_flag = 0;
    return value;
}
short Mouse_Buffer2()
{
    short value;
    value = mouse_buffer_flag2;
    mouse_buffer_flag2 = 0;
    return value;
}
void Set_Buffer_2(short x, short y)
{
    mouse_buffer_flag2 = 1;
    mouse_buffer_x = x;
    mouse_buffer_y = y;
}
void Set_Mouse_Buffer(short x, short y, short buttons)
{
    mouse_buffer_flag = 1;
    mouse_buffer_flag2 = 1;
    mouse_buffer_x = x;
    mouse_buffer_y = y;
    mouse_buffer_button = buttons;
}
#pragma off (check_stack)

void Check_Mouse_Buffer()
{
    if (mouse_buttons & 3) {

        mouse_buffer_button = mouse_buttons & 3;

        if (mouse_overide_flag == 1) mouse_buffer_button = mouse_overide_right_button + mouse_overide_left_button;

        mouse_buffer_flag = 1;
        mouse_buffer_flag2 = 1;
        mouse_buffer_x = mouse_x;
        mouse_buffer_y = mouse_y;
    }
    ++num;
}
#pragma on (check_stack)







void Reset_System_Mouse()
{
    Mouse_Wait();
    mouse_buffer_flag = 0;
    mouse_buffer_flag2 = 0;

    old_mouse_x = Pointer_X();
    old_mouse_y = Pointer_Y();

    _disable();

    inregs.w.ax = 0x21; inregs.w.bx = 0; inregs.w.cx = 0; inregs.w.dx = 0;
    int386(0x33, &inregs, &inregs);
    Set_Old_Mouse_Sensitivity();

    _enable();
}





void Set_Mouse_List(struct s_mouse_list *list, short count)
{
    current_mouse_list = list;
    current_mouse_list_count = count;
    Check_Mouse_Shape();
}
#pragma off (check_stack)
void Check_Mouse_Shape()
{
    int i;
    current_mouse_list_ptr = -1;

    for (i = 0; i < current_mouse_list_count; i++) {

        if (mouse_x + current_mouse_list[i].center_offset >= current_mouse_list[i].x1 && mouse_x + current_mouse_list[i].center_offset <= current_mouse_list[i].x2 && mouse_y + current_mouse_list[i].center_offset >= current_mouse_list[i].y1 && mouse_y + current_mouse_list[i].center_offset <= current_mouse_list[i].y2)



            current_mouse_list_ptr = i;
    }

    if (current_mouse_list_ptr == -1)

        current_mouse_shape = 0;

    else

        current_mouse_shape = current_mouse_list[current_mouse_list_ptr].image_num;

}
#pragma on (check_stack)

int Get_Pointer_Offset() { return current_mouse_list[current_mouse_list_ptr].center_offset; }

int Get_Pointer_Image_Number(void)
{
    return current_mouse_list[current_mouse_list_ptr].image_num;
}

short Mouse_Button()
{
    inregs.w.ax = 3;
    inregs.w.bx = 0;
    inregs.w.cx = 0;
    inregs.w.dx = 0;
    _disable();
    int386(0x33, &inregs, &inregs);
    _enable();

    if (mouse_overide_flag == 0)
        return inregs.w.bx & 3;
    else
        return mouse_overide_right_button + mouse_overide_left_button;
}

int Mouse_Wait()
{
    inregs.w.bx = 1;

    while (inregs.w.bx & 3) {

        inregs.w.ax = 3;
        inregs.w.bx = 0;
        inregs.w.cx = 0;
        inregs.w.dx = 0;

        _disable();
        int386(0x33, &inregs, &inregs);
        _enable();
    }

    return inregs.w.bx & 3;
}

void Save_Mouse_From_Off_Page()
{
    int y, vpos, line_add, current_bank, x, pos;
    long *long_off_page_buffer;

    long_off_page_buffer = (long *)off_page_buffer;

    pos = 0;
    vpos = (screen_pixel_width * old_mouse_y + old_mouse_x) >> 2;
    line_add = screen_pixel_width >> 2;

    for (y = 0; y < 24; y++) {

        Copy_Structure_DW(mouse_off_page_buffer + pos, long_off_page_buffer + vpos, 7);
        pos += 7;
        vpos += line_add;
    }
}


void Save_Correct_Mouse_Hi_Res()
{

}
void Restore_Mouse_From_Off_Page()
{
    int y, vpos, line_add, current_bank, x, pos, max_horizontal, horizontal_add, max_vertical;
    long *long_off_page_buffer;


    long_off_page_buffer = (long *)off_page_buffer;

    pos = 0;
    vpos = (screen_pixel_width * old_mouse_y + old_mouse_x) >> 2;
    line_add = screen_pixel_width >> 2;

    if ((old_mouse_x >> 2) + 7 < screen_pixel_width >> 2) max_horizontal = 7;
    else max_horizontal = (screen_pixel_width >> 2) - (old_mouse_x >> 2);

    if (old_mouse_y + 24 < screen_pixel_height) max_vertical = 24;
    else max_vertical = screen_pixel_height - old_mouse_y;

    for (y = 0; y < max_vertical; y++) {

        Copy_Structure_DW(long_off_page_buffer + vpos, mouse_off_page_buffer + pos, max_horizontal);
        pos += 7;
        vpos += line_add;
    }
}
#pragma off (check_stack)



void Draw_Mouse_Off_Page()
{
    if (current_mouse_shape > 0) {

        mouse_image_asm = mouse_palette->mouse_images[current_mouse_shape - 1];
        Draw_Mouse_Off_Page_Buffer();
    }
}



void Draw_Mouse_Hi_Res()
{
    if (current_mouse_shape > 0) {

        mouse_image_asm = mouse_palette->mouse_images[current_mouse_shape - 1];
        Draw_Mouse_Buffer();
    }
}
#pragma on (check_stack)


void Draw_Mouse_To_Off_Page()
{
    int y, vpos, line_add, current_bank, x, pos, max_horizontal, horizontal_add, max_vertical;
    unsigned char *mouse_image;
    unsigned char pixel;

    if (current_mouse_shape >= 1) {

        mouse_image = mouse_palette->mouse_images[current_mouse_shape - 1];

        if (old_mouse_x + 24 < screen_pixel_width) max_horizontal = 24;
        else max_horizontal = screen_pixel_width - old_mouse_x;

        if (old_mouse_y + 24 < screen_pixel_height) max_vertical = 24;
        else max_vertical = screen_pixel_height - old_mouse_y;

        pos = 0;
        vpos = screen_pixel_width * old_mouse_y + old_mouse_x;
        line_add = screen_pixel_width - max_horizontal;
        horizontal_add = 24 - max_horizontal;

        for (y = 0; y < max_vertical; y++) {

            for (x = 0; x < max_horizontal; x++) {

                pixel = mouse_image[pos];








                if (pixel != 0)
                    off_page_buffer[vpos] = pixel;
                ++pos;
                ++vpos;

            }
            vpos += line_add;
            pos += horizontal_add;
        } }
}






































































void Say_Hello(int x, int y, int x_num)
{
    Print_Integer(x, y, x_num);
}
void S_Mouse()
{
    int offset, start_bank;
    char even, switch_bank;
    long *long_video_memory;
    int switch_bank_y, i;

    long_video_memory = (long *)video_memory;

    even = 0;
    switch_bank = 0;
    switch_bank_y = 0;


    offset = screen_pixel_width * mouse_y + mouse_y;
    start_bank = offset / 65536;
    offset = offset % 65536;

    if ((offset & 1) == 0)

        even = 1;

    for (i = 0; i < 24 && switch_bank == 0; i++) {

        if (offset + 24 + screen_pixel_width * i >= 65536) {

            switch_bank = 1;
            switch_bank_y = i;
        }
    }

    if (even == 1) { }




}

void Set_Mouse_Overide_Input() { mouse_overide_flag = 1; }
void Clear_Mouse_Overide_Input() { mouse_overide_flag = 0; }
void Set_Mouse_X(short x) { mouse_x = x; Set_Pointer_Position(x, mouse_y); }
void Set_Mouse_Y(short y) { mouse_y = y; Set_Pointer_Position(mouse_x, y); }
void Set_Mouse_Right_Down() { mouse_overide_right_button = 2; }
void Set_Mouse_Left_Down() { mouse_overide_left_button = 1; }
void Set_Mouse_Right_Up() { mouse_overide_right_button = 0; }
void Set_Mouse_Left_Up() { mouse_overide_left_button = 0; }
