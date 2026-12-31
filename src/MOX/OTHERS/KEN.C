/* KEN.C - ship palettes and pictures, weighted random choices, derelict technologies and the NPC personalities
   (Master of Orion II 1.31, D:\MOX\OTHERS\KEN.C). Reconstructed from ORION2.EXE; function and variable names are
   Simtex's (debug info), parameter / local names are ours. */
#include <stdio.h>
#include <string.h>

#pragma pack(1)
struct s_player {                       /* 3753 bytes */
    char f000[0x25];
    unsigned char race;                 /* +0x025 */
    unsigned char color;                /* +0x026 */
    unsigned char temperament;          /* +0x027: from race_temperament - ours */
    char personality;                   /* +0x028: 100 = the debug cheat target */
    char f029[0x117 - 0x029];
    char tech_app[0x205 - 0x117];       /* +0x117: 3 = known */
    char objective;                     /* +0x205 */
    char theme;                         /* +0x206 */
    char f207[0x8a0 - 0x207];
    unsigned char picks[0x1e];          /* +0x8a0: the race picks - ours */
    char f8be[0xea9 - 0x8be];
};

struct s_ship {                         /* 129 bytes */
    char f00[0x5c];
    signed char design_type;            /* +0x5c */
    signed char owner;                  /* +0x5d */
    char f5e[0x81 - 0x5e];
};
struct s_shields {                      /* 59 bytes, TECHDATA.C */
    char f00[6];
    short tech_app;                     /* +6 */
    char f08[0x3b - 8];
};

struct s_weapons {                      /* 28 bytes, TECHDATA.C */
    char f00[10];
    short tech_app;                     /* +10 */
    char f0c;                           /* +12 */
    char f0d[9];
    short level;                        /* +22 */
    char f18[4];
};

struct s_technology_applications {      /* 13 bytes, TECHDATA.C */
    char f00[6];
    short field;                        /* +6 */
    char f08[5];
};

struct s_settings {
    char f000[0xd4];
    unsigned char difficulty;           /* +0xd4 */
};
#pragma pack()

extern struct s_player *player;
extern struct s_ship *ship;
extern long *global_cache_seg;
extern char reloaded_ship_palette;
extern short NUM_PLAYERS;
extern struct s_settings settings;
extern struct s_shields shields[];
extern struct s_weapons weapons[];
extern struct s_technology_applications technology_applications[];

char *Buffer_Reload(char *file_name, int entry, long *seg);
void Draw_Palette(char *palette);
void Refresh_Palette(void);
int Random(int n);
char *Get_Ship_Picture_Segk(short owner, short design_type);
void Get_Text_Message(char *file_name, short entry, char *message, short max_length);
short Best_Ship_Shield(short player_num);
short Best_Beam_Weapon(short player_num);

void Load_Player_Ship_Palette(short player_num)
{
    char *palette;              /* not set for player numbers above 14 (original slip) */

    if (player_num < 8) {
        palette = Buffer_Reload("ships.lbx", player[player_num].color * 50 + 49, global_cache_seg);
    } else {
        switch (player_num) {
        case 8:
            palette = Buffer_Reload("ships.lbx", 413, global_cache_seg);
            break;
        case 9:
            palette = Buffer_Reload("ships.lbx", 419, global_cache_seg);
            break;
        case 10:
            palette = Buffer_Reload("ships.lbx", 417, global_cache_seg);
            break;
        case 11:
            palette = Buffer_Reload("ships.lbx", 416, global_cache_seg);
            break;
        case 12:
            palette = Buffer_Reload("ships.lbx", 414, global_cache_seg);
            break;
        case 13:
            palette = Buffer_Reload("ships.lbx", 415, global_cache_seg);
            break;
        case 14:
            palette = Buffer_Reload("ships.lbx", 418, global_cache_seg);
            break;
        }
    }
    Draw_Palette(palette);
    Refresh_Palette();
    reloaded_ship_palette = 1;
}

char *Get_Ship_Id_Picture_Seg(short ship_id)
{
    return Get_Ship_Picture_Segk(ship[ship_id].owner, ship[ship_id].design_type);
}

