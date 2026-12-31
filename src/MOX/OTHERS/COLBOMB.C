/* COLBOMB.C - the colony bombing screen (Master of Orion II 1.31, D:\MOX\OTHERS\COLBOMB.C).
   reconstructed from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#pragma pack(1)
struct s_bomb {                         /* 15 bytes */
    char *anim;                         /* +0x00 (ours) */
    short x;                            /* +0x04 */
    short y;                            /* +0x06 */
    short frame;                        /* +0x08 */
    char rubble;                        /* +0x0a (ours) */
    short bldg;                         /* +0x0b (ours) */
    unsigned char kind;                 /* +0x0d: 0 building, 1, 2, 3 (ours) */
    char started;                       /* +0x0e */
};
struct s_results {                      /* 73 bytes */
    signed char attacker;               /* +0x00 */
    unsigned char colony;               /* +0x01 (ours) */
    char f02;
    short f03;                          /* +0x03 (ours) */
    char f05;
    short f06;
    short f08;
    short f0a;
    short f0c;
    char bldgs[49];                     /* +0x0e */
    short f3f;                          /* +0x3f */
    char f41;
    char f42;                           /* +0x42 */
    char f43[0x49 - 0x43];
};
struct s_colony {                       /* 361 bytes */
    char f000[2];
    short planet;                       /* +0x02 */
    char f004[0x136 - 4];
    char buildings[0x169 - 0x136];      /* +0x136 */
};
struct s_player {                       /* 3753 bytes */
    char f00[0x15];
    char race_name[0xea9 - 0x15];       /* +0x15 */
};
struct s_building {                     /* 19 bytes */
    char *name;
    char f04[0x13 - 4];
};
#pragma pack()

extern char COLONY_LBX[];
extern char *screen_seg;
extern struct s_colony *colony;
extern int colony_handle;
extern short current_screen;
extern short return_screen;

static char *l_anims;
struct s_results *backup_results_ptr;
struct s_results *results_ptr;
short n_bombs;
static short fields;
struct s_bomb bombs[25];

char *Far_Reload_Next(char *file_name, int entry_num, char *base_seg);
void Clear_Fields(void);
void Delete_Structure(short record_num, char *address, int struct_size, short total_records);
void Turn_To_Rubble_CR_Bldg(short bldg);
void Remove_Building(short colony_num, short bldg);
void Copy_Structure(void *dst, void *src, short size);
void Set_Colony_Globals(short colony_num);
static void Add_Fields(void);
static void Add_Bomb_To_End_Of_Queue(void);
static void Do_Bomb(short n);
void Do_Summary_String_Popup(void);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
char *E_Strings(short n);
void Set_Page_Off(void);
void Fill(short x1, short y1, short x2, short y2, short color);
char *C_Anims(short n);
void Set_Colony_Font_To(char n);
char *Get_Planet_Name(short planet);
int sprintf(char *buf, const char *fmt, ...);
void Print_Centered(short x, short y, char *text);
void Draw_Colony_Bldgs(void);
void Copy_Off_To_Back(void);
void Set_Refresh_Stencil(void);
static void Draw_Summary(void);
extern char full_draw;
extern struct s_player *player;
extern struct s_building buildings[];
void Print(short x, short y, char *text);
void Race_Name(short player_num, char *buf);
void Text_Box(char *title, char *text);
extern unsigned char settings[];
int Random(int n);
static void Add_Building_To_Queue(short bldg, char rubble, char a, char kind);
char Get_Bldg_CR(short building, short *column, short *row);
int Bldg_Coords_To_Centered_Screen_Coord(int column, int row, int which);
static void Decrement_Bomb_Counters(short n);
void Set_Animation_Frame(struct s_animation_header *picture, long frame_num);
void Set_Window(short x1, short y1, short x2, short y2);
void Clip_On(void);
void Clip_Off(void);
void Draw(short x, short y, char *pict);

static void Add_Fields(void)
{
    fields = Add_Hidden_Field(0, 0, 639, 479, E_Strings(12), 0);
}

static void Load_Bombing_Anims(void)
{
    l_anims = Far_Reload_Next(COLONY_LBX, 1, screen_seg);
}

static void Update_Fields(void)
{
    Clear_Fields();
    Add_Fields();
}

static void Squeze_Out_Bomb(short n)
{
    Delete_Structure(n, bombs, sizeof(bombs[0]), 25);
    n_bombs--;
}

