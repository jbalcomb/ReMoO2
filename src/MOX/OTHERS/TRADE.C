/* TRADE.C - trade and research agreements between players: their goals and their growth each turn (Master of
   Orion II 1.31, D:\MOX\OTHERS\TRADE.C). Reconstructed from ORION2.EXE; function names are Simtex's (debug info),
   record fields, parameter and local names ours. */

#define MIN(a, b) ((a) < (b) ? (a) : (b))

struct s_player {                       /* ours */
    char f000[0x5a2];
    short trade_pops;                   /* +0x5a2 */
    short trade[8];                     /* +0x5a4: per partner, grows toward trade_goal */
    short trade_goal[8];                /* +0x5b4 */
    short research_pops;                /* +0x5c4 */
    short research[8];                  /* +0x5c6 */
    short research_goal[8];             /* +0x5d6 */
    char f5e6[0x62f - 0x5e6];
    char trade_agreement[8];            /* +0x62f */
    char research_agreement[8];         /* +0x637 */
    char f63f[0x89f - 0x63f];
    unsigned char government;           /* +0x89f */
    char f8a0[0x8b7 - 0x8a0];
    char f8b7;                          /* +0x8b7: +50% trade - ours, meaning unknown */
    char f8b8[0xea9 - 0x8b8];
};

struct s_colony {                       /* ours */
    signed char owner;
    char f01[0x0a - 1];
    unsigned char n_pops;               /* +0x0a */
    char f0b;
    unsigned int pops[0x30];            /* +0x0c: bits 0-3 the job, 7-8 flags */
    char f0cc[0x169 - 0xcc];
};

struct s_leader {                       /* ours: 59-byte leader records */
    char f00[0x28];
    unsigned char skills;               /* +0x28 */
    char f29[0x39 - 0x29];
    unsigned char status;               /* +0x39 */
    signed char owner;                  /* +0x3a */
};

extern struct s_player *player;
extern struct s_colony *colony;
extern struct s_leader *leaders;
extern short NUM_PLAYERS;
extern short NUM_COLONIES;

short Event_Check_Pirate_Activity(short player_num);
short Owned_Officer_Level(int officer);
void Update_Player_Stats(struct s_player *p);
int Random(int n);
static short Trade_Agreement_Goal(struct s_player *p, short other);
static short Research_Agreement_Goal(struct s_player *p, short other);
static void Process_Trade_Agreement(struct s_player *p, short other);
static void Process_Research_Agreement(struct s_player *p, short other);
static void Compute_N_Trade_And_Research_Pops(void);

static void Compute_N_Trade_And_Research_Pops(void)
{
    struct s_player *p;
    struct s_colony *c;
    unsigned int *d;
    short n_trade;
    short n_research;
    unsigned int job;

    for (p = player + NUM_PLAYERS; p > player; )
    {
        p--;
        p->trade_pops = 0;
        p->research_pops = 0;
    }
    for (c = colony + NUM_COLONIES; c > colony; )
    {
        c--;
        if (c->owner == -1)
            continue;
        n_trade = 0;
        n_research = 0;
        for (d = &c->pops[c->n_pops]; d > c->pops; )
        {
            d--;
            job = *d & 0xf;
            if (job < 8)
            {
                n_trade++;
                n_research++;
            }
            else if ((*d & 0x180) == 0x100 && job == 8)
                n_research++;
        }
        player[c->owner].trade_pops += n_trade;
        player[c->owner].research_pops += n_research;
    }
}

short Base_Trade_Agreement_Goal(struct s_player *p, short other)
{
    int a;
    int b;
    int goal;

    a = p->trade_pops;
    b = player[other].trade_pops;
    goal = MIN(a, b) / 2;
    if (Event_Check_Pirate_Activity(p - player) || Event_Check_Pirate_Activity(other))
        goal /= 2;
    return goal;
}

