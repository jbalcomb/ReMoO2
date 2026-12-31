/* COLONIZE.C - colony ship landing (Master of Orion II 1.31, D:\MOX\OTHERS\COLONIZE.C). Draft reconstructed from
   ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <string.h>

#pragma pack(1)
struct s_pop {                          /* 4 bytes */
    unsigned race : 4;
    unsigned f4 : 3;
    unsigned job : 2;
    unsigned moved : 1;
    unsigned f10 : 22;
};
struct s_star {                         /* 113 bytes */
    char f00[0x28];
    unsigned char special;              /* +0x28 (ours) */
    char f29[0x37 - 0x29];
    signed char owner;                  /* +0x37 (ours) */
    char f38[0x4a - 0x38];
    short planets[5];                   /* +0x4a */
    char f54[0x71 - 0x54];
};
struct s_planet {                       /* 17 bytes */
    short colony;                       /* +0x00 */
    unsigned char star;                 /* +0x02 */
    char f03;
    unsigned char f4;                   /* +0x04 */
    char f05[3];
    unsigned char f8;                   /* +0x08 */
    char f09[2];
    unsigned char fb;                   /* +0x0b */
    char f0c[3];
    unsigned char ff;                   /* +0x0f */
    char f10;
};
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    signed char f01;                    /* +0x01 */
    short planet;                       /* +0x02 */
    char f04[2];
    char f6;                            /* +0x06 */
    char f07[3];
    unsigned char n_pop;                /* +0x0a (ours) */
    char f0b;
    struct s_pop pop[(0xe2 - 0x0c) / 4];    /* +0x0c */
    char fe0[2];
    unsigned char fe2;                  /* +0xe2 */
    char fe3[0x115 - 0xe3];
    short queue[7];                     /* +0x115 */
    short f123;                         /* +0x123 */
    char f125[0x141 - 0x125];
    char f141;                          /* +0x141 */
    char f142[0x14c - 0x142];
    char f14c;                          /* +0x14c */
    char f14d[0x169 - 0x14d];
};
struct s_buildings {                    /* 19 bytes */
    char f00[8];
    int cost;                           /* +0x08 */
    char f0c[7];
};
struct s_ship {                         /* 129 bytes */
    char f00[0x11];
    unsigned char type;                 /* +0x11 */
    char f12[0x63 - 0x12];
    signed char owner;                  /* +0x63 */
    char f64;
    short f65;                          /* +0x65 */
    char f67[0x7f - 0x67];
    unsigned char f7f;                  /* +0x7f */
    char f80;
};
struct s_player {                       /* 3753 bytes */
    char f00[0x28];
    unsigned char f28;                  /* +0x28 */
    char f29[0x32 - 0x29];
    long bc;                            /* +0x32 (ours) */
    char f36[0x627 - 0x36];
    unsigned char treaty[8];            /* +0x627 */
    char f62f[0x8b0 - 0x62f];
    char f8b0;                          /* +0x8b0 */
    char f8b1;                          /* +0x8b1 */
    char f8b2[0xea9 - 0x8b2];
};
struct s_msg_cz {                       /* 18 bytes */
    unsigned char type;                 /* +0x00 */
    char f1;
    unsigned char f2;                   /* +0x02 */
    unsigned char f3;                   /* +0x03 */
    short f4;                           /* +0x04 */
    short f6;                           /* +0x06 */
    char f8[0x12 - 8];
};
#pragma pack()
void Add_Msg(struct s_msg_cz msg, short player_num);

extern struct s_planet *planet;
extern struct s_colony *colony;
extern struct s_player *player;
extern short NUM_PLAYERS;
extern short NUM_STARS;
extern short NUM_COLONIES;
extern struct s_star *star;
extern long stardate;
extern struct s_ship *ship;
extern short NUM_SHIPS;
extern struct s_buildings buildings[];

static void Make_New_Colony_Or_Outpost(short planet_id, short player_num, short outpost);
void AI_Colonize(short player_num);
static void Find_Colonize_Players(void);
void Init_Colony(int colony_id, int planet_id, int owner);
void Colony_Calculation(short colony_id);
void Compute_Star_Colony_Stuff(struct s_star *s);
struct s_colony *Player_Colony_Base_At_Star(short player_num, short star_id);
struct s_ship *Player_Ship_Type_At_Star(short player_num, short type, short location, char any);
unsigned short Uncolonized_Planet_Worth_To_Player(struct s_planet *pl, struct s_player *pp);
void Remove_Building(short colony_id, short building);
void Kill_Ship(short ship_num);
void Update_Ship_Icons_In_Between_Turns(void);
void Make_New_Colony(short planet_id, short player_num);

