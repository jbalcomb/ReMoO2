/* INITGAME.C - new game initialisation (Master of Orion II 1.31, L:\MOX\INITGAME.C). Draft reconstructed from
   ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#pragma pack(1)
struct s_slot {                         /* 8 bytes */
    short tech;                         /* +0 */
    unsigned char count;                /* +2 */
    char f3;
    unsigned char f4;                   /* +4 */
    short f5;                           /* +5 */
    unsigned char f7;                   /* +7 */
};
struct s_ship {                         /* 129 bytes */
    char name[0x10];                    /* +0x00 */
    unsigned char size;                 /* +0x10 */
    char f11;
    unsigned char f12;                  /* +0x12 */
    unsigned char f13;                  /* +0x13 */
    char f14;
    unsigned char f15;                  /* +0x15 */
    unsigned char f16;                  /* +0x16 */
    unsigned char f17[5];               /* +0x17 */
    struct s_slot slot[8];              /* +0x1c */
    unsigned char f5c;                  /* +0x5c */
    char f5d[0x63 - 0x5d];
    unsigned char f63;                  /* +0x63 */
    unsigned char status;               /* +0x64 (ours) */
    short f65;                          /* +0x65 */
    short x;                            /* +0x67 */
    short y;                            /* +0x69 */
    char f6b[0x71 - 0x6b];
    unsigned char crew;                 /* +0x71 (ours) */
    short crew_xp;                      /* +0x72 (ours) */
    short f74;                          /* +0x74 */
    unsigned char f76[5];               /* +0x76 */
    short f7b;                          /* +0x7b */
    short f7d;                          /* +0x7d */
    char f7f[0x81 - 0x7f];
};
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01;
    short planet;                       /* +0x02 */
    short f04;                          /* +0x04 */
    char f06[0x115 - 6];
    short queue[7];                     /* +0x115 */
    short f123;                         /* +0x123 */
    char f125[0x12f - 0x125];
    unsigned char f12f;                 /* +0x12f */
    char f130[0x169 - 0x130];
};
struct s_planet {                       /* 17 bytes */
    short colony;                       /* +0x00 */
    unsigned char star;                 /* +0x02 */
    char f03[0x11 - 3];
};
struct s_star {                         /* 113 bytes */
    char f00[0x0f];
    short x;                            /* +0x0f */
    short y;                            /* +0x11 */
    char f13[0x17 - 0x13];
    signed char auto_select[8];         /* +0x17 (ours) */
    char f1f[0x28 - 0x1f];
    unsigned char special;              /* +0x28 (ours) */
    char f29[0x33 - 0x29];
    unsigned char owners;               /* +0x33 (ours) */
    char f34[0x64 - 0x34];
    unsigned char monster;              /* +0x64 (ours) */
    char f65[0x71 - 0x65];
};
struct s_leader {                       /* 59 bytes */
    char f00[0x26];
    int general;                        /* +0x26 (ours) */
    int special;                        /* +0x2a (ours) */
    unsigned char f2e;                  /* +0x2e */
    unsigned char f2f;                  /* +0x2f */
    char f30[2];
    short skill_value;                  /* +0x32 (ours) */
    char f34[0x3b - 0x34];
};
struct s_player {                       /* 3753 bytes */
    char f00;
    char name[0x14];                    /* +0x01 */
    char race_name[0x10];               /* +0x15 */
    unsigned char race;                 /* +0x25 */
    unsigned char color;                /* +0x26 */
    char f27;
    unsigned char f28;                  /* +0x28: 100 = human */
    char f29[0x2d - 0x29];
    char f2d;                           /* +0x2d */
    char f2e[0x32 - 0x2e];
    int bc;                             /* +0x32 */
    short f36;                          /* +0x36 */
    char f38[0x229 - 0x38];
    long f229[8];                       /* +0x229 */
    char f249[0x324 - 0x249];
    short f324;                         /* +0x324 */
    char f326[0x584 - 0x326];
    char contact[8];                    /* +0x584 */
    char f58c[0x59e - 0x58c];
    char f59e;                          /* +0x59e */
    char f59f[2];
    char f5a1;                          /* +0x5a1 */
    char f5a2[0x89f - 0x5a2];
    signed char specials[0x1e];         /* +0x89f */
    char f8bd;                          /* +0x8bd */
    signed char f8be[0x1f];             /* +0x8be */
    char f8dd[0xe57 - 0x8dd];
    char fe57[8];                       /* +0xe57 */
    char fe5f;                          /* +0xe5f */
    char fe60;                          /* +0xe60 */
    char fe61[0xea9 - 0xe61];
};
#pragma pack()

