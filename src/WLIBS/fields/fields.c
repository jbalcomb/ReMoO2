#include <stdio.h>
#include "..\video.h"
#include "..\wsimtex.h"

/* F:\WLIBS\fields\fields.c - the engine's input fields: buttons, hidden / circle / grid / slider / toggle /
   string / list fields, hot keys, the field scan by mouse position, help boxes, the input loop with its auto
   input and mouse handling. Names Simtex's (debug info); layout ours. */

#pragma pack(1)

struct s_string_field {
    char *string;
    short x1;
    short y1;
    short x2;
    short y2;
    char max_characters;
    char current_colors[8];
    char normal_colors[8];
    char highlight_colors[8];
    char text_style;
    char use_highlight_colors;
    char allow_editing;
};

struct s_fields {
    short xmin;
    short ymin;
    short xmax;
    short ymax;
    short type;
    short text_style;
    char *text_color;
    short fill_type;
    short active_flag;
    char *highlight_color;
    union { char *string; short paragraph_field_counter; short min_valid; short box_height; short x; } var1;
    union { char *marker_picture; short set_value; short max_valid; short grid_width; short hotkey_offset; short y; } var2;
    union { short *variable; short grid_height; short fill_color; short total_keys; int radius2; } var3;
    union { short min_value; short *xpos; short up_fill; short full_store; short justification; int fill_param1; } var4;
    union { short max_value; short *ypos; short down_fill; short cursor_type; int fill_param2; } var5;
    union { short max_characters; short width; short box_width; short direction; int fill_param3; char *pict_seg; } var6;
    union { char *color_array; short special_color; short shadow; int fill_param4; } var7;
    char hotkey;
    unsigned short button_sound;
};

struct s_mouse_list {
    SWORD image_num;
    SWORD center_offset;
    SWORD x1;
    SWORD y1;
    SWORD x2;
    SWORD y2;
};

static char field_exceed_message[16] = "Too many fields";
char exit_the_list_field = 0;
int string_field_x_offset = 3;
char string_field_draw_cursor = 1;
int default_help_entry = -1;
short max_fields_count = 250;
short Pointer_X(void);
short Pointer_Y(void);
void Check_Mouse_Shape();
int Get_Pointer_Offset(void);
int Keyboard_Status(void);
int Read_Key(void);
void Exit_With_Message(char *message);
extern short screen_window_x1, screen_window_x2, screen_window_y1, screen_window_y2;
short Scan_Field();
char *Get_Current_Font_Color(void);
short Get_Full_Store_Flag(char *picture);
void Add_Button_Info(short xmin, short ymin, char *string, char *pict_seg, char *hotkey, short button_sound);
char *Get_Current_Highlight_Color(void);

struct s_fields sfields[250];
short y_pointer, fields_count, temp_field_count, input_delay, pointer_offset, x_pointer;
struct s_fields *new_fields;
void (*function)(), (*function2)();
struct s_fields *fields = sfields;
struct s_fields *old_fields = sfields;
void (*update_function)() = 0;
short auto_active_flag = 0;
short selected_count = 0;
short down_mouse_button = -1;
short down_x = 1;
short down_y = -1;
short list_field_on = 0;
short auto_function_delay = 2;
struct s_mouse_list default_mouse = { 0, 0, 0, 639, 479, 0 };
short auto_input_variable = 0;
char *Get_Current_Special_Color(void);
short Add_String_List_Field(int x1, int y1, int width, char *string, int active_flag, short *variable, int set_value, int fill_type, int fill_param1, int fill_param2, int fill_param3, int fill_param4, char *hotkey, int help_entry);
extern short clipping_flag;

short last_button_number, last_button_x, last_button_y;
short *help_struct_pointer;
short list_field_scan_flag = 1;
short list_field_scroll_flag = 0;
short list_highlight_color = 0;
short scroll_direction = 0;
short mouse_cancel_disabled = 0;
short mouse_auto_exit = 0;
short field_outline_color = 14;
short help_field_outline_color = 180;
char default_string[12] = "NOT IN USE";
short cursor_position = 0;
short cursor_count = 0;
short cursor_on = 0;
short input_field_active = 0;
short field_box_mode = 0;
short help_box_mode = 0;
short active_input_field_number = -1;
short game_trace_buffer = 0;
short selective_trace = 0;
short trace_buffer_valid = 0;
short help_list_active = 0;

struct s_string_field *string_field;
int old_auto_input_variable, old_active_input_field_number, old_fields_count, old_input_field_active;
int old_input_delay, old_down_mouse_button;
char string_field_count;
signed char string_field_active_slot;
char list_highlight_colors[8], list_normal_color[8], list_special_colors[8];
char continuous_string[256];
short help_list_count = 0;
short multi_hotkey_active_field = 0;
short pressed_mouse_x_value = 0;
short pressed_mouse_y_value = 0;
short pressed_button_flag = 0;
short dynamic_field_refresh = 1;
short draw_fields_flag = 1;
int draw_override_flag = 0;
void Set_String_Font_Colors(void);
char Scan_Only_String_Fields(short px, short py, short *field_edited, char *character, signed char *active_slot);
short Scan_All_Fields(short px, short py);
short Read_Character_And_Scan_Mb(void);

short string_field_exit_value, prev_string_field_chosen, string_field_chosen;
signed char string_field_esc;
char string_field_first_key, string_field_current_char;
void Print_String_Fields(void);
void Clipped_Dot();
short Check_Release_Version(void);
short Get_Font_Height(void);
short Get_Font_Vertical_Spacing(void);
void Print(short x, short y, char *string);
void Print_Centered(short x, short y, char *string);
void Draw_Field(short field_num, short up_down_flag);
short Interpret_Mouse_Input(void);
void Draw_Visible_Fields();
void Clear_Fields(void);
void Set_Input_Delay(int delay);
void Line(short x1, short y1, short x2, short y2, short color);
void Fill(short x1, short y1, short x2, short y2, short color);
short Mouse_Button(void);
short Get_String_Width();
void Invoke_Auto_Function();
void Display_Input_Field(short field_num, char *string);
void Mouse_Buffer2(void);

short simtex_field_chosen;
char active_input_field_first;

void Toggle_Pages(void);















































































































































































































































































































































































































































































































































































































































































































































































































































short Get_Field_Counter()
{
    return fields_count;
}


void Disable_Cancel()
{
    mouse_cancel_disabled = 1;
}


void Enable_Cancel()
{
    mouse_cancel_disabled = 0;
}


void Disable_Mouse_Wait()
{
    mouse_auto_exit = 1;
}

void Enable_Mouse_Wait()
{
    mouse_auto_exit = 0;
}


short Pressed_Mouse_X()
{
    return pressed_mouse_x_value;
}

short Pressed_Mouse_Y()
{
    return pressed_mouse_y_value;
}








short Auto_Input()
{
    return auto_input_variable;
}





















































































































































































































short Scan_Field()
{
    short x, y, i, current_field, xmin, ymin, xmax, ymax;

    x = Pointer_X();
    y = Pointer_Y();

    current_field = 0;
    Check_Mouse_Shape(x, y);
    pointer_offset = Get_Pointer_Offset();

    i = 1;
    while (i < fields_count) {

        xmin = fields[i].xmin;
        ymin = fields[i].ymin;
        xmax = fields[i].xmax;
        ymax = fields[i].ymax;

        if (x + pointer_offset >= xmin && x + pointer_offset <= xmax) {

            if (y + pointer_offset >= ymin && y + pointer_offset <= ymax) {

                if (fields[i].type != 14) {

                    current_field = i;
                    break;

                } else {
                    int dx, dy, d2;
                    dx = x - fields[i].var1.x;
                    dy = y - fields[i].var2.y;
                    d2 = dx * dx + dy * dy;
                    if (d2 <= fields[i].var3.radius2) {

                        current_field = i;
                        break;
                    }
                }
            }
        }
        ++i;
    }
    return current_field;
}








short Scan_Input()
{
    short x, y, i, current_field, xmin, ymin, xpos, ypos;

    x = Pointer_X();
    y = Pointer_Y();

    current_field = 0;
    Check_Mouse_Shape(x, y);
    pointer_offset = Get_Pointer_Offset();

    current_field = Scan_Field();

    if (fields[current_field].type == 9) {

        *fields[current_field].var3.variable = fields[current_field].var2.set_value;
        return fields[current_field].var1.x;
    }


    if (fields[current_field].type == 10)
        if (fields[current_field].active_flag == 0) return 0;
    if (fields[current_field].type == 12) {

        if (down_mouse_button == -1 || fields[down_mouse_button].type != 12) {


            *fields[current_field].var4.xpos = (Pointer_X() - fields[current_field].xmin) / fields[current_field].var2.grid_width;

            *fields[current_field].var5.ypos = (Pointer_Y() - fields[current_field].ymin) / fields[current_field].var3.grid_height;
        }
    }


    return current_field;

}






short Read_Character()
{
    while (!Keyboard_Status());
        return Read_Key();
}






short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound)
{

    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);
    if (xmin > xmax || ymin > ymax)

        Exit_With_Message("ERROR: Bad Rect in Add_Hidden_Field");


    fields[fields_count].xmin = xmin;
    fields[fields_count].ymin = ymin;
    fields[fields_count].xmax = xmax;
    fields[fields_count].ymax = ymax;
    fields[fields_count].type = 7;
    fields[fields_count].button_sound = button_sound;
    fields[fields_count].hotkey = *hotkey;
    if (fields[fields_count].hotkey > 96 && fields[fields_count].hotkey < 123)
        fields[fields_count].hotkey = fields[fields_count].hotkey - 32;
    ++fields_count;
    return fields_count - 1;
}





short Add_Circle_Field(short x, short y, short radius, char *hotkey, unsigned short button_sound)
{

    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    fields[fields_count].xmin = x - radius;
    fields[fields_count].ymin = y - radius;
    fields[fields_count].xmax = x + radius;
    fields[fields_count].ymax = y + radius;
    fields[fields_count].var1.x = x;
    fields[fields_count].var2.y = y;
    fields[fields_count].var3.radius2 = radius * radius;
    fields[fields_count].type = 14;
    fields[fields_count].button_sound = button_sound;
    fields[fields_count].hotkey = *hotkey;
    if (fields[fields_count].hotkey > 96 && fields[fields_count].hotkey < 123)
        fields[fields_count].hotkey = fields[fields_count].hotkey - 32;
    ++fields_count;
    return fields_count - 1;
}




short Add_Clipped_Circle_Field(short x, short y, short radius, char *hotkey, unsigned short button_sound)
{
    int xmin, xmax, ymin, ymax;
    xmin = x - radius;
    xmax = x + radius;
    ymin = y - radius;
    ymax = y + radius;

    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    if (xmax < screen_window_x1 || xmin > screen_window_x2)

        return -10000;

    if (ymax < screen_window_y1 || ymin > screen_window_y2)

        return -10000;


    if (xmin >= screen_window_x1) fields[fields_count].xmin = xmin;
    else fields[fields_count].xmin = screen_window_x1;
    if (xmax <= screen_window_x2) fields[fields_count].xmax = xmax;
    else fields[fields_count].xmax = screen_window_x2;
    if (ymin >= screen_window_y1) fields[fields_count].ymin = ymin;
    else fields[fields_count].ymin = screen_window_y1;
    if (ymax <= screen_window_y2) fields[fields_count].ymax = ymax;
    else fields[fields_count].ymax = screen_window_y2;

    fields[fields_count].var1.x = x;
    fields[fields_count].var2.y = y;
    fields[fields_count].var3.radius2 = radius * radius;

    fields[fields_count].type = 14;
    fields[fields_count].button_sound = button_sound;
    fields[fields_count].hotkey = *hotkey;
    if (fields[fields_count].hotkey > 96 && fields[fields_count].hotkey < 123)
        fields[fields_count].hotkey = fields[fields_count].hotkey - 32;
    ++fields_count;
    return fields_count - 1;
}





short Add_Clipped_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *select_char, short button_sound)
{


    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    if (xmax < screen_window_x1 || xmin > screen_window_x2)

        return -10000;

    if (ymax < screen_window_y1 || ymin > screen_window_y2)

        return -10000;


    if (xmin >= screen_window_x1) fields[fields_count].xmin = xmin;
    else fields[fields_count].xmin = screen_window_x1;
    if (xmax <= screen_window_x2) fields[fields_count].xmax = xmax;
    else fields[fields_count].xmax = screen_window_x2;
    if (ymin >= screen_window_y1) fields[fields_count].ymin = ymin;
    else fields[fields_count].ymin = screen_window_y1;
    if (ymax <= screen_window_y2) fields[fields_count].ymax = ymax;
    else fields[fields_count].ymax = screen_window_y2;

    fields[fields_count].type = 7;
    fields[fields_count].button_sound = button_sound;
    fields[fields_count].hotkey = *select_char;
    if (fields[fields_count].hotkey > 96 && fields[fields_count].hotkey < 123)
        fields[fields_count].hotkey = fields[fields_count].hotkey - 32;
    ++fields_count;
    return fields_count - 1;
}







short Add_Hot_Key(char *select_char)
{

    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    fields[fields_count].xmin = 5000;
    fields[fields_count].ymin = 5000;
    fields[fields_count].xmax = 5000;
    fields[fields_count].ymax = 5000;
    fields[fields_count].type = 7;
    fields[fields_count].hotkey = *select_char;
    if (fields[fields_count].hotkey > 96 && fields[fields_count].hotkey < 123)
        fields[fields_count].hotkey = fields[fields_count].hotkey - 32;
    ++fields_count;
    return fields_count - 1;
}







short Add_Grid_Field(short xmin, short ymin, short box_width, short box_height, short horizontal_count, short vertical_count, short *xpos, short *ypos, short button_sound)
{




    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    fields[fields_count].xmin = xmin;
    fields[fields_count].ymin = ymin;
    fields[fields_count].xmax = box_width * horizontal_count + xmin - 1;
    fields[fields_count].ymax = box_height * vertical_count + ymin - 1;
    fields[fields_count].button_sound = button_sound;
    fields[fields_count].type = 12;
    fields[fields_count].var2.grid_width = box_width;
    fields[fields_count].var3.grid_height = box_height;
    fields[fields_count].hotkey = 0;
    fields[fields_count].var4.xpos = xpos;
    fields[fields_count].var5.ypos = ypos;
    if (fields[fields_count].hotkey > 96 && fields[fields_count].hotkey < 123)
        fields[fields_count].hotkey = fields[fields_count].hotkey - 32;
    ++fields_count;
    return fields_count - 1;
}







