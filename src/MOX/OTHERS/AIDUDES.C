/* AIDUDES.C - AI colony population management (Master of Orion II 1.31, D:\MOX\OTHERS\AIDUDES.C). Draft
   reconstructed from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <string.h>

#pragma pack(1)
struct s_pop {                          /* 4 bytes */
    unsigned race : 4;
    unsigned f4 : 3;
    unsigned job : 2;                   /* bits 7-8 (ours) */
    unsigned moved : 1;                 /* bit 9 (ours) */
    unsigned f10 : 1;                   /* bit 10 */
    unsigned f11 : 21;
};
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01;
    short planet;                       /* +0x02 */
    char f04[2];
    char f06;                           /* +0x06 */
    char f07;
    short f08;                          /* +0x08 */
    unsigned char pop_count;            /* +0x0a */
    char f0b;
    struct s_pop pop[42];               /* +0x0c */
    char fb4[0xdd - 0xb4];
    unsigned char fdd;                  /* +0xdd */
    char fde[2];
    unsigned char fe0;                  /* +0xe0 */
    char fe1[6];
    short food;                         /* +0xe7 */
    short fe9;                          /* +0xe9 */
    char feb[0xfc - 0xeb];
    unsigned char eaten[4];             /* +0xfc */
    unsigned char f100[4];              /* +0x100 */
    char f104[0x115 - 0x104];
    short queue[7];                     /* +0x115 */
    char f123[0x12f - 0x123];
    unsigned char f12f;                 /* +0x12f */
    char f130[0x136 - 0x130];
    unsigned char bld[49];              /* +0x136 */
    char f167[2];
};
struct s_planet {                       /* 17 bytes */
    char f00[6];
    unsigned char f06;                  /* +0x06 */
    char f07[0x11 - 7];
};
struct s_ship {                         /* 129 bytes */
    char f00[0x10];
    unsigned char size;                 /* +0x10 */
    unsigned char type;                 /* +0x11 */
    char f12[0x64 - 0x12];
    char status;                        /* +0x64 */
    short location;                     /* +0x65 */
    char f67[0x81 - 0x67];
};
struct s_our_colony {                   /* 13 bytes */
    unsigned char colony;               /* +0x00 */
    unsigned char farmers;              /* +0x01 (ours) */
    char f02;
    unsigned char first;                /* +0x03 (ours) */
    unsigned char scientists;           /* +0x04 (ours) */
    unsigned char workers;              /* +0x05 (ours) */
    unsigned char last;                 /* +0x06 (ours) */
    unsigned char f07;                  /* +0x07 */
    short worth;                        /* +0x08 (ours) */
    short worth2;                       /* +0x0a (ours) */
    char f0c;                           /* +0x0c */
};
struct s_player {                       /* 3753 bytes */
    char f00[0x28];
    unsigned char f28;                  /* +0x28 */
    char f29[0x36 - 0x29];
    short freighters;                   /* +0x36 (ours) */
    short food;                         /* +0x38 (ours) */
    char f3a[0xa6 - 0x3a];
    short population;                   /* +0xa6 (ours) */
    char fa8[0xaa - 0xa8];
    short faa;                          /* +0xaa */
    short fac;                          /* +0xac */
    char fae[2];
    short fb0;                          /* +0xb0 */
    short fb2;                          /* +0xb2 */
    char fb4[0x117 - 0xb4];
    unsigned char app[0x326 - 0x117];   /* +0x117: per technology application */
    char design[5][0x63];               /* +0x326 */
    char f515[0x59d - 0x515];
    char f59d;                          /* +0x59d */
    char f59e[0x89f - 0x59e];
    signed char f89f;                   /* +0x89f */
    char f8a0[0x8a9 - 0x8a0];
    char f8a9;                          /* +0x8a9 */
    char f8aa;                          /* +0x8aa */
    char f8ab[0x8b1 - 0x8ab];
    char f8b1;                          /* +0x8b1 */
    char f8b2[0x8b6 - 0x8b2];
    char f8b6;                          /* +0x8b6 */
    char f8b7[0xea9 - 0x8b7];
};
struct s_airefit_entry {                /* 6 bytes */
    short ship;
    unsigned value;
};
struct s_airefit {                      /* 3002 bytes */
    short count;
    struct s_airefit_entry list[500];
};
struct s_ai_player_info {               /* 58 bytes */
    short f00;
    char f02[0x3a - 2];
};
struct s_star {                         /* 113 bytes */
    char f00[0x38];
    unsigned char owners;               /* +0x38 */
    char f39[0x71 - 0x39];
};
struct s_enroute_human {                /* 10 bytes */
    char f00[3];
    char f03;
    char f04[6];
};
#pragma pack()

