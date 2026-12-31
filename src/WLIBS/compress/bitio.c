#include <stdio.h>
#include <stdlib.h>
#include "bitio.h"
#include "errhand.h"

/* F:\WLIBS\compress\bitio.c - bit I/O for the compressors (MoO2 1.31): Mark Nelson's BIT_FILE routines ("The Data
   Compression Book", 1991) plus Simtex's BIT_BUFFER versions on memory. Names Simtex's / Nelson's (debug info);
   layout ours. A '.' goes to stdout every 2048 bytes (the book's pacifier). */

#define PACIFIER_COUNT 2047





BIT_BUFFER *OpenOutputBitBuffer(char *name)
{
    BIT_BUFFER *bit_buffer;

    bit_buffer = (BIT_BUFFER *) malloc(sizeof(BIT_BUFFER));
    if (bit_buffer == NULL)

        return(bit_buffer);

    bit_buffer->buffer = name;
    bit_buffer->rack = 0;
    bit_buffer->mask = 0x80;
    bit_buffer->pacifier_counter = 0;
    return(bit_buffer);
}
BIT_BUFFER *OpenInputBitBuffer(char *name)
{
    BIT_BUFFER *bit_buffer;

    bit_buffer = (BIT_BUFFER *) malloc(sizeof(BIT_BUFFER));
    if (bit_buffer == NULL)

        return(bit_buffer);

    bit_buffer->buffer = name;
    bit_buffer->rack = 0;
    bit_buffer->mask = 0x80;
    bit_buffer->pacifier_counter = 0;
    return(bit_buffer);
}

int CloseOutputBitBuffer(BIT_BUFFER *bit_buffer)
{
    int size;

    if (bit_buffer->mask != 0x80) {

        bit_buffer->buffer[bit_buffer->pacifier_counter] = bit_buffer->rack;
        ++bit_buffer->pacifier_counter;
    }
    size = bit_buffer->pacifier_counter;
    free((char *) bit_buffer);
    return(size);
}

void CloseInputBitBuffer(BIT_BUFFER *bit_buffer)
{
    free((char *) bit_buffer);
}


void BufferOutputBit(BIT_BUFFER *bit_buffer, int bit)
{
    if (bit)

        bit_buffer->rack |= bit_buffer->mask;

    bit_buffer->mask >>= 1;

    if (bit_buffer->mask == 0) {

        bit_buffer->buffer[bit_buffer->pacifier_counter] = bit_buffer->rack;
        ++bit_buffer->pacifier_counter;

        if ((bit_buffer->pacifier_counter & PACIFIER_COUNT) == 0)

            putc('.', stdout);


        bit_buffer->rack = 0;
        bit_buffer->mask = 0x80;
    }
}

void BufferOutputBits(BIT_BUFFER *bit_buffer, unsigned long code, int count)
{
    unsigned long mask;

    mask = 1L << (count - 1);
    while (mask != 0) {

        if (mask & code)

            bit_buffer->rack |= bit_buffer->mask;

        bit_buffer->mask >>= 1;
        if (bit_buffer->mask == 0) {

            bit_buffer->buffer[bit_buffer->pacifier_counter] = bit_buffer->rack;
            ++bit_buffer->pacifier_counter;
            if ((bit_buffer->pacifier_counter & PACIFIER_COUNT) == 0)

                putc('.', stdout);

            bit_buffer->rack = 0;
            bit_buffer->mask = 0x80;
        }
        mask >>= 1;
    }
}

int BufferInputBit(BIT_BUFFER *bit_buffer)
{
    int value;

    if (bit_buffer->mask == 0x80) {

        bit_buffer->rack = bit_buffer->buffer[bit_buffer->pacifier_counter];
        ++bit_buffer->pacifier_counter;

        if ((bit_buffer->pacifier_counter & PACIFIER_COUNT) == 0)

            putc('.', stdout);
    }

    value = bit_buffer->rack & bit_buffer->mask;
    bit_buffer->mask >>= 1;
    if (bit_buffer->mask == 0)

        bit_buffer->mask = 0x80;

    return(value ? 1 : 0);
}

unsigned long BufferInputBits(BIT_BUFFER *bit_buffer, int bit_count)
{
    unsigned long mask;
    unsigned long return_value;

    mask = 1L << (bit_count - 1);
    return_value = 0;
    while (mask != 0) {

        if (bit_buffer->mask == 0x80) {

            bit_buffer->rack = bit_buffer->buffer[bit_buffer->pacifier_counter];
            ++bit_buffer->pacifier_counter;

            if ((bit_buffer->pacifier_counter & PACIFIER_COUNT) == 0)

                putc('.', stdout);
        }

        if (bit_buffer->rack & bit_buffer->mask)

            return_value |= mask;

        mask >>= 1;
        bit_buffer->mask >>= 1;
        if (bit_buffer->mask == 0)

            bit_buffer->mask = 0x80;

    }
    return(return_value);
}




