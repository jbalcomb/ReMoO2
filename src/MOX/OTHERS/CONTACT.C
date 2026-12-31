/* CONTACT.C - which players are in contact / in range of each other (Master of Orion II 1.31,
   D:\MOX\OTHERS\CONTACT.C). Reconstructed from ORION2.EXE; the function name is Simtex's (debug info), record
   fields and local names are ours. */

#include <string.h>

#define ST_FALSE      0
#define ST_TRUE       1
#define ST_UNDEFINED -1               /* unused record */
#define MAX_PLAYERS   8

struct s_star { char data[0x71]; };     /* ours: 113-byte star records */

struct s_planet {                       /* ours: 17-byte planet records */
    short colony;
    unsigned char star;                 /* +2 */
    char f03[0x11 - 3];
};

struct s_colony {                       /* ours: 361-byte colony records */
    signed char owner;
    char f001;
    short planet;                       /* +2: -1 = unused record */
    char f004[0x169 - 4];
};

struct s_player {                       /* ours */
    char f000[0x584];
    char contact[8];                    /* +0x584 */
    unsigned char new_contacts;         /* +0x58c: bit per player met this turn */
    char contact_count[8];              /* +0x58d */
    char in_range[8];                   /* +0x595 */
    char f59d[0x62f - 0x59d];
    char f62f[8];                       /* +0x62f: cleared on losing contact */
    char f637[8];                       /* +0x637: cleared on losing contact */
    char f63f[0xea9 - 0x63f];
};

extern struct s_star *star;
extern struct s_planet *planet;
extern struct s_colony *colony;
extern struct s_player *player;
extern short NUM_PLAYERS;
extern short NUM_COLONIES;
extern char something_interesting_happened[];

char Star_In_Extended_Range_Of_Player(struct s_star *s, short player_num);
char Star_In_Normal_Range_Of_Player(struct s_star *s, short player_num);
void Bring_Home_Spies_Vs(int player_num, int target);

void Compute_Contacts(void)
{
    struct s_colony *c1;
    short i;
    char old_contact[MAX_PLAYERS][MAX_PLAYERS];
    struct s_player *p;

    for (i = NUM_PLAYERS; i > 0; )
    {
        char *contacts;

        i--;
        contacts = player[i].contact;
        memcpy(old_contact[i], contacts, 8);
        memset(contacts, 0, 8);
        memset(player[i].in_range, 0, 8);
        player[i].in_range[i] = ST_TRUE;
        player[i].new_contacts = 0;
        contacts[i] = ST_TRUE;
    }
    for (c1 = &colony[NUM_COLONIES]; c1 > colony; )
    {
        struct s_colony *c2;
        struct s_star *s1;
        struct s_player *p1;

        c1--;
        if (c1->planet == ST_UNDEFINED)
            continue;
        p1 = &player[c1->owner];
        s1 = &star[planet[c1->planet].star];
        for (c2 = &colony[c1 - colony]; c2 > colony; )
        {
            char in_contact;
            struct s_player *p2;

            c2--;
            if (c2->planet == ST_UNDEFINED)
                continue;
            p2 = &player[c2->owner];
            in_contact = ST_FALSE;
            if (Star_In_Extended_Range_Of_Player(&star[planet[c2->planet].star], c1->owner))
            {
                in_contact = ST_TRUE;
                if (Star_In_Normal_Range_Of_Player(&star[planet[c2->planet].star], c1->owner))
                    p1->in_range[c2->owner] = ST_TRUE;
            }
            if (Star_In_Extended_Range_Of_Player(s1, c2->owner))
            {
                in_contact = ST_TRUE;
                if (Star_In_Normal_Range_Of_Player(s1, c2->owner))
                    p2->in_range[c1->owner] = ST_TRUE;
            }
            if (in_contact)
            {
                p1->contact[c2->owner] = ST_TRUE;
                p2->contact[c1->owner] = ST_TRUE;
            }
        }
    }
    for (i = NUM_PLAYERS; i > 0; )
    {
        char changed;
        char *contacts;
        short j;

        i--;
        changed = ST_FALSE;
        contacts = player[i].contact;
        for (j = NUM_PLAYERS; j > 0; )
        {
            j--;
            if (old_contact[i][j] != contacts[j])
            {
                changed = ST_TRUE;
                if (old_contact[i][j] == ST_FALSE)
                {
                    player[i].new_contacts |= 1 << j;
                    player[i].contact_count[j]++;
                }
                break;
            }
        }
        if (changed)
            something_interesting_happened[i] = ST_TRUE;
    }
    for (p = &player[NUM_PLAYERS]; p > player; )
    {
        short j;

        p--;
        for (j = NUM_PLAYERS; j > 0; )
        {
            j--;
            if (p->contact[j] == ST_FALSE)
            {
                p->f62f[j] = 0;
                p->f637[j] = 0;
                Bring_Home_Spies_Vs(p - player, j);
                Bring_Home_Spies_Vs(j, p - player);
            }
        }
    }
}
