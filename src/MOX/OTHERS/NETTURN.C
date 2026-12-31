/* NETTURN.C - network turn processing (Master of Orion II 1.31, D:\MOX\OTHERS\NETTURN.C). Draft reconstructed
   from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <string.h>

#pragma pack(1)
struct s_net_rec {                      /* 12 bytes */
    char f0;
    char f1[8];
    char f9;
    char fa;
    char fb;
};
struct s_net {
    char f000[0x99];
    char f99;                           /* +0x99 */
    short f9a;                          /* +0x9a */
    char f9c[0xa6 - 0x9c];
    long fa6;                           /* +0xa6 */
    short faa;                          /* +0xaa */
    short fac;                          /* +0xac */
    char *fae;                          /* +0xae */
    signed char fb2[8];                 /* +0xb2 */
    char next_turn[8];                  /* +0xba */
    short host;                         /* +0xc2 */
    signed char fc4;                    /* +0xc4 */
    char fc5;
    char fc6;                           /* +0xc6 */
    struct s_net_rec rec[15];           /* +0xc7 */
    char f17b;                          /* +0x17b */
    char f17c[0x187 - 0x17c];
    char f187;                          /* +0x187 */
    char f188[0x190 - 0x188];
    char f190;                          /* +0x190 */
    unsigned char ai_flags[8];          /* +0x191 (ours) */
    char f199[0x1a4 - 0x199];
    char f1a4;                          /* +0x1a4 */
    char f1a5;                          /* +0x1a5 */
    char f1a6[8];                       /* +0x1a6 */
    char f1ae[8];                       /* +0x1ae */
    signed char f1b6[8];                /* +0x1b6 */
    char f1be[0x1d0 - 0x1be];
    char f1d0[8];                       /* +0x1d0 */
    short f1d8;                         /* +0x1d8 */
    char f1da;
    char f1db[8];                       /* +0x1db */
    char f1e3[0x207 - 0x1e3];
    signed char f207;                   /* +0x207 */
};
void Mox_Send_Message(int to, int type, void *data, int size);
void Chat_Box_Input_Loop(void);
extern char *current_star_has_player;
extern char *current_star_has_nonplayer;
void Send_Game_Orders(void);
void Client_Combat_Loop(void);
extern char temp_string[];
extern short PLAYER_NUM;
struct s_player_nt {
    char f00[0x24];
    char f24;                           /* +0x24 */
    char f25[3];
    unsigned char f28;                  /* +0x28 */
    char f29[2];
    short net_id;                       /* +0x2b */
    char f2d[0xe72 - 0x2d];
    signed char fe72;                   /* +0xe72 */
    char fe73[0xea9 - 0xe73];
};
void Decode_Game_Orders(char *data, long size);
void Rebuild_WFI_List(void);
void Next_Turn(void);
void Broadcast_Game_Data_Differential(int a);
void Mox_Update(void);
#pragma pack(1)
struct s_vote_msg {
    int vote;
    char flag;
};
#pragma pack()
void Human_Surrenders(int p);
extern short current_screen;
extern short return_screen;
extern char previous_screen;
extern char *chat_info;
void Load_Net_Next_Turn_Screen(short n);
void Draw_Net_Next_Turn_Screen(void);
void Assign_Auto_Function(void (*f)(void), short n);
void Add_Net_Next_Turn_Fields(void);
int Mox_Play_Sound(short sound);
void Play_Loose_Flic(void);
int Net_Is_Sending(void);
void Net_Init_Host_Election(void);
extern char something_interesting_happened[];
extern short NUM_PLAYERS;
extern struct s_player_nt *player;
char Decode_Broadcast_Game_Data_Differential(char *data, long size, char a);
void Exit_With_Message(char *message);
void Pop_Block(char *block);
extern char *screen_seg;
void Update_Ship_Icons_In_Between_Turns(void);
void Mox_Net_Uninit(void);
extern unsigned char game_type;
#pragma pack()

