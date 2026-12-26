/* BOTH GAMES | include > game_enemies_alpha_hunter_types.h */
#ifndef GAME_ENEMIES_ALPHA_HUNTER_TYPES_H
#define GAME_ENEMIES_ALPHA_HUNTER_TYPES_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[0x40];
    u8 active;
    u8 pad41[3];
    s16 framesLeft;
    s16 stepAngles[3];
    s16 aimAngles[6];
    f32 startY;
    s16 midCooldown;
    s16 wideCooldown;
} HunterWork;

#endif
