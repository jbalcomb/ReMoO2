/* NEWTECH.C - new technology choices (Master of Orion II 1.31, D:\MOX\OTHERS\NEWTECH.C). Draft reconstructed
   from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#pragma pack(1)
struct s_technology_applications {      /* 13 bytes */
    char f00[6];
    short field;                        /* +0x06 (ours) */
    char f08;
    unsigned char category;             /* +0x09 (ours) */
    char f0a;
    char f0b;                           /* +0x0b */
    char f0c;
};
struct s_technology_fields {            /* 23 bytes */
    char f00[0x12];
    unsigned cost;                      /* +0x12 (ours) */
    unsigned char level;                /* +0x16 (ours) */
};
struct s_player {                       /* 3753 bytes */
    char f00[0x28];
    unsigned char objective;            /* +0x28 (ours) */
    char f29[0xac - 0x29];
    short fac;                          /* +0xac */
    char fae[0xc4 - 0xae];
    unsigned char field_status[0x117 - 0xc4];   /* +0xc4 */
    unsigned char app_status[0x205 - 0x117];    /* +0x117 */
    unsigned char f205;                 /* +0x205 */
    unsigned char f206;                 /* +0x206 */
    char f207[0x89f - 0x207];
    signed char picks[0x8bc - 0x89f];   /* +0x89f racial picks (ours) */
    char f8bc[0xea9 - 0x8bc];
};
#pragma pack()

extern struct s_technology_applications technology_applications[];
extern struct s_technology_fields technology_fields[];
extern struct s_player *player;
extern short NUM_PLAYERS;
short best_category[12];

int Random(int n);
static unsigned short Get_Competition_Tech_Values(short category, short player_num);
char Player_May_Get_Tech_App(struct s_player *p, int app);
extern unsigned char tech_categories[][2];
int tech_research_level_values[30] = {
    0, 1, 3, 6, 12, 22, 36, 62, 102, 172,
    292, 492, 812, 1372, 2372, 3972, 6372, 9972, 10400, 10800,
    11200, 11600, 12000, 12400, 12800, 13200, 13600, 14000, 14400, 14800
};
extern unsigned char settings[];
extern int stardate;
short Get_Weighted_Choice_Int(int *weights, short n);
void *memset(void *p, int c, unsigned n);

static int Choose_Hyper_Advanced_Tech(void)
{
    int t;
    int r;

    r = Random(20);
    t = -1;
    switch (r) {
    case 1:
        t = 204;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        t = 205;
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        t = 206;
        break;
    case 12:
    case 13:
        t = 207;
        break;
    case 14:
    case 15:
    case 16:
    case 17:
        t = 208;
        break;
    case 18:
        t = 209;
        break;
    case 19:
        t = 210;
        break;
    case 20:
        t = 211;
        break;
    }
    return t;
}

static unsigned Get_Competition_Player_Tech_Value(short player_num, short category)
{
    unsigned best;
    unsigned short v;
    int i;

    best = 0;
    for (i = 0; i < 75; i++)
        if (technology_applications[i].category == category && player[player_num].app_status[i] == 3) {
            v = technology_fields[technology_applications[i].field].level;
            if (v > best)
                best = v;
        }
    return best;
}

