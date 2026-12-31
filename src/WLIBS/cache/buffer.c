#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
#include "..\wsimtex.h"
#include <time.h>

/* F:\WLIBS\cache\buffer.c - the picture cache: one big block (Allocate_Buffer_Space) filled with LBX entries on
   demand (Buffer_Reload); when it is full the least recently loaded entry is dropped and the entries above it are
   moved down (Farload_Buffer_Library). 50 LBX files x 410 entries. Names Simtex's (debug info); layout ours. */

struct s_picture {
    char loaded_flag;
    short seg_number;
    unsigned int load_count;
    char *seg_address;
};

struct s_file_buffer {
    char lbx_name[16];
    struct s_picture picture[410];
    int picture_count;
};

struct struct_lbx_header {
    short entries;
    unsigned short magic_number;
    short file_type;
    short dummy;
    long offsets[510];
};
extern struct struct_lbx_header lbx_header;
extern FILE *farload_fptr;
extern char secondary_drive_path[50];
extern int farload_file_flag;
extern char farload_file_name[15];

char *buffer_space_ptr;
int buffer_space_size;
unsigned int global_load_count = 0;
int buffer_space_seg;
struct s_file_buffer *file_buffer;
short file_buffer_count;

void Get_Next_Buffer_Address(int file_buffer_number, int picture_buffer_number, int *next_file_buffer, int *next_picture_buffer, char *block);
void Get_Lowest_Priority(int *file_buffer_number, int *picture_buffer_number);
char *Farload_Buffer_Library(char *file_name, int entry_num, char *base_seg, int allocation_type);





































unsigned int Flush_Buffer_Space(char *base_seg)
{
    int i, j;
    for (i = 0; i < 50; i++) {

        for (j = 0; j < 410; j++) {

            file_buffer[i].picture[j].load_count = 0;
        }
    }
    global_load_count = 0;
    return(1);
}
unsigned int Get_Remaining_Buffer_Space(char *base_seg)
{
    long *header;
    long *block_header;

    block_header = (long *)(base_seg - 12);
    return(block_header[1] - block_header[0]);
}
void Free_Buffer_Space(void)
{
    if (buffer_space_ptr != NULL) {

        free(buffer_space_ptr);
        free(file_buffer);
        buffer_space_ptr = NULL;
    }
}
char *Allocate_Buffer_Space(int size)
{
    char *name;
    long *header;
    int lsize;
    int i, j;


    if (size - 226488 <= 0) {

        Exit_With_Message("Not Enough Space For Buffer Space");

    } else {

        size -= 226500;
        lsize = size;
    }

    if (lsize & 3) lsize = ((lsize >> 2) << 2) + 4;


    name = Allocate_Far_Space(lsize + 12);


    if (name == NULL) Allocation_Error(size);

    header = (long *)name;

    header[0] = 0;
    header[1] = size;
    header[2] = 0;

    file_buffer = (struct s_file_buffer *) Allocate_Far_Space(sizeof(struct s_file_buffer) * 50);

    if (file_buffer == NULL) Allocation_Error(sizeof(struct s_file_buffer) * 50);

    file_buffer_count = 0;

    for (i = 0; i < 50; i++) {

        for (j = 0; j < 410; j++) {

            file_buffer[i].picture[j].loaded_flag = 0;
            file_buffer[i].picture[j].load_count = 0;
            file_buffer[i].picture[j].seg_number = 0;
        }
        file_buffer[i].picture_count = 0;
    }


    buffer_space_ptr = name;
    buffer_space_seg = (int)(name + 12);
    buffer_space_size = size;




    return(name + 12);
}

void Clear_Buffer_Reload()
{
    int i, j;

    for (i = 0; i < 50; i++) {

        for (j = 0; j < 410; j++) {

            file_buffer[i].picture[j].loaded_flag = 0;
            file_buffer[i].picture[j].load_count = 0;
            file_buffer[i].picture[j].seg_number = 0;
        }
        file_buffer[i].picture_count = 0;
        strcpy(file_buffer[i].lbx_name, "");
    }
    global_load_count = 0;

}

