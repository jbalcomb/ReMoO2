/* REPORT.C - turn reports (Master of Orion II 1.31, D:\MOX\OTHERS\REPORT.C). Draft reconstructed from
   ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <string.h>

#pragma pack(1)
struct s_star {                         /* 113 bytes */
    char f00[0x28];
    signed char special;                /* +0x28 */
    char f29[0x34 - 0x29];
    unsigned char f34;                  /* +0x34 */
    unsigned char f35;                  /* +0x35 */
    char f36;
    signed char f37;                    /* +0x37 */
    unsigned char explored;             /* +0x38 */
    char f39[0x4a - 0x39];
    short planets[5];                   /* +0x4a */
    char f54[0x71 - 0x54];
};
struct s_planet {                       /* 17 bytes */
    short colony;                       /* +0x00 */
    unsigned char star;                 /* +0x02 */
    unsigned char orbit;                /* +0x03 (ours) */
    char f04[0x11 - 4];
};
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01;
    short planet;                       /* +0x02 */
    char f04[2];
    char outpost;                       /* +0x06 */
    char f07[3];
    unsigned char n_pop;                /* +0x0a */
    char f0b;
    unsigned int pop[42];               /* +0x0c */
    char fb4[0x115 - 0xb4];
    short queue[7];                     /* +0x115 */
    char f123[0x12f - 0x123];
    unsigned char f12f;                 /* +0x12f */
    char f130[0x141 - 0x130];
    unsigned char base;                 /* +0x141 (ours) */
    char f142[0x169 - 0x142];
};
struct s_ship {                         /* 129 bytes */
    char f00[0x11];
    unsigned char type;                 /* +0x11 */
    char f12[0x63 - 0x12];
    signed char owner;                  /* +0x63 */
    signed char status;                 /* +0x64 */
    short location;                     /* +0x65 */
    char f67[0x6d - 0x67];
    unsigned char eta;                  /* +0x6d (ours) */
    char f6e[0x80 - 0x6e];
    char f80;                           /* +0x80 */
};
struct s_player {                       /* 3753 bytes */
    char f00[0x28];
    unsigned char f28;                  /* +0x28 */
    char f29[0x30 - 0x29];
    char breakthrough;                  /* +0x30 (ours) */
    char f31;
    int bc;                             /* +0x32 */
    char f36[0xc4 - 0x36];
    unsigned char field_status[0x155 - 0xc4];   /* +0xc4 (ours) */
    unsigned char f155;                 /* +0x155 */
    char f156[0x321 - 0x156];
    unsigned char research_field;       /* +0x321 (ours) */
    char f322[0x5a1 - 0x322];
    signed char officer_for_hire;       /* +0x5a1 (ours) */
    char f5a2[0x657 - 0x5a2];
    unsigned char f657[8];              /* +0x657 */
    char f65f[0x8ba - 0x65f];
    char f8ba;                          /* +0x8ba */
    char f8bb[0x8dd - 0x8bb];
    char f8dd;                          /* +0x8dd */
    char f8de[0xe60 - 0x8de];
    unsigned char fe60;                 /* +0xe60 */
    char fe61[0xea9 - 0xe61];
};
struct s_report {                       /* 19 bytes */
    char type;                          /* +0x00 */
    short player;                       /* +0x01 */
    char f03;                           /* +0x03 */
    char f04;
    unsigned char f05;                  /* +0x05 */
    short f06;                          /* +0x06 */
    char f08[0x13 - 8];
};
struct s_antarans {
    char f00[0x3d];
    int f3d;                            /* +0x3d */
    char f41;                           /* +0x41 */
};
#pragma pack()

static char *your_spy_steals_fmt;
static char *enemy_spy_destroys_fmt;
static char *really_trash_colony_base_fmt;
static char *colonize_preselected_planet_fmt;
static char *enemy_spy_steals_fmt;
static char *outpost_preselected_planet_fmt;
static char *your_spy_destroys_fmt;
static char *you_framed_fmt;

