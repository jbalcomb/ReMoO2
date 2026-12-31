/* SETTLER.C - freighters and colonist transport (Master of Orion II 1.31, D:\MOX\OTHERS\SETTLER.C). Draft
   reconstructed from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#pragma pack(1)
struct s_pop {                          /* 4 bytes: bit field (ours) */
    unsigned race : 4;
    unsigned f4 : 3;
    unsigned job : 2;                   /* bits 7-8 */
    unsigned f9 : 1;
    unsigned f10 : 1;
    unsigned f11 : 21;
};
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01;
    short planet;                       /* +0x02 */
    char f04[2];
    unsigned char f06;                  /* +0x06 */
    char f07[3];
    unsigned char n_pops;               /* +0x0a */
    char f0b;
    struct s_pop pops[(0xe0 - 0x0c) / 4];   /* +0x0c */
    unsigned char fe0;                  /* +0xe0 */
    char fe1[0x169 - 0xe1];
};
struct s_settler {                      /* 4 bytes: bit field (ours) */
    unsigned f0 : 8;
    unsigned planet : 8;                /* bits 8-15 */
    unsigned race : 4;                  /* bits 16-19 */
    unsigned eta : 4;                   /* bits 20-23 */
    unsigned job : 2;                   /* bits 24-25 */
    unsigned f26 : 6;
};
struct s_star {                         /* 113 bytes */
    char f00[0x2a];
    unsigned char blockaded;            /* +0x2a (bit per player) */
    char f2b[0x71 - 0x2b];
};
struct s_msg {                          /* 18 bytes */
    char type;                          /* +0x00 */
    char f01;
    unsigned char planet;               /* +0x02 */
    char kind;                          /* +0x03 */
    unsigned char arrived;              /* +0x04 */
    unsigned char lost;                 /* +0x05 */
    unsigned char blockaded;            /* +0x06 */
    char f07[0x12 - 7];
};
struct s_planet {                       /* 17 bytes */
    short colony;                       /* +0x00 */
    unsigned char star;                 /* +0x02 */
    char f03[0x11 - 3];
};
struct s_player {                       /* 3753 bytes */
    char f000[0x36];
    short freighters;                   /* +0x36 */
    char f038[0x40 - 0x38];
    short n_settlers;                   /* +0x40 */
    struct s_settler settlers[(0x5a0 - 0x42) / 4];  /* +0x42 */
    char f59e[0x5a0 - 0x42 - (0x5a0 - 0x42) / 4 * 4];
    unsigned char ftl_speed;            /* +0x5a0 */
    char f5a1[0xea9 - 0x5a1];
};
#pragma pack()

unsigned Parsecs_Between_Stars(short star1, short star2);
short Colony_Race_Pop_Limit(struct s_colony *c, short race);
extern struct s_player *player;
extern struct s_colony *colony;
extern struct s_planet *planet;
extern struct s_star *star;
short Event_Check_Space_Anomaly(short colony_id);
short Event_Check_Plague(short n);
void *memset(void *p, int c, unsigned n);
extern short NUM_PLAYERS;
void *memmove(void *d, const void *s, unsigned n);
short Event_Check_Space_Anomaly_At_Star(int star_id);
void Add_Msg(struct s_msg msg, short player_num);
static char Add_Settler_To_Colony(struct s_settler s, struct s_colony *c);

static int Settler_ETA(struct s_player *p, short from, short to)
{
    int d;
    int speed;
    int eta;

    d = Parsecs_Between_Stars(from, to);
    if (d == 0)
        return d;
    speed = p->ftl_speed;
    if (speed < 2)
        speed = 2;
    eta = (d + speed - 1) / speed;
    return (eta > 15) ? 15 : eta;
}

static char Room_For_Another(struct s_colony *c, int race, char settlers)
{
    struct s_player *p;
    int lim;
    int n;
    int i;
    struct s_pop *pop;

    p = &player[c->owner];
    n = 0;
    lim = Colony_Race_Pop_Limit(c, race);
    for (pop = &c->pops[c->n_pops]; c->pops < pop;) {
        pop--;
        if (Colony_Race_Pop_Limit(c, pop->race) <= lim)
            n++;
    }
    if (settlers) {
        for (i = p->n_settlers; i > 0;) {
            i--;
            if (planet[p->settlers[i].planet].colony == c - colony && Colony_Race_Pop_Limit(c, p->settlers[i].race) <= lim)
                n++;
        }
    }
    return n < lim;
}