extern struct s_colony *colony;
extern struct s_airefit *airefit;
extern struct s_ai_player_info *ai_player_info;
extern struct s_enroute_human *enroute_human_ships;
extern int stardate;
extern struct s_star *star;
int Random(int n);
void *memmove(void *dst, const void *src, unsigned n);
extern struct s_player *player;
extern short NUM_PLAYERS;
extern short NUM_COLONIES;
static struct s_player *p_ai;
static struct s_our_colony *our_blockaded;
static struct s_colony *Sort_Pops_colony;
static struct s_our_colony *Sort_Pops_colony_info;
static struct s_our_colony *our_colonies;
static struct s_our_colony *our_unblockaded;
static short i_ai;
static short n_our_unblockaded;
static short n_our_colonies;
static short n_our_blockaded;
extern unsigned char settings[];
extern struct s_planet *planet;
extern struct s_ship *ship;
void Load_Doom_Star_Ship_Design(short player_num, char *design);
static void Do_Blockaded_Colony(struct s_our_colony *a);
static void Do_Unblockaded_Colony(struct s_our_colony *a);
static void Assign_Additional_Research_Industry(void);
void Assign_Empire_Building(short player_num);
static void Assign_Additional_Unblockaded_Farmers(void);
void Do_Player_Colony_Post_Production(short player_num);
static void Industry_Sanity_Check(void);
short Event_Check_Space_Anomaly(short colony_num);
static int Sort_Pops_F_IR(struct s_pop *a, struct s_pop *b);
static int F_IR_Worthiness(struct s_our_colony *a, struct s_pop *pop);
void Colony_Calculation(short colony_num);
short Player_War_Level(short player_num);
static void Collect_AI_Colonies(void);
void Keep_Ship_Designs_Up_To_Date(void);
void Freighter_Cheat(int player_num);
static void Do_Ship_Upgrade_Cheats(void);
void Empire_Buy_Outright(short player_num);
void Colony_AI_Given_Tax(void);
long isqrt(unsigned long n);
short Get_Weighted_Choice_Char(char *w, short n);
void Clear_Colony_Queue(short colony_num);

char Colony_Is_Blockaded(struct s_colony *c);
void Assign_Colony_Building(struct s_colony *c);
short Colony_Pop_Prod_Produced(struct s_colony *c, struct s_pop *pop, short kind);
int Random(int n);
static void Compute_Max_Min_R_I_Worthiness(struct s_our_colony *a);
void Mox_Update(void);
static void Assign_Required_Colonists(struct s_our_colony *a);
void Pre_Import_Computing(struct s_colony *c);
short Event_Check_Colony_Researching(short colony_num);
void qsort(void *base, unsigned n, unsigned size, int (*cmp)(const void *, const void *));
void Colony_AI(short player_num);


void Do_Player_Colony_Calculations(short player_num);

static int Sort_Colonies_Blockaded(unsigned char *a, unsigned char *b)
{
    struct s_colony *ca, *cb;

    ca = &colony[*a];
    cb = &colony[*b];
    return Colony_Is_Blockaded(cb) - Colony_Is_Blockaded(ca);
}

static void Collect_AI_Colonies(void)
{
    struct s_colony *c;

    n_our_colonies = 0;
    n_our_blockaded = 0;
    n_our_unblockaded = 0;
    memset(our_colonies, 0, NUM_COLONIES * sizeof(struct s_our_colony));
    for (c = &colony[NUM_COLONIES]; c > colony;) {
        c--;
        if (c->owner == i_ai && !Event_Check_Space_Anomaly(c - colony) && c->f06 == 0) {
            our_colonies[n_our_colonies].colony = c - colony;
            if (Colony_Is_Blockaded(c))
                n_our_blockaded++;
            else
                n_our_unblockaded++;
            n_our_colonies++;
        }
    }
    qsort(our_colonies, n_our_colonies, sizeof(struct s_our_colony), (int (*)(const void *, const void *))Sort_Colonies_Blockaded);
    our_blockaded = our_colonies;
    our_unblockaded = our_colonies + n_our_blockaded;
}