void Add_Button_Info(short xmin, short ymin, char *string, char *pict_seg, char *hotkey, short button_sound)
{


    fields[fields_count].xmin = xmin;
    fields[fields_count].ymin = ymin;
    fields[fields_count].var1.string = string;
    fields[fields_count].xmax = fields[fields_count].xmin + *(short *)pict_seg - 1;
    fields[fields_count].ymax = fields[fields_count].ymin + *((short *)pict_seg + 1) - 1;
    fields[fields_count].text_style = Get_Current_Font_Style();
    fields[fields_count].text_color = Get_Current_Font_Color();
    fields[fields_count].button_sound = button_sound;
    fields[fields_count].var6.pict_seg = pict_seg;
    fields[fields_count].var4.full_store = Get_Full_Store_Flag(pict_seg);

    fields[fields_count].hotkey = *hotkey;
    if (fields[fields_count].hotkey > 96 && fields[fields_count].hotkey < 123)
        fields[fields_count].hotkey = fields[fields_count].hotkey - 32;
}





short Add_Button_Field(short xmin, short ymin, char *string, char *pict_seg, char *hotkey, short button_sound)
{


    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    Add_Button_Info(xmin, ymin, string, pict_seg, hotkey, button_sound);

    fields[fields_count].type = 0;
    ++fields_count;
    return fields_count - 1;
}





short Add_Radio_Button_Field(short xmin, short ymin, char *string, char *pict_seg, short *variable, char *hotkey, short button_sound)
{




    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    Add_Button_Info(xmin, ymin, string, pict_seg, hotkey, button_sound);

    fields[fields_count].type = 1;
    fields[fields_count].var3.variable = variable;
    ++fields_count;
    return fields_count - 1;
}






short Add_Locked_Button_Field(short xmin, short ymin, char *string, char *pict_seg, short *variable, char *hotkey, short button_sound)
{




    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    Add_Button_Info(xmin, ymin, string, pict_seg, hotkey, button_sound);

    fields[fields_count].type = 2;
    fields[fields_count].var3.variable = variable;
    ++fields_count;
    return fields_count - 1;
}






short Add_Multi_Button_Field(short xmin, short ymin, char *string, char *pict_seg, short *variable, short set_value, char *hotkey, short button_sound)
{




    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    Add_Button_Info(xmin, ymin, string, pict_seg, hotkey, button_sound);

    fields[fields_count].type = 3;
    fields[fields_count].var3.variable = variable;
    fields[fields_count].var2.set_value = set_value;
    ++fields_count;
    return fields_count - 1;
}







void Set_Button_Down_Offsets(short x, short y)
{
    down_x = x;
    down_y = y;
}







short Add_Scroll_Field(short xmin, short ymin, short min_value, short max_value, short min_valid, short max_valid, short width, short height, short *variable, char *hotkey, short button_sound)
{





    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    fields[fields_count].xmin = xmin;
    fields[fields_count].ymin = ymin;
    fields[fields_count].xmax = fields[fields_count].xmin + width;
    fields[fields_count].ymax = fields[fields_count].ymin + height;
    fields[fields_count].var1.min_valid = min_valid;
    fields[fields_count].var2.max_valid = max_valid;
    fields[fields_count].var4.min_value = min_value;
    fields[fields_count].var5.max_value = max_value;
    fields[fields_count].button_sound = button_sound;

    if (width > height)
    {
        fields[fields_count].var6.direction = 0;

    } else {

        fields[fields_count].var6.direction = 1;
    }

    fields[fields_count].type = 6;
    fields[fields_count].var3.variable = variable;

    fields[fields_count].hotkey = *hotkey;
    if (fields[fields_count].hotkey > 96 && fields[fields_count].hotkey < 123)
        fields[fields_count].hotkey = fields[fields_count].hotkey - 32;

    ++fields_count;
    return fields_count - 1;
}






void Find_Bar_Position(short field_num)
{
    short pos, width, bar_value;
    long value;


    if (fields[field_num].var6.direction == 0)
    {
        width = fields[field_num].xmax - fields[field_num].xmin;
        pos = Pointer_X() + pointer_offset;

        value = ((fields[field_num].var5.max_value - fields[field_num].var4.min_value) * (pos - fields[field_num].xmin)) / width;



        if (pos >= fields[field_num].xmax)
            bar_value = fields[field_num].var5.max_value;
        else

            if (pos <= fields[field_num].xmin)
                bar_value = fields[field_num].var4.min_value;
            else
                bar_value = fields[field_num].var4.min_value + value;


    } else {

        width = fields[field_num].ymax - fields[field_num].ymin;
        pos = Pointer_Y() + pointer_offset;

        value = ((fields[field_num].var5.max_value - fields[field_num].var4.min_value) * (fields[field_num].ymax - pos)) / width;



        if (pos >= fields[field_num].ymax)
            bar_value = fields[field_num].var4.min_value;
        else

            if (pos <= fields[field_num].ymin)
                bar_value = fields[field_num].var5.max_value;
            else
                bar_value = value;
    }


    if (bar_value < fields[field_num].var1.min_valid)
        bar_value = fields[field_num].var1.min_valid;

    if (bar_value > fields[field_num].var2.max_valid)
        bar_value = fields[field_num].var2.max_valid;

    *fields[field_num].var3.variable = bar_value;
}







void Increment_Scroll_Bar(short field_num)
{
    short percent, width, bar_value;
    long value;

    bar_value = *fields[field_num].var3.variable;

    width = fields[field_num].var5.max_value - fields[field_num].var4.min_value;

    percent = ((bar_value - fields[field_num].var4.min_value) * 100) / width;


    percent += 5;

    if (percent > 100)
        bar_value = fields[field_num].var2.max_valid;
    else
    {
        value = (percent * width) / 100;
        bar_value = fields[field_num].var4.min_value + value;
    }

    if (bar_value > fields[field_num].var2.max_valid)
        bar_value = fields[field_num].var2.max_valid;

    *fields[field_num].var3.variable = bar_value;
}







void Decrement_Scroll_Bar(short field_num)
{
    short percent, width, bar_value;
    long value;

    bar_value = *fields[field_num].var3.variable;

    width = fields[field_num].var5.max_value - fields[field_num].var4.min_value;

    percent = ((bar_value - fields[field_num].var4.min_value) * 100) / width;


    percent -= 5;
    if (percent < 0)

        bar_value = fields[field_num].var1.min_valid;

    else
    {
        value = (percent * width) / 100;
        bar_value = fields[field_num].var4.min_value + value;
    }

    if (bar_value < fields[field_num].var1.min_valid)
        bar_value = fields[field_num].var1.min_valid;

    *fields[field_num].var3.variable = bar_value;
}







short Add_Continuous_String_Input_Field(short xmin, short ymin, short width, short height, char *string, short max_characters, short fill_color, char *marker_picture, short button_sound, int shadow)
{
    char *temp, *temp2;
    int i;




    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    temp = Get_Current_Font_Color();
    temp2 = Get_Current_Font_Color();
    for (i = 0; i < 8; i++)
    {
        list_normal_color[i] = temp[i];
        list_highlight_colors[i] = temp2[i];
    }
    fields[fields_count].xmin = xmin;
    fields[fields_count].ymin = ymin;
    fields[fields_count].text_style = Get_Current_Font_Style();
    fields[fields_count].text_color = list_normal_color;

    fields[fields_count].highlight_color = list_highlight_colors;

    fields[fields_count].xmax = xmin + width;
    fields[fields_count].ymax = ymin + height;

    if (max_characters > 256)
    {
        max_characters = 256;
    }
    fields[fields_count].var6.max_characters = max_characters;
    fields[fields_count].hotkey = 0;

    fields[fields_count].button_sound = button_sound;
    fields[fields_count].var1.string = string;
    fields[fields_count].var4.justification = 0;

    fields[fields_count].var2.marker_picture = marker_picture;
    fields[fields_count].var3.fill_color = fill_color;
    fields[fields_count].var7.shadow = shadow;

    fields[fields_count].type = 11;

    ++fields_count;
    return fields_count - 1;
}







short Add_Input_Field(short xmin, short ymin, short width, char *string, short max_characters, short fill_color, short justification, short cursor_type, char *color_array, char *select_char, short button_sound)
{




    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    fields[fields_count].xmin = xmin;
    fields[fields_count].ymin = ymin;
    fields[fields_count].text_style = Get_Current_Font_Style();
    fields[fields_count].text_color = Get_Current_Font_Color();

    fields[fields_count].highlight_color = Get_Current_Font_Color();

    fields[fields_count].xmax = xmin + width;
    fields[fields_count].ymax = ymin + Get_Font_Height();

    fields[fields_count].var6.max_characters = max_characters;
    fields[fields_count].hotkey = *select_char;
    if (fields[fields_count].hotkey > 96 && fields[fields_count].hotkey < 123)
        fields[fields_count].hotkey = fields[fields_count].hotkey - 32;

    fields[fields_count].button_sound = button_sound;
    fields[fields_count].var1.string = string;

    fields[fields_count].var3.fill_color = fill_color;
    fields[fields_count].var4.justification = justification;
    fields[fields_count].var5.cursor_type = cursor_type;
    fields[fields_count].var7.color_array = color_array;

    fields[fields_count].type = 4;

    ++fields_count;
    return fields_count - 1;
}











void Input_String(short field_num)
{
    short i, count, valid, max_characters, back_count, width, height, mouse_button, temp, exit_delay, character;
    char temp_string[61];


    exit_delay = 4;

    while (Mouse_Button())
    {
        Invoke_Auto_Function();
    }

    cursor_position = 0;
    cursor_count = 0;

    max_characters = fields[field_num].var6.max_characters;
    width = fields[field_num].xmax - fields[field_num].xmin;
    back_count = 0;




    Save_Mouse_State();

    count = 0;
    character = 0;

    Set_Font_Style(fields[field_num].text_style, fields[field_num].text_color);


    strcpy(temp_string, fields[field_num].var1.string);

    while (temp_string[count] != 0) ++count;

    while (Get_String_Width(temp_string) > width && count > 0)
    {
        count -= count;
        temp_string[count] = 0;
    }

    cursor_position = count;
    if (cursor_position >= max_characters) cursor_position = max_characters;

    strcpy(fields[field_num].var1.string, temp_string);

    height = Get_Font_Height();

    Display_Input_Field(field_num, temp_string);

    mouse_button = 0;
    while (character != 0x1c0d && character != -8179 && mouse_button == 0)
    {
        character = 0;

        while (character == 0 && mouse_button == 0)
        {
            character = Scan_Key();



            if (exit_delay == 0) break;

            if (Mouse_Button() != 0 || Mouse_Buffer() != 0)
            {
                mouse_button = 1;
                break;
            }
            ++cursor_count;
            if (cursor_count > height * 2 - 1) cursor_count = 0;
            Display_Input_Field(field_num, temp_string);
        }
        if (exit_delay == 0) break;
        if (mouse_button != 0) break;




        switch (character)
        {
            case 0xe08:
                if (back_count == 0)
                {
                    temp_string[0] = 0;
                    count = 0;
                    cursor_position = 0;
                    cursor_count = 0;
                    back_count = 1;
                }
                else
                {
                    if (count > 0)
                    {
                        if (cursor_position >= count)
                        {
                            --count;
                            temp_string[count] = 0;
                            --cursor_position;
                            cursor_count = 0;
                        }
                        else
                        {
                            if (cursor_position > 0)
                            {
                                temp = cursor_position;
                                while (temp < count)
                                {
                                    temp_string[temp - 1] = temp_string[temp];
                                    ++temp;
                                }
                                --count;
                                --cursor_position;
                                cursor_count = 0;
                                temp_string[count] = 0;
                            }
                        }
                    }
                }
                break;

            case 0x53e0:
                if (count > 0 && cursor_position < count)
                {
                    temp = cursor_position;
                    while (temp < count)
                    {
                        temp_string[temp] = temp_string[temp + 1];
                        ++temp;
                    }
                    --count;
                    cursor_count = 0;
                    temp_string[count] = 0;
                }
                break;

            case 0x4be0:
                back_count = 1;
                if (cursor_position > 0)
                {
                    --cursor_position;
                    cursor_count = 0;
                }
                break;

            case 0x4de0:
                if (cursor_position < max_characters && cursor_position < count)
                {
                    ++cursor_position;
                    cursor_count = 0;
                    if (cursor_position >= count)
                    {
                        temp_string[count] = ' ';
                        temp_string[count + 1] = 0;
                        if (cursor_position >= max_characters || Get_String_Width(temp_string) > width)

                            --cursor_position;
                        temp_string[count] = 0;
                    }
                }
                break;

            case 0x1c0d:
                break;

            case -8179:
                break;

            default:
                valid = 0;

                if (character == 0x11b)
                {
                    mouse_button = 2;
                    valid = 0;

                } else {



                    character = character % 256;

                    if ((character > 64 && character < 93) || (character > 45 && character < 59) || character == 32 || character == 45 || (character > 96 && character < 123))
                    {

                        valid = 1;
                    }
                }
                if (valid == 1)
                {
                    back_count = 1;

                    temp_string[count] = character;
                    temp_string[count + 1] = 0;

                    if (count < max_characters && Get_String_Width(temp_string) <= width)
                    {
                        temp_string[count] = 0;

                        if (cursor_position < count)
                        {
                            temp = count;
                            while (temp > cursor_position)
                            {
                                temp_string[temp] = temp_string[temp - 1];
                                --temp;
                            }
                            ++count;
                            temp_string[cursor_position] = character;
                            ++cursor_position;
                            temp_string[count] = 0;
                            cursor_count = 0;
                        }
                        else
                        {
                            temp_string[count] = character;
                            ++count;
                            temp_string[count] = ' ';
                            temp_string[count + 1] = 0;
                            if (count < max_characters && Get_String_Width(temp_string) <= width)
                            {

                                ++cursor_position;
                            }
                            temp_string[count] = 0;
                            cursor_count = 0;
                        }

                    } else {

                        temp_string[count] = 0;
                    }
                }
        }


        Display_Input_Field(field_num, temp_string);
    }

    strcpy(fields[field_num].var1.string, temp_string);


    if (mouse_button != 0) while (Mouse_Button() != 0);





    Restore_Mouse_State();

    down_mouse_button = -1;
    cursor_position = 0;
    cursor_count = 0;
}









