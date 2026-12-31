/* smckplay.h - the engine's Smacker player interface (F:\WLIBS\smckplay.h in smckplay.c's include list: name and
   place Simtex's; the prototypes ours, from the debug info). */
#ifndef SMCKPLAY_H
#define SMCKPLAY_H
char Open_Smacker_Animation(char *name, char sound_flag, unsigned int user_flags);
void Set_Smacker_Animation_Frame(int frame_num);
int Get_Smacker_Animation_Height(void);
int Get_Smacker_Animation_Width(void);
int Get_Smacker_Animation_Total_Frames(void);
int Get_Smacker_Animation_Frame(void);
void Draw_Smacker_Animation(int x, int y);
void Close_Smacker_Animation(void);
void Set_Smacker_Palette(void);
#endif
