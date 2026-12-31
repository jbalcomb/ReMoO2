/* NETSTART.C - network game start (Master of Orion II 1.31, D:\MOX\OTHERS\NETSTART.C). Draft reconstructed from
   ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <time.h>
#include <string.h>

#pragma pack(1)
struct s_player {                       /* 3753 bytes */
    char f00[0x25];
    unsigned char race;                 /* +0x25 */
    unsigned char color;                /* +0x26 */
    char f27;
    unsigned char kind;                 /* +0x28 */
    char f29[0x2b - 0x29];
    short net_id;                       /* +0x2b */
    char f2d[0xea9 - 0x2d];
};
struct s_net_slot {                     /* 12 bytes (ours) */
    char f0;
    char f1[10];
    char fb;
};
struct s_net {
    char f00[0x11];
    char modem[0x94 - 0x11];            /* +0x11 */
    unsigned char mode;                 /* +0x94: 0 network, 1 modem, 2 null modem (ours) */
    int f95;                            /* +0x95 */
    char n_humans;                      /* +0x99 */
    short my_net_id;                    /* +0x9a */
    char f9c[0xa4 - 0x9c];
    short host_id;                      /* +0xa4 (ours) */
    long data_size;                     /* +0xa6 */
    short chunk;                        /* +0xaa */
    short n_chunks;                     /* +0xac */
    char *data;                         /* +0xae */
    char fb2[0xc7 - 0xb2];
    struct s_net_slot slot[8];          /* +0xc7 */
    char f127[0x17b - 0x127];
    char state;                         /* +0x17b */
    char f17c[0x1be - 0x17c];
    char game_name[0x1c7 - 0x1be];      /* +0x1be */
    char f1c7[0x1d0 - 0x1c7];           /* +0x1c7 */
    char f1d0[8];                       /* +0x1d0 */
    short f1d8;                         /* +0x1d8 */
    char f1da;                          /* +0x1da */
    char f1db[8];                       /* +0x1db */
    char f1e3[0x1fb - 0x1e3];
    char waiting;                       /* +0x1fb (ours) */
    char f1fc;
    char f1fd;                          /* +0x1fd */
};
struct s_net_version {                  /* 0x60 bytes (ours) */
    char f00[6];
    int ids[8];                         /* +0x06 */
    char f26[2];
    char n;                             /* +0x28 */
    char f29[5];
    char date[0x60 - 0x2e];             /* +0x2e */
};
struct s_net_start {                    /* 0x60 bytes (ours) */
    int host;                           /* +0x00 */
    short n;                            /* +0x04 */
    int ids[8];                         /* +0x06 */
    char settings[8];                   /* +0x26 */
    char date[0x60 - 0x2e];             /* +0x2e */
};
struct s_mp_screen_ns {
    char f00[0xed];
    short go;                           /* +0xed */
};
struct s_star_ns {                      /* 113 bytes */
    char f00[0x6f];
    char f6f;                           /* +0x6f */
    char f70;
};
#pragma pack()

static char *answering_failed_error;
static char *windows_string;
static char *comm_failure_string;
static char *game_full_string;
static char *really_begin_game_with_unused_slots_msg;
static char *no_more_player_slots_error;
static char *really_start_with_only_1_msg;
static char *dialing_failed_error;
static char *receiving_chunk_d_of_d;

extern struct s_player *player;
extern struct s_net net;
extern short PLAYER_NUM;
extern char race_flag[];
extern char color_flag[];

