/* FILEDEF.C - settings and save-file helpers (Master of Orion II 1.31, L:\MOX\FILEDEF.C). Draft reconstructed
   from ORION2.EXE: function and global names are Simtex's (debug info), the rest ours. */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <io.h>
#include <errno.h>

#pragma pack(1)
struct s_player {                       /* 3753 bytes */
    char f00[0x24];
    char f24;                           /* +0x24 */
    char f25[3];
    unsigned char f28;                  /* +0x28 */
    char f29[0x2e - 0x29];
    unsigned short f2e;                 /* +0x2e */
    char f30[0x1eb - 0x30];
    int f1eb;                           /* +0x1eb */
    char f1ef[0x897 - 0x1ef];
    signed char f897[8];                /* +0x897 */
    char f89f[0xea9 - 0x89f];
};
struct s_net {
    char f00[0x99];
    unsigned char n_humans;             /* +0x99 (ours) */
};
struct s_settings {
    unsigned char f00[0xd2];
    unsigned char last_session;         /* +0xd2 (ours) */
    unsigned char fd3[553 - 0xd3];
};
#pragma pack()

extern unsigned char settings[553];
extern struct s_player *player;
extern short NUM_PLAYERS;
extern unsigned char game_type;
extern struct s_net net;
extern char save_game_description[];

void Assert_Settings(void);
void Set_Sound_Volume_To_Settings(void);
static short Get_Multi_Player_N_Humans(void);
void PFMT(void *f, int level, char *fmt, ...);
char hgetch(void);
void Exit_With_Message(char *message);
void Set_Default_Game_Settings(void);
char *H_Message(int n);
extern long stardate;
extern short NUM_COLONIES, planet_count, NUM_STARS, NUM_SHIPS, PLAYER_NUM, max_map_scale, max_zoom_count;
extern unsigned char star_bg_index;
extern short MAP_MAX_X, MAP_MAX_Y, fleet_icon_button_count;
extern unsigned char NUM_NEBULAS;
extern short n_reports;
extern unsigned char done_player_reports, displayed_msgs, displayed_gnn;
extern short COUNCIL_FLAG, next_council_meeting_turn, antaran_resource_level, chance_for_antaran_invasion;
extern short disallow_saves_code, event_delay_count;
extern long last_event_year;
extern short cur_map_scale, cur_map_x, cur_map_y;
extern char *colony, *planet, *star, *leaders, *ship, *nebula;
extern char moveable_box[], moveable_box_order[], bill_savegame[], reports[], something_interesting_happened[];
extern char done_colonize_check[], event_data[], msgs[], first_msg[], max_msgs[], n_msgs[], antarans[];
unsigned long Get_Random_Seed(void);
void Save_Mouse_List(void);
void Restore_Mouse_List(void);
void Increment_Mouse_Clock_Image(void);
void Mox_Update(void);
void Message_Box(char *message);
char Save_Game_Settings(void);
extern char *nebula_screen_seg;
extern char *screen_seg;
void Warning_Box(char *msg);
void Set_Page_Off(void);
void Fill(short x1, short y1, short x2, short y2, short color);
void Set_Defaults(void);
void Set_Random_Seed(unsigned long n);
void Cache_Player_Scientist_Anim(void);
void Load_Nebula_Pictures(void);
void Update_Ship_Icons_In_Between_Turns(void);
short Moveable_Box_Selected(short box);
void Reload_Fleet_Box_Data(void);
void Rebuild_WFI_List(void);
void Confirm_Planet_And_Star_Index_Link(char *where);
void Update_Star_Owners(void);
void Load_Leader_Titles(void);
void Release_All_Blocks(char *block);
void Load_Game_Settings(void);