void Display_Input_Field(short field_num, char *temp_string2)
{
    short i, j, cursor_width, cursor_start, height, ymax, width, cursor_counter;
    char cursor_color_array[15];
    char character_string[2];
    char temp_string[61];
    Mark_Time();

    Set_Page_Off();

    strcpy(cursor_color_array, fields[field_num].var7.color_array);
    strcpy(temp_string, temp_string2);

    Invoke_Auto_Function();

    width = fields[field_num].xmax - fields[field_num].xmin;
    i = field_num;
    Set_Font_Style(fields[i].text_style, fields[i].text_color);


    height = Get_Font_Height() - 1;

    if (fields[i].var3.fill_color != 0)
        Fill(fields[i].xmin - 1, fields[i].ymin, fields[i].xmax, fields[i].ymax, fields[i].var3.fill_color);


    character_string[1] = 0;

    switch (fields[i].var5.cursor_type)
    {
        case 0:
            character_string[0] = temp_string[cursor_position];
            temp_string[cursor_position] = 0;
            cursor_start = fields[i].xmin + Get_String_Width(temp_string);
            temp_string[cursor_position] = character_string[0];
            if (character_string[0] == 0) character_string[0] = ' ';
            cursor_width = Get_String_Width(character_string);

            if (cursor_count > 0 && cursor_count <= height)
            {
                cursor_counter = cursor_count;
                ymax = fields[i].ymin + height;
                j = 0;
                while (cursor_counter > 0)
                {
                    Line(cursor_start, ymax - cursor_counter + 1, cursor_start + cursor_width + 1, ymax - cursor_counter + 1, cursor_color_array[j]);

                    ++j;
                    --cursor_counter;
                }

            } else {

                if (cursor_count != 0)
                {
                    cursor_counter = height - (cursor_count - height);
                    j = 0;
                    while (cursor_counter > 0)
                    {
                        Line(cursor_start, fields[i].ymin + cursor_counter - 1, cursor_start + cursor_width + 1, fields[i].ymin + cursor_counter - 1, cursor_color_array[height - j - 1]);

                        ++j;
                        --cursor_counter;
                    }
                }
            }
            break;

        case 1:
            character_string[0] = temp_string[cursor_position];
            temp_string[cursor_position] = 0;
            cursor_start = fields[i].xmin + Get_String_Width(temp_string);
            temp_string[cursor_position] = character_string[0];
            if (character_string[0] == 0) character_string[0] = ' ';
            cursor_width = Get_String_Width(character_string);

            cursor_counter = cursor_count % 3;
            if (cursor_counter == 0 && cursor_on == 0) cursor_on = 1;
            else

                if (cursor_counter == 0 && cursor_on == 1) cursor_on = 0;

            ymax = fields[i].ymin + height;
            if (cursor_on != 0)
            {
                Line(cursor_start, ymax + 1, cursor_start + cursor_width + 1, ymax + 1, cursor_color_array[0]);
            }
    }






    Set_Font_Style(fields[i].text_style, fields[i].text_color);




    Print(fields[field_num].xmin, fields[field_num].ymin, temp_string);

    Refresh_Palette();
    Toggle_Pages();

    Release_Time(auto_function_delay);
}












short Get_Input_String(short xmin, short ymin, short width, char *string, short max_characters, short fill_color, short justification, short cursor_type, char *color_array, short button_sound)
{
    short i, count, valid, back_count, height, exit_delay, mouse_button, temp, field_num, character;
    char temp_string[61];






    exit_delay = 4;

    Clear_Fields();
    while (Mouse_Button());


    Toggle_Pages();

    Mouse_Buffer();
    Mouse_Buffer2();

    Set_Input_Delay(1);

    if (fields_count >= max_fields_count)
        Exit_With_Message(field_exceed_message);

    field_num = Add_Input_Field(xmin, ymin, width, string, max_characters, fill_color, justification, cursor_type, color_array, "", button_sound);


    down_mouse_button = field_num;

    cursor_position = 0;
    cursor_count = 0;
    cursor_on = 0;

    back_count = 0;

    count = 0;
    character = 0;

    height = Get_Font_Height();



    strcpy(temp_string, string);

    while (temp_string[count] != 0) ++count;

    while (Get_String_Width(temp_string) > width && count > 0)
    {
        count -= count;
        temp_string[count] = 0;
    }

    cursor_position = count;
    if (cursor_position >= max_characters) cursor_position = max_characters;

    Display_Input_Field(field_num, temp_string);

    mouse_button = 0;
    while (character != 0x1c0d && mouse_button == 0)
    {
        character = 0;

        while (character == 0 && mouse_button == 0)
        {
            character = Scan_Key();



            if (exit_delay == 0) break;

            if (Mouse_Button() != 0 || Mouse_Buffer() != 0)
            {
                mouse_button = 1;
                break;
            }
            ++cursor_count;
            if (cursor_count > height * 2 - 1) cursor_count = 0;
            Display_Input_Field(field_num, temp_string);
        }

        if (exit_delay == 0) break;
        if (mouse_button != 0) break;

        switch (character)
        {
            case 0xe08:
                if (back_count == 0)
                {
                    temp_string[0] = 0;
                    count = 0;
                    cursor_position = 0;
                    cursor_count = 0;
                    back_count = 1;
                }
                else
                {
                    if (count > 0)
                    {
                        if (cursor_position >= count)
                        {
                            --count;
                            temp_string[count] = 0;
                            --cursor_position;
                            cursor_count = 0;
                        }
                        else
                        {
                            if (cursor_position > 0)
                            {
                                temp = cursor_position;
                                while (temp < count)
                                {
                                    temp_string[temp - 1] = temp_string[temp];
                                    ++temp;
                                }
                                --count;
                                --cursor_position;
                                cursor_count = 0;
                                temp_string[count] = 0;
                            }
                        }
                    }
                }
                break;

            case 0x53e0:
                if (count > 0 && cursor_position < count)
                {
                    temp = cursor_position;
                    while (temp < count)
                    {
                        temp_string[temp] = temp_string[temp + 1];
                        ++temp;
                    }
                    --count;
                    cursor_count = 0;
                    temp_string[count] = 0;
                }
                break;

            case 0x4be0:
                back_count = 1;
                if (cursor_position > 0)
                {
                    --cursor_position;
                    cursor_count = 0;
                }
                break;

            case 0x4de0:
                if (cursor_position < max_characters && cursor_position < count)
                {
                    ++cursor_position;
                    cursor_count = 0;
                    if (cursor_position == count)
                    {
                        temp_string[count] = ' ';
                        temp_string[count + 1] = 0;
                        if (Get_String_Width(temp_string) > width)
                            --cursor_position;
                        temp_string[count] = 0;
                    }
                }
                break;

            case 0x1c0d:
                break;

            default:
                valid = 0;

                if (character == 0x11b)
                {
                    mouse_button = 2;
                    valid = 0;

                } else {



                    character = character % 256;

                    if ((character > 64 && character < 93) || (character > 45 && character < 59) || character == 32 || character == 45 || (character > 96 && character < 123))
                    {

                        valid = 1;
                    }
                }
                if (valid == 1)
                {
                    back_count = 1;

                    temp_string[count] = character;
                    temp_string[count + 1] = 0;

                    if (count < max_characters && Get_String_Width(temp_string) <= width)
                    {
                        temp_string[count] = 0;

                        if (cursor_position < count)
                        {
                            temp = count;
                            while (temp > cursor_position)
                            {
                                temp_string[temp] = temp_string[temp - 1];
                                --temp;
                            }
                            ++count;
                            temp_string[cursor_position] = character;
                            ++cursor_position;
                            temp_string[count] = 0;
                            cursor_count = 0;
                        }
                        else
                        {
                            temp_string[count] = character;
                            ++count;
                            temp_string[count] = ' ';
                            temp_string[count + 1] = 0;
                            if (count < max_characters && Get_String_Width(temp_string) <= width)

                                ++cursor_position;
                            temp_string[count] = 0;
                            cursor_count = 0;
                        }

                    } else {

                        temp_string[count] = 0;
                    }
                }
        }

        Display_Input_Field(field_num, temp_string);
    }

    strcpy(string, temp_string);

    if (mouse_button != 0) while (Mouse_Button() != 0);


    down_mouse_button = -1;
    Clear_Fields();

    Mouse_Buffer();
    Mouse_Buffer2();

    cursor_position = 0;
    cursor_count = 0;
    if (mouse_button == 2) return -1;
    return 0;
}









void Set_Input_Delay(int delay)
{

    input_delay = delay;

    Mouse_Buffer();
    Mouse_Buffer2();
}







short Get_Input()
{
    short field, field_index;


    if (input_delay > 0)
    {
        --input_delay;
        return 0;
    }
    if (input_delay < 0) input_delay = 0;

    if (fields_count <= 1) return 0;

    field = Interpret_Mouse_Input();

    Set_Page_Off();
    if (field != 0)
    {
        if (field < 0)
        {
            field_index = field * -1;

        } else {

            field_index = field;
        }

        Play_Sound(fields[field_index].button_sound);
    }
    return field;
}









void Init_Mouse_Keyboard()
{
    Set_Mouse_List(&default_mouse, 1);




    input_delay = 0;
    down_mouse_button = -1;
    mouse_cancel_disabled = 0;
    Clear_Fields();
}


void F11_Key()
{
    Exit_With_Size();
}




















void Disable_Draw_All_Fields(void)
{
    draw_fields_flag = 0;
}




void Enable_Draw_All_Fields(void)
{
    draw_fields_flag = 1;
}




void Disable_Draw_Field(short field_num)
{
    switch (fields[field_num].type)
    {
        case 0:
            fields[field_num].type = -1001;
            break;
        case 1:

            fields[field_num].type = -1;
            break;
        case 2:

            fields[field_num].type = -2;
            break;
        case 3:

            fields[field_num].type = -3;
    }




}





void Enable_Draw_Field(short field_num)
{
    switch (fields[field_num].type)
    {
        case -1001:
            fields[field_num].type = 0;
            break;
        case -1:

            fields[field_num].type = 1;
            break;
        case -2:

            fields[field_num].type = 2;
            break;
        case -3:

            fields[field_num].type = 3;
    }




}





void Draw_All_Fields(void)
{
    draw_override_flag = 1;
    Draw_Visible_Fields();
    draw_override_flag = 0;
}





































































































































































































































































































































































































void Draw_Visible_Fields_Back()
{
    short i, j, height, space, temp_value, var_segment, var_offset, cursor_change, old_window_x1, old_window_x2, old_window_y1, old_window_y2;


    old_window_x1 = screen_window_x1;
    old_window_x2 = screen_window_x2;
    old_window_y1 = screen_window_y1;
    old_window_y2 = screen_window_y2;
    Reset_Window();

    Set_Page_Back();
    if (draw_fields_flag != 0)
    {
        for (i = 1; i < fields_count; i++)
        {
            if (down_mouse_button == i && fields[i].type != 4 && fields[i].type != 12 && fields[i].type != 10)
            {

                Draw_Field(i, 1);

            } else {

                switch (fields[i].type)
                {
                    case 0:
                        Reset_Animation_Frame(fields[i].var6.pict_seg);
                        Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                        if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                        {
                            Set_Font_Style(fields[i].text_style, fields[i].text_color);
                            height = (Get_Font_Height() - 1) / 2;
                            Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 - height, fields[i].var1.string);
                        }


                        break;
                    case 1:

                        if (*fields[i].var3.variable == 0)
                        {
                            Reset_Animation_Frame(fields[i].var6.pict_seg);
                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 - height, fields[i].var1.string);
                            }



                        } else {

                            if (fields[i].var4.full_store == 0)
                            {
                                Reset_Animation_Frame(fields[i].var6.pict_seg);
                                Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);

                            } else {

                                Set_Animation_Frame(fields[i].var6.pict_seg, 1); }

                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2 + down_x, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 + down_y - height, fields[i].var1.string);
                            }
                        }


                        break;
                    case 2:

                        if (*fields[i].var3.variable == 0)
                        {
                            Reset_Animation_Frame(fields[i].var6.pict_seg);
                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 - height, fields[i].var1.string);
                            }




                        } else {

                            if (fields[i].var4.full_store == 0)
                            {
                                Reset_Animation_Frame(fields[i].var6.pict_seg);
                                Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);

                            } else {

                                Set_Animation_Frame(fields[i].var6.pict_seg, 1); }

                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2 + down_x, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 + down_y - height, fields[i].var1.string);
                            }
                        }



                        break;
                    case 3:

                        if (*fields[i].var3.variable != fields[i].var2.set_value)
                        {
                            Reset_Animation_Frame(fields[i].var6.pict_seg);
                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 - height, fields[i].var1.string);
                            }




                        } else {

                            if (fields[i].var4.full_store == 0)
                            {
                                Reset_Animation_Frame(fields[i].var6.pict_seg);
                                Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);

                            } else {

                                Set_Animation_Frame(fields[i].var6.pict_seg, 1); }

                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2 + down_x, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 + down_y - height, fields[i].var1.string);
                            }
                        }



                        break;
                    case 10:
                        Set_Font_Style(fields[i].text_style, fields[i].text_color);
                        space = Get_Font_Vertical_Spacing() / 2;
                        if (space == 0) space = 1;
                        height = Get_Font_Height();

                        if (*fields[i].var3.variable != fields[i].var2.set_value)
                        {
                            if (fields[i].active_flag != 0)
                            {
                                Print(fields[i].xmin, fields[i].ymin + 1, fields[i].var1.string);

                            } else {

                                Set_Font_Style(fields[i].text_style, fields[i].highlight_color);
                                Print(fields[i].xmin, fields[i].ymin + 1, fields[i].var1.string);
                            }

                        } else {

                            Gradient_Fill(fields[i].xmin - 1, fields[i].ymin - space + 1, fields[i].xmax, fields[i].ymin + height + 1, fields[i].fill_type, fields[i].var4.fill_param1, fields[i].var5.fill_param2, fields[i].var6.fill_param3, fields[i].var7.fill_param4);



                            Print(fields[i].xmin, fields[i].ymin + 1, fields[i].var1.string);
                        }
                        break;
                    case 4:

                        if (down_mouse_button != i)
                        {
                            Set_Font_Style(fields[i].text_style, fields[i].text_color);
                            Set_Font_Highlight_Colors(fields[i].highlight_color);
                            if (fields[i].var3.fill_color != 0)
                                Fill(fields[i].xmin - 1, fields[i].ymin, fields[i].xmax, fields[i].ymax, fields[i].var3.fill_color);

                            if (fields[i].var4.justification == 0)
                            {
                                Print(fields[i].xmin, fields[i].ymin, fields[i].var1.string);

                            } else {

                                Print_Right(fields[i].xmax, fields[i].ymin, fields[i].var1.string);
                            }
                        }
                        break;
                    case 6:

                        temp_value = *fields[i].var3.variable;

                        if (temp_value < fields[i].var1.min_valid)
                            temp_value = fields[i].var1.min_valid;

                        if (temp_value > fields[i].var2.max_valid)
                            temp_value = fields[i].var2.max_valid;

                        *fields[i].var3.variable = temp_value;
                        break;
                    case 11:


                        if (active_input_field_number != i)
                        {
                            switch (fields[i].var7.shadow)
                            {
                                case 0:
                                    Set_Font_Style(fields[i].text_style, fields[i].text_color);

                                    break;
                                case 1:
                                    Set_Font_Style_Shadow_Up(fields[i].text_style, fields[i].text_color);

                                    break;
                                case -1:
                                    Set_Font_Style_Shadow_Down(fields[i].text_style, fields[i].text_color);

                                    break;
                                default:
                                    Set_Font_Style(fields[i].text_style, fields[i].text_color);
                            }


                            if (fields[i].var3.fill_color != 0)
                                Fill(fields[i].xmin - 1, fields[i].ymin, fields[i].xmax, fields[i].ymax, fields[i].var3.fill_color);


                            Print(fields[i].xmin + 10, fields[i].ymin, fields[i].var1.string);

                        } else {

                            switch (fields[i].var7.shadow)
                            {
                                case 0:
                                    Set_Font_Style(fields[i].text_style, fields[i].text_color);

                                    Set_Font_Highlight_Colors(fields[i].highlight_color);
                                    break;
                                case 1:
                                    Set_Font_Style_Shadow_Up(fields[i].text_style, fields[i].text_color);

                                    Set_Font_Highlight_Colors(fields[i].highlight_color);
                                    break;
                                case -1:
                                    Set_Font_Style_Shadow_Down(fields[i].text_style, fields[i].text_color);

                                    Set_Font_Highlight_Colors(fields[i].highlight_color);
                                    break;
                                default:
                                    Set_Font_Style(fields[i].text_style, fields[i].text_color);

                                    Set_Font_Highlight_Colors(fields[i].highlight_color);
                            }


                            Set_Highlight_Colors_On();

                            if (fields[i].var3.fill_color != 0)
                                Fill(fields[i].xmin - 1, fields[i].ymin, fields[i].xmax, fields[i].ymax, fields[i].var3.fill_color);

                            cursor_change = 0;
                            if (cursor_on != cursor_count / 2) cursor_change = 1;
                            cursor_on = cursor_count / 2;
                            ++cursor_count;
                            if (cursor_count > 3) cursor_count = 0;
                            if (cursor_change != 0)
                            {
                                if (cursor_on == 0)
                                {
                                    j = 0;
                                    while (continuous_string[j] != '_' && j < fields[i].var6.max_characters)

                                        ++j;
                                    continuous_string[j] = 0;

                                } else {

                                    j = 0;
                                    while (continuous_string[j] != 0 && j < fields[i].var6.max_characters - 1)

                                        ++j;
                                    if (j < fields[i].var6.max_characters - 1)
                                        strcat(continuous_string, "_");
                                }
                            }
                            if (fields[i].var2.marker_picture != 0)
                                Draw(fields[i].xmin, fields[i].ymin, fields[i].var2.marker_picture);

                            Print(fields[i].xmin + 10, fields[i].ymin, continuous_string);
                            Set_Normal_Colors_On();
                        }
                }





                if (field_box_mode != 0)
                {
                    if (fields[i].type != 8)
                    {
                        Clip_On();

                        Line(fields[i].xmin, fields[i].ymin, fields[i].xmax, fields[i].ymin, field_outline_color);

                        Line(fields[i].xmin, fields[i].ymin, fields[i].xmin, fields[i].ymax, field_outline_color);

                        Line(fields[i].xmin, fields[i].ymax, fields[i].xmax, fields[i].ymax, field_outline_color);

                        Line(fields[i].xmax, fields[i].ymin, fields[i].xmax, fields[i].ymax, field_outline_color);


                        Clip_Off();
                    }
                }
            }
        }
    }

    if (help_box_mode != 0 && help_list_count != 0)
    {
        for (i = 0; i < help_list_count; i++)
        {
            j = i * 5;

            if (help_struct_pointer[j] != -1)
            {
                Clip_On();
                Line(help_struct_pointer[j + 1], help_struct_pointer[j + 2], help_struct_pointer[j + 3], help_struct_pointer[j + 2], help_field_outline_color);


                Line(help_struct_pointer[j + 1], help_struct_pointer[j + 2], help_struct_pointer[j + 1], help_struct_pointer[j + 4], help_field_outline_color);


                Line(help_struct_pointer[j + 1], help_struct_pointer[j + 4], help_struct_pointer[j + 3], help_struct_pointer[j + 4], help_field_outline_color);


                Line(help_struct_pointer[j + 3], help_struct_pointer[j + 2], help_struct_pointer[j + 3], help_struct_pointer[j + 4], help_field_outline_color);


                Clip_Off();
            }
        }
    }

    Set_Window(old_window_x1, old_window_y1, old_window_x2, old_window_y2);
}





























































































































































































































