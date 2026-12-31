#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "errhand.h"
#include "bitio.h"

/* F:\WLIBS\compress\arith1e.c - adaptive order-1 arithmetic coder with escapes (MoO2 1.31): Mark Nelson's
   ARITH1E.C ("The Data Compression Book", 1991) plus Simtex's in-memory Compress_Data / Uncompress_Data with
   BIT_BUFFER twins of the coder, and uninit_model. Names Simtex's / Nelson's (debug info); layout ours. */

typedef struct {
    unsigned short int low_count;
    unsigned short int high_count;
    unsigned short int scale;
} SYMBOL;

#define MAXIMUM_SCALE   16383
#define ESCAPE          256
#define END_OF_STREAM   257
extern long underflow_bits;
int *totals[ 257 ];

void initialize_arithmetic_decoder( BIT_FILE *stream );
void remove_symbol_from_stream( BIT_FILE *stream, SYMBOL *s );
void initialize_arithmetic_encoder( void );
void encode_symbol( BIT_FILE *stream, SYMBOL *s );
void flush_arithmetic_encoder( BIT_FILE *stream );
short int get_current_count( SYMBOL *s );
void initialize_model( void );
void uninit_model( void );
void update_model( int symbol, int context );
int convert_int_to_symbol( int symbol, int context, SYMBOL *s );
void get_symbol_scale( int context, SYMBOL *s );
int convert_symbol_to_int( int count, int context, SYMBOL *s );
void buffer_initialize_arithmetic_decoder( BIT_BUFFER *stream );
void buffer_remove_symbol_from_stream( BIT_BUFFER *stream, SYMBOL *s );
void buffer_encode_symbol( BIT_BUFFER *stream, SYMBOL *s );
void buffer_flush_arithmetic_encoder( BIT_BUFFER *stream );

char *CompressionName = "Adaptive order 1 model with arithmetic coding";
char *Usage           = "in-file out-file\n\n";

static unsigned short int code;
static unsigned short int low;
static unsigned short int high;
long underflow_bits;











































void Compress_Data( char *input, int size, char *output_buffer, int *output_size )
{
    SYMBOL s;
    int c;
    int context;
    int escaped;
    int counter;
    BIT_BUFFER *output;

    if ( size == 0 )
        return;




    output = OpenOutputBitBuffer( output_buffer );

    counter = 0;
    context = 0;
    initialize_model();
    initialize_arithmetic_encoder();

    for ( ; ; ) {
        if ( counter == size )

            c = END_OF_STREAM;

        else {

            c = input[ counter ];
            ++counter;
        }
        escaped = convert_int_to_symbol( c, context, &s );

        buffer_encode_symbol( output, &s );

        if ( escaped ) {

            convert_int_to_symbol( c, ESCAPE, &s );
            buffer_encode_symbol( output, &s );
        }
        if ( c == END_OF_STREAM )
            break;


        update_model( c, context );
        context = c;
    }
    buffer_flush_arithmetic_encoder( output );
    *output_size = CloseOutputBitBuffer( output );
    uninit_model();
}








void Uncompress_Data( char *input_buffer, int input_size, char *output, int *output_size )
{
    SYMBOL s;
    int count;
    int c;
    int context;
    int last_context;
    BIT_BUFFER *input;
    int counter;

    if ( input_size == 0 )
        return;



    input = OpenInputBitBuffer( input_buffer );

    counter = 0;
    context = 0;
    initialize_model();
    buffer_initialize_arithmetic_decoder( input );

    for ( ; ; ) {
        last_context = context;
        do {
            get_symbol_scale( context, &s );
            count = get_current_count( &s );
            c = convert_symbol_to_int( count, context, &s );
            buffer_remove_symbol_from_stream( input, &s );
            context = c;
        } while ( c == ESCAPE );

        if ( c == END_OF_STREAM )
            break;
        output[ counter ] = (char) c;
        ++counter;
        update_model( c, last_context );
        context = c;
    }
    CloseInputBitBuffer( input );
    *output_size = counter;
    uninit_model();
}








