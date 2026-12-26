#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > zombie_slope.h */
#ifndef ZOMBIE_SLOPE_H
#define ZOMBIE_SLOPE_H

#include "common.h"
#include "thing.h"

typedef struct {
    f32 floorY;
    u8 floorKind;
    u8 floorSubKind;
    u16 floorId;
    f32 floorNormal[3];
} ZombieSavedFloor;

void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
/* match: empty parameter list agrees with zombie_f1.h while taking s8 reverse. */
void Zombie_AlignPoseToSlope(Thing *t, s8 reverse);

#endif

#else
#ifndef ZOMBIE_SLOPE_H
#define ZOMBIE_SLOPE_H

#include "common.h"
#include "thing.h"

typedef struct {
    f32 floorY;
    u8 floorKind;
    u8 floorSubKind;
    u16 floorId;
    f32 floorNormal[3];
} ZombieSavedFloor;

void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
/* match: empty parameter list agrees with zombie_f1.h while taking s8 reverse. */
void Zombie_AlignPoseToSlope(Thing *t, s8 reverse);

#endif

#endif
