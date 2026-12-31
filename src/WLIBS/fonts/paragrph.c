#include "..\wsimtex.h"
#include "fonts.h"

/* F:\WLIBS\fonts\paragrph.c - word-wrapped paragraphs with exclusion areas (MoO2 1.31). Names Simtex's (debug
   info); layout ours. Text marks: 21 = soft break (a blank turned into a line end), 25 / 29 = 2-digit y / x tab. */

short exclusion_area_x1[4]; short exclusion_area_x2[4]; short exclusion_area_y1[4]; short exclusion_area_y2[4];
short paragraph_line_y_start[100]; short paragraph_line_x_start[100];
short paragraph_line_offset[100]; short paragraph_line_x_end[100];
short loaded_paragraph_space_flag = 0;
short paragraph_max_lines;
short exclusion_count = 0;

extern short screen_pixel_height;
void Print(SWORD x, SWORD y, UBYTE *string); void Print_Right(SWORD x, SWORD y, UBYTE *string);
void Print_Centered(SWORD x, SWORD y, UBYTE *string); void Print_Full(SWORD x, SWORD y, UBYTE *string, SDWORD width);
void Print_To_Bitmap(SWORD x, SWORD y, UBYTE *string, void *bitmap);
void Print_Right_To_Bitmap(SWORD x, SWORD y, UBYTE *string, void *bitmap);
void Print_Centered_To_Bitmap(SWORD x, SWORD y, UBYTE *string, void *bitmap);
void Print_Full_To_Bitmap(SWORD x, SWORD y, UBYTE *string, SWORD width, void *bitmap);
SWORD Get_String_Width(UBYTE *string); SWORD Get_Font_Height(void);
int Mark_Paragraph(short x, short y, short full_width, char *string); void Remove_Paragraph_Marks(char *string);







void Print_Paragraph(short x, short y, short max_width, char *string, short print_type)
{
    short i;

    Mark_Paragraph(x, y, max_width, string);

    for (i = 0; i < paragraph_max_lines; i++) {

        if (paragraph_line_y_start[i] + font_header.height <= screen_pixel_height) {

            switch (print_type) {

                case 0: Print(paragraph_line_x_start[i], paragraph_line_y_start[i], &string[paragraph_line_offset[i]]);

                    break;
                case 1: Print_Right(paragraph_line_x_end[i], paragraph_line_y_start[i], &string[paragraph_line_offset[i]]);

                    break;
                case 2: Print_Centered((paragraph_line_x_start[i] + paragraph_line_x_end[i]) / 2, paragraph_line_y_start[i], &string[paragraph_line_offset[i]]);

                    break;
                case 3: if (i != paragraph_max_lines - 1)
                            Print_Full(paragraph_line_x_start[i], paragraph_line_y_start[i], &string[paragraph_line_offset[i]], paragraph_line_x_end[i] - paragraph_line_x_start[i]);


                        else
                            Print(paragraph_line_x_start[i], paragraph_line_y_start[i], &string[paragraph_line_offset[i]]);
            }
        }


    }

    Remove_Paragraph_Marks(string);

    exclusion_count = 0;
}

int Mark_Paragraph(short x, short y, short full_width, char *string)
{
    short error, str_ptr, font_height, i, spacing, line_feed, line_num, terminated_flag;
    short xmin, ypos, xmax, skip_flag, blank_pos, temp_ptr, character, tab;
    short max_width, x_override, pseg;
    unsigned char *string_widths;
    char buffer[4];

    str_ptr = 0;

    paragraph_max_lines = 0;
    x_override = -1;

    string_widths = font_header.current_font_widths;
    font_height = font_header.height;
    spacing = font_header.current_horizontal_spacing;
    line_feed = font_header.current_line_feed;

    ypos = y;

    while (string[str_ptr] != 0) {

        skip_flag = 0;

        if (x_override == -1) {

            xmin = x;
            xmax = x + full_width - 1;

        } else {

            xmin = x_override;
            xmax = x + full_width - 1;
            x_override = -1;
        }

        for (i = 0; i < exclusion_count && skip_flag == 0; i++) {

            if ((ypos >= exclusion_area_y1[i] && ypos <= exclusion_area_y2[i]) || (ypos + line_feed >= exclusion_area_y1[i] && ypos + font_height <= exclusion_area_y2[i])) {


                if (xmin < exclusion_area_x2[i] && xmax > exclusion_area_x1[i]) {

                    if (xmin < exclusion_area_x1[i]) xmax = exclusion_area_x1[i] - 1;
                    else xmin = exclusion_area_x2[i] + 1;
                }
                if (xmin >= xmax) skip_flag = 1;
            }
        }

        if (skip_flag == 0) {

            max_width = xmax - xmin + 1;

            blank_pos = -1;
            terminated_flag = -1;

            temp_ptr = str_ptr;


            while (max_width >= -spacing) {

                character = string[temp_ptr];

                if (character >= 32) {

                    max_width -= string_widths[character] + spacing;
                    if (character == 32) blank_pos = temp_ptr;

                } else {

                    if (character == 20 || character == 13 || character == 0 || character == 25 || character == 29) {


                        max_width = -spacing - 1;
                        terminated_flag = character;
                    }
                }
                ++temp_ptr;
            }

            if (terminated_flag == 0) --temp_ptr;

            if (terminated_flag != -1) {

                paragraph_line_x_start[paragraph_max_lines] = xmin;
                paragraph_line_x_end[paragraph_max_lines] = xmax;
                paragraph_line_y_start[paragraph_max_lines] = ypos;
                paragraph_line_offset[paragraph_max_lines] = str_ptr;
                ++paragraph_max_lines;

                if (terminated_flag == 25) {

                    tab = (string[temp_ptr] - '0') * 10;
                    tab += string[temp_ptr] - '0';
                    ypos = tab - line_feed;
                    temp_ptr += 2;
                }

                if (terminated_flag == 29) {

                    tab = (string[temp_ptr] - '0') * 10;
                    tab += string[temp_ptr] - '0';
                    ypos -= line_feed;
                    x_override = tab;
                    temp_ptr += 2;
                }
                str_ptr = temp_ptr;

            } else {

                paragraph_line_x_start[paragraph_max_lines] = xmin;
                paragraph_line_x_end[paragraph_max_lines] = xmax;
                paragraph_line_y_start[paragraph_max_lines] = ypos;
                paragraph_line_offset[paragraph_max_lines] = str_ptr;
                ++paragraph_max_lines;

                if (blank_pos != -1) {

                    string[blank_pos] = 21;
                    str_ptr = blank_pos + 1;
                }
            }
        }

        if (xmax < x + full_width - 1) x_override = xmax + 1;
        else ypos += line_feed;

    }
    return(0);
}


