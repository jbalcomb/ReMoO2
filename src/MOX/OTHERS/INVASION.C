/* INVASION.C - ground invasion (Master of Orion II 1.31, D:\MOX\OTHERS\INVASION.C). Draft reconstructed from
   ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <string.h>

#pragma pack(1)
struct s_pop {                          /* 4 bytes */
    unsigned race : 4;                  /* player number; 8, 9 = natives / androids */
    unsigned f4 : 3;                    /* bits 4-6: original owner (ours) */
    unsigned job : 2;                   /* bits 7-8 */
    unsigned b9 : 1;
    unsigned militia_off : 1;           /* bit 10 (ours) */
    unsigned rest : 21;
};
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01;
    short planet;                       /* +0x02 */
    char officer_side;                  /* +0x04 (ours) */
    char f05;
    char f06;                           /* +0x06 */
    char f07[3];
    unsigned char n_pop;                /* +0x0a */
    char f0b;
    struct s_pop pop[42];               /* +0x0c */
    char f0b4[0xdc - 0xb4];
    unsigned char age;                  /* +0xdc (ours) */
    char f0dd[0x123 - 0xdd];
    short f123;                         /* +0x123 */
    short f125;                         /* +0x125 */
    char f127[2];
    char f129;                          /* +0x129 */
    char f12a[4];
    char f12e;                          /* +0x12e */
    char f12f;                          /* +0x12f */
    short troops;                       /* +0x130 (ours) */
    short tanks;                        /* +0x132 (ours) */
    char f134;                          /* +0x134 */
    char f135;                          /* +0x135 */
    unsigned char building[0x169 - 0x136];  /* +0x136 */
};
struct s_planet {                       /* 17 bytes */
    short colony;
    unsigned char star;                 /* +0x02 */
    char f03[2];
    unsigned char size;                 /* +0x05 */
    char f06[0x11 - 6];
};
struct s_leaders {                      /* 59 bytes */
    char f00[0x26];
    unsigned char general;              /* +0x26 (low byte of the skill bits) */
    char f27[0x37 - 0x27];
    char f37;                           /* +0x37 */
    char f38[0x3b - 0x38];
};
struct s_player {                       /* 3753 bytes */
    char f00[0x24];
    char f24;                           /* +0x24 */
    char f25[3];
    unsigned char f28;                  /* +0x28: 100 = ? (ours) */
    short home_planet;                  /* +0x29 (ours) */
    char f2b[0x32 - 0x2b];
    int bc;                             /* +0x32 (ours) */
    char f36[0x117 - 0x36];
    unsigned char tech_app[0xcc];       /* +0x117: 3 = known */
    char f1e3[0x202 - 0x1e3];
    short f202;                         /* +0x202 */
    char f204[0x6ff - 0x204];
    short pop_lost[8];                  /* +0x6ff (ours) */
    char f70f[0x89f - 0x70f];
    signed char f89f;                   /* +0x89f */
    char f8a0[0x8a7 - 0x8a0];
    unsigned char f8a7;                 /* +0x8a7 */
    char f8a8;
    char f8a9;                          /* +0x8a9 */
    char f8aa;                          /* +0x8aa */
    char f8ab;
    char f8ac;                          /* +0x8ac */
    char f8ad[0x8b8 - 0x8ad];
    char f8b8;                          /* +0x8b8 */
    char f8b9[0x8bd - 0x8b9];
    char famous;                        /* +0x8bd */
    char f8be[0xea9 - 0x8be];
};
struct s_ground_bonus {                 /* 19 bytes at +0x24 of the combat info */
    unsigned char f00;
    unsigned char tank_str;
    unsigned char tank_hp;
    unsigned char troop_str;
    unsigned char troop_hp;
    char f05;
    unsigned char f06;
    char f07;
    unsigned char f08;
    char f09;
    unsigned char f0a;
    signed char f0b;
    unsigned char hp;
    signed char f0d;
    unsigned char f0e;
    signed char f0f;
    short officer_bonus;                /* +0x10 */
    char officer_side;                  /* +0x12 */
};
struct s_ground_info {                  /* 55 bytes */
    short owner;                        /* +0x00 */
    short str[4];                       /* +0x02 per unit */
    short tanks;                        /* +0x0a */
    short troops;                       /* +0x0c */
    short militia;                      /* +0x0e */
    short rebels;                       /* +0x10 (ours) */
    unsigned char hp[4];                /* +0x12 */
    unsigned char unit;                 /* +0x16 */
    char f17;                           /* +0x17 */
    unsigned char hit;                  /* +0x18 */
    unsigned char killed;               /* +0x19 */
    short colony_id;                    /* +0x1a */
    int f1c;                            /* +0x1c */
    short f20;                          /* +0x20 */
    short f22;                          /* +0x22 */
    struct s_ground_bonus bonus;        /* +0x24 */
};
struct s_armor {                        /* 15 bytes */
    char f00[6];
    unsigned char f06;                  /* +0x06 */
    char f07[2];
    unsigned char f09;                  /* +0x09 */
    char f0a[0x0f - 0x0a];
};
struct s_equip {                        /* 3-byte records of the _CODE tables */
    unsigned char a;
    char f01;
    unsigned char c;
};
struct s_buildings {                    /* 19 bytes */
    char f00[6];
    short app;                          /* +0x06 */
    int cost;                           /* +0x08 */
    char f0c[7];
};
struct s_msg {                          /* 18 bytes */
    unsigned char type;                 /* +0x00 */
    unsigned char prio;                 /* +0x01 (ours) */
    unsigned char f2;                   /* +0x02 */
    unsigned char f3;                   /* +0x03 */
    unsigned char f4;                   /* +0x04 */
    unsigned char f5;                   /* +0x05 */
    unsigned char f6;                   /* +0x06 */
    char f7[0x12 - 7];
};
struct s_settings {
    char f00[0xd4];
    unsigned char difficulty;           /* +0xd4 (ours) */
};
struct s_star {                         /* 113 bytes */
    char f00[0x71];
};
struct s_ship {                         /* 129 bytes */
    char f00[0x11];
    unsigned char type;                 /* +0x11 */
    char f12[0x63 - 0x12];
    signed char owner;                  /* +0x63 */
    char f64[0x74 - 0x64];
    short officer;                      /* +0x74 (ours) */
    char f76[0x81 - 0x76];
};
struct s_invasion_report {
    struct s_ground_info atk;           /* +0x00 */
    struct s_ground_info def;           /* +0x37 */
    int seed;                           /* +0x6e */
    short techs[4];                     /* +0x72: tech apps captured */
    char f7a[0x21a - 0x7a];
    short f21a;                         /* +0x21a: number of techs */
    short planet;                       /* +0x21c */
};
#pragma pack()