void Push_Field_Down(short field_num, short mouse_x, short mouse_y)
{
    short i;

    if ((mouse_x >= 0 && mouse_x < 640) && (mouse_y >= 0 && mouse_y < 480))
    {

        Save_Mouse_State();
        if (field_num != down_mouse_button)
        {

            if (down_mouse_button == -1)
            {


                down_mouse_button = field_num;
                Draw_Field(field_num, 1);

                if (fields[field_num].type == 4)
                {
                    mouse_x = Pointer_X();
                    mouse_y = Pointer_Y();
                }



                Set_Pointer_Position(mouse_x, mouse_y);


            } else {

                if (down_mouse_button != field_num)
                {

                    if (fields[down_mouse_button].type != 3 || fields[field_num].type == 3)
                    {

                        if (fields[down_mouse_button].type == 10)
                        {
                            if (fields[field_num].type == 10)
                            {
                                if (fields[field_num].active_flag != 0)
                                    Draw_Field(down_mouse_button, 0);
                            }

                        } else Draw_Field(down_mouse_button, 0);
                    }
                    down_mouse_button = field_num;
                    Draw_Field(field_num, 1);

                    if (fields[field_num].type == 4)
                    {
                        mouse_x = Pointer_X();
                        mouse_y = Pointer_Y();
                    }


                    Set_Pointer_Position(mouse_x, mouse_y);
                }
            }
        }
        Restore_Mouse_State(); }

}

void Assign_Update_Function(void (*function_name)())
{
    update_function = function_name;
}

void Assign_Auto_Function(void (*function_name)(), short delay)
{


    function = function_name;
    auto_active_flag = 1;
    if (delay > 0 && delay < 10)
        auto_function_delay = delay;
    else
        auto_function_delay = 2;
}


void Save_Auto_Function()
{
    function2 = function;
}


void Restore_Auto_Function()
{
    function = function2;
    auto_active_flag = 1;
}


void Deactivate_Auto_Function()
{
    auto_active_flag = 0;
}


void Activate_Auto_Function()
{
    auto_active_flag = 1;
}


void Invoke_Auto_Function()
{
    if (auto_active_flag != 0)
        function();
}

void Invoke_Saved_Auto_Function()
{
    function2();
}

void Quick_Call_Auto_Function()
{
    if (auto_active_flag != 0)
    {
        Mark_Time();
        Set_Page_Off();
        Invoke_Auto_Function();


        Toggle_Pages();
        Release_Time(1);
        if (update_function != 0)
        {
            update_function();
        }

    } else {

        Mark_Time();


        Toggle_Pages();
        Release_Time(1);
        if (update_function != 0)
        {
            update_function(); } }


}


void Call_Auto_Function()
{
    if (auto_active_flag != 0)
    {
        Mark_Time();
        Set_Page_Off();
        Invoke_Auto_Function();


        Toggle_Pages();
        Release_Time(auto_function_delay);

    } else {



        Toggle_Pages();
    }
    if (update_function != 0)
    {
        update_function(); }


}






void Clear_Fields_Above(short field_num)
{

    fields_count = field_num + 1;
    down_mouse_button = -1;

    Mouse_Buffer();
    Mouse_Buffer2();
}


void Clear_Mouse_Buffer()
{
    Mouse_Buffer();
    Mouse_Buffer2();
}


void Set_Field_Outline_Color(short color)
{
    field_outline_color = color;
}

void Set_Help_Field_Outline_Color(short color)
{
    help_field_outline_color = color;
}



void Enable_Mouse_Pressed_Field_Update()
{
    dynamic_field_refresh = 1;
    Mouse_Buffer();
    Mouse_Buffer2();
}


void Disable_Mouse_Pressed_Field_Update()
{
    dynamic_field_refresh = 0;
}








void Reset_Wait_For_Input()
{
    auto_input_variable = 0;
    while (Keyboard_Status()) Read_Key();
    while (Mouse_Button())
    {
        Call_Auto_Function();
    }
    Mouse_Buffer();
    Mouse_Buffer2();
}








short Wait_For_Input()
{
    int esc, mouse_click;
    char character;

    Reset_Wait_For_Input();
    esc = 0;
    mouse_click = 0;
    temp_field_count = fields_count;
    fields_count = 1;
    while (esc == 0)
    {
        Mouse_Movement_Handler();
        if (Mouse_Button() != 0 || Mouse_Buffer() != 0)
        {
            mouse_click = 1;
            esc = 1;
        }
        if (Keyboard_Status() != 0)
        {
            character = Read_Key();

            switch (character)
            {
                case 0x8500:
                    if (Check_Release_Version() != 1)
                    {



                        F11_Key();
                    }
                    break;
                case 0x8600:

                    if (Check_Release_Version() != 1)
                    {



                        Save_Mouse_State();

                        Screen_Flic_Capture();


                        Set_Pointer_Position(Pointer_X(), Pointer_Y());
                        Restore_Mouse_State();
                    }

                    break;
                default:

                    Mouse_Buffer();
                    esc = 1;
            }
        }
        Mouse_Button_Handler();
        Call_Auto_Function();
    }

    if (mouse_click != 0) {

        Mouse_Movement_Handler();
        while (Mouse_Button()) {

            Call_Auto_Function();
        } }

    fields_count = temp_field_count;
    Mouse_Button_Handler();
    Mouse_Buffer();
    Mouse_Buffer2();
    return -1;
}


void Set_Help_List(short *help_pointer, short count)
{
    help_struct_pointer = help_pointer;
    help_list_active = 1;
    help_list_count = count;
}


void Deactivate_Help_List()
{
    help_list_active = 0;
    help_list_count = 0;
    help_struct_pointer = 0;
}


int Check_Help_List()
{   short help_entry_found, mouse_x, mouse_y, i, j;
    help_entry_found = 0;


    mouse_x = Pointer_X();
    mouse_y = Pointer_Y();

    if (help_list_count == 0) return 1;
    for (i = 0; i < help_list_count; i++)
    {
        j = i * 5;

        if (help_struct_pointer[j] != -1)
        {
            if (mouse_x >= help_struct_pointer[j + 1] && mouse_x <= help_struct_pointer[j + 3])
            {

                if (mouse_y >= help_struct_pointer[j + 2] && mouse_y <= help_struct_pointer[j + 4])
                {

                    Draw_Help_Entry(help_struct_pointer[j]);
                    i = help_list_count;
                    return 0;
                }
            }
        }
    }

    return 1;
}








void Mark_Fields(void)
{
    old_fields_count = fields_count;
    old_input_delay = input_delay;
    old_down_mouse_button = down_mouse_button;
    old_auto_input_variable = auto_input_variable;
    old_input_field_active = input_field_active;
    old_active_input_field_number = active_input_field_number;

    fields = &fields[fields_count];
    max_fields_count -= fields_count;
    Clear_Fields();
}


void Release_Fields(void)
{
    fields_count = old_fields_count;
    input_delay = old_input_delay;
    down_mouse_button = old_down_mouse_button;
    auto_input_variable = old_auto_input_variable;
    input_field_active = old_input_field_active;
    active_input_field_number = old_active_input_field_number;

    fields = old_fields;
    max_fields_count = 250;
}

void Restore() { }
void Save_Back(short x, short y) { }
void Put_Mouse(short x, short y) { }
void Mouse_Setup() { }
void Save_Back_Always() { }








































































































































































void Add_String_Field(short x1, short y1, short x2, short y2, char *string, char max_chars, char *normal_colors, char *hi_colors, char style, char use_highlight_colors)
{
    short str_length, ctr;


    memset(&string_field[string_field_count], 0, sizeof(struct s_string_field));

    if (string_field_count == 0) string_field_esc = -1;

    string_field[string_field_count].x1 = x1;
    string_field[string_field_count].y1 = y1;
    string_field[string_field_count].x2 = x2;
    string_field[string_field_count].y2 = y2;

    string_field[string_field_count].text_style = style;
    for (ctr = strlen(string); max_chars > ctr; ctr++)
    {
        string[ctr] = 0;
    }


    string_field[string_field_count].string = string;

    string_field[string_field_count].max_characters = max_chars;

    memcpy(string_field[string_field_count].normal_colors, normal_colors, 8);
    memcpy(string_field[string_field_count].highlight_colors, hi_colors, 8);
    string_field[string_field_count].use_highlight_colors = use_highlight_colors;
    string_field[string_field_count].allow_editing = 1;
    ++string_field_count;
}

void Clear_String_Fields(void)
{
    string_field_first_key = 1;
    string_field_count = 0;
    string_field_chosen = -1;
    prev_string_field_chosen = -1;
    string_field_exit_value = -1;
    string_field_current_char = 0;
    string_field_esc = -1;
    simtex_field_chosen = -1;
}

void Disable_All_String_Fields(void)
{
    short ctr;
    for (ctr = 0; string_field_count > ctr; ctr++)
        string_field[ctr].allow_editing = 0;
}

void Disable_String_Field(short string_field_index)
{
    if (string_field_index > -1 && string_field_count > string_field_index)
        string_field[string_field_index].allow_editing = 0;
}

void Enable_All_String_Fields(void)
{
    short ctr;
    for (ctr = 0; string_field_count > ctr; ctr++)
        string_field[ctr].allow_editing = 1;
}

void Enable_String_Field(short string_field_index)
{
    if (string_field_index > -1 && string_field_count > string_field_index)
        string_field[string_field_index].allow_editing = 1;
}

void Draw_Cursor_Pos(short cx, short cy, char *colors)
{
    short ctr;
    for (ctr = 0; ctr < 6; ctr++)
    {
        Clipped_Dot(cx + ctr + 3, cy + 2, colors[ctr + 1]);
        Clipped_Dot(cx + ctr + 3, cy + 3, colors[ctr + 1]);
    }
}

