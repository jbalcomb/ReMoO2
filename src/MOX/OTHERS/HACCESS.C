/* HACCESS.C - small accessors for designs, ships, ship stacks / icons, stars, planets and colonies (Master of
   Orion II 1.31, D:\MOX\OTHERS\HACCESS.C). Reconstructed from ORION2.EXE; function names are Simtex's (debug info),
   record layouts and member / parameter / local names are ours. The routines are in the original's order (mostly
   alphabetical); Watcom moves a few small ones in front of the routine they tail-call (Fleet_Movement_Owner ->
   Ship_Stack_Owner -> Ship_Owner) and merges identical bodies (Ship_Stack_Location / Ship_Stack_Star_Id,
   Star_Player_Color / Star_Player_Palette_Color share one address). Calls to some routines promote their short
   arguments (cwde): those are declared without parameter lists, as the original's header did. */

#include <stdio.h>
#include <string.h>

#pragma pack(1)
struct s_design_weapon {                /* 8 bytes */
    short weapon;                       /* +0 */
    unsigned char count;                /* +2 */
    char f3;
    unsigned char arc;                  /* +4 */
    short specials;                     /* +5 */
    unsigned char ammo;                 /* +7 */
};

struct s_design {                       /* 99 bytes */
    char name[16];                      /* +0x00 */
    unsigned char size;                 /* +0x10 */
    char f11;
    unsigned char shield;               /* +0x12 */
    unsigned char drive;                /* +0x13 */
    char f14;
    unsigned char computer;             /* +0x15 */
    unsigned char armor;                /* +0x16 */
    char f17[5];
    struct s_design_weapon weapons[8];  /* +0x1c */
    unsigned char picture;              /* +0x5c */
    char f5d;
    unsigned char cost;                 /* +0x5e */
    char f5f[4];
};

struct s_player {                       /* 3753 bytes */
    char f000[0x15];
    char race_name[0x26 - 0x15];        /* +0x15 */
    unsigned char color;                /* +0x26 */
    char f027[0x117 - 0x27];
    char tech_app[0x326 - 0x117];       /* +0x117: 3 = known */
    struct s_design designs[6];         /* +0x326 */
    char f578[0xea9 - 0x578];
};

struct s_star {                         /* 113 bytes */
    char name[0x14];                    /* +0x00 */
    signed char owner;                  /* +0x14 */
    char f15[2];
    signed char last_selected[8];       /* +0x17: planet slot per player */
    char f1f[0x2a - 0x1f];
    unsigned char visited;              /* +0x2a: bit per player */
    char f2b[0x4a - 0x2b];
    short planets[5];                   /* +0x4a */
    short relocation[8];                /* +0x54 */
    char f64[0x71 - 0x64];
};

struct s_planet {                       /* 17 bytes */
    short colony;                       /* +0 */
    unsigned char star;                 /* +2 */
    unsigned char orbit;                /* +3 */
    unsigned char type;                 /* +4 */
    char f5[17 - 5];
};

struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0 */
    char f1;
    short planet;                       /* +2 */
    char f4[2];
    char outpost;                       /* +6 */
    char f7[0x169 - 7];
};

struct s_ship {                         /* 129 bytes */
    char f00[0x11];
    unsigned char type;                 /* +0x11 */
    char f12[0x63 - 0x12];
    signed char owner;                  /* +0x63 */
    signed char status;                 /* +0x64 */
    short dest;                         /* +0x65 */
    short x;                            /* +0x67 */
    short y;                            /* +0x69 */
    char f6b[0x81 - 0x6b];
};

struct s_ship_node {                    /* 5 bytes */
    short ship_id;                      /* +0 */
    short next;                         /* +2 */
    char selected;                      /* +4 */
};

struct s_fleet_movement_icon {          /* 9 bytes */
    char f0[7];
    short stack;                        /* +7 */
};

struct s_ship_icon {                    /* 12 bytes */
    short f0;
    short node;                         /* +2 */
    char f4[8];
};

struct s_system_display_ship {          /* 12 bytes */
    char f0[6];
    short node;                         /* +6 */
    char f8[4];
};

struct s_hotseat_fleet_box {            /* 8 bytes */
    char f0[6];
    short ship_id;                      /* +6 */
};

