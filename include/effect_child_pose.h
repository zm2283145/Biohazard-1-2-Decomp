#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > effect_child_pose.h */
#ifndef EFFECT_CHILD_POSE_H
#define EFFECT_CHILD_POSE_H
/* What Effect_SamplePartPose works with (effects/pool: pool_f1.c in File 1, pool_create_child_f2.c in File 2): a
   child part's transform members, the pose the scene track gives it, and the effect's child origin. */

#include "common.h"
#include "effect.h"
#include "effect_parts.h"

/* The members of an effect's child part that effect.h does not name yet: its flags, the transform it is given and its
   two cleared words. */
typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0xC - 8];
    f32 origin[3];
    u8 pad18[0x1C - 0x18];
    s32 unk1C;
    s32 unk20;
    f32 pos[3];
    PieceAngles rot;
    Vec3 scale;
} ChildXform;

/* The scale, translation and angles the scene track gives a piece. */
typedef struct {
    Vec3 trans;
    Vec3 scale;
    PieceAngles rot;
} SampledXform;

/* The child origin of a sampled effect at 0x208, which effect.h does not name yet. */
typedef struct {
    u8 pad0[0x208];
    f32 origin[3];
} ChildOriginView;

void Effect_SampleTrackPose(Obj250L *e, SampledXform *x, u16 group, s32 id);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > effect_child_pose.h */
#ifndef EFFECT_CHILD_POSE_H
#define EFFECT_CHILD_POSE_H
/* What Effect_SamplePartPose works with (effects/pool: pool_f1.c in File 1, pool_create_child_f2.c in File 2): a
   child part's transform members, the pose the scene track gives it, and the effect's child origin. */

#include "common.h"
#include "effect.h"
#include "effect_parts.h"

/* The members of an effect's child part that effect.h does not name yet: its flags, the transform it is given and its
   two cleared words. */
typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0xC - 8];
    f32 origin[3];
    u8 pad18[0x1C - 0x18];
    s32 unk1C;
    s32 unk20;
    f32 pos[3];
    PieceAngles rot;
    Vec3 scale;
} ChildXform;

/* The scale, translation and angles the scene track gives a piece. */
typedef struct {
    Vec3 trans;
    Vec3 scale;
    PieceAngles rot;
} SampledXform;

/* The child origin of a sampled effect at 0x208, which effect.h does not name yet. */
typedef struct {
    u8 pad0[0x208];
    f32 origin[3];
} ChildOriginView;

void Effect_SampleTrackPose(Obj250L *e, SampledXform *x, u16 group, s32 id);

#endif

#else
/* BOTH GAMES | include > effect_child_pose.h */
#ifndef EFFECT_CHILD_POSE_H
#define EFFECT_CHILD_POSE_H
/* What Effect_SamplePartPose works with (effects/pool: pool_f1.c in File 1, pool_create_child_f2.c in File 2): a
   child part's transform members, the pose the scene track gives it, and the effect's child origin. */

#include "common.h"
#include "effect.h"
#include "effect_parts.h"

/* The members of an effect's child part that effect.h does not name yet: its flags, the transform it is given and its
   two cleared words. */
typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0xC - 8];
    f32 origin[3];
    u8 pad18[0x1C - 0x18];
    s32 unk1C;
    s32 unk20;
    f32 pos[3];
    PieceAngles rot;
    Vec3 scale;
} ChildXform;

/* The scale, translation and angles the scene track gives a piece. */
typedef struct {
    Vec3 trans;
    Vec3 scale;
    PieceAngles rot;
} SampledXform;

/* The child origin of a sampled effect at 0x208, which effect.h does not name yet. */
typedef struct {
    u8 pad0[0x208];
    f32 origin[3];
} ChildOriginView;

void Effect_SampleTrackPose(Obj250L *e, SampledXform *x, u16 group, s32 id);

#endif

#endif
