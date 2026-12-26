#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > licker.h */
#ifndef LICKER_H
#define LICKER_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "model.h"
#include "vu0.h"

typedef struct HitEnemy HitEnemy;

typedef struct {
    u8 pad0[0xC];
    s16 recoilTimer;    /* 0xC: horizontal pushback countdown */
    s16 fallTimer;      /* 0xE: fall or turn countdown */
    u8 pad10[0xA8 - 0x10];
    f32 recoilVel[3];   /* 0xA8: recoil velocity vector */
    u8 padB4[0xD0 - 0xB4];
    f32 gravity;        /* 0xD0: downward acceleration per frame */
    u8 padD4[0x11C - 0xD4];
    Thing *hitBy;       /* 0x11C: actor that struck the licker */
    u8 pad120[VER(0xBA3, 0xBBB) - 0x120];
    u8 alignStep;       /* 0xBA3: 0 to probe cardinal walls, 1 to face refVec */
    u8 padBA4;
    s8 airborne;        /* 0xBA5: set while dropping or recoiling through the air */
    u8 padBA6[VER(0xC40, 0xC5C) - VER(0xBA6, 0xBBE)];
    f32 dropHeight;     /* 0xC40: starting height above the floor */
    u8 padC44[VER(0xC82, 0xC9E) - VER(0xC44, 0xC60)];
    s8 rootLock;        /* 0xC82: suppresses root-motion translation while turning */
    u8 padC83[VER(0xD00, 0xD18) - VER(0xC83, 0xC9F)];
    f32 refVec[3];      /* 0xD00: wall reference direction vector */
    u8 padD0C[VER(0xD2C, 0xD44) - VER(0xD0C, 0xD24)];
    f32 surfaceOfs;     /* 0xD2C: floor surface height offset */
} LickerReactView;

typedef struct {
    u8 pad0[VER(0xD34, 0xD4C)];
    s16 trackTimer;     /* 0xD34: head-track interpolation frame counter */
    s16 stepX;          /* 0xD36: per-frame X rotation step */
    s16 stepZ;          /* 0xD38: per-frame Z rotation step */
    s16 curX;           /* 0xD3A: current interpolated X angle */
    s16 curZ;           /* 0xD3C: current interpolated Z angle */
} LickerTrackView;

extern f32 kTinyX;
extern f32 kTwoPi;
extern u8 gFrameStep;
extern Vec3 D_006DBD50;
extern f32 D_00239E80;
extern f32 D_00239E14;

void activate_actor_animation_track_banks(DrawObjFull *o);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *in, f32 scale);
s16 func_00346C50(const f32 *a, const f32 *b);
s16 Licker_ProbeSurfaces(Thing *t, Vec3 *outNormal, Vec3 *outHit);
void Char_BounceHeadingOffWall(Actor *t, f32 *vec);
#ifdef VERSION_F2
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, u8 act, u8 step);
/* File 2 only. */
static inline void Licker_RequestMotion(Thing *t, s32 motion, f32 start) {
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, motion, start);
}
/* File 2 only. */
static inline void Licker_SetAction(Thing *t, s32 act, s32 step) {
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, act, step);
}
#else
void Licker_SetMotion(Thing *t, s32 motion, f32 start);
void Licker_ChangeAction(Thing *t, s32 act, s32 step);
/* File 1 only. */
static inline void Licker_RequestMotion(Thing *t, s32 motion, f32 start) {
    Licker_SetMotion(t, motion, start);
}
/* File 1 only. */
static inline void Licker_SetAction(Thing *t, s32 act, s32 step) {
    Licker_ChangeAction(t, act, step);
}
#endif
void Licker_StartFall(Thing *t, f32 height, f32 speed);
void Licker_LeaveRestingPoseStep(Thing *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

f32 Coll_GetFloorHeight(f32 *pos, u8 *kind, s32 want);
void flCalcTransSISub(FlBone *bone, f32 *parent, f32 sx, f32 sy, f32 sz);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);

void Licker_TurnToSurface(Thing *t);
void Licker_StepHeadTrack(Actor *t, s16 *angles);
void Licker_PitchToSlope(Thing *t);
typedef struct {
    u8 pad0[VER(0xBA0, 0xBB8)];
    u32 targetFlags;   /* 0xBA0 / 0xBB8 */
} LickerTargetFlags;

typedef struct {
    u8 pad0[VER(0xD33, 0xD4B)];
    u8 trackStep;       /* 0xD33 / 0xD4B: two-axis random head-track state */
    s16 trackTimer;     /* 0xD34 / 0xD4C */
    s16 stepX;          /* 0xD36 / 0xD4E */
    s16 stepZ;          /* 0xD38 / 0xD50 */
    s16 curX;           /* 0xD3A / 0xD52 */
    s16 curZ;           /* 0xD3C / 0xD54 */
    s16 goalX;          /* 0xD3E / 0xD56 */
    s16 goalZ;          /* 0xD40 / 0xD58 */
} LickerHeadCycleView;

u16 random_number(s32 n);
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
u8 Thing_IsPlayerHidden(Thing *t, s8 player);

void Licker_RecoilAndFall(Thing *t);
/* match: empty parameter list accepts Thing * or DrawObjFull * across reactions.c and licker_7.c. */
void Licker_StepRandomHeadTrack();
void Licker_ChooseCloseAttack(Thing *t);