static void Add_Bomb_To_End_Of_Queue(void)
{
    short bldg;
    short i;
    short count;
    char rubble;
    char a;
    char kind;

    bldg = -1;
    rubble = 0;
    count = 0;
    a = 0;
    kind = 0;
    if (results_ptr->f03 + results_ptr->f06 != 0) {
        if (results_ptr->f03 > 0) {
            for (i = 0; i < 49; i++) {
                if (results_ptr->bldgs[i]) {
                    count++;
                    if (Random(count) == 1) {
                        rubble = 1;
                        a = 0;
                        bldg = i;
                        kind = 0;
                    }
                }
                if (results_ptr->f03 == 0)
                    break;
            }
            if (results_ptr->f08 > 0) {
                count++;
                if (Random(count) == 1) {
                    bldg = 22;
                    rubble = 0;
                    a = 0;
                    kind = 1;
                }
            }
            if (results_ptr->f0a > 0) {
                count++;
                if (Random(count) == 1) {
                    bldg = 2;
                    rubble = 0;
                    a = 0;
                    kind = 2;
                }
            }
            if (results_ptr->f0c > 0) {
                count++;
                if (Random(count) == 1) {
                    bldg = 14;
                    rubble = 0;
                    a = 0;
                    kind = 0;
                }
            }
        }
        if (results_ptr->f06 > 0) {
            count++;
            if (Random(count) == 1) {
                bldg = -1;
                a = 1;
                rubble = 0;
                kind = 3;
            }
        }
        if (count > 0)
            Add_Building_To_Queue(bldg, rubble, a, kind);
    }
}

static char Queue_Is_Empty(void)
{
    return n_bombs < 1;
}

static void Replace_With_New_Bomb(short n)
{
    Squeze_Out_Bomb(n);
    Add_Bomb_To_End_Of_Queue();
}

static void Decrement_Bomb_Counters(short n)
{
    switch (bombs[n].kind) {
    case 0:
        if (bombs[n].bldg == 3 || bombs[n].bldg == 14 || bombs[n].bldg == 40 || bombs[n].bldg == 41)
            results_ptr->f0c--;
        if (bombs[n].rubble)
            results_ptr->bldgs[bombs[n].bldg] = 0;
        results_ptr->f03--;
        break;
    case 1:
        results_ptr->f08--;
        results_ptr->f03--;
        break;
    case 2:
        results_ptr->f0a--;
        results_ptr->f03--;
        break;
    case 3:
        results_ptr->f06--;
        break;
    }
}

static void Allocate_Hit(short n)
{
    switch (bombs[n].kind) {
    case 0:
        if (bombs[n].rubble)
            Turn_To_Rubble_CR_Bldg(bombs[n].bldg);
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    }
}

static void Do_Bomb(short n)
{
    short frames;

    frames = ((short *)bombs[n].anim)[3];
    if (bombs[n].started) {
        if (bombs[n].frame < frames) {
            bombs[n].frame++;
            Set_Animation_Frame(bombs[n].anim, bombs[n].frame);
            Set_Window(0, 0, 639, 479);
            Clip_On();
            Draw(bombs[n].x, bombs[n].y, bombs[n].anim);
            Clip_Off();
        } else
            Replace_With_New_Bomb(n);
    } else if (Random(5) == 1)
        bombs[n].started = 1;
    if (bombs[n].frame > frames - 1)
        Allocate_Hit(n);
}

static void Do_Bombs(void)
{
    short t;
    short n;
    short i;

    if (Queue_Is_Empty()) {
        t = results_ptr->f03 + results_ptr->f06;
        n = t / 2 < 25 ? t / 2 : 25;
        if (t < 8)
            n = t;
        for (i = 0; i < n; i++)
            Add_Bomb_To_End_Of_Queue();
    }
    for (i = 0; i < n_bombs; i++)
        Do_Bomb(i);
}

static void Add_Building_To_Queue(short bldg, char rubble, char a, char kind)
{
    short row, col;
    short ok;

    ok = (unsigned char)Get_Bldg_CR(bldg, &col, &row);
    bombs[n_bombs].x = Bldg_Coords_To_Centered_Screen_Coord(col, row, 0) - 563;
    bombs[n_bombs].y = Bldg_Coords_To_Centered_Screen_Coord(col, row, 1) - 432;
    if (ok)
        bombs[n_bombs].rubble = rubble;
    bombs[n_bombs].frame = 0;
    bombs[n_bombs].started = 0;
    bombs[n_bombs].bldg = bldg;
    bombs[n_bombs].kind = kind;
    if (a)
        bombs[n_bombs].anim = l_anims;
    else
        bombs[n_bombs].anim = l_anims;
    Decrement_Bomb_Counters(n_bombs);
    n_bombs++;
}