char Load_Game(short slot)
{
    int slot_num;
    char pad[1000];
    unsigned char s[553];
    char msg[120];
    char num[20];
    char name[17];
    int s1;
    short n;
    int seed;
    int magic;
    FILE *f;
    int i, j;

    Save_Mouse_List();
    s1 = slot_num = slot + 1;
    itoa(s1, num, 10);
    strcpy(name, "SAVE");
    strcat(name, num);
    strcat(name, ".GAM");
    Mox_Update();
    Assert_Settings();
    n = 0;
    f = fopen(name, "rb");
    if (f == 0) {
        PFMT(f, 0, "File read error");
        hgetch();
        return 0;
    }
    fread(&magic, 4, 1, f);
    if (magic != 224) {
        if (settings[0xd2] == 0)
            sprintf(msg, "SAVE%d.GAM is invalid! Try another save slot or start a NEW game", s1);
        else if (settings[0xd2] == 1)
            sprintf(msg, "SAVE%d.GAM ist ung\237ltig! W\212hlen Sie ein anderes Spiel, oder starten Sie ein NEUES Spiel.", s1);
        else if (settings[0xd2] == 2)
            sprintf(msg, "SAUVEGARDER%d.GAM n'est pas valide! Essayez un autre emplacement de sauvegarde ou commencez une NOUVELLE partie", s1);
        else if (settings[0xd2] == 3)
            sprintf(msg, "#SAVE%d.GAM no es v<lido! Prueba otro hueco para guardar or comienza una partida NUEVA", s1);
        else if (settings[0xd2] == 4)
            sprintf(msg, "Il file SAVE%d.GAM non > valido! Provate a caricarne un altro o iniziate una nuova partita", s1);
        Warning_Box(msg);
        Set_Page_Off();
        Fill(0, 0, 639, 479, 0);
        return 0;
    }
    Increment_Mouse_Clock_Image();
    fread(&save_game_description[(slot < 9 ? slot : 9) * 37], 37, 1, f);
    fread(&stardate, 4, 1, f);
    fread(&game_type, 1, 1, f);
    fread(s, 553, 1, f);
    fread(&seed, 4, 1, f);
    Mox_Update();
    fread(&NUM_COLONIES, 2, 1, f);
    for (i = 0; i < 250; i++)
        fread(colony + i * 361, 361, 1, f);
    Mox_Update();
    fread(&planet_count, 2, 1, f);
    for (i = 0; i < 360; i++)
        fread(planet + i * 17, 17, 1, f);
    Mox_Update();
    fread(&NUM_STARS, 2, 1, f);
    for (i = 0; i < 72; i++)
        fread(star + i * 113, 113, 1, f);
    Mox_Update();
    for (i = 0; i < 67; i++)
        fread(leaders + i * 59, 59, 1, f);
    Mox_Update();
    fread(&NUM_PLAYERS, 2, 1, f);
    for (i = 0; i < 8; i++)
        fread((char *)player + i * 3753, 3753, 1, f);
    fread(&NUM_SHIPS, 2, 1, f);
    for (i = 0; i < 500; i++)
        fread(ship + i * 129, 129, 1, f);
    fread(moveable_box, 28, 5, f);
    fread(moveable_box_order, 2, 5, f);
    fread(&PLAYER_NUM, 2, 1, f);
    fread(&max_map_scale, 2, 1, f);
    fread(&max_zoom_count, 2, 1, f);
    fread(&star_bg_index, 1, 1, f);
    fread(&MAP_MAX_X, 2, 1, f);
    fread(&MAP_MAX_Y, 2, 1, f);
    Mox_Update();
    fread(&fleet_icon_button_count, 2, 1, f);
    fread(nebula, 20, 1, f);
    fread(&NUM_NEBULAS, 1, 1, f);
    if (nebula_screen_seg == 0)
        NUM_NEBULAS = 0;
    fread(bill_savegame, 12, 1, f);
    Mox_Update();
    fread(&n_reports, 2, 1, f);
    fread(reports, 950, 1, f);
    fread(&done_player_reports, 1, 1, f);
    fread(something_interesting_happened, 8, 1, f);
    fread(done_colonize_check, 9, 1, f);
    fread(event_data, 9, 36, f);
    Mox_Update();
    fread(msgs, 18, 100, f);
    fread(first_msg, 1, 8, f);
    fread(max_msgs, 1, 8, f);
    fread(n_msgs, 1, 8, f);
    fread(&displayed_msgs, 1, 1, f);
    fread(&displayed_gnn, 1, 1, f);
    fread(&COUNCIL_FLAG, 2, 1, f);
    fread(&next_council_meeting_turn, 2, 1, f);
    Mox_Update();
    fread(&antaran_resource_level, 2, 1, f);
    fread(&chance_for_antaran_invasion, 2, 1, f);
    fread(&disallow_saves_code, 2, 1, f);
    fread(&last_event_year, 4, 1, f);
    fread(&event_delay_count, 2, 1, f);
    fread(antarans, 66, 1, f);
    fread(&cur_map_scale, 2, 1, f);
    fread(&cur_map_x, 2, 1, f);
    fread(&cur_map_y, 2, 1, f);
    fread(pad, 1000 - n, 1, f);
    fclose(f);
    Set_Defaults();
    Set_Random_Seed(seed);
    Mox_Update();
    Cache_Player_Scientist_Anim();
    Mox_Update();
    if (NUM_NEBULAS > 0)
        Load_Nebula_Pictures();
    Update_Ship_Icons_In_Between_Turns();
    if (Moveable_Box_Selected(2))
        Reload_Fleet_Box_Data();
    Rebuild_WFI_List();
    settings[0xd3] = s[0xd3];
    settings[0xd4] = s[0xd4];
    settings[0xd5] = s[0xd5];
    settings[0xd6] = s[0xd6];
    settings[0xd7] = s[0xd7];
    settings[0xd8] = s[0xd8];
    settings[0xd9] = s[0xd9];
    *(int *)&settings[0xda] = *(int *)&s[0xda];
    settings[2] = s[2];
    Confirm_Planet_And_Star_Index_Link("loading a game");
    Assert_Settings();
    Update_Star_Owners();
    Assert_Settings();
    Load_Leader_Titles();
    for (i = 0; i < 8; i++) {
        if (player[i].f2e > 0) {
            player[i].f1eb = player[i].f2e;
            player[i].f2e = 0;
        }
    }
    for (j = 0; j < NUM_PLAYERS; j++)
        for (i = 0; i < NUM_PLAYERS; i++)
            player[j].f897[i] = -1;
    Restore_Mouse_List();
    Release_All_Blocks(screen_seg);
    return 1;
}