static void Assign_Buildings(void)
{
    struct s_our_colony *p;

    for (p = &our_colonies[n_our_colonies]; p > our_colonies;) {
        p--;
        Assign_Colony_Building(&colony[p->colony]);
    }
}

static void Clear_Build_Queues_If_New_Tech(char force)
{
    struct s_our_colony *a;
    struct s_colony *c;
    char w[50];
    int choice;

    for (a = &our_colonies[n_our_colonies]; a > our_colonies;) {
        a--;
        c = &colony[a->colony];
        if (!force && c->queue[0] != -1
            && ((c->queue[0] != -3 && c->queue[0] != -2 && c->queue[0] != -10) ? 1 : 0))
            continue;
        if (c->queue[0] <= -100 && ship[(c->queue[0] + 100) * -1].status == 4)
            return;
        memset(w, 0, sizeof(w));
        w[49] = 55;
        if (c->pop_count >= 5 && p_ai->app[0x1bb - 0x117] == 3 && c->bld[0x15d - 0x136] == 0)
            w[0x27] = c->pop_count + 25;
        if (c->pop_count >= 5 && p_ai->app[0x19e - 0x117] == 3 && c->bld[0x153 - 0x136] == 0)
            w[0x1d] = c->pop_count + 20;
        if (p_ai->app[0x1c9 - 0x117] == 3 && c->bld[0x161 - 0x136] == 0)
            w[0x2b] = 20;
        if (p_ai->app[0x16e - 0x117] == 3 && c->bld[0x14b - 0x136] == 0)
            w[0x15] = 20;
        if (p_ai->app[0x12d - 0x117] == 3 && c->bld[0x13d - 0x136] == 0)
            w[0x07] = 35;
        if (p_ai->app[0x1b3 - 0x117] == 3 && c->bld[0x15a - 0x136] == 0)
            w[0x24] = 20;
        if (p_ai->app[0x148 - 0x117] == 3 && c->bld[0x142 - 0x136] == 0)
            w[0x0c] = 10;
        if (p_ai->app[0x1b1 - 0x117] == 3 && c->bld[0x158 - 0x136] == 0)
            w[0x22] = 7;
        if (c->pop_count >= 5 && p_ai->app[0x1af - 0x117] == 3 && c->bld[0x157 - 0x136] == 0)
            w[0x21] = c->pop_count + 15;
        if (c->pop_count >= 5 && p_ai->f59d == 0) {
            if (p_ai->app[0x1b2 - 0x117] == 3 && c->bld[0x159 - 0x136] == 0)
                w[0x23] = 20;
            if (p_ai->app[0x19f - 0x117] == 3 && c->bld[0x154 - 0x136] == 0)
                w[0x1e] = 10;
        }
        if (player[p_ai - player].f89f / 2 != 3) {
            if (player[p_ai - player].f89f / 2 == 1 || player[p_ai - player].f89f / 2 == 0) {
                if (p_ai->app[0x17e - 0x117] == 3 && c->bld[0x14c - 0x136] == 0 && c->bld[0x138 - 0x136] == 0)
                    w[0x16] = 37;
                if (p_ai->app[0x125 - 0x117] == 3 && c->bld[0x138 - 0x136] == 0 && c->bld[0x14c - 0x136] == 0)
                    w[0x02] = 10;
            }
            if (c->pop_count >= 3 && p_ai->app[0x16d - 0x117] == 3 && c->bld[0x14a - 0x136] == 0)
                w[0x14] = c->pop_count + 25;
            if (c->pop_count >= 3 && p_ai->app[0x1a4 - 0x117] == 3 && c->bld[0x155 - 0x136] == 0)
                w[0x1f] = c->pop_count + 10;
        }
        if (p_ai->app[0x154 - 0x117] == 3 && c->bld[0x145 - 0x136] == 0)
            w[0x0f] = 30;
        if (c->f08 >= 5 && a->f0c == 0) {
            if (p_ai->app[0x149 - 0x117] == 3 && c->bld[0x143 - 0x136] == 0)
                w[0x0d] = isqrt(c->f08) + 8;
            if (p_ai->app[0x12a - 0x117] == 3 && c->bld[0x13b - 0x136] == 0)
                w[0x05] = isqrt(c->f08) + 8;
            if (p_ai->app[0x1a5 - 0x117] == 3 && c->bld[0x156 - 0x136] == 0)
                w[0x20] = 10;
        }
        if (p_ai->app[0x19a - 0x117] == 3 && c->bld[0x14f - 0x136] == 0) {
            switch (planet[c->planet].f06) {
            case 0:
                if (p_ai->f8a9 == 0)
                    w[0x19] = 10;
                break;
            case 1:
                if (p_ai->f8a9 != 0)
                    w[0x19] = 10;
                break;
            case 2:
                if (p_ai->f8aa == 0)
                    w[0x19] = 20;
                break;
            }
        }
        choice = Get_Weighted_Choice_Char(w, 50);
        if (choice < 49) {
            Clear_Colony_Queue(c - colony);
            c->queue[0] = choice;
        }
    }
}

