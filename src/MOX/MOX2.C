/* MOX2.C - the game's main loop and start-up (Master of Orion II 1.31, L:\MOX\MOX2.C): main2 (called by MOX.C's main),
   the screen dispatcher, the auto-function helpers, command-line switches, the CD path and the language setting.
   Reconstructed from ORION2.EXE; function and global names are Simtex's (debug info), parameter / local names and
   record fields ours. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct s_settings {
    char f000[0xd2];
    unsigned char language;             /* +0xd2: 0 English, 1 German, 2 French, 3 Spanish, 4 Italian - ours */
    char f0d3;
    unsigned char new_game[6];          /* +0xd4: Init_New_Game's six choices - ours */
    char f0da[0xe2 - 0xda];
    short version;                      /* +0xe2: 0x82 = this release's settings layout - ours */
};

struct s_player {
    char f000[0xea9];
};

extern struct s_settings settings;
extern struct s_player *player;
extern short PLAYER_NUM;
extern char previous_screen, debug_saves_on, refresh_mode, game_type, maps_to_generate, mox_font_colors_offset;
extern short turns_between_debug_saves, max_debug_saves, first_debug_save, current_screen, return_screen, global_esc;
extern short disallow_saves_code, n_stats_to_generate;
extern long cmd_line_seed;
extern char *sound_buffer;
extern char temp_string[];
extern unsigned char mouse_list_arrow[];
extern char net[];                      /* NETMOX.C; net[0x1cf] = the /nolog switch - ours */
extern void (*function)();              /* fields.c: the auto function */

void Mox_Update(void);
void Release_Version(void);
short Check_Release_Version(void);
char *Allocate_Space(int size);
int DIR(char *match_string, char *found_file);
void Load_Game_Settings(void);
void Update_Game_Settings_Version_Number(void);
void Set_Default_Game_Settings(void);
void Get_Font_File(char *font_file);
void Set_Audio_Buffer(void *buffer);
void Init_Drivers(int video_mode, char *font_file);
void Assign_Update_Function(void (*function_name)());
void Load_Palette(short entry, short start_color, short end_color);
void Set_Mouse_List(void *list, short count);
void Set_PSTR_Style(short style);
void Set_Sound_Volume_To_Settings(void);
void Allocate_Data_Space(void);
void Draw_Logos(void);
void Play_Background_Music(void);
void Set_Random_Seed(unsigned long n);
void Randomize(void);
void Set_Refresh_Full(void);
void Set_Refresh_Differential(void);
void Set_Refresh_Stencil(void);
unsigned char *Font_Colors2(short style, short color1, short color2);
void Set_Font_Style(int style_num, unsigned char *colors);
void Set_Page_Off(void);
void Print(short x, short y, char *string);
void Toggle_Pages(void);
void Load_Pictures(void);
void Load_H_Strings(void);
void Load_Russ_Strings(void);
void Load_E_Strings(void);
char Read_Moo_Custom_Player_Data(struct s_player *p);
void Init_New_Game(short a, short b, short c, short d, short e, short f);
void Load_Game(short slot);
void Ken_Defaults(void);
void Exit_With_Message(char *string);
char Save_Out_Settings_To_Temp_File(short slot, char *file_name);
void Set_Alternate_Path(char *path);
void _Game_Popup(void);
void Main_Screen(void);
void Info_Screen(void);
void Reports_Screen(void);
void Colony_Screen(void);
void Colony_Landing_Screen(void);
void Colony_Summary_Screen(void);
void Build_Queue_Popup(void);
void Design_Screen(void);
void Fleet_Screen(void);
void Officers_Screen(void);
void Race_Screen(void);
void Main_Menu_Screen(void);
void Next_Turn(void);
short Newgame_Screen(void);
void Multi_Player_Screen(void);
void Hotseat_Screen(void);
void Hotseat_Select_Player(void);
void Planet_Data_Screen(void);
char Start_Net_Screen(void);
char Join_Net_Screen(void);
char Load_Net_Screen(void);
void Show_Command_Points_Screen(void);
void Tech_Change(void);
void Distance_Between_Stars_Screen(void);
void Planet_Colonization_In_Main_Screen(void);
void Building_Outposts_In_Main_Screen(void);
void Unloading_Transports_In_Main_Screen(void);
void Scrap_Freighters(void);
void Hall_Of_Fame_Screen(short player_num);
void Planet_Summary_Screen(void);
void Net_Next_Turn(void);
void Turn_Summary_Popup(void);

static char draw_game_popup_to_back;   /* declared before the others: its own symbol-handle buffer (_BSS order) */

void Screen_Control(void);
void Check_Command_Line_Parameters(short argc, char **argv);
static long Get_Value_From_String(char *key, char *string);
void Set_Mox_Alt_Path(void);
void Set_Mox_Language(void);

