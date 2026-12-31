/* ANTARANS.C - the Antaran attacks (Master of Orion II 1.31, D:\MOX\OTHERS\ANTARANS.C). Draft reconstructed
   from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */
#include <stdio.h>
#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

#pragma pack(1)
struct s_antarans {
    short attack;                       /* +0x00 (ours) */
    short res_off;                      /* +0x02: offensive resources (ours) */
    short res_def;                      /* +0x04 */
    short def[9];                       /* +0x06: defensive ships per size (ours) */
    short off[9];                       /* +0x18: offensive ships */
    short deployed[9];                  /* +0x2a */
    char f3c;
    int last_attack;                    /* +0x3d: stardate (ours) */
};
#pragma pack()

extern struct s_antarans antarans;
extern int stardate;
extern short NUM_STARS;
extern char settings[];
extern char temp_string[];

static unsigned char antaran_ship_cost[9] = { 2, 5, 12, 30, 75 };
static unsigned char n_max_antaran_off_ships[9] = { 4, 4, 3, 2, 2 };
static unsigned char n_max_antaran_def_ships[10] = { 0, 0, 3, 2, 7 };
static short first_antaran_ship_id;
static char offensive_titan_ship_built;

int Delta_Stardate(void);
static void Increment_Antaran_Resource_Level(void);
static short Antaran_Delay(void);
static short Antaran_Offensive_Resource_Bonus(void);
static short Antaran_Defensive_Resource_Bonus(void);
static char Antaran_Defensive_Force_At_Maximum(void);
static void Build_Antaran_Offensive_Ships(void);
static void Build_Antaran_Defensive_Ships(void);
static char Antarans_Should_Attack(void);
static char Deploy_Antaran_Ships(void);
static void Build_Antaran_Ships(short *resources, short *ships, unsigned char *n_max, char offensive);
static void Build_List_Of_Stars_By_Player(short player_num, short *list, short *n);
int Random(int n);
static short No_Small_Ships_After_N_Turns(void);
static short No_Medium_Ships_After_N_Turns(void);
int sprintf(char *buf, const char *fmt, ...);
char *strcat(char *d, const char *s);
static short Antaran_Total_Resources(void);
char N_Colonies_At_Star(short star_id, short player_num);
static short Antaran_Offensive_Force(void);
static short Antaran_Defensive_Force(void);
void Restock_Antaran_Ship(short size);
#pragma pack(1)
struct s_ship_ad {                      /* 129 bytes */
    char f00[0x64];
    char f64;                           /* +0x64 */
    short f65;                          /* +0x65 */
    short x;                            /* +0x67 */
    short y;                            /* +0x69 */
    char f6b[0x71 - 0x6b];
    char f71;                           /* +0x71 */
    short f72;                          /* +0x72 */
    char f74[0x81 - 0x74];
};
struct s_crew_data {                    /* 8 bytes */
    short f0;
    short offensive;
    short defensive;
    short boarding;
};
#pragma pack()
extern struct s_ship_ad *ship;
extern struct s_crew_data crew_data[];
short Get_Antaran_Victim(void);
static short Get_Antaran_Target_Star(short player_num);
static short Next_Antaran_Ship_Size(void);
void Load_Antaran_Ship_Design(char *design, short size);
short Set_Nonplayer_Ship_XY(short star_num, short type, char *design, short level);
int Create_Nonplayer_Ship(int owner, void *design, short x, int y);
void Ships_Try_To_Move_To(short *ids, short dest, char *result);
void Make_Ships_Move_To(short *ids, short dest, char *result);

void Antaran_Invasion_Check(void)
{
    if (Delta_Stardate() == 0)
        offensive_titan_ship_built = 0;
    Increment_Antaran_Resource_Level();
    Build_Antaran_Offensive_Ships();
    Build_Antaran_Defensive_Ships();
    if (Antarans_Should_Attack()) {
        antarans.attack = 0;
        if (Deploy_Antaran_Ships())
            antarans.last_attack = stardate;
    }
}

static short Antaran_Defensive_Force(void)
{
    short total;
    short i;

    total = 0;
    for (i = 0; i < 9; i++)
        total += antaran_ship_cost[i] * antarans.def[i];
    return total;
}

static short Antaran_Defensive_Resource_Bonus(void)
{
    short bonus;

    bonus = 100;
    if (settings[0xd4] == 3)
        bonus = 150;
    else if (settings[0xd4] == 4)
        bonus = 200;
    return bonus;
}

static short Antaran_Offensive_Resource_Bonus(void)
{
    short bonus;

    bonus = 100;
    if (settings[0xd4] == 3)
        bonus = 150;
    else if (settings[0xd4] == 4)
        bonus = 200;
    return bonus;
}

static short Antaran_Delay(void)
{
    short delay;

    delay = 0;
    switch ((unsigned char)settings[0xd9]) {
    case 0:
        delay = 200;
        break;
    case 1:
        delay = 100;
        break;
    case 2:
        delay = 0;
        break;
    }
    return delay;
}

