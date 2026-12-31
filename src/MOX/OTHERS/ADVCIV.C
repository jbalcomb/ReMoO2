/* ADVCIV.C - advanced civilization start (Master of Orion II 1.31, D:\MOX\OTHERS\ADVCIV.C). Draft reconstructed
   from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <string.h>

#pragma pack(1)
struct s_planet_worth {                 /* 6 bytes (the int worth at +3 overlaps the next record) */
    char f0;
    short planet;                       /* +0x01 */
    char worth[3];                      /* +0x03 */
};
struct s_player_worth {                 /* 121 bytes */
    struct s_planet_worth p[20];
    char f78;
};
struct s_adv_rec {                      /* 10 bytes */
    char flag;                          /* +0 */
    short v;                            /* +1 */
    int worth;                          /* +3 */
    short planet;                       /* +7 */
    char f9;
};
struct s_adv_civ_player {               /* 4256 bytes */
    short n_stars;                      /* +0x00 */
    short n_recs;                       /* +0x02 */
    short n_planets;                    /* +0x04 */
    short max_dist;                     /* +0x06 */
    char used[0x170 - 8];               /* +0x08: planet already listed */
    struct { short star; short dist; } near_star[72];   /* +0x170 (ours) */
    struct s_adv_rec rec[360];          /* +0x290 */
};
struct s_planet {                       /* 17 bytes */
    short colony;                       /* +0x00 */
    unsigned char star;                 /* +0x02 */
    char f03;
    unsigned char kind;                 /* +0x04 */
    unsigned char size;                 /* +0x05 */
    char f06[2];
    unsigned char type;                 /* +0x08 */
    char f09;
    unsigned char minerals;             /* +0x0a */
    char f0b[0x0f - 0x0b];
    signed char special;                /* +0x0f */
    char f10;
};
#pragma pack()

unsigned Parsecs_Between_Stars(short a, short b);
void *memset(void *p, int c, unsigned n);
void qsort(void *base, unsigned n, unsigned size, int (*cmp)());
short Get_Weighted_Choice_Char(char *weights, short n);
extern short NUM_STARS;
void Randomize_List(short *list, short count, char use_clock);
extern short NUM_PLAYERS;
extern short planet_count;
extern struct s_planet *planet;
struct s_star {                         /* 113 bytes */
    char f00[0x28];
    unsigned char kind;                 /* +0x28 */
    char f29[0x4a - 0x29];
    short planets[5];                   /* +0x4a */
    char f54[0x71 - 0x54];
};
extern struct s_star *star;
struct s_player {                       /* 3753 bytes */
    char f000[0x29];
    short homeworld;                    /* +0x29 */
    char f02b[0x8af - 0x2b];
    char f8af;                          /* +0x8af */
    char f8b0[0xea9 - 0x8b0];
};
extern struct s_player *player;
unsigned short Uncolonized_Planet_Worth_To_Player(struct s_planet *p, struct s_player *pl);
extern char *planet_climate_string[];
extern char *mineral_class_string[];

static int fAdvCiv = 0;                 /* never used */
static int (*parsec)[72];
static struct s_adv_civ_player *adv_civ_player;
static struct s_player_worth *planet_worth_to_player;
static signed char *star_colony_owner;
static signed char *planet_selected_flag;

static void Choose_Adv_Civ_Planets(void);
static void Twiddle_Selected_Adv_Civ_Planets(void);
static char Twiddle_Planet(short planet_id, char *weights);
static int Get_Players_Planet_Worthiness_Average(short player_num);
void Get_A_Planet_Or_Star_Special(short star_id, short *x, signed char *out, char a, int b);
void Set_Secondary_Planet_Data(short star_id, short planet_id);
extern char MAPGEN_TRACE;
void Mox_Update(void);
void Push_Block(char *block);
void Pop_Block(char *block);
char *Allocate_Next_Block(char *block, int size);
void Set_Random_Seed(unsigned long n);
unsigned long Get_Random_Seed(void);
extern char *screen_seg;
extern char settings[];
void Init_Advanced_Civilization_Fleet(int player_num);
static char Player_Has_Colony_At_Star(short player_num, short star_id);
void Init_Non_Homeworld_Colony(short planet_id, short player_num);
static void Get_Adv_Civ_Planet_Worthiness(short player_num, short planet_id, int *worth, char *a, short *b);
static int Get_Saved_Planet_Worth(short player_num, short planet_id);
static void Get_Worth_For_All_Planets(void);
static void Build_Adv_Civ_Planet_List(void);

