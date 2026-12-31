/* random.c - the engine's random numbers (Master of Orion II 1.31 engine, F:\WLIBS\special\random.c).
   Reconstructed from ORION2.EXE: names, types, locals and line numbers are Simtex's (debug info); the
   comments and the text between the numbered lines are ours. */

#include <time.h>
#include "..\wsimtex.h"

static unsigned long random_seed;













































SDWORD Random(SDWORD n)
{
    SDWORD result; volatile unsigned long quotient; volatile unsigned long limit;
    quotient = 0xFFFFFFFF / n;
    limit = quotient * n;
    if (n == 0) {
        return 1;
    }
    do {
        random_seed = random_seed * 1103515245 + 12345;
    } while (limit <= random_seed);
    result = random_seed / quotient;



    return result + 1;
}

void Set_Random_Seed(UDWORD n)
{
    random_seed = n;
}

UDWORD Get_Random_Seed(void)
{
    return random_seed;
}

void Randomize(void)
{
    time_t timer_value;
    timer_value = time(NULL);
    Set_Random_Seed(timer_value);
}