void Handle_String_Fields(void)
{
    short mb, ctr, string_width, character, max_characters, px, py, cursor_offset, auto_field;
    char string_field_hit;




    cursor_offset = 0;

    string_field_hit = 0;

    string_field_exit_value = 0;

    px = Pointer_X();
    py = Pointer_Y();

    mb = Mouse_Button();
    if (mb != 0)
    {
        string_field_hit = Scan_Only_String_Fields(px, py, &string_field_chosen, &string_field_current_char, &string_field_active_slot);
    }

    if (string_field_chosen != -1 && string_field[string_field_chosen].allow_editing != 0)
    {

        character = Read_Character_And_Scan_Mb();
        max_characters = string_field[string_field_chosen].max_characters;

        if (character > 0)
        {
            if (character == 0x1c0d)
            {
                string_field[string_field_chosen].string[string_field_current_char] = 0;
                string_field_chosen = -1;
                string_field_exit_value = 0x1c0d;
            } else if (character == 0x11b) {

                string_field[string_field_chosen].string[string_field_current_char] = 0;
                string_field_chosen = -1;
                string_field_esc = string_field_active_slot;
                string_field_exit_value = 0x11b;
            } else if (character == 0xe08) {

                if (string_field_first_key != 0 && string_field[string_field_chosen].string[string_field_current_char] == 0)
                {

                    string_field_first_key = 0;
                    string_field_current_char = 0;
                    memset(string_field[string_field_chosen].string, 0, string_field[string_field_chosen].max_characters);

                } else {

                    max_characters = string_field[string_field_chosen].max_characters;
                    string_field_current_char = (string_field_current_char - 1 > 0) ? string_field_current_char - 1 : 0;
                    memset(string_field[string_field_chosen].string + string_field_current_char, 0, string_field[string_field_chosen].max_characters - string_field_current_char);
                    string_field[string_field_chosen].string[string_field_current_char] = 0;
                }

                if (string_field_current_char == 0)
                {
                    memset(string_field[string_field_chosen].string, 0, string_field[string_field_chosen].max_characters);
                }
            } else if (character == 0xe7f) {

                string_field_first_key = 0;
                string_field_current_char = 0;
                memset(string_field[string_field_chosen].string, 0, string_field[string_field_chosen].max_characters);
            } else if (character == 0x4be0) {

                string_field_current_char = (string_field_current_char - 1 > 0) ? string_field_current_char - 1 : 0;
            } else if (character == 0x4de0) {

                string_field_current_char = (string_field_current_char + 1 > max_characters) ? max_characters : string_field_current_char + 1;
            } else if (string_field_current_char < max_characters - 1) {






                character = character % 256;
                if (character > 31 && character < 126)
                {
                    string_field[string_field_chosen].string[string_field_current_char] = character;
                    string_field_current_char = (string_field_current_char + 1 > max_characters) ? max_characters : string_field_current_char + 1;
                    string_field_first_key = 0;
                }
            }
        } else if (character < 0) {
            short prior_active;
            prior_active = string_field_active_slot;
            string_field[string_field_chosen].string[string_field_current_char] = 0;

            prev_string_field_chosen = string_field_chosen;

            simtex_field_chosen = Scan_All_Fields(Pointer_X(), Pointer_Y());

            if (prev_string_field_chosen != string_field_chosen)
            {
                string_field_first_key = 1;
            }

            if (simtex_field_chosen == -1 && string_field_active_slot != prior_active)
            {

                string_field_esc = prior_active;
            }

            string_field_exit_value = -simtex_field_chosen;
        }
    }

    Print_String_Fields();
}



















































































































void Print_String_Fields(void)
{
    short ctr, field_height, font_height;



    Set_String_Font_Colors();
    for (ctr = 0; string_field_count > ctr; ctr++)
    {
        if (*string_field[ctr].string != 0)
        {
            Set_Font_Style(string_field[ctr].text_style, string_field[ctr].current_colors);
            font_height = Get_Font_Height();
            field_height = string_field[ctr].y2 - string_field[ctr].y1 + 1;
            Print(string_field[ctr].x1 + string_field_x_offset, string_field[ctr].y1, string_field[ctr].string);
        }

        if (string_field_chosen != -1 && string_field[string_field_chosen].allow_editing != 0 && ctr == string_field_chosen)
        {
            short cx, cy, w;
            char string[200];




            Set_Font_Style(string_field[ctr].text_style, string_field[ctr].current_colors);
            font_height = Get_Font_Height();
            field_height = string_field[ctr].y2 - string_field[ctr].y1 + 1;

            if (strlen(string_field[string_field_chosen].string) >= 200 || string_field_current_char >= 200)
            {

                w = Get_String_Width(string_field[string_field_chosen].string);
            } else {

                strcpy(string, string_field[string_field_chosen].string);
                string[string_field_current_char] = 0;
                w = Get_String_Width(string);
            }

            cx = string_field[string_field_chosen].x1 + w;
            cy = string_field[string_field_chosen].y1 + font_height;

            if (string_field_draw_cursor != 0)
                Draw_Cursor_Pos(cx, cy, string_field[string_field_chosen].current_colors); }
    }

}
























































short Read_Character_And_Scan_Mb(void)
{
    char done = 0;
    short key, mb, status;



    while (done == 0)
    {
        status = Keyboard_Status();
        mb = Mouse_Button();
        if (status == 0 && mb == 0) done = 0;
        else done = 1;
    }

    key = Read_Key();

    if (mb != 0) return -1;
    return key;
}






short Scan_All_Fields(short px, short py)
{
    char found = Scan_Only_String_Fields(px, py, &string_field_chosen, &string_field_current_char, &string_field_active_slot);
    short field_num = -1;
    short ctr;

    if (found == 0)
    {
        for (ctr = 0; ctr < fields_count && found == 0; ctr++)
        {
            if ((px >= fields[ctr].xmin && px <= fields[ctr].xmax) && (py >= fields[ctr].ymin && py <= fields[ctr].ymax))
            {

                found = 1;
                field_num = ctr;
            }
        }
    }

    return field_num;
}

char Scan_Only_String_Fields(short px, short py, short *field_edited, char *character, signed char *slot)
{
    short ctr;
    char found = 0;
    for (ctr = 0; string_field_count > ctr && found == 0; ctr++)
    {
        if ((px >= string_field[ctr].x1 && px < string_field[ctr].x2) && (py >= string_field[ctr].y1 && py < string_field[ctr].y2))
        {

            *field_edited = ctr;
            *character = strlen(string_field[ctr].string);
            *slot = ctr;
            found = 1;
        }
    }

    return found;
}

void Set_String_Font_Colors(void)
{
    short ctr, color_num;

    for (ctr = 0; string_field_count > ctr; ctr++)
    {
        if (string_field_active_slot == ctr && string_field[ctr].use_highlight_colors != 0)
        {

            memcpy(string_field[ctr].current_colors, string_field[ctr].highlight_colors, 8);
        } else {

            memcpy(string_field[ctr].current_colors, string_field[ctr].normal_colors, 8);
        }
    }
}












void Fill_Edited_String_Field(void)
{
    if (string_field_chosen != -1)
    {   short fill_x1, fill_y1, fill_x2, fill_y2;
        fill_x1 = string_field[string_field_chosen].x1;
        fill_y1 = string_field[string_field_chosen].y1;
        fill_x2 = string_field[string_field_chosen].x2;
        fill_y2 = string_field[string_field_chosen].y2;
        Fill(fill_x1, fill_y1, fill_x2, fill_y2, 0); }
}


short Add_Irregular_Button_Field(short field_x1, short field_y1, short field_x2, short field_y2, char *string, char *pict_seg, short draw_x, short draw_y, char *hotkey, unsigned short button_sound)
{
    short x;
    if (fields_count > max_fields_count)
    {   char string[80];

        sprintf(string, "Maximum number of button fields exceeded (%d)", max_fields_count);
        Exit_With_Message(string); }
    x = 0;


    fields[fields_count].xmin = field_x1;
    fields[fields_count].ymin = field_y1;
    fields[fields_count].var1.string = string;
    fields[fields_count].xmax = field_x2;
    fields[fields_count].ymax = field_y2;
    fields[fields_count].text_style = Get_Current_Font_Style();
    fields[fields_count].text_color = Get_Current_Font_Color();
    fields[fields_count].button_sound = button_sound;
    fields[fields_count].var6.pict_seg = pict_seg;
    fields[fields_count].var4.full_store = Get_Full_Store_Flag(pict_seg);

    fields[fields_count].hotkey = *hotkey;
    if (fields[fields_count].hotkey > 96 && fields[fields_count].hotkey < 123)
        fields[fields_count].hotkey = fields[fields_count].hotkey - 32;





    fields[fields_count].var2.grid_width = draw_x;
    fields[fields_count].var3.grid_height = draw_y;

    fields[fields_count].type = 13;
    ++fields_count;
    return fields_count - 1;

}

unsigned char Get_Alt_Alpha_Key(short character)
{   unsigned char alpha_key;
    alpha_key = 255;

    switch (character)
    {
        case 0x1e00: alpha_key = 'A'; break;
        case 0x3000: alpha_key = 'B'; break;
        case 0x2e00: alpha_key = 'C'; break;
        case 0x2000: alpha_key = 'D'; break;
        case 0x1200: alpha_key = 'E'; break;
        case 0x2100: alpha_key = 'F'; break;
        case 0x2200: alpha_key = 'G'; break;
        case 0x2300: alpha_key = 'H'; break;
        case 0x1700: alpha_key = 'I'; break;
        case 0x2400: alpha_key = 'J'; break;
        case 0x2500: alpha_key = 'K'; break;
        case 0x2600: alpha_key = 'L'; break;
        case 0x3200: alpha_key = 'M'; break;
        case 0x3100: alpha_key = 'N'; break;
        case 0x1800: alpha_key = 'O'; break;
        case 0x1900: alpha_key = 'P'; break;
        case 0x1000: alpha_key = 'Q'; break;
        case 0x1300: alpha_key = 'R'; break;
        case 0x1f00: alpha_key = 'S'; break;
        case 0x1400: alpha_key = 'T'; break;
        case 0x1600: alpha_key = 'U'; break;
        case 0x2f00: alpha_key = 'V'; break;
        case 0x1100: alpha_key = 'W'; break;
        case 0x2d00: alpha_key = 'X'; break;
        case 0x1500: alpha_key = 'Y'; break;
        case 0x2c00: alpha_key = 'Z'; break;
        case 0x7800: alpha_key = '0'; break;
        case 0x7900: alpha_key = '1'; break;
        case 0x7a00: alpha_key = '2'; break;
        case 0x7b00: alpha_key = '3'; break;
        case 0x7c00: alpha_key = '4'; break;
        case 0x7d00: alpha_key = '5'; break;
        case 0x7e00: alpha_key = '6'; break;
        case 0x7f00: alpha_key = '7';
    }

    return alpha_key;
}

short Add_Multi_Hot_Key_Field(char *string)
{
    if (fields_count >= max_fields_count)
        Exit_With_Message("You exceeded the max number of fields (150)");

    memset(&fields[fields_count], 0, sizeof(struct s_fields));

    fields[fields_count].xmin = -1;
    fields[fields_count].xmax = -1;
    fields[fields_count].ymin = -1;
    fields[fields_count].ymax = -1;

    fields[fields_count].type = 8;


    fields[fields_count].var1.string = string;


    fields[fields_count].var2.hotkey_offset = 0;

    fields[fields_count].var3.total_keys = strlen(string);

    multi_hotkey_active_field = 1;

    ++fields_count;
    return fields_count - 1;
}

void Clear_Multi_Hot_Key_Offsets(void)
{
    short field_ctr;
    for (field_ctr = 0; field_ctr < fields_count; field_ctr++)
    {
        if (fields[field_ctr].type == 8)
        {
            fields[field_ctr].var2.hotkey_offset = 0;
        }
    }
}
































short Check_Multi_Hot_Key_Fields(short ascii_char)
{
    short fields_ctr, char_ctr, field_num;

    field_num = -1;

    for (fields_ctr = 0; fields_ctr < fields_count && field_num == -1; fields_ctr++)
    {
        if (fields[fields_ctr].type == 8)
        {   short next_char;
            next_char = fields[fields_ctr].var2.hotkey_offset;
            if (fields[fields_ctr].var1.string[next_char] == ascii_char)
            {
                ++fields[fields_ctr].var2.hotkey_offset;
                if (fields[fields_ctr].var2.hotkey_offset == fields[fields_ctr].var3.total_keys)
                {
                    field_num = fields_ctr; }
            }

    } }

    return field_num;
}










































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