struct s_weapons {                      /* 28 bytes, TECHDATA.C */
    char f00[10];
    short tech_app;                     /* +10 */
    char f0c[16];
};

struct s_fleet_box {
    char f00[12];
    short count;                        /* +12 */
};

struct s_saved_boxes {
    char f0[6];
    short x;                            /* +6 */
    char flag;                          /* +8 */
};

struct s_move_info {                    /* Ships_Try_To_Move_To's result */
    char f0[4];
    unsigned char turns;                /* +4 */
    char reachable;                     /* +5 */
    char f6[10];
};
#pragma pack()

extern char temp_string[];
extern struct s_player *player;
extern struct s_star *star;
extern struct s_planet *planet;
extern struct s_colony *colony;
extern struct s_ship *ship;
extern struct s_ship_node ship_node[];
extern struct s_fleet_movement_icon fleet_movement_icon[];
extern struct s_ship_icon ship_icon[];
extern struct s_system_display_ship system_display_ships[];
extern struct s_hotseat_fleet_box hotseat_fleet_box[];
extern struct s_weapons weapons[];
extern struct s_fleet_box fleet_box;
extern struct s_saved_boxes saved_boxes;
extern short box_off_flag[];
extern short ship_stack_start[];
extern short ship_stack_count;
extern short ship_icon_count;
extern short fleet_box_ship_stack;
extern char fleet_box_ship_ids[];
extern char fleet_icon_selection_status[];
extern char *roman_numeral[];
extern char *race_names[];
extern short NUM_STARS;
extern short NUM_SHIPS;
extern short PLAYER_NUM;
extern short planet_count;
extern long stardate;
extern unsigned char __based(__segname("_CODE")) main_palette_player_colors[];

void Set_Bit_Field(void *field, int bit);
short Test_Bit_Field(void *field, int bit);
void Exit_With_Message(char *string);
char Planet_Number();
char *H_Message();
char Player_Has_Colony();
short Absolute_Location();
char Can_Order_Ship(struct s_ship *s);
short Moveable_Box_Selected(short box);
void Vanish_Fleet_Movement_Box(void);
void Update_Ship_Icons_In_Between_Turns();
short Get_Design_Structure(struct s_design design);
void Ships_Try_To_Move_To();

static void Do_Get_Planet_Name();
short Ship_Owner();
void Race_Name();
void Set_Colony_Auto_Select_For_Star();
short Ship_Stack_From_Saved_Array(void);
short Ship_Stack_From_Ship_Id();
short Ship_Stack_Owner(short stack);
short System_Ship_Scanned_To_Ship_Id(short node);

char *Design_Name(short player_num, short design)
{
    strcpy(temp_string, " ");
    strcpy(temp_string, player[player_num].designs[design].name);
    return temp_string;
}

char *Get_Planet_Name(short planet_id)
{
    Do_Get_Planet_Name(planet_id, temp_string, 1);
    return temp_string;
}

char *Get_Planet_Name_No_Prime(short planet_id)
{
    Do_Get_Planet_Name(planet_id, temp_string, 0);
    return temp_string;
}

void Build_Saved_Ship_Array(void)
{
    short i;
    short stack;
    short ship_id;
    short j;

    for (j = 0; j < 63; j++) {
        fleet_box_ship_ids[j] = 0;
    }
    if (ship_stack_count > 0) {
        for (i = 0; i < fleet_box.count; i++) {
            stack = fleet_movement_icon[i].stack;
            ship_id = ship_node[stack].ship_id;
            Set_Bit_Field(fleet_box_ship_ids, ship_id);
        }
    }
}

short Button_Ship_Node_Ptr(short icon)
{
    return ship_icon[icon].node;
}

void Clear_All_Star_Relocations(short player_num)
{
    short i;
    char has;

    for (i = 0; i < NUM_STARS; i++) {
        has = star[i].relocation[player_num] != -1;
        if (has) {
            star[i].relocation[player_num] = -1;
        }
    }
}

void Clear_Fleet_Box_Selected_Ship_Status(void)
{
    short i;

    for (i = 0; i < 63; i++) {
        fleet_icon_selection_status[i] = 0;
    }
}

void Clear_Star_Relocation(short star_id, short player_num)
{
    star[star_id].relocation[player_num] = -1;
}

short Colony_Player_Color(short colony_id)
{
    return main_palette_player_colors[player[colony[colony_id].owner].color];
}