extern struct s_ship *ship;
extern struct s_colony *colony;
extern struct s_planet *planet;
extern struct s_star *star;
extern struct s_leader *leaders;
extern struct s_player *player;
extern char *screen_seg;
extern short NUM_SHIPS;
extern short NUM_COLONIES;
extern short NUM_STARS;
extern short PLAYER_NUM;
extern short cur_map_x;
extern short cur_map_y;
extern short current_screen;
extern short council_winner;
extern short global_esc;
extern char settings[553];
extern char save_game_description[370];

void Allocate_New_Ship_Slots(void);
void Set_Colony_Auto_Select_For_Star(short star_id, short player_num, short *planet_id);
void Load_Nebula_Pictures(void);
void Ken_Init(void);
void Harold_Defaults(void);
void Eric_Defaults(void);
void Bill_Default(void);
void Exit_With_Message(char *message);
void Set_Defaults(void);
int Random(int n);
short Random_Planet(short star_id);
void Build_Nonplayer_Ship(short type, short star_id, int a);
void Upgrade_Planet_Guarded_By_Monster(struct s_planet *p, short type);
void Get_Officer_Data_LBX_Name(char *name);
char *Far_Reload_Data(char *file_name, int entry_num, char *base_seg, int start_rec, int num_recs, int record_size);
void Get_Random_Skills(int *special, int *general, short kind, short count, char mix);
short Officer_Skill_Value(short officer);
unsigned long Get_Random_Seed(void);
void Set_Random_Seed(unsigned long n);
void Set_Game_Random_Seed(void);
extern long stardate;
extern short NUM_PLAYERS;
extern char antarans[];
extern unsigned char game_type;
void Init_Players(void);
void Cache_Player_Scientist_Anim(void);
void Allocate_Msg_Slots(void);
void Universe_Generation(short a, short b, short c);
short Generate_Home_Worlds(void);
void Set_Page_Off(void);
void Fill(short x1, short y1, short x2, short y2, short color);
void Toggle_Pages(void);
void Enforce_Planet_Max(short n);
void Set_Black_Hole_Visited_Flags(void);
void Confirm_Planet_And_Star_Index_Link(char *where);
void Advanced_Civilization_Colonies(void);
void Assign_Advanced_Civilization_Starting_Ships(void);
extern unsigned char maps_to_generate;
extern short star_fields_dim[];
void Set_All_Visited_Flags(void);
void Update_Star_Owners(void);
void Draw_Mini_Main_Screen(void);
void _TOGGLE_PAGES(void);
void PFMT(int x, int y, char *format, ...);
void Screen_Flic_Capture(void);
void Make_System_Monsters(void);
void Generate_Wormhole_Links(void);
void Allocate_Adv_Civ_Game_Officers(void);
void Assign_Marooned_Heroes(void);
void Initialize_Black_Hole_Blocks(short d);
void Initialize_Star_In_Nebula_Info(void);
void Harold_Init(void);
void Eric_Init(void);
void Bill_Init(void);
void Allocate_New_Colony_Slots(void);
void Twiddle_Initial_Homeworlds(void);
void Compute_All_Star_Colony_Stuff(void);
void Process_Trade_And_Research_Agreements(void);
void Initialize_Reports(void);
void Init_Surrenders(void);
void Save_Game(short slot);
char Save_Game_Settings(void);
void Save_Moo_Custom_Player_Data(struct s_player *p);
extern char *global_data_seg;
extern char *race_specials[];
extern char *race_names[];
extern char tech_categories[];
struct s_fuel {                         /* 10 bytes */
    char f00[8];
    short range;                        /* +0x08 */
};
extern struct s_fuel fuel[];
char *Far_Reload_Next_Data(char *file_name, int entry_num, char *base_seg, int start_rec, int num_recs, int record_size);
void Copy_Structure(void *dst, void *src, int size);
void Race_Customization(short player_n);
void Push_Block(char *block);
void Pop_Block(char *block);
void Init_NPC_Personalities_Objectives_Themes(void);
void Init_Player_Tech(short player_num);
void Init_Ship_Designs(short player_num);
short Best_Ship_Fuel(short player_num);
void Assign_Home_Star_Names(void);
void Init_Diplomatic_Relations(void);
void Mox_Update(void);
short Crew_Quality(short xp);
void Set_Default_Modem_Settings(void);
void Write_Game_Settings(void);

