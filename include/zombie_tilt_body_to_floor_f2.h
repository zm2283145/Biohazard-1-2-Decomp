#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > zombie_tilt_body_to_floor_f2.h */
#ifndef ZOMBIE_TILT_BODY_TO_FLOOR_F2_H
#define ZOMBIE_TILT_BODY_TO_FLOOR_F2_H

#include "common.h"
#include "vu0.h"
#include "actor_f2.h"
#include "row_views_f2.h"

typedef struct {
    u8 unk0[0x820];
    BonePlace *parts[21];
} TiltedModel;

typedef struct {
    f32 y;              /* 0x00 */
    u8 kind;            /* 0x04 */
    u8 unk5[15];
} FloorState;

typedef struct {
    u8 unk0[0xD10];
    s16 upper;          /* 0xD10 */
    u8 unkD12[0xD22 - 0xD12];
    s16 lower;          /* 0xD22 */
} TiltedZombie;

s32 Zombie_HasAltBody();
void Char_FindFloor();
void Geom_PitchAndHeadingTo();

void Zombie_TiltBodyToFloor(ActorF2 *o, s8 front, s32 now);

#endif
#endif
