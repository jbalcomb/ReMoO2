/* lbx.h - the sound library's LBX archive handle (F:\WLIBS\lbx.h: the name and place are Simtex's from
   sound\lbx.c's include list; LBX_Index / LBX from its type records (both anonymous typedef'd structs);
   the prototypes ours). */
#include <stdio.h>

typedef struct {
    long location;
    long length;
} LBX_Index;

typedef struct {
    short entries;
    unsigned short magic_number;
    short file_type;
    short dummy;
    FILE *f;
    LBX_Index indices[510];
    char filename[80];
} LBX;

void LBX_create(char *lbxname);
void LBX_init(LBX *lbx, char *filename);
void LBX_uninit(LBX *lbx);
void LBX_readRecord(LBX *lbx, int num, void *ptr);
void LBX_readPartialRecord(LBX *lbx, int num, void *ptr, int offset, int size);
long LBX_getRecordLength(LBX *lbx, int num);
long LBX_getRecordLocation(LBX *lbx, int num);
void LBX_writeRecord(LBX *lbx, int num, void *ptr, int size);
void LBX_appendRecord(LBX *lbx, int num, void *ptr, int size);
void LBX_deleteRecord(LBX *lbx, int num);
