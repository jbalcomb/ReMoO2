/* FAKEBUTS.C - "fake" buttons (an animation drawn at rest or pressed, over a hidden input field) and click-through
   fields (a boxed text that steps through a list of strings when clicked) (Master of Orion II 1.31,
   D:\MOX\OTHERS\FAKEBUTS.C). Reconstructed from ORION2.EXE; function and variable names are Simtex's (debug info),
   the engine prototypes and struct s_animation_header are Simtex's (animate.c, fields.c, graphics.c); the record
   tags, their field names and the parameter names are ours. */

#include <string.h>

struct s_animation_header {             /* animate.c */
    short ddx;
    short ddy;
    short current_frame;
    short total_frames;
    char repeat_frame;
    char multi_frame_full_store;
    char group_count;
    char mask;
    char *frame_offsets[510];
};

struct s_fake_button {                  /* ours: 10 bytes */
    short x;
    short y;
    short field;                        /* the hidden field under the button */
    struct s_animation_header *anim;
};

struct s_click_thru_field {             /* ours: 23 bytes */
    short x1;
    short y1;
    short x2;
    short y2;
    short field;                        /* the hidden field over the box */
    short alt_field;                    /* a second field that also steps it */
    char **strings;                     /* the texts shown, one per state */
    short n_states;
    short *state;                       /* the caller's variable: index into strings */
    unsigned char box_color;            /* 0 = no box */
};

short Auto_Input(void);
void Reset_Animation_Frame(struct s_animation_header *anim);
void Set_Animation_Frame(struct s_animation_header *anim, long frame);
void Draw(short x, short y, void *pict);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
void Box(short x, short y, short width, short height, short thickness, short color);
void Set_Window(short x1, short y1, short x2, short y2);
void Clip_On(void);
void Clip_Off(void);
void Squeeze_Paragraph_Centered(short x, short y, short width, short height, char *text, short spacing);

static unsigned char n_fake_buttons = 0;
static unsigned char n_click_thru_fields = 0;
struct s_fake_button fake_buttons[25];
struct s_click_thru_field click_thru_fields[25];

void Draw_Fake_Buttons(void)
{
    short field;
    short i;

    field = Auto_Input();
    for (i = 0; i < n_fake_buttons; i++)
    {
        if (fake_buttons[i].field != field)
        {
            Reset_Animation_Frame(fake_buttons[i].anim);
            Draw(fake_buttons[i].x, fake_buttons[i].y, fake_buttons[i].anim);
        }
        else if (fake_buttons[i].anim->total_frames > 0)
        {
            Set_Animation_Frame(fake_buttons[i].anim, 1);
            Draw(fake_buttons[i].x, fake_buttons[i].y, fake_buttons[i].anim);
        }
    }
}

void Add_Fake_Button_To_List(short x, short y, struct s_animation_header *anim, short field)
{
    fake_buttons[n_fake_buttons].x = x;
    fake_buttons[n_fake_buttons].y = y;
    fake_buttons[n_fake_buttons].anim = anim;
    fake_buttons[n_fake_buttons].field = field;
    n_fake_buttons++;
}

void Clear_Fake_Buttons(void)
{
    memset(fake_buttons, 0, sizeof(fake_buttons));
    n_fake_buttons = 0;
}

short Add_Fake_Button_Field(short x, short y, short unused, struct s_animation_header *anim, char *hotkey,
                            unsigned short button_sound)
{
    short field;

    field = Add_Hidden_Field(x, y, x + anim->ddx, y + anim->ddy, hotkey, button_sound);
    fake_buttons[n_fake_buttons].x = x;
    fake_buttons[n_fake_buttons].y = y;
    fake_buttons[n_fake_buttons].anim = anim;
    fake_buttons[n_fake_buttons].field = field;
    n_fake_buttons++;
    return field;
}

void Draw_Click_Thru_Fields(void)
{
    short i;

    for (i = 0; i < n_click_thru_fields; i++)
    {
        if (click_thru_fields[i].box_color > 0)
            Box(click_thru_fields[i].x1, click_thru_fields[i].y1, click_thru_fields[i].x2 - click_thru_fields[i].x1,
                click_thru_fields[i].y2 - click_thru_fields[i].y1, 1, click_thru_fields[i].box_color);
        Set_Window(click_thru_fields[i].x1, click_thru_fields[i].y1, click_thru_fields[i].x2,
                   click_thru_fields[i].y2);
        Clip_On();
        Squeeze_Paragraph_Centered(click_thru_fields[i].x1, click_thru_fields[i].y1 + 2,
                                   click_thru_fields[i].x2 - click_thru_fields[i].x1,
                                   click_thru_fields[i].y2 - click_thru_fields[i].y1 - 2,
                                   click_thru_fields[i].strings[*click_thru_fields[i].state], 2);
        Clip_Off();
    }
}

void Add_Click_Thru_Field_To_List(short x1, short y1, short x2, short y2, short field, char **strings,
                                  short n_states, short *state, unsigned char box_color, short alt_field)
{
    click_thru_fields[n_click_thru_fields].x1 = x1;
    click_thru_fields[n_click_thru_fields].y1 = y1;
    click_thru_fields[n_click_thru_fields].x2 = x2;
    click_thru_fields[n_click_thru_fields].y2 = y2;
    click_thru_fields[n_click_thru_fields].field = field;
    click_thru_fields[n_click_thru_fields].strings = strings;
    click_thru_fields[n_click_thru_fields].n_states = n_states;
    click_thru_fields[n_click_thru_fields].state = state;
    click_thru_fields[n_click_thru_fields].box_color = box_color;
    click_thru_fields[n_click_thru_fields].alt_field = alt_field;
    n_click_thru_fields++;
}

void Clear_Click_Thru_Fields(void)
{
    memset(click_thru_fields, 0, sizeof(click_thru_fields));
    n_click_thru_fields = 0;
}

short Add_Click_Thru_Field(short x1, short y1, short x2, short y2, char **strings, short n_states, short *state,
                           unsigned char box_color, char *hotkey, unsigned short button_sound, short alt_field)
{
    short field;

    field = Add_Hidden_Field(x1, y1, x2, y2, hotkey, button_sound);
    Add_Click_Thru_Field_To_List(x1, y1, x2, y2, field, strings, n_states, state, box_color, alt_field);
    return field;
}

void Evaluate_Click_Thru_Fields(short field)
{
    short i;

    for (i = 0; i < n_click_thru_fields; i++)
    {
        if (click_thru_fields[i].field == field || click_thru_fields[i].alt_field == field)
            *click_thru_fields[i].state = (*click_thru_fields[i].state + 1) % click_thru_fields[i].n_states;
    }
}