BIT_FILE *OpenOutputBitFile(char *name)
{
    BIT_FILE *bit_file;

    bit_file = (BIT_FILE *) calloc(1, sizeof(BIT_FILE));
    if (bit_file == NULL)
        return(bit_file);
    bit_file->file = fopen(name, "wb");
    bit_file->rack = 0;
    bit_file->mask = 0x80;
    bit_file->pacifier_counter = 0;
    return(bit_file);
}

BIT_FILE *OpenInputBitFile(char *name)
{
    BIT_FILE *bit_file;

    bit_file = (BIT_FILE *) calloc(1, sizeof(BIT_FILE));
    if (bit_file == NULL)
        return(bit_file);
    bit_file->file = fopen(name, "rb");
    bit_file->rack = 0;
    bit_file->mask = 0x80;
    bit_file->pacifier_counter = 0;
    return(bit_file);
}

void CloseOutputBitFile(BIT_FILE *bit_file)
{
    if (bit_file->mask != 0x80)
        if (putc(bit_file->rack, bit_file->file) != bit_file->rack)
            fatal_error("Fatal error in CloseBitFile!\n");
    fclose(bit_file->file);
    free((char *) bit_file);
}

void CloseInputBitFile(BIT_FILE *bit_file)
{
    fclose(bit_file->file);
    free((char *) bit_file);
}

void OutputBit(BIT_FILE *bit_file, int bit)
{
    if (bit)

        bit_file->rack |= bit_file->mask;

    bit_file->mask >>= 1;

    if (bit_file->mask == 0) {

        if (putc(bit_file->rack, bit_file->file) != bit_file->rack)

            fatal_error("Fatal error in OutputBit!\n");

        else

        if ((bit_file->pacifier_counter++ & PACIFIER_COUNT) == 0)

            putc('.', stdout);


        bit_file->rack = 0;
        bit_file->mask = 0x80;
    }
}

void OutputBits(BIT_FILE *bit_file, unsigned long code, int count)
{
    unsigned long mask;

    mask = 1L << (count - 1);
    while (mask != 0) {
        if (mask & code)
            bit_file->rack |= bit_file->mask;
        bit_file->mask >>= 1;
        if (bit_file->mask == 0) {
            if (putc(bit_file->rack, bit_file->file) != bit_file->rack)
                fatal_error("Fatal error in OutputBit!\n");
            else if ((bit_file->pacifier_counter++ & PACIFIER_COUNT) == 0)
                putc('.', stdout);
            bit_file->rack = 0;
            bit_file->mask = 0x80;
        }
        mask >>= 1;
    }
}

int InputBit(BIT_FILE *bit_file)
{
    int value;

    if (bit_file->mask == 0x80) {
        bit_file->rack = getc(bit_file->file);
        if (bit_file->rack == EOF)
            fatal_error("Fatal error in InputBit!\n");
        if ((bit_file->pacifier_counter++ & PACIFIER_COUNT) == 0)
            putc('.', stdout);
    }
    value = bit_file->rack & bit_file->mask;
    bit_file->mask >>= 1;
    if (bit_file->mask == 0)
        bit_file->mask = 0x80;
    return(value ? 1 : 0);
}

unsigned long InputBits(BIT_FILE *bit_file, int bit_count)
{
    unsigned long mask;
    unsigned long return_value;

    mask = 1L << (bit_count - 1);
    return_value = 0;
    while (mask != 0) {
        if (bit_file->mask == 0x80) {
            bit_file->rack = getc(bit_file->file);
            if (bit_file->rack == EOF)
                fatal_error("Fatal error in InputBit!\n");
            if ((bit_file->pacifier_counter++ & PACIFIER_COUNT) == 0)
                putc('.', stdout);
        }
        if (bit_file->rack & bit_file->mask)
            return_value |= mask;
        mask >>= 1;
        bit_file->mask >>= 1;
        if (bit_file->mask == 0)
            bit_file->mask = 0x80;
    }
    return(return_value);
}

void FilePrintBinary(FILE *file, unsigned int code, int bits)
{
    unsigned int mask;

    mask = 1 << (bits - 1);
    while (mask != 0) {
        if (code & mask)
            fputc('1', file);
        else
            fputc('0', file);
        mask >>= 1;
    }
}