static void Keep_Ship_Designs_Up_To_Date(void)
{
    char doom[99];
    struct s_our_colony *p;
    struct s_ship *s;
    int q;

    *(short *)&doom[0x5e] = 0;
    for (p = &our_colonies[n_our_colonies]; p > our_colonies;) {
        p--;
        q = colony[p->colony].queue[0];
        if (q <= -100) {
            s = &ship[(q + 100) * -1];
            if (s->type == 0) {
                if (s->size < 5) {
                    memcpy(s, (char *)p_ai + 0x326 + s->size * 99, 99);
                } else {
                    if (*(short *)&doom[0x5e] == 0)
                        Load_Doom_Star_Ship_Design(i_ai, doom);
                    memcpy(s, doom, 99);
                }
            }
        }
    }
}

static void Freighter_Cheat(int player_num)
{
    if (player[player_num].food < 0 || player[player_num].fb0 < 0) {
        if (Random(50) <= 1 - player[player_num].food * settings[0xd4]) {
            player[player_num].freighters += 5;
            return;
        }
        if (player[player_num].freighters == 0 && settings[0xd4] >= 1)
            player[player_num].freighters = 5;
    }
}

static void Do_Ship_Upgrade_Cheats(void)
{
    int ok;
    static const unsigned char upgrade_chance[5] = { 2, 10, 35, 50, 115 };
    struct s_ship *s;
    int loc;
    struct s_airefit *r;
    int n;
    int size;
    r = &airefit[i_ai];
    n = r->count;
    if (stardate <= 35035 || n == 0)
        return;
    ok = Random(900) <= (upgrade_chance[settings[0xd4]] + r->list[n - 1].value) * 2;
    if (ai_player_info[i_ai].f00 < 2 || Random(player[i_ai].population) <= 8)
        ok = 0;
    while (n != 0 && ok != 0) {
        n--;
        loc = ship[r->list[n].ship].location;
        s = &ship[r->list[n].ship];
        if (enroute_human_ships[loc].f03 != 0)
            continue;
        if (star[loc].owners & ~(1 << i_ai))
            continue;
        if (s->size < 5)
            memcpy(s, p_ai->design[s->size], 0x63);
        else
            Load_Doom_Star_Ship_Design(i_ai, (char *)s);
        r->count--;
        memmove(&r->list[n], &r->list[n + 1], (r->count - n) * sizeof(struct s_airefit_entry));
        ok--;
    }
}

static int Sort_Pops_Fixed(struct s_pop *a, struct s_pop *b)
{
    unsigned char fa, fb;

    fa = (a->race == 8 || a->race == 9);
    fb = (b->race == 8 || b->race == 9);
    return fb - fa;
}