extern struct s_star *star;
extern struct s_planet *planet;
extern struct s_colony *colony;
extern struct s_ship *ship;
struct s_tech_app_rp {                  /* 13 bytes */
    char *name;
    char f4[9];
};
extern struct s_tech_app_rp technology_applications[];
struct s_building_rp {                  /* 19 bytes */
    char *name;
    char f4[4];
    int cost;                           /* +0x08 */
    char fc[0x13 - 0xc];
};
extern struct s_building_rp buildings[];
char *Get_Planet_Name(short planet_id);
short Test_Bit_Field(char *bits, short bit);
void Set_Bit_Field(char *bits, short bit);
short Colony_Ship_Auto_Colonization(struct s_ship *s);
short New_Colony_Selection_Popup(short star_num, char using_colony_ship);
short New_Outpost_Selection_Popup(short star_num);
char Confirmation_Box(char *text);
char Can_Change_Star_Name(short star_num);
short Star_Name_Popup_Screen_Center_X(void);
short Star_Name_Popup_Screen_Center_Y(void);
char Change_Star_Name_Popup(short x, short y, short star_num, char remap);
void Clear_Auto_Colonization_Flag(struct s_ship *s);
void Make_New_Colony(short planet_id, short player_num);
void Make_New_Outpost(short planet_id, short player_num);
void Remove_Building(short colony_num, short building);
void Kill_Ship(short ship_num);
void Update_Ship_Icons_In_Between_Turns(void);
short Star_N_Colonizable_Planets_For_Player(struct s_star *s, short player_num);
extern struct s_player *player;
extern short NUM_SHIPS;
extern short NUM_PLAYERS;
extern short NUM_STARS;
void New_System_Discovery_Popup(short star_id, short special);
void Mox_Update(void);
extern int stardate;
extern struct s_antarans antarans;
extern short PLAYER_NUM;
int Random(int n);
void Main_Antaran_Room_Screen(short a);
void Play_Antarans_Attack_Flic(void);
char Star_Has_Relocation(short star_id, int player_num);
short Relocation(short star_id, int player_num);
void Ships_Try_To_Move_To(short *ids, short dest, char *result);
void Make_Ships_Move_To(short *ids, short dest, char *result);
void Do_Player_Colony_Calculations(short player_num);
char Diplomacy_Message_Is_Interactive(short msg);
void Net_Request_AI_Diplomacy(signed char p);
char Net_May_Begin_AI_Diplomacy(void);
void Net_End_AI_Diplomacy(void);
void Npc_Diplomacy_Screen(short player_num, char a);
extern unsigned char game_type;
extern short NUM_COLONIES;
struct s_msg_rp {                       /* 18 bytes */
    unsigned char type;                 /* +0x00 */
    char f1;
    char f2;                            /* +0x02 (type 9: short with +3) */
    unsigned char f3;                   /* +0x03 */
    char f4[3];
    char f7;                            /* +0x07 */
    char f8[0x12 - 8];
};
extern struct s_msg_rp msgs[];
short N_Msgs_For_Player(short player_num);
short First_Msg_For_Player(short player_num);
extern unsigned char settings[];
extern short current_screen;
extern short return_screen;
extern short global_esc;
extern short screen_data[];
void Remove_Box_Check(void);
char Random_New_Officer_Popup(short player_num);
short Calculate_Officer_Cost(short player_num, short officer);
void Set_Officer_To_Player(short officer, short player_num, char hired);
void Do_Player_Colony_Calculations(short player_num);
void Show_Off_Stolen_Tech(short tech, short player_num);
void sprintf_report(char *buf, struct s_report *r);
void Message_Box(char *text);
void Colony_Screen(void);

char something_interesting_happened[8];
struct s_report reports[50];
short n_reports;
char done_colonize_check[9];
char done_player_reports;
unsigned char displayed_gnn;
char displayed_msgs;

