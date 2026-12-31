/* FIREPTS.C - weapon fire points of the combat ships (Master of Orion II 1.31, D:\MOX\OTHERS\FIREPTS.C).
   Reconstructed from ORION2.EXE; function and variable names are Simtex's (debug info), the engine prototypes are
   Simtex's (allocate.c, farload.c, angle.c); parameter / local names and the player field name are ours. */

struct s_player {
    char f000[0x26];
    unsigned char ship_set;             /* +0x26: picks the fire-point table (0..7) - ours */
    char f027[0xea9 - 0x27];
};

struct s_fire_point {                   /* ours: one point of a fire-point row (4 per row, 16 bytes) */
    short x;
    short y;
};

extern long *screen_seg;
extern char FIREPTS_LBX[];
extern char g_firing_reflected_beam_flag;
extern struct s_player *player;

char *Allocate_Next_Block(long *seg, int size);
char *Far_Reload_Data(char *name, int entry, char *seg, int n, int count, int size);
char *Far_Reload_Next_Data(char *name, int entry, char *seg, int n, int count, int size);
void Rotate_Coordinates(short angle, int *x, int *y);

static char *fp_data_ptr[8];
static char *fp_seg;

void Load_FP_Data_From_LBX(void)
{
    short i;

    fp_seg = Allocate_Next_Block(screen_seg, 7056);
    for (i = 0; i < 8; i++) {
        if (i == 0) {
            fp_data_ptr[i] = Far_Reload_Data(FIREPTS_LBX, 0, fp_seg, i, 1, 784);
        } else {
            fp_data_ptr[i] = Far_Reload_Next_Data(FIREPTS_LBX, 0, fp_seg, i, 1, 784);
        }
    }
}

short N_Fire_Points(short weapon, short damage)
{
    short n;

    if (damage <= 10 || g_firing_reflected_beam_flag) {
        n = 1;
    } else if (damage < 30) {
        n = 2;
    } else if (damage < 60) {
        n = 3;
    } else if (damage <= 98) {
        n = 4;
    } else if (damage == 99) {
        n = 5;
    }
    if (weapon == 27) {
        n = (n < 2) ? 2 : n;
    }
    return n;
}

void Calc_FP_Offsets(short *x, short *y, short weapon, short damage, short player_n, short unused, short row,
                     unsigned char facing, unsigned char start, short shot)
{
    short set;
    int lx;
    struct s_fire_point *pts;
    short px;
    short n = 0;
    int ly;
    short py = 0;

    n = N_Fire_Points(weapon, damage);
    if (n % 2 == 1 && shot == n - 1) {
        *x = 0;
        *y = 0;
        return;
    }
    set = (player_n >= 8) ? 0 : player[player_n].ship_set;
    pts = (struct s_fire_point *)(fp_data_ptr[set] + row * 16);
    px = pts[(shot + start) % 4].x;
    py = pts[(shot + start) % 4].y;
    n = -(facing * 360 / 16);
    lx = px - 26;
    ly = py - 24;
    Rotate_Coordinates(n, &lx, &ly);
    *x = lx;
    *y = ly;
}
