/* MAINTAIN.C - maintenance (Master of Orion II 1.31, D:\MOX\OTHERS\MAINTAIN.C). Draft reconstructed from
   ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <string.h>

#pragma pack(1)
struct s_buildings {                    /* 19 bytes */
    char f00[6];
    short tech;                         /* +0x06 (ours) */
    int f08;                            /* +0x08 */
    short cost;                         /* +0x0c (ours) */
    char f0e[0x13 - 0x0e];
};
struct s_technology_applications {      /* 13 bytes */
    char f00[9];
    unsigned char f09;                  /* +0x09 (ours) */
    char f0a[0x0d - 0x0a];
};
struct s_ship {                         /* 129 bytes */
    char f00[0x10];
    unsigned char f10;                  /* +0x10 */
    unsigned char f11;                  /* +0x11 */
    char f12[0x5e - 0x12];
    short value;                        /* +0x5e (ours) */
    char f60[0x63 - 0x60];
    signed char owner;                  /* +0x63 */
    unsigned char status;               /* +0x64 */
    short location;                     /* +0x65 */
    short x;                            /* +0x67 */
    short y;                            /* +0x69 */
    char f6b[0x74 - 0x6b];
    short officer;                      /* +0x74 */
    char f76[0x7f - 0x76];
    unsigned char f7f;                  /* +0x7f */
    char f80;
};
struct s_star {                         /* 113 bytes */
    char f00[0x38];
    unsigned char explored;             /* +0x38 */
    char f39[0x71 - 0x39];
};
struct s_player {                       /* 3753 bytes */
    char f00[0x24];
    char f24;                           /* +0x24 */
    char f25[0x28 - 0x25];
    unsigned char f28;                  /* +0x28 */
    char f29[0x32 - 0x29];
    long bc;                            /* +0x32 */
    char f36[4];
    short f3a;                          /* +0x3a */
    short f3c;                          /* +0x3c */
    char f3e[0xb2 - 0x3e];
    short fb2;                          /* +0xb2 */
    char fb4[0x584 - 0xb4];
    char contact[8];                    /* +0x584 */
    char f58c[0x59d - 0x58c];
    char f59d;                          /* +0x59d */
    char f59e[0x89f - 0x59e];
    signed char flags[0xea9 - 0x89f];   /* +0x89f */
};
struct s_leader {                       /* 59 bytes */
    char f00[0x3a];
    signed char owner;                  /* +0x3a (ours) */
};
struct s_msg {                          /* 18 bytes */
    char type;                          /* +0x00 */
    char f01;
    char a;                             /* +0x02 */
    char b;                             /* +0x03 */
    short c;                            /* +0x04 */
    short d;                            /* +0x06 */
    char f08[0x12 - 8];
};
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01;
    short planet;                       /* +0x02 */
    char f04[0x115 - 4];
    short queue[7];                     /* +0x115 */
    char f123[0x136 - 0x123];
    unsigned char bld[49];              /* +0x136 */
    char f167[2];
};
#pragma pack()

extern struct s_buildings buildings[];
extern struct s_technology_applications technology_applications[];
extern struct s_ship *ship;
extern struct s_star *star;
extern short NUM_SHIPS;
extern short NUM_COLONIES;
extern short NUM_PLAYERS;
extern struct s_player *player;
extern struct s_colony *colony;
extern unsigned char settings[];
void Remove_Building(short colony_num, short building);
void Do_Player_Colony_Calculations(short player_num);
void Colony_Calculation(short colony_num);
int Random(int n);
static int Building_Worth(struct s_colony *c, short b);
void Do_Player_Colony_Post_Production(short player_num);
short Get_Their_Spy_Number(short player_num, short other);
void Set_Their_Spy_Number(short player_num, short other, short number);
extern struct s_leader *leaders;
short Officer_Maintenance(short player_num, short officer);
void Move_Officer_To_Pool(short officer);
void Update_Ship_Icons_In_Between_Turns(void);
void Deassign_Officer(short officer);
void Add_Msg(struct s_msg msg, short player_num);

struct s_ship_worth {
    short worth;
    short f2;
};
static int *ship_worths;

short XY_To_Star_Id(short x, short y);
void Kill_Ship(short ship_num);
unsigned short Ship_Strength_Vs_Ships(short a, short b);

static void Kill_Research_Buildings(struct s_player *p)
{
    static const unsigned char research_buildings[4] = { 6, 30, 19, 35 };
    int i;
    struct s_colony *c;
    int b;
    int player_num;
    char killed;

    player_num = p - player;
    killed = 0;
    for (c = &colony[NUM_COLONIES]; c > colony;) {
        c--;
        if (c->owner == player_num) {
            for (i = 4; i > 0;) {
                b = research_buildings[i - 1];
                i--;
                if (c->bld[b] != 0) {
                    int refund;

                    refund = buildings[b].f08 / 2;
                    Remove_Building(c - colony, b);
                    p->bc += refund;
                    killed = 1;
                    if (p->f28 != 100)
                        p->bc += settings[0xd4];
                }
                if (b == c->queue[0])
                    c->queue[0] = -2;
            }
        }
    }
    if (killed)
        Do_Player_Colony_Calculations(player_num);
}