extern struct s_colony *colony;
extern struct s_armor armor[];
extern struct s_equip __based(__segname("_CODE")) rifles[];
extern struct s_equip __based(__segname("_CODE")) personal_shields[];
extern struct s_settings settings;
extern struct s_buildings buildings[];
void Handle_Leader_At_Lost_Colony(struct s_colony *c);
void Do_Colony_Owner_Change_Star_Colony_Stuff(struct s_colony *c);
void Colony_Environmental_Stuff(struct s_colony *c);
void Remove_Building(short colony_id, short building);
void Clear_Colony_Queue(short colony_num);
void Add_Msg(struct s_msg msg, short player_num);
short Get_Weighted_Choice_Char(unsigned char *weights, short count);
extern short NUM_PLAYERS;
char Player_May_Get_Tech_App(struct s_player *p, int app);
void Player_Gets_Tech_App(struct s_player *p, short app);
short Get_Weighted_Choice_Short(short *weights, short n);
int Player_Best_Armor(struct s_player *p);
int Player_Best_Rifle(struct s_player *p);
int Player_Best_Personal_Shield(struct s_player *p);
extern struct s_planet *planet;
extern struct s_leaders *leaders;
extern struct s_player *player;
extern struct s_star *star;
extern short NUM_COLONIES;
extern struct s_ship *ship;
extern unsigned char planet_max_population[];

