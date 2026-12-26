/* BOTH GAMES | include > game_enemies_shared_types.h */
#ifndef GAME_ENEMIES_SHARED_TYPES_H
#define GAME_ENEMIES_SHARED_TYPES_H

#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec3f;

/* The model's root bone: 0x70 its motion this frame. */
typedef struct {
    u8 unk0[0x70];
    Vec3f delta;        /* 0x70 */
} MotionRoot;

/* What a character's model animates with: the animation and its root bone. */
typedef struct {
    void *anim;
    MotionRoot *root;     /* 0x4 */
} ModelMotion;

#endif
