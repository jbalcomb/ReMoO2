/* SHIPSTAK.C - ship stacks (Master of Orion II 1.31, D:\MOX\OTHERS\SHIPSTAK.C). Draft reconstructed from
   ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */
#include <stdlib.h>

#pragma pack(1)
struct s_ship {                         /* 129 bytes */
    char f00[0x10];
    unsigned char size;                 /* +0x10 (ours) */
    unsigned char kind;                 /* +0x11: 0 warship, 1, 2, 4 (ours) */
    char f12[2];
    char f14;                           /* +0x14 */
    char f15[0x17 - 0x15];
    char specials[0x5c - 0x17];         /* +0x17: bit field (ours) */
    signed char f5c;                    /* +0x5c */
    char f5d[0x63 - 0x5d];
    signed char owner;                  /* +0x63 */
    signed char status;                 /* +0x64 */
    short location;                     /* +0x65 */
    short x;                            /* +0x67 */
    short y;                            /* +0x69 */
    char f6b[0x76 - 0x6b];
    char damaged[0x81 - 0x76];          /* +0x76: bit field (ours) */
};
struct s_ship_node {                    /* 5 bytes */
    short ship;
    short next;
    char f4;
};
struct s_colony {                       /* 361 bytes */
    signed char owner;                  /* +0x00 */
    char f01;
    short planet;                       /* +0x02 */
    char f04[0x13e - 4];
    unsigned char f13e;                 /* +0x13e */
    char f13f[0x15e - 0x13f];
    char f15e;                          /* +0x15e */
    unsigned char f15f;                 /* +0x15f */
    char f160[0x169 - 0x160];
};
struct s_planet {                       /* 17 bytes */
    char f00[2];
    unsigned char star;                 /* +0x02 */
    char f03[0x11 - 3];
};
struct s_star {                         /* 113 bytes */
    char f00[0x0f];
    short x;                            /* +0x0f */
    short y;                            /* +0x11 */
    char f13[0x71 - 0x13];
};
#pragma pack()

extern struct s_colony *colony;
extern struct s_planet *planet;
extern struct s_star *star;
extern short NUM_COLONIES;
void Delete_Ship_Stack(short stack);
short Range(short x1, short y1, short x2, short y2);
char Player_Has_Visited(int player_num, short star_id);
void Delete_Ship_Node(short stack, short prev, short n);
short Ship_Has_Special(short ship_num, short special);

struct s_ship_type {
    short node;
    short key;
};

extern struct s_ship *ship;
extern struct s_ship_node ship_node[];
extern short ship_stack_start[];
extern short ship_stack_count;
extern short NUM_SHIPS;
extern short next_free_node;
extern short PLAYER_NUM;
struct s_player_ss {                    /* 3753 bytes */
    char f000[0x18b];
    char f18b;                          /* +0x18b */
    char f18c[0x1b7 - 0x18c];
    char f1b7;                          /* +0x1b7 */
    char f1b8[0x1cc - 0x1b8];
    char f1cc;                          /* +0x1cc */
    char f1cd[0x8ba - 0x1cd];
    char f8ba;                          /* +0x8ba */
    char f8bb[0xea9 - 0x8bb];
};
extern struct s_player_ss *player;
extern char *global_data_seg;
char *Allocate_First_Block(char *seg, int size);
void Remove_Non_Detected_Ships(void);

short Test_Bit_Field(char *bits, short bit);
void PSTRS(long x, long y, unsigned char *string);
void PSTR(long x, long y, long val);
char hgetch(void);
void Delete_Structure(short record_num, char *address, int struct_size, short total_records);
static void Sort_Ships_In_Stack(short first);
static void Build_Ship_Type_Array(short n, struct s_ship_type *types, short *count);
static int qsort_ships_by_type(const void *a, const void *b);

void qsort(void *base, unsigned n, unsigned size, int (*cmp)());

short Ship_Has_Special(short ship_num, short special)
{
    short has;

    has = 0;
    if (Test_Bit_Field(ship[ship_num].specials, special) && !Test_Bit_Field(ship[ship_num].damaged, special))
        has = 1;
    return has;
}

char Ship_Has_Stealth_Device(short ship_num)
{
    char has;

    has = 0;
    if (Ship_Has_Special(ship_num, 31) || Ship_Has_Special(ship_num, 6) || Ship_Has_Special(ship_num, 23))
        has = 1;
    return has;
}