void Save_Game(short slot)
{
    short n;
    int seed;
    int magic;
    char name[20];
    char num[17];
    char errmsg[120];
    char pad[1000];
    FILE *f;

    seed = Get_Random_Seed();
    memset(pad, 0, 1000);
    Save_Mouse_List();
    itoa(slot + 1, num, 10);
    strcpy(name, "SAVE");
    strcat(name, num);
    strcat(name, ".GAM");
    Assert_Settings();
    n = 0;
    f = fopen(name, "wb");
    if (f == 0) {
        strcpy(errmsg, "Error saving game.\n");
        strcat(errmsg, strerror(errno));
        Message_Box(errmsg);
        return;
    }
    magic = 224;
    Increment_Mouse_Clock_Image();
    fwrite(&magic, 4, 1, f);
    fwrite(&save_game_description[(slot < 9 ? slot : 9) * 37], 37, 1, f);
    fwrite(&stardate, 4, 1, f);
    fwrite(&game_type, 1, 1, f);
    fwrite(settings, 553, 1, f);
    Mox_Update();
    fwrite(&seed, 4, 1, f);
    fwrite(&NUM_COLONIES, 2, 1, f);
    fwrite(colony, 361, 250, f);
    Mox_Update();
    fwrite(&planet_count, 2, 1, f);
    fwrite(planet, 17, 360, f);
    Mox_Update();
    fwrite(&NUM_STARS, 2, 1, f);
    fwrite(star, 113, 72, f);
    Mox_Update();
    fwrite(leaders, 59, 67, f);
    Mox_Update();
    fwrite(&NUM_PLAYERS, 2, 1, f);
    fwrite(player, 3753, 8, f);
    Mox_Update();
    fwrite(&NUM_SHIPS, 2, 1, f);
    fwrite(ship, 129, 500, f);
    Mox_Update();
    fwrite(moveable_box, 28, 5, f);
    fwrite(moveable_box_order, 2, 5, f);
    fwrite(&PLAYER_NUM, 2, 1, f);
    fwrite(&max_map_scale, 2, 1, f);
    fwrite(&max_zoom_count, 2, 1, f);
    Mox_Update();
    fwrite(&star_bg_index, 1, 1, f);
    fwrite(&MAP_MAX_X, 2, 1, f);
    fwrite(&MAP_MAX_Y, 2, 1, f);
    fwrite(&fleet_icon_button_count, 2, 1, f);
    fwrite(nebula, 20, 1, f);
    fwrite(&NUM_NEBULAS, 1, 1, f);
    fwrite(bill_savegame, 12, 1, f);
    Mox_Update();
    fwrite(&n_reports, 2, 1, f);
    fwrite(reports, 950, 1, f);
    fwrite(&done_player_reports, 1, 1, f);
    fwrite(something_interesting_happened, 8, 1, f);
    fwrite(done_colonize_check, 9, 1, f);
    fwrite(event_data, 9, 36, f);
    Mox_Update();
    fwrite(msgs, 18, 100, f);
    fwrite(first_msg, 1, 8, f);
    fwrite(max_msgs, 1, 8, f);
    fwrite(n_msgs, 1, 8, f);
    fwrite(&displayed_msgs, 1, 1, f);
    fwrite(&displayed_gnn, 1, 1, f);
    Mox_Update();
    fwrite(&COUNCIL_FLAG, 2, 1, f);
    fwrite(&next_council_meeting_turn, 2, 1, f);
    fwrite(&antaran_resource_level, 2, 1, f);
    fwrite(&chance_for_antaran_invasion, 2, 1, f);
    fwrite(&disallow_saves_code, 2, 1, f);
    fwrite(&last_event_year, 4, 1, f);
    fwrite(&event_delay_count, 2, 1, f);
    fwrite(antarans, 66, 1, f);
    Mox_Update();
    fwrite(&cur_map_scale, 2, 1, f);
    fwrite(&cur_map_x, 2, 1, f);
    fwrite(&cur_map_y, 2, 1, f);
    fwrite(pad, 1000 - n, 1, f);
    fclose(f);
    Restore_Mouse_List();
    Assert_Settings();
    Save_Game_Settings();
}