static void Assign_Required_Colonists(struct s_our_colony *a)
{
    short m;
    char t;
    struct s_pop *first;
    struct s_pop *p;
    struct s_colony *c;
    short n;

    c = &colony[a->colony];
    t = player[c->owner].f59d;
    a->first = 0;
    a->farmers = 0;
    a->f02 = 0;
    first = c->pop;
    n = 0;
    for (p = first + c->pop_count; p > first;) {
        p--;
        if (p->race == 8 || p->race == 9) {
            a->first++;
            switch (p->job) {
            case 0:
                a->farmers++;
                break;
            case 1:
                a->f02++;
                break;
            case 2:
                if (t)
                    p->moved = 0;
                break;
            }
        } else {
            p->moved = 0;
        }
        if (p->race < 8 && !player[p->race].f8b6) {
            m = n + 1;
            if (!p->f10) {
                n = m;
            } else {
                switch (c->f12f) {
                case 2:
                case 3:
                    n = m;
                    break;
                }
            }
        }
    }
    if (n * 2 < c->pop_count && player[c->owner].f8b1 && player[c->owner].fb0 >= 0)
        a->f0c = 1;
    Sort_Pops_colony = c;
    qsort(first, c->pop_count, 4, (int (*)(const void *, const void *))Sort_Pops_Fixed);
    a->scientists = a->first;
    a->workers = c->pop_count;
    a->last = c->pop_count;
}

static short FI_Worthiness(struct s_colony *c, struct s_pop *pop)
{
    return Colony_Pop_Prod_Produced(c, pop, 0) - Colony_Pop_Prod_Produced(c, pop, 1);
}

static int Sort_Pops_FI(struct s_pop *a, struct s_pop *b)
{
    short wa, wb;

    wa = FI_Worthiness(Sort_Pops_colony, a);
    wb = FI_Worthiness(Sort_Pops_colony, b);
    return (wb == wa) ? Colony_Pop_Prod_Produced(Sort_Pops_colony, a, 0) - Colony_Pop_Prod_Produced(Sort_Pops_colony, b, 0) : wb - wa;
}

static void Do_Blockaded_Colony(struct s_our_colony *a)
{
    struct s_colony *c;
    int job;

    c = &colony[a->colony];
    Assign_Required_Colonists(a);
    Sort_Pops_colony = c;
    qsort(&c->pop[a->first], c->pop_count - a->first, 4, (int (*)(const void *, const void *))Sort_Pops_FI);
    if (c->fdd > 0) {
        for (;;) {
            Pre_Import_Computing(c);
            if (a->scientists >= a->workers)
                break;
            if (c->food + c->food < c->eaten[0] + c->eaten[1] + c->eaten[2] + c->eaten[3]) {
                if (a->farmers < c->fe0) {
                    c->pop[a->scientists].job = 0;
                    c->pop[a->scientists].moved = 1;
                    a->farmers++;
                    a->scientists++;
                }
            } else {
                a->workers--;
                c->pop[a->workers].job = 1;
                c->pop[a->workers].moved = 1;
            }
        }
    } else {
        if (Event_Check_Colony_Researching(a->colony))
            job = 2;
        else
            job = 1;
        while (a->scientists < a->workers) {
            c->pop[a->scientists].job = job;
            c->pop[a->scientists].moved = 1;
            a->scientists++;
        }
    }
    Pre_Import_Computing(c);
}

static int Sort_Pops_R_I(struct s_pop *a, struct s_pop *b)
{
    short ra, rb, ia, ib; short wa, wb;

    ra = Colony_Pop_Prod_Produced(Sort_Pops_colony, a, 1);
    rb = Colony_Pop_Prod_Produced(Sort_Pops_colony, b, 1);
    ia = Colony_Pop_Prod_Produced(Sort_Pops_colony, a, 2);
    ib = Colony_Pop_Prod_Produced(Sort_Pops_colony, b, 2);
    wa = ia - ra;
    wb = ib - rb;
    if (wa == wb) {
        if (rb == ra)
            return a->race - b->race;
        return ra - rb;
    }
    return wb - wa;
}

