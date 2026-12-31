/* ESTRINGS.C - the game's text table (Master of Orion II 1.31, D:\MOX\OTHERS\ESTRINGS.C): estrings.lbx (or the
   language's version) loaded into string_data, split into 812 strings, the label tables of the other modules
   pointed into it. Reconstructed from ORION2.EXE; function and global names are Simtex's (debug info), parameter
   names ours. Load_H_And_Pro_File_Strings is generated from the original's code (trials/t48_estrings_gen.py). */

#include <string.h>

char *Farload_Data_Static(char *file_name, int entry_num, char *base_seg, int start_rec, int num_recs, int record_size);
void Exit_With_Message(char *message);
void Load_H_And_Pro_File_Strings(void);

extern char settings[];                 /* MOX.C; settings[0xd2] = the language (0 English .. 5 Polish) - ours */

#pragma pack(1)
struct s_skill_data_entry {             /* ours: MOX.C's skill_data records (18 bytes); name filled here */
    unsigned char head[10];
    char *name;
    char *format;
};
#pragma pack()
extern struct s_skill_data_entry skill_data[];
extern char *personality_labels[];
extern char *objective_labels[];
extern char *treaty_labels[];
extern char *government_labels[];
extern char *race_names[];
extern char *help_category_labels[];
extern char *spectral_class_string[];
extern char *planet_size_string[];
extern char *mineral_class_string[];
extern char *planet_gravity_string[];
extern char *planet_atmosphere_string[];
extern char *planet_group_string[];
extern char *planet_special_string[];
extern char *planet_type_string[];
extern char *planet_climate_string[];
extern char *admin_skill_names[];
extern char *officer_level_names[];
extern char *star_officer_level_names[];
extern char *hyper_field_title;

static char e_strings_been_loaded = 0;
static char string_data[21000];
static char *strings[812];
int i;

char *E_Strings(short string_num)
{
    return strings[string_num];
}

void Load_E_Strings(void)
{
    char *string_ptr;
    short k;

    if (settings[0xd2] == 0)
        string_ptr = Farload_Data_Static("estrings.lbx", 0, string_data, 0, 1, 21000);
    else if (settings[0xd2] == 1)
        string_ptr = Farload_Data_Static("estrGERM.lbx", 0, string_data, 0, 1, 21000);
    else if (settings[0xd2] == 2)
        string_ptr = Farload_Data_Static("estrFREN.lbx", 0, string_data, 0, 1, 21000);
    else if (settings[0xd2] == 3)
        string_ptr = Farload_Data_Static("estrSPAN.lbx", 0, string_data, 0, 1, 21000);
    else if (settings[0xd2] == 4)
        string_ptr = Farload_Data_Static("estrITAL.lbx", 0, string_data, 0, 1, 21000);
    else if (settings[0xd2] == 5)
        string_ptr = Farload_Data_Static("estrPOLI.lbx", 0, string_data, 0, 1, 21000);

    for (k = 0; k < sizeof(strings) / sizeof(strings[0]); k++)
    {
        strings[k] = string_ptr;
        string_ptr += strlen(string_ptr) + 1;
    }
    if (string_ptr > string_data + sizeof(string_data))
        Exit_With_Message("you blew the array eric");

    Load_H_And_Pro_File_Strings();

    if (settings[0xd2] == 1)
        strcpy(strings[368], "maingerm.lbx");
    else if (settings[0xd2] == 0)
        strcpy(strings[368], "maintext.lbx");
    else if (settings[0xd2] == 2)
        strcpy(strings[368], "mainfren.lbx");
    else if (settings[0xd2] == 3)
        strcpy(strings[368], "mainspan.lbx");
    else if (settings[0xd2] == 4)
        strcpy(strings[368], "mainital.lbx");
    else if (settings[0xd2] == 5)
        strcpy(strings[368], "mainpoli.lbx");
}

