/* RUSS.C - small utilities of the game (Master of Orion II 1.31, D:\MOX\OTHERS\RUSS.C): weighted random choices,
   shuffles, a ratio compare, the all-AI game switch, the module string loader. Reconstructed from ORION2.EXE;
   function and global names are Simtex's (debug info), parameter / local names and record fields ours. */

#include <stdio.h>
#include <string.h>

struct s_player {
    char f000[0x28];
    char type;                          /* +0x28: 100 = human; Make_Player_Into_AI puts 0..4 here - ours */
    char f029[0xea9 - 0x29];
};

struct s_colony {
    signed char owner;                  /* +0: player number - ours */
    char f001[0x169 - 1];
};

struct s_star {
    char name[0x71];                    /* +0: the star's name (113-byte records) - ours */
};

extern struct s_player *player;
extern struct s_colony *colony;
extern struct s_star *star;
extern short NUM_STARS, NUM_COLONIES, PLAYER_NUM;
extern char game_type;
extern char settings[];                 /* MOX.C; settings[0xd2] = the language - ours */

int Random(int n);
void Sound_Update(void);
void Mox_Net_Update(void);
char *Allocate_First_Block(long *block, int size);
void Update_Player_Ship_Designs(short player_num);
void Clear_Colony_Queue(short colony_num);
void Do_Player_Colony_Calculations(short player_num);
void Message_Box(char *message);
char *Farload_Data_Static(char *file_name, int entry_num, char *base_seg, int start_rec, int num_recs, int record_size);
char *Load_Colcalc_Strings(char *strings);
char *Load_Combfind_Strings(char *strings);
char *Load_Msg_Strings(char *strings);
char *Load_Netmox_Strings(char *strings);
char *Load_Netstart_Strings(char *strings);
char *Load_Netturn_Strings(char *strings);
char *Load_Report_Strings(char *strings);
void Shuffle_Char(char *array, short count);
void Shuffle_Sint(short *array, short count);
void Shuffle_Int(int *array, short count);
void Make_Player_Into_AI(int player_num);

static char russ_strings[6500];
char all_ai_game;

void Assert_Settings(void)
{
}

void Mox_Update(void)
{
    Sound_Update();
    Mox_Net_Update();
}

void Release_All_Blocks(long *block)
{
    Allocate_First_Block(block, 1);
}

void Null_Autofunction(void)
{
}

void PFMT(char *format, ...)
{
}

short Get_Weighted_Choice_Char(unsigned char *weights, short count)
{
    short i;
    int total;
    unsigned short choice;

    total = 0;
    for (i = 0; i < count; i++)
        total += weights[i];
    if (total == 0)
        return -1;
    choice = Random(total);
    i = 0;
    while (weights[i] < choice)
    {
        choice -= weights[i];
        i++;
    }
    return i;
}

short Get_Weighted_Choice_Short(unsigned short *weights, short count)
{
    short i;
    int total;
    unsigned int choice;

    total = 0;
    for (i = 0; i < count; i++)
        total += weights[i];
    if (total == 0)
        return -1;
    choice = Random(total);
    i = 0;
    while (weights[i] < choice)
    {
        choice -= weights[i];
        i++;
    }
    return i;
}

short Get_Weighted_Choice_Int(unsigned int *weights, short count)
{
    short i;
    unsigned int total;
    unsigned int choice;

    total = 0;
    for (i = 0; i < count; i++)
        total += weights[i];
    if (total == 0)
        return -1;
    choice = Random(total);
    i = 0;
    while (weights[i] < choice)
    {
        choice -= weights[i];
        i++;
    }
    return i;
}

void Shuffle_Char(char *array, short count)
{
    short i, j;
    char temp;

    for (i = 0; i < count; i++)
    {
        j = Random(count - i) + i - 1;
        temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void Shuffle_Sint(short *array, short count)
{
    short i, j;
    short temp;

    for (i = 0; i < count; i++)
    {
        j = Random(count - i) + i - 1;
        temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void Shuffle_Int(int *array, short count)
{
    short i, j;
    int temp;

    for (i = 0; i < count; i++)
    {
        j = Random(count - i) + i - 1;
        temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void Shuffle(char *array, short size, short count)
{
    char temp[128];
    short j;
    short i;
    int r;

    switch (size)
    {
        case 1:
            Shuffle_Char(array, count);
            break;
        case 2:
            Shuffle_Sint((short *)array, count);
            break;
        case 4:
            Shuffle_Int((int *)array, count);
            break;
        default:
            for (i = 0; i < count; i++)
            {
                r = Random(count - i);
                j = r + i - 1;
                if (i != j)
                {
                    memcpy(temp, array + i * size, size);
                    memcpy(array + i * size, array + j * size, size);
                    memcpy(array + j * size, temp, size);
                }
                r = size * i;
            }
    }
}

short Star_To_Monster(short star_num)
{
    return star_num % 5 + 1;
}

char *Star_Name(int star_num)
{
    if (star_num < NUM_STARS)
        return star[star_num].name;
    return "Antares";
}

int Compare_Ratios(unsigned int a, unsigned int b, unsigned int c, unsigned int param_d)
{
    unsigned int r1;
    unsigned int d;
    int result;
    unsigned int r2;

    d = param_d;
    result = 2;
    do
    {
        if (a == 0)
            result = -(unsigned char)(c > 0);
        else if (c == 0)
            result = 1;
        else if (a < b)
        {
            if (c >= d || d / c < b / a)
                result = -1;
            else if (d / c <= b / a)
            {
                r1 = d % c;
                r2 = b % a;
                d = a;
                b = c;
                a = r1;
                c = r2;
            }
            else
                result = 1;
        }
        else
        {
            if (d > c)
                result = 1;
            else if (a / b < c / d)
                result = -1;
            else if (a / b <= c / d)
            {
                a = a % b;
                c = c % d;
            }
            else
                result = 1;
        }
    } while (result == 2);
    return result;
}

void Make_Player_Into_AI(int player_num)
{
    struct s_colony *c;

    player[player_num].type = Random(5);
    Update_Player_Ship_Designs(player_num);
    for (c = colony + NUM_COLONIES; c > colony; )
    {
        c--;
        if (c->owner == player_num)
            Clear_Colony_Queue(c - colony);
    }
    Do_Player_Colony_Calculations(player_num);
}

void Make_All_AI_Game(void)
{
    if (game_type == 0)
    {
        all_ai_game = 1;
        if (player[PLAYER_NUM].type == 100)
            Make_Player_Into_AI(PLAYER_NUM);
    }
    else
        Message_Box("This isn't a single player game, cheeky monkey!");
}

void Load_Russ_Strings(void)
{
    char file_name[20];
    char *p;

    sprintf(file_name, "rstring%d.lbx", settings[0xd2]);
    Farload_Data_Static(file_name, 0, russ_strings, 0, 1, 6500);
    p = Load_Colcalc_Strings(russ_strings);
    p = Load_Combfind_Strings(p);
    p = Load_Msg_Strings(p);
    p = Load_Netmox_Strings(p);
    p = Load_Netstart_Strings(p);
    p = Load_Netturn_Strings(p);
    Load_Report_Strings(p);
}
