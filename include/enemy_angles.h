#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > enemy_angles.h */
#ifndef ENEMY_ANGLES_H
#define ENEMY_ANGLES_H

#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Angles16;

typedef struct {
    f32 v[3];
} SeePos;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > enemy_angles.h */
#ifndef ENEMY_ANGLES_H
#define ENEMY_ANGLES_H

#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Angles16;

typedef struct {
    f32 v[3];
} SeePos;

#endif

#else
#ifndef ENEMY_ANGLES_H
#define ENEMY_ANGLES_H

#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Angles16;

typedef struct {
    f32 v[3];
} SeePos;

#endif

#endif