void Mox_Update(void);
int Net_Init(int a, int b, int c, int d);
int Net_Create_Game(int a, int b, int c, int d, int e);
void Net_Uninit(void);
int Net_Get_Users(void *buf);
int Modem_Reset(struct s_modem_init_string *init);
int Modem_Answer(void);
int Modem_Connected(void);
void Message_Box(char *message);
int Modem_Dial_Number(struct s_modem_init_string *init);
void Get_Modem_Error(char *buf);
void Mox_Send_Message(int to, unsigned short type, void *data, unsigned short size);
short Race_Selection_Screen(struct s_player *new_player);
void Reload_Generating_Map_Info(void);
void Fade_Into_Screen(void (*draw)(void), char *flag, short palette);
void Draw_Join_Net_Screen(void);
short Get_Input(void);
void _TOGGLE_PAGES(void);
void Reload_Getting_Data_Info(void);
extern char temp_string[];
extern char *waiting_fmt;
void Set_Page_Off(void);
void Draw_SendGet_Net_Info_Screen(void);
void Assign_Auto_Function(void (*f)(void), short n);
int sprintf(char *buf, const char *fmt, ...);
void Decode_Broadcast_Game_Data_Differential(char *data, long size, char a);
extern char *screen_seg;
void Pop_Block(char *block);
void Init_New_Session(void);
void Clear_Fields(void);
void Deactivate_Auto_Function(void);
extern char settings[];
void Init_Main_Screen(short n);
void Harold_Init(void);
void Set_Defaults(void);
extern char main_screen_fade_in_flag;
void Update_Ship_Icons_In_Between_Turns(void);
extern short NUM_PLAYERS;
short Choose_Network_Plyrs_Screen(short *pos, char *taken, char a, char b);
short Add_Hidden_Field(short xmin, short ymin, short xmax, short ymax, char *hotkey, unsigned short button_sound);
void Net_Init_Host_Election(void);
void Reload_Initializing_Net_Info(void);
int Windows_Check(void);
extern short current_screen;
void Reload_Wait_For_Race_Info(void);
void Draw_Wait_For_Race_Info_Screen(void);
void Init_New_Game(short a, short b, short c, short d, short e, short f);
int Random(int n);
char Start_Net_Screen(void);
void *memset(void *p, int c, unsigned n);
extern struct s_mp_screen_ns *mp_screen;
extern struct s_star_ns *star;
extern short NUM_STARS;
extern char NUM_NEBULAS;
extern int num_net_players;
void Set_Null_Modem_Host(void);
void Null_Autofunction(void);
short Confirmation_Box(char *text);
void Net_Disable_New_Players(void);
void Make_Player_Into_AI(int player_num);
void Do_Player_Colony_Calculations(short player_num);
void Reload_Sending_Data_Info(void);
void Broadcast_Game_Data_Differential(char a);
unsigned Net_Id_To_Player_Id(int id);
void Send_Pick_Your_Position(int to);
void Reload_Waiting_For_Joiners_Screen(void);
void Add_Waiting_For_Joiners_Field(void);
char Load_Net_Screen(void);
void Draw_Wait_For_New_Joiners_Screen(void);
void Receive_Message(unsigned short from, unsigned short id, unsigned short len, char *data);
void Choose_Multi_Network_Game_Screen(void);
int Net_Join_Game(char *game, char *a, char *name);
void Set_Null_Modem_Slave(void);
int Net_Host_ID(void);
void Reload_Join_Net_Screen(void);
extern char *nebula_screen_seg;
static char Net_Pick_Position(void);

char *Load_Netstart_Strings(char *buf)
{
    windows_string = buf;
    buf += strlen(buf) + 1;
    comm_failure_string = buf;
    buf += strlen(buf) + 1;
    game_full_string = buf;
    buf += strlen(buf) + 1;
    receiving_chunk_d_of_d = buf;
    buf += strlen(buf) + 1;
    answering_failed_error = buf;
    buf += strlen(buf) + 1;
    no_more_player_slots_error = buf;
    buf += strlen(buf) + 1;
    dialing_failed_error = buf;
    buf += strlen(buf) + 1;
    really_begin_game_with_unused_slots_msg = buf;
    buf += strlen(buf) + 1;
    really_start_with_only_1_msg = buf;
    buf += strlen(buf) + 1;
    return buf;
}

static int Russ_Net_Init(int a, int b, int c, int d)
{
    int r;

    Mox_Update();
    r = Net_Init(a, b, c, d);
    Mox_Update();
    return r;
}

static int Russ_Net_Create_Game(int a, int b, int c, int d, int e)
{
    int r;

    Mox_Update();
    r = Net_Create_Game(a, b, c, d, e);
    Mox_Update();
    return r;
}

void Mox_Net_Uninit(void)
{
    struct s_player *p;

    Net_Uninit();
    for (p = &player[8]; p > player;) {
        p--;
        p->net_id = -1;
    }
    net.f1da = 0;
}

void Dump_Users(void)
{
    char buf[20];
    int n;

    n = Net_Get_Users(buf);
    while (n != 0)
        n--;
}