static char *game_lbx_file = "GAME.LBX";
char language_ini[] = "language.ini";
char leave_game_message[100];
char init_game_message1[100];
static char skip_intro;
char pan_main_menu_panel;
char user_wants_n_space_monsters;
static char quick_start;

void main2(int argc, char **argv)
{
    char loading[100];
    char settings_file[32];
    char save_file[16];
    char font_file[16];
    unsigned char colors[8];

    previous_screen = -1;
    debug_saves_on = 1;
    turns_between_debug_saves = 1;
    max_debug_saves = 20;
    first_debug_save = 20;
    user_wants_n_space_monsters = -1;
    Check_Command_Line_Parameters(argc, argv);
    Mox_Update();
    Release_Version();
    sound_buffer = Allocate_Space(0x64000);
    if (DIR("MOX.SET", settings_file)) {
        Load_Game_Settings();
        if (settings.version != 0x82)
            Update_Game_Settings_Version_Number();
    } else {
        Set_Default_Game_Settings();
    }
    Set_Mox_Language();
    Get_Font_File(font_file);
    Set_Audio_Buffer(sound_buffer);
    Init_Drivers(4, font_file);
    Set_Mox_Alt_Path();
    Assign_Update_Function(Mox_Update);
    Load_Palette(5, 0, 255);
    Set_Mouse_List(mouse_list_arrow, 1);
    Set_PSTR_Style(2);
    game_type = 0;
    Set_Sound_Volume_To_Settings();
    Allocate_Data_Space();
    pan_main_menu_panel = 1;
    if (!skip_intro) {
        Draw_Logos();
        Assign_Update_Function(Mox_Update);
        Load_Palette(5, 0, 255);
        Set_Mouse_List(mouse_list_arrow, 1);
    }
    Play_Background_Music();
    Mox_Update();
    Check_Release_Version();
    if (cmd_line_seed != 0)
        Set_Random_Seed(cmd_line_seed);
    else
        Randomize();
    refresh_mode = 0;
    Set_Refresh_Full();
    mox_font_colors_offset = 0x75;
    memcpy(colors, Font_Colors2(4, 0xd3, 0xdc), 8);
    Set_Font_Style(4, colors);
    Set_Page_Off();
    switch (settings.language) {
        default:
        case 0:
            strcpy(loading, "Loading Master of Orion II, please wait....");
            break;
        case 1:
            strcpy(loading, "Master of Orion II wird geladen, bitte warten....");
            break;
        case 2:
            strcpy(loading, "Chargement de Master of Orion II en cours, veuillez patienter....");
            break;
        case 3:
            strcpy(loading, "Cargando Master of Orion II, espera, por favor...");
            break;
        case 4:
            strcpy(loading, "Caricamento di Master of Orion II. Attendere, prego...");
            break;
    }
    Print(5, 10, loading);
    Mox_Update();
    Toggle_Pages();
    Load_Pictures();
    Load_H_Strings();
    Load_Russ_Strings();
    Load_E_Strings();
    Mox_Update();
    if (argc < 2)
        temp_string[0] = 0;
    else
        strcpy(temp_string, argv[1]);
    if (quick_start) {
        if (Read_Moo_Custom_Player_Data(&player[PLAYER_NUM])) {
            Init_New_Game(settings.new_game[0], settings.new_game[2], settings.new_game[3], settings.new_game[1],
                          settings.new_game[4], settings.new_game[5]);
            current_screen = 0x27;
        } else {
            current_screen = 10;
        }
    } else {
        if (temp_string[0] != 'q' || !DIR("save10.gam", save_file)) {
            current_screen = 10;
        } else {
            Load_Game(9);
            if (game_type == 1)
                current_screen = 0x11;
        }
    }
    Ken_Defaults();
    Screen_Control();
    switch (settings.language) {
        default:
        case 0:
            strcpy(leave_game_message, "Thanks for playing Master of Orion ][");
            break;
        case 1:
            strcpy(leave_game_message, "Danke, da\xe1 Sie Master of Orion II gew\x84hlt haben.");
            break;
        case 2:
            strcpy(leave_game_message, "Merci de jouer \x85 Master of Orion II");
            break;
        case 3:
            strcpy(leave_game_message, "Gracias por jugar con Master of Orion II");
            break;
        case 4:
            strcpy(leave_game_message, "Grazie per aver giocato a Master of Orion II !");
            break;
    }
    Exit_With_Message(leave_game_message);
}