void buffer_remove_symbol_from_stream( BIT_BUFFER *stream, SYMBOL *s )
{
    long range;



    range = (long) ( high - low ) + 1;
    high = low + (unsigned short int)
                 (( range * s->high_count ) / s->scale - 1 );
    low = low + (unsigned short int)
                 (( range * s->low_count ) / s->scale );

    for ( ; ; ) {





        if ( ( high & 0x8000 ) == ( low & 0x8000 ) ) {
        }



        else if ((low & 0x4000) == 0x4000  && (high & 0x4000) == 0 ) {
            code ^= 0x4000;
            low   &= 0x3fff;
            high  |= 0x4000;
        } else



            return;
        low <<= 1;
        high <<= 1;
        high |= 1;
        code <<= 1;
        code += BufferInputBit( stream );
    }
}







void buffer_initialize_arithmetic_decoder( BIT_BUFFER *stream )
{
    int i;

    code = 0;
    for ( i = 0 ; i < 16 ; i++ ) {

        code <<= 1;
        code += BufferInputBit( stream );
    }
    low = 0;
    high = 0xffff;
}











void buffer_encode_symbol( BIT_BUFFER *stream, SYMBOL *s )
{
    long range;





    range = (long) ( high-low ) + 1;
    high = low + (unsigned short int)
                 (( range * s->high_count ) / s->scale - 1 );
    low = low + (unsigned short int)
                 (( range * s->low_count ) / s->scale );

    for ( ; ; ) {










        if ( ( high & 0x8000 ) == ( low & 0x8000 ) ) {

            BufferOutputBit( stream, high & 0x8000 );

            while ( underflow_bits > 0 ) {

                BufferOutputBit( stream, ~high & 0x8000 );
                --underflow_bits;
            }

        } else





        if ( ( low & 0x4000 ) && !( high & 0x4000 )) {

            underflow_bits += 1;
            low &= 0x3fff;
            high |= 0x4000;

        } else

            return ;


        low <<= 1;
        high <<= 1;
        high |= 1;
    }
}







void buffer_flush_arithmetic_encoder( BIT_BUFFER *stream )
{
    BufferOutputBit( stream, low & 0x4000 );
    ++underflow_bits;
    while ( underflow_bits-- > 0 ) {

        BufferOutputBit( stream, ~low & 0x4000 );
    }
    BufferOutputBits( stream, 0L, 16 );
}


void CompressFile( FILE *input, BIT_FILE *output, int argc, char *argv[] )
{
    SYMBOL s;
    int c;
    int context;
    int escaped;





    context = 0;
    initialize_model();
    initialize_arithmetic_encoder();
    for ( ; ; ) {
        c = getc( input );
        if ( c == EOF )
            c = END_OF_STREAM;
        escaped = convert_int_to_symbol( c, context, &s );
        encode_symbol( output, &s );
        if ( escaped ) {
            convert_int_to_symbol( c, ESCAPE, &s );
            encode_symbol( output, &s );
        }
        if ( c == END_OF_STREAM )
            break;
        update_model( c, context );
        context = c;
    }
    flush_arithmetic_encoder( output );
    putc( '\n', stdout );
    while ( argc-- > 0 )
        printf( "Unused argument: %s\n", *argv++ );
}








void ExpandFile( BIT_FILE *input, FILE *output, int argc, char *argv[] )
{
    SYMBOL s;
    int count;
    int c;
    int context;
    int last_context;





    context = 0;
    initialize_model();
    initialize_arithmetic_decoder( input );
    for ( ; ; ) {
        last_context = context;
        do {
            get_symbol_scale( context, &s );
            count = get_current_count( &s );
            c = convert_symbol_to_int( count, context, &s );
            remove_symbol_from_stream( input, &s );
            context = c;
        } while ( c == ESCAPE );
        if ( c == END_OF_STREAM )
            break;
        putc( (char) c, output );
        update_model( c, last_context );
        context = c;
    }
    putc( '\n', stdout );
    while ( argc-- > 0 )
        printf( "Unused argument: %s\n", *argv++ );
}











void initialize_model()
{
    int context;
    int i;

    for ( context = 0 ; context < END_OF_STREAM ; context++ ) {
        totals[ context ] = (int *) calloc( END_OF_STREAM + 2, sizeof( int ) );
        if ( totals[ context ] == NULL )
            fatal_error( "Failure allocating context %d", context );
        update_model( ESCAPE, context );
    }
    for ( i = 0 ; i <= ( END_OF_STREAM + 1 ) ; i++ )
        totals[ ESCAPE ][ i ] = i;
}
void uninit_model()
{
    int context;
    int i;

    for ( context = 0 ; context < END_OF_STREAM ; context++ ) {

        free( totals[ context ] );
    }
}













