/* BOTH GAMES | include > game_enemies_thanatos_types.h */
#ifndef GAME_ENEMIES_THANATOS_TYPES_H
#define GAME_ENEMIES_THANATOS_TYPES_H

#include "common.h"
#include "ver.h"

typedef struct {
    u8 pad0[0xC];
    s16 crossTimer;     /* 0xC: door crossing countdown */
} ThanatosCrossTimerView;

typedef struct {
    s16 v[4];
} ThanatosRot4;

typedef struct {
    u8 pad0[VER(0xC44, 0xC60)];
    Vec3 goal;              /* 0xC44, File 2 0xC60 */
} GoalView;

/* Its jump: how far it moves each frame (0xD58). */
typedef struct {
    u8 pad0[VER(0xD58, 0xD74)];
    f32 jump[3];        /* 0xD58 */
#ifdef VERSION_F2
    u8 unkD80[0xD88 - 0xD80];
    u8 routeNode;       /* 0xD88 */
#endif
} ThanatosJumpView;

#endif
