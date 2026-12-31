/* ESCROLL.C - scroll bars made of a one-column grid field with up / down buttons, drawn in the colony palette
   (Master of Orion II 1.31, D:\MOX\OTHERS\ESCROLL.C). Reconstructed from ORION2.EXE; function names are Simtex's
   (debug info), the engine prototypes are Simtex's (fields.c, graphics.c); the record's tag, its field names and
   parameter / local names are ours. */

#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

struct s_e_scroll_bar {                 /* ours: 24 bytes */
    short x1;
    short y1;
    short x2;
    short y2;
    short n_items;
    short n_visible;
    short grid;                         /* +0x0c: the grid field's row = the centre item */
    short start_grid;                   /* +0x0e */
    short grid_x;                       /* +0x10 */
    short field;                        /* +0x12: the grid field */
    short up_field;                     /* +0x14 */
    short down_field;                   /* +0x16 */
};

extern char full_draw;

short Add_Grid_Field(short xmin, short ymin, short box_width, short box_height, short horizontal_count,
                     short vertical_count, short *xpos, short *ypos, short button_sound);
void Set_Window(short x1, short y1, short x2, short y2);
void Clip_On(void);
void Fill(short x1, short y1, short x2, short y2, short color);
void Line(short x1, short y1, short x2, short y2, short color);
void Dot(short x, short y, short color);
void Update_First_Based_On_Grid(struct s_e_scroll_bar *sb);

short Get_First(struct s_e_scroll_bar *sb)
{
    Update_First_Based_On_Grid(sb);
    return sb->grid - sb->n_visible / 2;
}

void Update_First_Based_On_Grid(struct s_e_scroll_bar *sb)
{
    sb->grid = MIN(sb->grid, sb->n_items + sb->n_visible / 2);
    sb->grid = MAX(sb->grid, sb->n_visible / 2);
}

void Draw_Scroll_Bar_Indicator_In_Base_Colony_Palette(struct s_e_scroll_bar *sb)
{
    short first;
    short top;
    short bottom;

    Update_First_Based_On_Grid(sb);
    Update_First_Based_On_Grid(sb);
    first = sb->grid - sb->n_visible / 2;
    if (sb->n_visible < sb->n_items)
    {
        top = first * (sb->y2 - sb->y1) / sb->n_items + sb->y1;
        bottom = (first + sb->n_visible) * (sb->y2 - sb->y1) / sb->n_items + sb->y1;
    }
    else
    {
        top = sb->y1;
        bottom = sb->y2;
    }
    Set_Window(0, 0, 639, 479);
    Clip_On();
    Fill(sb->x1, top, sb->x2, bottom, 229);
    Line(sb->x1, top, sb->x2, top, 230);
    Line(sb->x1, top, sb->x1, bottom, 230);
    Line(sb->x2, top, sb->x2, bottom, 228);
    Line(sb->x1, bottom, sb->x2, bottom, 228);
    Dot(sb->x1, sb->y1, 80);
    Dot(sb->x2, sb->y1, 80);
    Dot(sb->x1, sb->y2, 80);
    Dot(sb->x2, sb->y2, 80);
}

void Inc_Grid_Var_For_Scroll_Field(struct s_e_scroll_bar *sb)
{
    if (sb->n_items > sb->n_visible && Get_First(sb) < sb->n_items - sb->n_visible)
    {
        sb->field++;                    /* sic: the game steps +0x12, the field number - looks like a slip for grid */
        Update_First_Based_On_Grid(sb);
    }
}

void Dec_Grid_Var_For_Scroll_Field(struct s_e_scroll_bar *sb)
{
    if (sb->n_items > sb->n_visible && Get_First(sb) > 0)
    {
        sb->field--;                    /* sic */
        Update_First_Based_On_Grid(sb);
    }
}

void Add_E_Scroll_Bar_Field(short x1, short y1, short x2, short y2, short n_items, short n_visible,
                            struct s_e_scroll_bar *sb, short up_field, short down_field)
{
    sb->x1 = x1;
    sb->y1 = y1;
    sb->x2 = x2;
    sb->y2 = y2;
    sb->n_items = n_items;
    sb->n_visible = n_visible;
    sb->grid = n_visible / 2;
    sb->start_grid = n_visible / 2;
    sb->up_field = up_field;
    sb->down_field = down_field;
    sb->grid_x = 0;
    sb->field = Add_Grid_Field(x1, y1, x2 - x1, y2 - y1, 1, n_items + n_visible, &sb->grid_x, &sb->grid, 40);
}

void Do_Scroll_Bar_Fields_Check(short *input, struct s_e_scroll_bar *sb)
{
    if (*input == sb->field)
    {
        Update_First_Based_On_Grid(sb);
        full_draw = 1;
    }
    if (*input == sb->up_field)
    {
        if (sb->n_items > sb->n_visible && Get_First(sb) < sb->n_items - sb->n_visible)
        {
            sb->field++;                /* sic */
            Update_First_Based_On_Grid(sb);
        }
        full_draw = 1;
    }
    if (*input == sb->down_field)
    {
        if (sb->n_items > sb->n_visible && Get_First(sb) > 0)
        {
            sb->field--;                /* sic */
            Update_First_Based_On_Grid(sb);
        }
        full_draw = 1;
    }
}