void Init_Leaders(void);

static void Init_Ships_Array(void)
{
    memset(ship, 0, 500 * sizeof(struct s_ship));
    for (NUM_SHIPS = 0; NUM_SHIPS < 500; NUM_SHIPS++) {
        ship[NUM_SHIPS].status = 5;
        ship[NUM_SHIPS].f65 = -1;
        ship[NUM_SHIPS].f74 = -1;
    }
    NUM_SHIPS = 0;
    Allocate_New_Ship_Slots();
}

static void Make_System_Monsters_Into_Ships(void)
{
    struct s_star *s;
    short i, planet_id;
    int type;
    char done;

    done = 0;
    for (s = &star[NUM_STARS]; s > star;) {
        s--;
        if (s->special == 9) {
            type = Random(5) + 9;
            planet_id = Random_Planet(s - star);
            ship[NUM_SHIPS].f63 = 8;
            Build_Nonplayer_Ship(type, s - star, 0);
            s->special = s->monster;
            s->monster = 0;
            Upgrade_Planet_Guarded_By_Monster(&planet[planet_id], type);
        }
    }
    for (i = 0; i < NUM_STARS && !done; i++) {
        if (star[i].special == 11) {
            ship[NUM_SHIPS].f63 = 8;
            done = 1;
            Build_Nonplayer_Ship(9, i, 0);
        }
    }
}

static void Set_Initial_Colony_Auto_Selects(void)
{
    short i, j;
    short planet_id;

    for (i = 0; i < NUM_STARS; i++) {
        for (j = 0; j < 8; j++)
            star[i].auto_select[j] = -1;
        Set_Colony_Auto_Select_For_Star(i, PLAYER_NUM, &planet_id);
    }
}

static void Init_Colonies_Array(void)
{
    memset(colony, 0, 250 * sizeof(struct s_colony));
    for (NUM_COLONIES = 0; NUM_COLONIES < 250; NUM_COLONIES++) {
        colony[NUM_COLONIES].planet = -1;
        colony[NUM_COLONIES].owner = -1;
        colony[NUM_COLONIES].f04 = -1;
    }
    NUM_COLONIES = 0;
}

