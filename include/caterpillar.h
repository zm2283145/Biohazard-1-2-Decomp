#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > caterpillar.h */
#ifndef CATERPILLAR_H
#define CATERPILLAR_H

#include "enemy_angles.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"

typedef struct {
    u8 fallMotion;
    u8 deadMotion;
    u8 side;
} CatDeathRow;

typedef struct {
    u8 pad0[0xCD8];
    f32 slip[3];        /* 0xCD8 */
    s16 hitAngle;       /* 0xCE4 */
    u8 unkCE6;          /* 0xCE6 */
    u8 unkCE7;          /* 0xCE7 */
    u8 deathRow;        /* 0xCE8 */
} CatView;

extern f32 kMinusPointEight;
extern void *D_0023A840[];
extern s16 D_0023A8D0[4];
extern s16 D_0023A8D8[4];
extern void *D_0023BE60;
extern s8 D_0023BE6C;
extern u8 gFrameStep;
extern s16 D_006D6434[];
extern s16 D_006D644C[];
extern CatDeathRow D_006D7540[];
extern u8 D_006D7542[];
extern void (*gHitEffects[])(Thing *, s32);
extern EnemySet gEnemySets[];

void Actor_ClearTrackRestartMarks(Actor *o);
void Enemy_RunHitReaction(Thing *t, s32 a);
void Player_CountHit(DrawObjFull *o);
void *Enemy_FindAttacker(Thing *t);
u16 return_cached_target_bearing_relative(DrawObjFull *o, u8 *t);
s16 Enemy_BearingFromTarget(Thing *t, Thing *target);
void Player_ClearFrameCounterD2C(DrawObjFull *o);
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
void Caterpillar_StartIdle(Thing *t);
void Caterpillar_ChooseNext(Thing *t);
s32 Enemy_TurnTowardPos(Thing *t, SeePos *pos, s32 a, u16 view,
                                                                                s8 frames);

#ifdef VERSION_F1
void Caterpillar_CrawlAlongRoute(Thing *t);
void Caterpillar_WaitCrawlAndRest(Thing *t);
void Caterpillar_WaitAndDropIn(Thing *t);
void Caterpillar_FlinchBack(Thing *t);
void Caterpillar_Init(Thing *t);
s32 Caterpillar_TakeHit(Thing *t);
#endif

void Caterpillar_WaitAndDropIn(Thing *t);
#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > caterpillar.h */
#ifndef CATERPILLAR_H
#define CATERPILLAR_H

#include "enemy_angles.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"

typedef struct {
    u8 fallMotion;
    u8 deadMotion;
    u8 side;
} CatDeathRow;

typedef struct {
    u8 pad0[0xCD8];
    f32 slip[3];        /* 0xCD8 */
    s16 hitAngle;       /* 0xCE4 */
    u8 unkCE6;          /* 0xCE6 */
    u8 unkCE7;          /* 0xCE7 */
    u8 deathRow;        /* 0xCE8 */
} CatView;

extern f32 D_00239D50;
extern void *D_0023A840[];
extern s16 D_0023A8D0[4];
extern s16 D_0023A8D8[4];
extern void *D_0023BE60;
extern s8 D_0023BE6C;
extern u8 gFrameStep;
extern s16 D_006D6434[];
extern s16 D_006D644C[];
extern CatDeathRow D_006D7540[];
extern u8 D_006D7542[];
extern void (*gHitEffects[])(Thing *, s32);
extern EnemySet gEnemySets[];

void clear_active_byte_zero_for_both_actor_animation_track_banks(Actor *o);
void Enemy_RunHitReaction(Thing *t, s32 a);
void Player_CountHit(DrawObjFull *o);
void *Enemy_FindAttacker(Thing *t);
u16 return_cached_target_bearing_relative(DrawObjFull *o, u8 *t);
s16 flip_cached_target_bearing_half_turn_and_return_signed16_candidate(Thing *t, Thing *target);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
void Caterpillar_StartIdle(Thing *t);
void Caterpillar_ChooseNext(Thing *t);
s32 Enemy_TurnTowardPos(Thing *t, SeePos *pos, s32 a, u16 view,
                                                                                s8 frames);

#ifdef VERSION_F1
void func_006994C0(Thing *t);
void Caterpillar_WaitCrawlAndRest(Thing *t);
void Caterpillar_WaitAndDropIn(Thing *t);
void Caterpillar_FlinchBack(Thing *t);
void Caterpillar_Init(Thing *t);
s32 Caterpillar_TakeHit(Thing *t);
#endif

void Caterpillar_WaitAndDropIn(Thing *t);
#endif

#else
#ifndef CATERPILLAR_H
#define CATERPILLAR_H

#include "enemy_angles.h"
#include "ver.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"

typedef struct {
    u8 fallMotion;
    u8 deadMotion;
    u8 side;
} CatDeathRow;

typedef struct {
    u8 pad0[VER(0xCD8, 0xCD8)];
    f32 slip[3];        /* 0xCD8 */
    s16 hitAngle;       /* 0xCE4 */
    u8 unkCE6;          /* 0xCE6 */
    u8 unkCE7;          /* 0xCE7 */
    u8 deathRow;        /* 0xCE8 */
} CatView;

extern f32 D_00239D50;
extern void *D_0023A840[];
extern s16 D_0023A8D0[4];
extern s16 D_0023A8D8[4];
extern void *D_0023BE60;
extern s8 D_0023BE6C;
extern u8 gFrameStep;
extern s16 D_006D6434[];
extern s16 D_006D644C[];
extern CatDeathRow D_006D7540[];
extern u8 D_006D7542[];
extern void (*gHitEffects[])(Thing *, s32);
extern EnemySet gEnemySets[];

void clear_active_byte_zero_for_both_actor_animation_track_banks(DrawObjFull *o);
void Enemy_RunHitReaction(Thing *t, s32 a);
void Player_CountHit(DrawObjFull *o);
void *Enemy_FindAttacker(Thing *t);
u16 return_cached_target_bearing_relative(DrawObjFull *o, u8 *t);
s32 flip_cached_target_bearing_half_turn_and_return_signed16_candidate(Thing *t, Thing *target);
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o);
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
void Caterpillar_StartIdle(Thing *t);
void Caterpillar_ChooseNext(Thing *t);
s32 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, SeePos *pos, s32 a, u16 view,
                                                                                s8 frames);

#ifdef VERSION_F1
void Caterpillar_CrawlAlongRoute(Thing *t);
void Caterpillar_WaitCrawlAndRest(Thing *t);
void Caterpillar_WaitAndDropIn(Thing *t);
void Caterpillar_FlinchBack(Thing *t);
void Caterpillar_Init(Thing *t);
s32 Caterpillar_TakeHit(Thing *t);
#endif

#endif

#endif