char *Get_Ship_Picture_Seg(short owner, short design_type)
{
    return Get_Ship_Picture_Segk(owner, design_type);
}

char *Get_Ship_Picture_Segk(short owner, short design_type)
{
    unsigned char color;

    if (owner >= 8)
        color = 8;
    else
        color = player[owner].color;
    return Buffer_Reload("ships.lbx", design_type + color * 50, global_cache_seg);
}

void Ken_Init(void)
{
}

void Ken_Defaults(void)
{
}

short Get_Weighted_Choice(unsigned short *weights, short n)
{
    int choice;
    unsigned int total;
    int i;
    int j;

restart:
    total = 0;
    for (choice = 0; choice < n; choice++) {
        total += weights[choice];
        if (total >= 512) {
            for (j = 0; j < n; j++)
                weights[j] = weights[j] / 2;
            goto restart;
        }
    }
    if (total == 0)
        return 0;
    choice = Random(total) - weights[0];
    i = 0;
    while (choice > 0 && i < n - 1) {
        i++;
        choice -= weights[i];
    }
    return i;
}


short Get_Weighted_Choice_Long(long *weights, short n)
{
    int choice;
    long total;
    int i;
    int j;
    long *p;

restart:
    p = weights;
    total = 0;
    for (choice = 0; choice < n; p++, choice++) {
        total += *p;
        if (total >= 512) {
            p = weights;
            for (j = 0; j < n; j++, p++)
                *p = *p / 2;
            goto restart;
        }
    }
    if (total == 0)
        return 0;
    choice = Random(total);
    i = 0;
    while ((choice -= *weights) > 0 && i < n - 1) {
        weights++;
        i++;
    }
    return i;
}

short Get_Weighted_Best_Choice(unsigned short *weights, short n, short spread)
{
    unsigned short *p;
    int i;
    int best_value;
    int best;

    p = weights;
    for (i = 0; i < n; p++, i++)
        if (*p != 0)
            *p += Random(spread);
    best_value = *weights;
    best = 0;
    for (i = 1, p = weights + 1; i < n; p++, i++) {
        if (*p > best_value) {
            best = i;
            best_value = *p;
        }
    }
    return best;
}

short Get_Weighted_Choice_Best_Long(long *weights, short n, short spread)
{
    long *p;
    int i;
    long best_value;
    int best;

    p = weights;
    for (i = 0; i < n; p++, i++)
        if (*p != 0)
            *p += Random(spread);
    best_value = *weights;
    best = 0;
    for (i = 1, p = weights + 1; i < n; p++, i++) {
        if (*p > best_value) {
            best_value = *p;
            best = i;
        }
    }
    return best;
}

void Get_Derelict_Applications(short player_num, short *apps, short *count)
{
    short shield;
    short best_shield;
    short best_beam;
    short beam;
    short shield_app;
    short best;
    short best_diff;
    short diff;
    short app;
    short i;
    int tech;

    best_shield = 0;
    best_beam = 3;
    *count = 0;
    for (i = 0; i < NUM_PLAYERS; i++) {
        shield = Best_Ship_Shield(i);
        if (shield > best_shield)
            best_shield = shield;
        beam = Best_Beam_Weapon(i);
        if (weapons[beam].level > weapons[best_beam].level)
            best_beam = beam;
    }
    app = weapons[best_beam].tech_app;
    shield_app = shields[best_shield].tech_app;
    if (technology_applications[app].field == 74)
        best_beam = 10;
    best_diff = 200;
    for (i = 1; i < 40; i++) {
        if (weapons[i].f0c == 0 && technology_applications[tech = weapons[i].tech_app].field != 74) {
            diff = weapons[i].level - weapons[best_beam].level;
            if (diff >= 0 && diff <= best_diff && diff <= 50 && player[player_num].tech_app[tech] != 3) {
                best = i;
                if (i == best_beam)
                    best_diff = 1;
                else
                    best_diff = diff;
            }
        }
    }
    if (best_diff < 200) {
        apps[*count] = weapons[best].tech_app;
        (*count)++;
    }
    if (player[player_num].tech_app[shield_app] != 3) {
        apps[*count] = shield_app;
        (*count)++;
    }
}