void Screen_Control(void)
{
    int done;

    done = 0;
    while (!done) {
        global_esc = 0;
        switch (current_screen) {
            case 8:
                _Game_Popup();
                previous_screen = 8;
                break;
            case 0:
                Main_Screen();
                previous_screen = 0;
                break;
            case 9:
                Info_Screen();
                previous_screen = 9;
                break;
            case 39:
                Reports_Screen();
                previous_screen = 39;
                break;
            case 1:
                Colony_Screen();
                previous_screen = 1;
                break;
            case 33:
                Colony_Landing_Screen();
                previous_screen = 33;
                break;
            case 20:
                Colony_Summary_Screen();
                previous_screen = 20;
                break;
            case 25:
                Build_Queue_Popup();
                previous_screen = 25;
                break;
            case 3:
                Design_Screen();
                previous_screen = 3;
                break;
            case 4:
                Fleet_Screen();
                previous_screen = 4;
                break;
            case 29:
                Officers_Screen();
                previous_screen = 29;
                break;
            case 6:
                Race_Screen();
                previous_screen = 6;
                break;
            case 7:
                done = 1;
                break;
            case 10:
                Main_Menu_Screen();
                previous_screen = 10;
                break;
            case 12:
                Next_Turn();
                previous_screen = 12;
                break;
            case 13:
                if (game_type == 0) {
                    if (Newgame_Screen()) {
                        Init_New_Game(settings.new_game[0], settings.new_game[2], settings.new_game[3],
                                      settings.new_game[1], settings.new_game[4], settings.new_game[5]);
                    } else {
                        current_screen = 10;
                    }
                } else {
                    return_screen = 15;
                    Newgame_Screen();
                }
                previous_screen = 13;
                break;
            case 15:
                Multi_Player_Screen();
                previous_screen = 15;
                break;
            case 16:
                Hotseat_Screen();
                previous_screen = 16;
                break;
            case 17:
                Hotseat_Select_Player();
                previous_screen = 17;
                break;
            case 18:
                Planet_Data_Screen();
                previous_screen = 18;
                break;
            case 21:
                if (Start_Net_Screen())
                    current_screen = 0x27;
                previous_screen = 21;
                break;
            case 22:
                if (Join_Net_Screen())
                    current_screen = 0x27;
                previous_screen = 22;
                break;
            case 43:
                Show_Command_Points_Screen();
                previous_screen = 43;
                break;
            case 2:
            case 5:
            case 11:
            case 19:
            case 23:
            case 24:
            case 26:
            case 27:
            case 38:
            case 42:
                break;
            case 36:
                Tech_Change();
                previous_screen = 36;
                break;
            case 28:
                Distance_Between_Stars_Screen();
                current_screen = return_screen;
                previous_screen = 28;
                break;
            case 30:
                Planet_Colonization_In_Main_Screen();
                previous_screen = 30;
                break;
            case 31:
                Building_Outposts_In_Main_Screen();
                previous_screen = 31;
                break;
            case 34:
                Unloading_Transports_In_Main_Screen();
                previous_screen = 34;
                break;
            case 35:
                Scrap_Freighters();
                previous_screen = 35;
                break;
            case 14:
                Hall_Of_Fame_Screen(-1);
                current_screen = 10;
                previous_screen = 14;
                break;
            case 32:
                Planet_Summary_Screen();
                previous_screen = 32;
                break;
            case 37:
                Net_Next_Turn();
                break;
            case 40:
                Turn_Summary_Popup();
                previous_screen = 40;
                break;
            case 41:
                if (Load_Net_Screen())
                    current_screen = 0x27;
                previous_screen = 22;
                break;
        }
    }
}

void _TOGGLE_PAGES(void)
{
    Mox_Update();
    Toggle_Pages();
}

void Set_Refresh(void)
{
    if (refresh_mode == 0)
        Set_Refresh_Full();
    else if (refresh_mode == 1)
        Set_Refresh_Differential();
    else if (refresh_mode == 2)
        Set_Refresh_Stencil();
}

void Get_Auto_Function(void (**f)())
{
    *f = function;
}

void Put_Auto_Function(void (**f)())
{
    function = *f;
}

void Execute_Auto_Function(void (**f)())
{
    if (*f != 0)
        (*f)();
}

void Set_Game_Random_Seed(void)
{
    Check_Release_Version();
    if (cmd_line_seed != 0)
        Set_Random_Seed(cmd_line_seed);
    else
        Randomize();
}