int Colony_Officer(struct s_colony *c);
short Owned_Officer_Level(int officer);
int Random(int n);
short Colony_Race_Pop_Limit(struct s_colony *c, short race);
short Colony_Food2_Per_Farmer(struct s_colony *c, short player_num, short a);
void Shuffle(char *array, short size, short count);
unsigned long Get_Random_Seed(void);
void Update_Ship_Icons_In_Between_Turns(void);
void Change_Colony_Ownership(struct s_colony *c, int new_owner, struct s_invasion_report *rep);
void Ground_Combat_Round(struct s_ground_info *a, struct s_ground_info *b);
void Compute_Star_Colony_Stuff(struct s_star *s);
static void Check_Rebellion(struct s_colony *c);
void Kill_Ship(short ship_num);
void Update_Player_Stats(struct s_player *p);
void Compute_Player_Ground_Combat_Bonuses(int player_num, struct s_ground_bonus *b, char flag);
static void Compute_Ground_Combat_Info(struct s_ground_info *info, struct s_ground_bonus *b, struct s_ground_bonus *other);
short Colony_Infantry_Limit(struct s_colony *c);

void Compute_Player_Ground_Combat_Bonuses(int player_num, struct s_ground_bonus *b, char flag)
{
    struct s_player *p;
    int n;

    memset(b, 0, sizeof(struct s_ground_bonus));
    if (player_num < 8) {
        p = &player[player_num];
        if (p->tech_app[9] == 3)
            b->f00 = 10;
        if (p->tech_app[0x18] == 3) {
            b->tank_str = 10;
            b->tank_hp = 1;
        }
        if (p->tech_app[0x90] == 3) {
            b->troop_str = 10;
            b->troop_hp = 1;
        }
        n = Player_Best_Armor(p);
        b->f05 = armor[n].f06;
        b->f06 = armor[n].f09;
        n = Player_Best_Rifle(p);
        b->f09 = rifles[n].a;
        b->f0a = rifles[n].c;
        n = Player_Best_Personal_Shield(p);
        b->f07 = personal_shields[n].a;
        b->f08 = personal_shields[n].c;
        b->f0b = p->f8a7;
        if (p->f8aa)
            b->hp = 1;
        else if (p->f8a9)
            b->f0d = -10;
        if (p->f8ac && flag)
            b->f0e = 10;
        b->f0f = (p->f28 == 100) ? 0 : settings.difficulty - 2;
    } else {
        b->f00 = 10;
        b->tank_str = 10;
        b->tank_hp = 1;
        b->troop_str = 10;
        b->troop_hp = 1;
        b->f05 = armor[6].f06;
        b->f06 = armor[6].f09;
        b->f09 = rifles[5].a;
        b->f0a = rifles[5].c;
        b->f07 = personal_shields[1].a;
        b->f08 = personal_shields[1].c;
        b->f0f = settings.difficulty * 2 - 4;
    }
}

static void Compute_Colony_Officer_Bonus(struct s_colony *c, struct s_ground_bonus *b)
{
    int officer;

    officer = Colony_Officer(c);
    if (officer != -1) {
        if (leaders[officer].general & 8)
            b->officer_bonus = (Owned_Officer_Level(officer) + 1) * 3;
        else if (leaders[officer].general & 4)
            b->officer_bonus = (Owned_Officer_Level(officer) + 1) * 2;
        if (b->officer_bonus > 0)
            b->officer_side = c->officer_side;
    }
}

static void Compute_Attacker_Officer_Bonus(short *ships, short n, struct s_ground_bonus *b)
{
    struct s_ship *s;
    int officer;
    struct s_leaders *lp;
    short bonus;

    for (; n > 0;) {
        n--;
        s = &ship[ships[n]];
        if (s->officer >= 0) {
            officer = s->officer;
            lp = &leaders[officer];
            if (lp->f37 == 0) {
                bonus = 0;
                if (leaders[officer].general & 8)
                    bonus = (Owned_Officer_Level(officer) * 15 + 16) / 2;
                else if (leaders[officer].general & 4)
                    bonus = (Owned_Officer_Level(officer) + 1) * 5;
                if (b->officer_bonus < bonus) {
                    b->officer_bonus = bonus;
                    b->officer_side = s->officer;
                }
            }
        }
    }
}

