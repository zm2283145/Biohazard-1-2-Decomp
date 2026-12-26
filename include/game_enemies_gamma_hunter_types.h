/* BOTH GAMES | include > game_enemies_gamma_hunter_types.h */
#ifndef GAME_ENEMIES_GAMMA_HUNTER_TYPES_H
#define GAME_ENEMIES_GAMMA_HUNTER_TYPES_H

#include "common.h"
#include "ver.h"

typedef struct {
    u8 thing[0x188];
    u8 unk188;               /* 0x188: not 0: it moves in another way, with motions of its own */
} GammaHunter;

typedef struct {
    u8 pad0[VER(0xD00, 0xD18)];
    f32 savedFloorY;    /* 0xD00 / 0xD18: last valid ground floor height */
} GammaHunterView;

/* Its pull speed while it swallows (0xD04 / 0xD1C). */
typedef struct {
    u8 pad0[VER(0xD04, 0xD1C)];
    f32 pullVel[3];     /* 0xD04 / 0xD1C */
} GammaPullView;

#endif