void Draw_Field(short field_num, short up_down_flag)
{
    short i, height, space, var_segment, var_offset, temp_value;


    if (draw_fields_flag != 0)
    {
        switch (fields[field_num].type)
        {   short draw_x, draw_y;
            case 0:
            case 13:





                if (fields[field_num].type == 13)
                {
                    draw_x = fields[field_num].var2.grid_width;
                    draw_y = fields[field_num].var3.grid_height;
                } else {

                    draw_x = fields[field_num].xmin;
                    draw_y = fields[field_num].ymin;
                }

                if (up_down_flag == 0)
                {
                    Reset_Animation_Frame(fields[field_num].var6.pict_seg);
                    Draw(draw_x, draw_y, fields[field_num].var6.pict_seg);
                    if (fields[field_num].var1.string != 0 && *fields[field_num].var1.string == 0)
                    {
                        Set_Font_Style(fields[field_num].text_style, fields[field_num].text_color);

                        height = (Get_Font_Height() - 1) / 2;
                        Print_Centered(fields[field_num].xmin + (fields[field_num].xmax - fields[field_num].xmin) / 2, fields[field_num].ymin + (fields[field_num].ymax - fields[field_num].ymin) / 2 - height, fields[field_num].var1.string);
                    }




                } else {

                    if (fields[field_num].var4.full_store == 0)
                    {
                        Reset_Animation_Frame(fields[field_num].var6.pict_seg);
                        Draw(draw_x, draw_y, fields[field_num].var6.pict_seg);

                    } else {

                        Set_Animation_Frame(fields[field_num].var6.pict_seg, 1); }


                    Draw(draw_x, draw_y, fields[field_num].var6.pict_seg);
                    if (fields[field_num].var1.string != 0 && *fields[field_num].var1.string == 0)
                    {
                        Set_Font_Style(fields[field_num].text_style, fields[field_num].text_color);

                        height = (Get_Font_Height() - 1) / 2;
                        Print_Centered(fields[field_num].xmin + (fields[field_num].xmax - fields[field_num].xmin) / 2 + down_x, fields[field_num].ymin + (fields[field_num].ymax - fields[field_num].ymin) / 2 + down_y - height, fields[field_num].var1.string);
                    }
                }



                break;
            case 1:

                if (up_down_flag == 0 || *fields[field_num].var3.variable == 1)
                {
                    Reset_Animation_Frame(fields[field_num].var6.pict_seg);
                    Draw(fields[field_num].xmin, fields[field_num].ymin, fields[field_num].var6.pict_seg);

                    if (fields[field_num].var1.string != 0 && *fields[field_num].var1.string == 0)
                    {
                        Set_Font_Style(fields[field_num].text_style, fields[field_num].text_color);
                        height = (Get_Font_Height() - 1) / 2;
                        Print_Centered(fields[field_num].xmin + (fields[field_num].xmax - fields[field_num].xmin) / 2, fields[field_num].ymin + (fields[field_num].ymax - fields[field_num].ymin) / 2 - height, fields[field_num].var1.string);
                    }




                } else {

                    if (fields[field_num].var4.full_store == 0)
                    {
                        Reset_Animation_Frame(fields[field_num].var6.pict_seg);
                        Draw(fields[field_num].xmin, fields[field_num].ymin, fields[field_num].var6.pict_seg);


                    } else {

                        Set_Animation_Frame(fields[field_num].var6.pict_seg, 1); }

                    Draw(fields[field_num].xmin, fields[field_num].ymin, fields[field_num].var6.pict_seg);

                    if (fields[field_num].var1.string != 0 && *fields[field_num].var1.string == 0)
                    {
                        Set_Font_Style(fields[field_num].text_style, fields[field_num].text_color);
                        height = (Get_Font_Height() - 1) / 2;
                        Print_Centered(fields[field_num].xmin + (fields[field_num].xmax - fields[field_num].xmin) / 2 + down_x, fields[field_num].ymin + (fields[field_num].ymax - fields[field_num].ymin) / 2 + down_y - height, fields[field_num].var1.string);
                    }
                }



                break;
            case 2:

                if (*fields[field_num].var3.variable == 0 && up_down_flag != 1)
                {
                    Reset_Animation_Frame(fields[field_num].var6.pict_seg);
                    Draw(fields[field_num].xmin, fields[field_num].ymin, fields[field_num].var6.pict_seg);

                    if (fields[field_num].var1.string != 0 && *fields[field_num].var1.string == 0)
                    {
                        Set_Font_Style(fields[field_num].text_style, fields[field_num].text_color);
                        height = (Get_Font_Height() - 1) / 2;
                        Print_Centered(fields[field_num].xmin + (fields[field_num].xmax - fields[field_num].xmin) / 2, fields[field_num].ymin + (fields[field_num].ymax - fields[field_num].ymin) / 2 - height, fields[field_num].var1.string);
                    }




                } else {

                    if (fields[field_num].var4.full_store == 0)
                    {
                        Reset_Animation_Frame(fields[field_num].var6.pict_seg);
                        Draw(fields[field_num].xmin, fields[field_num].ymin, fields[field_num].var6.pict_seg);


                    } else {

                        Set_Animation_Frame(fields[field_num].var6.pict_seg, 1); }

                    Draw(fields[field_num].xmin, fields[field_num].ymin, fields[field_num].var6.pict_seg);

                    if (fields[field_num].var1.string != 0 && *fields[field_num].var1.string == 0)
                    {
                        Set_Font_Style(fields[field_num].text_style, fields[field_num].text_color);
                        height = (Get_Font_Height() - 1) / 2;
                        Print_Centered(fields[field_num].xmin + (fields[field_num].xmax - fields[field_num].xmin) / 2 + down_x, fields[field_num].ymin + (fields[field_num].ymax - fields[field_num].ymin) / 2 + down_y - height, fields[field_num].var1.string);
                    }
                }



                break;
            case 3:

                if (up_down_flag == 0)
                {
                    *fields[field_num].var3.variable = -1000;

                } else {

                    *fields[field_num].var3.variable = fields[field_num].var2.set_value;
                }
                i = field_num;
                if (*fields[i].var3.variable != fields[i].var2.set_value)
                {
                    Reset_Animation_Frame(fields[i].var6.pict_seg);
                    Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                    if (fields[field_num].var1.string != 0 && *fields[field_num].var1.string == 0)
                    {
                        Set_Font_Style(fields[i].text_style, fields[i].text_color);
                        height = (Get_Font_Height() - 1) / 2;
                        Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 - height, fields[i].var1.string);
                    }



                } else {

                    if (fields[i].var4.full_store == 0)
                    {
                        Reset_Animation_Frame(fields[i].var6.pict_seg);
                        Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);

                    } else {

                        Set_Animation_Frame(fields[i].var6.pict_seg, 1); }

                    Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                    if (fields[field_num].var1.string != 0 && *fields[field_num].var1.string == 0)
                    {
                        Set_Font_Style(fields[i].text_style, fields[i].text_color);
                        height = (Get_Font_Height() - 1) / 2;
                        Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2 + down_x, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 + down_y - height, fields[i].var1.string);
                    }
                }




                break;
            case 12:

                pointer_offset = Get_Pointer_Offset();

                if (up_down_flag == 1)
                {
                    *fields[field_num].var4.xpos = (Pointer_X() + pointer_offset - fields[field_num].xmin) / fields[field_num].var2.grid_width;

                    *fields[field_num].var5.ypos = (Pointer_Y() + pointer_offset - fields[field_num].ymin) / fields[field_num].var3.grid_height;


                    if (*fields[field_num].var4.xpos > (fields[field_num].xmax - fields[field_num].xmin) / fields[field_num].var2.grid_width)

                        *fields[field_num].var4.xpos = (fields[field_num].xmax - fields[field_num].xmin) / fields[field_num].var2.grid_width;


                    if (*fields[field_num].var5.ypos > (fields[field_num].ymax - fields[field_num].ymin) / fields[field_num].var3.grid_height)

                        *fields[field_num].var5.ypos = (fields[field_num].ymax - fields[field_num].ymin) / fields[field_num].var3.grid_height;


                    if (*fields[field_num].var4.xpos < 0)
                        *fields[field_num].var4.xpos = 0;
                    if (*fields[field_num].var5.ypos < 0)
                        *fields[field_num].var5.ypos = 0;
                }
                break;
            case 6:

                if (up_down_flag == 1)

                    Find_Bar_Position(field_num);

                break;
            case 4:

                if (up_down_flag == 1)

                    Input_String(field_num); } }







}

void Clear_Fields(void)
{
    fields_count = 1;
    input_delay = 0;
    down_mouse_button = -1;
    auto_input_variable = 0;
    input_field_active = 0;
    active_input_field_number = -1;
    multi_hotkey_active_field = 0;

    Mouse_Buffer();
    Mouse_Buffer2();

}


void Clipped_Dot(short x, short y, short color)
{
    if (!(x >= screen_window_x1 && x <= screen_window_x2 && y >= screen_window_y1 && y <= screen_window_y2))
    {
        return;
    }

    Dot(x, y, color);

}







short Add_Clipped_Button_Field(short xmin, short ymin, char *string, char *pict_seg, char *hotkey, short button_sound)
{


    if (clipping_flag == 1)
    {   short button_width, button_height;
        button_width = ((short *)pict_seg)[0];
        button_height = ((short *)pict_seg)[1];

        if (!(xmin >= screen_window_x1 && xmin + button_width <= screen_window_x2 && ymin >= screen_window_y1 && ymin + button_height <= screen_window_y2))
        {



            return -1000; } }

    if (fields_count >= max_fields_count)
    {

        Exit_With_Message(field_exceed_message);
    }
    Add_Button_Info(xmin, ymin, string, pict_seg, hotkey, button_sound);

    fields[fields_count].type = 0;
    ++fields_count;
    return fields_count - 1;
}



short Get_List_Field(int title_x1, int title_y1, int fill_width, char *title_string, char *text_string, int string_width, short *variable, signed char *active_flag, int select_fill_type, int sfill1, int sfill2, int sfill3, int sfill4, int help_entry)
{
    int esc, i, total_items, vertical_space, font_height, ymin, title_x2, title_field, choice, copy_flag, item_track, active;
    short title_var;
    char *string_address, *current_color;
    short current_style;
    char *highlight_color, *special_color;






    exit_the_list_field = 0;
    list_field_on = 1;
    Set_Input_Delay(1);
    Clear_Fields();

    title_x2 = title_x1 + fill_width;

    font_height = Get_Font_Height();
    vertical_space = font_height + Get_Font_Vertical_Spacing();

    esc = 0;
    i = 0;
    total_items = 0;
    string_address = text_string;
    ymin = title_y1;
    choice = -1;

    while (esc == 0)
    {

        if (*string_address != 0)
        {
            if (total_items == 0)
            {
                if (active_flag[i] != 0 || active_flag == 0)
                {
                    choice = i;
                    total_items = 1;
                }
            }
            ymin += vertical_space;

            if (active_flag == 0) active = 1;
            else active = active_flag[i];
            Add_String_List_Field(title_x1, ymin, fill_width, string_address, active, variable, i, select_fill_type, sfill1, sfill2, sfill3, sfill4, "", help_entry);



            ++i;

        } else esc = 1;
        string_address += string_width;
    }

    total_items = i;

    current_style = Get_Current_Font_Style();
    current_color = Get_Current_Font_Color();
    highlight_color = Get_Current_Highlight_Color();
    special_color = Get_Current_Special_Color();

    Set_Font_Style(current_style, current_color);

    for (i = 0; i < 8; i++)
    {
        list_normal_color[i] = current_color[i];
        list_special_colors[i] = special_color[i];
        list_highlight_colors[i] = highlight_color[i];
    }




    title_var = 0;
    title_field = Add_String_List_Field(title_x1, title_y1, fill_width, title_string, 1, &title_var, 1, 0, 0, 0, 0, 0, "", default_help_entry);


    if (*variable < 0 || *variable >= total_items || *variable < choice)
    {
        if (choice >= 0 && choice < total_items)
        {
            *variable = (unsigned char)fields[choice + 1].var2.set_value;

        } else *variable = -1;
    }

    esc = 0;
    copy_flag = 0;
    choice = 0;
    while (esc == 0)
    {
        Mark_Time();

        choice = Get_Input();

        if (choice != 0) esc = 1;
        if ((choice > 0 && (active_flag[choice - 1] == 0 && active_flag != 0)) || choice == title_field)
        {
            esc = 0;
        }
        if (exit_the_list_field == 1)
        {
            esc = 1;
        }


        if (esc != 0) break;

        Set_Page_Off();
        Invoke_Auto_Function();

        if (list_field_scan_flag != 0)
        {
            item_track = Scan_Input();

            if (item_track != title_field)
            {
                if (item_track > 0) *variable = (unsigned char)fields[item_track].var2.set_value;
            }
        }

        Toggle_Pages();
        Release_Time(auto_function_delay);
    }

    Clear_Fields();
    list_field_on = 0;
    list_field_scan_flag = 1;
    Mouse_Buffer();
    Mouse_Buffer2();

    if (choice < 0) return -1;
    return choice - 1;
}

void Exit_List_Field(void)
{
    exit_the_list_field = 1;
}


short Add_String_List_Field(int x1, int y1, int width, char *string, int active_flag, short *variable, int set_value, int fill_type, int fill_param1, int fill_param2, int fill_param3, int fill_param4, char *hotkey, int help_entry)
{

    fields[fields_count].xmin = x1;
    fields[fields_count].ymin = y1 - 1;
    fields[fields_count].text_style = Get_Current_Font_Style();
    fields[fields_count].text_color = list_normal_color;
    fields[fields_count].highlight_color = list_highlight_colors;
    fields[fields_count].var7.color_array = list_special_colors;

    fields[fields_count].xmax = x1 + width;
    fields[fields_count].ymax = Get_Font_Height() + y1 + 1;

    fields[fields_count].var2.set_value = set_value;
    fields[fields_count].hotkey = *hotkey;
    fields[fields_count].active_flag = active_flag;
    if (fields[fields_count].hotkey > 96 && fields[fields_count].hotkey < 123)
        fields[fields_count].hotkey = fields[fields_count].hotkey - 32;

    fields[fields_count].var1.string = string;

    fields[fields_count].var3.variable = variable;

    fields[fields_count].fill_type = fill_type;
    fields[fields_count].var4.fill_param1 = fill_param1;
    fields[fields_count].var5.fill_param2 = fill_param2;
    fields[fields_count].var6.fill_param3 = fill_param3;

    fields[fields_count].type = 10;

    ++fields_count;
    return fields_count - 1;
}




















short Interpret_Keyboard_Input(short *field_num)
{
    short count, key, mouse_x, mouse_y, current_field, next_field, i, character, clear_hotkeys, original_character, fkey_hit;

    char temp_string[40]; fkey_hit = 0;


    character = Read_Key();

    if (selected_count >= fields_count) selected_count = 0;
    count = selected_count + 1;

    original_character = character;



    fkey_hit = 0;
    switch (character)
    {
            case 0x3b00: fkey_hit = -1001; break;
            case 0x3c00: fkey_hit = -1002; break;
            case 0x3d00: fkey_hit = -1003; break;
            case 0x3e00: fkey_hit = -1004; break;
            case 0x3f00: fkey_hit = -1005; break;
            case 0x4000: fkey_hit = -1006; break;
            case 0x4100: fkey_hit = -1007; break;
            case 0x4200: fkey_hit = -1008; break;
            case 0x4300: fkey_hit = -1009; break;
            case 0x4400: fkey_hit = -1010; break;

            case 0x6800: fkey_hit = -1101; break;
            case 0x6900: fkey_hit = -1102; break;
            case 0x6a00: fkey_hit = -1103; break;
            case 0x6b00: fkey_hit = -1104; break;
            case 0x6c00: fkey_hit = -1105; break;
            case 0x6d00: fkey_hit = -1106; break;
            case 0x6e00: fkey_hit = -1107; break;
            case 0x6f00: fkey_hit = -1108; break;
            case 0x7000: fkey_hit = -1109; break;
            case 0x7100: fkey_hit = -1110; break;

            case 0x1f0: fkey_hit = -1500;
    }

    if (fkey_hit < 0)
    {
        *field_num = fkey_hit;
        return character; }
    if (multi_hotkey_active_field != 0)
    {   unsigned char ascii; short hotkey_field;
        ascii = Get_Alt_Alpha_Key(character);
        hotkey_field = Check_Multi_Hot_Key_Fields(ascii);
        if (hotkey_field > -1)
        {
            *field_num = hotkey_field;
            return -1; } }

    character = character % 256;




    if (character == 0) character = original_character;

    if (character > 96 && character < 123)
    {
        character -= 32;
    }

















    count = fields_count;

























































    if (count < fields_count)
    {
        *field_num = count;
        if (fields[count].xmin < 640 && fields[count].ymin < 480)
        {
            Save_Mouse_State();
            x_pointer = fields[count].xmin + (fields[count].xmax - fields[count].xmin) / 2;

            y_pointer = fields[count].ymin + (fields[count].ymax - fields[count].ymin) / 2;

            if (x_pointer < 640 && y_pointer < 480)
            {
            }






            Restore_Mouse_State();
        }























    } else {

        next_field = *field_num;
        *field_num = next_field;
    }
















    for (count = 0; count < fields_count; count++)
    {

        if (active_input_field_number == -1 && fields[count].hotkey == character)
        {

            *field_num = count;
            break;
        }
    }

    if (fields[*field_num].hotkey != character) character = original_character;
    return character;
}