static void Find_Troops(struct s_ground_info *g)
{
    while ((&g->tanks)[g->unit] == 0 && g->unit < 4)
        g->unit++;
    g->f17 = 0;
}

static void Compute_Ground_Combat_Info(struct s_ground_info *info, struct s_ground_bonus *b, struct s_ground_bonus *other)
{
    short own, common, i;

    own = b->f00 + b->f06 + b->f08 + b->f0a;
    common = b->f0b + b->f0d + b->f0e + b->f0f + b->officer_bonus;
    i = 4;
    while (i > 0) {
        i--;
        if (i == 3) {
            if (other != 0)
                info->str[i] = other->f00 + other->f06 + other->f08 + other->f0a;
            else
                info->str[i] = 0;
        } else {
            info->str[i] = own;
        }
        info->str[i] += common;
        info->hp[i] = b->hp + 1;
        switch (i) {
        case 0:
            info->str[i] += 10;
            info->hp[i]++;
            info->str[i] += b->tank_str;
            info->hp[i] += b->tank_hp;
            break;
        case 1:
            info->str[i] += b->troop_str;
            info->hp[i] += b->troop_hp;
            break;
        case 3:
            info->str[i] -= 20;
            break;
        case 2:
            info->str[i] -= 10;
            break;
        }
    }
    info->unit = 0;
    info->hit = 0xff;
    info->killed = 0xff;
    Find_Troops(info);
}

void Ground_Combat_Round(struct s_ground_info *a, struct s_ground_info *b)
{
    short ar, br;

    ar = a->str[a->unit] + Random(100);
    br = b->str[b->unit] + Random(100);
    a->hit = 0xff;
    a->killed = 0xff;
    if (ar <= br) {
        a->f17++;
        if (a->f17 == a->hp[a->unit]) {
            a->killed = a->unit;
            (&a->tanks)[a->killed]--;
            a->f17 = 0;
            if ((&a->tanks)[a->unit] == 0) {
                while ((&a->tanks)[a->unit] == 0 && a->unit < 4)
                    a->unit++;
                a->f17 = 0;
            }
        } else {
            a->hit = a->unit;
        }
    }
    b->hit = 0xff;
    b->killed = 0xff;
    if (ar >= br) {
        b->f17++;
        if (b->f17 == b->hp[b->unit]) {
            b->killed = b->unit;
            (&b->tanks)[b->killed]--;
            b->f17 = 0;
            if ((&b->tanks)[b->unit] == 0) {
                while ((&b->tanks)[b->unit] == 0 && b->unit < 4)
                    b->unit++;
                b->f17 = 0;
            }
        } else {
            b->hit = b->unit;
        }
    }
}

void Resolve_Ground_Combat(struct s_ground_info *a, struct s_ground_info *b)
{
    while (a->unit < 4 && b->unit < 4)
        Ground_Combat_Round(a, b);
}

static int Colony_N_Militia(struct s_colony *c)
{
    struct s_pop *p;
    int n;

    n = 0;
    for (p = &c->pop[c->n_pop]; c->pop < p;) {
        p--;
        if (p->race < 8 && !(((unsigned char *)p)[1] & 4))
            n++;
    }
    return n / 5;
}

static void Get_Rebellion_Info(short attacker, short rebels, struct s_colony *c,
                        struct s_ground_info *atk, struct s_ground_info *def)
{
    memset(atk, 0, sizeof(struct s_ground_info));
    atk->owner = attacker;
    atk->f22 = c->owner;
    atk->colony_id = c - colony;
    atk->f1c = 0;
    atk->rebels = rebels;
    atk->f20 = 0;
    memset(def, 0, sizeof(struct s_ground_info));
    def->owner = c->owner;
    def->f22 = atk->owner;
    def->colony_id = c - colony;
    def->f1c = 0;
    def->f20 = 0;
    def->tanks = c->tanks;
    def->troops = c->troops;
    def->militia = Colony_N_Militia(c);
    Compute_Player_Ground_Combat_Bonuses(atk->owner, &atk->bonus, 0);
    atk->bonus.officer_bonus = 0;
    Compute_Player_Ground_Combat_Bonuses(atk->f22, &def->bonus, 1);
    Compute_Colony_Officer_Bonus(c, &def->bonus);
    Compute_Ground_Combat_Info(atk, &atk->bonus, &def->bonus);
    Compute_Ground_Combat_Info(def, &def->bonus, &atk->bonus);
}