void Find_Ship_Stacks(void)
{
    short i;
    short k;
    char *used;
    char found;
    short last;
    short n;
    short first;
    short s;

    used = Allocate_First_Block(global_data_seg, 500);
    for (i = 0; i < NUM_SHIPS; i++)
        used[i] = 0;
    ship_stack_count = 0;
    next_free_node = 0;
    for (i = 0; i < NUM_SHIPS; i++)
        if (ship[i].status >= 3)
            used[i] = 1;
    for (i = 0; i < NUM_SHIPS; i++) {
        if (used[i] == 1)
            continue;
        found = 0;
        for (s = 0; s < ship_stack_count && !found; s++) {
            first = ship_node[ship_stack_start[s]].ship;
            if (ship[i].location == ship[first].location && ship[i].x == ship[first].x
                && ship[i].y == ship[first].y && ship[i].owner == ship[first].owner) {
                n = ship_stack_start[s];
                while (n != -1) {
                    last = n;
                    n = ship_node[n].next;
                }
                ship_node[last].next = next_free_node;
                ship_node[next_free_node].next = -1;
                found = 1;
                ship_node[next_free_node].f4 = 0;
                ship_node[next_free_node].ship = i;
                next_free_node++;
            }
        }
        if (!found) {
            ship_stack_start[ship_stack_count] = next_free_node;
            ship_node[next_free_node].next = -1;
            ship_node[next_free_node].f4 = 0;
            ship_node[next_free_node].ship = i;
            next_free_node++;
            ship_stack_count++;
        }
    }
    if (!player[PLAYER_NUM].f8ba)
        Remove_Non_Detected_Ships();
    for (k = 0; k < ship_stack_count; k++)
        Sort_Ships_In_Stack(ship_stack_start[k]);
}

void Ken_Test(void)
{
    short j;
    short i;
    short k;
    short n;

    for (i = 0; i < ship_stack_count; i++) {
        for (j = 0; j < 15; j++)
            PSTRS(i * 15, j, "        ");
        n = ship_stack_start[i];
        k = 0;
        do {
            PSTR(i * 15, k, ship_node[n].ship);
            n = ship_node[n].next;
            k++;
        } while (n != -1 && k < 20);
    }
    hgetch();
}

short Split_Stack(short stack, short *ships, short n)
{
    short cur;
    short b;
    short prev;
    short last;
    short searching;
    short i;

    last = -1;
    for (i = 0; i < n; i++) {
        searching = 1;
        cur = ship_stack_start[stack];
        prev = -1;
        while (cur != -1 && searching == 1) {
            if (cur == ships[i]) {
                searching = 0;
                if (ship_stack_start[stack] == cur)
                    ship_stack_start[stack] = ship_node[cur].next;
                else
                    ship_node[prev].next = ship_node[cur].next;
                if (last == -1) {
                    ship_stack_start[ship_stack_count] = cur;
                    last = cur;
                } else {
                    ship_node[last].next = cur;
                    last = cur;
                }
                ship_node[cur].next = -1;
                if (prev == -1)
                    cur = ship_stack_start[stack];
                else
                    cur = ship_node[prev].next;
            } else {
                prev = cur;
                cur = ship_node[cur].next;
            }
        }
    }
    if (last != -1) {
        cur = ship_stack_start[ship_stack_count];
        prev = -1;
        b = cur;
        while (cur != -1) {
            prev = cur;
            b = -1;
            cur = ship_node[cur].next;
        }
        while (cur != -1) {
            if (ship_stack_start[ship_stack_count] == b) {
                ship_node[prev].next = ship_node[cur].next;
                ship_node[cur].next = ship_stack_start[ship_stack_count];
                ship_stack_start[ship_stack_count] = cur;
                b = cur;
                cur = ship_node[prev].next;
            } else {
                ship_node[prev].next = ship_node[cur].next;
                ship_node[cur].next = ship_node[b].next;
                ship_node[b].next = cur;
                b = cur;
                cur = ship_node[prev].next;
            }
        }
        b = ship_stack_count;
        ship_stack_count = b + 1;
        return b;
    }
    return -1;
}

void Set_Stack_Location(short stack, short location)
{
    short n;

    n = ship_stack_start[stack];
    while (n != -1) {
        ship[ship_node[n].ship].location = location;
        n = ship_node[n].next;
    }
}

void Set_Stack_XY(short stack, short x, short y)
{
    short n;

    n = ship_stack_start[stack];
    while (n != -1) {
        ship[ship_node[n].ship].x = x;
        ship[ship_node[n].ship].y = y;
        n = ship_node[n].next;
    }
}

void Update_Ship_Stack(short stack)
{
    short first;
    short n;

    n = first = ship_stack_start[stack];
    while (n != -1)
        n = ship_node[n].next;
    n = ship_stack_start[stack];
    while (n != -1)
        n = ship_node[n].next;
    Sort_Ships_In_Stack(ship_stack_start[stack]);
}

