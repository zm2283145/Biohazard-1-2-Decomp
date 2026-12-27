/* FILE 2 ONLY | include > enemy_type_18_start_and_update_f2.h */
#ifndef ENEMY_TYPE_18_START_AND_UPDATE_F2_H
#define ENEMY_TYPE_18_START_AND_UPDATE_F2_H

#include "common.h"
#include "enemy_dives_and_shapes_f2.h"
#include "game.h"

extern s32 D_00720940[];
extern s32 D_007209F0[];
extern BodySphere *D_00720A40[];
extern BodySphere *D_00720A44[];
extern BodySphere *D_00720A4C[];
extern void (*D_00720110[])();
extern u8 D_007201E8[];
extern EnemyRowByte gEnemySetsDead[];
extern u8 gFrameStep;

void Enemy_ChangeShape(ActorF2 *o, u8 shape);
void Enemy18_SetStepTimer();
s8 Boss_NearestMarkerLine();
void Thing_UpdateTargetRelation();
u8 Enemy_OnHit();
void f2_func_0065B4E0();
void enqueue_work_pointer_with_tags2_7();
void Enemy_RunKnockbacks();
void Actor_RestartMotion();
void Enemy18_TiltToFloor();
void Enemy18_MoveByMotion();
s32 get_first_room_owner();
void EvFlag_PutAsOurs();
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);

void Enemy18_Init(ActorF2 *o);
void Enemy18_Update(ActorF2 *o);

#endif