static short Antaran_Offensive_Force(void)
{
    short total;
    short i;

    total = 0;
    for (i = 0; i < 9; i++)
        total += antaran_ship_cost[i] * antarans.off[i];
    return total;
}

static short Antaran_Total_Resources(void)
{
    return Antaran_Defensive_Force() + Antaran_Offensive_Force() + antarans.res_off + antarans.res_def;
}

static char Antarans_Should_Attack(void)
{
    int turns;                          /* set but never used (ours: the register choice shows it) */
    short total;
    short r;
    int off;
    short i;
    char any;
    char attack;

    turns = Delta_Stardate();
    total = Antaran_Total_Resources();
    any = 0;
    attack = 0;
    off = Antaran_Offensive_Force();
    if (off * 4 < total)
        return 0;
    for (i = 0; i < 9 && !any; i++)
        if (antarans.off[i] - antarans.deployed[i] > 0)
            any = 1;
    if (any)
        antarans.attack++;
    if (antarans.attack > 0) {
        r = Random(200) - 1;
        if (r < antarans.attack + 1)
            attack = 1;
    }
    return attack;
}

static void Build_Antaran_Defensive_Ships(void)
{
    strcpy(temp_string, "defensive");
    Build_Antaran_Ships(&antarans.res_def, antarans.def, n_max_antaran_def_ships, 0);
}

static void Build_Antaran_Offensive_Ships(void)
{
    strcpy(temp_string, "offensive");
    Build_Antaran_Ships(&antarans.res_off, antarans.off, n_max_antaran_off_ships, 1);
}

static void Build_Antaran_Ships(short *resources, short *ships, unsigned char *n_max, char offensive)
{
    char buf1[20];
    char buf3[20];
    char buf2[20];
    int age;
    short cost;
    char first;
    short k;
    short pick;
    short j;
    char done;
    char ok;

    age = Delta_Stardate() - Antaran_Delay();
    done = 0;
    first = 0;
    if (antaran_ship_cost[0] > *resources)
        done = 1;
    while (!done) {
        k = settings[0xd9] == 2;
        pick = -1;
        do {
            if (k == 0 && No_Small_Ships_After_N_Turns() < age)
                ok = 0;
            else if (k == 1 && No_Medium_Ships_After_N_Turns() < age)
                ok = 0;
            else
                ok = 1;
            if (ok && antaran_ship_cost[k] > 0 && *resources >= (cost = antaran_ship_cost[k]) && n_max[k] > ships[k]) {
                if (!first) {
                    first = 1;
                    sprintf(temp_string, "\n(%4d.%d) Building Antaran %s ships:", stardate / 10, stardate % 10,
                            !offensive ? "Defensive" : "Offensive");
                    if (!offensive) {
                        sprintf(temp_string, ">> current def ships (by size) : ");
                        for (j = 0; j < 9; ) {
                            sprintf(buf1, "%2d ", antarans.def[j]);
                            j++;
                            strcat(temp_string, buf1);
                        }
                    } else {
                        sprintf(temp_string, ">> current off ships (by size) : ");
                        for (j = 0; j < 9; ) {
                            sprintf(buf2, "%2d ", antarans.off[j]);
                            j++;
                            strcat(temp_string, buf2);
                        }
                        sprintf(temp_string, ">> off ships deployed (by size): ");
                        for (j = 0; j < 9; ) {
                            sprintf(buf3, "%2d ", antarans.deployed[j]);
                            j++;
                            strcat(temp_string, buf3);
                        }
                    }
                }
                sprintf(temp_string, "-------- building size %d, resources = %d, n_ships[%d] = %d", k, *resources, k,
                        ships[k]);
                sprintf(temp_string, "-------- n_max_ships[%d] = %d, cost = %d", k, n_max[k], antaran_ship_cost[k]);
                pick = k;
            } else
                k++;
        } while (pick == -1 && k < 9);
        if (pick == -1) {
            done = 1;
            continue;
        }
        ships[pick]++;
        if (pick <= 2 && n_max_antaran_off_ships[pick] == ships[pick])
            n_max_antaran_off_ships[pick] = 0;
        *resources -= antaran_ship_cost[pick];
        sprintf(temp_string, "-------- after build: resources = %3d, n_ships[%d] = %2d", *resources, pick, ships[pick]);
        if (pick == 4 && !offensive_titan_ship_built && settings[0xd4] > 2) {
            offensive_titan_ship_built = 1;
            for (j = 0; j < 9; j++)
                antaran_ship_cost[j] = antaran_ship_cost[j] * 90 / 100;
        }
    }
}

static void Build_List_Of_Stars_By_Player(short player_num, short *list, short *n)
{
    short i;
    short a;
    short b;
    short t;

    *n = 0;
    for (i = 0; i < NUM_STARS; i++)
        if (N_Colonies_At_Star(i, player_num) > 0)
        {
            list[*n] = i;
            (*n)++;
        }
    for (i = 0; i < *n / 2; i++) {
        a = Random(*n) - 1;
        b = Random(*n) - 1;
        if (a != b) {
            t = list[a];
            list[a] = list[b];
            list[b] = t;
        }
    }
}

