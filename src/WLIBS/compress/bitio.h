/* bitio.h - bit-level input / output on files and memory buffers (F:\WLIBS\compress\bitio.h; the name is Simtex's
   from the include lists of bitio.c / arith1e.c, the structs from bitio.c's type records, the rest ours). The file
   half is the BIT_FILE interface of Mark Nelson's "The Data Compression Book"; BIT_BUFFER is Simtex's in-memory
   twin (`buffer` = the bytes, pacifier_counter = the byte position). */
typedef struct bit_buffer {
    char *buffer;
    unsigned char mask;
    int rack;
    int pacifier_counter;
} BIT_BUFFER;

typedef struct bit_file {
    FILE *file;
    unsigned char mask;
    int rack;
    int pacifier_counter;
} BIT_FILE;

BIT_BUFFER *OpenOutputBitBuffer(char *name);
BIT_BUFFER *OpenInputBitBuffer(char *name);
int CloseOutputBitBuffer(BIT_BUFFER *bit_buffer);
void CloseInputBitBuffer(BIT_BUFFER *bit_buffer);
void BufferOutputBit(BIT_BUFFER *bit_buffer, int bit);
void BufferOutputBits(BIT_BUFFER *bit_buffer, unsigned long code, int count);
int BufferInputBit(BIT_BUFFER *bit_buffer);
unsigned long BufferInputBits(BIT_BUFFER *bit_buffer, int bit_count);

BIT_FILE *OpenOutputBitFile(char *name);
BIT_FILE *OpenInputBitFile(char *name);
void CloseOutputBitFile(BIT_FILE *bit_file);
void CloseInputBitFile(BIT_FILE *bit_file);
void OutputBit(BIT_FILE *bit_file, int bit);
void OutputBits(BIT_FILE *bit_file, unsigned long code, int count);
int InputBit(BIT_FILE *bit_file);
unsigned long InputBits(BIT_FILE *bit_file, int bit_count);
void FilePrintBinary(FILE *file, unsigned int code, int bits);