extern struct s_net net;
extern short NUM_PLAYERS;
char *waiting_fmt;
static char *have_d_of_d_chunks_fmt;

char *Load_Netturn_Strings(char *buf)
{
    waiting_fmt = buf;
    buf += strlen(buf) + 1;
    have_d_of_d_chunks_fmt = buf;
    buf += strlen(buf) + 1;
    return buf;
}

static void Host_Next_Turn(void)
{
    int i;
    int ai;
    int id;
    int k;
    int j;

    net.fc5 = 0;
    for (i = NUM_PLAYERS; i > 0; ) {
        i--;
        ai = player[i].f28 != 100;
        if (ai || i == PLAYER_NUM || player[i].f24 != 0) {
            net.fc5++;
            net.f1a6[i] = 1;
        }
    }
    if (net.fc5 < NUM_PLAYERS)
        net.f17b = 9;
    else
        net.f17b = 0xb;
    while (net.f17b != 0xb) {
        j = 0;
        do {
            Chat_Box_Input_Loop();
            if (net.next_turn[j] != 0 && net.f1ae[j] != 0) {
                net.f1ae[j] = 0;
                net.fc4 = j;
            }
            j++;
        } while (net.fc4 == -1 && j < NUM_PLAYERS);
        if (net.fc4 != -1) {
            net.f17b = 0xa;
            Mox_Send_Message(player[net.fc4].net_id, 0xc, 0, 0);
            while (net.f17b == 0xa)
                Chat_Box_Input_Loop();
            Decode_Game_Orders(net.fae, net.fa6);
            net.fae = 0;
            Pop_Block(screen_seg);
            net.fac = 0;
            net.f1a6[net.fc4] = 1;
            net.fc4 = -1;
        }
    }
    Update_Ship_Icons_In_Between_Turns();
    Rebuild_WFI_List();
    net.f187 = 0;
    memset(net.rec, 0, 0xb4);
    for (k = NUM_PLAYERS; k > 0; ) {
        k--;
        net.rec[k].f9 = -1;
        net.rec[k].f0 = 0xe;
    }
    net.f17b = 0xe;
    Next_Turn();
    net.f1d8 = net.f9a;
    Net_Init_Host_Election();
    net.f1a4 = 0;
    for (i = NUM_PLAYERS; i > 0; ) {
        i--;
        if (i != PLAYER_NUM) {
            id = player[i].net_id;
            if (id != -1 && player[i].f24 != 0) {
                Mox_Send_Message(id, 0x3b, 0, 0);
                player[i].f28 = 0;
                player[i].net_id = -1;
                net.f99--;
                Mox_Update();
            }
        }
    }
    Broadcast_Game_Data_Differential(0);
    if (player[PLAYER_NUM].f24 == 0) {
        net.f1d0[PLAYER_NUM] = 1;
        memset(net.f1db, 0, 8);
        net.f17b = 4;
        for (i = NUM_PLAYERS; i > 0; ) {
            i--;
            net.rec[i].f0 = 4;
            net.rec[i].fb = -1;
        }
        Update_Ship_Icons_In_Between_Turns();
        if (net.f99 == 1) {
            Mox_Net_Uninit();
            game_type = 0;
            something_interesting_happened[PLAYER_NUM] = 1;
        }
    }
}

static char Must_Broadcast_AI_Player_Data(void)
{
    int i;
    int j;

    for (i = NUM_PLAYERS; i > 0; ) {
        i--;
        for (j = NUM_PLAYERS; j > 0; ) {
            j--;
            if ((net.ai_flags[i] >> j) & 1)
                return 1;
        }
    }
    return 0;
}

