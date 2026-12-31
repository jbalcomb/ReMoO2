/* GEO.C - galaxy geometry (Master of Orion II 1.31, D:\MOX\OTHERS\GEO.C). Draft reconstructed from
   ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#pragma pack(1)
struct s_star {                         /* 113 bytes */
    char f00[0x0f];
    short x;                            /* +0x0f */
    short y;                            /* +0x11 */
    char f13[0x16 - 0x13];
    unsigned char kind;                 /* +0x16: 6 black hole (ours) */
    char f17[0x1f - 0x17];
    unsigned char blocks[0x39 - 0x1f];  /* +0x1f: star bit field (ours) */
    unsigned char interdictor;          /* +0x39: player bits (ours) */
    char f3a[0x6f - 0x3a];
    char in_nebula;                     /* +0x6f (ours) */
    char f70;
};
struct s_nebula {                       /* 5 bytes */
    short x;
    short y;
    char f4;
};
#pragma pack()

extern struct s_star *star;
extern struct s_nebula *nebula;
extern char *nebula_pict_seg[][4];
extern short NUM_STARS;
extern unsigned char NUM_NEBULAS;

long isqrt(unsigned long n);
int Random(int n);
short Test_Bit_Field(void *bits, short n);
unsigned Parsecs_Between_Stars(short a, short b);
char Point_Within_D_Of_Seg(short px, short py, short d, short x1, short y1, short x2, short y2);
void Set_Bit_Field(void *bits, short n);
void *memset(void *p, int c, unsigned n);
int Cos(short angle, int length);
int Sin(short angle, int length);
short Get_Angle(int x, int y);
extern int stardate;

static short __based(__segname("_CODE")) orbit_consts[14] = { 225, 118, 464, 242, 704, 372, 949, 502, 1199, 632, 1423, 751, 1650, 873 };

static short *dads;

int Points_On_Same_Side_Of_Line(int x1, int y1, int x2, int y2, int ax, int ay, int bx, int by)
{
    int y2_dist;
    int x2_dist;
    int dx;
    int dy;
    int x1_dist;
    int y1_dist;
    int side;

    dx = bx - ax;
    dy = by - ay;
    x1_dist = x1 - ax;
    y1_dist = y1 - ay;
    side = dx * y1_dist - dy * x1_dist;
    if (side != 0) {
        x2_dist = x2 - ax;
        y2_dist = y2 - ay;
        if (side > 0)
            return y2_dist * dx - x2_dist * dy;
        return x2_dist * dy - y2_dist * dx;
    }
    return side;
}

char Point_Within_D_Of_Seg(short px, short py, short d, short x1, short y1, short x2, short y2)
{
    char close;
    int dot;
    unsigned dist;
    int b;
    int qy;
    int a;
    char result;
    int val;
    int dx;
    int dd;
    int len2;
    int qx;
    int limit;
    int c;

    result = 0;
    a = y1 - y2;
    close = 0;
    b = x2 - x1;
    dot = y2 * b + x2 * a;
    c = -dot;
    val = a * px + py * b + c;
    if (val < 0)
        dist = -val;
    else
        dist = val;
    len2 = a * a + b * b;
    dd = d * d;
    if (0xffffffff / dd < len2) {
        if (dist <= 0xffff)
            close = 1;
        else {
            unsigned q;

            q = isqrt(len2);
            limit = q * d;
            if (dist <= limit)
                close = 1;
            else if ((q + 1) * d >= dist)
                return Point_Within_D_Of_Seg(px / 2, py / 2, d / 2, x1 / 2, y1 / 2, x2 / 2, y2 / 2);
        }
    } else if (dist <= 0xffff && dist * dist <= dd * len2)
        close = 1;
    if (close) {
        if (val == 0) {
            if (x1 < x2) {
                if (px >= x1 && px <= x2)
                    result = 1;
            } else if (x2 < x1) {
                if (px >= x2 && px <= x1)
                    result = 1;
            } else if (y1 <= y2) {
                if (py >= y1 && py <= y2)
                    result = 1;
            } else {
                if (py >= y2 && py <= y1)
                    result = 1;
            }
        } else {
            int dy;

            dx = a;
            dy = b;
            while ((unsigned)(dx * dx + dy * dy) <= dd) {
                dx += a;
                dy += b;
            }
            qx = px + dx;
            qy = py + dy;
            if (Points_On_Same_Side_Of_Line(qx, qy, px, py, x1, y1, x2, y2) > 0) {
                qx = px - dx;
                qy = py - dy;
                Points_On_Same_Side_Of_Line(qx, qy, px, py, x1, y1, x2, y2);
            }
            if (Points_On_Same_Side_Of_Line(x1, y1, x2, y2, qx, qy, px, py) <= 0)
                result = 1;
        }
    }
    return result;
}

