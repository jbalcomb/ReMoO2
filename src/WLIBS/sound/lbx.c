#include "..\lbx.h"
#include <stdio.h>
#include "..\util.h"
#include <stdlib.h>
/* F:\WLIBS\sound\lbx.c - the sound library's LBX archive access: open with the index expanded to (location,
   length) pairs, read whole or partial records, and rewrite / append to / delete a record by copying the archive
   through temp.$$$ (MoO2 1.31). Names Simtex's (debug info); layout ours. */
char indexBuffer[2048];

void LBX_create(char *lbxname)
{
    LBX_Open_File(lbxname);
}


void LBX_init(LBX *lbx, char *filename)
{
    int i = 0;
    long *current = NULL;

    memset(lbx, 0, sizeof(LBX));

    lbx->f = fopen(filename, "r+b");

    if (lbx->f == NULL)
        return;

    fread(lbx, 8, 1, lbx->f);

    if (lbx->magic_number != 0xFEAD) {

        fclose(lbx->f);
        lbx->f = NULL;
        return;
    }

    current = (long *)&lbx->indices[255];

    fread(current, 510, sizeof(long), lbx->f);

    lbx->indices[0].location = *current++;

    for (i = 1; i < lbx->entries + 1; i++, current++) {

        lbx->indices[i].location = *current;
        lbx->indices[i - 1].length = *current - lbx->indices[i - 1].location;
    }

    strcpy(lbx->filename, filename);
}


void LBX_uninit(LBX *lbx)
{
    if (lbx->f != NULL)
        fclose(lbx->f);

    memset(lbx, 0, sizeof(LBX));
}


void LBX_readRecord(LBX *lbx, int num, void *ptr)
{
    char error_msg[40];
    if (lbx == NULL || lbx->f == NULL)
        return;
    if (num + 1 > lbx->entries) {

        sprintf(error_msg, "ERROR: Play_Sound(%d)", num);
        Exit_With_Message(error_msg);
    }

    fseek(lbx->f, lbx->indices[num].location, SEEK_SET);
    fread(ptr, lbx->indices[num].length, 1, lbx->f);
}


void LBX_readPartialRecord(LBX *lbx, int num, void *ptr, int offset, int size)
{
    if (lbx == NULL || lbx->f == NULL || num + 1 > lbx->entries)
        return;

    fseek(lbx->f, lbx->indices[num].location + offset, SEEK_SET);
    fread(ptr, size, 1, lbx->f);
}


long LBX_getRecordLength(LBX *lbx, int num)
{
    return(lbx->indices[num].length);
}


long LBX_getRecordLocation(LBX *lbx, int num)
{
    return(lbx->indices[num].location);
}


void LBX_writeRecord(LBX *lbx, int num, void *ptr, int size)
{
    int recordLength;
    int bytesWritten = 0;
    int blockSize;
    int i;
    FILE *f;


    fseek(lbx->f, 0, SEEK_SET);

    fread(indexBuffer, 2048, 1, lbx->f);

    if ((f = fopen("temp.$$$", "w+b")) == NULL) return;


    fwrite(indexBuffer, 1, 2048, f);

    if (num >= lbx->entries) {

        lbx->entries++;
        (*(short *)indexBuffer)++;
    }

    for (i = 0; i < num; i++) {

        fseek(lbx->f, LBX_getRecordLocation(lbx, i), SEEK_SET);
        lbx->indices[i].location = ftell(f);
        ((long *)indexBuffer)[i + 2] = ftell(f);

        recordLength = LBX_getRecordLength(lbx, i);
        bytesWritten = 0;

        do {

            blockSize = (bytesWritten + 4096 > recordLength) ? (recordLength - bytesWritten) : 4096;

            fread(scratchBuffer, blockSize, 1, lbx->f);
            fwrite(scratchBuffer, blockSize, 1, f);

            bytesWritten += blockSize;

        } while (recordLength > bytesWritten);
    }

    lbx->indices[num].location = ftell(f);
    lbx->indices[num].length = size;

    ((long *)indexBuffer)[num + 2] = ftell(f);
    fwrite(ptr, size, 1, f);

    for (i = num + 1; i < lbx->entries; i++) {

        fseek(lbx->f, LBX_getRecordLocation(lbx, i), SEEK_SET);

        lbx->indices[i].location = ftell(f);
        ((long *)indexBuffer)[i + 2] = ftell(f);

        recordLength = LBX_getRecordLength(lbx, i);
        bytesWritten = 0;

        do {

            blockSize = (bytesWritten + 4096 > recordLength) ? (recordLength - bytesWritten) : 4096;

            fread(scratchBuffer, blockSize, 1, lbx->f);
            fwrite(scratchBuffer, blockSize, 1, f);
            bytesWritten += blockSize;

        } while (recordLength > bytesWritten);
    }

    lbx->indices[i].location = ftell(f);
    lbx->indices[i].length = 0;
    ((long *)indexBuffer)[i + 2] = ftell(f);

    fseek(f, 0, SEEK_SET);
    fwrite(indexBuffer, 2048, 1, f);

    fclose(f);
    fclose(lbx->f);

    unlink(lbx->filename);
    rename("temp.$$$", lbx->filename);

    lbx->f = fopen(lbx->filename, "r+b");

}


