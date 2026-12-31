#include <stdio.h>
#include "\WLIBS\\wsimtex.h"

static unsigned char lbx_buffer[17000];
static char current_lbx_file_name[100];
static short max_lbx_file_count;
static short current_lbx_entry;

void LBX_Open_File(char *lbx_name)
{
    FILE *LBX_fptr;
    int i, magic_number, lbx_file_count, file_count;
    long temp;
    char buffer[256];

    strcpy(current_lbx_file_name, lbx_name);

    for (i = 0; i < 12 && current_lbx_file_name[i] != 0; i++)
        if (current_lbx_file_name[i] == '.')
            current_lbx_file_name[i] = 0;
    strcat(current_lbx_file_name, ".LBX");

    for (i = 0; i < 256; i++) buffer[i] = 0;

    LBX_fptr = fopen(lbx_name, "wb");

    file_count = 0;
    fwrite(&file_count, 2, 1, LBX_fptr);

    magic_number = 0xfead;
    fwrite(&magic_number, 2, 1, LBX_fptr);

    fwrite(lbx_buffer, 2, 1, LBX_fptr);

    fwrite(lbx_buffer, 2, 1, LBX_fptr);

    current_lbx_entry = 0;

    fwrite(lbx_buffer, 0x7f8, 1, LBX_fptr);

    max_lbx_file_count = file_count;

    fclose(LBX_fptr);
}


void LBX_Add_File(char *entry_file_name)
{
    FILE *LBX_fptr, *entry_fptr;
    unsigned long LBX_len, entry_len, foffset, next_offset, temp, file_pos;
    char temp_buffer[100];
    int i;
    unsigned int file_size, current_pos;
    unsigned char *buffer_lbx;

    if (current_lbx_entry >= 500) Exit_With_Message("Max of 500 library entries");

    temp = 0;

    LBX_len = LOF(current_lbx_file_name);
    printf("LBX_len = %d\n", LBX_len);
    entry_len = LOF(entry_file_name);
    printf("entry_len = %d\n", entry_len);

    LBX_fptr = fopen(current_lbx_file_name, "r+b");
    entry_fptr = fopen(entry_file_name, "rb");



    foffset = current_lbx_entry * 4 + 8;
    fseek(LBX_fptr, foffset, 0);
    fwrite(&LBX_len, 4, 1, LBX_fptr);

    next_offset = LBX_len + entry_len;
    fwrite(&next_offset, 4, 1, LBX_fptr);



    foffset = 0;
    fseek(LBX_fptr, foffset, 2);

    buffer_lbx = malloc(0x10000);
    while (entry_len >= 0x10000)
    {
        fread(buffer_lbx, 0x10000, 1, entry_fptr);
        fwrite(buffer_lbx, 0x10000, 1, LBX_fptr);
        current_pos = ftell(LBX_fptr);
        entry_len -= 0x10000;

        printf("File size = %d\tentry_len = %d\n", current_pos, entry_len);
    }

    if (entry_len > 0)
    {
        fread(buffer_lbx, entry_len, 1, entry_fptr);
        fwrite(buffer_lbx, entry_len, 1, LBX_fptr);
        entry_len -= entry_len;
    }

    free(buffer_lbx);
    printf("entry_len = %d\n", entry_len);

    current_lbx_entry++;
    fseek(LBX_fptr, 0, 0);
    fwrite(&current_lbx_entry, 2, 1, LBX_fptr);

    temp = 0;
    fseek(LBX_fptr, 4, 0);
    fwrite(&temp, 2, 1, LBX_fptr);

    fclose(LBX_fptr);
    fclose(entry_fptr);
}


void LBX_Add_Data_File(char *entry_file_name, long starting_offset, int record_count, int record_size)
{
    FILE *LBX_fptr, *entry_fptr;
    long LBX_len, entry_len, foffset, next_offset, temp, file_pos, entry_length;
    char temp_buffer[100];
    int i, sizer;


    if (current_lbx_entry >= 500) Exit_With_Message("Max of 500 library entries");

    temp = 0;

    LBX_len = LOF(current_lbx_file_name);
    entry_len = LOF(entry_file_name);

    if (record_count * record_size + starting_offset > entry_len)
        Exit_With_Message("ERROR- Data definition exceeds length of file in ");

    entry_length = record_count * record_size;

    LBX_fptr = fopen(current_lbx_file_name, "r+b");
    entry_fptr = fopen(entry_file_name, "rb");



    foffset = current_lbx_entry * 4 + 8;
    fseek(LBX_fptr, foffset, 0);
    fwrite(&LBX_len, 4, 1, LBX_fptr);

    next_offset = LBX_len + entry_length + 4;
    fwrite(&next_offset, 4, 1, LBX_fptr);





    foffset = 0;
    fseek(LBX_fptr, foffset, 2);
    fseek(entry_fptr, starting_offset, 0);

    fwrite(&record_count, 2, 1, LBX_fptr);
    fwrite(&record_size, 2, 1, LBX_fptr);

    while (entry_length >= 0x4000)
    {
        fread(lbx_buffer, 0x4000, 1, entry_fptr);
        fwrite(lbx_buffer, 0x4000, 1, LBX_fptr);
        entry_length -= 0x4000;
    }

    if (entry_length > 0)
    {
        sizer = entry_length;
        fread(lbx_buffer, sizer, 1, entry_fptr);
        fwrite(lbx_buffer, sizer, 1, LBX_fptr);
    }

    current_lbx_entry++;
    fseek(LBX_fptr, 0, 0);
    fwrite(&current_lbx_entry, 2, 1, LBX_fptr);

    temp = 0;
    fseek(LBX_fptr, 4, 0);
    fwrite(&temp, 2, 1, LBX_fptr);

    fclose(LBX_fptr);
    fclose(entry_fptr);
}










