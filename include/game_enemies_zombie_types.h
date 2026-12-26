/* BOTH GAMES | include > game_enemies_zombie_types.h */
#ifndef GAME_ENEMIES_ZOMBIE_TYPES_H
#define GAME_ENEMIES_ZOMBIE_TYPES_H

#include "common.h"

typedef struct {
    s16 val; /* 0x00 */
    u8 pad2[0x5E];
} HalfRow;

typedef struct {
    s32 v;
    u8 pad[0x5C];
} I60;

typedef struct {
    u16 v[2];
} List2;

typedef struct {
    u8 pad[0x60];
} PlayerRow;

typedef struct {
    s16 v;
    u8 pad[6];
} Rec8;

typedef struct {
    s32 v;
    u8 pad[0x5C];
} Row60W;

typedef struct {
    f32 v[3];
} V3;

#endif