static char Net_Select_Race(void)
{
    char flag;

    Race_Selection_Screen(&player[PLAYER_NUM]);
    player[PLAYER_NUM].kind = 100;
    Reload_Generating_Map_Info();
    Fade_Into_Screen(Draw_Join_Net_Screen, &flag, 11);
    Draw_Join_Net_Screen();
    _TOGGLE_PAGES();
    net.n_chunks = 0;
    net.state = 7;
    Mox_Send_Message(net.host_id, 1, &player[PLAYER_NUM], 0xea9);
    while (net.n_chunks == 0) {
        Get_Input();
        Draw_Join_Net_Screen();
        _TOGGLE_PAGES();
    }
    Reload_Getting_Data_Info();
    strcpy(temp_string, waiting_fmt);
    Set_Page_Off();
    Draw_SendGet_Net_Info_Screen();
    Assign_Auto_Function(Draw_SendGet_Net_Info_Screen, 2);
    for (;;) {
        _TOGGLE_PAGES();
        if (net.chunk >= net.n_chunks)
            break;
        sprintf(temp_string, receiving_chunk_d_of_d, net.chunk + 1, net.n_chunks);
        Draw_SendGet_Net_Info_Screen();
        Get_Input();
    }
    Decode_Broadcast_Game_Data_Differential(net.data, net.data_size, 1);
    memset(net.f1db, 0, 8);
    net.data = 0;
    Pop_Block(screen_seg);
    net.n_chunks = 0;
    net.state = 4;
    Init_New_Session();
    Clear_Fields();
    Deactivate_Auto_Function();
    Init_Main_Screen(settings[0xd6]);
    Harold_Init();
    Set_Defaults();
    main_screen_fade_in_flag = 1;
    Update_Ship_Icons_In_Between_Turns();
    return 1;
}

static char Net_Pick_Position(void)
{
    char taken[8];
    int n;
    short pos;

    for (n = NUM_PLAYERS; n > 0; ) {
        n--;
        taken[n] = player[n].net_id != -1;
    }
    if (Choose_Network_Plyrs_Screen(&pos, taken, 0, 1) == -1) {
        n = -1;
        Mox_Send_Message(net.host_id, 0x21, &n, 4);
        return 0;
    }
    Clear_Fields();
    Add_Hidden_Field(0, 0, 639, 479, "", 0);
    n = pos;
    net.state = 7;
    Mox_Send_Message(net.host_id, 0x21, &n, 4);
    Assign_Auto_Function(Draw_SendGet_Net_Info_Screen, 2);
    Reload_Getting_Data_Info();
    strcpy(temp_string, waiting_fmt);
    while (net.n_chunks == 0) {
        Get_Input();
        Set_Page_Off();
        Draw_SendGet_Net_Info_Screen();
        _TOGGLE_PAGES();
    }
    while (net.chunk < net.n_chunks) {
        sprintf(temp_string, receiving_chunk_d_of_d, net.chunk + 1, net.n_chunks);
        Get_Input();
        Draw_SendGet_Net_Info_Screen();
        _TOGGLE_PAGES();
    }
    Decode_Broadcast_Game_Data_Differential(net.data, net.data_size, 1);
    memset(net.f1db, 0, 8);
    net.data = 0;
    Pop_Block(screen_seg);
    net.n_chunks = 0;
    temp_string[0] = 0;
    net.n_humans = 0;
    PLAYER_NUM = -1;
    for (n = NUM_PLAYERS; n > 0; ) {
        n--;
        if (player[n].kind == 100) {
            net.n_humans++;
            if (player[n].net_id == net.my_net_id)
                PLAYER_NUM = n;
        }
    }
    net.state = 4;
    Init_New_Session();
    Clear_Fields();
    Deactivate_Auto_Function();
    Init_Main_Screen(settings[0xd6]);
    Harold_Init();
    Set_Defaults();
    main_screen_fade_in_flag = 1;
    Update_Ship_Icons_In_Between_Turns();
    return 1;
}

static char Do_Answer(void)
{
    clock_t start;
    char ok;

    start = clock();
    Modem_Reset(net.modem);
    ok = Modem_Answer();
    if (ok) {
        while (!Modem_Connected() && clock() - start < 9000)
            Mox_Update();
        ok = Modem_Connected();
    }
    if (!ok) {
        Message_Box(answering_failed_error);
        Net_Uninit();
    }
    return ok;
}