void Init_New_Game(short a, short b, short c, short num_players, short e, short f)
{
    short ok;
    short map;
    char captured;

    captured = 0;
    *(int *)&settings[0xda] = Get_Random_Seed();
    Set_Game_Random_Seed();
    stardate = 35000;
    NUM_PLAYERS = num_players;
    Init_Ships_Array();
    Mox_Update();
    Init_Colonies_Array();
    Mox_Update();
    memset(antarans, 0, 0x42);
    map = 0;
    Mox_Update();
    if (game_type != 2)
        PLAYER_NUM = 0;
    Init_Leaders();
    Mox_Update();
    Init_Players();
    Mox_Update();
    Cache_Player_Scientist_Anim();
    Mox_Update();
    Allocate_Msg_Slots();
    Set_Game_Random_Seed();
    *(int *)&settings[0xda] = Get_Random_Seed();
    do {
        Universe_Generation(b, c, a);
        Mox_Update();
        ok = Generate_Home_Worlds();
        Mox_Update();
        if (ok) {
            Set_Page_Off();
            Fill(0, 0, 639, 479, 0);
            Toggle_Pages();
            Enforce_Planet_Max(250);
            Set_Black_Hole_Visited_Flags();
            Confirm_Planet_And_Star_Index_Link("after home world gen");
            if (settings[0xd9] == 2) {
                Advanced_Civilization_Colonies();
                Assign_Advanced_Civilization_Starting_Ships();
            }
        }
        if (map < maps_to_generate) {
            star_fields_dim[0] = 0x21;
            star_fields_dim[1] = 0x1d;
            star_fields_dim[2] = 0x19;
            star_fields_dim[3] = 0x17;
            star_fields_dim[4] = 0x15;
            star_fields_dim[5] = 0x11;
            Set_All_Visited_Flags();
            Update_Star_Owners();
            Set_Page_Off();
            Draw_Mini_Main_Screen();
            _TOGGLE_PAGES();
            PFMT(0, 0x17, "Map:  %d", map);
            captured = 1;
            PFMT(0, 0x18, "Seed: %ld", *(int *)&settings[0xda]);
            ok = 0;
            map++;
            Screen_Flic_Capture();
        }
    } while (!ok);
    if (captured)
        Exit_With_Message("done");
    Mox_Update();
    Make_System_Monsters();
    Mox_Update();
    Make_System_Monsters_Into_Ships();
    Mox_Update();
    Generate_Wormhole_Links();
    Mox_Update();
    if (settings[0xd9] == 2) {
        Allocate_Adv_Civ_Game_Officers();
        Mox_Update();
    }
    Assign_Marooned_Heroes();
    Mox_Update();
    Mox_Update();
    Initialize_Black_Hole_Blocks(0x2d);
    Mox_Update();
    Initialize_Star_In_Nebula_Info();
    Mox_Update();
    cur_map_x = 0;
    cur_map_y = 0;
    current_screen = 0x27;
    council_winner = -1;
    Ken_Init();
    Harold_Defaults();
    Eric_Defaults();
    Bill_Default();
    global_esc = 0;
    Ken_Init();
    Harold_Init();
    Eric_Init();
    Bill_Init();
    Update_Star_Owners();
    Mox_Update();
    Allocate_New_Colony_Slots();
    Mox_Update();
    Twiddle_Initial_Homeworlds();
    Mox_Update();
    Allocate_New_Ship_Slots();
    Mox_Update();
    Compute_All_Star_Colony_Stuff();
    Mox_Update();
    Process_Trade_And_Research_Agreements();
    Mox_Update();
    if (settings[7])
        Set_Initial_Colony_Auto_Selects();
    Mox_Update();
    Initialize_Reports();
    Mox_Update();
    Init_Surrenders();
    Mox_Update();
    Mox_Update();
    Save_Game(9);
    Mox_Update();
    Save_Game_Settings();
    Mox_Update();
    Load_Nebula_Pictures();
    Set_Defaults();
    if (game_type == 0)
        Save_Moo_Custom_Player_Data(player);
    Set_Random_Seed(*(int *)&settings[0xda]);
}

void Init_New_Session(void)
{
    Load_Nebula_Pictures();
    Set_Defaults();
}

void Set_Defaults(void)
{
    cur_map_x = 0;
    cur_map_y = 0;
    current_screen = 39;
    council_winner = -1;
    Ken_Init();
    Harold_Defaults();
    Eric_Defaults();
    Bill_Default();
    global_esc = 0;
}

void Set_Default_Game_Settings(void)
{
    int i;

    memset(settings, 0, sizeof(settings));
    settings[0] = 1;
    settings[1] = 1;
    settings[2] = 1;
    settings[3] = 0;
    settings[4] = 0;
    settings[5] = 1;
    settings[6] = 1;
    settings[7] = 0;
    settings[8] = 1;
    settings[9] = 1;
    settings[10] = 0;
    settings[11] = 1;
    settings[12] = 0;
    settings[13] = 0;
    settings[14] = 0;
    settings[15] = 0;
    settings[17] = 1;
    settings[18] = 50;
    settings[19] = 1;
    settings[20] = 50;
    settings[211] = 1;
    *(short *)&settings[226] = 130;
    settings[21] = -1;
    settings[212] = 0;
    settings[213] = 5;
    settings[214] = 1;
    settings[215] = 1;
    settings[216] = 1;
    settings[217] = 1;
    settings[180] = 0;
    settings[181] = 0;
    settings[182] = 1;
    settings[183] = 0;
    settings[184] = 0;
    *(short *)&settings[224] = 1;
    *(short *)&settings[222] = 2;
    for (i = 0; i < 10; i++)
        save_game_description[i * 37] = 0;
    sprintf(&settings[23], "MOX-%d", clock() % 10);
    Set_Default_Modem_Settings();
    Write_Game_Settings();
}

