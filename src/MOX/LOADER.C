/* LOADER.C - loads the main screen's pictures into global_screen_seg (Master of Orion II 1.31, L:\MOX\LOADER.C).
   Reconstructed from ORION2.EXE; function and variable names are Simtex's (debug info), local names ours. The
   empty loops are in the original (their bodies were removed; Watcom keeps the counting). */

#include <string.h>

extern char *global_screen_seg;
extern char *screen_seg;
extern char *main_game_button_seg;
extern char *main_next_button_seg;
extern char *main_colonies_button_seg;
extern char *main_planets_button_seg;
extern char *main_fleets_button_seg;
extern char *main_zoom_in_button_seg;
extern char *main_zoom_out_button_seg;
extern char *main_leaders_button_seg;
extern char *main_races_button_seg;
extern char *main_info_button_seg;
extern char *fleet_box_selection_seg;
extern char *darkened_turn_button_seg;
extern char *moveable_box_pict[];
extern char *fleet_box_scroll_up_button_seg;
extern char *fleet_box_scroll_dn_button_seg;
extern char *fleet_box_all_button_seg;
extern char *fleet_box_att_xenons_lg_button_seg;
extern char *fleet_box_colonize_lg_button_seg;
extern char *fleet_box_engage_lg_button_seg;
extern char *fleet_box_transport_lg_button_seg;
extern char *fleet_box_outpost_lg_button_seg;
extern char *fleet_box_close_lg_button_seg;
extern char *fleet_box_att_xenons_sm_button_seg;
extern char *fleet_box_engage_sm_button_seg;
extern char *fleet_box_colonize_sm_button_seg;
extern char *fleet_box_transport_sm_button_seg;
extern char *fleet_box_outpost_sm_button_seg;
extern char *fleet_box_close_sm_button_seg;
extern char *hl_monster_ship_icons[6][4];
extern char *monster_ship_icons[6][4];
extern short star_width;
extern short star_height;
extern char *galaxy_map_star_seg[];
extern char *sys_data_buffer;
extern char *player_lights_seg[];
extern char *special_names_seg;
extern char *special_ability_names[];
extern unsigned char settings[];

char *Allocate_Next_Block(char *block, int size);
int Get_Remaining_Block_Space(char *block);
char *Far_Reload(char *file_name, int entry_num, char *base_seg);
char *Far_Reload_Next(char *file_name, int entry_num, char *base_seg);
void Mox_Update(void);
void Load_Colony_Anims(void);
void Init_Tech(void);
static void Load_Main_Screen_Pictures(void);

void Load_Pictures(void)
{
    Load_Main_Screen_Pictures();
    Mox_Update();
    Load_Colony_Anims();
    Mox_Update();
    Init_Tech();
    Mox_Update();

    screen_seg = Allocate_Next_Block(global_screen_seg, Get_Remaining_Block_Space(global_screen_seg) - 12);
    memset(screen_seg + 12, 0, 20);
}

