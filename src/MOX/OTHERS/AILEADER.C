/* AILEADER.C - AI hiring and posting of leaders (Master of Orion II 1.31, D:\MOX\OTHERS\AILEADER.C). Draft
   reconstructed from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <string.h>

#pragma pack(1)
struct s_player {                       /* 3753 bytes */
    char f00[0x28];
    unsigned char f28;                  /* +0x28: 100 = eliminated (ours) */
    char f29[0x32 - 0x29];
    int bc;                             /* +0x32 */
    char f36[0x59d - 0x36];
    char f59d;                          /* +0x59d */
    char f59e[0x5a1 - 0x59e];
    signed char leader_offer;           /* +0x5a1 (ours) */
    char f5a2[0x89f - 0x5a2];
    signed char f89f;                   /* +0x89f */
    char f8a0[0x8b2 - 0x8a0];
    char f8b2;                          /* +0x8b2 */
    char f8b3[0xea9 - 0x8b3];
};
struct s_leaders {                      /* 59 bytes */
    char f00[0x23];
    char type;                          /* +0x23: 0 = fleet officer (ours) */
    char f24[2];
    unsigned abilities;                 /* +0x26 (ours) */
    unsigned skills;                    /* +0x2a (ours) */
    char f2e[0x35 - 0x2e];
    short location;                     /* +0x35 */
    char f37[2];
    unsigned char status;               /* +0x39 */
    signed char owner;                  /* +0x3a */
};
struct s_ship {                         /* 129 bytes */
    char f00[0x10];
    unsigned char design;               /* +0x10 */
    char type;                          /* +0x11 */
    unsigned char shield;               /* +0x12 */
    char f13[2];
    unsigned char computer;             /* +0x15 */
    unsigned char armor;                /* +0x16 */
    char f17[0x63 - 0x17];
    signed char owner;                  /* +0x63 */
    signed char status;                 /* +0x64 */
    char f65[0x72 - 0x65];
    short f72;                          /* +0x72 */
    short officer;                      /* +0x74 */
    char f76[0x81 - 0x76];
};
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01;
    short planet;                       /* +0x02 */
    char f04[2];
    char f06;                           /* +0x06 */
    char f07;
    short f08;                          /* +0x08 */
    unsigned char n_pops;               /* +0x0a */
    char f0b[0xdd - 0x0b];
    char fdd;                           /* +0xdd */
    char fde[0xe7 - 0xde];
    short fe7;                          /* +0xe7 */
    short fe9;                          /* +0xe9 */
    short feb;                          /* +0xeb */
    char fed[0x169 - 0xed];
};
struct s_planet {                       /* 17 bytes */
    short colony;
    unsigned char star;                 /* +0x02 */
    char f03[0x11 - 3];
};
struct s_star {                         /* 113 bytes */
    char f00[0x28];
    signed char f28;                    /* +0x28: 80 + player for a marooned hero (ours) */
    char f29[0x42 - 0x29];
    signed char officer[8];             /* +0x42 */
    char f4a[0x71 - 0x4a];
};
struct s_ai_colony_info {               /* 7 bytes */
    char f0;
    unsigned char f1;                   /* +1 */
    char f2[2];
    char f4;                            /* +4 */
    char f5[2];
};
struct s_ai_star_info {                 /* 49 bytes */
    struct {
        char f0[2];
        unsigned char f2;               /* +2 */
        unsigned char f3;               /* +3 */
        char f4[2];
    } p[8];
    char f30;
};
#pragma pack()

extern struct s_player *player;
extern struct s_leaders *leaders;
extern struct s_ship *ship;
extern struct s_colony *colony;
extern struct s_planet *planet;
extern struct s_star *star;
extern struct s_ai_colony_info *ai_colony_info;
extern struct s_ai_star_info *ai_star_info;
extern short NUM_SHIPS;
extern short NUM_COLONIES;
extern short NUM_PLAYERS;
extern short NUM_STARS;
void Ai_Assign_Leader_To_Ship(struct s_player *p, struct s_leaders *l, struct s_ship *sh);
void Ai_Assign_Leader_To_Star(struct s_player *p, struct s_leaders *l, struct s_star *st);
short Ships_In_Same_Place(short a, short b);
short Calculate_Officer_Cost(short player_num, short officer);
void Set_Officer_To_Player(short officer, short player_num, char hired);
char Marooned_Hero_At_Star_Can_Join(short star_id, short *who, short player_num);
static void Assign_Fleet_Officer(int player_num, int leader);
static void Reassign_Fleet_Officer(int player_num, int leader);
static void Assign_Star_Officer(int player_num, int leader);
static void Assign_Unassigned_Leaders(int player_num);

static void Assign_Fleet_Officer(int player_num, int leader)
{
    struct s_ship *s;
    struct s_ship *best;

    best = 0;
    for (s = &ship[NUM_SHIPS]; s > ship;) {
        s--;
        if (s->owner == player_num && s->status <= 2 && s->type == 0 && s->officer == -1) {
            if (best == 0 || (best->design <= s->design && best->shield <= s->shield && best->armor <= s->armor
                              && best->computer <= s->computer && best->f72 < s->f72))
                best = s;
        }
    }
    if (best != 0)
        Ai_Assign_Leader_To_Ship(&player[player_num], &leaders[leader], best);
}

