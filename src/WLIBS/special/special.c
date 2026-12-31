#include <stdio.h>
#include "..\wsimtex.h"

/* F:\WLIBS\special\special.c - line interpolation, distances, Bresenham-style paths, integer square root
   (MoO2 1.31). Names Simtex's (debug info); layout ours. */


void Interpolate_Line(short *x, short *y, short end_x, short end_y, short step_size)
{
    short delta_x, delta_y, angle;

    if (step_size <= 0 || (*x == end_x && *y == end_y)) return;

    delta_x = end_x - *x;
    delta_y = end_y - *y;

    if (abs(delta_x) > 255 || abs(delta_y) > 255)
        angle = Get_Angle(delta_x / 2, delta_y / 2);
    else
        angle = Get_Angle(delta_x, delta_y);


    if (*x < end_x) {

        *x += Cos(angle, step_size);
        if (*x > end_x) *x = end_x;

    } else {

        *x += Cos(angle, step_size);
        if (*x < end_x) *x = end_x;
    }

    if (*y < end_y) {

        *y += Sin(angle, step_size);
        if (*y > end_y) *y = end_y;

    } else {

        *y += Sin(angle, step_size);
        if (*y < end_y) *y = end_y;
    }

}







void Absolute_Interpolate_Line(short *x, short *y, short source_x, short source_y, short end_x, short end_y, short step_size)
{
    short delta_x, delta_y, angle;



    if (step_size <= 0 || (*x == end_x && *y == end_y)) return;

    delta_x = end_x - source_x;
    if (delta_x < 0) delta_x = -delta_x;

    delta_y = end_y - source_y;
    if (delta_y < 0) delta_y = -delta_y;


    if (delta_x > delta_y) {

        if (end_x > source_x) {

            *x += step_size;
            if (*x > end_x) *x = end_x;

        } else {

            *x -= step_size;
            if (*x < end_x) *x = end_x;
        }
        *y = (short)(((*x - source_x) * (end_y - source_y)) / (end_x - source_x)) + source_y;

    } else {

        if (end_y > source_y) {

            *y += step_size;
            if (*y > end_y) *y = end_y;

        } else {

            *y -= step_size;
            if (*y < end_y) *y = end_y;
        }
        *x = (short)(((*y - source_y) * (end_x - source_x)) / (end_y - source_y)) + source_x;
    }

}








short Range(short x1, short y1, short x2, short y2)
{
    short delta_x, delta_y, range;

    delta_x = x2 - x1;
    delta_y = y2 - y1;

    if (delta_x < 0) delta_x = -delta_x;
    if (delta_y < 0) delta_y = -delta_y;

    if (delta_x > delta_y) range = delta_x + delta_y / 2;
    else range = delta_y + delta_x / 2;

    return(range);
}






short Delta_XY_With_Wrap(short x1, short y1, short x2, short y2, short wrap_x)
{
    short delta_x1, delta_x2, delta_y, range;

    delta_x1 = x2 - x1;
    delta_y = y2 - y1;

    if (delta_x1 < 0) delta_x1 = -delta_x1;
    if (delta_y < 0) delta_y = -delta_y;

    if (x2 < x1)
        delta_x2 = x2 + wrap_x - x1;
    else
        delta_x2 = x2 - wrap_x - x1;
    if (delta_x2 < 0) delta_x2 = -delta_x2;

    if (delta_x1 > delta_x2) delta_x1 = delta_x2;
    if (delta_x1 > delta_y) return(delta_x1);

    return(delta_y);
}








short Path(short x1, short y1, short x2, short y2, char *path_string_x, char *path_string_y)
{
    int length, delta_x, delta_y, sptr, sign_x, sign_y, cur_x, cur_y;
    unsigned long remainder, delta_add;

    delta_x = x2 - x1;
    delta_y = y2 - y1;

    if (delta_x < 0) {

        delta_x = -delta_x;
        sign_x = -1;
    }
    else sign_x = 1;

    if (delta_y < 0) {

        delta_y = -delta_y;
        sign_y = -1;
    }
    else sign_y = 1;

    sptr = 0;

    cur_x = x1;
    cur_y = y1;

    if (delta_x < delta_y) {

        remainder = 0x8000;

        delta_add = ((unsigned long)delta_x << 16) / delta_y;
        if (sign_x == 1) {

            while (sptr < delta_y) {

                cur_y += sign_y;

                remainder += delta_add;
                if (remainder >= 0x10000) {

                    ++cur_x;
                    remainder &= 0xFFFF;
                }

                path_string_x[sptr] = cur_x;
                path_string_y[sptr] = cur_y;
                ++sptr;
            }

        } else {

            while (sptr < delta_y) {

                cur_y += sign_y;

                remainder += delta_add;
                if (remainder >= 0x10000) {

                    --cur_x;
                    remainder &= 0xFFFF;
                }
                path_string_x[sptr] = cur_x;
                path_string_y[sptr] = cur_y;
                ++sptr;
            }
        }

    } else

    if (delta_y < delta_x) {

        remainder = 0x8000;
        delta_add = ((unsigned long)delta_y << 16) / delta_x;

        if (sign_y == 1) {

            while (sptr < delta_x) {

                cur_x += sign_x;

                remainder += delta_add;
                if (remainder >= 0x10000) {

                    ++cur_y;
                    remainder &= 0xFFFF;
                }

                path_string_x[sptr] = cur_x;
                path_string_y[sptr] = cur_y;
                ++sptr;
            }

        } else {

            while (sptr < delta_x) {

                cur_x += sign_x;

                remainder += delta_add;
                if (remainder >= 0x10000) {

                    --cur_y;
                    remainder &= 0xFFFF;
                }

                path_string_x[sptr] = cur_x;
                path_string_y[sptr] = cur_y;
                ++sptr;
            }
        }

    } else {

        while (sptr < delta_y) {

            cur_y += sign_y;
            cur_x += sign_x;

            path_string_x[sptr] = cur_x;
            path_string_y[sptr] = cur_y;
            ++sptr;
        }
    }

    return(sptr);
}

