void Remove_Non_Detected_Ships(void)
{
    short sn = 0;
    short k;
    short prev;
    short s;
    short best;
    short base;
    short node = 0;
    short c = 0;
    short d;
    short v = 0;
    short i;

    base = 2;
    if (player[PLAYER_NUM].f1cc == 3)
        base = 4;
    if (player[PLAYER_NUM].f18b == 3)
        base = 6;
    if (player[PLAYER_NUM].f1b7 == 3)
        base = 9;
    for (i = 0; i < ship_stack_count; i++) {
        sn = ship_node[ship_stack_start[i]].ship;
        if (ship[sn].owner == PLAYER_NUM)
            continue;
        best = -300;
        for (c = 0; c < NUM_COLONIES; c++) {
            if (colony[c].owner == PLAYER_NUM) {
                d = (Range(ship[sn].x, ship[sn].y, star[planet[colony[c].planet].star].x, star[planet[colony[c].planet].star].y) + 29) / 30;
                if (d == 0)
                    best = 1000;
                else {
                    v = base;
                    if (colony[c].f15e)
                        v = base + 2;
                    if (colony[c].f13e > 0)
                        v += 4;
                    if (colony[c].f15f > 0)
                        v += 6;
                    d = v - d;
                    if (d > best)
                        best = d;
                }
            }
        }
        for (k = 0; k < NUM_SHIPS; k++) {
            if (ship[k].owner == PLAYER_NUM && ship[k].status < 3) {
                d = (Range(ship[sn].x, ship[sn].y, ship[k].x, ship[k].y) + 29) / 30;
                if (d == 0)
                    best = 1000;
                else {
                    d = base - d;
                    if (Ship_Has_Special(k, 5))
                        d += 2;
                    if (d > best)
                        best = d;
                }
            }
        }
        prev = -1;
        node = ship_stack_start[i];
        while (node != -1) {
            s = ship_node[node].ship;
            if (ship[s].owner > 8 && ship[s].f14 == 0) {
                if (!Player_Has_Visited(PLAYER_NUM, ship[s].location))
                    Delete_Ship_Node(i, prev, node);
                node = ship_node[node].next;
            } else {
                if (ship[s].owner == 8)
                    v = -5;
                else if (ship[s].owner < 8 && player[ship[s].owner].f8bb[0] == 1)
                    v = 500;
                else if (ship[s].status == 1)
                    v = -ship[s].size;
                else
                    v = 0;
                if (Test_Bit_Field(ship[s].damaged, 31))
                    v += 500;
                if (Test_Bit_Field(ship[s].damaged, 6))
                    v += 500;
                if (Test_Bit_Field(ship[s].damaged, 23))
                    v += 500;
                if (v > best) {
                    Delete_Ship_Node(i, prev, node);
                    node = ship_node[node].next;
                } else {
                    prev = node;
                    node = ship_node[node].next;
                }
            }
        }
        if (ship_stack_start[i] == -1) {
            Delete_Ship_Stack(i);
            i--;
        }
    }
}

void Delete_Ship_Stack(short stack)
{
    Delete_Structure(stack, ship_stack_start, 2, ship_stack_count);
    ship_stack_count--;
}

void Delete_Ship_Node(short stack, short prev, short n)
{
    if (prev == -1)
        ship_stack_start[stack] = ship_node[n].next;
    else
        ship_node[prev].next = ship_node[n].next;
}

static void Sort_Ships_In_Stack(short first)
{
    struct s_ship_type types[500];
    short count;
    short i;
    short n;

    Build_Ship_Type_Array(first, types, &count);
    if (count > 1) {
        qsort(types, count, sizeof(types[0]), qsort_ships_by_type);
        n = first;
        for (i = 0; i < count; i++) {
            ship_node[n].ship = types[i].node;
            n = ship_node[n].next;
        }
    }
}

static void Build_Ship_Type_Array(short n, struct s_ship_type *types, short *count)
{
    short s;

    *count = 0;
    do {
        s = ship_node[n].ship;
        if (s > -1) {
            short size;

            types[*count].node = s;
            switch (ship[s].kind) {
            case 0:
                size = ship[s].size;
                types[*count].key = size * 50 + ship[s].f5c;
                break;
            case 1:
                types[*count].key = -1;
                break;
            case 2:
                types[*count].key = -2;
                break;
            case 4:
                types[*count].key = -3;
                break;
            }
            (*count)++;
        }
        n = ship_node[n].next;
    } while (n > 0 && n < 500);
}

static int qsort_ships_by_type(const void *a, const void *b)
{
    return ((struct s_ship_type *)b)->key - ((struct s_ship_type *)a)->key;
}
