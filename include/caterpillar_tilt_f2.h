#ifdef UPSTREAM_F2_PORT
/* FILE 2 ONLY | include > caterpillar_tilt_f2.h */
#ifndef CATERPILLAR_TILT_F2_H
#define CATERPILLAR_TILT_F2_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* How the caterpillar's body bends, at the end of an enemy. */
typedef struct {
    u8 unk0[0xD44];
    s16 pitch;              /* 0xD44: of the whole body */
    s16 bendA;              /* 0xD46: of a part of it, while it rears up */
    s16 bendB;              /* 0xD48: of the next */
    u8 unkD4A[2];
    s16 turnStep;           /* 0xD4C: how much the pitch changes a frame */
    u8 unkD4E[0xD56 - 0xD4E];
    s16 unkD56;             /* 0xD56 */
    u8 unkD58[0xD69 - 0xD58];
    s8 slope;               /* 0xD69: 1 the floor goes up before it, -1 down, 0 neither */
} BendState;

extern u8 gFrameStep;
extern Vec3 gCaterpillarTurnedPoint;     /* a point turned with the caterpillar */
extern Vec3 D_00766768;     /* where it is */
extern Vec3 D_00766778;     /* the floor at its other end */
extern Vec3 D_00766788;     /* the floor near it */
extern s16 D_0073C59C[], D_0073C5A2[];
extern f32 D_0073C938[], D_0073C93C[], D_0073C940[];

void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Char_FindFloor(Actor *o, f32 *p, s32 want);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);

#endif

#else
/* FILE 2 ONLY | include > caterpillar_tilt_f2.h */
#ifndef CATERPILLAR_TILT_F2_H
#define CATERPILLAR_TILT_F2_H

/* The giant caterpillar (enemy type 10): how its long body bends where the floor goes up or down. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"

#include "common.h"
#include "object.h"
#include "thing.h"

/* How the caterpillar's body bends, at the end of an enemy. */
typedef struct {
    u8 unk0[0xD44];
    s16 pitch;              /* 0xD44: of the whole body */
    s16 bendA;              /* 0xD46: of a part of it, while it rears up */
    s16 bendB;              /* 0xD48: of the next */
    u8 unkD4A[2];
    s16 turnStep;           /* 0xD4C: how much the pitch changes a frame */
    u8 unkD4E[0xD56 - 0xD4E];
    s16 unkD56;             /* 0xD56 */
    u8 unkD58[0xD69 - 0xD58];
    s8 slope;               /* 0xD69: 1 the floor goes up before it, -1 down, 0 neither */
} BendState;

extern u8 gFrameStep;
extern Vec3 D_00766758;     /* a point turned with the caterpillar */
extern Vec3 D_00766768;     /* where it is */
extern Vec3 D_00766778;     /* the floor at its other end */
extern Vec3 D_00766788;     /* the floor near it */
extern s16 D_0073C59C[], D_0073C5A2[];
extern f32 D_0073C938[], D_0073C93C[], D_0073C940[];

void Thing_RotateVector(Thing *t, f32 *v, f32 *out);
void Char_FindFloor(Actor *o, f32 *p, s32 want);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);



/* Looks for the floor under a point so far before the caterpillar (behind it when below 0).
   File 2 only. */
#define FIND_FLOOR_AT(point, distance, kind)                                  \
    offset.x = 0.0f;                                                          \
    offset.y = 0.0f;                                                          \
    offset.z = distance;                                                      \
    Thing_RotateVector(t, (f32 *)&offset, (f32 *)&D_00766758);                \
    point.x = t->pos[0] + D_00766758.x;                                       \
    point.y = 100.0f + t->pos[1];                                             \
    point.z = t->pos[2] + D_00766758.z;                                       \
    Char_FindFloor((Actor *)t, (f32 *)&point, 1);                       \
    kind = t->floorKind;                                                      \
    if (kind != 1) {                                                          \
        Char_FindFloor((Actor *)t, (f32 *)&point, 0xFF);                \
    }                                                                         \
    point.y = t->floorY

/* Moves a bend towards its end value over so many frames, and keeps it from going past.
   File 2 only. */
#define BEND_UP(bend, end, frames)                                            \
    if (bend < end) {                                                         \
        bend += (s16)(end / (frames / gFrameStep));                           \
    }                                                                         \
    if (bend > end) {                                                         \
        bend = end;                                                           \
    }
#define BEND_BACK(bend, from, frames)                                         \
    if (bend > 0) {                                                           \
        bend -= (s16)(from / (frames / gFrameStep));                          \
    }                                                                         \
    if (bend < 0) {                                                           \
        bend = 0;                                                             \
    }

/* Bends the caterpillar to the floor: from the floor before and behind it, tells whether it is on a slope and which
   way, turns its pitch to it by at most `most`, and bends its front while it rears up (motions 0x12D, 0x12E and 0x131).
   @bug: the bend for a slope down is meant to go to -0x400, but is compared with and divided from 0xFC00, so it is set
   to -0x400 at once.
   File 2 only. */

#endif

#endif