static void Init_Adv_Civ_Homeworlds(void);

static short Num_Adv_Civ_Planets(void)
{
    short n;

    n = (NUM_STARS / 2 * 10 / NUM_PLAYERS + 9) / 10;
    return n - 1;
}

static int qsort_planet_worth(struct s_planet_worth *a, struct s_planet_worth *b)
{
    return *(int *)b->worth - *(int *)a->worth;
}

static void Build_Parsec_Star_Distances(int (*d)[72])
{
    short i, j;

    for (i = 0; i < 72; i++) {
        memset(d[i], -1, sizeof(d[i]));
        if (i < NUM_STARS) {
            for (j = 0; j < NUM_STARS; j++) {
                if (i == j)
                    d[j][i] = 0;
                else
                    d[i][j] = Parsecs_Between_Stars(i, j);
            }
        }
    }
}

static short Proximity_Bonus(short player_num, short planet_id);
void Advanced_Civilization_Colonies(void)
{
    short st;
    short p;
    short i;
    short home;
    short hstar;

    Set_Random_Seed(*(int *)&settings[0xda]);
    Get_Random_Seed();
    Push_Block(screen_seg);
    adv_civ_player = (struct s_adv_civ_player *)Allocate_Next_Block(screen_seg, 0x8500);
    parsec = (int (*)[72])Allocate_Next_Block(screen_seg, 0x5100);
    planet_selected_flag = (signed char *)Allocate_Next_Block(screen_seg, 0x168);
    star_colony_owner = (signed char *)Allocate_Next_Block(screen_seg, 0x48);
    planet_worth_to_player = (struct s_player_worth *)Allocate_Next_Block(screen_seg, 0x3c8);
    memset(adv_civ_player, 0, 0x8500);
    memset(parsec, 0, 0x5100);
    memset(planet_selected_flag, -1, 0x168);
    memset(star_colony_owner, -1, 0x48);
    memset(planet_worth_to_player, -1, 0x3c8);
    for (p = 0; p < NUM_PLAYERS; p++) {
        home = player[p].homeworld;
        hstar = st = planet[home].star;
        for (i = 0; i < 360; i++)
            adv_civ_player[p].rec[i].planet = -1;
        for (i = 0; i < 72; i++) {
            adv_civ_player[p].near_star[i].dist = 9999;
            adv_civ_player[p].near_star[i].star = -1;
        }
        adv_civ_player[p].near_star[hstar].star = hstar;
        star_colony_owner[hstar] = p;
        adv_civ_player[p].rec[home].flag = 1;
        adv_civ_player[p].rec[home].f9 = 1;
        adv_civ_player[p].rec[home].worth = -32766;
        adv_civ_player[p].rec[home].planet = home;
    }
    Mox_Update();
    Build_Parsec_Star_Distances(parsec);
    Mox_Update();
    Choose_Adv_Civ_Planets();
    Mox_Update();
    Twiddle_Selected_Adv_Civ_Planets();
    Mox_Update();
    Init_Adv_Civ_Homeworlds();
    Mox_Update();
    Pop_Block(screen_seg);
}

static void Build_Adv_Civ_Star_List(void)
{
    short i;
    short maxd;
    short c;
    short m;
    short home;
    short s;

    maxd = 0;
    for (i = 0; i < NUM_PLAYERS; i++) {
        adv_civ_player[i].n_stars = 0;
        home = s = planet[player[i].homeworld].star;
        for (c = 1; c < 72; c++) {
            if (parsec[home][c] > maxd)
                maxd = parsec[home][c];
        }
        adv_civ_player[i].max_dist = maxd;
        for (c = 1; c < 72; c++) {
            if (c < NUM_STARS && star[c].kind != 9 && Player_Has_Colony_At_Star(i, c)) {
                for (s = 1; s < NUM_STARS; s++) {
                    short dist;

                    dist = parsec[c][s];
                    if (dist <= 9 && star[s].kind != 9) {
                        if (adv_civ_player[i].near_star[s].dist <= dist) {
                            m = adv_civ_player[i].near_star[s].dist;
                        } else {
                            m = dist;
                        }
                        adv_civ_player[i].near_star[s].dist = m;
                        adv_civ_player[i].near_star[s].star = s;
                    }
                }
            }
        }
    }
    Build_Adv_Civ_Planet_List();
    Get_Worth_For_All_Planets();
}

