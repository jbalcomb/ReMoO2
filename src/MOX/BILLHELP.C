/* BILLHELP.C - help lists of Bill's screens (Master of Orion II 1.31, D:\MOX\BILLHELP.C). Reconstructed from
   ORION2.EXE: function and table names are Simtex's (debug info); each entry = help entry, x1, y1, x2, y2
   (Set_Help_List takes short *, count - fields.c). The entry struct (tag, member names ours) follows from
   the copy into info_help_list[2]: a struct assignment (movsd movsd movsw; memcpy gives rep movsb). */

struct s_help_entry {
    short help, x1, y1, x2, y2;
};

void Deactivate_Help_List(void);
void Set_Help_List(short *list, int count);    /* the engine declares short count (fields.c); the game sees int */

struct s_help_entry info_help_list[] = {
    { 242, 0, 40, 205, 197 },
    { 243, 0, 198, 205, 479 },
    { 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0 },
};
struct s_help_entry reference_help_list[] = {
    { 244, 206, 0, 639, 479 },
};
struct s_help_entry ref_category_help_list[] = {
    { 245, 206, 0, 639, 479 },
};
struct s_help_entry ref_how_to_help_list[] = {
    { 246, 206, 0, 639, 479 },
};
struct s_help_entry turn_summary_help_list[] = {
    { 247, 206, 0, 639, 479 },
};
struct s_help_entry turn_summary_popup_help_list[] = {
    { 247, 0, 0, 639, 479 },
};
struct s_help_entry race_statistics_help_list[] = {
    { 248, 206, 0, 639, 479 },
};
struct s_help_entry tech_review_help_list[] = {
    { 249, 206, 0, 639, 479 },
};
struct s_help_entry history_graph_help_list[] = {
    { 250, 206, 0, 639, 479 },
};
struct s_help_entry technology_select_help_list[] = {
    { 254, 0, 0, 163, 479 },
    { 254, 163, 0, 639, 25 },
    { 254, 163, 449, 639, 479 },
};
struct s_help_entry technology_change_help_list[] = {
    { 255, 0, 0, 80, 479 },
    { 255, 557, 0, 639, 479 },
    { 255, 80, 0, 557, 25 },
};
struct s_help_entry technology_list1_help_list[] = {
    { 256, 0, 0, 366, 479 },
    { 256, 634, 0, 639, 479 },
};
struct s_help_entry technology_list2_help_list[] = {
    { 256, 0, 0, 167, 479 },
    { 256, 435, 0, 639, 479 },
};
struct s_help_entry technology_list3_help_list[] = {
    { 256, 0, 0, 285, 479 },
    { 256, 553, 0, 639, 479 },
};
struct s_help_entry technology_list4_help_list[] = {
    { 256, 0, 0, 86, 479 },
    { 256, 354, 0, 639, 479 },
};
struct s_help_entry races_help_list[] = {
    { 259, 320, 360, 639, 422 },
    { 260, 429, 444, 515, 460 },
    { 261, 429, 423, 515, 439 },
    { 262, 334, 423, 421, 439 },
    { 572, 334, 444, 421, 460 },
    { 258, 0, 0, 319, 479 },
    { 258, 320, 0, 639, 479 },
    { 0, 0, 0, 0, 0 },
};
struct s_help_entry report_help_list[] = {
    { 263, 0, 0, 639, 479 },
};
struct s_help_entry audience_menu_help_list[] = {
    { 566, 0, 0, 639, 479 },
};
struct s_help_entry treaties_menu_help_list[] = {
    { 575, 0, 0, 639, 479 },
};
struct s_help_entry treaties_race_help_list[] = {
    { 275, 0, 0, 639, 479 },
};
struct s_help_entry war_race_help_list[] = {
    { 276, 0, 0, 639, 479 },
};
struct s_help_entry trade_menu_help_list[] = {
    { 277, 0, 0, 639, 479 },
};
struct s_help_entry trade_cash_help_list[] = {
    { 278, 0, 0, 639, 479 },
};
struct s_help_entry trade_tech_help_list[] = {
    { 279, 0, 0, 639, 479 },
};
struct s_help_entry tech_swap_help_list[] = {
    { 280, 0, 0, 639, 479 },
};
struct s_help_entry tribute_menu_help_list[] = {
    { 281, 0, 0, 639, 479 },
};
struct s_help_entry tribute_cash_help_list[] = {
    { 282, 0, 0, 639, 479 },
};
struct s_help_entry tribute_tech_help_list[] = {
    { 283, 0, 0, 639, 479 },
};

void Reference_Help(void)
{
    info_help_list[2] = reference_help_list[0];
    Deactivate_Help_List();
    Set_Help_List((short *)info_help_list, 3);
}

void Ref_Category_Help(void)
{
    info_help_list[2] = ref_category_help_list[0];
    Deactivate_Help_List();
    Set_Help_List((short *)info_help_list, 3);
}

void Ref_How_To_Help(void)
{
    info_help_list[2] = ref_how_to_help_list[0];
    Deactivate_Help_List();
    Set_Help_List((short *)info_help_list, 3);
}

void Turn_Summary_Popup_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)turn_summary_popup_help_list, 1);
}

void Turn_Summary_Help(void)
{
    info_help_list[2] = turn_summary_help_list[0];
    Deactivate_Help_List();
    Set_Help_List((short *)info_help_list, 3);
}

void Race_Statistics_Help(void)
{
    info_help_list[2] = race_statistics_help_list[0];
    Deactivate_Help_List();
    Set_Help_List((short *)info_help_list, 3);
}

void Tech_Review_Help(void)
{
    info_help_list[2] = tech_review_help_list[0];
    Deactivate_Help_List();
    Set_Help_List((short *)info_help_list, 3);
}

void History_Graph_Help(void)
{
    info_help_list[2] = history_graph_help_list[0];
    Deactivate_Help_List();
    Set_Help_List((short *)info_help_list, 3);
}

void Technology_Select_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)technology_select_help_list, 3);
}

void Technology_Change_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)technology_change_help_list, 3);
}

void Tech_Select_List_Right_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)technology_list1_help_list, 2);
}

void Tech_Select_List_Left_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)technology_list2_help_list, 2);
}

void Tech_Change_List_Right_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)technology_list3_help_list, 2);
}

void Tech_Change_List_Left_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)technology_list4_help_list, 2);
}

void Races_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)races_help_list, 8);
}

void Report_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)report_help_list, 1);
}

void Audience_Menu_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)audience_menu_help_list, 1);
}

void Treaties_Menu_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)treaties_menu_help_list, 1);
}

void Treaties_Race_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)treaties_race_help_list, 1);
}

void War_Race_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)war_race_help_list, 1);
}

void Trade_Menu_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)trade_menu_help_list, 1);
}

void Trade_Cash_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)trade_cash_help_list, 1);
}

void Trade_Tech_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)trade_tech_help_list, 1);
}

void Tech_Swap_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)tech_swap_help_list, 1);
}

void Tribute_Menu_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)tribute_menu_help_list, 1);
}

void Tribute_Cash_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)tribute_cash_help_list, 1);
}

void Tribute_Tech_Help(void)
{
    Deactivate_Help_List();
    Set_Help_List((short *)tribute_tech_help_list, 1);
}

static void My_Set_Help_List(short *list, int count)
{
    Deactivate_Help_List();
    Set_Help_List(list, count);
}