void Load_H_And_Pro_File_Strings(void)
{
    personality_labels[0] = E_Strings(616);
    personality_labels[1] = E_Strings(617);
    personality_labels[2] = E_Strings(618);
    personality_labels[3] = E_Strings(619);
    personality_labels[4] = E_Strings(620);
    personality_labels[5] = E_Strings(621);
    personality_labels[6] = E_Strings(622);
    objective_labels[0] = E_Strings(623);
    objective_labels[1] = E_Strings(624);
    objective_labels[2] = E_Strings(625);
    objective_labels[3] = E_Strings(626);
    objective_labels[4] = E_Strings(627);
    objective_labels[5] = E_Strings(628);
    treaty_labels[0] = E_Strings(629);
    treaty_labels[1] = E_Strings(630);
    treaty_labels[2] = E_Strings(631);
    treaty_labels[3] = E_Strings(632);
    treaty_labels[4] = E_Strings(633);
    treaty_labels[5] = E_Strings(634);
    treaty_labels[6] = E_Strings(635);
    government_labels[0] = E_Strings(636);
    government_labels[1] = E_Strings(637);
    government_labels[2] = E_Strings(638);
    government_labels[3] = E_Strings(639);
    government_labels[4] = E_Strings(640);
    government_labels[5] = E_Strings(641);
    government_labels[6] = E_Strings(642);
    government_labels[7] = E_Strings(643);
    race_names[0] = E_Strings(645);
    race_names[1] = E_Strings(646);
    race_names[2] = E_Strings(647);
    race_names[3] = E_Strings(648);
    race_names[4] = E_Strings(649);
    race_names[5] = E_Strings(650);
    race_names[6] = E_Strings(651);
    race_names[7] = E_Strings(652);
    race_names[8] = E_Strings(653);
    race_names[9] = E_Strings(654);
    race_names[10] = E_Strings(655);
    race_names[11] = E_Strings(656);
    race_names[12] = E_Strings(657);
    race_names[13] = E_Strings(658);
    race_names[14] = E_Strings(659);
    race_names[15] = E_Strings(173);
    race_names[16] = E_Strings(246);
    race_names[17] = E_Strings(272);
    race_names[18] = E_Strings(281);
    race_names[19] = E_Strings(324);
    help_category_labels[0] = E_Strings(142);
    help_category_labels[1] = E_Strings(660);
    help_category_labels[2] = E_Strings(661);
    help_category_labels[3] = E_Strings(662);
    help_category_labels[4] = E_Strings(663);
    help_category_labels[5] = E_Strings(664);
    help_category_labels[6] = E_Strings(665);
    help_category_labels[7] = E_Strings(666);
    help_category_labels[8] = E_Strings(667);
    help_category_labels[9] = E_Strings(668);
    help_category_labels[10] = E_Strings(669);
    help_category_labels[11] = E_Strings(670);
    help_category_labels[12] = E_Strings(671);
    help_category_labels[13] = E_Strings(672);
    help_category_labels[14] = E_Strings(673);
    help_category_labels[15] = E_Strings(674);
    help_category_labels[16] = E_Strings(675);
    spectral_class_string[0] = E_Strings(676);
    spectral_class_string[1] = E_Strings(677);
    spectral_class_string[2] = E_Strings(678);
    spectral_class_string[3] = E_Strings(679);
    spectral_class_string[4] = E_Strings(680);
    spectral_class_string[5] = E_Strings(681);
    spectral_class_string[6] = E_Strings(682);
    planet_size_string[0] = E_Strings(683);
    planet_size_string[1] = E_Strings(480);
    planet_size_string[2] = E_Strings(371);
    planet_size_string[3] = E_Strings(360);
    planet_size_string[4] = E_Strings(323);
    mineral_class_string[0] = E_Strings(684);
    mineral_class_string[1] = E_Strings(423);
    mineral_class_string[2] = E_Strings(685);
    mineral_class_string[3] = E_Strings(450);
    mineral_class_string[4] = E_Strings(686);
    planet_gravity_string[0] = E_Strings(687);
    planet_gravity_string[1] = E_Strings(688);
    planet_gravity_string[2] = E_Strings(689);
    planet_atmosphere_string[0] = E_Strings(690);
    planet_atmosphere_string[1] = E_Strings(691);
    planet_atmosphere_string[2] = E_Strings(692);
    planet_group_string[0] = E_Strings(693);
    planet_group_string[1] = E_Strings(694);
    planet_group_string[2] = E_Strings(695);
    planet_group_string[3] = E_Strings(696);
    planet_special_string[0] = E_Strings(697);
    planet_special_string[1] = E_Strings(698);
    planet_special_string[2] = E_Strings(699);
    planet_special_string[3] = E_Strings(700);
    planet_special_string[4] = E_Strings(701);
    planet_special_string[5] = E_Strings(702);
    planet_special_string[6] = E_Strings(703);
    planet_special_string[7] = E_Strings(704);
    planet_special_string[8] = E_Strings(705);
    planet_special_string[9] = E_Strings(706);
    planet_special_string[10] = E_Strings(707);
    planet_special_string[11] = E_Strings(708);
    planet_type_string[0] = E_Strings(709);
    planet_type_string[1] = E_Strings(710);
    planet_type_string[2] = E_Strings(711);
    planet_type_string[3] = E_Strings(712);
    planet_type_string[4] = E_Strings(713);
    planet_type_string[5] = E_Strings(714);
    planet_type_string[6] = E_Strings(715);
    planet_type_string[7] = E_Strings(716);
    planet_type_string[8] = E_Strings(717);
    planet_type_string[9] = E_Strings(718);
    planet_climate_string[0] = E_Strings(539);
    planet_climate_string[1] = E_Strings(719);
    planet_climate_string[2] = E_Strings(720);
    planet_climate_string[3] = E_Strings(721);
    planet_climate_string[4] = E_Strings(722);
    planet_climate_string[5] = E_Strings(399);
    planet_climate_string[6] = E_Strings(501);
    planet_climate_string[7] = E_Strings(184);
    planet_climate_string[8] = E_Strings(723);
    planet_climate_string[9] = E_Strings(303);
    skill_data[0].name = E_Strings(724);
    skill_data[1].name = E_Strings(725);
    skill_data[2].name = E_Strings(726);
    skill_data[3].name = E_Strings(727);
    skill_data[4].name = E_Strings(623);
    skill_data[5].name = E_Strings(728);
    skill_data[6].name = E_Strings(729);
    skill_data[7].name = E_Strings(730);
    skill_data[8].name = E_Strings(731);
    skill_data[9].name = E_Strings(732);
    skill_data[10].name = E_Strings(733);
    skill_data[11].name = E_Strings(734);
    skill_data[12].name = E_Strings(735);
    skill_data[13].name = E_Strings(736);
    skill_data[14].name = E_Strings(737);
    skill_data[15].name = E_Strings(738);
    skill_data[16].name = E_Strings(739);
    skill_data[17].name = E_Strings(740);
    skill_data[18].name = E_Strings(741);
    skill_data[19].name = E_Strings(742);
    skill_data[20].name = E_Strings(743);
    skill_data[21].name = E_Strings(744);
    skill_data[22].name = E_Strings(745);
    skill_data[23].name = E_Strings(746);
    skill_data[24].name = E_Strings(747);
    skill_data[25].name = E_Strings(748);
    skill_data[26].name = E_Strings(749);
    skill_data[27].name = E_Strings(750);
    skill_data[28].name = E_Strings(751);
    skill_data[29].name = E_Strings(752);
    skill_data[30].name = E_Strings(753);
    skill_data[31].name = E_Strings(754);
    skill_data[32].name = E_Strings(755);
    skill_data[33].name = E_Strings(756);
    skill_data[34].name = E_Strings(757);
    skill_data[35].name = E_Strings(758);
    skill_data[36].name = E_Strings(759);
    skill_data[37].name = E_Strings(760);
    skill_data[38].name = E_Strings(761);
    skill_data[39].name = E_Strings(762);
    skill_data[40].name = E_Strings(672);
    skill_data[41].name = E_Strings(763);
    skill_data[42].name = E_Strings(764);
    skill_data[43].name = E_Strings(765);
    skill_data[44].name = E_Strings(766);
    skill_data[45].name = E_Strings(767);
    skill_data[46].name = E_Strings(768);
    skill_data[47].name = E_Strings(769);
    skill_data[48].name = E_Strings(770);
    skill_data[49].name = E_Strings(771);
    skill_data[50].name = E_Strings(772);
    skill_data[51].name = E_Strings(773);
    skill_data[52].name = E_Strings(774);
    skill_data[53].name = E_Strings(775);
    admin_skill_names[0] = E_Strings(731);
    admin_skill_names[1] = E_Strings(735);
    admin_skill_names[2] = E_Strings(739);
    admin_skill_names[3] = E_Strings(745);
    admin_skill_names[4] = E_Strings(747);
    admin_skill_names[5] = E_Strings(749);
    admin_skill_names[6] = E_Strings(761);
    admin_skill_names[7] = E_Strings(764);
    admin_skill_names[8] = E_Strings(768);
    officer_level_names[0] = E_Strings(776);
    officer_level_names[1] = E_Strings(777);
    officer_level_names[2] = E_Strings(778);
    officer_level_names[3] = E_Strings(779);
    officer_level_names[4] = E_Strings(780);
    officer_level_names[5] = E_Strings(781);
    star_officer_level_names[0] = E_Strings(782);
    star_officer_level_names[1] = E_Strings(783);
    star_officer_level_names[2] = E_Strings(784);
    star_officer_level_names[3] = E_Strings(785);
    star_officer_level_names[4] = E_Strings(786);
    star_officer_level_names[5] = E_Strings(787);
    hyper_field_title = strings[644];
}
