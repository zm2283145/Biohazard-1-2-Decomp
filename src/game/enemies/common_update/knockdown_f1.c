/* FILE 1 ONLY | game > enemies > common update > knockdown_f1.c */
/* Hits add to the knockdown counter until it reaches 1000. */
#include "common.h"

/* Knockdown increase by difficulty and unkC28. */
s16 D_006F6EE0[4][8] = {
    { 142, 160, 184, 218, 270, 355, 526, 1023 },
    { 127, 142, 160, 184, 218, 270, 355, 526 },
    { 78, 87, 99, 116, 142, 184, 270, 355 },
    { 24, 24, 82, 92, 99, 116, 142, 218 },
};