short Colony_Player_Palette_Color(short colony_id)
{
    unsigned char owner;

    owner = colony[colony_id].owner;
    return main_palette_player_colors[player[owner].color];
}

char Design_Armor(short player_num, short design)
{
    return player[player_num].designs[design].armor;
}

char Design_Computer(short player_num, short design)
{
    return player[player_num].designs[design].computer;
}

char Design_Cost(short player_num, short design)
{
    return player[player_num].designs[design].cost;
}

char Design_Drive(short player_num, short design)
{
    return player[player_num].designs[design].drive;
}

char Design_Picture_Num(short player_num, short design)
{
    return player[player_num].designs[design].picture;
}

char Design_Shield(short player_num, short design)
{
    return player[player_num].designs[design].shield;
}

char Current_Design_Size(short player_num, short design)
{
    return player[player_num].designs[design].size;
}

short Design_Structural_Points(short player_num, short design)
{
    return Get_Design_Structure(player[player_num].designs[design]);
}

short Design_Weapon(short player_num, short design, short slot)
{
    return player[player_num].designs[design].weapons[slot].weapon;
}

char Design_Weapon_Ammo(short player_num, short design, short slot)
{
    return player[player_num].designs[design].weapons[slot].ammo;
}

char Design_Weapon_Count(short player_num, short design, short slot)
{
    return player[player_num].designs[design].weapons[slot].count;
}

char Design_Weapon_Firing_Arc(short player_num, short design, short slot)
{
    return player[player_num].designs[design].weapons[slot].arc;
}

short Design_Weapon_Specials(short player_num, short design, short slot)
{
    return player[player_num].designs[design].weapons[slot].specials;
}

static void Do_Get_Planet_Name(short planet_id, char *name, char prime)
{
    short star_id;
    char buffer[200];
    unsigned char number;

    strcpy(buffer, " ");
    star_id = planet[planet_id].star;
    number = Planet_Number(planet_id);
    if (prime) {
        sprintf(buffer, "%s %s", star[star_id].name,
                strcmp(roman_numeral[number], "I") == 0 ? H_Message(160) : roman_numeral[number]);
    } else {
        sprintf(buffer, "%s %s", star[star_id].name, roman_numeral[number]);
    }
    if (strlen(buffer) > 30) buffer[30] = 0;
    strcpy(name, buffer);
}

char Enemy_Ship_Going_To_My_Colony(void)
{
    char found;
    short i;
    short stack;
    short ship_id;

    found = 0;
    for (i = 0; i < ship_stack_count && !found; i++) {
        stack = ship_stack_start[i];
        ship_id = ship_node[stack].ship_id;
        if (Ship_Owner(ship_id) != PLAYER_NUM
            && Player_Has_Colony(PLAYER_NUM, Absolute_Location(ship[ship_id].dest))) {
            found = 1;
        }
    }
    return found;
}

char Fleet_Movement_Icon_Selected(short icon)
{
    short stack;

    stack = fleet_movement_icon[icon].stack;
    return ship_node[stack].selected;
}

short Fleet_Movement_Icon_Ship_Stack(short icon)
{
    char found;
    short result;
    short i;
    short node;
    short stack;

    result = 0;
    found = 0;
    stack = fleet_movement_icon[icon].stack;
    for (i = 0; i < ship_stack_count && !found; i++) {
        found = 0;
        node = ship_stack_start[i];
        do {
            if (node == stack) {
                found = 1;
                result = i;
            } else if (node != -1) {
                node = ship_node[node].next;
            }
        } while (node > -1 && !found);
    }
    return result;
}

short Fleet_Movement_Owner(short icon)
{
    short stack;
    short ship_id;

    stack = fleet_movement_icon[icon].stack;
    ship_id = ship_node[stack].ship_id;
    return Ship_Owner(ship_id);
}

short Fleet_Movement_Ship_Id(short icon)
{
    short stack;

    stack = fleet_movement_icon[icon].stack;
    return ship_node[stack].ship_id;
}