void Init_NPC_Personalities_Objectives_Themes(void)
{
    static unsigned char race_temperament[14][10] = {
        { 3, 4, 4, 4, 4, 4, 4, 4, 5, 5 },
        { 1, 2, 2, 2, 2, 2, 2, 2, 3, 3 },
        { 1, 1, 0, 2, 2, 2, 2, 2, 2, 2 },
        { 0, 0, 1, 1, 1, 1, 1, 2, 2, 2 },
        { 1, 1, 2, 2, 3, 3, 3, 5, 5, 5 },
        { 3, 4, 4, 4, 4, 4, 4, 4, 5, 5 },
        { 0, 0, 0, 0, 0, 0, 0, 1, 2, 2 },
        { 0, 2, 2, 3, 3, 3, 3, 3, 3, 3 },
        { 0, 1, 1, 1, 1, 1, 1, 1, 2, 2 },
        { 3, 3, 4, 5, 5, 5, 5, 5, 5, 5 },
        { 1, 2, 2, 2, 2, 2, 2, 2, 3, 3 },
        { 0, 0, 0, 0, 0, 0, 0, 2, 2, 3 },
        { 3, 4, 4, 4, 4, 4, 5, 5, 5, 5 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
    };
    int theme_weights[10];
    int objective_weights[10];
    int personality_weights[6];
    int i;
    int r;
    int total;
    int j;
    int choice;

    for (i = 0; i < NUM_PLAYERS; i++) {
        r = Random(10) + 1 - settings.difficulty;
        if (r < 0)
            r = 0;
        else if (r > 9)
            r = 9;
        player[i].temperament = race_temperament[player[i].race][r];
        personality_weights[0] = 1;
        personality_weights[1] = 2;
        personality_weights[2] = 1;
        personality_weights[3] = 2;
        personality_weights[4] = 2;
        personality_weights[5] = 1;
        objective_weights[1] = 1;
        objective_weights[0] = 2;
        objective_weights[2] = 2;
        objective_weights[3] = 1;
        theme_weights[0] = 2;
        theme_weights[1] = 2;
        theme_weights[2] = 1;
        theme_weights[3] = 2;
        theme_weights[4] = 1;
        theme_weights[5] = 2;
        theme_weights[6] = 3;
        if (player[i].picks[0] == 50) {
            personality_weights[5] += 10;
            personality_weights[2] += 10;
        }
        if (player[i].picks[0] == 100) {
            personality_weights[5] += 100;
            personality_weights[2] += 100;
        }
        if (player[i].picks[1] == 1) {
            personality_weights[5] += 3;
            personality_weights[4] += 3;
            personality_weights[3] += 3;
        }
        if (player[i].picks[1] == 2) {
            personality_weights[5] += 100;
            personality_weights[4] += 100;
            personality_weights[3] += 100;
        }
        if (player[i].picks[2] == 1) {
            personality_weights[5] += 3;
            personality_weights[4] += 3;
            personality_weights[3] += 3;
        }
        if (player[i].picks[2] == 2) {
            personality_weights[5] += 10;
            personality_weights[4] += 10;
            personality_weights[3] += 10;
        }
        if (player[i].picks[3] == 1) {
            personality_weights[4] += 3;
            personality_weights[3] += 10;
        }
        if (player[i].picks[3] == 2) {
            personality_weights[4] += 10;
            personality_weights[3] += 100;
        }
        if (player[i].picks[5] == 20) {
            personality_weights[1] += 10;
            theme_weights[3] += 100;
            objective_weights[1] += 10;
        }
        if (player[i].picks[5] == 40) {
            personality_weights[1] += 100;
            theme_weights[3] += 1000;
            objective_weights[1] += 100;
        }
        if (player[i].picks[6] == 25) {
            personality_weights[1] += 10;
            theme_weights[4] += 3;
            objective_weights[0] += 100;
        }
        if (player[i].picks[6] == 50) {
            personality_weights[1] += 100;
            theme_weights[4] += 10;
            objective_weights[0] += 1000;
        }
        if (player[i].picks[7] == 10) {
            personality_weights[2] += 10;
            theme_weights[1] += 100;
        }
        if (player[i].picks[7] == 20) {
            personality_weights[2] += 100;
            theme_weights[1] += 1000;
        }
        if (player[i].picks[8] == 10)
            personality_weights[0] += 3;
        if (player[i].picks[8] == 20)
            personality_weights[0] += 10;
        if (player[i].picks[9] == 1) {
            personality_weights[4] += 10;
            personality_weights[5] += 3;
            personality_weights[3] += 3;
        }
        if (player[i].picks[10] == 1) {
            personality_weights[2] += 10;
            theme_weights[1] += 1000;
        }
        if (player[i].picks[11] == 1) {
            personality_weights[4] += 3;
            personality_weights[5] += 3;
            personality_weights[3] += 3;
        }
        if (player[i].picks[12] == 1) {
            personality_weights[4] += 10;
            personality_weights[5] += 3;
            personality_weights[3] += 3;
        }
        if (player[i].picks[13] == 1) {
            personality_weights[4] += 3;
            personality_weights[5] += 10;
        }
        if (player[i].picks[14] == 1)
            personality_weights[4] += 10;
        if (player[i].picks[16] == 1) {
            personality_weights[4] += 3;
            theme_weights[5] += 1000;
            objective_weights[0] += 10;
        }
        if (player[i].picks[17] == 1) {
            personality_weights[4] += 3;
            personality_weights[2] += 10;
            personality_weights[3] += 3;
        }
        if (player[i].picks[19] == 1)
            personality_weights[0] += 100;
        if (player[i].picks[21] == 1)
            personality_weights[3] += 1000;
        if (player[i].picks[22] == 1)
            personality_weights[4] += 100;
        if (player[i].picks[23] == 1)
            personality_weights[0] += 100;
        if (player[i].picks[27] == 1)
            personality_weights[1] += 100;
        if (player[i].picks[29] == 1)
            personality_weights[2] += 10;
        if (player[i].picks[28] == 1) {
            personality_weights[2] += 10;
            personality_weights[1] += 13;
            theme_weights[3] += 100;
        }
        if (settings.difficulty == 3) {
            personality_weights[4] += 3;
            personality_weights[2] += 3;
            personality_weights[3] += 3;
        }
        if (settings.difficulty == 4) {
            personality_weights[4] += 10;
            personality_weights[2] += 10;
            personality_weights[3] += 10;
        }
        if (player[i].temperament == 0)
            theme_weights[2] += 3;

        total = 0;
        for (j = 0; j < 6; j++)
            total += personality_weights[j];
        while (total > 1000) {
            total = 0;
            for (j = 0; j < 6; j++) {
                personality_weights[j] /= 2;
                total += personality_weights[j];
            }
        }
        r = Random(total) - personality_weights[0];
        choice = 0;
        j = 0;
        while (r > 0 && j < 6) {
            choice++;
            r -= personality_weights[++j];
        }
        if ((player[i].personality != 100) != 0)
            player[i].personality = choice;
        else
            player[i].personality = 100;

        total = 0;
        for (j = 0; j < 4; j++)
            total += objective_weights[j];
        while (total > 1000) {
            total = 0;
            for (j = 0; j < 4; j++) {
                objective_weights[j] /= 2;
                total += objective_weights[j];
            }
        }
        r = Random(total) - objective_weights[0];
        choice = 0;
        j = 0;
        while (r > 0 && j < 4) {
            choice++;
            r -= objective_weights[++j];
        }
        player[i].objective = choice;

        total = 0;
        for (j = 0; j < 7; j++)
            total += theme_weights[j];
        while (total > 1000) {
            total = 0;
            for (j = 0; j < 7; j++) {
                theme_weights[j] /= 2;
                total += theme_weights[j];
            }
        }
        r = Random(total) - theme_weights[0];
        choice = 0;
        j = 0;
        while (r > 0 && j < 7) {
            choice++;
            r -= theme_weights[++j];
        }
        player[i].theme = choice;
    }
}

void Ken_Get_Text_Message(int entry, char *message, short max_length)
{
    if (entry >= 80)
        Get_Text_Message("KENTEXT1.LBX", entry - 80, message, max_length);
    else
        Get_Text_Message("KENTEXT.LBX", entry, message, max_length);
}