char Join_Net_Screen(void)
{
    short zero;
    char result;
    char flag;
    char ok;

    net.state = 5;
    Net_Init_Host_Election();
    Reload_Initializing_Net_Info();
    Assign_Auto_Function(Draw_Join_Net_Screen, 1);
    result = 0;
    Fade_Into_Screen(Draw_Join_Net_Screen, &flag, 11);
    Draw_Join_Net_Screen();
    _TOGGLE_PAGES();
    if (net.mode == 0 && Windows_Check()) {
        result = 0;
        Message_Box(windows_string);
        net.state = 0;
        current_screen = 15;
    } else {
        Mox_Update();
    }
    if (!Russ_Net_Init(net.mode, 0x17, (int)Receive_Message, (int)&net)) {
        Mox_Update();
        result = 0;
        Message_Box(comm_failure_string);
        net.state = 0;
        current_screen = 15;
    } else {
        if (net.mode == 0) {
            Choose_Multi_Network_Game_Screen();
            if (net.game_name[0] == 0) {
                net.state = 0;
                current_screen = 15;
                return 0;
            }
            if (!Net_Join_Game(net.game_name, "", "myname")) {
                Message_Box(game_full_string);
                net.state = 0;
                current_screen = 15;
                ok = 0;
                Mox_Net_Uninit();
                return ok;
            }
        } else {
            Set_Null_Modem_Slave();
            if (net.mode == 1 && !Do_Answer()) {
                current_screen = 15;
                zero = 0;
                net.state = zero;
                return 0;
            }
        }
        net.f1da = 1;
        net.my_net_id = Net_Host_ID();
        Reload_Join_Net_Screen();
        Clear_Fields();
        Add_Hidden_Field(0, 0, 639, 479, "", 0);
        Assign_Auto_Function(Draw_Join_Net_Screen, 2);
        memset(color_flag, 0, 8);
        memset(race_flag, 0, 14);
        while (net.state == 5) {
            Get_Input();
            Draw_Join_Net_Screen();
            _TOGGLE_PAGES();
        }
        if (net.state == 0x2d) {
            net.state = 0;
            current_screen = 15;
            Mox_Net_Uninit();
            Message_Box(no_more_player_slots_error);
            return 0;
        } else if (net.state == 6) {
            Mox_Send_Message(net.host_id, 0x42, &nebula_screen_seg, 4);
            result = Net_Select_Race();
        } else if (net.state == 0x2c) {
            Mox_Send_Message(net.host_id, 0x42, &nebula_screen_seg, 4);
            result = Net_Pick_Position();
            if (!result) {
                current_screen = 15;
                net.state = 0;
                Mox_Net_Uninit();
            }
        }
    }
    return result;
}

static char Do_Dial(char *number)
{
    char buf[80];
    clock_t start;
    char ok;

    start = clock();
    ok = Modem_Dial_Number(number);
    if (ok) {
        Get_Modem_Error(buf);
        if (strlen(buf) > 1) {
            Message_Box(buf);
            Net_Uninit();
            return 0;
        }
        while (!Modem_Connected() && clock() - start < 9000)
            Mox_Update();
        ok = Modem_Connected();
    }
    if (!ok) {
        Message_Box(dialing_failed_error);
        Net_Uninit();
    }
    return ok;
}

