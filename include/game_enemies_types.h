/* BOTH GAMES | include > game_enemies_types.h */
#ifndef GAME_ENEMIES_TYPES_H
#define GAME_ENEMIES_TYPES_H

#include "common.h"

typedef struct {
    s16 v[4];
} HunterRot4;

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60;

typedef struct {
    s16 v;
    u8 pad[0x5E];
} Row60S;

typedef struct {
    f32 speed;
    u8 pad[8];
} Speed12;

#endif
