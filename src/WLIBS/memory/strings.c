#include <stdio.h>
#include <dos.h>
#include "l:\simtex\wsimtex.h"







void String_To_Upper(char *name)
{
    int i;


    for (i = 0; name[i] != 0; i++)
        if (name[i] >= 'a' && name[i] <= 127) name[i] -= 32;
}








void String_To_Lower(char *name)
{
    int i;


    for (i = 0; name[i] != 0; i++)
        if (name[i] >= 'A' && name[i] <= 'Z') name[i] += 32;
}








void Trim(char *name)
{
    int i;
    int start_pos;
    int end_pos;
    start_pos = 0;
    while (name[start_pos] == ' ') ++start_pos;
    strcpy(name, &name[start_pos]);

    end_pos = 0;
    while (name[end_pos] != 0) ++end_pos;


    end_pos -= 1;
    while (end_pos >= 0 && name[end_pos] == ' ') {

        name[end_pos] = 0;
        end_pos -= 1;
    }

}





void Swap(int *value1, int *value2)
{
    int temp;

    temp = *value1;
    *value1 = *value2;
    *value2 = temp;
}




void Swap_Short(short *value1, short *value2)
{
    short temp;

    temp = *value1;
    *value1 = *value2;
    *value2 = temp;
}




void Swap_Char(char *value1, char *value2)
{
    char temp;

    temp = *value1;
    *value1 = *value2;
    *value2 = temp;
}





void Swap_Long(long *value1, long *value2)
{
    long temp;

    temp = *value1;
    *value1 = *value2;
    *value2 = temp;
}





void Delete_Structure(short record_num, char *address, int struct_size, short total_records)
{

    if (record_num < total_records - 1)

        Copy_Structure(address + record_num * struct_size, address + (record_num + 1) * struct_size,
                       (total_records - record_num - 1) * struct_size);


}

/* strings.c - string and swap helpers (Master of Orion II 1.31 engine, F:\WLIBS\memory\strings.c).
   Names, types, locals and line numbers are Simtex's (debug info); the text between the numbered lines is
   ours; strcpy and Copy_Structure are called without prototypes (no string.h in the include list). */