void Get_Boarding_Info(short a_player, short a_troops, short a_officer, short d_player,
                       short d_troops, short d_officer, struct s_ground_info *atk,
                       struct s_ground_info *def)
{
    memset(atk, 0, sizeof(struct s_ground_info));
    atk->colony_id = -1;
    atk->f1c = 0;
    atk->f20 = 0;
    atk->owner = a_player;
    atk->troops = a_troops;
    atk->f22 = d_player;
    memset(def, 0, sizeof(struct s_ground_info));
    def->colony_id = -1;
    def->f1c = 0;
    def->f20 = 0;
    def->owner = d_player;
    def->f22 = a_player;
    def->troops = d_troops;
    Compute_Player_Ground_Combat_Bonuses(atk->owner, &atk->bonus, 0);
    atk->bonus.officer_bonus = a_officer;
    Compute_Player_Ground_Combat_Bonuses(atk->f22, &def->bonus, 0);
    def->bonus.officer_bonus = d_officer;
    Compute_Ground_Combat_Info(atk, &atk->bonus, &def->bonus);
    Compute_Ground_Combat_Info(def, &def->bonus, &atk->bonus);
}

void Get_Invasion_Info(short *ships, short n, struct s_colony *c,
                       struct s_ground_info *atk, struct s_ground_info *def)
{
    short i;

    memset(atk, 0, sizeof(struct s_ground_info));
    atk->owner = ship[ships[0]].owner;
    atk->f22 = c->owner;
    atk->colony_id = c - colony;
    atk->f1c = (int)ships;
    atk->f20 = n;
    for (i = n; i > 0;) {
        i--;
        if (ship[ships[i]].type == 2)
            atk->troops += 4;
    }
    memset(def, 0, sizeof(struct s_ground_info));
    def->owner = c->owner;
    def->f22 = atk->owner;
    def->colony_id = c - colony;
    def->f1c = (int)ships;
    def->f20 = n;
    def->tanks = c->tanks;
    def->troops = c->troops;
    def->militia = Colony_N_Militia(c);
    Compute_Player_Ground_Combat_Bonuses(atk->owner, &atk->bonus, 0);
    Compute_Attacker_Officer_Bonus(ships, n, &atk->bonus);
    Compute_Player_Ground_Combat_Bonuses(atk->f22, &def->bonus, 1);
    Compute_Colony_Officer_Bonus(c, &def->bonus);
    Compute_Ground_Combat_Info(atk, &atk->bonus, &def->bonus);
    Compute_Ground_Combat_Info(def, &def->bonus, &atk->bonus);
}

void Enforce_Population_Limits_At_Colony(struct s_colony *c)
{
    char used[42];
    short limit[10];
    short count[10];
    struct s_pop *pop, *p;
    struct s_pop *own, *native, *android, *other, *same;
    int i, n, r;
    char done;

    pop = c->pop;
    memset(used, 0, sizeof(used));
    memset(count, 0, sizeof(count));
    memset(limit, -1, sizeof(limit));
    for (p = &pop[c->n_pop]; pop < p;) {
        p--;
        count[p->race]++;
        if (limit[p->race] == -1) {
            limit[p->race] = Colony_Race_Pop_Limit(c, p->race);
            used[limit[p->race]] = 1;
        }
    }
    Shuffle((char *)pop, 4, c->n_pop);
    for (i = 1; i < 42; i++) {
        if (used[i]) {
            done = 0;
            do {
                android = 0;
                other = 0;
                same = 0;
                native = 0;
                own = 0;
                n = 0;
                for (p = &pop[c->n_pop]; pop < p;) {
                    p--;
                    r = p->race;
                    if (limit[r] <= i) {
                        n++;
                        if (r == 9)
                            android = p;
                        else if (r == 8)
                            native = p;
                        else if (c->owner == r)
                            own = p;
                        else if (c->owner == (int)p->f4)
                            same = p;
                        else
                            other = p;
                    }
                }
                if (i >= n) {
                    done = 1;
                } else {
                    c->n_pop--;
                    if (android)
                        *android = pop[c->n_pop];
                    else if (other)
                        *other = pop[c->n_pop];
                    else if (same)
                        *same = pop[c->n_pop];
                    else if (native)
                        *native = pop[c->n_pop];
                    else
                        *own = pop[c->n_pop];
                }
            } while (!done);
        }
    }
    if (Colony_Food2_Per_Farmer(c, c->owner, 0) == 0) {
        for (p = &pop[c->n_pop]; pop < p;) {
            p--;
            if (p->job == 0 && p->race != 8)
                p->job = 1;
        }
    }
}