void Tech_Select(void);
void Setup_Evolutionary_Upgrade(short player_num);
short Check_For_Event_Message(void);
void Check_For_Event(void);
char Display_Report_Aux(short player_num, char go);
static char Colonization(short player_num, char go);
char Officer_Made_Level_Report(short player_num, char go);
static char Has_Msg(short player_num, char go);
static char Explored_New_Star(short player_num, char display);
static void Redirect_Newly_Built_Ships(short player_num);
void Do_Autosave(void);
static char Star_Has_Special_For_Player(struct s_star *s, int player_num);

/* Explored_New_Star sits before Has_Officer_For_Hire in the binary; it is written after it so that it shares
   Has_Officer_For_Hire's epilogue (PLAYBOOK: epilogue-merge direction). */

char *Load_Report_Strings(char *buf)
{
    your_spy_steals_fmt = buf;
    buf += strlen(buf) + 1;
    your_spy_destroys_fmt = buf;
    buf += strlen(buf) + 1;
    you_framed_fmt = buf;
    buf += strlen(buf) + 1;
    enemy_spy_steals_fmt = buf;
    buf += strlen(buf) + 1;
    enemy_spy_destroys_fmt = buf;
    buf += strlen(buf) + 1;
    really_trash_colony_base_fmt = buf;
    buf += strlen(buf) + 1;
    colonize_preselected_planet_fmt = buf;
    buf += strlen(buf) + 1;
    outpost_preselected_planet_fmt = buf;
    buf += strlen(buf) + 1;
    return buf;
}

void sprintf_report(char *buf, struct s_report *r)
{
    switch (r->type) {
    case 1:
        switch (r->f03) {
        case 0:
            buf += sprintf(buf, your_spy_steals_fmt, technology_applications[r->f06].name, (char *)&player[r->f05] + 0x15);
            break;
        case 1:
            buf += sprintf(buf, your_spy_destroys_fmt, (char *)&player[r->f05] + 0x15,
                           buildings[((unsigned char *)&r->f06)[1]].name, Get_Planet_Name(*(unsigned char *)&r->f06));
            break;
        }
        if ((signed char)r->f04 != -1)
            sprintf(buf, you_framed_fmt, (char *)&player[(signed char)r->f04] + 0x15);
        break;
    case 2:
        switch (r->f03) {
        case 0:
            sprintf(buf, enemy_spy_steals_fmt, (char *)&player[*(short *)&r->f04] + 0x15, technology_applications[r->f06].name);
            break;
        case 1:
            sprintf(buf, enemy_spy_destroys_fmt, (char *)&player[*(short *)&r->f04] + 0x15,
                    buildings[((unsigned char *)&r->f06)[1]].name, Get_Planet_Name(*(unsigned char *)&r->f06));
            break;
        }
        break;
    }
}

void Client_Initialize_Reports(void)
{
    memset(done_colonize_check, 0, 9);
    done_player_reports = 0;
    displayed_msgs = 0;
    displayed_gnn = 0;
    antarans.f41 = 0;
}

void Initialize_Reports(void)
{
    memset(something_interesting_happened, 0, 8);
    n_reports = 0;
    memset(done_colonize_check, 0, 9);
    done_player_reports = 0;
    displayed_msgs = 0;
    displayed_gnn = 0;
    antarans.f41 = 0;
}

void Add_Report(struct s_report *r)
{
    if (n_reports < 50)
    {
        reports[n_reports] = *r;
        n_reports++;
    }
}

signed char Draw_Special(struct s_star *s, short player_num)
{
    signed char sp;
    char r;
    short owner;

    sp = s->special;
    r = 0;
    if (sp >= 50) {
        owner = sp % 10;
        if (sp >= 90)
            r = 10;
        else if (sp >= 80)
            r = 8;
        else if (sp >= 70)
            r = 7;
        else if (sp >= 60)
            r = 3;
        else
            r = 2;
        if (owner != player_num && r != 10)
            return 0;
    } else {
        switch (sp) {
        case 0:
        case 4:
        case 5:
        case 6:
        case 10:
        case 11:
            r = sp;
            break;
        case 1:
            break;
        case 2:
            break;
        case 7:
            break;
        case 9:
            break;
        }
    }
    return r;
}