short Collect_Black_Holes(short *list)
{
    short n;
    short i;

    n = 0;
    for (i = 0; i < NUM_STARS; i++)
        if (star[i].kind == 6)
            list[n++] = i;
    return n;
}

char Black_Hole_Blocks_Points(int x1, int y1, int x2, int y2)
{
    char result;
    short n;
    short list[72];

    n = Collect_Black_Holes(list);
    result = 0;
    if (x1 != x2 || y1 != y2) {
        while (n > 0) {
            n--;
            if (Point_Within_D_Of_Seg(star[list[n]].x, star[list[n]].y, 45, x1, y1, x2, y2)) {
                result = 1;
                break;
            }
        }
    }
    return result;
}

void Initialize_Black_Hole_Blocks(short d)
{
    short list[72];
    short i;
    short j;
    short b;
    short x1;
    short y1;
    short n;
    short x2;
    short k;
    short y2;

    n = Collect_Black_Holes(list);
    for (i = 0; i < NUM_STARS; i++)
        memset(star[i].blocks, 0, 9);
    for (i = 0; i < NUM_STARS; i++) {
        if (star[i].kind == 6)
            continue;
        x1 = star[i].x;
        y1 = star[i].y;
        for (j = 0; j < i; j++) {
            if (star[j].kind == 6)
                continue;
            x2 = star[j].x;
            y2 = star[j].y;
            for (k = 0; k < n; k++) {
                b = list[k];
                if (Point_Within_D_Of_Seg(star[b].x, star[b].y, d, x1, y1, x2, y2)) {
                    Set_Bit_Field(star[i].blocks, j);
                    Set_Bit_Field(star[j].blocks, i);
                    break;
                }
            }
        }
    }
}

char Point_Is_In_Nebula_N(short x, short y, short n)
{
    struct s_nebula *p_nebula;
    int px;

    p_nebula = &nebula[n];
    px = (x - p_nebula->x) / 3;
    if (px >= 0) {
        int py;
        py = (y - nebula[n].y) / 3;
        if (py >= 0) {
            char *pict;
            int w;
            int h;
            pict = nebula_pict_seg[n][3];
            w = ((short *)pict)[0];
            h = ((short *)pict)[1];
            if (px < w && py < h
              && (unsigned char)pict[16 + py * w + px] > 5)
                return 1;
        }
    }
    return 0;
}

char Point_Is_In_Some_Nebula(short x, short y)
{
    char found;
    short i;

    found = 0;
    for (i = 0; !found && i < NUM_NEBULAS; i++)
        if (Point_Is_In_Nebula_N(x, y, i))
            found = 1;
    return found;
}

char Star_Is_In_Some_Nebula(int s)
{
    return Point_Is_In_Some_Nebula(star[s].x, star[s].y);
}

void Initialize_Star_In_Nebula_Info(void)
{
    int i;

    for (i = NUM_STARS; i > 0; ) {
        i--;
        star[i].in_nebula = Star_Is_In_Some_Nebula(i);
    }
}

char Point_Is_In_Warp_Field_Interdictor_Of_Star(short x, short y, short player_num, struct s_star *s)
{
    char in;
    int dx;
    int dy;

    in = 0;
    if (s->interdictor & (unsigned char)~(1 << player_num)) {
        dx = x - s->x;
        dy = y - s->y;
        if (dx * dx + dy * dy <= 8100)
            in = 1;
    }
    return in;
}

void Move_Player_1_Turn_To_Star(short player_num, short x, short y, int star_num, short speed, short *nx, short *ny,
    char *nebula, char *interdicted)
{
    int dy;
    int sx;
    char in_nebula;
    short steps;
    char arrived;
    short t;
    int dist;
    int d2;
    int sy;
    int dx;

    sx = star[star_num].x;
    sy = star[star_num].y;
    dx = sx - x;
    dy = sy - y;
    d2 = dx * dx + dy * dy;
    arrived = 0;
    in_nebula = 0;
    dist = isqrt(d2);
    steps = speed;
    if (steps == 0)
        steps = 1;
    *interdicted = 0;
    for (t = 1; (!nebula || !in_nebula) && !*interdicted && !arrived && t <= steps; t++) {
        if (t * 900 * t >= d2) {
            *nx = sx;
            *ny = sy;
            arrived = 1;
        } else {
            if (dx < 0)
                *nx = x - (t * 30 * -dx + dist - 1) / dist;
            else
                *nx = (t * 30 * dx + dist - 1) / dist + x;
            if (dy < 0)
                *ny = y - (t * 30 * -dy + dist - 1) / dist;
            else
                *ny = (t * 30 * dy + dist - 1) / dist + y;
        }
        if (nebula && Point_Is_In_Some_Nebula(*nx, *ny))
            in_nebula = 1;
        else if (Point_Is_In_Warp_Field_Interdictor_Of_Star(*nx, *ny, player_num, &star[star_num]))
            *interdicted = 1;
    }
    if (in_nebula)
        *nebula = 1;
}