void Assign_New_Home_Planet(int player_num, int exclude)
{
    int i, best, pop;

    best = -1;
    pop = 0;
    for (i = NUM_COLONIES; i > 0;) {
        i--;
        if (i != exclude && colony[i].owner == player_num && colony[i].n_pop >= pop) {
            pop = colony[i].n_pop;
            best = i;
        }
    }
    if (best != -1)
        player[player_num].home_planet = colony[best].planet;
    else
        player[player_num].home_planet = -1;
}

static void Change_Pop_Ownership(int colony_id, int new_owner)
{
    struct s_player *p_player;
    struct s_colony *c;
    struct s_pop *pop, *p;

    c = &colony[colony_id];
    Handle_Leader_At_Lost_Colony(c);
    player[colony[colony_id].owner].pop_lost[new_owner] += c->n_pop;
    if (c->building[9])
        Remove_Building(colony_id, 9);
    if (player[c->owner].home_planet == c->planet)
        Assign_New_Home_Planet(c->owner, colony_id);
    c->owner = new_owner;
    Do_Colony_Owner_Change_Star_Colony_Stuff(c);
    p_player = &player[new_owner];
    if (p_player->home_planet == -1)
        player[new_owner].home_planet = c->planet;
    c->f129 = 0;
    if (player[new_owner].f89f / 2 == 3) {
        if (c->building[0x14]) {
            Remove_Building(colony_id, 0x14);
            player[new_owner].bc += buildings[0x14].cost / 2;
        }
        if (c->building[0x1f]) {
            Remove_Building(colony_id, 0x1f);
            player[new_owner].bc += buildings[0x1f].cost / 2;
        }
    }
    pop = c->pop;
    for (p = &pop[c->n_pop]; p > pop;) {
        p--;
        if (p->race == new_owner) {
            p->militia_off = 0;
            p->f4 = new_owner;
        } else if (p->race == 8) {
            p->f4 = new_owner;
        } else if (p->race == 9) {
            p->f4 = new_owner;
        } else if (p->f4 == new_owner) {
            p->militia_off = 0;
        } else if (player[new_owner].f8b8) {
            p->militia_off = 0;
            p->f4 = new_owner;
        } else {
            p->militia_off = 1;
        }
    }
    Colony_Environmental_Stuff(c);
    Enforce_Population_Limits_At_Colony(c);
    Clear_Colony_Queue(colony_id);
    c->f125 = 0;
    c->f123 = -40;
    c->f12e = 0;
    c->f12f = 4;
    c->building[0x0b] = 0;
    Compute_Star_Colony_Stuff(&star[planet[c->planet].star]);
    c->age = 0;
}

static void Resolve_Invasion_Troops(struct s_ground_info g)
{
    struct s_colony *c;
    short *p;
    int i;
    int limit;
    struct s_ship *s;

    i = g.f20;
    c = &colony[g.colony_id];
    g.troops--;
    p = (short *)g.f1c + i;
    limit = Colony_Infantry_Limit(c);
    c->troops = 1;
    for (; i > 0;) {
        p--;
        s = &ship[*p];
        i -= 1;
        if (s->type == 2) {
            if (g.troops >= 4)
                g.troops -= 4;
            else
                Kill_Ship(s - ship);
        }
    }
    c->troops += g.troops;
    if (c->troops >= limit)
        c->troops = limit;
    Compute_Star_Colony_Stuff(&star[planet[c->planet].star]);
}