char *Buffer_Reload(char *file_name, int entry_num, char *base_seg)
{
    int i;
    char file_found;
    char file_number;
    long *check_buffer;


    check_buffer = (long *)(base_seg - 12);

    if (base_seg != (char *)buffer_space_seg) {

        Exit_With_Message("ERROR: Cache Corrupted!");
    }

    if (check_buffer[1] != buffer_space_size) {

        Exit_With_Message("ERROR: Cache Corrupted!");
    }



    file_found = 0;

    for (i = 0; i < file_buffer_count; i++) {

        if (stricmp(file_name, file_buffer[i].lbx_name) == 0) {

            file_found = 1;
            file_number = i;
            break;
        }
    }
    if (file_found == 1) {

        for (i = 0; i < file_buffer[file_number].picture_count; i++) {

            if (file_buffer[file_number].picture[i].seg_number == entry_num) {

                if (file_buffer[file_number].picture[i].loaded_flag == 1) {

                    ++global_load_count;
                    file_buffer[file_number].picture[i].load_count = global_load_count;
                    return(file_buffer[file_number].picture[i].seg_address);

                } else {

                    ++global_load_count;
                    file_buffer[file_number].picture[i].load_count = global_load_count;
                    file_buffer[file_number].picture[i].seg_address = Farload_Buffer_Library(file_name, entry_num, base_seg, 2);
                    file_buffer[file_number].picture[i].loaded_flag = 1;
                    return(file_buffer[file_number].picture[i].seg_address);
                }
            }
        }

        if ((file_buffer[file_number].picture_count + 1) >= 410) {

            Exit_With_Message("max buffer segs went over..");
        }
        ++global_load_count;
        file_buffer[file_number].picture[file_buffer[file_number].picture_count].seg_number = entry_num;
        file_buffer[file_number].picture[file_buffer[file_number].picture_count].load_count = global_load_count;
        file_buffer[file_number].picture[file_buffer[file_number].picture_count].seg_address = Farload_Buffer_Library(file_name, entry_num, base_seg, 2);
        file_buffer[file_number].picture[file_buffer[file_number].picture_count].loaded_flag = 1;
        file_buffer[file_number].picture_count++;
        return(file_buffer[file_number].picture[file_buffer[file_number].picture_count - 1].seg_address);

    } else {
        if ((file_buffer_count + 1) >= 50) {

            Exit_With_Message("max file buffer count went over..");
        }
        ++global_load_count;
        strcpy(file_buffer[file_buffer_count].lbx_name, file_name);
        file_buffer[file_buffer_count].picture_count = 0;
        file_buffer[file_buffer_count].picture[file_buffer[file_buffer_count].picture_count].seg_number = entry_num;
        file_buffer[file_buffer_count].picture[file_buffer[file_buffer_count].picture_count].load_count = global_load_count;
        file_buffer[file_buffer_count].picture[file_buffer[file_buffer_count].picture_count].seg_address = Farload_Buffer_Library(file_name, entry_num, base_seg, 2);
        file_buffer[file_buffer_count].picture[file_buffer[file_buffer_count].picture_count].loaded_flag = 1;
        file_buffer[file_buffer_count].picture_count++;
        ++file_buffer_count;
        return(file_buffer[file_buffer_count - 1].picture[file_buffer[file_buffer_count - 1].picture_count - 1].seg_address); }
}