static void Build_Adv_Civ_Planet_List(void)
{
    short j;
    short i;
    short s;

    for (i = 0; i < NUM_PLAYERS; i++) {
        j = 0;
        while (j < 72) {
            if (adv_civ_player[i].near_star[j].dist <= 9 && (s = adv_civ_player[i].near_star[j].star) > 0) {
                short k;

                adv_civ_player[i].n_stars++;
                for (k = 0; k < 5; k++) {
                    struct s_star *p_star;
                    short pid;
                    short np;

                    p_star = &star[s];
                    pid = p_star->planets[k];
                    np = adv_civ_player[i].n_recs;
                    if (pid > -1 && planet[pid].kind == 3 && !adv_civ_player[i].used[pid] && planet[pid].colony == -1) {
                        memset(&adv_civ_player[i].rec[np], 0, 10);
                        adv_civ_player[i].rec[np].planet = pid;
                        adv_civ_player[i].n_recs++;
                        adv_civ_player[i].used[pid] = 1;
                    }
                }
            }
            j++;
        }
    }
}

static void Get_Worth_For_All_Planets(void)
{
    short p, i, n, pl;
    int worth;
    char flag;
    short v;

    v = 0;
    for (p = 0; p < NUM_PLAYERS; p++) {
        n = adv_civ_player[p].n_recs;
        for (i = 0; i < n; i++) {
            pl = adv_civ_player[p].rec[i].planet;
            worth = 0;
            flag = 0;
            v = 0;
            if (planet_selected_flag[pl] == -1)
                Get_Adv_Civ_Planet_Worthiness(p, pl, &worth, &flag, &v);
            adv_civ_player[p].rec[i].worth = worth;
            adv_civ_player[p].rec[i].flag = flag;
            adv_civ_player[p].rec[i].v = v;
        }
        qsort(adv_civ_player[p].rec, 360, 10, qsort_planet_worth);
    }
}

static void Get_Adv_Civ_Planet_Worthiness(short player_num, short planet_id, int *worth, char *a, short *b)
{
    short star_id;
    char own;

    *b = 0;
    *worth = 0;
    *a = 0;
    if (planet_id > -1) {
        star_id = planet[planet_id].star;
        *worth = Uncolonized_Planet_Worth_To_Player(&planet[planet_id], &player[player_num]);
        *b = Proximity_Bonus(player_num, planet_id) * *worth / 100;
        own = 0;
        if (star_colony_owner[star_id] == player_num)
            own = 1;
        if (own) {
            *worth = *worth * 67 / 100;
            *a = 1;
        }
        *worth += *b;
    } else {
        *worth = -1;
    }
}

static short Proximity_Bonus(short player_num, short planet_id)
{
    short i, s, d, star, bonus;
    struct s_planet *p_planet;

    p_planet = &planet[planet_id];
    star = p_planet->star;
    bonus = 0;
    for (i = 0; i < NUM_STARS; i++) {
        s = adv_civ_player[player_num].near_star[i].star;
        if (Player_Has_Colony_At_Star(player_num, s)) {
            d = parsec[s][star];
            if (d <= 9) {
                switch (d) {
                case 1:
                case 2:
                    bonus += 20;
                    break;
                case 3:
                case 4:
                    bonus += 10;
                    break;
                case 5:
                    bonus += 5;
                    break;
                }
            }
        }
    }
    return bonus;
}

static char Enemy_Has_Colony_At_Star(short player_num, short star_id)
{
    char r;

    r = 0;
    if (star_colony_owner[star_id] > -1 && star_colony_owner[star_id] != player_num)
        r = 1;
    return r;
}

static char Player_Has_Colony_At_Star(short player_num, short star_id)
{
    char r;

    r = 0;
    if (star_colony_owner[star_id] == player_num)
        r = 1;
    return r;
}

static short Get_Next_Adv_Civ_Planet(short player_num, signed char *taken)
{
    short d;
    short lim;
    char enemy;
    short star;
    struct s_planet *p_planet;
    short home_star;
    short max_d;
    short best;
    short i;
    short p;

    p_planet = &planet[player[player_num].homeworld];
    home_star = p_planet->star;
    lim = Num_Adv_Civ_Planets();
    best = -1;
    if (lim > adv_civ_player[player_num].n_planets) {
        short n_recs;

        n_recs = adv_civ_player[player_num].n_recs;
        max_d = (unsigned char)settings[0xd6] + 9 < adv_civ_player[player_num].max_dist * 4 / 10 ? adv_civ_player[player_num].max_dist * 4 / 10 : (unsigned char)settings[0xd6] + 9;
        for (i = 0; i < n_recs && best == -1; i++) {
            p = adv_civ_player[player_num].rec[i].planet;
            if (p > -1 && taken[p] == -1) {
                star = planet[p].star;
                p_planet = &planet[p];
                d = parsec[home_star][p_planet->star];
                enemy = Enemy_Has_Colony_At_Star(player_num, star);
                if (!enemy && d <= max_d)
                    best = i;
            }
        }
    }
    return best;
}

