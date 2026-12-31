/* LIST.C - paged text lists (Master of Orion II 1.31, D:\MOX\LIST.C): a list record describes the box (position,
   size, fonts, a draw callback for each entry) and points to an array of 158-byte line records; a line that starts
   a new page has new_page set. Reconstructed from ORION2.EXE; function names are Simtex's (debug info), record
   layouts and all member / parameter / local names are ours. */

#pragma pack(1)
struct s_list_line {                    /* 158 bytes */
    short x;                            /* +0x00 */
    unsigned short y;                   /* +0x02 */
    char new_page;                      /* +0x04: first line of a page */
    char selected;                      /* +0x05 */
    unsigned char selected_entry;       /* +0x06 */
    char text[64];                      /* +0x07 */
    unsigned char head_id;              /* +0x47 */
    unsigned char color_index;          /* +0x48: list->colors[] for the text */
    unsigned char entry_count;          /* +0x49 */
    unsigned short entry_x;             /* +0x4a */
    short entry_x2;                     /* +0x4c */
    unsigned short entry_y[16];         /* +0x4e */
    signed char entry_field[16];        /* +0x6e */
    unsigned char entry_id[16];         /* +0x7e */
    unsigned char entry_color[16];      /* +0x8e */
};

struct s_list {
    short x;                            /* +0x00 */
    short y;                            /* +0x02 */
    short width;                        /* +0x04 */
    unsigned short height;              /* +0x06 */
    unsigned short *entry_y;            /* +0x08 */
    short *entry_y1;                    /* +0x0c */
    short *entry_y2;                    /* +0x10 */
    unsigned char spacing;              /* +0x14 */
    unsigned char line_count;           /* +0x15 */
    struct s_list_line *lines;          /* +0x16 */
    struct s_list_line *page;           /* +0x1a: first line of the current page */
    unsigned char page_count;           /* +0x1e */
    unsigned char page_num;             /* +0x1f: 1-based */
    unsigned char font;                 /* +0x20 */
    unsigned char entry_font;           /* +0x21 */
    void (*draw_entry)(unsigned short x, unsigned short y, unsigned char id);    /* +0x22 */
    unsigned char indent;               /* +0x26 */
    unsigned char arrow_color;          /* +0x27 */
    unsigned char *text_colors;         /* +0x28 */
    unsigned char *colors[4];           /* +0x2c */
    unsigned char *unknown_colors;      /* +0x3c: entries the player has not researched (race report) */
};
#pragma pack()

struct s_player {
    char f000[0x117];
    char tech_app[0xea9 - 0x117];       /* +0x117: 3 = known */
};

extern struct s_player *player;
extern short PLAYER_NUM;
extern char race_report_jim_hack;

void Set_Font_Style(int style_num, unsigned char *colors);
void Squeeze_Print(short x, short y, char *text, short width);
void Line(short x1, short y1, short x2, short y2, short color);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
short Get_Field_Counter(void);
void Disable_Draw_Field(short field_num);
void Enable_Draw_Field(short field_num);
void Set_List_Page_Pointer(struct s_list *list);
char Goto_Page_With_Entry(struct s_list *list, struct s_list_line *entry);

void Init_List_Data(struct s_list *list)
{
    unsigned short i;
    unsigned short height;
    struct s_list_line *end;
    struct s_list_line *line;
    unsigned short y;

    line = list->lines;
    list->page = line;
    list->page_count = 1;
    list->page_num = 1;
    y = list->y;
    height = list->height;
    end = line + list->line_count;
    do {
        line->x = list->x;
        line->entry_x = list->x + list->indent;
        line->entry_x2 = list->x + list->width - list->indent;
        line->selected = 0;
        line->y = y;
        i = 0;
        while (i < line->entry_count) {
            line->entry_y[i] = list->entry_y[i];
            i++;
        }
        y += list->entry_y[i] + list->spacing;
        if (y > height) {
            line->new_page = 1;
            list->page_count++;
            y = list->y + list->entry_y[i] + list->spacing;
            line->y = list->y;
        } else {
            line->new_page = 0;
        }
        line++;
    } while (line < end);
    list->lines->new_page = 1;
}

short Add_Fields_To_List_Page(struct s_list *list)
{
    struct s_list_line *line;
    struct s_list_line *end;
    unsigned short i;

    end = list->lines + list->line_count;
    line = list->page;
    while (line < end) {
        i = 0;
        while (i < line->entry_count) {
            line->entry_field[i] = Add_Hidden_Field(line->x, line->y + list->entry_y1[i], line->entry_x2,
                                                    line->y + list->entry_y2[i], "", 0);
            i++;
        }
        line++;
        if (line->new_page) break;
    }
    return Get_Field_Counter() - 1;
}

void Display_Selected_List_Text(struct s_list *list, struct s_list_line *line)
{
    short x, x2, y, x3, color;

    if (line == 0 || line->text == 0) return;
    Set_Font_Style(list->font, list->text_colors);
    Squeeze_Print(line->x, line->y, line->text, list->width);
    if (list->draw_entry == 0) return;
    Set_Font_Style(list->entry_font, list->text_colors);
    list->draw_entry(line->entry_x, line->y + line->entry_y[line->selected_entry],
                     line->entry_id[line->selected_entry]);
    if (list->arrow_color != 0) {
        x2 = line->entry_x - 2;
        x = line->x + 2;
        y = line->y + line->entry_y[line->selected_entry] + 6;
        x3 = line->entry_x - 5;
        color = list->arrow_color;
        Line(x, line->y + line->entry_y[0] - 3, x, y, color);
        Line(x, y, x2, y, color);
        Line(x3, y - 3, x2, y, color);
        Line(x3, y + 3, x2, y, color);
    }
}