static char Star_Has_Special_For_Player(struct s_star *s, int player_num)
{
    signed char sp;
    char r;

    sp = s->special;
    r = 0;
    if (sp >= 50 && (short)(sp % 10) == player_num)
        r = 1;
    return r;
}

static char Set_Initial_Tech(short player_num, char select)
{
    char r;

    r = 0;
    if (stardate > 35000 && player[player_num].field_status[player[player_num].research_field] == 3
        && player[player_num].research_field == 0) {
        if (select)
            Tech_Select();
        r = 2;
    }
    return r;
}

static char Explored_New_Star(short player_num, char display)
{
    struct s_star *s;
    char special;

    s = &star[NUM_STARS];
    for (;;) {
        if (s <= star)
            return 0;
        s--;
        special = Star_Has_Special_For_Player(s, player_num);
        if (((s->f34 >> player_num) & 1) || special)
            break;
    }
    if (player[player_num].f8ba && !special) {
        s->f34 &= ~(1 << player_num);
        return 0;
    }
    if (display) {
        Remove_Box_Check();
        New_System_Discovery_Popup(s - star, Draw_Special(s, player_num));
        s->f34 &= ~(1 << player_num);
        if (special) {
            s->special = 0;
        }
    }
    return 1;
}

struct s_colony *Player_Colony_Base_At_Star(short player_num, short star_id)
{
    short i, p, c;

    for (i = 5; i > 0;) {
        i--;
        p = star[star_id].planets[i];
        if (p != -1) {
            c = planet[p].colony;
            if (c != -1) {
                struct s_colony *cp;

                cp = &colony[c];
                if (cp->owner == player_num && cp->base > 0)
                    return cp;
            }
        }
    }
    return 0;
}

struct s_ship *Player_Ship_Type_At_Star(short player_num, short type, short location, char any)
{
    struct s_ship *s;

    for (s = &ship[NUM_SHIPS]; s > ship;) {
        s--;
        if (type == s->type && player_num == s->owner && location == s->location && s->status < 5
            && (any || s->f80 == 0))
            return s;
    }
    return 0;
}