void LBX_Extract_File(char *source_file_name, int entry_num)
{
    FILE *LBX_fptr, *source_fptr;
    long LBX_len, entry_len, foffset, next_offset, temp, file_pos, start_pos, end_pos;
    char temp_buffer[100], entry_name[30], entry_description[30];
    int i;


    if (current_lbx_entry >= 500) Exit_With_Message("Max of 500 library entries");

    temp = 0;

    LBX_len = LOF(current_lbx_file_name);
    LBX_fptr = fopen(current_lbx_file_name, "r+b");

    source_fptr = fopen(source_file_name, "rb");
    foffset = entry_num * 4 + 8;
    fseek(source_fptr, foffset, 0);
    fread(&start_pos, 4, 1, source_fptr);
    fread(&end_pos, 4, 1, source_fptr);

    entry_len = end_pos - start_pos;
    fseek(source_fptr, start_pos, 0);



    foffset = current_lbx_entry * 4 + 8;
    fseek(LBX_fptr, foffset, 0);
    fwrite(&LBX_len, 4, 1, LBX_fptr);

    next_offset = LBX_len + entry_len;
    fwrite(&next_offset, 4, 1, LBX_fptr);



    foffset = 0;
    fseek(LBX_fptr, foffset, 2);

    while (entry_len >= 0x4000)
    {
        fread(lbx_buffer, 0x4000, 1, source_fptr);
        fwrite(lbx_buffer, 0x4000, 1, LBX_fptr);
        entry_len -= 0x4000;
    }

    if (entry_len > 0)
    {
        fread(lbx_buffer, entry_len, 1, source_fptr);
        fwrite(lbx_buffer, entry_len, 1, LBX_fptr);
    }

    current_lbx_entry++;
    fseek(LBX_fptr, 0, 0);
    fwrite(&current_lbx_entry, 2, 1, LBX_fptr);

    fclose(LBX_fptr);
    fclose(source_fptr);
}

/* F:\WLIBS\lbx\makelbx.c - LBX archive writer (an engine tool module the game links but does not call: create an
   archive, append a file or a record range of a data file, copy an entry over from another archive, read the
   header's type / count). Names Simtex's (debug info); layout ours. Compiled with the DOS-hosted 10.0a
   compiler (OQ8, tools/doscc.py). */



int Read_LBX_File_Type(char *lbx_name)
{
    FILE *LBX_fptr;
    int file_type;

    LBX_fptr = fopen(lbx_name, "rb");
    fseek(LBX_fptr, 4, 0);
    fread(&file_type, 2, 1, LBX_fptr);
    fclose(LBX_fptr);

    return file_type;
}


int Read_LBX_File_Entry_Count(char *lbx_name)
{
    FILE *LBX_fptr;
    int file_count;

    LBX_fptr = fopen(lbx_name, "rb");
    fseek(LBX_fptr, 0, 0);
    fread(&file_count, 2, 1, LBX_fptr);
    fclose(LBX_fptr);

    return file_count;
}





void Repeat_LBX_File()
{
    FILE *LBX_fptr, *entry_fptr;
    long LBX_len, entry_len, foffset, next_offset, temp, file_pos, coffset;
    char temp_buffer[100];
    int i;

    LBX_len = LOF(current_lbx_file_name);
    LBX_fptr = fopen(current_lbx_file_name, "r+b");



    foffset = current_lbx_entry * 4 + 8;
    fseek(LBX_fptr, foffset, 0);

    fwrite(&LBX_len, 4, 1, LBX_fptr);

    next_offset = LBX_len;
    fwrite(&next_offset, 4, 1, LBX_fptr);


    foffset = 0;
    current_lbx_entry++;
    fseek(LBX_fptr, foffset, 0);
    fwrite(&current_lbx_entry, 2, 1, LBX_fptr);



    fclose(LBX_fptr);
}