void Pop_Tries_To_Settle(struct s_colony *from, short pop, struct s_colony *to, char *result)
{
    struct s_player *p;
    int to_pl;
    short to_star;
    struct s_pop *pops;
    short from_star;
    int from_pl;

    p = &player[from->owner];
    from_pl = from->planet;
    from_star = planet[from_pl].star;
    to_pl = to->planet;
    to_star = planet[to_pl].star;
    memset(result, 0, 15);
    if (from->owner != to->owner) {
        result[1] = 1;
        return;
    }
    if ((star[from_star].blockaded >> from->owner) & 1) {
        result[2] = 1;
        return;
    }
    if (Event_Check_Space_Anomaly(from - colony)) {
        result[3] = 1;
        return;
    }
    if (Event_Check_Plague(from - colony)) {
        result[8] = 1;
        return;
    }
    if (to->f06) {
        result[4] = 1;
        return;
    }
    if (from->n_pops == 1) {
        result[5] = 1;
        return;
    }
    if (from->pops[pop].f10) {
        result[14] = 1;
        return;
    }
    if (from == to) {
        result[0] = 1;
        return;
    }
    if (from_star != to_star && p->freighters < (p->n_settlers + 1) * 5) {
        result[6] = 1;
        return;
    }
    if (from_star != to_star && p->n_settlers == 25) {
        result[7] = 1;
        return;
    }
    pops = from->pops;
    if (!Room_For_Another(to, pops[pop].race, 1))
        result[9] = 1;
    if ((star[to_star].blockaded >> to->owner) & 1)
        result[11] = 1;
    if (Event_Check_Space_Anomaly(to - colony))
        result[12] = 1;
    result[13] = Settler_ETA(p, from_star, to_star);
    result[0] = 1;
}

static char Add_Settler_To_Colony(struct s_settler s, struct s_colony *c)
{
    char full;
    int n;
    struct s_pop *pp, *found;

    full = 0;
    if (!Room_For_Another(c, s.race, 0)) {
        full = 1;
    } else if (s.job == 0) {
        n = 0;
        found = 0;
        for (pp = &c->pops[c->n_pops]; pp > c->pops;) {
            pp--;
            if (pp->job == 0) {
                n++;
                if (found == 0 && pp->race < 8)
                    found = pp;
            }
        }
        if (c->fe0 <= n) {
            if (s.race < 8)
                s.job = 2;
            else if (found != 0)
                found->job = 2;
        }
    }
    if (!full) {
        pp = &c->pops[c->n_pops];
        pp->race = s.race;
        pp->f4 = s.race;
        pp->job = s.job;
        pp->f9 = 1;
        pp->f10 = 0;
        c->n_pops++;
    }
    return full == 0;
}

void Settle_Pop(struct s_colony *from, short pop, struct s_colony *to)
{
    struct s_player *p;
    short from_star, to_star;
    struct s_settler s;
    struct s_pop *pp;

    if (from == to)
        return;
    p = &player[from->owner];
    from_star = planet[from->planet].star;
    to_star = planet[to->planet].star;
    pp = &from->pops[pop];
    s.race = pp->race;
    s.job = pp->job;
    if (to_star == from_star) {
        Add_Settler_To_Colony(s, to);
    } else {
        s.eta = Settler_ETA(p, from_star, to_star);
        s.f0 = from - colony;
        s.planet = to->planet;
        p->settlers[p->n_settlers] = s;
        p->n_settlers++;
    }
    from->n_pops--;
    *pp = from->pops[from->n_pops];
}

void Move_Settlers(void)
{
    int j;
    unsigned char arrived[360];
    int i;
    unsigned char lost[360];
    struct s_colony *c;
    struct s_msg msg;
    struct s_planet *p_planet;
    int pl;
    char any;
    struct s_player *p;
    int star_id;

    for (p = &player[NUM_PLAYERS]; player < p;) {
        i = 0;
        p--;
        memset(arrived, 0, 360);
        memset(lost, 0, 360);
        any = 0;
        while (i < p->n_settlers) {
            p->settlers[i].eta--;
            p->settlers[i].f0 = 0xfa;
            if (p->settlers[i].eta == 0) {
                pl = p->settlers[i].planet;
                arrived[pl]++;
                star_id = planet[pl].star;
                any = 1;
                if (!((star[star_id].blockaded >> (p - player)) & 1) && !Event_Check_Space_Anomaly_At_Star(star_id)
                    && planet[pl].colony != -1) {
                    c = &colony[planet[pl].colony];
                    if (c->f06 == 0 && colony[planet[pl].colony].owner == p - player && !Add_Settler_To_Colony(p->settlers[i], c))
                        lost[pl]++;
                }
                p->n_settlers--;
                memmove(&p->settlers[i], &p->settlers[i + 1], (p->n_settlers - i) * 4);
            } else {
                i++;
            }
        }
        if (any) {
            for (j = 360; j > 0;) {
                j--;
                if (arrived[j]) {
                    memset(&msg, 0, sizeof(msg));
                    msg.planet = j;
                    msg.arrived = arrived[j];
                    msg.lost = lost[j];
                    msg.type = 0;
                    msg.kind = 5;
                    p_planet = &planet[j];
                    msg.blockaded = (star[p_planet->star].blockaded >> (p - player)) & 1;
                    Add_Msg(msg, p - player);
                }
            }
        }
    }
}

int N_Freighters_Player_Can_Scrap(short player_num)
{
    return player[player_num].freighters - player[player_num].n_settlers * 5;
}