void update_model( int symbol, int context )
{
    int i;



    for ( i = symbol + 1 ; i <= ( END_OF_STREAM + 1 ) ; i++ )
        totals[ context ][ i ]++;
    if ( totals[ context ][ END_OF_STREAM + 1 ] < MAXIMUM_SCALE )
        return;
    for ( i = 1 ; i <= ( END_OF_STREAM + 1 ) ; i++ )
        totals[ context ][ i ] /= 2;
    totals[ context ][ END_OF_STREAM ] = totals[ context ][ ESCAPE ] + 1;
    totals[ context ][ END_OF_STREAM + 1 ] = totals[ context ][ END_OF_STREAM ] + 1;

}










int convert_int_to_symbol( int c, int context, SYMBOL *s )
{



    s->scale = totals[ context ][ END_OF_STREAM + 1 ];
    s->low_count = totals[ context ][ c ];
    s->high_count = totals[ context ][ c + 1 ];
    if ( s->low_count < s->high_count )
        return( 0 );
    s->low_count = totals[ context ][ ESCAPE ];
    s->high_count = totals[ context ][ END_OF_STREAM ];
    return( 1 );
}







void get_symbol_scale( int context, SYMBOL *s )
{


    s->scale = totals[ context ][ END_OF_STREAM + 1 ];
}







int convert_symbol_to_int( int count, int context, SYMBOL *s )
{
    int c;




    for ( c = 0 ; count >= totals[ context ][ c + 1 ] ; c++ )
        ;
    s->high_count = totals[ context ][ c + 1 ];
    s->low_count = totals[ context ][ c ];
    return( c );
}














void initialize_arithmetic_encoder()
{
    low = 0;
    high = 0xffff;
    underflow_bits = 0;
}






void flush_arithmetic_encoder( BIT_FILE *stream )
{

    OutputBit( stream, low & 0x4000 );
    underflow_bits++;
    while ( underflow_bits-- > 0 )
        OutputBit( stream, ~low & 0x4000 );
    OutputBits( stream, 0L, 16 );
}











void encode_symbol( BIT_FILE *stream, SYMBOL *s )
{
    long range;






    range = (long) ( high-low ) + 1;
    high = low + (unsigned short int)
                 (( range * s->high_count ) / s->scale - 1 );
    low = low + (unsigned short int)
                 (( range * s->low_count ) / s->scale );

    for ( ; ; ) {







        if ( ( high & 0x8000 ) == ( low & 0x8000 ) ) {
            OutputBit( stream, high & 0x8000 );
            while ( underflow_bits > 0 ) {
                OutputBit( stream, ~high & 0x8000 );
                --underflow_bits;
            }
        }




        else if ( ( low & 0x4000 ) && !( high & 0x4000 )) {
            underflow_bits += 1;
            low &= 0x3fff;
            high |= 0x4000;
        } else
            return ;
        low <<= 1;
        high <<= 1;
        high |= 1;
    }
}









short int get_current_count( SYMBOL *s )
{
    long range;
    short int count;


    range = (long) ( high - low ) + 1;
    count = (short int)
            ((((long) ( code - low ) + 1 ) * s->scale-1 ) / range );
    return( count );
}







void initialize_arithmetic_decoder( BIT_FILE *stream )
{
    int i;


    code = 0;
    for ( i = 0 ; i < 16 ; i++ ) {
        code <<= 1;
        code += InputBit( stream );
    }
    low = 0;
    high = 0xffff;
}







void remove_symbol_from_stream( BIT_FILE *stream, SYMBOL *s )
{
    long range;






    range = (long)( high - low ) + 1;
    high = low + (unsigned short int)
                 (( range * s->high_count ) / s->scale - 1 );
    low = low + (unsigned short int)
                 (( range * s->low_count ) / s->scale );

    for ( ; ; ) {





        if ( ( high & 0x8000 ) == ( low & 0x8000 ) ) {
        }



        else if ((low & 0x4000) == 0x4000  && (high & 0x4000) == 0 ) {
            code ^= 0x4000;
            low   &= 0x3fff;
            high  |= 0x4000;
        } else



            return;
        low <<= 1;
        high <<= 1;
        high |= 1;
        code <<= 1;
        code += InputBit( stream );
    }
}