char Union_Find(short a, short b, char do_union)
{
    short x;
    short y;
    

    x = a;
    y = b;
    while (dads[x] >= 0)
        x = dads[x];
    while (dads[y] >= 0)
        y = dads[y];
    while (dads[a] >= 0) {
        short t;

        t = a;
        a = dads[a];
        dads[t] = x;
    }
    while (dads[b] >= 0) {
        short t;

        t = b;
        b = dads[b];
        dads[t] = y;
    }
    if (do_union && x != y) {
        if (Random(2) == 1)
            dads[x] = y;
        else
            dads[y] = x;
    }
    return x == y;
}

char Map_Is_Connected(void)
{
    short parent[72];
    struct s_star *s;
    short i, j, n;
    unsigned char *bits;

    dads = parent;
    for (i = 0; i < NUM_STARS; i++)
        dads[i] = -1;
    for (i = 0; i < NUM_STARS; i++) {
        s = &star[i];
        if (s->kind != 6) {
            n = i + 1;
            bits = s->blocks;
            for (; n < NUM_STARS; n++)
                if (star[n].kind != 6 && !Test_Bit_Field(bits, n) && (int)Parsecs_Between_Stars(i, n) <= 8)
                    Union_Find(i, n, 1);
        }
    }
    n = 0;
    for (i = 0; i < NUM_STARS; i++)
        if (star[i].kind != 6 && dads[i] == -1)
            n++;
    dads = 0;
    return n == 1;
}

unsigned Parsecs_Between_Points(short x1, short y1, short x2, short y2)
{
    unsigned d;
    unsigned p;
    int dx;
    int dy;

    dx = x1 - x2;
    dy = y1 - y2;
    d = dx * dx + dy * dy;
    p = isqrt(d / 900);
    while (p * p * 900 < d)
        p++;
    return p;
}

unsigned Parsecs_Between_Stars(short a, short b)
{
    return Parsecs_Between_Points(star[a].x, star[a].y, star[b].x, star[b].y);
}

void Get_Orbit_Display_X_Y(int planet, int orbit, int *x, int *y, int *frame)
{
    int c;
    int v;
    int angle;

    angle = (planet * 7 + stardate) * 5311 / (orbit * 100 + 150 + planet) % 360;
    c = Cos(angle, orbit_consts[orbit * 2 + 2]) + 5;
    v = Sin(angle, (orbit_consts[orbit * 2 + 3])) - 5;
    *x = c >= 0 ? (c + 5) / 10 : -((5 - c) / 10);
    *y = -(v >= 0 ? (v + 5) / 10 : -((5 - v) / 10));
    *frame = (angle * 32 + 192) / 360;
    if (*frame == 32)
        *frame = 0;
}

int Get_Orbit_From_X_Y(unsigned x, int y)
{
    int angle;
    int a;
    int px;
    unsigned best;
    unsigned d;
    int result;
    int py;
    int best_i;
    int i;
    int v;

    result = -1;
    if (x != 0 || y != 0) {
        best = -1;
        best_i = -1;
        y = -y;
        for (i = 7; i > 0;) {
            int c;

            i--;
            a = orbit_consts[i * 2];
            angle = Get_Angle(x * (int)orbit_consts[i * 2 + 1], y * a);
            c = Cos(angle, a) + 5;
            px = c >= 0 ? (c + 5) / 10 : -((5 - c) / 10);
            v = Sin(angle, orbit_consts[i * 2 + 1]) - 5;
            py = v >= 0 ? (v + 5) / 10 : -((5 - v) / 10);
            d = (py - y) * (py - y) + (px - x) * (px - x);
            if (d < best) {
                best = d;
                best_i = i;
            }
        }
        if (best_i > 0 && best_i < 6)
            result = best_i - 1;
    }
    return result;
}

int Actual_Expected_Damage(int min, int max, int thresh, int bonus, int defense)
{
    int width;
    int total;
    int i;
    int range;
    int roll;
    int dmg;
    int span;

    total = 0;
    if (max > defense) {
        i = 0;
        range = width = max + 1 - min;
        span = 100 - thresh;
        while (i < 100) {
            roll = i + 1;
            if (roll >= 96 || (roll += bonus) > 100)
                roll = 100;
            if (roll >= thresh) {
                if (roll == 100)
                    dmg = max;
                else if (min < max)
                    dmg = (roll - thresh) * range / span + min;
                else
                    dmg = min;
                dmg -= defense;
                if (dmg > 0)
                    total += dmg;
            }
            i++;
        }
    }
    return total;
}