static void Choose_Adv_Civ_Planets(void)
{
    short limit;
    short left;
    short cnt;
    short order[8];
    short n;
    short k;
    signed char *c;

    limit = Num_Adv_Civ_Planets();
    left = NUM_PLAYERS;
    memset(order, -1, sizeof(order));
    for (n = 0; n < NUM_PLAYERS; n++)
        order[n] = n;
    do {
        short cnt2;
        short chosen[8];
        short pl;
        short pid;
        short m;

        memset(chosen, -1, sizeof(chosen));
        Build_Adv_Civ_Star_List();
        Randomize_List(order, 8, 0);
        for (k = 0; k < 8; k++) {
            short star_id;

            if (order[k] == -1)
                continue;
            pl = order[k];
            n = Get_Next_Adv_Civ_Planet(pl, planet_selected_flag);
            if (n == -1) {
                left--;
                order[pl] = -1;
                continue;
            }
            pid = adv_civ_player[pl].rec[n].planet;
            star_id = planet[pid].star;
            chosen[pl] = n;
            planet_selected_flag[pid] = pl;
            star_colony_owner[star_id] = pl;
        }
        cnt = 0;
        for (n = 0; n < NUM_PLAYERS; n++) {
            m = chosen[n];
            if (m != -1)
                cnt++;
        }
        if (cnt == NUM_PLAYERS) {
            short n;
            short pid;

            for (n = 0; n < NUM_PLAYERS; n++) {
                short m;

                m = chosen[n];
                if (m == -1)
                    continue;
                pid = adv_civ_player[n].rec[m].planet;
                cnt2 = adv_civ_player[n].n_recs;
                c = &planet_worth_to_player[n].p[0].f0;
                if (*c < 0)
                    *c = 0;
                planet_worth_to_player[n].p[*c].planet = pid;
                *(int *)planet_worth_to_player[n].p[*c].worth = adv_civ_player[n].rec[m].worth;
                (*c)++;
                if (*c >= 20)
                    *c = 19;
                adv_civ_player[n].n_planets++;
                adv_civ_player[n].rec[m].f9 = 1;
                adv_civ_player[n].rec[m].worth = -32766;
                if (cnt2 > 1)
                    adv_civ_player[n].rec[m] = adv_civ_player[n].rec[cnt2 - 1];
                adv_civ_player[n].n_recs--;
                if (adv_civ_player[n].n_planets >= limit) {
                    left--;
                    order[n] = -1;
                }
            }
        } else {
            for (n = 0; n < NUM_PLAYERS; n++) {
                m = chosen[n];
                if (m > -1 && m < 360)
                    planet_selected_flag[m] = -1;
            }
            left = 0;
        }
        for (n = 0; n < NUM_PLAYERS; n++)
            ;                           /* the game has this empty loop */
    } while (left > 0);
}

void Assign_Advanced_Civilization_Starting_Ships(void)
{
    short i;

    for (i = 0; i < NUM_PLAYERS; i++)
        Init_Advanced_Civilization_Fleet(i);
}

static void List_Of_Other_Players_With_Same_Planet(void)
{
}

static int Get_Saved_Planet_Worth(short player_num, short planet_id)
{
    short i;
    int worth;

    worth = 0;
    for (i = 0; i < 20 && worth == 0; i++) {
        int off;
        off = player_num * sizeof(*planet_worth_to_player);
        if (planet_id == ((struct s_player_worth *)((char *)planet_worth_to_player + off))->p[i].planet)
            worth = *(int *)((struct s_player_worth *)((char *)planet_worth_to_player + off))->p[i].worth;
    }
    return worth;
}

