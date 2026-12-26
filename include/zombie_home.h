#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > zombie_home.h */
#ifndef ZOMBIE_HOME_H
#define ZOMBIE_HOME_H

#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 radius;
} ZombieHomeCircle;

extern ZombieHomeCircle D_006E5380[];

#endif

#else
#ifndef ZOMBIE_HOME_H
#define ZOMBIE_HOME_H

#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 radius;
} ZombieHomeCircle;

extern ZombieHomeCircle D_006E5380[];

#endif

#endif