static char Colonization(short player_num, char go)
{
    unsigned char mask;
    struct s_ship *cship;
    struct s_colony *base;
    char colony_mode;
    short s;
    struct s_ship *oship;

    for (s = NUM_STARS; s > 0;) {
        char has_ship;

        s--;
        if (star[s].f37 != player_num || Test_Bit_Field(done_colonize_check, s))
            continue;
        base = Player_Colony_Base_At_Star(player_num, s);
        cship = Player_Ship_Type_At_Star(player_num, 1, s, 0);
        oship = Player_Ship_Type_At_Star(player_num, 4, s, 0);
        has_ship = cship || oship;
        if (base || (has_ship && !((star[s].f35 >> player_num) & 1))) {
            if (go) {
                mask = 1 << player_num;
                do {
                    short planet_id;
                    int trash;
                    char col_buf[200];

                    Remove_Box_Check();
                    colony_mode = 0;
                    if (base || (cship && !oship)) {
                        colony_mode = 1;
                        if (base || Colony_Ship_Auto_Colonization(cship) == -1)
                            planet_id = New_Colony_Selection_Popup(s, base == 0);
                        else if (planet[planet_id = Colony_Ship_Auto_Colonization(cship)].colony != -1)
                            planet_id = New_Colony_Selection_Popup(s, base == 0);
                        else {
                            sprintf(col_buf, colonize_preselected_planet_fmt, Get_Planet_Name(planet_id));
                            if (!Confirmation_Box(col_buf))
                                planet_id = -1;
                            else if (Can_Change_Star_Name(s) && !settings[6])
                                Change_Star_Name_Popup(Star_Name_Popup_Screen_Center_X(), Star_Name_Popup_Screen_Center_Y(),
                                                       s, 0);
                        }
                        while (base && planet_id < 0) {
                            char trash_buf[100];

                            trash = buildings[11].cost / 2;
                            sprintf(trash_buf, really_trash_colony_base_fmt, trash);
                            if (Confirmation_Box(trash_buf)) {
                                while (base) {
                                    player[player_num].bc += trash;
                                    base->base = 0;
                                    base = Player_Colony_Base_At_Star(player_num, s);
                                }
                            } else
                                planet_id = New_Colony_Selection_Popup(s, base == 0);
                        }
                    } else {
                        if ((planet_id = Colony_Ship_Auto_Colonization(oship)) == -1)
                            planet_id = New_Outpost_Selection_Popup(s);
                        else if (planet[planet_id].colony != -1)
                            planet_id = New_Outpost_Selection_Popup(s);
                        else {
                            char out_buf[200];

                            sprintf(out_buf, outpost_preselected_planet_fmt, Get_Planet_Name(planet_id));
                            if (!Confirmation_Box(out_buf))
                                planet_id = -1;
                            else if (Can_Change_Star_Name(s) && !settings[6])
                                Change_Star_Name_Popup(Star_Name_Popup_Screen_Center_X(), Star_Name_Popup_Screen_Center_Y(),
                                                       s, 0);
                        }
                    }
                    if (cship)
                        Clear_Auto_Colonization_Flag(cship);
                    if (oship)
                        Clear_Auto_Colonization_Flag(oship);
                    if (planet_id < 0) {
                        Set_Bit_Field(done_colonize_check, s);
                        star[s].f35 |= mask;
                    } else if (colony_mode) {
                        Make_New_Colony(planet_id, player_num);
                        if (base) {
                            Remove_Building(base - colony, 11);
                            base = Player_Colony_Base_At_Star(player_num, s);
                        } else {
                            Kill_Ship(cship - ship);
                            Update_Ship_Icons_In_Between_Turns();
                        }
                        if (!Star_N_Colonizable_Planets_For_Player(&star[s], player_num)) {
                            Set_Bit_Field(done_colonize_check, s);
                            while (base) {
                                trash = buildings[11].cost / 2;
                                player[player_num].bc += trash;
                                base->base = 0;
                                base = Player_Colony_Base_At_Star(player_num, s);
                            }
                        }
                        if (settings[6]) {
                            current_screen = 0x21;
                            return_screen = 0x27;
                            global_esc = 1;
                            screen_data[0] = planet[planet_id].star;
                            screen_data[1] = planet[planet_id].orbit;
                            return 3;
                        }
                        return 1;
                    } else {
                        Make_New_Outpost(planet_id, player_num);
                        Kill_Ship(oship - ship);
                        Update_Ship_Icons_In_Between_Turns();
                    }
                } while (base);
            }
            return 1;
        }
        Set_Bit_Field(done_colonize_check, s);
    }
    return 0;
}

static char Empty_Colony_Queue(short player_num, char go)
{
    struct s_colony *c;

    for (c = &colony[NUM_COLONIES]; c > colony;) {
        c--;
        if (c->owner == player_num && c->outpost == 0 && c->queue[0] == -1) {
            if (go) {
                Remove_Box_Check();
                current_screen = 1;
                return_screen = 0x27;
                global_esc = 1;
                screen_data[0] = planet[c->planet].star;
                screen_data[1] = planet[c->planet].orbit;
            }
            return 3;
        }
    }
    return 0;
}