short Get_Fleet_Box_Selected_Ship_Ids(short *ids, short max, short type)
{
    char full;
    short i;
    short count;
    short ship_id;
    char ok;

    full = 0;
    count = 0;
    memset(ids, -1, max * 2);
    for (i = 0; i < 500 && !full; i++) {
        ship_id = ship_node[i].ship_id;
        if (ship[ship_id].owner == PLAYER_NUM && (type == 255 || ship[ship_id].type == type)) {
            ok = 1;
        } else {
            ok = 0;
        }
        if (ship_node[i].selected && ok) {
            ids[count++] = ship_id;
            if (count > 500) full = 1;
        }
    }
    return count;
}

char Get_Stack_Start_From_Saved_Ship_Array(void)
{
    short ship_id;
    char done;
    char found;
    short i;
    short node;

    done = 0;
    found = 0;
    fleet_box_ship_stack = -1;
    i = 0;
    while (!found && !done) {
        node = ship_stack_start[i];
        do {
            ship_id = ship_node[node].ship_id;
            if (Test_Bit_Field(fleet_box_ship_ids, ship_id)) {
                found = 1;
                fleet_box_ship_stack = i;
            }
            node = ship_node[node].next;
        } while (node != -1 && !found);
        i++;
        if (i >= ship_stack_count) done = 1;
    }
    if (fleet_box_ship_stack > -1 && fleet_box_ship_stack < ship_stack_count) return 1;
    return 0;
}

char Is_Combat_Ship(short ship_id)
{
    return (short)ship[ship_id].type == 0;
}

short Last_Colony_Selected(short star_id, short player_num)
{
    short slot;
    short colony_id;
    short planet_id;
    struct s_star *sp;

    planet_id = -1;
    colony_id = -1;
    sp = &star[star_id];
    slot = sp->last_selected[player_num];
    if (sp->last_selected[player_num] > -1 && slot < 5) planet_id = star[star_id].planets[slot];
    if (planet_id > -1 && planet_id < planet_count) colony_id = planet[planet_id].colony;
    if (colony_id == -1 || colony[colony_id].owner != player_num) {
        Set_Colony_Auto_Select_For_Star(star_id, player_num, &planet_id);
        if (planet_id > -1 && planet_id < planet_count) {
            colony_id = planet[planet_id].colony;
        } else {
            colony_id = -1;
        }
    }
    return colony_id;
}

char N_Colonies_At_Star(short star_id, short player_num)
{
    short planet_id;
    short count;
    short i;
    short colony_id;

    colony_id = 0;
    count = 0;
    for (i = 0; i < 5; i++) {
        colony_id = 0;
        planet_id = star[star_id].planets[i];
        if (planet_id > -1) {
            colony_id = planet[planet_id].colony;
            if (colony_id != -1 && colony[colony_id].outpost == 0) {
                if (colony[colony_id].owner == player_num || player_num == -1) count++;
            }
        }
    }
    return count;
}

char N_Star_Relocations(short player_num)
{
    short count;
    short i;
    char has;

    count = 0;
    for (i = 0; i < NUM_STARS; i++) {
        has = star[i].relocation[player_num] != -1;
        if (has) count++;
    }
    return count;
}

short Node_Ptr_From_Ship_Id(short ship_id)
{
    char found;
    short i;
    short result;

    found = 0;
    for (i = 0; i < 500 && !found; i++) {
        if (ship_id == ship_node[i].ship_id) {
            found = 1;
            result = i;
        }
    }
    if (!found) return -1;
    return result;
}

short Node_Ptr_From_Ship_Stack(short stack)
{
    if (ship_stack_count == 0) return 0;
    if (stack > ship_stack_count) {
        Vanish_Fleet_Movement_Box();
        return 0;
    }
    if (stack == ship_stack_count) return Ship_Stack_From_Saved_Array();
    return ship_stack_start[stack];
}

char Orion_Owner(void)
{
    char owner;
    short i;
    short planet_id;
    short colony_id;

    owner = -1;
    for (i = 0; i < 5; i++) {
        planet_id = star->planets[i];
        if (planet_id != -1 && planet[planet_id].type == 3) {
            colony_id = planet[planet_id].colony;
            if (colony_id != -1) {
                owner = colony[colony_id].owner;
                break;
            }
        }
    }
    return owner;
}

short Planet_Orbit(short planet_id)
{
    return planet[planet_id].orbit;
}

short Planet_Player_Color(short planet_id)
{
    return main_palette_player_colors[player[star[planet[planet_id].star].owner].color];
}