static void Twiddle_Selected_Adv_Civ_Planets(void)
{
    short best_p;
    int w;
    short sp;
    signed char special;
    short tries;
    char done;
    char stop;
    short k;
    short best_avg;
    short x;
    char weights[3];
    short p;
    short count[8];
    short a;
    short pl;

    best_avg = 0;
    memset(count, 0, sizeof(count));
    best_p = 0;
    MAPGEN_TRACE = 0;
    for (p = 0; p < NUM_PLAYERS; p++) {
        w = Get_Players_Planet_Worthiness_Average(p);
        if (w > best_avg) {
            best_avg = w;
            best_p = p;
        }
    }
    for (p = 0; p < NUM_PLAYERS; p++)
        for (pl = 0; pl < planet_count; pl++)
            if (planet_selected_flag[pl] == p) {
                sp = planet[pl].special;
                if (sp == 5 || sp == 4 || sp == 10)
                    count[p]++;
            }
    for (p = 0; p < NUM_PLAYERS; p++) {
        if (p == best_p)
            continue;
        done = 0;
        for (pl = 0; pl < planet_count && !done; pl++) {
            if (planet_selected_flag[pl] != p)
                continue;
            weights[0] = 4 - planet[pl].size;
            stop = 0;
            weights[1] = 8 - planet[pl].type > 0 ? 8 - planet[pl].type : 0;
            weights[2] = 4 - planet[pl].minerals;
            if (count[p] < count[best_p] && planet[pl].special == 0 && star[planet[pl].star].kind == 0) {
                tries = 0;
                if (pl == player[p].homeworld && player[p].f8af)
                    special = 0;
                else {
                    do {
                        Get_A_Planet_Or_Star_Special(planet[pl].star, &x, &special, 0, 0);
                        if (special == 5 || special == 4 || special == 10)
                            tries = 100;
                        else
                            special = 0;
                        tries++;
                    } while (tries < 100);
                }
                if (special > 0) {
                    planet[pl].special = special;
                    count[p]++;
                    star[planet[pl].star].kind = special;
                }
                a = Get_Players_Planet_Worthiness_Average(p);
                if (a >= best_avg * 90 / 100)
                    done = 1;
            }
            for (k = 0; k < 6 && !done && !stop; k++) {
                stop = Twiddle_Planet(pl, weights);
                Set_Secondary_Planet_Data(planet[pl].star, pl);
                a = Get_Players_Planet_Worthiness_Average(p);
                if (a >= best_avg * 90 / 100)
                    done = 1;
            }
        }
    }
}

static void Init_Adv_Civ_Homeworlds(void)
{
    short i, owner;

    for (i = 0; i < planet_count; i++) {
        owner = planet_selected_flag[i];
        if (owner != -1)
            Init_Non_Homeworld_Colony(i, owner);
    }
}

static char Twiddle_Planet(short planet_id, char *weights)
{
    char v;
    short c;

    c = Get_Weighted_Choice_Char(weights, 3);
    if (c == -1)
        return 1;
    switch (c) {
    case 0:
        { struct s_planet *t0; t0 = planet; v = t0[planet_id].size + 1 > 4 ? 4 : t0[planet_id].size + 1; }
        planet[planet_id].size = v;
        weights[c]--;
        break;
    case 1:
        { struct s_planet *t0; t0 = planet; v = t0[planet_id].type + 1 > 9 ? 9 : t0[planet_id].type + 1; }
        planet[planet_id].type = v;
        weights[c]--;
        break;
    case 2:
        v = planet[planet_id].minerals + 1 > 4 ? 4 : planet[planet_id].minerals + 1;
        planet[planet_id].minerals = v;
        weights[c]--;
        break;
    }
    return 0;
}

static int Get_Players_Planet_Worthiness_Average(short player_num)
{
    short i;
    int sum, w;
    char a;
    short b;

    sum = 0;
    for (i = 0; i < planet_count; i++) {
        if (planet_selected_flag[i] == player_num) {
            Get_Adv_Civ_Planet_Worthiness(player_num, i, &w, &a, &b);
            sum += w;
        }
    }
    return sum * 10 / adv_civ_player[player_num].n_planets;
}

static int Write_Adv_Civ_Planet_Info(int unused, short player_num, short planet_id, char saved)
{
    char climate[20];
    char mineral[20];
    int w;
    char a;
    short b;

    if (saved)
        w = Get_Saved_Planet_Worth(player_num, planet_id);
    else
        Get_Adv_Civ_Planet_Worthiness(player_num, planet_id, &w, &a, &b);
    strcpy(climate, planet_climate_string[planet[planet_id].type]);
    strcpy(mineral, mineral_class_string[planet[planet_id].minerals]);
    mineral[7] = 0;
    climate[7] = 0;
    return w;
}