void Check_Command_Line_Parameters(short argc, char **argv)
{
    char nosaves[] = "/nosaves=";
    char stats[] = "/stats=";
    char arg[80];
    char message[80];
    short i;
    short slot;

    quick_start = 0;
    skip_intro = 0;
    cmd_line_seed = 0;
    maps_to_generate = 0;
    disallow_saves_code = 0;
    n_stats_to_generate = 0;
    for (i = 0; i < argc; i++) {
        slot = 0;
        strcpy(arg, argv[i]);
        if (strstr(arg, "/saveset=")) {
            slot = Get_Value_From_String("/saveset", arg);
            sprintf(message, "SAVE%d.GAM", slot);
            if (DIR(message, message)) {
                Load_Game(slot - 1);
            } else {
                sprintf(message, "Unable to open SAVE%d.GAM", slot);
                Exit_With_Message(message);
            }
            if (Save_Out_Settings_To_Temp_File(slot, "set.tmp")) {
                sprintf(message, "settings from SAVE%d.GAM saved to SET.TMP", slot);
                Exit_With_Message(message);
            } else {
                sprintf(message, "Unable to convert settings saved in SAVE%d.GAM", slot);
                Exit_With_Message(message);
            }
        } else if (strstr(arg, "/maps=")) {
        } else if (strstr(arg, "/seed=")) {
            cmd_line_seed = Get_Value_From_String("/seed=", arg);
        } else if (strstr(arg, "/nolog")) {
            net[0x1cf] = 1;
        } else if (strstr(arg, "/net=")) {
        } else if (strstr(arg, nosaves)) {
        } else if (strstr(arg, stats)) {
        } else if (strstr(arg, "/quickstart")) {
        } else if (strstr(arg, "/skipintro")) {
            skip_intro = 1;
        } else if (strstr(arg, "/monsters=")) {
            user_wants_n_space_monsters = Get_Value_From_String("/monsters=", arg);
        } else if (strstr(arg, "/date")) {
            Exit_With_Message("Mar 26 1997");
        }
    }
}

static long Get_Value_From_String(char *key, char *string)
{
    char value[200];
    short i;
    short j;

    j = 0;
    for (i = strlen(key); i < strlen(string); ) {
        if (j > 199)
            break;
        value[j] = string[i];
        j++;
        i++;
    }
    value[j] = 0;
    return atol(value);
}

void Set_Mox_Alt_Path(void)
{
    char message[100];
    char file_name[80];
    char message2[100];
    char path[80];
    FILE *fp;
    short length;

    if (DIR("orioncd.ini", path)) {
        fp = fopen("orioncd.ini", "rt");
        fgets(path, 60, fp);
        fclose(fp);
        path[60] = 0;
        length = strlen(path);
        if (path[length - 1] == '\r') {
            path[length - 1] = 0;
            length--;
        }
        if (path[length - 1] == '\n') {
            path[length - 1] = 0;
            length--;
        }
        Set_Alternate_Path(path);
        if (path[length - 1] != '\\')
            strcat(path, "\\");
        sprintf(file_name, "%sdiplomat.lbx", path);
        if (!DIR("diplomat.lbx", path) && !DIR(file_name, path)) {
            if (settings.language == 0)
                sprintf(message, "Cannot locate all game files.  Please insert CD or re-install.");
            else if (settings.language == 1)
                sprintf(message, "Nicht alle Spieldateien auffindbar. Bitte CD einlegen oder neu installieren.");
            else if (settings.language == 2)
                sprintf(message, "Echec de la localisation de tous les fichiers de jeu. Veuillez ins\x82rer le CD ou r\x82installer.");
            else if (settings.language == 3)
                sprintf(message, "No se puede localizar todos los ficheros del juego.  Por favor mete el CD-ROM o vuelve a instalar.");
            else if (settings.language == 4)
                sprintf(message, "Non riesco a trovare qualche file. Bisogna reinserire il CD o reinstallare il gioco.");
            Exit_With_Message(message);
        }
    } else {
        if (settings.language == 0)
            sprintf(message2, "ORIONCD.INI not found. Please Re-Install Orion ][.");
        else if (settings.language == 1)
            sprintf(message2, "ORIONCD.INI nicht gefunden. Bitte Orion II neu installieren.");
        else if (settings.language == 2)
            sprintf(message2, "ORIONCD.INI introuvable. Veuillez r\x82installer Orion II.");
        else if (settings.language == 3)
            sprintf(message2, "ORIONCD.INI no se ha encontrado. Vuelve a instalar Orion ][.");
        else if (settings.language == 4)
            sprintf(message2, "Non trovo il file ORIONCD.INI. Bisogna reinstallare Orion II.");
        Exit_With_Message(message2);
    }
}

void Set_Mox_Language(void)
{
    char found[80];
    char line[80];
    FILE *fp;
    short language;

    if (DIR(language_ini, found)) {
        fp = fopen(language_ini, "rt");
        fgets(line, 60, fp);
        fclose(fp);
        language = atoi(line);
        if (language < 0 || language > 5)
            language = 0;
        settings.language = language;
    } else {
        settings.language = 0;
    }
    settings.language = 0;              /* the original forces English after reading language.ini */
}

void Load_Mox_Global_Strings(void)
{
    Load_H_Strings();
    Load_Russ_Strings();
    Load_E_Strings();
}