short Planet_Player_Palette_Color(short planet_id)
{
    short colony_id;
    unsigned char owner;

    colony_id = planet[planet_id].colony;
    owner = colony[colony_id].owner;
    return main_palette_player_colors[player[owner].color];
}

char Player_Can_Order_Ship(short player_num, struct s_ship *s)
{
    if (s->owner == player_num) return Can_Order_Ship(s);
    return 0;
}

char Player_Has_Tech(short tech_app, short player_num)
{
    return player[player_num].tech_app[tech_app] == 3;
}

char *Race_Name_String(short player_num)
{
    char name[20];

    Race_Name(player_num, name);
    strcpy(temp_string, name);
    return temp_string;
}

void Race_Name(short player_num, char *name)
{
    strcpy(name, "Human");
    if (player_num < 8) {
        strcpy(name, player[player_num].race_name);
    } else if (player_num == 8) {
        strcpy(name, race_names[13]);
    } else {
        strcpy(name, race_names[(short)(player_num + 5)]);
    }
}

short Relocation(short star_id, short player_num)
{
    return star[star_id].relocation[player_num];
}

void Set_All_Colony_Auto_Select_Flags(void)
{
    short i;
    struct s_star *sp;
    short planet_id;
    short j;
    char found;
    int slot;
    short colony_id;
    short owner;

    for (i = 0; i < NUM_STARS; i++) {
        owner = 0;
        sp = &star[i];
        slot = star[i].last_selected[PLAYER_NUM];
        found = 0;
        if (slot != -1 && planet[slot].colony == PLAYER_NUM) found = 1;
        for (j = 0; j < 5 && !found; j++) {
            if ((sp = &star[i])->planets[j] > -1) {
                planet_id = sp->planets[j];
                if (planet_id > -1 && planet[planet_id].colony > -1) {
                    colony_id = planet[planet_id].colony;
                    if (colony[colony_id].outpost == 0) {
                        owner = colony[colony_id].owner;
                        if (owner == PLAYER_NUM) {
                            sp->last_selected[owner] = j;
                        } else {
                            sp->last_selected[PLAYER_NUM] = -1;
                        }
                    }
                }
            }
        }
    }
}

void Set_All_Star_Relocations(short dest, short player_num)
{
    short i;
    char has;

    for (i = 0; i < NUM_STARS; i++) {
        has = star[i].relocation[player_num] != -1;
        if (has) {
            star[i].relocation[player_num] = dest;
        }
    }
}

void Set_Colony_Auto_Select_For_Star(short star_id, short player_num, short *planet_id)
{
    char found;
    short i;
    short colony_id;

    found = 0;
    colony_id = -1;
    *planet_id = colony_id;
    for (i = 0; i < 5 && !found; i++) {
        if (star[star_id].planets[i] > -1) {
            *planet_id = star[star_id].planets[i];
            if (*planet_id > -1 && planet[*planet_id].colony > -1) {
                colony_id = planet[*planet_id].colony;
                if (colony[colony_id].outpost == 0 && colony[colony_id].owner == player_num) {
                    found = 1;
                    star[star_id].last_selected[player_num] = i;
                } else {
                    colony_id = -1;
                }
            }
        }
    }
    if (colony_id == -1) *planet_id = -1;
}

void Set_Last_Colony_Selected(short colony_id, short player_num)
{
    char outpost;

    outpost = colony[colony_id].outpost;
    if (!outpost) {
        short planet_id;
        short orbit;

        planet_id = colony[colony_id].planet;
        orbit = planet[planet_id].orbit;
        star[planet[planet_id].star].last_selected[player_num] = orbit;
    }
}

void Save_Hotseat_Fleet_Box_Ship(short player_num)
{
    if (Moveable_Box_Selected(2)) {
        hotseat_fleet_box[player_num].ship_id = ship_node[fleet_movement_icon[0].stack].ship_id;
    } else {
        hotseat_fleet_box[player_num].ship_id = -1;
    }
}

void Set_Hotseat_Fleet_Box_To_Last_Stack(short player_num)
{
    short ship_id;

    ship_id = hotseat_fleet_box[player_num].ship_id;
    Update_Ship_Icons_In_Between_Turns();
    if (ship_id > -1 && Ship_Owner(ship_id) == player_num && ship[ship_id].status < 3) {
        fleet_box_ship_stack = Ship_Stack_From_Ship_Id(ship_id);
    } else {
        fleet_box_ship_stack = -1;
    }
    if (fleet_box_ship_stack == -1) {
        Vanish_Fleet_Movement_Box();
        saved_boxes.flag = 0;
        saved_boxes.x = box_off_flag[2];
    }
}