static void Reassign_Fleet_Officer(int player_num, int leader)
{
    struct s_ship *cur;
    struct s_ship *best = 0;
    struct s_ship *s;
    int at;

    at = leaders[leader].location;
    cur = &ship[at];
    best = cur;
    for (s = &ship[NUM_SHIPS]; s > ship;) {
        s--;
        if (s->owner == player_num && s->status <= 2 && s->type == 0 && s->officer == -1
            && Ships_In_Same_Place(s - ship, at)) {
            if (best->design <= s->design && best->shield <= s->shield && best->armor <= s->armor
                && best->computer <= s->computer && best->f72 < s->f72)
                best = s;
        }
    }
    if (best != cur)
        Ai_Assign_Leader_To_Ship(&player[player_num], &leaders[leader], best);
}

static void Assign_Star_Officer(int player_num, int leader)
{
    int need;
    int value[72];
    unsigned skills;
    struct s_colony *c;
    int st;
    int d;
    int i;
    int best;

    skills = leaders[leader].skills;
    memset(value, 0, sizeof(value));
    for (c = &colony[NUM_COLONIES]; c > colony;) {
        c--;
        if (c->owner == player_num && c->f06 == 0) {
            st = planet[c->planet].star;
            if (star[st].officer[player_num] == -1) {
                if ((skills & 1 || skills & 2) && ai_colony_info[c - colony].f4)
                    value[st] += c->f08;
                if ((skills & 4 || skills & 8) && c->fdd)
                    value[st] += c->fe7;
                if (skills & 0x10 || skills & 0x20)
                    value[st] += c->n_pops;
                if (skills & 0x100 || skills & 0x200)
                    value[st] += c->fe9;
                if (skills & 0x1000 || skills & 0x2000)
                    value[st] += c->feb;
                if ((skills & 0x4000 || skills & 0x8000) && player[player_num].f89f / 2 != 3)
                    value[st] += c->n_pops;
                if (skills & 0x400 || skills & 0x800) {
                    d = need = ai_colony_info[c - colony].f1 - c->n_pops;
                    if (d > 0)
                        value[st] += d;
                }
                if (skills & 0x10000 || skills & 0x20000)
                    value[st] += ai_star_info[st].p[player_num].f2 + ai_star_info[st].p[player_num].f3;
            }
        }
    }
    best = NUM_STARS - 1;
    i = NUM_STARS - 2;
    do {
        if (value[best] < value[i])
            best = i;
        i -= 1;
    } while (i >= 0);
    if (value[best] != 0)
        Ai_Assign_Leader_To_Star(&player[player_num], &leaders[leader], &star[best]);
}

static void Assign_Unassigned_Leaders(int player_num)
{
    int i;

    for (i = 67; i > 0;) {
        i--;
        if (leaders[i].owner == player_num) {
            switch (leaders[i].status) {
            case 0:
                if (leaders[i].type == 0)
                    Assign_Fleet_Officer(player_num, i);
                else
                    Assign_Star_Officer(player_num, i);
                break;
            case 1:
                if (leaders[i].type == 0)
                    Reassign_Fleet_Officer(player_num, i);
                break;
            }
        }
    }
}

void Do_AI_Leaders(void)
{
    int o;
    int l;
    char hired;
    struct s_leaders *lp;
    char want;
    int cost;
    struct s_star *s;
    short who;

    for (o = NUM_PLAYERS; o > 0;) {
        o--;
        if (player[o].f28 == 100)
            continue;
        l = player[o].leader_offer;
        if (l != -1) {
            want = 0;
            hired = 0;
            lp = &leaders[l];
            if (lp->abilities & 0x200 || lp->abilities & 0x100
                || (lp->abilities & 0x2000 && !player[o].f59d)
                || (lp->abilities & 0x1000 && !player[o].f59d)
                || lp->abilities & 0x8000 || lp->abilities & 0x4000
                || lp->abilities & 0x20000 || lp->abilities & 0x10000
                || lp->abilities & 2 || lp->abilities & 1 || lp->abilities & 0x80 || lp->abilities & 0x40
                || lp->abilities & 0x800 || lp->abilities & 0x400
                || (lp->abilities & 0x80000 && !player[o].f8b2)
                || (lp->abilities & 0x40000 && !player[o].f8b2)
                || (lp->type == 0 && (lp->skills & 0x8000 || lp->skills & 0x4000 || lp->skills & 0x80
                                      || lp->skills & 0x40)))
                want = 1;
            if (want) {
                cost = Calculate_Officer_Cost(o, l);
                if (cost + 50 < player[o].bc) {
                    hired = 1;
                    player[o].bc -= cost;
                }
            }
            Set_Officer_To_Player(l, o, hired);
        }
        player[o].leader_offer = -1;
    }
    for (s = &star[NUM_STARS]; s > star;) {
        s--;
        if (s->f28 >= 80 && s->f28 < 90) {
            o = s->f28 - 80;
            if (player[o].f28 != 100) {
                Marooned_Hero_At_Star_Can_Join(s - star, &who, o);
            }
        }
    }
    for (o = NUM_PLAYERS; o > 0;) {
        o--;
        if (player[o].f28 != 100)
            Assign_Unassigned_Leaders(o);
    }
}