static void Resolve_Rebellion_Troops(struct s_ground_info info)
{
    struct s_colony *c;
    int limit;

    c = &colony[info.colony_id];
    limit = Colony_Infantry_Limit(c);
    if (info.rebels < 4)
        c->troops = info.rebels;
    else
        c->troops = 4;
    if (limit <= c->troops)
        c->troops = limit;
    Compute_Star_Colony_Stuff(&star[planet[c->planet].star]);
}

void Change_Colony_Ownership(struct s_colony *c, int new_owner, struct s_invasion_report *rep)
{
    int old;
    int j = 0;                          /* never used, but the stack slots of the game need it */

    old = c->owner;
    player[old].pop_lost[new_owner] += 10;
    Change_Pop_Ownership(c - colony, new_owner);
    if (c->building[2])
        Remove_Building(c - colony, 2);
    if (c->building[0x16])
        Remove_Building(c - colony, 0x16);
    if (c->building[1])
        Remove_Building(c - colony, 1);
    c->f134 = 0;
    c->f135 = 0;
    c->troops = 0;
    c->tanks = 0;
    player[new_owner].f202 += c->n_pop;
    if (rep != 0) {
        int app;
        int i;
        int n;
        int chance;
        short techs[4];

        n = 0;
        chance = 125;
        if (player[new_owner].f28 != 100)
            chance = settings.difficulty * 5 + 0x73;
        memset(techs, 0, sizeof(techs));
        for (i = 0x31; 0 < i;) {
            i--;
            if (c->building[i]) {
                app = buildings[i].app;
                if (Player_May_Get_Tech_App(&player[new_owner], app)) {
                    if (Random(1000) <= chance / (n + 1)) {
                        techs[n] = app;
                        n++;
                        Player_Gets_Tech_App(&player[new_owner], app);
                        if (n == 4)
                            break;
                    }
                }
            }
        }
        if (n < 4) {
            int pops;
            short weights[212];
            int chance2;

            pops = c->n_pop;
            chance2 = 0x41;
            if (player[new_owner].f28 != 100)
                chance2 = settings.difficulty * 5 + 0x37;
            memset(weights, 0, sizeof(weights));
            for (i = 0xcc; i > 0;) {
                i--;
                if (player[old].tech_app[i] == 3 && Player_May_Get_Tech_App(&player[new_owner], i))
                    weights[i] = 1;
            }
            do {
                if (Random(1000) <= chance2 / (n + 1)) {
                    int t;

                    t = Get_Weighted_Choice_Short(weights, 0xcc);
                    if (t == -1) {
                        pops = 0;
                    } else {
                        techs[n] = t;
                        weights[t] = 0;
                        n++;
                        Player_Gets_Tech_App(&player[new_owner], t);
                    }
                }
                pops--;
            } while (pops > 0 && n < 4);
        }
        memcpy(rep->techs, techs, n * 2);
        rep->f21a = n;
        rep->planet = c->planet;
    }
}

static void Check_Rebellion(struct s_colony *c)
{
    struct s_ground_info *b;
    struct s_ground_info atk;
    struct s_ground_info def;
    struct s_pop *p;
    int rebels;
    unsigned char unrest[8];
    int k;
    int n;
    struct s_ground_info *a;
    int leader;
    int chance;
    struct s_msg msg;

    if (c->f12f == 4)
        return;
    n = 0;
    memset(unrest, 0, sizeof(unrest));
    k = c->n_pop;
    for (p = &c->pop[k]; k > 0;) {
        p--;
        k--;
        if (p->militia_off && player[p->race].f24 == 0) {
            n++;
            unrest[p->race]++;
        }
    }
    if (n <= 0)
        return;
    leader = Get_Weighted_Choice_Char(unrest, NUM_PLAYERS);
    chance = n * 10;
    if (player[c->owner].f28 == 100 && (player[leader].f28 != 100) != 0)
        chance += settings.difficulty * 4 - 8;
    if (c->building[1])
        chance /= 2;
    if (c->f12f == 0)
        chance *= 2;
    if (Random(1000) > chance)
        return;
    rebels = Random(n);
    Get_Rebellion_Info(leader, rebels, c, &atk, &def);
    memset(&msg, 0, sizeof(msg));
    msg.type = 0;
    msg.f2 = c->planet;
    msg.f3 = 9;
    msg.f4 = leader;
    msg.f5 = rebels;
    a = &atk;
    b = &def;
    while (a->unit < 4 && b->unit < 4)
        Ground_Combat_Round(a, b);
    msg.f6 = rebels - atk.rebels;
    Add_Msg(msg, c->owner);
    Add_Msg(msg, leader);
    if (atk.unit < 4) {
        Change_Colony_Ownership(c, atk.owner, 0);
        Resolve_Rebellion_Troops(atk);
        c->f123 = -41;
    }
}