static void Load_Main_Screen_Pictures(void)
{
    short i, j, entry;

    Get_Remaining_Block_Space(global_screen_seg);

    main_game_button_seg = Far_Reload_Next("BUFFER0.LBX", 1, global_screen_seg);
    main_next_button_seg = Far_Reload_Next("BUFFER0.LBX", 2, global_screen_seg);
    main_colonies_button_seg = Far_Reload_Next("BUFFER0.LBX", 3, global_screen_seg);
    main_planets_button_seg = Far_Reload_Next("BUFFER0.LBX", 4, global_screen_seg);
    main_fleets_button_seg = Far_Reload_Next("BUFFER0.LBX", 5, global_screen_seg);
    main_zoom_in_button_seg = Far_Reload_Next("BUFFER0.LBX", 6, global_screen_seg);
    if (0) {
    }
    main_zoom_out_button_seg = Far_Reload_Next("BUFFER0.LBX", 7, global_screen_seg);
    main_leaders_button_seg = Far_Reload_Next("BUFFER0.LBX", 8, global_screen_seg);
    main_races_button_seg = Far_Reload_Next("BUFFER0.LBX", 9, global_screen_seg);
    main_info_button_seg = Far_Reload_Next("BUFFER0.LBX", 10, global_screen_seg);
    fleet_box_selection_seg = Far_Reload_Next("BUFFER0.LBX", 11, global_screen_seg);
    darkened_turn_button_seg = Far_Reload_Next("BUFFER0.LBX", 12, global_screen_seg);

    for (i = 0; i < 4; i++) {
        for (entry = 0; entry < 4; entry++) {
        }
    }
    for (j = 0; j < 8; j++) {
    }
    for (j = 0; j < 8; j++) {
    }

    Get_Remaining_Block_Space(global_screen_seg);

    for (i = 0; i < 5; i++) {
    }
    moveable_box_pict[4] = Far_Reload_Next("BUFFER0.LBX", 82, global_screen_seg);
    Mox_Update();

    Get_Remaining_Block_Space(global_screen_seg);

    moveable_box_pict[14] = 0;
    fleet_box_scroll_up_button_seg = Far_Reload_Next("BUFFER0.LBX", 58, global_screen_seg);
    fleet_box_scroll_dn_button_seg = Far_Reload_Next("BUFFER0.LBX", 59, global_screen_seg);
    fleet_box_all_button_seg = Far_Reload_Next("BUFFER0.LBX", 60, global_screen_seg);
    Mox_Update();
    fleet_box_att_xenons_lg_button_seg = Far_Reload_Next("BUFFER0.LBX", 61, global_screen_seg);
    if (0) {
    }
    fleet_box_colonize_lg_button_seg = Far_Reload_Next("BUFFER0.LBX", 62, global_screen_seg);
    fleet_box_engage_lg_button_seg = Far_Reload_Next("BUFFER0.LBX", 63, global_screen_seg);
    fleet_box_transport_lg_button_seg = Far_Reload_Next("BUFFER0.LBX", 64, global_screen_seg);
    fleet_box_outpost_lg_button_seg = Far_Reload_Next("BUFFER0.LBX", 65, global_screen_seg);
    fleet_box_close_lg_button_seg = Far_Reload_Next("BUFFER0.LBX", 66, global_screen_seg);
    fleet_box_att_xenons_sm_button_seg = Far_Reload_Next("BUFFER0.LBX", 67, global_screen_seg);
    fleet_box_engage_sm_button_seg = Far_Reload_Next("BUFFER0.LBX", 68, global_screen_seg);
    if (0) {
    }
    fleet_box_colonize_sm_button_seg = Far_Reload_Next("BUFFER0.LBX", 69, global_screen_seg);
    fleet_box_transport_sm_button_seg = Far_Reload_Next("BUFFER0.LBX", 70, global_screen_seg);
    fleet_box_outpost_sm_button_seg = Far_Reload_Next("BUFFER0.LBX", 71, global_screen_seg);
    fleet_box_close_sm_button_seg = Far_Reload_Next("BUFFER0.LBX", 72, global_screen_seg);

    entry = 205;
    Get_Remaining_Block_Space(global_screen_seg);

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            entry++;
        }
    }
    for (j = 0; j < 4; j++) {
        entry++;
    }

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 4; j++) {
            hl_monster_ship_icons[i][j] = Far_Reload_Next("BUFFER0.LBX", entry, global_screen_seg);
            monster_ship_icons[i][j] = Far_Reload_Next("BUFFER0.LBX", entry, global_screen_seg);
            entry++;
        }
    }

    Get_Remaining_Block_Space(global_screen_seg);

    for (i = 0; i < 6; i++) {
        for (entry = 0; entry < 6; entry++) {
        }
    }
    for (j = 0; j < 21; j++) {
    }

    star_width = 33;
    star_height = 33;

    entry = 1;
    Mox_Update();
    for (i = 0; i < 11; i++) {
        Mox_Update();
        galaxy_map_star_seg[i] = Far_Reload_Next("gstar.lbx", entry, global_screen_seg);
        entry++;
    }

    sys_data_buffer = Allocate_Next_Block(global_screen_seg, 220);

    entry = 265;
    for (i = 0; i < 8; i++) {
        player_lights_seg[i] = Far_Reload_Next("BUFFER0.LBX", entry, global_screen_seg);
        entry++;
    }

    Get_Remaining_Block_Space(global_screen_seg);
}

void Load_Player_Special_Names(void)
{
    short i, pos;
    char *names;

    names = Far_Reload("RACESTUF.lbx", (short)(settings[210] + 8), special_names_seg);
    special_ability_names[0] = names;

    pos = 0;
    for (i = 1; i < 32; i++) {
        while (names[pos] != 0) pos++;
        while (names[pos] == 0) pos++;
        special_ability_names[i] = &names[pos];
    }
}