void Display_Selected_List_Text_For_Tech_List(struct s_list *list, struct s_list_line *line)
{
    if (line == 0 || line->text == 0) return;
    Set_Font_Style(list->font, list->text_colors);
    Squeeze_Print(line->x, line->y, line->text, list->width);
    if (list->draw_entry == 0) return;
    Set_Font_Style(list->entry_font, list->text_colors);
    list->draw_entry(line->entry_x, line->y + line->entry_y[line->selected_entry],
                     line->entry_id[line->selected_entry]);
}

void Display_List_Text(struct s_list *list, struct s_list_line *line)
{
    unsigned short i;
    unsigned char *colors;
    unsigned char *entry_colors;

    if (line == 0 || line->text == 0) return;
    colors = list->colors[line->color_index];
    Set_Font_Style(list->font, colors);
    Squeeze_Print(line->x, line->y, line->text, list->width);
    if (list->draw_entry == 0) return;
    Set_Font_Style(list->entry_font, colors);
    i = 0;
    while (i < line->entry_count) {
        entry_colors = list->colors[line->entry_color[i]];
        if (entry_colors != colors) {
            colors = entry_colors;
            Set_Font_Style(list->entry_font, colors);
        }
        Set_Font_Style(list->entry_font, colors);
        if (race_report_jim_hack == 1 && player[PLAYER_NUM].tech_app[line->entry_id[i]] != 3) {
            Set_Font_Style(list->entry_font, list->unknown_colors);
        }
        if (list->draw_entry != 0) {
            list->draw_entry(line->entry_x, line->y + line->entry_y[i], line->entry_id[i]);
        }
        i++;
    }
}

void Display_List_Page(struct s_list *list)
{
    struct s_list_line *end;
    struct s_list_line *line;

    Set_List_Page_Pointer(list);
    line = list->page;
    end = list->lines + list->line_count;
    while (line != end) {
        Display_List_Text(list, line);
        line++;
        if (line->new_page) break;
    }
}

void Set_List_Page_Pointer(struct s_list *list)
{
    unsigned char n;
    struct s_list_line *end;
    struct s_list_line *line;

    n = list->page_num;
    list->page_num = 1;
    if (n == 0) n = 1;
    line = list->lines;
    end = line + list->line_count;
    while (line < end) {
        if (n <= 1) goto found;
        line++;
        if (line->new_page) {
            n--;
            list->page_num++;
        }
    }
    line = list->lines;
found:
    list->page = line;
}

char Next_List_Page(struct s_list *list)
{
    if (list->page_num < list->page_count) {
        list->page_num++;
        Set_List_Page_Pointer(list);
        return 1;
    }
    return 0;
}

char Previous_List_Page(struct s_list *list)
{
    if (list->page_num > 1) {
        list->page_num--;
        Set_List_Page_Pointer(list);
        return 1;
    }
    return 0;
}

char Goto_Page_With_Entry(struct s_list *list, struct s_list_line *entry)
{
    unsigned short i;
    unsigned char page_num;
    struct s_list_line *line;
    struct s_list_line *page;

    line = list->lines;
    i = 0;
    page_num = 0;
    while (i < list->line_count) {
        if (line->new_page) {
            page = line;
            page_num++;
        }
        if (line == entry) {
            list->page_num = page_num;
            list->page = page;
            return 1;
        }
        line++;
        i++;
    }
    return 0;
}

struct s_list_line *Select_And_Page_By_Head_ID(struct s_list *list, unsigned char head_id)
{
    unsigned short i;
    struct s_list_line *found;

    found = list->lines;
    i = 0;
    do {
        if (head_id == list->lines[i].head_id) {
            found = &list->lines[i];
            break;
        }
        i++;
    } while (i < list->line_count);
    found->selected = 1;
    Goto_Page_With_Entry(list, found);
    return found;
}

struct s_list_line *Set_Selected_List_Entry(struct s_list *list, short id)
{
    char first;
    struct s_list_line *end;
    struct s_list_line *result;
    struct s_list_line *line;
    unsigned short i;

    first = 1;
    result = 0;
    line = list->page;
    end = list->lines + list->line_count;
    while (line < end) {
        line->selected = 0;
        if (first) {
            i = 0;
            while (i < line->entry_count) {
                if (line->entry_field[i] == id) {
                    first = 0;
                    line->selected = 1;
                    result = line;
                    line->selected_entry = i;
                }
                i++;
            }
        }
        line++;
        if (line->new_page) break;
    }
    return result;
}

struct s_list_line *Get_Selected_List_Entry(struct s_list *list)
{
    struct s_list_line *end;
    struct s_list_line *line;

    line = list->page;
    end = list->lines + list->line_count;
    while (line < end) {
        if (line->selected) return line;
        line++;
        if (line->new_page) break;
    }
    return 0;
}

void Set_List_Up_Down_Field_Drawing(struct s_list *list, short up_field, short down_field)
{
    if (list->page_num >= list->page_count)
        Disable_Draw_Field(down_field);
    else
        Enable_Draw_Field(down_field);
    if (list->page_num <= 1)
        Disable_Draw_Field(up_field);
    else
        Enable_Draw_Field(up_field);
}