void Check_All_Rebellions(void)
{
    struct s_colony *c;

    for (c = colony; c < &colony[NUM_COLONIES]; c++)
        if (c->owner != -1 && c->f06 == 0)
            Check_Rebellion(c);
}

void Invade(short *ships, short n, short colony_id, struct s_invasion_report *rep)
{
    struct s_ground_info atk;
    struct s_ground_info def;
    struct s_colony *c;
    struct s_ground_info *b, *a;
    struct s_ship *s;
    short i;

    c = &colony[colony_id];
    Get_Invasion_Info(ships, n, c, &atk, &def);
    rep->atk = atk;
    rep->def = def;
    rep->seed = Get_Random_Seed();
    rep->f21a = 0;
    a = &atk;
    b = &def;
    while (a->unit < 4 && b->unit < 4)
        Ground_Combat_Round(a, b);
    if (atk.unit < 4) {
        Change_Colony_Ownership(c, atk.owner, rep);
        Resolve_Invasion_Troops(atk);
    } else {
        c->tanks = def.tanks;
        c->troops = def.troops;
        for (i = n; i > 0;) {
            i--;
            s = &ship[ships[i]];
            if (s->type == 2)
                Kill_Ship(s - ship);
        }
    }
    Update_Ship_Icons_In_Between_Turns();
}

short Colony_Infantry_Limit(struct s_colony *c)
{
    int n;

    n = planet_max_population[planet[c->planet].size];
    if (player[c->owner].famous == 0)
        n /= 2;
    if (n == 0)
        n = 1;
    return n;
}

short Colony_Infantry_Barracks_Limit(struct s_colony *c)
{
    int n;

    n = c->n_pop;
    if (player[c->owner].famous == 0)
        n /= 2;
    if (n == 0)
        n = 1;
    return n;
}

short Colony_Tank_Limit(struct s_colony *c)
{
    int n;

    n = planet_max_population[planet[c->planet].size];
    if (player[c->owner].famous == 0)
        n /= 4;
    else
        n /= 2;
    if (n == 0)
        n = 1;
    return n;
}

short Colony_Tank_Barracks_Limit(struct s_colony *c)
{
    int n;

    n = c->n_pop;
    if (player[c->owner].famous == 0)
        n /= 4;
    else
        n /= 2;
    if (n == 0)
        n = 1;
    return n;
}

int Unload_Transports(struct s_colony *c, short *ships, int n)
{
    int limit, i;

    limit = Colony_Infantry_Limit(c);
    i = 0;
    while (c->troops < limit && i < n) {
        Kill_Ship(ships[i]);
        i++;
        c->troops += 4;
    }
    Update_Player_Stats(&player[c->owner]);
    return i;
}

void Compute_Colony_Ground_Combat_Info(struct s_colony *c, struct s_ground_info *info)
{
    memset(info, 0, sizeof(struct s_ground_info));
    info->owner = c->owner;
    info->f22 = -1;
    info->f1c = 0;
    info->f20 = 0;
    info->colony_id = c - colony;
    info->tanks = c->tanks;
    info->troops = c->troops;
    info->militia = Colony_N_Militia(c);
    Compute_Colony_Officer_Bonus(c, &info->bonus);
    Compute_Player_Ground_Combat_Bonuses(c->owner, &info->bonus, 1);
    Compute_Ground_Combat_Info(info, &info->bonus, 0);
}