char *Farload_Buffer_Library(char *file_name, int entry_num, char *base_seg, int allocation_type)
{
    long entry_start, entry_end, entry_length;
    char full_file_path[60];
    char *pointer;
    int deleted_count;
    int delete_file_buffer, delete_picture_buffer;
    int next_file_buffer, next_picture_buffer;
    int deleted_block_size, moved_block_size;
    int i, j;
    char *last_address;
    long *block_header;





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


    pointer = NULL;
    deleted_count = 0;

    block_header = (long *)(base_seg - 12);

    pointer = Allocate_Next_Block_No_Header(base_seg, entry_length);
    while (pointer == NULL && block_header[0] > 0) {

        pointer = Allocate_Next_Block_No_Header(base_seg, entry_length);
        if (pointer == NULL) {

            ++deleted_count;
            Get_Lowest_Priority(&delete_file_buffer, &delete_picture_buffer);
            Get_Next_Buffer_Address(delete_file_buffer, delete_picture_buffer, &next_file_buffer, &next_picture_buffer, base_seg);

            block_header = (long *)(base_seg - 12);

            last_address = base_seg;
            last_address += block_header[0];

            if (next_file_buffer == 1000)

                deleted_block_size = last_address - file_buffer[delete_file_buffer].picture[delete_picture_buffer].seg_address;

            else

                deleted_block_size = file_buffer[next_file_buffer].picture[next_picture_buffer].seg_address - file_buffer[delete_file_buffer].picture[delete_picture_buffer].seg_address;



            if (next_file_buffer == 1000)

                moved_block_size = 0;

            else

                moved_block_size = last_address - file_buffer[next_file_buffer].picture[next_picture_buffer].seg_address;





            if (next_file_buffer == 1000) {
            }























            if (next_file_buffer != 1000) {


                Copy_Structure(file_buffer[delete_file_buffer].picture[delete_picture_buffer].seg_address, file_buffer[next_file_buffer].picture[next_picture_buffer].seg_address, moved_block_size);
                for (i = 0; i < file_buffer_count; i++) {

                    for (j = 0; j < file_buffer[i].picture_count; j++) {

                        if (file_buffer[i].picture[j].loaded_flag == 1 && file_buffer[delete_file_buffer].picture[delete_picture_buffer].seg_address < file_buffer[i].picture[j].seg_address) {

                            file_buffer[i].picture[j].seg_address -= deleted_block_size;
                        }
                    }
                }
            }


            file_buffer[delete_file_buffer].picture[delete_picture_buffer].loaded_flag = 0;
            block_header[0] -= deleted_block_size;
        }


    }


    if (pointer == NULL)

        Error_Handler(file_name, 5, entry_num);



    fread(pointer, entry_length, 1, farload_fptr);


    return(pointer);
}

void Get_Next_Buffer_Address(int file_buffer_number, int picture_buffer_number, int *next_file_buffer, int *next_picture_buffer, char *block)
{
    int i, j;
    char *next_address;
    long *block_header;


    block_header = (long *)(block - 12);

    next_address = block;
    next_address += block_header[0];
    *next_file_buffer = 1000;

    for (i = 0; i < file_buffer_count; i++) {

        for (j = 0; j < file_buffer[i].picture_count; j++) {

            if (file_buffer[i].picture[j].loaded_flag == 1 && (long)file_buffer[file_buffer_number].picture[picture_buffer_number].seg_address < (long)file_buffer[i].picture[j].seg_address && (long)file_buffer[i].picture[j].seg_address < (long)next_address) {

                next_address = file_buffer[i].picture[j].seg_address;
                *next_file_buffer = i;
                *next_picture_buffer = j;
            }
        }
    }
}

void Get_Lowest_Priority(int *file_buffer_number, int *picture_buffer_number)
{
    int i, j;
    unsigned int lowest_priority;
    char *lowest_seg;


    lowest_priority = 0xFFFFFFFF;
    lowest_seg = 0;


    for (i = 0; i < file_buffer_count; i++) {

        for (j = 0; j < file_buffer[i].picture_count; j++) {

            if (lowest_priority >= file_buffer[i].picture[j].load_count && file_buffer[i].picture[j].loaded_flag == 1) {

                lowest_seg = file_buffer[i].picture[j].seg_address;
                *file_buffer_number = i;
                *picture_buffer_number = j;
                lowest_priority = file_buffer[i].picture[j].load_count;
            }
        }
    }
}


void Check_For_Valid_Segs(void)
{
    int j; char fucked_up;
    fucked_up = 0;

    for (j = 0; j < file_buffer[1].picture_count; j++) {

        if (file_buffer[1].picture[j].loaded_flag == 1) {

            if (file_buffer[1].picture[j].seg_address[0] != 34) {

                fucked_up = 1;
            }
        }
    }
}