char Save_Game_Settings(void)
{
    FILE *f;

    Assert_Settings();
    f = fopen("MOX.SET", "wb");
    if (f != 0) {
        fwrite(settings, 553, 1, f);
        fclose(f);
        Assert_Settings();
        fclose(f);
        return 1;
    }
    return 0;
}

void Load_Game_Settings(void)
{
    FILE *f;

    Assert_Settings();
    f = fopen("MOX.SET", "rb");
    if (f != 0) {
        fread(settings, 553, 1, f);
        fclose(f);
        Assert_Settings();
    }
    Set_Sound_Volume_To_Settings();
}

char Magic_Number_Ok(int magic);

void Get_Saved_Game_Descriptions(int *dates)
{
    short i;
    FILE *f;
    int magic;
    char ok;
    char name[16];
    char num[8];

    for (i = 0; i < 10; i++) {
        itoa(i + 1, num, 10);
        strcpy(name, "SAVE");
        strcat(name, num);
        strcat(name, ".GAM");
        if (access(name, 0) == 0) {
            f = fopen(name, "rb");
            if (f != 0) {
                fread(&magic, 4, 1, f);
                fread(&save_game_description[i * 37], 37, 1, f);
                fread(&dates[i], 4, 1, f);
                ok = magic == 224;
                if (!ok) {
                    dates[i] = -1;
                    strcpy(&save_game_description[i * 37], H_Message(388));
                } else if (i == 9)
                    strcpy(&save_game_description[i * 37], "(Auto Save)");
                else if (save_game_description[i * 37] == 0)
                    strcpy(&save_game_description[i * 37], "<< no description >>");
                fclose(f);
            }
        } else {
            strcpy(&save_game_description[i * 37], H_Message(388));
            dates[i] = -1;
        }
    }
}

char Check_Magic_Number(char *name)
{
    FILE *f;
    int magic;
    char ok;
    char good;

    ok = 0;
    f = fopen(name, "rb");
    if (f != 0) {
        fread(&magic, 4, 1, f);
        good = magic == 224;
        if (good)
            ok = 1;
        fclose(f);
    }
    return ok;
}

int Get_Star_Date_From_Save_File(char *name)
{
    FILE *f;
    int date;

    date = 0;
    f = fopen(name, "rb");
    if (f != 0) {
        if (fseek(f, 41, SEEK_SET) == 0)
            fread(&date, 4, 1, f);
        fclose(f);
    }
    return date;
}