void LBX_appendRecord(LBX *lbx, int num, void *ptr, int size)
{
    int recordLength;
    int bytesWritten = 0;
    int blockSize;
    int i;
    FILE *f;


    if (num >= lbx->entries) return;


    fseek(lbx->f, 0, SEEK_SET);

    fread(indexBuffer, 2048, 1, lbx->f);

    if ((f = fopen("temp.$$$", "w+b")) == NULL) return;


    fwrite(indexBuffer, 1, 2048, f);

    for (i = 0; i <= num; i++) {

        fseek(lbx->f, LBX_getRecordLocation(lbx, i), SEEK_SET);

        lbx->indices[i].location = ftell(f);
        ((long *)indexBuffer)[i + 2] = ftell(f);

        recordLength = LBX_getRecordLength(lbx, i);
        bytesWritten = 0;

        do {

            blockSize = (bytesWritten + 4096 > recordLength) ? (recordLength - bytesWritten) : 4096;

            fread(scratchBuffer, blockSize, 1, lbx->f);
            fwrite(scratchBuffer, blockSize, 1, f);

            bytesWritten += blockSize;

        } while (recordLength > bytesWritten);
    }

    lbx->indices[num].length += size;

    fwrite(ptr, size, 1, f);

    for (i = num + 1; i < lbx->entries; i++) {

        fseek(lbx->f, LBX_getRecordLocation(lbx, i), SEEK_SET);

        lbx->indices[i].location = ftell(f);
        ((long *)indexBuffer)[i + 2] = ftell(f);

        recordLength = LBX_getRecordLength(lbx, i);
        bytesWritten = 0;

        do {

            blockSize = (bytesWritten + 4096 > recordLength) ? (recordLength - bytesWritten) : 4096;

            fread(scratchBuffer, blockSize, 1, lbx->f);
            fwrite(scratchBuffer, blockSize, 1, f);
            bytesWritten += blockSize;

        } while (recordLength > bytesWritten);
    }

    lbx->indices[i].location = ftell(f);
    lbx->indices[i].length = ftell(f);
    ((long *)indexBuffer)[i + 2] = ftell(f);

    fseek(f, 0, SEEK_SET);
    fwrite(indexBuffer, 2048, 1, f);

    fclose(f);
    fclose(lbx->f);

    unlink(lbx->filename);
    rename("temp.$$$", lbx->filename);

    lbx->f = fopen(lbx->filename, "r+b");

}


void LBX_deleteRecord(LBX *lbx, int num)
{
    int recordLength;
    int bytesWritten = 0;
    int blockSize;
    int i;
    FILE *f;


    fseek(lbx->f, 0, SEEK_SET);

    fread(indexBuffer, 2048, 1, lbx->f);
    f = fopen("temp.$$$", "wb+");
    fwrite(indexBuffer, 2048, 1, f);

    if (num >= lbx->entries || num < 0)
        return;
    if (lbx->entries - 1 == num) {

        lbx->entries--;
        (*(short *)indexBuffer)--;
    }

    for (i = 0; i < num; i++) {

        fseek(lbx->f, LBX_getRecordLocation(lbx, i), SEEK_SET);
        lbx->indices[i].location = ftell(f);
        ((long *)indexBuffer)[i + 2] = ftell(f);

        recordLength = LBX_getRecordLength(lbx, i);
        bytesWritten = 0;

        do {

            blockSize = (bytesWritten + 4096 > recordLength) ? (recordLength - bytesWritten) : 4096;

            fread(scratchBuffer, blockSize, 1, lbx->f);
            fwrite(scratchBuffer, blockSize, 1, f);

            bytesWritten += blockSize;

        } while (recordLength > bytesWritten);
    }

    lbx->indices[num].location = ftell(f);
    lbx->indices[num].length = 0;
    ((long *)indexBuffer)[num + 2] = ftell(f);

    for (i = num + 1; i < lbx->entries; i++) {

        fseek(lbx->f, LBX_getRecordLocation(lbx, i), SEEK_SET);

        lbx->indices[i].location = ftell(f);
        ((long *)indexBuffer)[i + 2] = ftell(f);

        recordLength = LBX_getRecordLength(lbx, i);
        bytesWritten = 0;

        do {

            blockSize = (bytesWritten + 4096 > recordLength) ? (recordLength - bytesWritten) : 4096;

            fread(scratchBuffer, blockSize, 1, lbx->f);
            fwrite(scratchBuffer, blockSize, 1, f);
            bytesWritten += blockSize;

        } while (recordLength > bytesWritten);
    }

    ((long *)indexBuffer)[i + 2] = ftell(f);

    fseek(f, 0, SEEK_SET);
    fwrite(indexBuffer, 2048, 1, f);

    fclose(f);
    fclose(lbx->f);

    unlink(lbx->filename);
    rename("temp.$$$", lbx->filename);

    lbx->f = fopen(lbx->filename, "r+b");
}
