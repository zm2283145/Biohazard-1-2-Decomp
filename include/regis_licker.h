#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > regis_licker.h */
#ifndef REGIS_LICKER_H
#define REGIS_LICKER_H

#include "enemy_knock.h"
#include "gamedecl.h"
#include "object.h"
#include "sce.h"
#include "thing.h"
#include "vu0.h"

/* One motion slot on an actor (0x20 bytes from 0x1E4). */
typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} RegisTrack;

typedef struct {
    f32 v[3];
} RegisVec3;

typedef struct {
    u8 pad0[0x82C];
    FlBone *aimBone;    /* 0x82C */
    u8 pad830[0x858 - 0x830];
    FlBone *headBone;   /* 0x858 */
    u8 pad85C[0x870 - 0x85C];
    FlBone *targetBone; /* 0x870 */
    u8 pad874[0x890 - 0x874];
    FlBone *scaleBone;  /* 0x890 */
} RegisBones;

typedef struct {
    u8 pad0[3];
    u8 kind;
} RegisTask;

typedef struct {
    u8 pad0[0x4FC];
    RegisVec3 prevRootMove; /* 0x4FC */
    u8 pad508[VER(0x54F, 0x54B) - 0x508];
    u8 grabMotion;          /* 0x54F / 0x54B */
    u8 pad550[VER(0xD32, 0xD4A) - VER(0x550, 0x54C)];
    u8 unkD32;              /* 0xD32 / 0xD4A */
} RegisView;

extern f32 kTwoPi;
extern f32 D_00239E44;
extern u8 D_0023A858[8];
extern u8 gFrameStep;
extern DrawObjFull gPlayers[];
extern RegisVec3 D_006D64F0;
extern RegisVec3 D_006D6500;
extern void (*gHitEffects[])(Thing *, s32);
extern EnemySet gEnemySets[];

void *Enemy_FindAttacker(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void Net_ReportHit(DrawObjFull *o);
void Knockback_StartRandomPair(u8 *args, Knock *ks);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void initialize_animation_channel(DrawObjFull *o, s32 motion, s32 layer, s32 d, f32 start);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
s32 Enemy_TakeTouchedAsTarget(Thing *t);
void build_direction_pair_quaternion_from_normalized_sum_candidate(const f32 *a, const f32 *b, f32 *q);
void flQuatCnv(const f32 *lpquat, void *lpmat);
void flmatMul33_2(void *lpsrc1andres, const void *lpsrc2);
s16 S16_ClampAbs(s16 v, s16 lim);
void *create_callback_task(void *owner, void *fn);
void task_copy_anchor_matrices_and_delay_offset_for_f6_motion_windows_candidate(DrawObjFull *o);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thing_PickTarget(Thing *t, s32 range);
#ifdef VERSION_F2
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
#else
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
#endif
void RegisLicker_SetStepTimers(Thing *t);
void RegisLicker_SetAction(Thing *t, s32 act, s32 step);
void RegisLicker_AfterHitStep(Thing *t);
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, DrawObjFull *p, u32 range, s32 a, f32 far);
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim);

void RegisLicker_ChooseNextAction(Thing *t);
u8 RegisLicker_TakeHit(Thing *t);
void RegisLicker_AimTongueSlash(Thing *t);

#ifdef VERSION_F1
void RegisLicker_TongueSnare(Thing *t);
void RegisLicker_PullHeldVictim(Thing *t);
void RegisLicker_PullHeldVictim(Thing *t);
void RegisLicker_TripleSlash(Thing *t);
s32 RegisLicker_TryCloseSnare(Thing *t);
#endif

#endif

#else
#ifndef REGIS_LICKER_H
#define REGIS_LICKER_H

#include "enemy_knock.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "sce.h"
#include "thing.h"
#include "vu0.h"

/* One motion slot on an actor (0x20 bytes from 0x1E4). */
typedef struct {
    f32 start;          /* 0x00: the frame it started on */
    f32 unk4;           /* 0x04: the motion's length */
    f32 unk8;           /* 0x08 */
    s8 unkC;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x8 blending in, 0x10 (the blend time was negative) */
    s16 motion;         /* 0x0E */
    f32 blendStep;      /* 0x10 */
    f32 blendPos;       /* 0x14: 0 to 1 */
    u16 blendFrames;    /* 0x18 */
    u8 unk1A[6];
} RegisTrack;

typedef struct {
    f32 v[3];
} RegisVec3;

typedef struct {
    u8 pad0[0x82C];
    FlBone *aimBone;    /* 0x82C */
    u8 pad830[0x858 - 0x830];
    FlBone *headBone;   /* 0x858 */
    u8 pad85C[0x870 - 0x85C];
    FlBone *targetBone; /* 0x870 */
    u8 pad874[0x890 - 0x874];
    FlBone *scaleBone;  /* 0x890 */
} RegisBones;

typedef struct {
    u8 pad0[3];
    u8 kind;
} RegisTask;

typedef struct {
    u8 pad0[0x4FC];
    RegisVec3 prevRootMove; /* 0x4FC */
    u8 pad508[VER(0x54F, 0x54B) - 0x508];
    u8 grabMotion;          /* 0x54F / 0x54B */
    u8 pad550[VER(0xD32, 0xD4A) - VER(0x550, 0x54C)];
    u8 unkD32;              /* 0xD32 / 0xD4A */
} RegisView;

extern f32 kTwoPi;
extern f32 D_00239E44;
extern u8 D_0023A858[8];
extern u8 gFrameStep;
extern DrawObjFull gPlayers[];
extern RegisVec3 D_006D64F0;
extern RegisVec3 D_006D6500;
extern void (*gHitEffects[])(Thing *, s32);
extern EnemySet gEnemySets[];

void *Enemy_FindAttacker(Thing *t);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
void Net_ReportHit(DrawObjFull *o);
void Knockback_StartRandomPair(u8 *args, Knock *ks);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void initialize_animation_channel(f32 start, DrawObjFull *o, s32 motion, s32 layer, s32 d);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
s32 Thing_TakeCandidateTarget(Thing *t);
void build_direction_pair_quaternion_from_normalized_sum_candidate(const f32 *a, const f32 *b, f32 *q);
void flQuatCnv(const f32 *lpquat, void *lpmat);
void flmatMul33_2(void *lpsrc1andres, const void *lpsrc2);
s16 S16_ClampAbs(s16 v, s16 lim);
void *create_callback_task(void *owner, void *fn);
void task_copy_anchor_matrices_and_delay_offset_for_f6_motion_windows_candidate(DrawObjFull *o);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thing_PickTarget(Thing *t, s32 range);
#ifdef VERSION_F2
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
#else
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
#endif
void RegisLicker_SetStepTimers(Thing *t);
void RegisLicker_SetAction(Thing *t, s32 act, s32 step);
void RegisLicker_AfterHitStep(Thing *t);
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, DrawObjFull *p, u32 range, s32 a, f32 far);
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim);

void RegisLicker_ChooseNextAction(Thing *t);
u8 RegisLicker_TakeHit(Thing *t);
void RegisLicker_AimTongueSlash(Thing *t);

#ifdef VERSION_F1
void RegisLicker_TongueSnare(Thing *t);
void RegisLicker_PullHeldVictim(Thing *t);
void RegisLicker_TripleSlash(Thing *t);
s32 RegisLicker_TryCloseSnare(Thing *t);
#endif

#endif

#endif