static void Make_New_Colony_Or_Outpost(short planet_id, short player_num, short outpost)
{
    struct s_planet *p;
    struct s_colony *c;
    struct s_pop *pop;
    char existing;

    p = &planet[planet_id];
    existing = 0;
    if (outpost == 0 && p->colony != -1) {
        c = &colony[p->colony];
        existing = 1;
    } else {
        for (c = colony; c->f01 != player_num; c++)
            ;
    }
    if (&colony[NUM_COLONIES] <= c)
        NUM_COLONIES = c - colony + 1;
    Init_Colony(c - colony, planet_id, player_num);
    c->f01 = -1;
    if (outpost == 0) {
        c->n_pop = 1;
        pop = c->pop;
        if (p->fb > 0 && !player[player_num].f8b1 && !player[player_num].f8b0)
            pop->job = 0;
        else
            pop->job = 1;
        pop->race = player_num;
        pop->f4 = player_num;
        pop->moved = 1;
        if (p->ff == 6) {
            for (pop = &c->pop[1]; pop < &c->pop[4]; pop++) {
                pop->race = 9;
                pop->job = 0;
                pop->f4 = player_num;
                pop->moved = 1;
            }
            c->n_pop = 4;
            p->ff = 0;
            star[p->star].special = 0;
        }
        if (existing)
            c->f14c = 1;
        Colony_Calculation(c - colony);
        c->f123 = -39;
    } else {
        c->f6 = 1;
        c->n_pop = 0;
        c->fe2 = p->f8;
    }
    c->queue[0] = -1;
    Compute_Star_Colony_Stuff(&star[p->star]);
}

void Make_New_Colony(short planet_id, short player_num)
{
    Make_New_Colony_Or_Outpost(planet_id, player_num, 0);
}

void Make_New_Outpost(short planet_id, short player_num)
{
    Make_New_Colony_Or_Outpost(planet_id, player_num, 1);
}

int Star_N_Uncolonized_Planets(struct s_star *s)
{
    short i, p;
    int n;

    n = 0;
    for (i = 5; i > 0;) {
        i--;
        p = s->planets[i];
        if (p != -1 && planet[p].colony == -1)
            n++;
    }
    return n;
}

short Star_N_Colonizable_Planets_For_Player(struct s_star *s, short player_num)
{
    int n;
    short i, p, c;
    struct s_planet *pp;

    n = 0;
    for (i = 5; i > 0;) {
        i--;
        p = s->planets[i];
        if (p != -1) {
            pp = &planet[p];
            if (pp->f4 == 3) {
                c = pp->colony;
                if (c == -1 || (colony[c].f6 && colony[c].owner == player_num))
                    n++;
            }
        }
    }
    return n;
}

short Star_N_Outpostable_Planets_For_Player(struct s_star *s, short player_num)
{
    short i, p, c;
    int n;

    n = 0;
    for (i = 5; i > 0;) {
        i--;
        p = s->planets[i];
        if (p != -1) {
            c = planet[p].colony;
            if (c == -1)
                n++;
        }
    }
    return n;
}

static void Find_Colonize_Players(void)
{
    unsigned char outpost_mask[72];
    int refund;
    struct s_star *st;
    char flag = 0;
    unsigned char t;
    unsigned char colony_mask[72];
    int o;
    struct s_ship *s;
    struct s_colony *c;
    struct s_msg_cz msg;

    memset(outpost_mask, 0, sizeof(outpost_mask));
    memset(colony_mask, 0, sizeof(colony_mask));
    for (st = &star[NUM_STARS]; st > star;) {
        st--;
        st->owner = 8;
    }
    for (s = &ship[NUM_SHIPS]; s > ship;) {
        s--;
        if (s->f64 == 0 && (s->type == 1 || s->type == 4) && s->f65 < 72) {
            st = &star[s->f65];
            if (st->owner == 8) {
                st->owner = s->owner;
                if (s->type == 4)
                    outpost_mask[st - star] |= 1 << s->owner;
                else
                    colony_mask[st - star] |= 1 << s->owner;
            } else if (st->owner != s->owner)
                st->owner = -1;
        }
    }
    for (c = &colony[NUM_COLONIES]; c > colony;) {
        c--;
        if (c->owner != -1 && c->f141 > 0) {
            st = &star[planet[c->planet].star];
            if (st->owner == 8) {
                st->owner = c->owner;
                colony_mask[st - star] |= 1 << c->owner;
            } else if (st->owner != c->owner)
                st->owner = -1;
        }
    }
    for (st = &star[NUM_STARS]; st > star;) {
        st--;
        if (st->owner != 8) {
            if (((colony_mask[st - star] >> st->owner) & 1) && Star_N_Colonizable_Planets_For_Player(st, st->owner) > 0)
                continue;
            if (((outpost_mask[st - star] >> st->owner) & 1) && Star_N_Outpostable_Planets_For_Player(st, st->owner) > 0)
                continue;
        }
        st->owner = -1;
    }
    for (s = &ship[NUM_SHIPS]; s > ship;) {
        s--;
        if (s->f64 == 0 && s->type == 0 && s->f65 < 72) {
            st = &star[s->f65];
            o = st->owner;
            if ((unsigned)o < 8 && st->owner != s->owner) {
                if (s->owner >= 8)
                    st->owner = -1;
                else {
                    t = player[o].treaty[s->owner];
                    if (t >= 4 && t <= 6)
                        st->owner = -1;
                }
            }
        }
    }
    for (c = &colony[NUM_COLONIES]; c > colony;) {
        c--;
        if (c->owner != -1 && c->f141 > 0) {
            flag = star[planet[colony[c - colony].planet].star].owner != c->owner;
            if (!flag && !Star_N_Colonizable_Planets_For_Player(&star[planet[c->planet].star], c->owner))
                flag = 1;
            if (flag) {
                refund = buildings[11].cost / 2;
                msg.f2 = c->planet;
                c->f141 = 0;
                player[c->owner].bc += refund;
                msg.type = 0;
                msg.f3 = 0;
                msg.f4 = 11;
                msg.f6 = refund;
                Add_Msg(msg, c->owner);
            }
        }
    }
}