short Interpret_Mouse_Input(void)
{
    short i, j, m, mouse_x, mouse_y, button_number, valid, xmin, ymin, xmax, ymax, field_type, field_num, character, return_value;
    char clear_multi_hotkey_fields; field_num = 0;

    return_value = 0;
    clear_multi_hotkey_fields = 0;

    field_num = 0;
    down_mouse_button = -1;
    button_number = 0;
    auto_input_variable = 0;

    mouse_x = Pointer_X();
    mouse_y = Pointer_Y();
    pointer_offset = Get_Pointer_Offset();

    if (Keyboard_Status() != 0)
    {

        character = Interpret_Keyboard_Input(&field_num);


        if ((character == 0 || field_num < 0) || character == -1)
        {
            Mouse_Button_Handler();
            return_value = field_num;
            clear_multi_hotkey_fields = 1;
            goto done;
        }

        if (character == -31488 && Check_Release_Version() != 1)
            F11_Key();

        if (character == -31232)
        {
            Save_Mouse_State();

            Screen_Flic_Capture();


            Set_Pointer_Position(Pointer_X(), Pointer_Y());
            Restore_Mouse_State();
        }

        if (character == 0x11b && mouse_cancel_disabled == 0)
        {
            return_value = -1;
            clear_multi_hotkey_fields = 1;
            goto done;
        }

        if (character == 0x2960 && Check_Release_Version() == 0)
        {
            if (field_box_mode == 0) field_box_mode = 1;
            else field_box_mode = 0;
        }

        if (character == 0x297e && Check_Release_Version() == 0)
        {
            if (help_box_mode == 0) help_box_mode = 1;
            else help_box_mode = 0;
        }











        if (field_num != 0 && fields[field_num].hotkey == character)
        {

            if (fields[field_num].type == 6)
            {
                Mouse_Button_Handler();
                return_value = 0;
                goto done;
            }




            if (field_num != 0)
            {






                Push_Field_Down(field_num, mouse_x, mouse_y);

                Mouse_Button_Handler();
                switch (fields[field_num].type)
                {
                    case 2:
                        if (*fields[field_num].var3.variable == 0)
                            *fields[field_num].var3.variable = 1;
                        break;
                    case 9:

                        down_mouse_button = -1;
                        return_value = fields[field_num].var1.x;
                        goto done;
                    case 1:

                        if (*fields[field_num].var3.variable == 0)
                            *fields[field_num].var3.variable = 1;
                        else
                            *fields[field_num].var3.variable = 0;
                }
            }





            if (fields[field_num].type != 7 && fields[field_num].type != 8)
            {

                Quick_Call_Auto_Function();
            }

            down_mouse_button = -1;

            return_value = field_num;
            goto done;
        }






        if (character == 0x1c0d || character == -8179)
        {

            if (input_field_active != 0)
            {
                i = active_input_field_number;
                Copy_Continuous_String();


                if (mouse_auto_exit == 0) Quick_Call_Auto_Function();

                down_mouse_button = -1;
                return_value = i;
                input_field_active = 0;
                active_input_field_number = -1;
                goto done;
            }

            i = Scan_Field();
            if (i == 0) return 0;

            if (i > 0)
            {
                if (fields[i].type == 11)
                {
                    if (input_field_active == 0)
                    {

                        strcpy(continuous_string, fields[i].var1.string);
                        cursor_count = 0;
                        cursor_on = 0;
                        input_field_active = 1;
                        active_input_field_number = i;

                    } else {

                        if (active_input_field_number != i)
                        {
                            Copy_Continuous_String();

                            cursor_count = 0;
                            cursor_on = 0;
                            active_input_field_number = i;

                        } else {

                            j = 0;
                            while (continuous_string[j] != 0 && j < fields[i].var6.max_characters)

                                ++j;
                            if (j != 0)
                            {
                                if (continuous_string[j - 1] == '_') --j;
                            }
                            continuous_string[j] = 0;
                            cursor_count = 0;
                            active_input_field_number = -1;
                            strcpy(fields[i].var1.string, continuous_string);
                        }
                    }

                } else {

                    if (input_field_active != 0 && fields[i].type != 11)
                    {

                        j = 0;
                        while (continuous_string[j] != 0 && j < fields[active_input_field_number].var6.max_characters)

                            ++j;
                        if (j != 0)
                        {
                            if (continuous_string[j - 1] == '_') --j;
                        }
                        continuous_string[j] = 0;
                        strcpy(fields[active_input_field_number].var1.string, continuous_string);

                        cursor_count = 0;
                        input_field_active = 0;
                        active_input_field_number = -1;
                    }
                }
            }

            if (i != 0)
            {
                if (fields[i].type != 6 && fields[i].type != 11)
                {
                    Push_Field_Down(i, mouse_x, mouse_y);
                }
                Mouse_Button_Handler();

                switch (fields[i].type)
                {
                    case 2:
                        if (*fields[i].var3.variable == 0)
                            *fields[i].var3.variable = 1;
                        break;
                    case 9:

                        down_mouse_button = -1;
                        return_value = fields[i].var1.x;
                        goto done;
                    case 1:

                        if (*fields[i].var3.variable == 0)
                            *fields[i].var3.variable = 1;
                        else
                            *fields[i].var3.variable = 0;
                }





                if (mouse_auto_exit == 0) Quick_Call_Auto_Function();

                down_mouse_button = -1;
                return_value = i;
                goto done;
            }

            if (list_field_on != 0)
            {
                for (i = 1; i < fields_count; i++)
                {
                    if (fields[i].type == 10 && *fields[i].var3.variable == fields[i].var2.set_value && fields[i].active_flag != 0)
                    {


                        down_mouse_button = -1;
                        return_value = i;
                        goto done;
                    }
                }
            }
        }




        if (character == 0xd2b || character == 0xc2d)
        {
            i = Scan_Field();

            if (i != 0)
            {
                if (fields[i].type == 6)
                {
                    if (character == 0xd2b) Increment_Scroll_Bar(i);
                    if (character == 0xc2d) Decrement_Scroll_Bar(i);
                    Mouse_Button_Handler();
                    down_mouse_button = -1;
                    return_value = i;
                    goto done;
                }
            }
        }

        if (input_field_active > 0)
        {
            if (character == 0x11b)
            {
                if (input_field_active == 1)
                {
                    strcpy(continuous_string, fields[active_input_field_number].var1.string);
                }
                input_field_active = 0;
                return_value = -active_input_field_number;
                active_input_field_number = -1;
                cursor_count = 0;
                cursor_on = 0;
                goto done; }
            if (character == 0xe7f)
            {
                continuous_string[0] = 0;
                active_input_field_first = 0;
            } else if (character != 0xe08) {

                character = character % 256;

                active_input_field_first = 0;


                if (character >= 32 && character <= 126 && character != '_')
                {


                    i = active_input_field_number;
                    if (i > -1 && i < fields_count)
                    {

                        switch (fields[i].var7.shadow)
                        {
                            case 0:
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);

                                break;
                            case 1:
                                Set_Font_Style_Shadow_Up(fields[i].text_style, fields[i].text_color);

                                break;
                            case -1:
                                Set_Font_Style_Shadow_Down(fields[i].text_style, fields[i].text_color);

                                break;
                            default:
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                        }
                    }



                    i = 0;
                    while (continuous_string[i] != '_' && continuous_string[i] != 0 && i < fields[active_input_field_number].var6.max_characters - 1)

                        ++i;

                    if (i < fields[active_input_field_number].var6.max_characters - 1 && Get_String_Width(continuous_string) + fields[active_input_field_number].xmin <= fields[active_input_field_number].xmax)
                    {


                        continuous_string[i] = character;
                        continuous_string[i + 1] = 0;
                        for (m = 0; m < 10; m++)
                        {
                            if (Keyboard_Status() == 1)
                            {
                                if (Check_Key() % 256 >= 'A' && Check_Key() % 256 <= 'z')
                                {
                                    if (i + m + 1 < fields[active_input_field_number].var6.max_characters - 1)
                                    {
                                        character = Read_Key() % 256;
                                        continuous_string[i + m + 1] = character;
                                        continuous_string[i + m + 2] = 0;
                                    }
                                }
                            }
                        }

                    } else {
                        continuous_string[i] = 0; }
                    cursor_on = 0;
                    cursor_count = 0;
                }

            } else {

                if (active_input_field_first != 0)
                {
                    continuous_string[0] = 0;
                    active_input_field_first = 0;
                } else {

                    i = 0;
                    while (continuous_string[i] != 0 && continuous_string[i] != '_' && i < fields[active_input_field_number].var6.max_characters - 1)

                        ++i;
                    if (i > 0)
                    {
                        continuous_string[i - 1] = 0;
                        cursor_count = 0;
                    }
                }
            }
        }

        down_mouse_button = -1;
        Mouse_Button_Handler();
        return_value = 0;
        goto done;
    }


    Mouse_Movement_Handler();

    if (Mouse_Button() == 0)
    {

        if (Mouse_Buffer() == 0)
        {

            pressed_button_flag = 0;
            Mouse_Button_Handler();
            return_value = 0;
            goto done;
        }



        button_number = Mouse_Buffer_Button();

        if (button_number == 2)
        {
            if (help_list_active != 0)
            {
                if (Check_Help_List() == 0)
                {
                    Mouse_Buffer();
                    Mouse_Buffer2();
                    return_value = 0;
                    goto done;
                }
            }

            if (mouse_cancel_disabled == 0)
            {
                Mouse_Buffer();
                Mouse_Buffer2();
                return_value = -1;
                if (multi_hotkey_active_field != 0) Clear_Multi_Hot_Key_Offsets();
                goto done;
            }
        }

        mouse_x = Mouse_Buffer_X();
        mouse_y = Mouse_Buffer_Y();

        if (pressed_button_flag == 0)
        {
            pressed_button_flag = 1;
            pressed_mouse_x_value = mouse_x;
            pressed_mouse_y_value = mouse_y;
        }

        field_num = 0;
        field_type = -1;
        character = 0;

        Check_Mouse_Shape(mouse_x, mouse_y);
        pointer_offset = Get_Pointer_Offset();







        i = 1;
        while (i < fields_count)
        {
            xmin = fields[i].xmin;
            ymin = fields[i].ymin;
            xmax = fields[i].xmax;
            ymax = fields[i].ymax;

            if (mouse_x + pointer_offset >= xmin && mouse_x + pointer_offset <= xmax)
            {
                if (mouse_y + pointer_offset >= ymin && mouse_y + pointer_offset <= ymax)
                {
                    if (fields[i].type != 14)
                    {
                        field_num = i;
                        break;


                    } else {   int dx, dy, d2;
                        dx = mouse_x - fields[i].var1.x;
                        dy = mouse_y - fields[i].var2.y;
                        d2 = dx * dx + dy * dy;
                        if (d2 <= fields[i].var3.radius2)
                        {
                            field_num = i;
                            break;
                        }
                    }
                }
            }
            ++i;
        }


        if (field_num != 0 && fields[field_num].type != 11)
        {


            auto_input_variable = field_num;
            Push_Field_Down(field_num, mouse_x, mouse_y);

            Quick_Call_Auto_Function();
        }

        if (field_num != 0)
        {

            switch (fields[field_num].type)
            {
                case 2:
                    if (*fields[field_num].var3.variable == 0)
                        *fields[field_num].var3.variable = 1;
                    break;
                case 9:

                    Mouse_Button_Handler();
                    down_mouse_button = -1;
                    return_value = fields[field_num].var1.x;
                    goto done;
                case 1:

                    if (*fields[field_num].var3.variable == 0)
                        *fields[field_num].var3.variable = 1;
                    else
                        *fields[field_num].var3.variable = 0;
                    break;
                case 4:

                    Push_Field_Down(field_num, mouse_x, mouse_y);
                    break;
                case 11:

                    if (input_field_active == 0)
                    {
                        strcpy(continuous_string, fields[field_num].var1.string);
                        cursor_count = 0;
                        cursor_on = 0;
                        input_field_active = 1;
                        active_input_field_number = field_num;

                    } else {

                        if (active_input_field_number != field_num)
                        {
                            strcpy(continuous_string, fields[field_num].var1.string);
                            cursor_count = 0;
                            cursor_on = 0;
                            active_input_field_number = field_num;
                        }
                    }
                    break;
                default:

                    if (input_field_active != 0)
                    {
                        j = 0;
                        while (continuous_string[j] != 0 && j < fields[active_input_field_number].var6.max_characters)

                            ++j;
                        if (j != 0)
                        {
                            if (continuous_string[j - 1] == '_') --j;
                        }

                        continuous_string[j] = 0;
                        strcpy(fields[active_input_field_number].var1.string, continuous_string);

                        input_field_active = 0;
                        active_input_field_number = -1;
                    }
            }
        }


        down_mouse_button = -1;

        if (field_num != 0)
        {
            Mouse_Buffer2();
            last_button_x = mouse_x;
            last_button_y = mouse_y;
            last_button_number = button_number;
        }

        Mouse_Button_Handler();
        auto_input_variable = 0;

        if (button_number == 2)
        {
            return_value = -field_num;
            goto done;
        }


        return_value = field_num;
        goto done;
    }










    button_number = Mouse_Button();
    if (button_number == 2)
    {
        if (help_list_active != 0)
        {
            if (Check_Help_List() == 0)
            {
                Mouse_Buffer();
                Mouse_Buffer2();
                return_value = 0;
                goto done;
            }
        }

        if (mouse_cancel_disabled == 0)
        {
            while (Mouse_Button() == 2)
            {
                Quick_Call_Auto_Function();
            }
            Mouse_Buffer();
            Mouse_Buffer2();
            return_value = -1;
            goto done;
        }
    }


    mouse_x = Pointer_X();
    mouse_y = Pointer_Y();
    if (pressed_button_flag == 0)
    {
        pressed_button_flag = 1;
        pressed_mouse_x_value = mouse_x;
        pressed_mouse_y_value = mouse_y;
    }

    while (Mouse_Button() != 0)
    {
        mouse_x = Pointer_X();
        mouse_y = Pointer_Y();
        pointer_offset = Get_Pointer_Offset();

        field_num = 0;
        field_type = -1;
        character = 0;





        if (dynamic_field_refresh != 0)
        {
            field_num = Scan_Field();
            down_mouse_button = -1;
        }





        if (field_num == 0)
        {
            if (down_mouse_button != -1)
            {
                if (fields[down_mouse_button].type == 6)
                    Invoke_Auto_Function();

                if (fields[down_mouse_button].type != 3 && fields[down_mouse_button].type != 10 && fields[down_mouse_button].type != 11)
                {


                    Save_Mouse_State();

                    Draw_Field(down_mouse_button, 0);


                    Set_Pointer_Position(mouse_x, mouse_y);
                    Restore_Mouse_State();
                }
                down_mouse_button = -1;
            }


            break;
        }





        if (field_num != down_mouse_button && fields[field_num].type != 4 && fields[field_num].type != 11)
        {


            if (!(down_mouse_button != -1 && fields[field_num].type == 12 && fields[down_mouse_button].type == 12))
            {



                if (down_mouse_button != -1 && fields[down_mouse_button].type == 6)

                    Invoke_Auto_Function();
                Push_Field_Down(field_num, mouse_x, mouse_y);
            }
        }

        if (fields[field_num].type == 11)
        {
            if (input_field_active == 0)
            {
                strcpy(continuous_string, fields[field_num].var1.string);
                cursor_count = 0;
                cursor_on = 0;
                input_field_active = 1;
                active_input_field_number = field_num;
                active_input_field_first = 1;

            } else {

                if (active_input_field_number != field_num)
                {
                    strcpy(continuous_string, fields[field_num].var1.string);
                    cursor_count = 0;
                    cursor_on = 0;
                    input_field_active = 1;
                    active_input_field_number = field_num;
                    active_input_field_first = 1;
                }
            }

        } else {

            if (input_field_active != 0)
            {
                j = 0;
                while (continuous_string[j] != 0 && j < fields[active_input_field_number].var6.max_characters)

                    ++j;
                if (j != 0)
                {
                    if (continuous_string[j - 1] == '_') --j;
                }

                continuous_string[j] = 0;
                strcpy(fields[active_input_field_number].var1.string, continuous_string);

                input_field_active = 0;
                active_input_field_number = -1;
            }
        }
        auto_input_variable = field_num;

        if (mouse_auto_exit != 0) break;

        if (Mouse_Button() != 0)
        {
            Call_Auto_Function();
        }
        Mouse_Buffer();
        Mouse_Buffer2();
    }

    if (fields[auto_input_variable].type == 6)
        Invoke_Auto_Function();


    auto_input_variable = 0;

    if (field_num != 0)
    {
        Mouse_Buffer();
        Mouse_Buffer2();
        last_button_x = mouse_x;
        last_button_y = mouse_y;
        last_button_number = button_number;

        switch (fields[field_num].type)
        {
            case 2:
                if (*fields[field_num].var3.variable == 0)
                    *fields[field_num].var3.variable = 1;
                break;
            case 9:

                if (button_number == 2)
                {
                    Mouse_Button_Handler();
                    down_mouse_button = -1;
                    if (mouse_cancel_disabled != 0)
                    {
                        return -fields[field_num].var1.x;
                    }


                    return -1;
                }



                Mouse_Button_Handler();
                down_mouse_button = -1;
                return fields[field_num].var1.x;
            case 1:


                if (*fields[field_num].var3.variable == 0)
                    *fields[field_num].var3.variable = 1;
                else
                    *fields[field_num].var3.variable = 0;
                break;
            case 4:

                Push_Field_Down(field_num, mouse_x, mouse_y);
        }
    }





    Mouse_Button_Handler();
    down_mouse_button = -1;

    switch (button_number)
    {
        default:
        case 0:
            return_value = 0; break;
        case 1:
            clear_multi_hotkey_fields = 1;
            return_value = field_num; break;
        case 2:
            clear_multi_hotkey_fields = 1;
            return_value = -field_num;
    }