short Get_Paragraph_Max_Height(short max_width, char *string)
{
    short line_feed, font_height, height, i, ymax;

    font_height = Get_Font_Height();

    Mark_Paragraph(0, 0, max_width, string);

    if (paragraph_max_lines < 1) return(0);
    ymax = paragraph_line_y_start[paragraph_max_lines - 1] + font_height;

    Remove_Paragraph_Marks(string);

    return(ymax);
}


short Get_Paragraph_Max_Width(short max_width, char *string, short print_type)
{
    short width, xmax, i, x1, x2, xc, string_width, x1min, x2max, horizontal_spacing;


    Mark_Paragraph(0, 0, max_width, string);

    x1min = 1000;
    x2max = 0;


    for (i = 0; i < paragraph_max_lines; i++) {

        string_width = Get_String_Width(&string[paragraph_line_offset[i]]) - 1;

        switch (print_type) {

            case 0: x1 = paragraph_line_x_start[i];
                    x2 = x1 + string_width;
                    break;

            case 1: x2 = paragraph_line_x_end[i];
                    x1 = x2 - string_width;
                    break;

            case 2: xc = (paragraph_line_x_end[i] + paragraph_line_x_start[i]) / 2;
                    x1 = xc - string_width / 2;
                    x2 = xc + string_width / 2;
                    break;

            case 3: x1 = paragraph_line_x_start[i];
                    x2 = paragraph_line_x_end[i];
        }


        if (x1 < x1min) x1min = x1;
        if (x2 > x2max) x2max = x2;
    }
    Remove_Paragraph_Marks(string);

    xmax = x2max - x1min + 1;

    return(xmax);
}



void Reset_Paragraph_Exclusions()
{
    exclusion_count = 0;
}

void Set_Paragraph_Exclusion_Area(short x1, short y1, short x2, short y2)
{
    if (exclusion_count < 4) {

        exclusion_area_x1[exclusion_count] = x1;
        exclusion_area_y1[exclusion_count] = y1;
        exclusion_area_x2[exclusion_count] = x2;
        exclusion_area_y2[exclusion_count] = y2;
        ++exclusion_count;
    }
}

void Set_Paragraph_Exclusion_Picture(short x1, short y1, void *picture)
{
    short ddx, ddy;

    ddx = ((SWORD *)picture)[0];
    ddy = ((SWORD *)picture)[1];

    if (exclusion_count < 4) {

        exclusion_area_x1[exclusion_count] = x1;
        exclusion_area_y1[exclusion_count] = y1;
        exclusion_area_x2[exclusion_count] = x1 + ddx - 1;
        exclusion_area_y2[exclusion_count] = y1 + ddy - 1;
        ++exclusion_count;
    }
}




void Remove_Paragraph_Marks(char *string)
{
    int i;

    i = 0;

    while (string[i] != 0) {

        if (string[i] == 21) string[i] = ' ';
        ++i;
    }
}
















































void Print_Paragraph_To_Bitmap(short x, short y, short max_width, char *string, short print_type, void *bitmap_seg)
{
    int i;

    Mark_Paragraph(x, y, max_width, string);

    for (i = 0; i < paragraph_max_lines; i++) {

        switch (print_type) {

            case 0: Print_To_Bitmap(paragraph_line_x_start[i], paragraph_line_y_start[i], &string[paragraph_line_offset[i]], bitmap_seg);

                break;
            case 1: Print_Right_To_Bitmap(paragraph_line_x_end[i], paragraph_line_y_start[i], &string[paragraph_line_offset[i]], bitmap_seg);

                break;
            case 2: Print_Centered_To_Bitmap((paragraph_line_x_start[i] + paragraph_line_x_end[i]) / 2, paragraph_line_y_start[i], &string[paragraph_line_offset[i]], bitmap_seg);

                break;
            case 3: if (i != paragraph_max_lines - 1)
                        Print_Full_To_Bitmap(paragraph_line_x_start[i], paragraph_line_y_start[i], &string[paragraph_line_offset[i]], paragraph_line_x_end[i] - paragraph_line_x_start[i], bitmap_seg);


                    else
                        Print_To_Bitmap(paragraph_line_x_start[i], paragraph_line_y_start[i], &string[paragraph_line_offset[i]], bitmap_seg);
        }


    }


    Remove_Paragraph_Marks(string);

    exclusion_count = 0;
}