int Calc_Tech_Value(short player_num, short app)
{
    int base;
    int best;
    int v;
    int cat;
    int j;
    int level;
    int i;
    unsigned value;
    int result;
    int found;
    int field;

    if (!Player_May_Get_Tech_App(&player[player_num], app)) {
        result = 0;
        return result;
    }
    if (player[player_num].app_status[app] == 3) {
        result = 0;
    } else {
        int flag;

        if ((player[player_num].objective != 100) != 0 && app == 52) {
            result = 0;
            return result;
        }
        cat = technology_applications[app].category;
        v = tech_categories[cat][0];
        flag = tech_categories[cat][1];
        level = technology_fields[technology_applications[app].field].level;
        if (level > 22)
            level = 22;
        base = tech_research_level_values[level];
        switch (player[player_num].f205) {
        case 1:
            if (cat == 26)
                v = 50;
            else if (cat == 19 || cat == 30)
                v = 100;
            else if (cat == 25)
                v = 20;
            break;
        case 0:
            if (cat == 26 || cat == 27 || cat == 25)
                v = 100;
            break;
        case 2:
            if (cat == 21 || cat == 29 || cat == 24)
                v = 100;
            break;
        case 3:
            if (cat == 36)
                v = 50;
            else if (cat == 38)
                v = 100;
            break;
        }
        switch (player[player_num].f206) {
        case 0:
            if (cat == 18)
                v = 50;
            else if (cat == 23)
                v = 50;
            break;
        case 1:
            if (cat == 15)
                v = 20;
            else if (cat == 16)
                v = 20;
            else if (cat == 32)
                v = 50;
            else if (cat == 35)
                v = 100;
            break;
        case 2:
            if (cat == 18)
                v = 50;
            else if (cat == 20)
                v = 100;
            break;
        case 3:
            if (cat == 28)
                v = 100;
            else if (cat == 26)
                v = 20;
            break;
        case 4:
            if (cat == 37)
                v = 100;
            break;
        case 5:
            if (cat == 32)
                v = 100;
            else if (cat == 31)
                v = 100;
            break;
        case 6:
            if (cat == 33)
                v = 100;
            else if (cat == 34)
                v = 100;
            break;
        default:
            break;
        }
        switch (player[player_num].objective) {
        case 0:
            if (cat == 12)
                v = 100;
            else if (cat == 3)
                v = 100;
            else if (cat == 11)
                v = 100;
            break;
        case 1:
            if (cat == 17)
                v = 100;
            else if (cat == 33)
                v = 100;
            break;
        case 2:
            if (cat == 39)
                v = 50;
            else if (cat == 9)
                v = 100;
            else if (cat == 10)
                v = 100;
            break;
        case 3:
            if (cat == 2)
                v = 100;
            break;
        case 4:
            if (cat == 1)
                v = 100;
            else if (cat == 4)
                v = 100;
            break;
        case 5:
            if (cat == 0)
                v = 100;
            else if (cat == 4)
                v = 100;
            break;
        case 100:
            break;
        }
        switch (cat) {
        case 6:
            if (player[player_num].picks[13])
                v = 20;
            if (player[player_num].picks[1] < 0)
                v = 100;
            else if (player[player_num].picks[1] > 0)
                v = 5;
            break;
        case 0:
            if (player[player_num].picks[2] < 0)
                v = 100;
            else if (player[player_num].picks[2] > 0)
                v = 10;
            if (player[player_num].picks[18])
                v = 1;
            else if (player[player_num].picks[17])
                v = 20;
            break;
        case 1:
            if (player[player_num].picks[3] < 0)
                v = 100;
            break;
        case 4:
            if (player[player_num].picks[3] > 0)
                v = 100;
            if (player[player_num].picks[23])
                v = 1;
            break;
        case 2:
            if (player[player_num].picks[4] < 0)
                v = 100;
            else if (player[player_num].picks[4] > 0)
                v = 100;
            break;
        case 3:
            if (player[player_num].picks[5] < 0)
                v = 100;
            else if (player[player_num].picks[5] > 0)
                v = 20;
            break;
        case 18:
            if (player[player_num].picks[6] < 0)
                v = 50;
            break;
        case 28:
            if (player[player_num].picks[6] > 0)
                v = 100;
            break;
        case 25:
            if (player[player_num].picks[7] < 0)
                v = 100;
            break;
        case 27:
            if (player[player_num].picks[7] > 0)
                v = 100;
            break;
        case 16:
            if (player[player_num].picks[8] < 0)
                v = 20;
            break;
        case 12:
            if (player[player_num].picks[9] < 0)
                v = 50;
            else if (player[player_num].picks[9] > 0)
                v = 50;
            if (player[player_num].picks[0] / 2 == 2)
                v = 50;
            break;
        case 40:
            if (player[player_num].picks[0] / 2 == 3)
                v = 1;
            break;
        case 37:
            if (player[player_num].picks[28])
                v = 1;
            break;
        }
        switch (app) {
        case 131:
            if (player[player_num].picks[11])
                v = 1;
            else if (player[player_num].picks[10])
                v = 50;
            break;
        case 5:
            if (player[player_num].picks[25])
                v = 1;
            break;
        }
        if (player[player_num].objective == 100) {
            v = settings[0xd4] * settings[0xd4] * 25 + 50;
            if (cat == 26 || cat == 27 || cat == 29 || cat == 30 || cat == 33 || cat == 21)
                v *= 4;
        }
        if (flag == 0) {
            best = 0;
            for (j = 0; j < 204; j++)
                if (technology_applications[j].category == cat && player[player_num].app_status[j] == 3)
                    best = technology_fields[technology_applications[j].field].level;
            v *= base;
            if (best + 3 <= level)
                value = (level - best) * v / 3;
            else if (cat == 14 || cat == 16 || cat == 18 || cat == 24 || cat == 25 || cat == 32 || cat == 39)
                value = 0;
            else {
                int t;

                t = v * 2;
                value = t / (best + 3 - level);
            }
        } else
            value = v * base;
        if (cat == 25 && base < best_category[1])
            value *= best_category[1] - base;
        if (cat == 18 && base < best_category[0])
            value *= best_category[0] - base;
        if (cat == 19 && base < best_category[2])
            value *= best_category[2] - base;
        if (cat == 10 && base < best_category[3])
            value *= best_category[3] - base;
        if (cat == 12 && base < best_category[4])
            value *= best_category[4] - base;
        if (cat == 15 && base < best_category[6])
            value *= best_category[6] - base;
        if (cat == 8 && Get_Competition_Player_Tech_Value(player_num, 15) + Get_Competition_Player_Tech_Value(player_num, 16)
                        < best_category[6] * 2)
            value *= 2;
        if (player[player_num].f205 == 2 && cat == 24 && base < best_category[7])
            value *= best_category[7] - base;
        switch (player[player_num].f205) {
        case 1:
            if (cat == 26 && base < best_category[11])
                value *= best_category[11] - base;
            if (cat == 19 && base < best_category[11])
                value *= best_category[11] - base;
            break;
        case 0:
            if (cat == 26 && base < best_category[11])
                value *= best_category[11] - base;
            break;
        case 2:
            if (cat == 21 && base < best_category[11])
                value *= best_category[11] - base;
            break;
        }
        if (stardate - 35000 < 150 && cat == 18)
            value *= 2;
        if (player[player_num].field_status[technology_applications[app].field] == 3)
            value = value * 5 / 4;
        if (value == 0) {
            field = technology_applications[app].field;
            if (player[player_num].field_status[field] == 2) {
                found = 0;
                for (i = 0; i < 204 && !found; i++)
                    if (i != app && technology_applications[i].field == field && player[player_num].app_status[i] != 3)
                        found = 1;
                if (!found)
                    value = base * 10;
            }
        }
        result = value;
    }
    return result;
}

