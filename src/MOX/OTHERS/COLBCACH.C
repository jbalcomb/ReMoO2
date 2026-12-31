/* COLBCACH.C - a 40-slot cache of colony building pictures (Master of Orion II 1.31, D:\MOX\OTHERS\COLBCACH.C):
   each slot remembers which building / map cell it holds and when it was last used. Reconstructed from ORION2.EXE;
   function and variable names are Simtex's (debug info), parameter / local names ours. */

#include <stdio.h>
#include <time.h>

char *Allocate_First_Block(char *block, int size);
char *Allocate_Next_Block(char *block, int size);
char *E_Strings(short string_num);
short Bldg_Coords_To_Effective_Frame(int col, int row);
char *Buffer_Reload(char *file_name, int entry_num, char *base_seg);

extern char *building_cache_seg;
extern char *global_cache_seg;

short bldg_cache_index[40];
short bldg_cache_col[40];
short bldg_cache_row[40];
char *bldg_cache[40];
clock_t bldg_cache_time_stamp[40];
char *bldg_cache_seg[40];

void Allocate_Bldg_Cache(void)
{
    short i;

    for (i = 0; i < 40; i++)
    {
        if (i == 0)
            bldg_cache[i] = Allocate_First_Block(building_cache_seg, 0x2c00);
        else
            bldg_cache[i] = Allocate_Next_Block(building_cache_seg, 0x2c00);
        bldg_cache_time_stamp[i] = clock();
        bldg_cache_index[i] = -1;
        bldg_cache_col[i] = -1;
        bldg_cache_row[i] = -1;
    }
}

void Deallocate_Bldg_Cache(void)
{
    short i;

    for (i = 0; i < 40; i++)
    {
        bldg_cache[i] = 0;
        bldg_cache_index[i] = -1;
        bldg_cache_col[i] = -1;
        bldg_cache_row[i] = -1;
        bldg_cache_time_stamp[i] = clock();
    }
}

static char *Bldg_In_Cache(short col, short row, short index)
{
    short i;

    for (i = 0; i < 40; i++)
    {
        if (bldg_cache_index[i] == index && bldg_cache_col[i] == col && bldg_cache_row[i] == row)
        {
            bldg_cache_time_stamp[i] = clock();
            return bldg_cache_seg[i];
        }
    }
    return 0;
}

static char Oldest_Slot_In_Bldg_Cache(void)
{
    short i, oldest;

    oldest = 0;
    for (i = 0; i < 40; i++)
    {
        if (bldg_cache_time_stamp[i] < bldg_cache_time_stamp[oldest])
            oldest = i;
    }
    return oldest;
}

static void Touch_Slot(short slot)
{
    bldg_cache_time_stamp[slot] = clock();
}

void Touch_Bldg(short col, short row, short index)
{
    short i;

    for (i = 0; i < 40; i++)
    {
        if (bldg_cache_index[i] == index && bldg_cache_col[i] == col && bldg_cache_row[i] == row)
            bldg_cache_time_stamp[i] = clock();
    }
}

char *Cache_Load_Bldg(short col, short row, short index)
{
    char file_name[28];
    int number;

    number = index - 1;
    sprintf(file_name, E_Strings(201), number / 10);
    return Buffer_Reload(file_name, Bldg_Coords_To_Effective_Frame(col, row) + number % 10 * 36, global_cache_seg);
}
