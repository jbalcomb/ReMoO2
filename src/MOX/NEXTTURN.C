/* NEXTTURN.C - the end of a turn: every turn phase in order, the autosave, the end-of-game checks (Master of
   Orion II 1.31, L:\MOX\NEXTTURN.C). Reconstructed from ORION2.EXE; function and variable names are Simtex's
   (debug info), record fields, parameter and local names ours. */

#include <string.h>

struct s_mouse_list {                   /* fields.c */
    short image_num;
    short center_offset;
    short x1;
    short y1;
    short x2;
    short y2;
};

struct s_player {                       /* ours */
    char f000[0x24];
    char f024;                          /* +0x24: tested by Get_Winner - ours, meaning unknown */
    char f025[0x2d - 0x25];
    char f02d;                          /* +0x2d: cleared at the end of every turn */
    char f02e[0x1f0 - 0x2e];
    char f1f0;                          /* +0x1f0: tested by Get_Winner / Next_Turn - ours */
    char f1f1[0xea9 - 0x1f1];
};

extern unsigned char game_type;
extern char settings[];                 /* MOX.C; [11] = autosave, [0xd3] = Antarans attack - ours */
extern char antarans[];                 /* MOX.C; [0x3c] - ours */
extern char all_ai_game;
extern int stardate;
extern char in_auto_next_turn_mode;
extern struct s_mouse_list mouse_list_arrow[];
extern char save_game_description[10][37];
extern short return_screen;
extern short current_screen;
extern short PLAYER_NUM;
extern short NUM_PLAYERS;
extern short council_winner;
extern short old_system_index;
extern struct s_player *player;

void Null_Autofunction(void);
void Assign_Auto_Function(void (*function_name)(), short delay);
void Deactivate_Auto_Function(void);
void Set_Mouse_List(struct s_mouse_list *list, short count);
void Allocate_Msg_Slots(void);
void Antaran_Invasion_Check(void);
void Apply_Evolutionary_Upgrades(void);
void Compute_AI_Data(void);
void Resolve_Delayed_Diplomacy_Orders(void);
void Set_Opportunity_Attacks(void);
void Clear_Diplomacy_Messages(void);
void NPC_Diplomacy(void);
void Diplomacy_Growth(void);
void Do_AI_Leaders(void);
void Compute_Empire_Building_Needs(void);
void All_Colony_AI(void);
void Move_All_AI(void);
void All_AI_Colonize(void);
void All_AI_Tech_Select(void);
void Make_Scrap_Ships_Dead(void);
void Initialize_Reports(void);
void Process_Trade_And_Research_Agreements(void);
void Move_All_Ships_Toward_Stars(void);
void Resolve_Spies(void);
void Apply_All_Colony_Changes(void);
void Do_Surrenders(void);
void Deallocate_AI_Data(void);
void Search_For_Battles(void);
void Determine_Event(void);
void Do_All_Ships_XP_Check(void);
void Event_Twiddle(void);
void Lose_Out_Of_Range_Ships(void);
void All_Colony_Calculations(void);
void Apply_All_Player_Changes(void);
void Compute_Blockades(void);
void Move_Settlers(void);
void Allocate_New_Ship_Slots(void);
void Check_For_Officer_Level(void);
void Decrement_Officer_ETA(void);
void Check_All_Rebellions(void);
void Repair_Ships_At_Colonies(void);
void Allocate_New_Colony_Slots(void);
void Compute_Contacts(void);
void Determine_First_Contacts(void);
void Reset_Needless_Ignore_Combat_Ships_Flags(void);
void Determine_Diplomacy_Messages(void);
void End_Of_Turn_Diplomacy_Adjustments(void);
void Check_For_Council_Meeting(void);
void Random_Officer_Check(short player_num);
void Add_Ongoing_Event_Msgs(void);
short Check_Release_Version(void);
void Assert_Marooned_Leaders(void);
void Record_History(void);
void Save_Game(short slot);
void Confirm_Planet_And_Star_Index_Link(char *where);
short N_Living_Human_Players(void);
short N_Living_Players(void);
void Fast_Fade_Out(void);
void Set_Page_Off(void);
void Fill(short x1, short y1, short x2, short y2, short color);
void _TOGGLE_PAGES(void);
void Copy_Off_To_Back(void);
void Set_Refresh_Stencil(void);
void Play_Loose_Flic(void);
void Play_Normal_Win_Flic(void);
void Play_All_Flics(void);
void End_Of_Game_Hi_Score(short player_num);
void Next_Turn_Calc(void);
void Do_Autosave(void);
static short Get_Winner(void);

int caveman = 0;