int Delta_Stardate(void)
{
    return stardate - 35000;
}

static char Deploy_Antaran_Ships(void)
{
    short n;
    char buf2[20];
    short ids[2];
    short count;
    short size;
    char done;
    short target;
    short y;
    char buf[20];
    char design[100];
    short x;
    short dest;
    char info[16];

    done = 0;
    target = Get_Antaran_Target_Star(Get_Antaran_Victim());
    count = 0;
    sprintf(temp_string, "-< ships (by size)          : ");
    for (n = 0; n < 9; n++) {
        sprintf(buf, "%2d ", antarans.off[n]);
        strcat(temp_string, buf);
    }
    sprintf(temp_string, "-< ships deployed (by size) : ");
    for (size = 0; size < 9; size++) {
        sprintf(buf2, "%2d ", antarans.deployed[size]);
        strcat(temp_string, buf2);
    }
    dest = target + 500;
    while (!done) {
        memset(ids, -1, sizeof(ids));
        size = Next_Antaran_Ship_Size();
        if (size >= 0) {
            Load_Antaran_Ship_Design(design, size);
            if (count == 0) {
                n = Set_Nonplayer_Ship_XY(target, 8, design, 1);
                if (n == -1)
                    return 0;
                x = ship[n].x;
                y = ship[n].y;
            } else
                n = Create_Nonplayer_Ship(8, design, x, y);
            if (n != -1) {
                antarans.deployed[size]++;
                ids[0] = n;
                Ships_Try_To_Move_To(ids, target, info);
                if (info[5]) {
                    Make_Ships_Move_To(ids, target, info);
                    ship[n].f64 = 1;
                    ship[n].f65 = dest;
                    ship[n].f71 = 2;
                    ship[n].f72 = crew_data[2].f0 + 1;
                }
            } else
                done = 1;
            if (count >= 5 || n == -1)
                done = 1;
            count++;
        } else
            done = 1;
    }
    return 1;
}

static short Get_Antaran_Target_Star(short player_num)
{
    short stars[72];
    short n;
    short i;
    short target;

    target = -1;
    Build_List_Of_Stars_By_Player(player_num, stars, &n);
    for (i = 0; i < n; i++)
        if (Random(i + 1) == 1)
            target = stars[i];
    return target;
}

static void Increment_Antaran_Resource_Level(void)
{
    int t;
    int dt;
    int n;
    short off;
    short def;
    short a;
    short b;

    t = dt = Delta_Stardate() - Antaran_Delay();
    if (dt > 0 && dt % 25 == 0) {
        n = t = t / 25;
        off = Antaran_Offensive_Resource_Bonus();
        def = Antaran_Defensive_Resource_Bonus();
        t = (off * t + 99) / 100;
        n = (def * n + 99) / 100;
        a = t;
        b = n;
        antarans.res_off += a;
        if (Antaran_Defensive_Force_At_Maximum())
            antarans.res_off += b;
        else
            antarans.res_def += b;
    }
}

static char Antaran_Defensive_Force_At_Maximum(void)
{
    char at_max;
    short i;

    at_max = 1;
    for (i = 0; i < 9 && at_max; i++)
        if (n_max_antaran_def_ships[i] > 0 && n_max_antaran_def_ships[i] > antarans.def[i])
            at_max = 0;
    return at_max;
}

void Kill_Antaran_Defensive_Ship(short size)
{
    antarans.def[size] = MAX(antarans.def[size] - 1, 0);
    if (antarans.off[size] > 0) {
        antarans.off[size] = MAX(antarans.off[size] - 1, 0);
        antarans.def[size]++;
    }
}

void Kill_Antaran_Offensive_Ship(short size)
{
    antarans.off[size] = MAX(antarans.off[size] - 1, 0);
    Restock_Antaran_Ship(size);
}

void Modify_Antaran_Resource_Level(void)
{
}

static short Next_Antaran_Ship_Size(void)
{
    short size;
    short i;
    short n;

    size = -1;
    for (i = 8; i >= 0 && size == -1; i--) {
        n = MAX(antarans.off[i] - antarans.deployed[i], 0);
        if (n > 0)
            size = i;
    }
    return size;
}

static short No_Small_Ships_After_N_Turns(void)
{
    short bonus;

    bonus = Antaran_Offensive_Resource_Bonus();
    if (settings[0xd4] < 3)
        return 100;
    return 12500 / bonus;
}

static short No_Medium_Ships_After_N_Turns(void)
{
    short bonus;

    bonus = Antaran_Offensive_Resource_Bonus();
    if (settings[0xd4] < 3)
        return 199;
    return 20000 / bonus;
}

void Restock_Antaran_Ship(short size)
{
    antarans.deployed[size] = MAX(antarans.deployed[size] - 1, 0);
}