static short Trade_Agreement_Goal(struct s_player *p, short other)
{
    int base;
    int percent;
    struct s_leader *l;
    short best;
    int bonus;
    unsigned char st;

    base = Base_Trade_Agreement_Goal(p, other);
    percent = 100;
    switch (p->government)
    {
        case 4:
            percent = 150;
            break;
        case 5:
            percent = 175;
            break;
    }
    if (p->f8b7 != 0)
        percent += 50;
    best = 0;
    for (l = leaders + 67; l > leaders; )
    {
        l--;
        if (l->owner == p - player && (st = l->status) < 3)
        {
            bonus = 0;
            if (l->skills & 8)
                bonus = (Owned_Officer_Level(l - leaders) + 1) * 15;
            else if (l->skills & 4)
                bonus = (Owned_Officer_Level(l - leaders) + 1) * 10;
            if (best < bonus)
                best = bonus;
        }
    }
    percent += best;
    base = base * percent / 100;
    return base;
}

short Base_Research_Agreement_Goal(struct s_player *p, short other)
{
    short a;
    short b;
    short m;

    a = p->research_pops;
    b = player[other].research_pops;
    m = MIN(a, b);
    m /= 2;
    return m;
}

static short Research_Agreement_Goal(struct s_player *p, short other)
{
    short a;
    short b;
    short m;
    short goal;

    a = p->research_pops;
    b = player[other].research_pops;
    m = MIN(a, b);
    m /= 2;
    goal = m;
    switch (p->government)
    {
        case 0:
            goal = m / 2;
            break;
        case 1:
            goal = m * 3 / 4;
            break;
        case 4:
            goal = m * 3 / 2;
            break;
        case 5:
            goal = m * 7 / 4;
            break;
    }
    return goal;
}

static void Process_Trade_Agreement(struct s_player *p, short other)
{
    short goal;
    short current;
    short value;
    short rem;
    int extra;

    goal = Trade_Agreement_Goal(p, other);
    current = p->trade[other];
    if (current < goal)
    {
        rem = goal % 5;
        if (rem != 0)
            extra = Random(5) <= rem;
        else
            extra = 0;
        value = current + goal / 5 + extra;
        if (goal < value)
            value = goal;
    }
    else
        value = goal;
    p->trade_goal[other] = goal;
    p->trade[other] = value;
}

static void Process_Research_Agreement(struct s_player *p, short other)
{
    short goal;
    short current;
    short value;
    short rem;
    int extra;

    goal = Research_Agreement_Goal(p, other);
    current = p->research[other];
    if (current < goal)
    {
        rem = goal % 5;
        if (rem != 0)
            extra = Random(5) <= rem;
        else
            extra = 0;
        value = current + goal / 5 + extra;
        if (goal < value)
            value = goal;
    }
    else
        value = goal;
    p->research_goal[other] = goal;
    p->research[other] = value;
}

void Process_Trade_And_Research_Agreements(void)
{
    struct s_player *p;
    short j;

    for (p = player + NUM_PLAYERS; p > player; )
    {
        p--;
        for (j = NUM_PLAYERS; j > 0; )
        {
            j--;
            if (p->trade_agreement[j] != 0)
                Process_Trade_Agreement(p, j);
            if (p->research_agreement[j] != 0)
                Process_Research_Agreement(p, j);
        }
    }
    Compute_N_Trade_And_Research_Pops();
}

void Start_Trade_Agreement(struct s_player *p, short other)
{
    short base;
    short me;
    struct s_player *q;

    base = Base_Trade_Agreement_Goal(p, other);
    me = p - player;
    q = &player[other];
    p->trade_agreement[other] = 1;
    p->trade[other] = -base;
    p->trade_goal[other] = Trade_Agreement_Goal(p, other);
    q->trade_agreement[me] = 1;
    q->trade[me] = -base;
    q->trade_goal[me] = Trade_Agreement_Goal(q, me);
    Update_Player_Stats(p);
    Update_Player_Stats(q);
}

void Start_Research_Agreement(struct s_player *p, short other)
{
    short a;
    short b;
    short base;
    short me;
    struct s_player *q;

    a = p->research_pops;
    b = player[other].research_pops;
    base = MIN(a, b);
    base /= 2;
    me = p - player;
    q = &player[other];
    p->research_agreement[other] = 1;
    p->research[other] = -base;
    p->research_goal[other] = Research_Agreement_Goal(p, other);
    q->research_agreement[me] = 1;
    q->research[me] = -base;
    q->research_goal[me] = Research_Agreement_Goal(q, me);
    Update_Player_Stats(p);
    Update_Player_Stats(q);
}
