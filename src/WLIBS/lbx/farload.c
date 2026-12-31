#include "..\wsimtex.h"
#include <string.h>
#include <stdio.h>

/* F:\WLIBS\lbx\farload.c - loading LBX archive entries (whole entries or record ranges) with error reporting
   (MoO2 1.31). Names Simtex's (debug info); layout ours. */

struct struct_lbx_header {
    short entries;
    unsigned short magic_number;
    short file_type;
    short dummy;
    long offsets[510];
};

struct struct_lbx_header lbx_header;
FILE *farload_fptr;
char secondary_drive_path[50] = "";
int farload_file_flag = 0;
char farload_file_name[15];

char *Farload_Library(char *file_name, int entry_num, char *base_seg, int allocation_type);
char *Farload_Library_Data(char *file_name, int entry_num, char *base_seg, int allocation_type,
                           unsigned int start_rec, unsigned short num_recs, unsigned short record_size);
void Error_Handler(char *file_name, int error_num, int entry_num);


































char *Farload(char *file_name, int entry_num)
{
    char *pointer;

    pointer = Farload_Library(file_name, entry_num, 0, 0);
    return(pointer);
}

char *Far_Reload(char *file_name, int entry_num, char *base_seg)
{
    char *pointer;

    pointer = Farload_Library(file_name, entry_num, base_seg, 1);
    return(pointer);
}

char *Far_Reload_Next(char *file_name, int entry_num, char *base_seg)
{
    char *pointer;

    pointer = Farload_Library(file_name, entry_num, base_seg, 2);
    return(pointer);
}






char *Farload_Data(char *file_name, int entry_num, int start_rec, int num_recs, int record_size)
{
    char *pointer;

    pointer = Farload_Library_Data(file_name, entry_num, 0, 0, start_rec, num_recs, record_size);

    return(pointer);
}

char *Far_Reload_Data(char *file_name, int entry_num, char *base_seg, int start_rec, int num_recs, int record_size)
{
    char *pointer;

    pointer = Farload_Library_Data(file_name, entry_num, base_seg, 1, start_rec, num_recs, record_size);

    return(pointer);
}

char *Far_Reload_Next_Data(char *file_name, int entry_num, char *base_seg, int start_rec, int num_recs, int record_size)
{
    char *pointer;

    pointer = Farload_Library_Data(file_name, entry_num, base_seg, 2, start_rec, num_recs, record_size);

    return(pointer);
}

char *Farload_Data_Static(char *file_name, int entry_num, char *base_seg, int start_rec, int num_recs, int record_size)
{
    char *pointer;

    pointer = Farload_Library_Data(file_name, entry_num, base_seg, 3, start_rec, num_recs, record_size);

    return(pointer);
}


char *Farload_Library(char *file_name, int entry_num, char *base_seg, int allocation_type)
{
    int file_index, space_remaining, current_extended_flag, alternate_set;
    unsigned int num_blocks, current_seg, read_size;
    long foffset, entry_start, entry_end, entry_length;
    char full_file_path[60];
    char *pointer;


    if (entry_num < 0)
        Error_Handler(file_name, 4, entry_num);

    if (farload_file_flag == 0 || stricmp(file_name, farload_file_name) != 0) {

        if (farload_file_flag != 0)
            fclose(farload_fptr);

        strcpy(farload_file_name, file_name);
        farload_fptr = fopen(file_name, "rb");

        if (farload_fptr == NULL) {

            if (secondary_drive_path[0] == 0)
                Error_Handler(file_name, 1, entry_num);

            strcpy(full_file_path, secondary_drive_path);
            strcat(full_file_path, farload_file_name);
            farload_fptr = fopen(full_file_path, "rb");

            if (farload_fptr == NULL)
                Error_Handler(file_name, 1, entry_num);
        }

        fread(&lbx_header, sizeof(lbx_header), 1, farload_fptr);

        if (lbx_header.magic_number != 0xFEAD)
            Error_Handler(file_name, 7, entry_num);

        farload_file_flag = 1;
    }

    if (lbx_header.entries <= entry_num)
        Error_Handler(file_name, 8, entry_num);

    entry_start = lbx_header.offsets[entry_num];
    entry_end = lbx_header.offsets[entry_num + 1];
    entry_length = entry_end - entry_start;

    fseek(farload_fptr, entry_start, SEEK_SET);

    switch (allocation_type) {
        case 0:

            pointer = Allocate_Space_No_Header(entry_length);
            if (pointer == NULL)
                Error_Handler(file_name, 3, entry_num);
            break;

        case 1:
            pointer = Allocate_First_Block_No_Header(base_seg, entry_length);
            if (pointer == NULL)
                Error_Handler(file_name, 5, entry_num);
            break;

        case 2:
            pointer = Allocate_Next_Block_No_Header(base_seg, entry_length);
            if (pointer == NULL)
                Error_Handler(file_name, 5, entry_num);
            break;

        case 4:
            return(0);
    }

    fread(pointer, entry_length, 1, farload_fptr);

    return(pointer);
}