short Path_Wrap(short x1, short y1, short x2, short y2, signed char *path_string_x, signed char *path_string_y, short MAP_X)
{
    int length, delta_x, delta_y, sptr, sign_x, sign_y, cur_x, cur_y;
    unsigned long remainder, delta_add;
    int i, base_delta_x;


    if (abs((MAP_X - x2) + x1) < abs(x2 - x1)) x2 -= MAP_X;
    if (abs((MAP_X - x1) + x2) < abs(x2 - x1)) x2 += MAP_X;

    delta_x = x2 - x1;
    delta_y = y2 - y1;

    if (delta_x < 0) {

        delta_x = -delta_x;
        sign_x = -1;
    }
    else sign_x = 1;

    if (delta_y < 0) {

        delta_y = -delta_y;
        sign_y = -1;
    }
    else sign_y = 1;

    sptr = 0;

    cur_x = x1;
    cur_y = y1;

    if (delta_x < delta_y) {

        remainder = 0x8000;

        delta_add = ((unsigned long)delta_y << 16) / delta_x;

        if (sign_x == 1) {

            while (sptr < delta_y) {

                cur_y += sign_y;

                remainder += delta_add;
                if (remainder >= 0x10000) {

                    ++cur_x;
                    remainder &= 0xFFFF;
                }

                path_string_x[sptr] = cur_x;
                path_string_y[sptr] = cur_y;
                ++sptr;
            }

        } else {

            while (sptr < delta_y) {

                cur_y += sign_y;

                remainder += delta_add;
                if (remainder >= 0x10000) {

                    --cur_x;
                    remainder &= 0xFFFF;
                }

                path_string_x[sptr] = cur_x;
                path_string_y[sptr] = cur_y;
                ++sptr;
            }
        }

    } else

    if (delta_y < delta_x) {

        remainder = 0x8000;
        delta_add = ((unsigned long)delta_y << 16) / delta_x;

        if (sign_y == 1) {

            while (sptr < delta_x) {

                cur_x += sign_x;

                remainder += delta_add;
                if (remainder >= 0x10000) {

                    ++cur_y;
                    remainder &= 0xFFFF;
                }

                path_string_x[sptr] = cur_x;
                path_string_y[sptr] = cur_y;
                ++sptr;
            }

        } else {

            while (sptr < delta_x) {

                cur_x += sign_x;

                remainder += delta_add;
                if (remainder >= 0x10000) {

                    --cur_y;
                    remainder &= 0xFFFF;
                }

                path_string_x[sptr] = cur_x;
                path_string_y[sptr] = cur_y;
                ++sptr;
            }
        }

    } else {

        while (sptr < delta_y) {

            cur_y += sign_y;
            cur_x += sign_x;

            path_string_x[sptr] = cur_x;
            path_string_y[sptr] = cur_y;
            ++sptr;
        }
    }



    for (i = 0; i < sptr; i++);
        if (path_string_x[i] < 0) path_string_x[i] += path_string_x[i] + MAP_X;

    for (i = 0; i < sptr; i++)
        if (path_string_x[i] >= MAP_X) path_string_x[i] = path_string_x[i] - MAP_X;

    return(sptr);
}


SDWORD isqrt(UDWORD n)
{
    SDWORD lo, hi;


    if (n >= 0xFFFE0001)
        return(0xFFFF);

    if (n <= 0xFFFF) {

        lo = 0;
        hi = 0x100;

    } else {

        lo = 0x100;
        hi = 0xFFFF;
    }


    do {
        volatile SDWORD mid = (lo + hi) / 2;

        if (mid * mid <= n)
            lo = mid;
        else
            hi = mid;

    } while (lo + 1 < hi);

    return(lo);
}