void Next_Turn_Calc(void)
{
    int i;

    switch (game_type)
    {
        case 0:
        case 1:
            Assign_Auto_Function(Null_Autofunction, 1);
    }
    Allocate_Msg_Slots();
    if (settings[0xd3] != 0 && antarans[0x3c] == 0)
        Antaran_Invasion_Check();
    Apply_Evolutionary_Upgrades();
    Compute_AI_Data();
    Resolve_Delayed_Diplomacy_Orders();
    Set_Opportunity_Attacks();
    Clear_Diplomacy_Messages();
    NPC_Diplomacy();
    Diplomacy_Growth();
    Do_AI_Leaders();
    Compute_Empire_Building_Needs();
    All_Colony_AI();
    Move_All_AI();
    All_AI_Colonize();
    All_AI_Tech_Select();
    Make_Scrap_Ships_Dead();
    Initialize_Reports();
    Process_Trade_And_Research_Agreements();
    Move_All_Ships_Toward_Stars();
    Resolve_Spies();
    Apply_All_Colony_Changes();
    Do_Surrenders();
    Deallocate_AI_Data();
    Search_For_Battles();
    Determine_Event();
    Do_All_Ships_XP_Check();
    Event_Twiddle();
    Lose_Out_Of_Range_Ships();
    All_Colony_Calculations();
    Apply_All_Player_Changes();
    Compute_Blockades();
    Move_Settlers();
    All_Colony_Calculations();
    Allocate_New_Ship_Slots();
    Check_For_Officer_Level();
    Decrement_Officer_ETA();
    Check_All_Rebellions();
    Repair_Ships_At_Colonies();
    Allocate_New_Colony_Slots();
    Compute_Contacts();
    Determine_First_Contacts();
    Reset_Needless_Ignore_Combat_Ships_Flags();
    Determine_Diplomacy_Messages();
    End_Of_Turn_Diplomacy_Adjustments();
    if (game_type == 0 && all_ai_game == 0)
        Check_For_Council_Meeting();
    for (i = 0; i < NUM_PLAYERS; i++)
        Random_Officer_Check(i);
    Add_Ongoing_Event_Msgs();
    if (Check_Release_Version() == 0)
        Assert_Marooned_Leaders();
    Record_History();
    stardate++;
    if (in_auto_next_turn_mode == 0)
        Set_Mouse_List(mouse_list_arrow, 1);
}

void Do_Autosave(void)
{
    unsigned char interval;

    interval = 4;
    if (game_type == 2 || game_type == 3)
        interval = 1;
    if (settings[11] != 0 && stardate % interval == 0)
    {
        strcpy(save_game_description[9], "(Auto Save)");
        Save_Game(9);
    }
}

void Next_Turn(void)
{
    struct s_player *p;
    short i;
    short winner;

    if (game_type == 0 || game_type == 1)
        Do_Autosave();
    Confirm_Planet_And_Star_Index_Link("in next-turn");
    Next_Turn_Calc();
    current_screen = return_screen;
    if (game_type != 2 && game_type != 3 && all_ai_game == 0)
    {
        if (N_Living_Human_Players() < 1)
        {
            Fast_Fade_Out();
            Set_Page_Off();
            Fill(0, 0, 639, 479, 0);
            _TOGGLE_PAGES();
            Copy_Off_To_Back();
            Set_Refresh_Stencil();
            Play_Loose_Flic();
            End_Of_Game_Hi_Score(PLAYER_NUM);
            current_screen = 10;
        }
        else if (N_Living_Players() <= 1)
        {
            winner = Get_Winner();
            Fast_Fade_Out();
            Play_Normal_Win_Flic();
            End_Of_Game_Hi_Score(winner);
            current_screen = 10;
        }
        else if (council_winner != -1)
        {
            if (council_winner != PLAYER_NUM)
                Play_Loose_Flic();
            End_Of_Game_Hi_Score(PLAYER_NUM);
            current_screen = 10;
        }
        else
        {
            for (p = player + NUM_PLAYERS; p > player; )
            {
                p--;
                if (p->f1f0 != 0)
                {
                    Deactivate_Auto_Function();
                    Play_All_Flics();
                    End_Of_Game_Hi_Score(p - player);
                    current_screen = 10;
                }
            }
        }
    }
    for (i = 0; i < NUM_PLAYERS; i++)
        player[i].f02d = 0;
    old_system_index = -1;
}

static short Get_Winner(void)
{
    short winner;
    short i;
    struct s_player *p;

    winner = -1;
    if (council_winner != -1)
    {
        short t;

        t = council_winner;
        winner = t;
    }
    else
    {
        for (i = 0; i < NUM_PLAYERS; i++)
        {
            p = &player[i];
            if (p->f1f0 != 0 || p->f024 == 0)
                winner = i;
        }
    }
    return winner;
}