#endif

#else
#ifndef LICKER_H
#define LICKER_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "model.h"
#include "vu0.h"

typedef struct HitThing HitThing;

typedef struct {
    u8 pad0[0xC];
    s16 recoilTimer;    /* 0xC: horizontal pushback countdown */
    s16 fallTimer;      /* 0xE: fall or turn countdown */
    u8 pad10[0xA8 - 0x10];
    f32 recoilVel[3];   /* 0xA8: recoil velocity vector */
    u8 padB4[0xD0 - 0xB4];
    f32 gravity;        /* 0xD0: downward acceleration per frame */
    u8 padD4[0x11C - 0xD4];
    Thing *hitBy;       /* 0x11C: actor that struck the licker */
    u8 pad120[VER(0xBA3, 0xBBB) - 0x120];
    u8 alignStep;       /* 0xBA3: 0 to probe cardinal walls, 1 to face refVec */
    u8 padBA4;
    s8 airborne;        /* 0xBA5: set while dropping or recoiling through the air */
    u8 padBA6[VER(0xC40, 0xC5C) - VER(0xBA6, 0xBBE)];
    f32 dropHeight;     /* 0xC40: starting height above the floor */
    u8 padC44[VER(0xC82, 0xC9E) - VER(0xC44, 0xC60)];
    s8 rootLock;        /* 0xC82: suppresses root-motion translation while turning */
    u8 padC83[VER(0xD00, 0xD18) - VER(0xC83, 0xC9F)];
    f32 refVec[3];      /* 0xD00: wall reference direction vector */
    u8 padD0C[VER(0xD2C, 0xD44) - VER(0xD0C, 0xD24)];
    f32 surfaceOfs;     /* 0xD2C: floor surface height offset */
} LickerReactView;

typedef struct {
    u8 pad0[VER(0xD34, 0xD4C)];
    s16 trackTimer;     /* 0xD34: head-track interpolation frame counter */
    s16 stepX;          /* 0xD36: per-frame X rotation step */
    s16 stepZ;          /* 0xD38: per-frame Z rotation step */
    s16 curX;           /* 0xD3A: current interpolated X angle */
    s16 curZ;           /* 0xD3C: current interpolated Z angle */
} LickerTrackView;

extern f32 kTinyX;
extern f32 kTwoPi;
extern u8 gFrameStep;
extern Vec3 D_006DBD50;
extern f32 D_00239E80;
extern f32 D_00239E14;

void activate_actor_animation_track_banks(DrawObjFull *o);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *in, f32 scale);
s16 func_00346C50(const f32 *from, const f32 *to);
s16 Licker_ProbeSurfaces(Thing *t, Vec3 *outNormal, Vec3 *outHit);
void Char_BounceHeadingOffWall(Thing *t, f32 *vec);
#ifdef VERSION_F2
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, u8 act, u8 step);
/* File 2 only. */
static inline void Licker_RequestMotion(Thing *t, s32 motion, f32 start) {
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, motion, start);
}
/* File 2 only. */
static inline void Licker_SetAction(Thing *t, s32 act, s32 step) {
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, act, step);
}
#else
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(Thing *t, s32 motion, f32 start);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(Thing *t, s32 act, s32 step);
/* File 1 only. */
static inline void Licker_RequestMotion(Thing *t, s32 motion, f32 start) {
    request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(t, motion, start);
}
/* File 1 only. */
static inline void Licker_SetAction(Thing *t, s32 act, s32 step) {
    transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005F06E0(t, act, step);
}
#endif
void Licker_StartFall(Thing *t, f32 height, f32 speed);
void Licker_LeaveRestingPoseStep(Thing *t);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

f32 Coll_GetFloorHeight(f32 *pos, u8 *kind, s32 want);
void flCalcTransSISub(FlBone *bone, f32 *parent, f32 sx, f32 sy, f32 sz);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);

void Licker_TurnToSurface(Thing *t);
void Licker_StepHeadTrack(Thing *t, s16 *angles);
void Licker_PitchToSlope(Thing *t);
typedef struct {
    u8 pad0[VER(0xBA0, 0xBB8)];
    u32 targetFlags;   /* 0xBA0 / 0xBB8 */
} LickerTargetFlags;

typedef struct {
    u8 pad0[VER(0xD33, 0xD4B)];
    u8 trackStep;       /* 0xD33 / 0xD4B: two-axis random head-track state */
    s16 trackTimer;     /* 0xD34 / 0xD4C */
    s16 stepX;          /* 0xD36 / 0xD4E */
    s16 stepZ;          /* 0xD38 / 0xD50 */
    s16 curX;           /* 0xD3A / 0xD52 */
    s16 curZ;           /* 0xD3C / 0xD54 */
    s16 goalX;          /* 0xD3E / 0xD56 */
    s16 goalZ;          /* 0xD40 / 0xD58 */
} LickerHeadCycleView;

u16 random_number(s32 n);
s8 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 Thing_IsPlayerHidden(Thing *t, s8 player);

void Licker_RecoilAndFall(Thing *t);
/* match: empty parameter list accepts Thing * or DrawObjFull * across reactions.c and licker_7.c. */
void Licker_StepRandomHeadTrack();
void Licker_ChooseCloseAttack(Thing *t);

#endif

#endif