static unsigned short Get_Competition_Tech_Values(short category, short player_num)
{
    int i;
    short field;
    unsigned short best;
    int j;

    j = 0;
    for (best = 0; j < NUM_PLAYERS; j++) {
        if (j != player_num) {
            int field;
            int i;
            for (i = 0; i < 75; i++)
                if (technology_applications[i].category == category && player[j].app_status[i] == 3) {
                    int v_field;
                    unsigned short v;

                    v_field = technology_applications[i].field;
                    field = v_field;
                    v = technology_fields[field].level;
                    if (v > best)
                        best = v;
                }
        }
    }
    return best;
}

void Set_Competition_Tech_Values(short player_num)
{
    best_category[0] = Get_Competition_Tech_Values(25, player_num);
    best_category[1] = Get_Competition_Tech_Values(18, player_num);
    best_category[2] = Get_Competition_Tech_Values(10, player_num);
    best_category[3] = Get_Competition_Tech_Values(19, player_num);
    best_category[4] = Get_Competition_Tech_Values(12, player_num);
    best_category[5] = Get_Competition_Tech_Values(16, player_num);
    best_category[6] = Get_Competition_Tech_Values(15, player_num);
    best_category[7] = Get_Competition_Tech_Values(28, player_num);
    best_category[8] = Get_Competition_Tech_Values(24, player_num);
    best_category[9] = Get_Competition_Tech_Values(26, player_num);
    best_category[10] = Get_Competition_Tech_Values(21, player_num);
    best_category[11] = Get_Competition_Tech_Values(33, player_num);
}

