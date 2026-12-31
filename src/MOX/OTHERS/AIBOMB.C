/* AIBOMB.C - AI ground invasion checks (Master of Orion II 1.31, D:\MOX\OTHERS\AIBOMB.C). Reconstructed from
   ORION2.EXE; function names are Simtex's (debug info), record fields, parameter and local names ours. */

#pragma pack(1)
struct s_invasion_info {                /* ours: one side of a ground combat, filled by Get_Invasion_Info */
    char f00[0x0c];
    short troops;                       /* +0x0c: the side's strength - ours */
    char f0e[0x16 - 0x0e];
    unsigned char state;                /* +0x16: < 4 after a round = the attacker won it - ours */
    char f17[0x37 - 0x17];
};

struct s_star_player {                  /* ours: current_star_has_player records, 11 bytes */
    char f00[8];
    short bonus;                        /* +8: added (x4) to the attacker's troops - ours */
    char f0a;
};
#pragma pack()

extern struct s_star_player *current_star_has_player;
struct s_colony { char f000[0x169]; };     /* ours: 361-byte colony records */
extern struct s_colony *colony;

void Get_Invasion_Info(int player_num, int star_num, struct s_colony *target, struct s_invasion_info *attacker,
                       struct s_invasion_info *defender);
void Resolve_Ground_Combat(struct s_invasion_info *attacker, struct s_invasion_info *defender);

char AI_Invasion_Will_Succeed(short star_player, int player_num, short star_num, struct s_colony *target)
{
    short rounds, wins;
    char result;
    struct s_invasion_info attacker, defender, saved_defender, saved_attacker;

    result = 0;
    Get_Invasion_Info(player_num, star_num, target, &attacker, &defender);
    if (current_star_has_player[star_player].bonus > 0)
    {
        attacker.troops += current_star_has_player[star_player].bonus * 4;
        attacker.state = 1;
        attacker.troops -= 2;
    }
    if (attacker.troops > 0)
    {
        saved_attacker = attacker;
        saved_defender = defender;
        rounds = 10;
        wins = 0;
        while (rounds > 0 && wins < 7 && rounds + wins >= 7)
        {
            rounds--;
            Resolve_Ground_Combat(&attacker, &defender);
            if (attacker.state < 4)
                wins++;
            attacker = saved_attacker;
            defender = saved_defender;
        }
        result = (wins >= 7);
    }
    return result;
}

char AI_Player_Invades(short unused, int player_num, short star_num, short colony_num)
{
    struct s_invasion_info attacker, defender;
    char result;

    result = 0;
    Get_Invasion_Info(player_num, star_num, &colony[colony_num], &attacker, &defender);
    if (attacker.troops != 0)
        result = 1;
    return result;
}
