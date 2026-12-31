/* AITRADE.C - AI acceptance of trade / research agreements (Master of Orion II 1.31, D:\MOX\OTHERS\AITRADE.C).
   Reconstructed from ORION2.EXE; function names are Simtex's (debug info), record fields are ours. */

struct s_player {
    char f000[0xac];
    short research_agreement_goal;          /* +0xac: compared with Base_Research_Agreement_Goal */
    char f0ae[0xb2 - 0xae];
    short trade_agreement_goal;             /* +0xb2: compared with Base_Trade_Agreement_Goal */
    char f0b4[0x5a4 - 0xb4];
    short trade_value[8];                   /* +0x5a4: per player */
    char f5b4[0x5c6 - 0x5b4];
    short research_value[8];                /* +0x5c6: per player */
    char f5d6[0x62f - 0x5d6];
    char has_trade_treaty[8];               /* +0x62f: per player */
    char has_research_treaty[8];            /* +0x637: per player */
    char f63f[0xea9 - 0x63f];
};

extern short NUM_PLAYERS;
short Base_Trade_Agreement_Goal(struct s_player *p, short other);
short Base_Research_Agreement_Goal(struct s_player *p, short other);

char AI_Agrees_To_Trade_Agreement(struct s_player *p, short other)
{
    short i;
    char agrees = 0;
    short total = 0;

    for (i = NUM_PLAYERS; i > 0; ) {
        i--;
        if (p->has_trade_treaty[i]) total += p->trade_value[i];
    }
    if (total >= 0 && Base_Trade_Agreement_Goal(p, other) < p->trade_agreement_goal) agrees = 1;
    return agrees;
}

char AI_Agrees_To_Research_Agreement(struct s_player *p, short other)
{
    short i;
    char agrees = 0;
    short total = 0;

    for (i = NUM_PLAYERS; i > 0; ) {
        i--;
        if (p->has_research_treaty[i]) total += p->research_value[i];
    }
    if (total >= 0 && Base_Research_Agreement_Goal(p, other) < p->research_agreement_goal) agrees = 1;
    return agrees;
}
