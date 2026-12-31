#include <stdio.h>
#include "..\wsimtex.h"

/* F:\WLIBS\special\angle.c - integer angles in degrees: atan via a quotient table, sin / cos via a 16.16 sine
   table, rotation (MoO2 1.31). Names Simtex's (debug info); layout ours. Both tables live in the code segment. */





































short Get_Angle(int x, int y)
{   short result;
    result = -1;

    if (x == 0) {
        if (y < 0)
            result = 270;
        else if (y > 0)
            result = 90;
        else
            result = 0;


    } else if (y == 0) {
        if (x < 0)
            result = 180;
        else
            result = 0;

    } else {
        int correction;

        if (x < 0)
            if (y < 0) {
                x = -x;
                y = -y;
                correction = 180;
            } else {
                int old_x = x;
                x = y;
                y = -old_x;
                correction = 90;
            } else

            if (y < 0) {
                int old_x = x;
                x = -y;
                y = old_x;
                correction = 270;
            } else
                correction = 0;





        if (x == y)
            result = 45;
        else {
            static unsigned char __based(__segname("_CODE")) quotient_to_angle[128] = {  0,  0,  1,  1,  2,  2,  3,  3,
                 4,  4,  4,  5,  5,  6,  6,  7,
                 7,  8,  8,  8,  9,  9, 10, 10,
                11, 11, 11, 12, 12, 13, 13, 14,
                14, 14, 15, 15, 16, 16, 16, 17,
                17, 18, 18, 18, 19, 19, 20, 20,
                20, 21, 21, 22, 22, 22, 23, 23,
                24, 24, 24, 25, 25, 25, 26, 26,
                26, 27, 27, 27, 28, 28, 29, 29,
                29, 30, 30, 30, 31, 31, 31, 32,
                32, 32, 32, 33, 33, 33, 34, 34,
                34, 35, 35, 35, 36, 36, 36, 36,
                37, 37, 37, 38, 38, 38, 38, 39,
                39, 39, 39, 40, 40, 40, 40, 41,
                41, 41, 41, 42, 42, 42, 42, 43,
                43, 43, 43, 44, 44, 44, 44, 45 };
            if (x < y) {
                unsigned long quotient = ((unsigned long)x << 7) / y;
                result = 90 - quotient_to_angle[quotient];
            } else {
                unsigned long quotient = ((unsigned long)y << 7) / x;
                result = quotient_to_angle[quotient];
            }
        }
        result += correction;
        if (result == 360)
            result = 0;

    }
    return(result);
}


static unsigned short __based(__segname("_CODE")) angle_to_sin[90] = {
        0,  1144,  2287,  3430,  4572,  5712,  6850,  7987,  9121, 10252,
    11380, 12505, 13626, 14742, 15855, 16962, 18064, 19161, 20252, 21336,
    22415, 23486, 24550, 25607, 26656, 27697, 28729, 29753, 30767, 31772,
    32768, 33754, 34729, 35693, 36647, 37590, 38521, 39441, 40348, 41243,
    42126, 42995, 43852, 44695, 45525, 46341, 47143, 47930, 48703, 49461,
    50203, 50931, 51643, 52339, 53020, 53684, 54332, 54963, 55578, 56175,
    56756, 57319, 57865, 58393, 58903, 59396, 59870, 60326, 60764, 61183,
    61584, 61966, 62328, 62672, 62997, 63303, 63589, 63856, 64104, 64332,
    64540, 64729, 64898, 65048, 65177, 65287, 65376, 65446, 65496, 65526
};











int Sin(short angle, int length)
{
    int result;


    if (length < 0) {
        length = length * -1;
        angle += 180;
    }
    if (angle >= 360) {
        do {
            angle -= 360;
        } while (angle >= 360);
    }
    else if (angle < 0) {
        do {
            angle += 360;
        } while (angle < 0);
    }


    if (angle < 180) {
        if (angle < 90)
            result = ((unsigned long)angle_to_sin[angle] * length + 0x8000) >> 16;
        else if (angle == 90)
            result = length;
        else
            result = ((unsigned long)angle_to_sin[180 - angle] * length + 0x8000) >> 16;

    } else
        if (angle < 270)
            result = -(((unsigned long)angle_to_sin[angle - 180] * length + 0x8000) >> 16);
        else if (angle == 270)
            result = -length;
        else
            result = -(((unsigned long)angle_to_sin[360 - angle] * length + 0x8000) >> 16);


    return(result);
}

int Cos(short angle, int length)
{
    return(Sin(angle + 90, length));
}














void Rotate_Coordinates(short angle, int *x, int *y)
{
    int sin_angle_x, sin_angle_y, cos_angle_x, cos_angle_y;
    int trivial;


    trivial = 0;


    if (angle >= 360) {
        do {
            angle -= 360;
        } while (angle >= 360);
    } else if (angle < 0) {
        do {
            angle += 360;
        } while (angle < 0);
    }

    if (angle < 180) {
        if (angle < 90) {
            if (angle == 0) {
                trivial = 1;
            } else {
                sin_angle_x = (unsigned long)angle_to_sin[angle] * *x;
                sin_angle_y = (unsigned long)angle_to_sin[angle] * *y;
                cos_angle_x = (unsigned long)angle_to_sin[90 - angle] * *x;
                cos_angle_y = (unsigned long)angle_to_sin[90 - angle] * *y;
            }
        } else
        if (angle == 90) {
            int new_x = -*y;
            *y = *x;
            *x = new_x;
            trivial = 1;
        } else {
            sin_angle_x = (unsigned long)angle_to_sin[180 - angle] * *x;
            sin_angle_y = (unsigned long)angle_to_sin[180 - angle] * *y;
            cos_angle_x = -(unsigned long)angle_to_sin[angle - 90] * *x;
            cos_angle_y = -(unsigned long)angle_to_sin[angle - 90] * *y;
        }

    } else
    if (angle < 270) {
        if (angle == 180) {
            *x = *x * -1;
            *y = *y * -1;
            trivial = 1;
        } else {
            sin_angle_x = -(unsigned long)angle_to_sin[angle - 180] * *x;
            sin_angle_y = -(unsigned long)angle_to_sin[angle - 180] * *y;
            cos_angle_x = -(unsigned long)angle_to_sin[270 - angle] * *x;
            cos_angle_y = -(unsigned long)angle_to_sin[270 - angle] * *y;
        }
    } else
    if (angle == 270) {
        int new_x = *y;
        *y = -*x;
        *x = new_x;
        trivial = 1;
    } else {
        sin_angle_x = -(unsigned long)angle_to_sin[360 - angle] * *x;
        sin_angle_y = -(unsigned long)angle_to_sin[360 - angle] * *y;
        cos_angle_x = (unsigned long)angle_to_sin[angle - 270] * *x;
        cos_angle_y = (unsigned long)angle_to_sin[angle - 270] * *y;
    }


    if (trivial == 0) {
        int new_x = cos_angle_x - sin_angle_y;
        int new_y = sin_angle_x + cos_angle_y;
        if (new_x < 0)
            *x = -((-new_x + 0x8000U) >> 16);
        else
            *x = (new_x + 0x8000U) >> 16;

        if (new_y < 0)
            *y = -((-new_y + 0x8000U) >> 16);
        else
            *y = (new_y + 0x8000U) >> 16;

    }
}