static void Draw_Colony_Bombing_Screen(void)
{
    char buf[500];

    Set_Page_Off();
    if (full_draw) {
        Fill(0, 0, 639, 479, 0);
        Draw(0, 0, C_Anims(1));
        Draw(0, 0, C_Anims(0));
        Set_Colony_Font_To(4);
        sprintf(buf, E_Strings(0x11b), Get_Planet_Name(colony[colony_handle].planet));
        Print_Centered(319, 10, buf);
    }
    Draw_Colony_Bldgs();
    if (full_draw) {
        Copy_Off_To_Back();
        Set_Refresh_Stencil();
        full_draw = 0;
    } else {
        Do_Bombs();
        if (Queue_Is_Empty())
            Draw_Summary();
    }
}

static void Blow_Up_All_Bldgs(void)
{
    short i;

    for (i = 0; i < 49; i++) {
        if (results_ptr->bldgs[i] && colony[colony_handle].buildings[i]) {
            Remove_Building(colony_handle, i);
            results_ptr->f03 = 0;
            n_bombs = 0;
            results_ptr->f06 = 0;
        }
    }
}

static void Do_Summary_String_Popup(void)
{
    char race[500];
    char buf[4000];
    char *p;
    short lines, i;

    Set_Colony_Font_To(4);
    Race_Name(backup_results_ptr->attacker, race);
    p = buf;
    p += sprintf(buf, E_Strings(0x33), Get_Planet_Name(colony[backup_results_ptr->colony].planet), race);
    lines = 1;
    if (backup_results_ptr->f0c) {
        lines++;
        p += sprintf(p, E_Strings(0x1d), backup_results_ptr->f0c);
    }
    if (backup_results_ptr->f08) {
        lines++;
        p += sprintf(p, E_Strings(0x18), backup_results_ptr->f08);
    }
    if (backup_results_ptr->f0a) {
        lines++;
        p += sprintf(p, E_Strings(0x11), backup_results_ptr->f0a);
    }
    if (backup_results_ptr->f05) {
        lines++;
        p += sprintf(p, E_Strings(0x1b), backup_results_ptr->f3f);
    }
    for (i = 0; i < 49 && lines < 15; i++) {
        if (backup_results_ptr->bldgs[i]) {
            if (settings[0xd2] == 4)
                p += sprintf(p, "Edificio distrutto: %s", buildings[i].name);
            else
                p += sprintf(p, E_Strings(0x37), buildings[i].name);
            lines++;
        }
    }
    if (lines > 15)
        p += sprintf(p, E_Strings(0x17a));
    if (backup_results_ptr->f42) {
        if (settings[0xd2] == 4)
            sprintf(p, "Perdita di:%s", Get_Planet_Name(colony[backup_results_ptr->colony].planet));
        else
            sprintf(p, E_Strings(0x37), Get_Planet_Name(colony[backup_results_ptr->colony].planet));
    }
    Text_Box(E_Strings(0x1f2), buf);
}

static void Draw_Summary(void)
{
    short n, i, y;
    char buf[500];

    Set_Colony_Font_To(4);
    sprintf(buf, E_Strings(0x32), Get_Planet_Name(colony[backup_results_ptr->colony].planet),
            player[backup_results_ptr->attacker].race_name);
    n = 0;
    Print(20, n * 20 + 40, buf);
    n++;
    sprintf(buf, E_Strings(0x1c), backup_results_ptr->f0c);
    Print(20, n * 20 + 40, buf);
    n++;
    sprintf(buf, E_Strings(0x22), backup_results_ptr->f08);
    Print(20, n * 20 + 40, buf);
    n++;
    sprintf(buf, E_Strings(0x21), backup_results_ptr->f0a);
    Print(20, n * 20 + 40, buf);
    n++;
    if (backup_results_ptr->f05) {
        sprintf(buf, E_Strings(0x1a), backup_results_ptr->f3f);
        Print(20, n * 20 + 40, buf);
        n++;
    }
    y = n * 20 + 40;
    for (i = 0; i < 49; i++) {
        if (backup_results_ptr->bldgs[i]) {
            sprintf(buf, E_Strings(0x36), buildings[i].name);
            n++;
            Print(20, y, buf);
            y += 20;
        }
    }
}

void Colony_Bombing_Screen(struct s_results *results)
{
    struct s_results backup;

    results_ptr = results;
    Copy_Structure(&backup, results, sizeof(backup));
    backup_results_ptr = &backup;
    Do_Summary_String_Popup();
    Set_Colony_Globals(results_ptr->colony);
    current_screen = return_screen;
}