void Write_Game_Settings(void)
{
    FILE *fp;

    fp = fopen("mox.set", "wb");
    if (fp == NULL)
        Exit_With_Message("Unable to open mox.set");
    fwrite(settings, sizeof(settings), 1, fp);
    fflush(fp);
    fclose(fp);
}

void Init_Players(void)
{
    short i;
    short race;
    short p;
    short ok;
    short j;
    short color;
    signed char *sp;
    char *name;
    short used;

    race_specials[0] = Far_Reload_Data("RACESTUF.LBX", 7, global_data_seg, 0, 1, 0x1f);
    Mox_Update();
    for (i = 1; i < 13; i++) {
        race_specials[i] = Far_Reload_Next_Data("RACESTUF.LBX", 7, global_data_seg, i, 1, 0x1f);
        Mox_Update();
    }
    Mox_Update();
    for (p = 0; p < NUM_PLAYERS; p++) {
        if (player[p].f28 != 100) {
            do {
                ok = 1;
                race = Random(13) - 1;
                for (j = 0; j < p && ok; j++) {
                    if (player[j].race == race)
                        ok = 0;
                }
            } while (!ok);
            player[p].race = race;
            strcpy(player[p].race_name, race_names[race]);
            Copy_Structure(player[p].specials, race_specials[race], 0x1f);
            Copy_Structure(player[p].f8be, race_specials[race], 0x1f);
            Mox_Update();
            Race_Customization(p);
            Mox_Update();
            sp = player[p].specials;
            for (i = 1; i < 10; i++) {
                if (sp[i])
                    sp[i] = tech_categories[0x63 + i * 3 + sp[i]];
                else
                    sp[i] = 0;
                if (player[p].f8be[i])
                    player[p].f8be[i] = tech_categories[0x63 + i * 3 + player[p].f8be[i]];
                else
                    player[p].f8be[i] = 0;
            }
            Mox_Update();
            color = Random(8) - 1;
            do {
                used = 0;
                for (j = 0; j < p; j++) {
                    if (player[j].color == color)
                        used = 1;
                }
                if (used)
                    color = (color + 1) % 8;
            } while (used);
            player[p].color = color;
            Mox_Update();
            Push_Block(screen_seg);
            name = Far_Reload_Next_Data("RACENAME.LBX", 0, screen_seg, (short)(race * 8 + (Random(8) - 1)), 1, 0x14);
            Mox_Update();
            Pop_Block(screen_seg);
            strcpy(player[p].name, name);
        } else {
            Copy_Structure(player[p].f8be, player[p].specials, 0x1f);
        }
    }
    Mox_Update();
    Init_NPC_Personalities_Objectives_Themes();
    Mox_Update();
    for (i = 0; i < NUM_PLAYERS; i++) {
        player[i].f5a1 = -1;
        player[i].f59e = -1;
        player[i].contact[i] = 1;
        player[i].f2d = 0;
        player[i].bc = 50;
        Mox_Update();
        player[i].fe57[i] = 0;
        player[i].fe5f = 0x4f;
        player[i].fe60 = 0;
        player[i].f36 = 0;
        for (j = 0; j < NUM_PLAYERS; j++)
            player[i].f229[j] = stardate;
        Mox_Update();
        Init_Player_Tech(i);
        Mox_Update();
        Init_Ship_Designs(i);
        player[i].f324 = fuel[Best_Ship_Fuel(i)].range;
    }
    player[PLAYER_NUM].contact[PLAYER_NUM] = 1;
    Mox_Update();
    Assign_Home_Star_Names();
    Mox_Update();
    Init_Diplomatic_Relations();
    Mox_Update();
}