static void Client_Next_Turn(void)
{
    int has_player[23];
    int has_nonplayer;
    char ok;
    char more;

    has_player[22] = 0;
    Mox_Send_Message(net.host, 0xb, 0, 0);
    do {
        Chat_Box_Input_Loop();
    } while (net.f17b == 8);
    current_star_has_player = (char *)has_player;
    current_star_has_nonplayer = (char *)&has_nonplayer;
    while (Must_Broadcast_AI_Player_Data())
        Chat_Box_Input_Loop();
    Send_Game_Orders();
    Client_Combat_Loop();
    current_star_has_player = 0;
    current_star_has_nonplayer = 0;
    strcpy(temp_string, waiting_fmt);
    while (net.fac == 0 && player[PLAYER_NUM].f24 == 0)
        Chat_Box_Input_Loop();
    if (player[PLAYER_NUM].f24 == 0) {
        while (net.faa < net.fac) {
            sprintf(temp_string, have_d_of_d_chunks_fmt, net.faa, net.fac);
            Chat_Box_Input_Loop();
        }
        more = has_player[22] > 0;
        do {
            ok = Decode_Broadcast_Game_Data_Differential(net.fae, net.fa6, more);
            if (!ok)
                Exit_With_Message("craziness");
        } while (!ok);
        memset(net.f1db, 0, 8);
        net.fae = 0;
        Pop_Block(screen_seg);
        net.fac = 0;
        net.f17b = 4;
        Update_Ship_Icons_In_Between_Turns();
        if (net.f99 == 1) {
            Mox_Net_Uninit();
            game_type = 0;
        }
    }
    current_star_has_player = 0;
    current_star_has_nonplayer = 0;
}

void Net_Next_Turn(void)
{
    char chat[0x480];
    struct s_vote_msg msg;
    int i;
    int host;

    if (player[PLAYER_NUM].fe72 != -1) {
        Human_Surrenders(PLAYER_NUM);
        Mox_Net_Uninit();
        current_screen = 10;
        return_screen = 10;
        previous_screen = 10;
        return;
    }
    net.f1a5 = 0;
    net.f190 = 0;
    memset(chat, 0, 0x480);
    chat_info = chat;
    Load_Net_Next_Turn_Screen(0);
    Assign_Auto_Function(Draw_Net_Next_Turn_Screen, 1);
    Add_Net_Next_Turn_Fields();
    net.f17b = 8;
    net.next_turn[PLAYER_NUM] = 1;
    if (net.fb2[PLAYER_NUM] == -1)
        net.fb2[PLAYER_NUM] = PLAYER_NUM;
    msg.flag = 1;
    for (i = NUM_PLAYERS; i > 0; ) {
        i--;
        if (player[i].f28 == 100 && i != PLAYER_NUM) {
            msg.vote = net.fb2[PLAYER_NUM];
            Mox_Send_Message(player[i].net_id, 4, &msg, 5);
        }
        Chat_Box_Input_Loop();
    }
    do {
        host = -1;
        for (i = NUM_PLAYERS; i > 0; ) {
            i--;
            if (player[i].f28 == 100) {
                int v;

                v = net.fb2[i];
                if (v == -1) {
                    host = -1;
                    break;
                }
                if (host == -1) {
                    host = v;
                } else if (host != v) {
                    host = -1;
                    break;
                }
            }
        }
        if (host != -1)
            net.host = player[host].net_id;
        Chat_Box_Input_Loop();
    } while (net.host == -1);
    if (net.host == net.f9a)
        Host_Next_Turn();
    else
        Client_Next_Turn();
    net.f190 = 0;
    net.f1a5 = 0;
    chat_info = 0;
    if (player[PLAYER_NUM].f24 == 0) {
        Mox_Play_Sound(0x33);
        current_screen = 0x27;
    } else {
        Play_Loose_Flic();
        while (Net_Is_Sending())
            Mox_Update();
        Mox_Net_Uninit();
        game_type = 0;
        current_screen = 10;
    }
    previous_screen = 0x25;
}

void Net_Init_Host_Election(void)
{
    memset(net.fb2, -1, 8);
    memset(net.f1b6, -1, 8);
    memset(net.next_turn, 0, 8);
    net.host = -1;
    net.fc4 = -1;
    net.fc6 = 0;
    net.f207 = -1;
    memset(net.f1a6, 0, 8);
    memset(net.f1ae, 0, 8);
    memset(net.f1d0, 0, 8);
}