static char Need_To_Set_Occupation_Policy(short player_num, char go)
{
    struct s_colony *c;
    short st;
    short orb;
    unsigned int *p;

    for (c = &colony[NUM_COLONIES]; c > colony;) {
        c--;
        if (c->owner == player_num && c->f12f == 4) {
            for (p = &c->pop[c->n_pop]; p > c->pop;) {
                p--;
                if (*p & 0x400) {
                    if (go) {
                        Remove_Box_Check();
                        current_screen = 1;
                        screen_data[0] = st = planet[c->planet].star;
                        return_screen = 0x27;
                        screen_data[1] = orb = planet[c->planet].orbit;
                        Colony_Screen();
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}


static char Has_Msg(short player_num, char go)
{
    char r;

    r = 0;
    if (!((displayed_msgs >> player_num) & 1) && N_Msgs_For_Player(player_num) > 0 && settings[0]) {
        char found;
        int first;
        int n;

        n = N_Msgs_For_Player(player_num);
        first = First_Msg_For_Player(player_num);
        found = 0;
        do {
            struct s_msg_rp *p;

            n--;
            p = &msgs[first + n];
            switch (p->type) {
            case 0:
                switch (p->f3) {
                case 4:
                case 9:
                    found = 1;
                    break;
                case 6:
                case 7:
                case 8:
                    break;
                default:
                    found = !settings[0xc];
                    break;
                }
                break;
            case 9:
                if (*(short *)&p->f2 != -1 && p->f7)
                    found = 1;
                break;
            case 4:
            case 5:
            case 7:
                found = 1;
                break;
            case 0x11:
                if (p->f3 != PLAYER_NUM && p->f3 != PLAYER_NUM)
                    found = !settings[0xc];
                break;
            default:
                found = !settings[0xc];
                break;
            case 8:
            case 0x10:
                break;
            }
        } while (n != 0 && !found);
        if (found) {
            r = 4;
            if (go) {
                current_screen = 0x28;
                return_screen = 0x27;
                global_esc = 1;
                displayed_msgs |= 1 << player_num;
            }
        }
    }
    return r;
}

static char Has_Officer_For_Hire(short player_num, char go)
{
    char r;
    int cost;
    int officer;
    unsigned char hired;

    officer = player[player_num].officer_for_hire;
    r = 0;
    if (officer != -1) {
        r = 1;
        if (go) {
            hired = Random_New_Officer_Popup(player_num);
            cost = Calculate_Officer_Cost(player_num, officer);
            Set_Officer_To_Player(officer, player_num, hired);
            if (hired) {
                player[player_num].bc -= cost;
                Do_Player_Colony_Calculations(player_num);
            }
            player[player_num].officer_for_hire = -1;
        }
    }
    return r;
}

static char Has_Research_Breakthrough(short player_num, char select)
{
    char r;

    r = 0;
    if (player[player_num].breakthrough) {
        r = 1;
        if (select) {
            Tech_Select();
            r = 2;
            player[player_num].breakthrough = 0;
        }
    }
    return r;
}

static char Has_Evolutionary_Upgrade(short player_num, char select)
{
    char r;

    r = 0;
    if (player[player_num].f155 == 3 && player[player_num].f8dd == 0) {
        r = 1;
        if (select)
            Setup_Evolutionary_Upgrade(player_num);
    }
    return r;
}

static char Has_Report(short player_num, char go)
{
    short i;
    char sub;
    char type;
    char buf[200];
    char found;
    char done;

    found = 0;
    for (i = 0; i < n_reports; i++) {
        if (player_num == reports[i].player) {
            found = 1;
            if (go) {
                done = 0;
                type = reports[i].type;
                if (type == 1) {
                    sub = reports[i].f03;
                    if (sub == 0) {
                        Remove_Box_Check();
                        found = 2;
                        Show_Off_Stolen_Tech(reports[i].f06, reports[i].f05);
                        done = 1;
                    }
                }
                if (!done) {
                    sprintf_report(buf, &reports[i]);
                    Message_Box(buf);
                }
                reports[i].player = -1;
            }
        }
    }
    return found;
}

static char Has_Diplomacy_Messages(short player_num, char display)
{
    int i;
    char r;

    r = 0;
    for (i = 0; i < NUM_PLAYERS; i++) {
        if (i != player_num && !((player[player_num].fe60 >> i) & 1) && player[i].f657[player_num] != 0) {
            r = 5;
            if (display) {
                if ((game_type == 2 || game_type == 3)
                    && Diplomacy_Message_Is_Interactive(player[i].f657[player_num])) {
                    Net_Request_AI_Diplomacy(i);
                    while (!Net_May_Begin_AI_Diplomacy())
                        Mox_Update();
                    Npc_Diplomacy_Screen(i, 0);
                    player[i].f657[player_num] = 0;
                    Net_End_AI_Diplomacy();
                } else {
                    Npc_Diplomacy_Screen(i, 0);
                    player[i].f657[player_num] = 0;
                }
            }
        }
    }
    return r;
}

static char Has_GNN(short player_num, char select)
{
    char r;

    r = 0;
    if (!((displayed_gnn >> player_num) & 1) && Check_For_Event_Message()) {
        r = 7;
        if (select) {
            Check_For_Event();
            displayed_gnn |= 1 << player_num;
        }
    }
    return r;
}

static char Antarans(short unused, char display)
{
    struct s_ship *s;
    int dest, best;
    char r;

    r = 0;
    if (stardate - 1 == antarans.f3d && !((antarans.f41 >> PLAYER_NUM) & 1)) {
        r = 6;
        if (display) {
            dest = -1;
            best = 0;
            for (s = &ship[NUM_SHIPS]; s > ship;) {
                s--;
                if (s->owner == 8 && s->status == 1 && best < s->eta) {
                    dest = s->location - 500;
                    best = s->eta;
                }
            }
            if (dest != -1 && ((star[dest].explored >> PLAYER_NUM) & 1) && Random(10) <= 4)
                Main_Antaran_Room_Screen(antarans.f3d < 35000);
            else {
                Play_Antarans_Attack_Flic();
                r = 1;
            }
            antarans.f41 |= 1 << PLAYER_NUM;
        }
    }
    return r;
}

char Display_Report_Aux(short player_num, char go)
{
    char r;

    if ((done_player_reports >> player_num) & 1 || stardate == 35000)
        r = 0;
    else {
        r = Antarans(player_num, go);
        if (!r) {
            r = Has_GNN(player_num, go);
            if (!r && !(r = Set_Initial_Tech(player_num, go))
                && !(r = Has_Research_Breakthrough(player_num, go)) && !(r = Has_Evolutionary_Upgrade(player_num, go))
                && !(r = Has_Officer_For_Hire(player_num, go)) && !(r = Colonization(player_num, go))
                && !(r = Explored_New_Star(player_num, go)) && !(r = Officer_Made_Level_Report(player_num, go))
                && !(r = Has_Report(player_num, go)) && !(r = Has_Diplomacy_Messages(player_num, go))
                && !(r = Has_Msg(player_num, go)) && !(r = Empty_Colony_Queue(player_num, go)))
                r = Need_To_Set_Occupation_Policy(player_num, go);
        }
        if (!r)
            done_player_reports |= 1 << player_num;
    }
    return r;
}

void Display_Report(short player_num)
{
    Display_Report_Aux(player_num, 1);
}

static void Redirect_Newly_Built_Ships(short player_num)
{
    struct s_ship *s;
    short ids[2];
    char result[16];
    char changed;
    int loc, pn, dest;

    changed = 0;
    for (s = &ship[NUM_SHIPS]; s > ship;) {
        s--;
        if (s->owner == player_num && s->f80 != 0) {
            s->f80 = 0;
            changed = 1;
            if (s->status == 0) {
                loc = s->location;
                pn = player_num;
                if (Star_Has_Relocation(loc, pn)) {
                    dest = Relocation(loc, pn);
                    ids[0] = s - ship;
                    ids[1] = -1;
                    Ships_Try_To_Move_To(ids, dest, result);
                    if (result[5])
                        Make_Ships_Move_To(ids, dest, result);
                }
            }
        }
    }
    if (changed)
        Do_Player_Colony_Calculations(player_num);
}

char Must_Display_Reports(short player_num)
{
    char r;

    if (player[player_num].f28 != 100)
        r = 0;
    else
        r = Display_Report_Aux(player_num, 0);
    if (!r)
        Redirect_Newly_Built_Ships(player_num);
    if (!r) {
        switch (game_type) {
        case 2:
        case 3:
            Do_Autosave();
            break;
        }
    }
    return r;
}