char All_Gray_Boxes_Researched(unsigned char *app)
{
    if (app[0xfb] == 3 && app[0xdb] == 3 && app[0xfd] == 3 && app[0xe1] == 3 && app[0xda] == 3 && app[0xe0] == 3)
        return 1;
    return 0;
}
short Choose_Tech_Application(short player_num)
{
    int lim;
    char done;
    char found;
    int i;
    unsigned best;
    int r;
    unsigned values[212];
    struct s_player *p;
    unsigned w;
    unsigned div;
    unsigned c;
    unsigned weights[212];
    char gray;
    int v;
    int f;

    p = &player[player_num];
    found = 0;
    best = 0;
    gray = All_Gray_Boxes_Researched((unsigned char *)p);
    Set_Competition_Tech_Values(player_num);
    memset(values, 0, sizeof(values));
    memset(weights, 0, sizeof(weights));
    for (i = 1; i < 212; i++) {
        if (p->app_status[i] != 1)
            continue;
        if (settings[0xd8] && !technology_applications[i].f0b)
            continue;
        f = technology_applications[i].field;
        if (f >= 75 || p->field_status[f] != 2)
            continue;
        v = Calc_Tech_Value(player_num, i);
        if (gray) {
            if (f == 4)
                v *= 2;
            if (i == 114)
                v *= 2;
            if (i == 51)
                v *= 5;
            if (f == 73)
                v *= 2;
            if (v == 0)
                v = 1;
        } else {
            switch (f) {
            case 22:
            case 23:
            case 28:
            case 29:
            case 55:
            case 57:
                v++;
                break;
            default:
                v = 0;
            }
        }
        found = 1;
        values[i] = v;
    }
    if (found) {
        div = player->fac;
        lim = 15;
        if (div == 0)
            div = 1;
        done = 0;
        best = 0;
        while (!done) {
            done = 0;
            for (i = 1; i < 212; i++) {
                if (values[i] > 0) {
                    c = technology_fields[technology_applications[i].field].cost / div;
                    if (c == 0)
                        c = 1;
                    if ((int)c <= lim) {
                        w = values[i] * lim / c;
                        if (best < w)
                            best = w;
                        done = 1;
                        weights[i] = w;
                        continue;
                    }
                }
                weights[i] = 0;
            }
            lim = lim * 3 / 2;
        }
    }
    if (settings[0xd4] > 0 && best > 0) {
        for (i = 1; i < 212; i++) {
            switch (player[player_num].objective) {
            case 1:
            case 2:
                if (weights[i] * 6 < best)
                    weights[i] = 0;
                break;
            case 0:
            case 5:
                if (weights[i] * 2 < best)
                    weights[i] = 0;
                break;
            case 3:
            case 4:
                if (weights[i] * 5 < best * 4)
                    weights[i] = 0;
                break;
            }
        }
    }
    if (best > 0)
        r = Get_Weighted_Choice_Int((int *)weights, 212);
    else
        r = Choose_Hyper_Advanced_Tech();
    return r;
}