char Load_Net_Screen(void)
{
    char result;
    char taken[8];
    char flag;
    int mode;
    struct s_star_ns *st;
    int j;
    int sent;
    short pos;
    int n;
    int i;
    int k;
    struct s_player *p;
    struct s_net_version ver;
    unsigned char users[256];
    char done;

    net.state = 0x24;
    Net_Init_Host_Election();
    Reload_Initializing_Net_Info();
    Assign_Auto_Function(Draw_Join_Net_Screen, 1);
    Fade_Into_Screen(Draw_Join_Net_Screen, &flag, 11);
    Draw_Join_Net_Screen();
    _TOGGLE_PAGES();
    if (net.mode == 0 && Windows_Check()) {
        Message_Box(windows_string);
        net.state = 0;
        current_screen = 15;
        result = 0;
    } else {
        mode = net.mode;
        Mox_Update();
        n = Net_Init(mode, 0x17, Receive_Message, (int)&net);
        Mox_Update();
        if (!n) {
            Message_Box(comm_failure_string);
            net.state = 0;
            current_screen = 15;
            result = 0;
        } else {
            if (net.mode == 0 && !Russ_Net_Create_Game(0x17, (int)net.game_name, 8, (int)"", (int)"myname")) {
                Message_Box(comm_failure_string);
                net.state = 0;
                current_screen = 15;
                Mox_Net_Uninit();
                result = 0;
            } else {
                if (net.mode == 2 || net.mode == 1) {
                    Set_Null_Modem_Host();
                    if (net.mode == 1 && !Do_Dial(net.modem)) {
                        net.state = 0;
                        current_screen = 15;
                        return 0;
                    }
                }
                Clear_Fields();
                Add_Hidden_Field(0, 0, 639, 479, "", 0);
                Assign_Auto_Function(Null_Autofunction, 2);
                net.f1da = 1;
                net.host_id = net.my_net_id = Net_Host_ID();
                net.f1fd = nebula_screen_seg != 0;
                memset(taken, 0, sizeof(taken));
                k = Choose_Network_Plyrs_Screen(&pos, taken, 0, 1);
                Clear_Fields();
                Add_Hidden_Field(0, 0, 639, 479, "", 0);
                if (k == -1) {
                    net.state = 0;
                    current_screen = 15;
                    return 0;
                }
                taken[pos] = 1;
                player[pos].net_id = net.my_net_id;
                sent = 1;
                PLAYER_NUM = pos;
                done = 0;
                net.f95 = -1;
                Assign_Auto_Function(Draw_Wait_For_New_Joiners_Screen, 2);
                Reload_Waiting_For_Joiners_Screen();
                Clear_Fields();
                Add_Waiting_For_Joiners_Field();
                net.n_humans = 0;
                for (i = NUM_PLAYERS; i > 0;) {
                    i--;
                    if (player[i].kind == 100)
                        net.n_humans++;
                }
                while (!done) {
                    if (net.f95 == -1) {
                        n = Net_Get_Users(users);
                        while (n > 0 && net.f95 == -1) {
                            if (Net_Id_To_Player_Id(users[--n]) == -1) {
                                sent++;
                                Send_Pick_Your_Position(net.f95 = users[n]);
                            }
                        }
                    }
                    Draw_Wait_For_New_Joiners_Screen();
                    _TOGGLE_PAGES();
                    if (net.f95 == -1) {
                        if (sent == net.n_humans)
                            done = 1;
                        else if (sent == 2 && (net.mode == 1 || net.mode == 2))
                            done = 1;
                        else if (sent == Net_Get_Users(0) && Get_Input() == mp_screen->go) {
                            if (sent < net.n_humans)
                                done = Confirmation_Box(really_begin_game_with_unused_slots_msg);
                            else
                                done = 1;
                        }
                    }
                    Mox_Update();
                    Draw_Wait_For_New_Joiners_Screen();
                    _TOGGLE_PAGES();
                }
                if (net.mode == 0 || net.mode == 3)
                    Net_Disable_New_Players();
                Assign_Auto_Function(Null_Autofunction, 2);
                net.n_humans = 0;
                for (i = NUM_PLAYERS; i > 0;) {
                    i--;
                    p = &player[i];
                    if (p->net_id == -1) {
                        if (p->kind == 100)
                            Make_Player_Into_AI(i);
                    } else {
                        p->kind = 100;
                        net.n_humans++;
                    }
                }
                for (i = NUM_PLAYERS; i > 0;) {
                    i--;
                    Do_Player_Colony_Calculations(i);
                }
                if (!net.f1fd) {
                    NUM_NEBULAS = 0;
                    for (st = &star[NUM_STARS]; st > star;) {
                        st--;
                        st->f6f = 0;
                    }
                }
                temp_string[0] = 0;
                Reload_Sending_Data_Info();
                Set_Page_Off();
                Draw_SendGet_Net_Info_Screen();
                Assign_Auto_Function(Draw_SendGet_Net_Info_Screen, 2);
                _TOGGLE_PAGES();
                for (i = NUM_PLAYERS; i > 0;) {
                    i--;
                    net.slot[i].f0 = 4;
                    net.slot[i].fb = -1;
                }
                ver.n = NUM_PLAYERS;
                for (j = NUM_PLAYERS; j > 0;) {
                    j--;
                    ver.ids[j] = player[j].net_id;
                }
                sprintf(ver.date, "%s", "Mar 26 1997");
                Mox_Send_Message(0x7ffe, 0x2a, &ver, 0x60);
                num_net_players = net.n_humans;
                net.f1d8 = net.my_net_id;
                Broadcast_Game_Data_Differential(1);
                net.f1d0[PLAYER_NUM] = 1;
                memset(net.f1db, 0, 8);
                net.state = 4;
                Clear_Fields();
                Deactivate_Auto_Function();
                Init_Main_Screen((unsigned char)settings[0xd6]);
                Harold_Init();
                main_screen_fade_in_flag = 1;
                Set_Defaults();
                Update_Ship_Icons_In_Between_Turns();
                result = 1;
            }
        }
    }
    return result;
}

