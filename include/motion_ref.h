#ifndef MOTION_REF_H
#define MOTION_REF_H

#include "common.h"

/* Char_UnpackMotionRef reads the set from the high nibble of v[0]'s low
   byte and the two frame numbers from the low 12 bits of v[2] and v[3]. */
typedef struct {
    s16 v[4];
} MotRef;

#endif