static int Sort_Pops_FR_I(struct s_pop *a, struct s_pop *b)
{
    short fa;
    short ra;
    short fb;

    if (Sort_Pops_colony->fdd > 0) {
        short wa, rb, wb;

        fa = Colony_Pop_Prod_Produced(Sort_Pops_colony, a, 0);
        ra = Colony_Pop_Prod_Produced(Sort_Pops_colony, a, 1);
        wa = fa + Colony_Pop_Prod_Produced(Sort_Pops_colony, a, 2) - ra * 2;
        fb = Colony_Pop_Prod_Produced(Sort_Pops_colony, b, 0);
        rb = Colony_Pop_Prod_Produced(Sort_Pops_colony, b, 1);
        wb = fb + Colony_Pop_Prod_Produced(Sort_Pops_colony, b, 2) - rb * 2;
        if (wb == wa) {
            if (fb == fa) {
                if (ra == rb)
                    return a->race - b->race;
                return ra - rb;
            }
            return fb - fa;
        }
        return wb - wa;
    }
    return Sort_Pops_R_I(a, b);
}

static void Compute_Max_Min_R_I_Worthiness(struct s_our_colony *a)
{
    struct s_colony *c;
    struct s_pop *first, *last;

    c = &colony[a->colony];
    if (a->scientists < a->workers) {
        first = &c->pop[a->scientists];
        last = &c->pop[a->workers - 1];
        a->worth = Colony_Pop_Prod_Produced(c, first, 2) - Colony_Pop_Prod_Produced(c, first, 1);
        a->worth2 = Colony_Pop_Prod_Produced(c, last, 2) - Colony_Pop_Prod_Produced(c, last, 1);
    } else {
        a->worth = -32767;
        a->worth2 = 32767;
    }
}

static void Do_Unblockaded_Colony(struct s_our_colony *a)
{
    struct s_colony *c;
    int max;

    c = &colony[a->colony];
    max = (c->pop_count + 4) / 5;
    Assign_Required_Colonists(a);
    Sort_Pops_colony = c;
    qsort(&c->pop[a->first], c->pop_count - a->first, 4, (int (*)(const void *, const void *))Sort_Pops_FR_I);
    if (Event_Check_Colony_Researching(a->colony))
        max = 0;
    Pre_Import_Computing(c);
    for (;;) {
        if (a->scientists >= a->last)
            break;
        if (a->f02 >= max && c->fe9 * 2 >= c->f100[0] + c->f100[1] + c->f100[2] + c->f100[3])
            break;
        a->last--;
        c->pop[a->last].job = 1;
        c->pop[a->last].moved = 1;
        a->f02++;
        Pre_Import_Computing(c);
    }
    a->workers = a->last;
    a->f07 = c->f08;
    Sort_Pops_colony = c;
    qsort(&c->pop[a->first], a->workers - a->scientists, 4, (int (*)(const void *, const void *))Sort_Pops_R_I);
    Compute_Max_Min_R_I_Worthiness(a);
}

static void Grab_Worker(struct s_our_colony *a)
{
    struct s_colony *c;

    c = &colony[a->colony];
    a->workers--;
    c->pop[a->workers].job = 1;
    c->pop[a->workers].moved = 1;
    Compute_Max_Min_R_I_Worthiness(a);
}

static void Grab_Scientist(struct s_our_colony *a)
{
    struct s_colony *c;

    c = &colony[a->colony];
    c->pop[a->scientists].job = 2;
    c->pop[a->scientists].moved = 1;
    a->scientists++;
    Compute_Max_Min_R_I_Worthiness(a);
}

static void Assign_Additional_Research_Industry(void)
{
    unsigned r;
    struct s_our_colony *best;
    struct s_colony *c;
    short v;
    struct s_our_colony *a;
    unsigned i;
    char done;

    r = 10;
    i = 18;
    done = 0;
    if (p_ai->fb2 < 0)
        i += isqrt(-p_ai->fb2);
    if (p_ai->f59d)
        r = 0;
    else if (p_ai->f28 == 3)
        r += 2;
    else if (p_ai->f28 == 4)
        i += 2;
    Do_Player_Colony_Calculations(i_ai);
    while (!done) {
        if (p_ai->fac * i < p_ai->faa * r) {
            best = 0;
            v = -32767;
            for (a = our_unblockaded + n_our_unblockaded; a > our_unblockaded; ) {
                a--;
                if (v < a->worth) {
                    best = a;
                    v = a->worth;
                }
            }
            if (best == 0) {
                done = 1;
            } else {
                c = &colony[best->colony];
                c->pop[best->scientists].job = 2;
                c->pop[best->scientists].moved = 1;
                best->scientists++;
                Compute_Max_Min_R_I_Worthiness(best);
                Colony_Calculation(best->colony);
            }
        } else {
            best = 0;
            v = 32767;
            for (a = our_unblockaded + n_our_unblockaded; a > our_unblockaded; ) {
                a--;
                if (v > a->worth2) {
                    best = a;
                    v = a->worth2;
                }
            }
            if (best == 0) {
                done = 1;
            } else {
                best->workers--;
                c = &colony[best->colony];
                c->pop[best->workers].job = 1;
                c->pop[best->workers].moved = 1;
                Compute_Max_Min_R_I_Worthiness(best);
                Colony_Calculation(best->colony);
            }
        }
    }
}

