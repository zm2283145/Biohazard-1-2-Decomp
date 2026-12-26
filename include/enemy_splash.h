#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > enemy_splash.h */
#ifndef ENEMY_SPLASH_H
#define ENEMY_SPLASH_H

#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "enemy_knock.h"

void Enemy_SpawnFloorEffectAtFrame(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed);

#ifdef VERSION_F1
extern void *D_0023AB68[];
extern void *D_0023AB6C[];
extern Vec4f *D_0023AB70[];
extern void (*D_006D6230[])(Thing *t);
extern KnockDef D_006D62D8[];
extern EnemySet gEnemySets[];

void Enemy_DecayKnockDown(Thing *t);
s32 GammaHunter_TakeHit(Thing *t);
void GammaHunter_SetStepTimers(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 se);
void GammaHunter_UpdateWaterFloor(Thing *t);
void GammaHunter_ApplyRootMotion(Thing *t);
void Enemy_AddToHittableList(Thing *t);
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks);
s32 is_session_submode_1_or_2(void);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void GammaHunter_RestartMotion(DrawObjFull *o);
void Actor_StartFollowEffect(Thing *t, s8 n);

void GammaHunter_Update(Thing *t);
void GammaHunter_Init(Thing *t);
#endif

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > enemy_splash.h */
#ifndef ENEMY_SPLASH_H
#define ENEMY_SPLASH_H

#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "enemy_knock.h"

void Enemy_SpawnFloorEffectAtFrame(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed);

#ifdef VERSION_F1
extern void *D_0023AB68[];
extern void *D_0023AB6C[];
extern Vec4f *D_0023AB70[];
extern void (*D_006D6230[])(Thing *t);
extern KnockDef D_006D62D8[];
extern EnemySet gEnemySets[];

void Enemy_DecayKnockDown(Thing *t);
s32 GammaHunter_TakeHit(Thing *t);
void GammaHunter_SetStepTimers(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);
void GammaHunter_UpdateWaterFloor(Thing *t);
void GammaHunter_ApplyRootMotion(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks);
s32 is_session_submode_1_or_2(void);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void GammaHunter_RestartMotion(DrawObjFull *o);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n);

void GammaHunter_Update(Thing *t);
void GammaHunter_Init(Thing *t);
#endif

#endif

#else
#ifndef ENEMY_SPLASH_H
#define ENEMY_SPLASH_H

#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "enemy_knock.h"

void Enemy_SpawnFloorEffectAtFrame(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed);

#ifdef VERSION_F1
extern void *D_0023AB68[];
extern void *D_0023AB6C[];
extern Vec4f *D_0023AB70[];
extern void (*D_006D6230[])(Thing *t);
extern KnockDef D_006D62D8[];
extern EnemySet gEnemySets[];

void Enemy_DecayKnockDown(Thing *t);
s32 GammaHunter_TakeHit(Thing *t);
void GammaHunter_SetStepTimers(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 se);
void GammaHunter_UpdateWaterFloor(Thing *t);
void GammaHunter_ApplyRootMotion(Thing *t);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks);
s32 is_session_submode_1_or_2(void);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void GammaHunter_RestartMotion(DrawObjFull *o);
void construct_actor_attached_type32_effect_unless_definition_excludes_candidate(Thing *t, s8 n);

void GammaHunter_Update(Thing *t);
void GammaHunter_Init(Thing *t);
#endif

#endif

#endif