char Start_Net_Screen(void)
{
    struct s_net_start msg;
    unsigned char users2[20];
    char used[8];
    char flag;
    char ok;
    int n;
    char r;
    int k;
    unsigned char users1[20];
    int j;
    int mode;
    int m;
    int c;
    unsigned char users[256];
    int cnt;
    int input;
    short sj;
    short np;

    net.state = 1;
    Net_Init_Host_Election();
    Reload_Initializing_Net_Info();
    Assign_Auto_Function(Draw_Join_Net_Screen, 1);
    Fade_Into_Screen(Draw_Join_Net_Screen, &flag, 11);
    Draw_Join_Net_Screen();
    _TOGGLE_PAGES();
    if (net.mode == 0 && Windows_Check()) {
        Message_Box(windows_string);
        net.state = 0;
        current_screen = 15;
        r = 0;
        goto done;
    }
    mode = net.mode;
    Mox_Update();
    n = Net_Init(mode, 0x17, (int)Receive_Message, (int)&net);
    Mox_Update();
    if (!n) {
        net.state = 0;
        Message_Box(comm_failure_string);
        current_screen = 15;
        r = 0;
        goto done;
    }
    if (net.mode == 0 && !Russ_Net_Create_Game(0x17, (int)net.game_name, 8, (int)"", (int)"myname")) {
        Message_Box(comm_failure_string);
        net.state = 0;
        current_screen = 15;
        Mox_Net_Uninit();
        r = 0;
        goto done;
    }
    if (net.mode == 2 || net.mode == 1) {
        Set_Null_Modem_Host();
        if (net.mode == 1 && !Do_Dial(net.modem)) {
            current_screen = 15;
            net.state = 0;
            ok = 0;
            return ok;
        }
    }
    net.f1da = 1;
    net.host_id = net.my_net_id = Net_Host_ID();
    net.f1fd = nebula_screen_seg != 0;
    if (net.mode == 0 || net.mode == 3) {
        Reload_Waiting_For_Joiners_Screen();
        Clear_Fields();
        Add_Waiting_For_Joiners_Field();
        Assign_Auto_Function(Draw_Wait_For_New_Joiners_Screen, 2);
        Draw_Wait_For_New_Joiners_Screen();
        _TOGGLE_PAGES();
        do {
            input = Get_Input();
            Draw_Wait_For_New_Joiners_Screen();
            _TOGGLE_PAGES();
            if (input && Net_Get_Users(0) == 1)
                input = Confirmation_Box(really_start_with_only_1_msg);
        } while (!input && Net_Get_Users(0) < settings[0xd5]);
        Net_Disable_New_Players();
    }
    net.n_humans = Net_Get_Users(users);
    if ((unsigned char)net.n_humans > (unsigned char)settings[0xd5])
        net.n_humans = settings[0xd5];
    n = Net_Get_Users(users1);
    while (n)
        --n;
    net.state = 2;
    memset(msg.ids, 0, sizeof(msg.ids));
    PLAYER_NUM = -1;
    for (k = (unsigned char)net.n_humans; k > 0;) {
        (player + k - 1)->net_id = users[k - 1];
        msg.ids[k - 1] = users[k - 1];
        if (users[--k] == net.my_net_id)
            PLAYER_NUM = k;
        for (sj = 0; sj < k; sj++)
            ;
    }
    if (PLAYER_NUM == -1) {
        player[0].net_id = net.my_net_id;
        PLAYER_NUM = 0;
        msg.ids[0] = net.my_net_id;
    }
    n = Net_Get_Users(users2);
    while (n)
        n--;
    NUM_PLAYERS = np = (unsigned char)settings[0xd5];
    msg.n = (unsigned char)net.n_humans;
    msg.host = net.my_net_id;
    msg.settings[0] = settings[2];
    msg.settings[1] = settings[0xd4];
    msg.settings[2] = settings[0xd5];
    msg.settings[3] = settings[0xd6];
    msg.settings[4] = settings[0xd7];
    msg.settings[5] = settings[0xd8];
    msg.settings[6] = settings[0xd9];
    msg.settings[7] = settings[0xd3];
    sprintf(msg.date, "%s", "Mar 26 1997");
    memset(net.f9c, 0, 8);
    memset(color_flag, 0, 8);
    memset(race_flag, 0, 14);
    memset(net.f1c7, 0, 8);
    net.state = 3;
    for (k = NUM_PLAYERS; k > 0;) {
        k--;
        player[k].color = 8;
    }
    Race_Selection_Screen(&player[PLAYER_NUM]);
    net.f1c7[PLAYER_NUM] = 1;
    player[PLAYER_NUM].kind = 100;
    Mox_Update();
    Mox_Send_Message(0x7ffe, 0, &msg, 0x60);
    Reload_Wait_For_Race_Info();
    Fade_Into_Screen(Draw_Join_Net_Screen, &flag, 11);
    net.f9c[PLAYER_NUM] = 1;
    cnt = 0;
    while (cnt < (unsigned char)net.n_humans) {
        Draw_Wait_For_Race_Info_Screen();
        cnt = 0;
        for (k = NUM_PLAYERS; k > 0;) {
            k--;
            if (net.f9c[k])
                cnt++;
        }
        Get_Input();
        _TOGGLE_PAGES();
    }
    Clear_Fields();
    Deactivate_Auto_Function();
    Init_New_Game((unsigned char)settings[0xd4], (unsigned char)settings[0xd6], (unsigned char)settings[0xd7],
                  (unsigned char)settings[0xd5], (unsigned char)settings[0xd8], (unsigned char)settings[0xd9]);
    for (k = (unsigned char)net.n_humans; k < NUM_PLAYERS; k++)
        player[k].net_id = -1;
    memset(used, 0, sizeof(used));
    for (k = 0; k < NUM_PLAYERS; k++)
        if (player[k].color != 8)
            used[player[k].color] = 1;
    for (k = 0; k < NUM_PLAYERS; k++) {
        if (player[k].color == 8) {
            c = -1;
            m = 0;
            for (j = 8; j > 0;) {
                j--;
                if (!used[j] && Random(++m) == 1)
                    c = j;
            }
            player[k].color = c;
            used[c] = 1;
        }
    }
    Reload_Sending_Data_Info();
    Set_Page_Off();
    Draw_SendGet_Net_Info_Screen();
    Assign_Auto_Function(Draw_SendGet_Net_Info_Screen, 2);
    _TOGGLE_PAGES();
    if (!net.f1fd)
        NUM_NEBULAS = 0;
    for (k = NUM_PLAYERS; k > 0;) {
        k--;
        net.slot[k].f0 = 4;
        net.slot[k].fb = -1;
    }
    num_net_players = (unsigned char)net.n_humans;
    net.f1d8 = net.my_net_id;
    Broadcast_Game_Data_Differential(1);
    net.f1d0[PLAYER_NUM] = 1;
    memset(net.f1db, 0, 8);
    net.state = 4;
    Clear_Fields();
    Deactivate_Auto_Function();
    Init_Main_Screen((unsigned char)settings[0xd6]);
    Harold_Init();
    Set_Defaults();
    main_screen_fade_in_flag = 1;
    Update_Ship_Icons_In_Between_Turns();
    r = 1;
done:
    return r;
}

char Request_Banner_Color(unsigned char color)
{
    if (color_flag[color] != 0)
        return 0;
    Mox_Send_Message(net.host_id, 44, &color, 1);
    while (color_flag[color] == 0)
        Mox_Update();
    return player[PLAYER_NUM].color == color;
}

char Request_Race(unsigned char race)
{
    while (net.waiting)
        Mox_Update();
    player[PLAYER_NUM].race = 14;
    if (race_flag[race])
        return 0;
    Mox_Send_Message(net.host_id, 0x3a, &race, 1);
    while (!race_flag[race])
        Mox_Update();
    return player[PLAYER_NUM].race == race;
}

void Unrequest_Race(unsigned char race)
{
    race_flag[race] = 0;
    net.waiting = 1;
    Mox_Send_Message(net.host_id, 0x3e, &race, 1);
}
