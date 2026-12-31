/* LOSTSHIP.C - ships that end a turn out of supply range are lost (Master of Orion II 1.31,
   D:\MOX\OTHERS\LOSTSHIP.C). Reconstructed from ORION2.EXE; function names are Simtex's (debug info), records /
   fields / locals are ours. `changed` is never set: kept as the original's dead flag (volatile keeps it in memory). */

struct s_star { char data[0x71]; };
struct s_player { char f000[0x324]; short ship_range; char f326[0xea9 - 0x326]; };
struct s_ship {                         /* ours: 0x81 bytes */
    char f00[0x17];
    char flags[0x63 - 0x17];            /* +0x17: bit field tested with Test_Bit_Field */
    signed char owner;                  /* +0x63 */
    char status;                        /* +0x64 */
    short star;                         /* +0x65 */
    char f67[0x81 - 0x67];
};

extern struct s_star *star;
extern struct s_player *player;
extern struct s_ship *ship;
extern short NUM_STARS;
extern short NUM_SHIPS;
extern short NUM_PLAYERS;
char Star_In_Range_Of_Player(struct s_star *s, short player_index, short range);
short Test_Bit_Field(void *field, int bit);
void Update_Ship_Icons_In_Between_Turns(void);
void Process_Retreating_Ships(void);

static void Compute_Stars_In_Range_Of_Player(char *in_range, char *in_extended_range, short player_index)
{
    int i;
    int range;
    int extended_range;

    range = player[player_index].ship_range;
    extended_range = (range * 3 + 1) / 2;
    for (i = NUM_STARS; i > 0; ) {
        i--;
        in_range[i] = Star_In_Range_Of_Player(&star[i], player_index, range);
        in_extended_range[i] = Star_In_Range_Of_Player(&star[i], player_index, extended_range);
    }
}

static void Player_Lose_Out_Of_Range_Ships(char *in_range, char *in_extended_range, short player_index)
{
    volatile char changed;
    struct s_ship *s;

    for (s = &ship[NUM_SHIPS], changed = 0; s > ship; ) {
        s--;
        if (s->status == 0 && s->owner == player_index) {
            if (in_extended_range[s->star] == 0
             || (in_range[s->star] == 0 && Test_Bit_Field(s->flags, 11) == 0)) {
                s->status = 9;
            }
        }
    }
    if (changed) Update_Ship_Icons_In_Between_Turns();
}

void Lose_Out_Of_Range_Ships(void)
{
    char in_range[72];
    char in_extended_range[72];
    short i;

    for (i = NUM_PLAYERS; i > 0; ) {
        i--;
        Compute_Stars_In_Range_Of_Player(in_range, in_extended_range, i);
        Player_Lose_Out_Of_Range_Ships(in_range, in_extended_range, i);
        Process_Retreating_Ships();
    }
}