static int F_IR_Worthiness(struct s_our_colony *a, struct s_pop *pop)
{
    int produced;
    int w;

    produced = Colony_Pop_Prod_Produced(&colony[a->colony], pop, 0);
    w = produced;
    if (pop->job == 1) {
        w -= Colony_Pop_Prod_Produced(&colony[a->colony], pop, 1);
        if (a->f07 < colony[a->colony].f08)
            w += 1000;
    } else
        w -= Colony_Pop_Prod_Produced(&colony[a->colony], pop, 2);
    return w;
}

static int Sort_Pops_F_IR(struct s_pop *a, struct s_pop *b)
{
    int fa, fb, wa, wb;

    fa = Colony_Pop_Prod_Produced(Sort_Pops_colony, a, 0);
    fb = Colony_Pop_Prod_Produced(Sort_Pops_colony, b, 0);
    if (a->job == 1) {
        wa = fa - Colony_Pop_Prod_Produced(Sort_Pops_colony, a, 1);
        if (Sort_Pops_colony_info->f07 < Sort_Pops_colony->f08)
            wa += 1000;
    } else {
        wa = fa - Colony_Pop_Prod_Produced(Sort_Pops_colony, a, 2);
    }
    if (b->job == 1) {
        wb = fb - Colony_Pop_Prod_Produced(Sort_Pops_colony, b, 1);
        if (Sort_Pops_colony_info->f07 < Sort_Pops_colony->f08)
            wb += 1000;
    } else {
        wb = fb - Colony_Pop_Prod_Produced(Sort_Pops_colony, b, 2);
    }
    if (wa == wb) {
        if (fa == fb) {
            if (a->job == b->job)
                return a->race - b->race;
            return a->job - b->job;
        }
        return fa - fb;
    }
    return wb - wa;
}

static void Make_First_Unassigned_Into_Farmer(struct s_our_colony *a)
{
    struct s_colony *c;
    int food;
    int first;

    c = &colony[a->colony];
    food = c->f08;
    c->pop[a->scientists].job = 0;
    c->pop[a->scientists].moved = 1;
    a->scientists++;
    a->farmers++;
    Pre_Import_Computing(c);
    if (c->f08 < food) {
        Sort_Pops_colony = &colony[a->colony];
        Sort_Pops_colony_info = a;
        first = a->scientists;
        qsort(Sort_Pops_colony->pop + first, a->workers - first, 4, Sort_Pops_F_IR);
    }
    if (a->farmers < c->fe0 && a->scientists < c->pop_count)
        a->worth = F_IR_Worthiness(a, colony[a->colony].pop + a->scientists);
    else
        a->worth = 0x8001;
}