static int Building_Worth(struct s_colony *c, short b)
{
    int w;

    w = buildings[b].f08;
    switch (b) {
    case 21:
        w *= 6;
        break;
    case 25:
        w *= 4;
        break;
    case 2:
    case 22:
        switch (player[c->owner].flags[0] / 2) {
        case 0:
        case 1:
            if (b == 22) {
                if (c->bld[2] == 0)
                    w *= 8;
            } else if (c->bld[22] == 0)
                w *= 8;
            break;
        }
        break;
    case 7:
        w *= 8;
        break;
    case 15:
        w *= 8;
        break;
    case 20:
    case 31:
        if (player[c->owner].flags[0] / 2 != 3)
            w *= 7;
        break;
    case 12:
        w *= 7;
        break;
    }
    return w;
}

static char Phase1_Building(short b)
{
    if (buildings[b].cost <= 0)
        return 0;
    if (technology_applications[buildings[b].tech].f09 == 3 || technology_applications[buildings[b].tech].f09 == 1)
        return 0;
    if (b == 9)
        return 0;
    return 1;
}

static char Phase2_Building(short b)
{
    return buildings[b].cost > 0;
}

static char Phase3_Building(short b)
{
    return b != 9;
}

static void Kill_Buildings(struct s_player *p, char (*can_kill)(short b))
{
    int difficulty;
    int cost;
    char done;
    int min;
    short player_num;

    done = 0;
    player_num = p - player;
    while (p->fb2 + p->bc < 0 && !done) {
        struct s_colony *c;
        int n;
        struct s_colony *best;
        int bb;

        min = 0x7fff;
        best = 0;
        bb = 0;
        n = 0;
        for (c = &colony[NUM_COLONIES]; c > colony;) {
            c--;
            if (c->owner == player_num) {
                int i;

                for (i = 49; i > 0;) {
                    i--;
                    if (c->bld[i] != 0 && can_kill(i)) {
                        int w;

                        w = Building_Worth(c, i);
                        if (w < min) {
                            n = 1;
                            min = w;
                            best = c;
                            bb = i;
                        } else if (w == min) {
                            n++;
                            if (Random(n) == 1) {
                                best = c;
                                bb = i;
                            }
                        }
                    }
                }
            }
        }
        if (best == 0)
            done = 1;
        else {
            struct s_msg msg;
            int refund = 0;

            cost = buildings[bb].f08;
            refund = cost / 2;
            Remove_Building(best - colony, bb);
            p->bc += refund;
            if (p->f28 != 100) {
                difficulty = settings[0xd4];
                p->bc += difficulty;
            }
            Colony_Calculation(best - colony);
            memset(&msg, 0, sizeof(msg));
            msg.type = 0;
            msg.a = best->planet;
            msg.c = bb;
            msg.d = refund;
            msg.b = 0;
            Add_Msg(msg, player_num);
        }
    }
}

static void Kill_Spy(struct s_player *p)
{
    int pn;
    int deficit;
    int net;

    deficit = net = p->fb2 + p->bc;
    if (deficit < 0) {
        int player_num;
        int j;
        player_num = pn = p - player;
        deficit = -deficit;
        for (j = 0; NUM_PLAYERS > j && deficit != 0; j++) {
            if (player[j].f24 == 0) {
                int n;

                n = Get_Their_Spy_Number(player_num, j);
                if (n != 0) {
                    if (deficit >= n) {
                        Set_Their_Spy_Number(player_num, j, 0);
                        deficit -= n;
                    } else {
                        short remaining;

                        remaining = n - deficit;
                        Set_Their_Spy_Number(player_num, j, remaining);
                        deficit = 0;
                    }
                }
            }
        }
        Do_Player_Colony_Post_Production(player_num);
    }
}

static char Ship_Is_At_Colony(struct s_ship *s)
{
    char at;

    at = 0;
    switch (s->status) {
    case 0:
    case 4:
        if ((star[s->location].explored >> s->owner) & 1)
            at = 1;
        break;
    case 2:
        if ((star[XY_To_Star_Id(s->x, s->y)].explored >> s->owner) & 1)
            at = 1;
        break;
    }
    return at;
}

int Ship_Scrap_Value(struct s_ship *s)
{
    if (Ship_Is_At_Colony(s))
        return s->value / 4;
    return 0;
}