void Set_Relocation(short star_id, short player_num, short dest)
{
    star[star_id].relocation[player_num] = dest;
}

short Ship_Icon_Id_From_Node_Ptr(short node)
{
    short found;
    short result;
    short i;
    short k;

    found = 0;
    result = 0;
    for (i = 0; i < ship_icon_count && !found; i++) {
        k = ship_icon[i].node;
        if (k == node) {
            found = 1;
            result = i;
        } else {
            while (!found && k != -1) {
                k = ship_node[k].next;
                if (k == node) {
                    found = 1;
                    result = i;
                } else if (k != -1) {
                    k = ship_node[k].next;
                }
            }
        }
    }
    return result;
}

short Ship_Icon_Owner(short icon)
{
    short node;
    short ship_id;

    node = ship_icon[icon].node;
    ship_id = ship_node[node].ship_id;
    return Ship_Owner(ship_id);
}

short Ship_Icon_Ship_Id(short icon)
{
    short node;

    node = ship_icon[icon].node;
    if (node < 0 || node >= 500) return 0;
    return ship_node[node].ship_id;
}

short Ship_Icon_Star_Id(short icon)
{
    short node;
    short ship_id;

    node = ship_icon[icon].node;
    ship_id = ship_node[node].ship_id;
    return ship[ship_id].dest;
}

short Ship_Icon_X(short icon)
{
    short node;
    short ship_id;

    node = ship_icon[icon].node;
    ship_id = ship_node[node].ship_id;
    return ship[ship_id].x;
}

short Ship_Icon_Y(short icon)
{
    short node;
    short ship_id;

    node = ship_icon[icon].node;
    ship_id = ship_node[node].ship_id;
    return ship[ship_id].y;
}

short Ship_Owner(short ship_id)
{
    struct s_ship *s;
    short error;
    char buffer[200];

    error = 0;
    if (ship_id < 0) {
        error = 1;
    } else if (ship_id >= 500) {
        error = 2;
    } else {
        s = &ship[ship_id];
        if (s->owner < 0) {
            error = 3;
        } else if (s->owner > 15) {
            error = 4;
        }
    }
    if (error == 0) return ship[ship_id].owner;
    sprintf(buffer, "Memory Corruption! val == %d, ship_id == %d, owner == %d stardate = %ld\n", error, ship_id,
            ship[ship_id].owner, stardate);
    Exit_With_Message(buffer);
    return 0;
}

short Ship_Player_Palette_Color(short ship_id)
{
    return main_palette_player_colors[player[Ship_Owner(ship_id)].color];
}

short Ship_Stack_From_Saved_Array(void)
{
    short result;
    short i;
    short match;
    char found;
    char none;
    short owner;
    short j;
    short stack;
    short ship_id;

    result = -1;
    found = 0;
    i = 0;
    match = -1;
    none = ship_stack_count < 1;
    while (!found && !none && i < 500) {
        if (ship[i].status < 3 && Test_Bit_Field(fleet_box_ship_ids, i)) {
            owner = Ship_Owner(i);
            for (j = 0; j < ship_stack_count && !found; j++) {
                stack = ship_stack_start[j];
                ship_id = ship_node[stack].ship_id;
                if (result == -1 && Ship_Owner(ship_id) == owner) result = j;
                if (ship_id == i) {
                    found = 1;
                    match = j;
                }
            }
        }
        i++;
    }
    if (!found && result > -1) match = result;
    return match;
}

short Ship_Stack_From_Ship_Icon(short icon)
{
    char done;
    char found;
    short i;
    short node;

    done = 0;
    i = 0;
    found = 0;
    node = ship_icon[icon].node;
    if (ship_stack_count == 0) return 0;
    while (!done) {
        if (node == ship_stack_start[i]) {
            done = found = 1;
        } else {
            i++;
        }
        if (i >= ship_stack_count) done = 1;
    }
    if (!found) i = -1;
    return i;
}

