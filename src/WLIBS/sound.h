/* sound.h - the engine's sound interface (F:\WLIBS\sound.h: name and place Simtex's, from sound.c's include
   list, where it comes first - its SampleHandle typedef precedes wsimtex.h's types in sound.c's type table);
   the structs from sound.c's type records, the rest ours. */
#ifndef SOUND_H
#define SOUND_H

typedef int SampleHandle;

typedef struct {
    short entries;
    unsigned short magic_number;
    short file_type;
    short dummy;
    long offsets[510];
} lbxHeader;

typedef struct {
    int location;
    int length;
    int state;
    char handle[16];
    int soundNum;
    int next;
    int prev;
} SoundIndex;

#endif