static void Kill_Ships(struct s_player *p, char at_colony, char any_mission, short type)
{
    short player_num;
    short worth;
    char done;
    int scrap;
    short w;

    done = 0;
    player_num = p - player;
    while (p->fb2 + p->bc < 0 && !done) {
        struct s_ship *best;
        struct s_ship *s;
        struct s_msg msg;
        int officer;

        worth = 0x7fff;
        best = 0;
        for (s = &ship[NUM_SHIPS]; s > ship; ) {
            s--;
            if (s->owner == player_num && s->f11 == type && (signed char)s->status < 3
                && (!at_colony || Ship_Is_At_Colony(s))
                && (!any_mission || s->f7f == 0 || s->f7f == 3 || s->f7f == 7)) {
                w = ship_worths[s - ship];
                if (w < worth) {
                    worth = w;
                    best = s;
                }
            }
        }
        if (best == 0) {
            done = 1;
            continue;
        }
        scrap = Ship_Is_At_Colony(best) ? best->value / 4 : 0;
        p->bc += scrap;
        if (p->f28 != 100)
            p->bc += settings[0xd4];
        Do_Player_Colony_Post_Production(player_num);
        memset(&msg, 0, sizeof(msg));
        msg.type = 6;
        *(short *)&msg.a = best->location;
        msg.c = scrap;
        msg.d = best - ship;
        Add_Msg(msg, player_num);
        best->status = 7;
        officer = best->officer;
        if (officer != -1) {
            Move_Officer_To_Pool(best->officer);
            best->officer = -1;
        }
        Update_Ship_Icons_In_Between_Turns();
    }
}

void Make_Scrap_Ships_Dead(void)
{
    struct s_ship *p;

    for (p = &ship[NUM_SHIPS]; p > ship; ) {
        p--;
        if (p->status == 7 || p->status == 8)
            Kill_Ship(p - ship);
    }
}

static void Kill_Leaders(struct s_player *p)
{
    struct s_msg msg;
    int player_num;
    int i;
    char done;

    done = 0;
    player_num = p - player;
    while (p->fb2 + p->bc < 0 && !done) {
        done = 1;
        i = 67;
        while (i > 0) {
            i--;
            if (leaders[i].owner == player_num && Officer_Maintenance(player_num, i) > 0) {
                Deassign_Officer(i);
                Do_Player_Colony_Calculations(p - player);
                memset(&msg, 0, sizeof(msg));
                msg.type = 0x16;
                msg.a = i;
                done = 0;
                Add_Msg(msg, player_num);
                break;
            }
        }
    }
}
void Player_Maintenance(struct s_player *p)
{
    int i;
    int k;
    int worths[500];
    int sn;
    int player_num;
    struct s_ship *p_ship;
    char enemy[8];
    int n;

    if (p->f59d)
        Kill_Research_Buildings(p);
    if (p->fb2 + p->bc >= 0)
        return;
    memset(worths, 0, sizeof(worths));
    n = 0;
    ship_worths = worths;
    memset(enemy, 0, sizeof(enemy));
    for (k = NUM_PLAYERS; k > 0;) {
        k--;
        if (k != p - player && p->contact[k]) {
            n++;
            enemy[k] = 1;
        }
    }
    if (n == 0) {
        for (k = NUM_PLAYERS; k > 0;) {
            k--;
            player_num = p - player;
            if (k != player_num && player[k].f24 == 0 && player[k].f28 == 100) {
                n++;
                enemy[k] = 1;
            }
        }
        if (n == 0) {
            for (k = NUM_PLAYERS; k > 0;) {
                k--;
                if (k != p - player && player[k].f24 == 0) {
                    n++;
                    enemy[k] = 1;
                }
            }
        }
    }
    if (n != 0) {
        for (sn = NUM_SHIPS; sn > 0;) {
            sn--;
            if (p - player == ship[sn].owner && (signed char)ship[sn].status < 5 && ship[sn].f11 == 0) {
                for (i = NUM_PLAYERS; i > 0;) {
                    i--;
                    if (enemy[i])
                        ship_worths[sn] += Ship_Strength_Vs_Ships(sn, i);
                }
                p_ship = &ship[sn];
                ship_worths[sn] /= n * (1 + p_ship->f10);
            }
        }
    }
    if (p->f3a * 4 / 3 < p->f3c) {
        Kill_Ships(p, 1, 1, 4);
        Kill_Ships(p, 1, 0, 4);
        Kill_Ships(p, 1, 1, 2);
        Kill_Ships(p, 1, 1, 0);
        Kill_Ships(p, 0, 1, 4);
        Kill_Ships(p, 0, 0, 4);
        Kill_Ships(p, 0, 1, 2);
        Kill_Ships(p, 0, 1, 0);
    }
    Kill_Buildings(p, Phase1_Building);
    Kill_Ships(p, 1, 1, 4);
    Kill_Ships(p, 1, 0, 4);
    Kill_Ships(p, 0, 1, 4);
    Kill_Ships(p, 0, 0, 4);
    Kill_Ships(p, 1, 1, 2);
    Kill_Ships(p, 1, 1, 0);
    Kill_Ships(p, 0, 1, 2);
    Kill_Ships(p, 0, 1, 0);
    Kill_Buildings(p, Phase2_Building);
    Kill_Ships(p, 1, 0, 2);
    Kill_Ships(p, 0, 0, 2);
    Kill_Ships(p, 1, 1, 1);
    Kill_Ships(p, 0, 1, 1);
    Kill_Ships(p, 1, 0, 1);
    Kill_Ships(p, 0, 0, 1);
    Kill_Spy(p);
    Kill_Ships(p, 1, 0, 0);
    Kill_Ships(p, 0, 0, 0);
    Kill_Leaders(p);
    Kill_Buildings(p, Phase3_Building);
    ship_worths = 0;
}

