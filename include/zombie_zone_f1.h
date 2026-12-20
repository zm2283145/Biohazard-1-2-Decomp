#ifndef ZOMBIE_ZONE_F1_H
#define ZOMBIE_ZONE_F1_H

#include "common.h"

/* A rectangle on the room's xz plane (inclusive on all four sides). */
typedef struct {
    s16 x0;
    s16 z0;
    s16 x1;
    s16 z1;
} XzRect;

extern XzRect *D_006E5040[];

#endif