void Init_Colony(int colony_id, int planet_id, int owner)
{
    struct s_planet *p;
    int i;

    memset(&colony[colony_id], 0, sizeof(struct s_colony));
    p = &planet[planet_id];
    p->colony = colony_id;
    colony[colony_id].f04 = -1;
    colony[colony_id].planet = planet_id;
    colony[colony_id].owner = owner;
    star[p->star].owners |= 1 << owner;
    for (i = 0; i < 7; i++)
        colony[colony_id].queue[i] = -1;
    colony[colony_id].f12f = 4;
    colony[colony_id].f123 = -1;
}

void Test_Create_Ship(short player_num, short star_id)
{
    short k;
    short i;
    char num[8];
    char q;
    int n;
    struct s_ship *p_ship;

    n = NUM_SHIPS;
    itoa(n, num, 10);
    p_ship = &ship[NUM_SHIPS];
    strcpy(p_ship->name, "Ship No:");
    strcat(ship[NUM_SHIPS].name, num);
    ship[NUM_SHIPS].status = 0;
    ship[NUM_SHIPS].f65 = star_id;
    ship[NUM_SHIPS].f63 = player_num;
    ship[NUM_SHIPS].size = Random(5) - 1;
    ship[NUM_SHIPS].x = star[star_id].x;
    ship[NUM_SHIPS].y = star[star_id].y;
    ship[NUM_SHIPS].crew_xp = Random(121) - 1;
    if (player[player_num].f8bd != 0)
        ship[NUM_SHIPS].crew_xp = ship[NUM_SHIPS].crew_xp > 20 ? ship[NUM_SHIPS].crew_xp : 20;
    q = Crew_Quality(ship[NUM_SHIPS].crew_xp);
    ship[NUM_SHIPS].f12 = 1;
    ship[NUM_SHIPS].f13 = 2;
    ship[NUM_SHIPS].f15 = 1;
    ship[NUM_SHIPS].f16 = 1;
    ship[NUM_SHIPS].f74 = -1;
    ship[NUM_SHIPS].slot[0].tech = 3;
    ship[NUM_SHIPS].slot[0].count = 3;
    ship[NUM_SHIPS].slot[0].f4 = 1;
    ship[NUM_SHIPS].slot[0].f5 = 64;
    ship[NUM_SHIPS].slot[1].tech = 14;
    ship[NUM_SHIPS].slot[1].count = 5;
    ship[NUM_SHIPS].slot[1].f7 = 5;
    ship[NUM_SHIPS].slot[1].f4 = 15;
    ship[NUM_SHIPS].slot[1].f5 = 0;
    ship[NUM_SHIPS].crew = q;
    for (k = 2; k < 8; k++) {
        ship[NUM_SHIPS].slot[k].tech = 0;
        ship[NUM_SHIPS].slot[k].count = 0;
        ship[NUM_SHIPS].slot[k].f4 = 1;
        ship[NUM_SHIPS].slot[k].f5 = 64;
    }
    for (i = 0; i < 5; i++)
        ship[NUM_SHIPS].f17[i] = 0;
    for (i = 0; i < 5; i++)
        ship[NUM_SHIPS].f76[i] = 0;
    ship[NUM_SHIPS].f7b = 0;
    ship[NUM_SHIPS].f7d = 0;
    ship[NUM_SHIPS].f5c = (ship[NUM_SHIPS].size << 3) + (Random(8) - 1);
    NUM_SHIPS++;
}

void Init_Officers(void)
{
}

void Init_Leaders(void)
{
    char name[20];
    short i;

    Get_Officer_Data_LBX_Name(name);
    memcpy(leaders, Far_Reload_Data(name, 0, screen_seg, 0, 67, 59), 67 * sizeof(struct s_leader));
    for (i = 0; i < 67; i++) {
        if (i == 41) {
            Get_Random_Skills(&leaders[i].special, &leaders[i].general, 2, 5, 1);
        } else if (i == 52) {
            Get_Random_Skills(&leaders[i].special, &leaders[i].general, 1, 5, 1);
        } else if (i == 65) {
            leaders[i].f2e = Random(102) - 1;
            leaders[i].f2f = Random(102) + 101;
        }
        leaders[i].skill_value = Officer_Skill_Value(i);
        Mox_Update();
    }
}