static void Assign_Additional_Unblockaded_Farmers(void)
{
    int m;
    int colony_id;
    int head;
    int best;
    struct s_our_colony *list[250];
    int ci;
    int n;
    struct s_colony *c;
    char stuck;
    int col;
    int k;
    struct s_our_colony *a;
    char gave_food;

    gave_food = 0;
    stuck = 0;
    if (n_our_unblockaded > 0) {
        n = 0;
        for (a = our_unblockaded + n_our_unblockaded; a > our_unblockaded;) {
            a--;
            colony_id = a->colony;
            c = &colony[colony_id];
            a->scientists = a->first;
            a->workers = a->last;
            if (a->scientists < a->workers && a->farmers < c->fe0 && c->fdd > 0) {
                Sort_Pops_colony = c;
                Sort_Pops_colony_info = a;
                qsort(c->pop + a->scientists, a->workers - a->scientists, 4, Sort_Pops_F_IR);
                a->worth = F_IR_Worthiness(a, c->pop + a->scientists);
                list[n++] = a;
            }
        }
        Do_Player_Colony_Post_Production(i_ai);
        for (;;) {
            if (p_ai->fb0 >= 0 && p_ai->food >= 0)
                break;
            if (n <= 0 || stuck)
                break;
            if (p_ai->food > 0) {
                best = 0;
                for (k = n; k-- > 1;)
                    if (list[best]->worth < list[k]->worth)
                        best = k;
            } else {
                best = -1;
                gave_food = 1;
                for (m = n; m > 0;) {
                    m--;
                    a = list[m];
                    ci = a->colony;
                    c = &colony[ci];
                    if (c->food * 2 < c->eaten[0] + c->eaten[1] + c->eaten[2] + c->eaten[3]
                        && (best == -1 || list[best]->worth < a->worth))
                        best = m;
                }
            }
            if (best == -1) {
                stuck = 1;
                continue;
            }
            a = list[best];
            Make_First_Unassigned_Into_Farmer(a);
            Colony_Calculation(a->colony);
            if (a->scientists < a->workers && a->farmers < colony[a->colony].fe0)
                continue;
            n--;
            memmove(&list[best], &list[best + 1], (n - best) * sizeof(list[0]));
        }
    }
    if (gave_food && Random(10) <= settings[0xd4])
        p_ai->freighters += 5;
}

static void Industry_Sanity_Check(void)
{
    struct s_our_colony *a;
    struct s_colony *c;
    int i;

    for (a = &our_unblockaded[n_our_unblockaded]; a > our_unblockaded;) {
        a--;
        c = &colony[a->colony];
        if ((c->queue[0] == -2 && p_ai->f59d == 0) || Event_Check_Colony_Researching(a->colony)) {
            i = a->last - 1;
            while (a->first <= i && c->pop[i].job == 1) {
                c->pop[i].job = 2;
                i--;
            }
            Colony_Calculation(a->colony);
        }
    }
}

void Colony_AI_Given_Tax(void)
{
    struct s_our_colony *a;

    for (a = &our_blockaded[n_our_blockaded]; a > our_blockaded;) {
        a--;
        Do_Blockaded_Colony(a);
    }
    for (a = &our_unblockaded[n_our_unblockaded]; a > our_unblockaded;) {
        a--;
        Do_Unblockaded_Colony(a);
    }
    Assign_Additional_Research_Industry();
    Assign_Empire_Building(i_ai);
    for (a = &our_colonies[n_our_colonies]; a > our_colonies;) {
        a--;
        Assign_Colony_Building(&colony[a->colony]);
    }
    Industry_Sanity_Check();
    if (n_our_unblockaded > 0)
        Assign_Additional_Unblockaded_Farmers();
    else
        Do_Player_Colony_Post_Production(i_ai);
}

void Colony_AI(short player_num)
{
    struct s_our_colony cols[250];

    i_ai = player_num;
    p_ai = &player[player_num];
    our_colonies = cols;
    Collect_AI_Colonies();
    if (settings[0xd4] >= 1 && Player_War_Level(i_ai) < 3)
        Clear_Build_Queues_If_New_Tech(p_ai->app[0x323 - 0x117]);
    Keep_Ship_Designs_Up_To_Date();
    Freighter_Cheat(i_ai);
    Do_Ship_Upgrade_Cheats();
    Empire_Buy_Outright(i_ai);
    Colony_AI_Given_Tax();
    Mox_Update();
    our_colonies = 0;
}

void All_Colony_AI(void)
{
    int i;
    struct s_colony *c;

    for (i = NUM_PLAYERS; i > 0;) {
        i--;
        if (player[i].f28 != 100) {
            Mox_Update();
            Colony_AI(i);
        }
    }
    Mox_Update();
    for (c = &colony[NUM_COLONIES]; c > colony;) {
        c--;
        if (c->queue[0] == -37)
            c->queue[0] = -2;
    }
}