void Allocate_New_Colony_Slots(void)
{
    short got[8];
    short wanted[8];
    unsigned char free_slot[252];
    struct s_star *st;
    short i, n, p, misses;
    int owner;

    Find_Colonize_Players();
    memset(wanted, 0, sizeof(wanted));
    n = 0;
    for (st = &star[NUM_STARS]; st > star;) {
        st--;
        owner = st->owner;
        if (owner != -1)
            wanted[owner] += Star_N_Uncolonized_Planets(st);
    }
    for (i = 0; i < 250; i++) {
        colony[i].f01 = -1;
        if (i >= NUM_COLONIES || colony[i].planet == -1)
            free_slot[n++] = i;
    }
    memset(got, 0, sizeof(got));
    p = stardate % NUM_PLAYERS;
    n = 0;
    misses = 0;
    while (misses < NUM_PLAYERS) {
        if (got[p] < wanted[p]) {
            colony[free_slot[n++]].f01 = p;
            misses = 0;
            got[p]++;
        } else
            misses++;
        p++;
        if (p == NUM_PLAYERS)
            p = 0;
    }
}

void AI_Colonize(short player_num)
{
    short best;
    short i;
    struct s_star *st;
    char done;
    unsigned long v;
    unsigned long best_v;
    struct s_colony *base;
    struct s_ship *cship;
    short pid;
    struct s_ship *sh;
    short colony_id;

    for (st = &star[NUM_STARS]; st > star;) {
        st--;
        done = 0;
        do {
            if (st->owner != player_num) {
                done = 1;
                continue;
            }
            base = Player_Colony_Base_At_Star(player_num, st - star);
            cship = Player_Ship_Type_At_Star(player_num, 1, st - star, 1);
            if (base == 0 && cship == 0) {
                done = 1;
                continue;
            }
            best = -1;
            best_v = 0;
            for (i = 5; i > 0;) {
                i--;
                pid = st->planets[i];
                if (pid != -1) {
                    colony_id = planet[pid].colony;
                    if (colony_id == -1) {
                        v = Uncolonized_Planet_Worth_To_Player(&planet[pid], &player[player_num]);
                        if (v > best_v) {
                            best_v = v;
                            best = pid;
                        }
                    }
                }
            }
            if (best == -1) {
                done = 1;
                while (base) {
                    player[player_num].bc += buildings[11].cost / 2;
                    base->f141 = 0;
                    base = Player_Colony_Base_At_Star(player_num, st - star);
                }
            } else {
                Make_New_Colony(best, player_num);
                if (base)
                    Remove_Building(base - colony, 11);
                else {
                    for (sh = &ship[NUM_SHIPS]; sh > ship;) {
                        sh--;
                        if (sh->f7f == 4 && sh->owner == player_num && sh->f65 == st - star)
                            sh->f7f = 0;
                    }
                    Kill_Ship(cship - ship);
                    Update_Ship_Icons_In_Between_Turns();
                }
            }
        } while (!done);
    }
}

void All_AI_Colonize(void)
{
    short i;

    for (i = NUM_PLAYERS; i > 0;) {
        i--;
        if (player[i].f28 != 100)
            AI_Colonize(i);
    }
}