done:
    if (multi_hotkey_active_field != 0 && clear_multi_hotkey_fields != 0) Clear_Multi_Hot_Key_Offsets();
    return return_value;
}





void Draw_Visible_Fields()
{
    short i, j, height, space, temp_value, var_segment, var_offset, cursor_change, old_window_x1, old_window_x2, old_window_y1, old_window_y2;


    old_window_x1 = screen_window_x1;
    old_window_x2 = screen_window_x2;
    old_window_y1 = screen_window_y1;
    old_window_y2 = screen_window_y2;
    Reset_Window();

    Set_Page_Off();
    if (draw_fields_flag != 0)
    {
        for (i = 1; i < fields_count; i++)
        {
            if (down_mouse_button == i && fields[i].type != 4 && fields[i].type != 12 && fields[i].type != 10)
            {

                Draw_Field(i, 1);

            } else {

                switch (fields[i].type)
                {
                    case 0:
                        Reset_Animation_Frame(fields[i].var6.pict_seg);
                        Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                        if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                        {
                            Set_Font_Style(fields[i].text_style, fields[i].text_color);
                            height = (Get_Font_Height() - 1) / 2;
                            Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 - height, fields[i].var1.string);
                        }


                        break;
                    case 1:

                        if (*fields[i].var3.variable == 0)
                        {
                            Reset_Animation_Frame(fields[i].var6.pict_seg);
                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 - height, fields[i].var1.string);
                            }



                        } else {

                            if (fields[i].var4.full_store == 0)
                            {
                                Reset_Animation_Frame(fields[i].var6.pict_seg);
                                Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);

                            } else {

                                Set_Animation_Frame(fields[i].var6.pict_seg, 1); }

                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2 + down_x, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 + down_y - height, fields[i].var1.string);
                            }
                        }



                        break;
                    case 2:

                        if (*fields[i].var3.variable == 0)
                        {
                            Reset_Animation_Frame(fields[i].var6.pict_seg);
                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 - height, fields[i].var1.string);
                            }




                        } else {

                            if (fields[i].var4.full_store == 0)
                            {
                                Reset_Animation_Frame(fields[i].var6.pict_seg);
                                Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);

                            } else {

                                Set_Animation_Frame(fields[i].var6.pict_seg, 1); }

                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2 + down_x, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 + down_y - height, fields[i].var1.string);
                            }
                        }



                        break;
                    case 3:

                        if (*fields[i].var3.variable != fields[i].var2.set_value)
                        {
                            Reset_Animation_Frame(fields[i].var6.pict_seg);
                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 - height, fields[i].var1.string);
                            }




                        } else {

                            if (fields[i].var4.full_store == 0)
                            {
                                Reset_Animation_Frame(fields[i].var6.pict_seg);
                                Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);

                            } else {

                                Set_Animation_Frame(fields[i].var6.pict_seg, 1); }

                            Draw(fields[i].xmin, fields[i].ymin, fields[i].var6.pict_seg);
                            if (fields[i].var1.string != 0 && *fields[i].var1.string != 0)
                            {
                                Set_Font_Style(fields[i].text_style, fields[i].text_color);
                                height = (Get_Font_Height() - 1) / 2;
                                Print_Centered(fields[i].xmin + (fields[i].xmax - fields[i].xmin) / 2 + down_x, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 + down_y - height, fields[i].var1.string);
                            }
                        }



                        break;
                    case 10:
                        Set_Font_Style(fields[i].text_style, fields[i].text_color);
                        space = Get_Font_Vertical_Spacing() / 2;
                        if (space == 0) space = 1;
                        height = Get_Font_Height();

                        if (*fields[i].var3.variable != fields[i].var2.set_value)
                        {
                            if (fields[i].active_flag != 0)
                            {
                                Print(fields[i].xmin, fields[i].ymin + 1, fields[i].var1.string);

                            } else {

                                Set_Font_Style(fields[i].text_style, list_special_colors);
                                Print(fields[i].xmin, fields[i].ymin + 1, fields[i].var1.string);
                            }

                        } else {

                            if (fields[i].fill_type != 17)
                            {
                                Gradient_Fill(fields[i].xmin - 1, fields[i].ymin - space + 1, fields[i].xmax, fields[i].ymin + height + 1, fields[i].fill_type, fields[i].var4.fill_param1, fields[i].var5.fill_param2, fields[i].var6.fill_param3, fields[i].var7.fill_param4);




                            } else {

                                Set_Font_Style(fields[i].text_style, list_highlight_colors);
                            }
                            Print(fields[i].xmin, fields[i].ymin + 1, fields[i].var1.string);
                        }
                        break;
                    case 4:

                        if (down_mouse_button != i)
                        {
                            Set_Font_Style(fields[i].text_style, fields[i].text_color);
                            Set_Font_Highlight_Colors(fields[i].highlight_color);
                            if (fields[i].var3.fill_color != 0)
                                Fill(fields[i].xmin - 1, fields[i].ymin, fields[i].xmax, fields[i].ymax, fields[i].var3.fill_color);

                            if (fields[i].var4.justification == 0)
                            {
                                Print(fields[i].xmin, fields[i].ymin, fields[i].var1.string);

                            } else {

                                Print_Right(fields[i].xmax, fields[i].ymin, fields[i].var1.string);
                            }
                        }
                        break;
                    case 6:

                        temp_value = *fields[i].var3.variable;

                        if (temp_value < fields[i].var1.min_valid)
                            temp_value = fields[i].var1.min_valid;

                        if (temp_value > fields[i].var2.max_valid)
                            temp_value = fields[i].var2.max_valid;

                        *fields[i].var3.variable = temp_value;
                        break;
                    case 11:


                        if (active_input_field_number != i)
                        {
                            switch (fields[i].var7.shadow)
                            {
                                case 0:
                                    Set_Font_Style(fields[i].text_style, fields[i].text_color);

                                    break;
                                case 1:
                                    Set_Font_Style_Shadow_Up(fields[i].text_style, fields[i].text_color);

                                    break;
                                case -1:
                                    Set_Font_Style_Shadow_Down(fields[i].text_style, fields[i].text_color);

                                    break;
                                default:
                                    Set_Font_Style(fields[i].text_style, fields[i].text_color);
                            }


                            if (fields[i].var3.fill_color != 0)
                                Fill(fields[i].xmin - 1, fields[i].ymin, fields[i].xmax, fields[i].ymax, fields[i].var3.fill_color);


                            if (fields[i].ymax - fields[i].ymin > Get_Font_Height())
                            {
                                Print(fields[i].xmin + 10, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 - Get_Font_Height() / 2, fields[i].var1.string);

                            } else {

                                Print(fields[i].xmin + 10, fields[i].ymin, fields[i].var1.string);
                            }

                        } else {

                            switch (fields[i].var7.shadow)
                            {
                                case 0:
                                    Set_Font_Style(fields[i].text_style, fields[i].text_color);

                                    Set_Font_Highlight_Colors(fields[i].highlight_color);
                                    break;
                                case 1:
                                    Set_Font_Style_Shadow_Up(fields[i].text_style, fields[i].text_color);

                                    Set_Font_Highlight_Colors(fields[i].highlight_color);
                                    break;
                                case -1:
                                    Set_Font_Style_Shadow_Down(fields[i].text_style, fields[i].text_color);

                                    Set_Font_Highlight_Colors(fields[i].highlight_color);
                                    break;
                                default:
                                    Set_Font_Style(fields[i].text_style, fields[i].text_color);

                                    Set_Font_Highlight_Colors(fields[i].highlight_color);
                            }


                            Set_Highlight_Colors_On();

                            if (fields[i].var3.fill_color != 0)
                                Fill(fields[i].xmin - 1, fields[i].ymin, fields[i].xmax, fields[i].ymax, fields[i].var3.fill_color);

                            cursor_change = 0;
                            if (cursor_on != cursor_count / 2) cursor_change = 1;
                            cursor_on = cursor_count / 2;
                            ++cursor_count;
                            if (cursor_count > 3) cursor_count = 0;
                            if (cursor_change != 0)
                            {
                                if (cursor_on == 0)
                                {

                                    j = 0;
                                    while (continuous_string[j] != '_' && j < fields[i].var6.max_characters - 1)

                                        ++j;
                                    continuous_string[j] = 0;

                                } else {


                                    j = 0;
                                    while (continuous_string[j] != 0 && j < fields[i].var6.max_characters - 2)

                                        ++j;
                                    if (j < fields[i].var6.max_characters - 1)
                                        strcat(continuous_string, "_");
                                }
                            }
                            if (fields[i].var2.marker_picture != 0)
                                Draw(fields[i].xmin, fields[i].ymin, fields[i].var2.marker_picture);

                            if (fields[i].ymax - fields[i].ymin > Get_Font_Height())
                            {
                                Print(fields[i].xmin + 10, fields[i].ymin + (fields[i].ymax - fields[i].ymin) / 2 - Get_Font_Height() / 2, continuous_string);

                            } else {

                                Print(fields[i].xmin + 10, fields[i].ymin, continuous_string);
                            }

                            Set_Normal_Colors_On();
                        }
                }





                if (field_box_mode != 0)
                {
                    if (fields[i].type != 8)
                    {
                        Clip_On();

                        Line(fields[i].xmin, fields[i].ymin, fields[i].xmax, fields[i].ymin, field_outline_color);

                        Line(fields[i].xmin, fields[i].ymin, fields[i].xmin, fields[i].ymax, field_outline_color);

                        Line(fields[i].xmin, fields[i].ymax, fields[i].xmax, fields[i].ymax, field_outline_color);

                        Line(fields[i].xmax, fields[i].ymin, fields[i].xmax, fields[i].ymax, field_outline_color);


                        Clip_Off();
                    }
                }
            }
        }
    }

    if (help_box_mode != 0 && help_list_count != 0)
    {
        for (i = 0; i < help_list_count; i++)
        {
            j = i * 5;

            if (help_struct_pointer[j] != -1)
            {
                Clip_On();
                Line(help_struct_pointer[j + 1], help_struct_pointer[j + 2], help_struct_pointer[j + 3], help_struct_pointer[j + 2], help_field_outline_color);


                Line(help_struct_pointer[j + 1], help_struct_pointer[j + 2], help_struct_pointer[j + 1], help_struct_pointer[j + 4], help_field_outline_color);


                Line(help_struct_pointer[j + 1], help_struct_pointer[j + 4], help_struct_pointer[j + 3], help_struct_pointer[j + 4], help_field_outline_color);


                Line(help_struct_pointer[j + 3], help_struct_pointer[j + 2], help_struct_pointer[j + 3], help_struct_pointer[j + 4], help_field_outline_color);


                Clip_Off();
            }
        }
    }

    Set_Window(old_window_x1, old_window_y1, old_window_x2, old_window_y2);
}

static void Copy_Continuous_String(void)
{   short j;
    j = 0;
    while (continuous_string[j] != 0 && j < fields[active_input_field_number].var6.max_characters)

        ++j;
    if (j != 0)
    {
        if (continuous_string[j - 1] == '_') --j;
    }
    continuous_string[j] = 0;
    strcpy(fields[active_input_field_number].var1.string, continuous_string);

}



void Timed_Wait_For_Input(int time)
{
    char hit;
    int count;

    hit = 0;
    count = 0;

    while (Mouse_Button() != 0);

    if (time == 0)
    {
        while (hit == 0)
        {
            if (Keyboard_Status() != 0)
            {
                hit = 1;
            }
            if (Mouse_Button() != 0)
            {
                hit = 1;
            }
            Quick_Call_Auto_Function();
        }

    } else {

        while (hit == 0)
        {
            if (Keyboard_Status() != 0)
            {
                hit = 1;
            }
            if (Mouse_Button() != 0)
            {
                hit = 1;
            }
            Quick_Call_Auto_Function();

            ++count;

            if (count == time)
            {
                hit = 1;
            }
        } }

}