char Magic_Number_Ok(int magic)
{
    return magic == 224;
}

char Read_Settings_From_Save_File(short slot, unsigned char *buffer)
{
    char name[16];
    FILE *f;

    sprintf(name, "SAVE%d.GAM", slot + 1);
    f = fopen(name, "rb");
    if (f != 0) {
        fseek(f, 46, SEEK_SET);
        fread(buffer, 553, 1, f);
        fclose(f);
        return 1;
    }
    return 0;
}

void Save_Moo_Custom_Player_Data(void)
{
}

char Save_Out_Settings_To_Temp_File(short slot, char *dest)
{
    unsigned char buf[553];
    char name[16];
    char ok, r;
    FILE *f, *g;

    sprintf(name, "SAVE%d.GAM", slot);
    ok = 1;
    f = fopen(name, "rb");
    if (f == 0) {
        PFMT(f, 2, "Cannot locate %s!", name);
        r = 0;
        hgetch();
    } else {
        fseek(f, 46, SEEK_SET);
        fread(buf, 553, 1, f);
        fclose(f);
        g = fopen(dest, "wb");
        if (g != 0) {
            fwrite(buf, 553, 1, f);
            fclose(g);
        } else
            ok = 0;
        r = ok;
    }
    return r;
}

char Get_Game_Type_From_Saved_Game(short slot)
{
    char name[16];
    FILE *f;
    char type;

    type = -1;
    sprintf(name, "SAVE%d.GAM", slot + 1);
    f = fopen(name, "rb");
    if (f != 0) {
        if (fseek(f, 45, SEEK_SET) == 0)
            fread(&type, 1, 1, f);
        fclose(f);
    }
    return type;
}

char Read_Moo_Custom_Player_Data(void)
{
    return 0;
}

void Save_Session_Related_Settings(void)
{
    struct s_settings buf;
    short n;
    char ok;
    FILE *f;

    n = (char *)&buf.last_session - (char *)&buf + 1;
    ok = 0;
    f = fopen("MOX.SET", "rb");
    if (f != 0) {
        fread(&buf, 553, 1, f);
        fclose(f);
        Assert_Settings();
        memcpy(&buf, settings, n);
        Assert_Settings();
        ok = 1;
        f = fopen("MOX.SET", "wb");
        if (f != 0) {
            fwrite(&buf, 553, 1, f);
            fclose(f);
        } else
            ok = 0;
    }
    if (!ok)
        Exit_With_Message("Settings file (MOX.SET) is missing or invalid");
}

static void Copy_Over_Game_Universe_Settings(unsigned char *src)
{
    settings[0xd3] = src[0xd3];
    settings[0xd4] = src[0xd4];
    settings[0xd5] = src[0xd5];
    settings[0xd6] = src[0xd6];
    settings[0xd7] = src[0xd7];
    settings[0xd8] = src[0xd8];
    settings[0xd9] = src[0xd9];
    *(int *)&settings[0xda] = *(int *)&src[0xda];
    settings[2] = src[2];
}

void Make_Autosave_File_Name(void)
{
    char buf[32];

    buf[0] = 0;
    switch (game_type) {
    case 0:
        strcpy(buf, "Single Player");
        break;
    case 1:
        sprintf(buf, "%d Human, Hot Seat", Get_Multi_Player_N_Humans());
        break;
    case 2:
        sprintf(buf, "%d Human, Network", net.n_humans);
        break;
    case 3:
        strcpy(buf, "Modem");
        break;
    }
    sprintf(&save_game_description[0x14d], "%s Auto Save", buf);
}

static short Get_Multi_Player_N_Humans(void)
{
    short i, n;

    n = 0;
    for (i = 0; i < NUM_PLAYERS; i++)
        if (player[i].f28 == 100 && player[i].f24 == 0)
            n++;
    return n;
}

void Update_Game_Settings_Version_Number(void)
{
    FILE *f;
    char bad;

    bad = 0;
    f = fopen("MOX.SET", "rb");
    if (f == 0)
        bad = 1;
    else {
        fclose(f);
        Load_Game_Settings();
        *(short *)&settings[0xe2] = 130;
        if (!Save_Game_Settings())
            bad = 1;
    }
    if (bad)
        Set_Default_Game_Settings();
}
