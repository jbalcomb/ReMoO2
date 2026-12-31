#include <stdio.h>
#include <dos.h>
#include <time.h>
#include "..\wsimtex.h"

/* F:\WLIBS\dos\dos.c - directory / file helpers (MoO2 1.31). Names Simtex's (debug info); layout ours. */

struct tm tmbuf;
struct find_t fileinfo;

extern char secondary_drive_path[];




SDWORD DIR(UBYTE *match_string, UBYTE *found_file)
{
    UDWORD rc;

    if (match_string[0] != 0)
        rc = _dos_findfirst(match_string, _A_NORMAL, &fileinfo);
    else
        rc = _dos_findnext(&fileinfo);

    if (rc == 0) {

        strcpy(found_file, fileinfo.name);
        return(1);
    }

    found_file[0] = 0;

    return(0);
}





SDWORD DIR_DIR(UBYTE *match_string, UBYTE *found_file)
{
    UDWORD rc;
    UDWORD attr;

    found_file[0] = 0;

    if (match_string[0] != 0) {

        rc = _dos_findfirst(match_string, _A_SUBDIR, &fileinfo);
        rc = 0;

        _dos_getfileattr(fileinfo.name, &attr);

        if (attr == _A_SUBDIR)
            rc = 1;

    } else {

        rc = _dos_findnext(&fileinfo);
        rc = 0;
        _dos_getfileattr(fileinfo.name, &attr);
        if (attr == _A_SUBDIR)
            rc = 1;
    }

    if (rc == 0) {

        strcpy(found_file, fileinfo.name);
        return(1);
    }

    return(0);
}







SDWORD LOF(UBYTE *file_name)
{
    UDWORD rc;

    rc = _dos_findfirst(file_name, _A_NORMAL, &fileinfo);

    if (rc == 0)
        return(fileinfo.size);

    return(0);
}






struct tm *Time_Stamp(UBYTE *file_name)
{
    UDWORD rc;
    long time;

    rc = _dos_findfirst(file_name, _A_NORMAL, &fileinfo);

    if (rc == 0) {


        tmbuf.tm_year = ((fileinfo.wr_date & 0xFE00) >> 9) + 1980;
        tmbuf.tm_mon = ((fileinfo.wr_date & 0x01E0) >> 5) - 1;
        tmbuf.tm_mday = (fileinfo.wr_date & 0x001F);

        tmbuf.tm_hour = (fileinfo.wr_time & 0xF800) >> 11;
        tmbuf.tm_min = (fileinfo.wr_time & 0x07E0) >> 5;
        tmbuf.tm_sec = (fileinfo.wr_time & 0x001F) * 2;

        tmbuf.tm_wday = 0;
        tmbuf.tm_yday = 0;
        tmbuf.tm_isdst = 0;

        return(&tmbuf);
    }
    return(NULL);
}






SDWORD Disk_Free()
{
    struct _diskfree_t disk_info;
    UDWORD size;

    if (_dos_getdiskfree(0, &disk_info) != 0)
        return(0);

    size = disk_info.avail_clusters * disk_info.sectors_per_cluster * disk_info.bytes_per_sector;


    return(size);
}







void Delete_File(UBYTE *filename)
{
    remove(filename);
}






void Current_Dir(UBYTE *filename)
{
    getcwd(filename, 80);
}



SDWORD File_Exists(UBYTE *filename)
{
    struct find_t ffblk;

    return(_dos_findfirst(filename, _A_NORMAL, &ffblk) == 0);
}


SDWORD Get_Open_File_Count(void)
{
    FILE *fptr;
    char full_file_path[60];
    int file_count;

    fptr = fopen("fonts.lbx", "r");
    if (fptr == NULL) {

        if (secondary_drive_path[0] == 0) {

            return(0);
        }


        strcpy(full_file_path, secondary_drive_path);
        strcat(full_file_path, "fonts.lbx");
        fptr = fopen(full_file_path, "r");
    }

    if (fptr == NULL) {

        return(0);
    }

    file_count = fptr->_handle - 5;
    fclose(fptr);
    return(file_count);
}
