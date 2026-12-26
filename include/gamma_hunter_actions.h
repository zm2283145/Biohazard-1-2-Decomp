#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > gamma_hunter_actions.h */
#ifndef GAMMA_HUNTER_ACTIONS_H
#define GAMMA_HUNTER_ACTIONS_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "vu0.h"
#include "enemy_knock.h"
#include "game_enemies_gamma_hunter_types.h"

typedef union GammaMotionPair {
    s32 m[2][2];
    u128 q;
} GammaMotionPair;


extern f32 kTwoPi;
extern Vec4f *D_0023AB70[];
extern u8 gFrameStep;
extern Vec3 D_006D6330;
typedef struct {
    f32 s[6][2];
} GammaScaleTable;

extern Vec3 D_006D6340;
extern GammaScaleTable D_006D6360;
extern s32 gNavNodeCount;
extern u16 gOptionsScenario[];
extern GammaMotionPair D_006D62F0;
extern Vec3 D_006D63B0;
extern f32 gEnemySpeeds[][3];

void activate_actor_animation_track_banks(DrawObjFull *o);
void GammaHunter_ChooseAction(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s16 func_00346C50(const f32 *a, const f32 *b);
void GammaHunter_AlignToFloor(Thing *t, s32 a);
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void GammaHunter_StartMoving(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);
void GammaHunter_StartAction(Thing *t, s32 a, s32 b);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);

void GammaHunter_GlideToSavedSpot(Thing *t);
void GammaHunter_IdleCycle(Thing *t);
void GammaHunter_GrabSwallowFront(Thing *t);
void GammaHunter_GrabSwallowJump(Thing *t);
void GammaHunter_ApplyRootMotion(Thing *t);
void GammaHunter_UpdateWaterFloor(Thing *t);
void GammaHunter_WalkRoute(Thing *t);
void GammaHunter_ChaseTarget(Thing *t);
void GammaHunter_FinishFall(Thing *t);

extern u8 D_0023A830[8];
extern Vec3 D_006D6320;
extern void (*gHitEffects[])(Thing *, s32);
extern EnemySet gEnemySets[];

s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
s32 Enemy_SwitchTargetToAttacker(Thing *t, u8 slot);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 a, s32 *kind);
void *Enemy_FindAttacker(Thing *t);
u16 Thing_GetPlayerAngleFromFacing(Thing *t, s8 player);

void GammaHunter_CheckWaterEdge(Thing *t);
s32 GammaHunter_TakeHit(Thing *t);
void GammaHunter_StepSwallowPull(Thing *t);

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0xD0];
            f32 grav;       /* 0xD0 */
            u8 padD4[ENM_VER(0xD04, 0xD1C) - 0xD4];
            f32 pullVel[3]; /* 0xD04 / 0xD1C */
        };
    };
} GammaBallisticView;


#endif

#else
#ifndef GAMMA_HUNTER_ACTIONS_H
#define GAMMA_HUNTER_ACTIONS_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "ver.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"
#include "vu0.h"
#include "enemy_knock.h"

typedef union GammaMotionPair {
    s32 m[2][2];
    u128 q;
} GammaMotionPair;

typedef struct {
    u8 pad0[ENM_VER(0xD00, 0xD00)];
    f32 savedFloorY;    /* 0xD00: last valid ground floor height */
} GammaHunterView;

extern f32 kTwoPi;
extern Vec4f *D_0023AB70[];
extern u8 gFrameStep;
extern Vec3 D_006D6330;
typedef struct {
    f32 s[6][2];
} GammaScaleTable;

extern Vec3 D_006D6340;
extern GammaScaleTable D_006D6360;
extern s32 gNavNodeCount;
extern u16 gOptionsScenario[];
extern GammaMotionPair D_006D62F0;
extern Vec3 D_006D63B0;
extern f32 gEnemySpeeds[][3];

void activate_actor_animation_track_banks(DrawObjFull *o);
void GammaHunter_ChooseAction(Thing *t);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s16 func_00346C50(const f32 *from, const f32 *to);
void GammaHunter_AlignToFloor(Thing *t, s32 a);
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
void Enemy_UpdateRouteGoal(Thing *t, s32 restart, s8 group);
void GammaHunter_StartMoving(Thing *t);
s16 S16_ClampAbs(s16 v, s16 lim);
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);
void GammaHunter_StartAction(Thing *t, s32 a, s32 b);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);

void GammaHunter_GlideToSavedSpot(Thing *t);
void GammaHunter_IdleCycle(Thing *t);
void GammaHunter_GrabSwallowFront(Thing *t);
void GammaHunter_GrabSwallowJump(Thing *t);
void GammaHunter_ApplyRootMotion(Thing *t);
void GammaHunter_UpdateWaterFloor(Thing *t);
void GammaHunter_WalkRoute(Thing *t);
void GammaHunter_ChaseTarget(Thing *t);
void GammaHunter_FinishFall(Thing *t);
typedef struct {
    u8 pad0[VER(0xD04, 0xD1C)];
    f32 pullVel[3];     /* 0xD04 (File 2: 0xD1C) */
} GammaPullView;

extern u8 D_0023A830[8];
extern Vec3 D_006D6320;
extern void (*gHitEffects[])(Thing *, s32);
extern EnemySet gEnemySets[];

s32 Enemy_ApplyHitDamage(Thing *t, void *src, s16 cap);
s32 Enemy_SwitchTargetToAttacker(Thing *t, u8 slot);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void Knockback_StartRandomPair(u8 *pairs, Knock *slots);
void Net_ReportHit(DrawObjFull *o);
/* match: empty parameter list passes the third zero argument ignored by sebank.c while agreeing with its definition. */
void request_spatial_actor_sound_bank12();
s32 Grid_ShortenSegment(
    f32 *from, f32 *to, f32 *hit, f32 *normal, s32 mask, s32 a, s32 *kind);
void *Enemy_FindAttacker(Thing *t);
u16 Thing_GetPlayerAngleFromFacing(Thing *t, s8 player);

void GammaHunter_CheckWaterEdge(Thing *t);
s32 GammaHunter_TakeHit(Thing *t);
void GammaHunter_StepSwallowPull(Thing *t);

typedef struct {
    union {
        DrawObjFull c;
        struct {
            u8 pad0[0x54F];
            u8 climbKind;   /* 0x54F */
        };
    };
} GammaTargetView;

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0x16C];
            u8 canJump;     /* 0x16C */
        };
    };
} GammaWaterJumpView;

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[0xD0];
            f32 grav;       /* 0xD0 */
            u8 padD4[ENM_VER(0xD04, 0xD1C) - 0xD4];
            f32 pullVel[3]; /* 0xD04 / 0xD1C */
        };
    };
} GammaBallisticView;

extern Vec3 D_006D6350;
extern u8 gFrameStep;
s8 Coll_IsBlockedOnGrid0(f32 *from, f32 *to, s32 mask, s32 a, s32 *hit);
u16 random_number(s32 n);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 p);
void PointToPoint(f32 *out, const f32 *from, const f32 *to);
s32 GammaHunter_TryStartWaterJump(Thing *t);
/* match: empty parameter list agrees with gamma_hunter_steps.h while taking GammaBallisticView *. */
void GammaHunter_KnockbackFlyStep();

#endif

#endif