char *Farload_Library_Data(char *file_name, int entry_num, char *base_seg, int allocation_type,
                           unsigned int start_rec, unsigned short num_recs, unsigned short record_size)
{
    int allocation_seg, file_index, space_remaining, current_extended_flag;
    unsigned short max_records, rec_size;
    unsigned int num_blocks, current_seg, read_size;
    long foffset, entry_start, entry_end, entry_length;
    char full_file_path[60];
    char *pointer;


    if (entry_num < 0) Error_Handler(file_name, 4, entry_num);

    if (farload_file_flag == 0 || stricmp(file_name, farload_file_name) != 0) {

        if (farload_file_flag != 0) fclose(farload_fptr);

        strcpy(farload_file_name, file_name);
        farload_fptr = fopen(file_name, "rb");

        if (farload_fptr == NULL) {

            if (secondary_drive_path[0] == 0)
                Error_Handler(file_name, 1, entry_num);

            strcpy(full_file_path, secondary_drive_path);
            strcat(full_file_path, farload_file_name);
            farload_fptr = fopen(full_file_path, "rb");

            if (farload_fptr == NULL)
                Error_Handler(file_name, 1, entry_num);
        }

        fread(&lbx_header, sizeof(lbx_header), 1, farload_fptr);

        if (lbx_header.magic_number != 0xFEAD)
            Error_Handler(file_name, 7, entry_num);

        farload_file_flag = 1;
    }

    if (lbx_header.entries <= entry_num)
        Error_Handler(file_name, 8, entry_num);

    entry_start = lbx_header.offsets[entry_num];
    entry_end = lbx_header.offsets[entry_num + 1];
    entry_length = entry_end - entry_start;

    fseek(farload_fptr, entry_start, SEEK_SET);

    fread(&max_records, 2, 1, farload_fptr);
    fread(&rec_size, 2, 1, farload_fptr);

    if (num_recs == -1)
        num_recs = max_records - start_rec;

    if (max_records <= start_rec) Error_Handler(file_name, 10, entry_num);
    if (rec_size != record_size) Error_Handler(file_name, 9, entry_num);

    fseek(farload_fptr, rec_size * start_rec, SEEK_CUR);


    entry_length = rec_size * num_recs;


    switch (allocation_type) {
        case 0:
            pointer = Allocate_Space_No_Header(entry_length);
            if (pointer == NULL)
                Error_Handler(file_name, 3, entry_num);
            break;
        case 1:
            pointer = Allocate_First_Block_No_Header(base_seg, entry_length);
            if (pointer == NULL)
                Error_Handler(file_name, 5, entry_num);
            break;
        case 2:
            pointer = Allocate_Next_Block_No_Header(base_seg, entry_length);
            if (pointer == NULL)
                Error_Handler(file_name, 5, entry_num);
            break;
        case 3:
            pointer = base_seg;
            break;
    }

    fread(pointer, entry_length, 1, farload_fptr);

    return(pointer);
}









short Get_Farload_Data_Record_Count(char *file_name, int entry_num)
{
    int allocation_seg, file_index, space_remaining, current_extended_flag;
    unsigned short max_records, rec_size;
    unsigned int num_blocks, current_seg, read_size;
    long foffset, entry_start, entry_end, entry_length;
    char full_file_path[60];
    char *pointer;

    if (entry_num < 0) Error_Handler(file_name, 4, entry_num);

    if (farload_file_flag == 0 || stricmp(file_name, farload_file_name) != 0) {

        if (farload_file_flag != 0) fclose(farload_fptr);

        strcpy(farload_file_name, file_name);
        farload_fptr = fopen(file_name, "rb");

        if (farload_fptr == NULL) {

            if (secondary_drive_path[0] == 0)
                Error_Handler(file_name, 1, entry_num);

            strcpy(full_file_path, secondary_drive_path);
            strcat(full_file_path, farload_file_name);
            farload_fptr = fopen(full_file_path, "rb");

            if (farload_fptr == NULL)
                Error_Handler(file_name, 1, entry_num);
        }

        fread(&lbx_header, sizeof(lbx_header), 1, farload_fptr);

        if (lbx_header.magic_number != 0xFEAD)
            Error_Handler(file_name, 7, entry_num);

        farload_file_flag = 1;
    }

    if (lbx_header.entries <= entry_num)
        Error_Handler(file_name, 8, entry_num);

    entry_start = lbx_header.offsets[entry_num];
    entry_end = lbx_header.offsets[entry_num + 1];
    entry_length = entry_end - entry_start;

    fseek(farload_fptr, entry_start, SEEK_SET);

    fread(&max_records, 2, 1, farload_fptr);

    return(max_records);
}








void Error_Handler(char *file_name, int error_num, int entry_num)
{
    char buffer[120];
    char buffer2[20];

    strcpy(buffer, file_name);
    strcat(buffer, " [entry ");
    itoa(entry_num, buffer2, 10);
    strcat(buffer, buffer2);
    strcat(buffer, "] ");

    switch (error_num) {

        case 1: strcat(buffer, " could not be found."); break;
        case 2: strcat(buffer, " has been corrupted."); break;
        case 3: strcpy(buffer, "Insufficient memory. You need at least 575K free. Try removing all TSR's."); break;
        case 4: strcat(buffer, " has an improper entry number."); break;
        case 5: strcat(buffer, " failed to reload. Allocation too small");
            break;
        case 7: strcat(buffer, " is not an LBX file");
            break;
        case 8: strcat(buffer, " exceeds number of LBX entries");
            break;
        case 9: strcat(buffer, " has an incorrect record size");
            break;
        case 10: strcat(buffer, " exceeds number of defined records");
            break;
        case 16: strcat(buffer, " Vga file animation frames cannot exceed 65536 bytes");
    }
    Exit_With_Message(buffer);

}


void Set_Alternate_Path(char *alternate)
{
    int i, last_char;
    strcpy(secondary_drive_path, alternate);
    for (i = 0; i < 100 && secondary_drive_path[i] != 0; i++);
    if (secondary_drive_path[i - 1] != '\\')
        strcat(secondary_drive_path, "\\");
}