short Ship_Stack_From_Ship_Id(short ship_id)
{
    short id;
    short result;
    short i;
    short node;
    char found;
    char done;

    result = 0;
    found = 0;
    if (ship_stack_count >= 1 && ship_id > -1 && ship_id < NUM_SHIPS) {
        found = 0;
    }
    for (i = 0; i < ship_stack_count && !found; i++) {
        node = ship_stack_start[i];
        done = 0;
        while (!done) {
            id = ship_node[node].ship_id;
            if (id == ship_id) {
                done = 1;
                result = i;
                found = done;
            } else {
                node = ship_node[node].next;
            }
            if (node == -1) done = 1;
        }
    }
    return result;
}

short Ship_Stack_Location(short stack)
{
    short ship_id;

    ship_id = ship_node[stack].ship_id;
    return ship[ship_id].dest;
}

short Ship_Stack_Owner(short stack)
{
    short ship_id;

    ship_id = ship_node[stack].ship_id;
    return Ship_Owner(ship_id);
}

short Ship_Stack_Star_Id(short stack)
{
    short ship_id;

    ship_id = ship_node[stack].ship_id;
    return ship[ship_id].dest;
}

short Ship_Stack_X(short stack)
{
    short ship_id;

    ship_id = ship_node[stack].ship_id;
    return ship[ship_id].x;
}

short Ship_Stack_Y(short stack)
{
    short ship_id;

    ship_id = ship_node[stack].ship_id;
    return ship[ship_id].y;
}

short Ship_Status(short ship_id)
{
    short status;

    status = 0;
    if (ship[ship_id].dest >= 500 && ship[ship_id].dest < 1000) {
        status = 1;
    } else if (ship[ship_id].dest < 500) {
        status = 0;
    } else if (ship[ship_id].dest >= 1000 && ship[ship_id].dest < NUM_STARS + 1000) {
        status = 2;
    }
    return status;
}

char Special_Is_Planet_Special(short special)
{
    if (special == 4 || special == 5 || special == 6 || special == 7 || special == 10) return 1;
    return 0;
}

short Stack_Ship_Orbiting_Planet(short stack)
{
    return ship_node[stack].ship_id >= 500;
}

char Star_Has_Relocation(short star_id, short player_num)
{
    return star[star_id].relocation[player_num] != -1;
}

short Star_Player_Color(short star_id)
{
    return main_palette_player_colors[player[star[star_id].owner].color];
}

short Star_Player_Palette_Color(short star_id)
{
    return main_palette_player_colors[player[star[star_id].owner].color];
}

short System_Planet_Scanned_To_Planet_Id(short star_id, short slot)
{
    return star[star_id].planets[slot];
}

short System_Ship_Chosen_To_Ship_Icon_Id(short n)
{
    short result;
    char found;
    short i;

    found = 0;
    result = 0;
    for (i = 0; i < 500 && !found; i++) {
        if (ship_icon[i].node == system_display_ships[n].node) {
            found = 1;
            result = i;
        }
    }
    return result;
}

short System_Ship_Scanned_To_Ship_Id(short node)
{
    return ship_node[node].ship_id;
}

short Weapons_Index_From_Tech_App(short tech_app)
{
    short result;
    char found;
    short i;

    result = 0;
    found = 0;
    for (i = 0; i < 40 && !found; i++) {
        if (tech_app == weapons[i].tech_app) {
            found = 1;
            result = i;
        }
    }
    return result;
}

char Player_Has_Colony_In_System(short player_num, short star_id)
{
    return Player_Has_Colony(player_num, star_id);
}

short Owner_Of_First_Ship_In_Fleet_Box(void)
{
    short ship_id;

    ship_id = ship_node[fleet_movement_icon[0].stack].ship_id;
    return Ship_Owner(ship_id);
}

short Nearest_Star_To_XY(int mover)
{
    short result;
    short best;
    struct s_move_info info;
    short i;

    best = 255;
    result = -1;
    for (i = 0; i < NUM_STARS; i++) {
        if (Player_Has_Colony(i, PLAYER_NUM) && !((unsigned char)(star[i].visited >> PLAYER_NUM) & 1)) {
            Ships_Try_To_Move_To(mover, i, &info);
            if (info.reachable && info.turns < best) {
                result = i;
                best = info.turns;
            }
        }
    }
    return result;
}
