/* FILE 2 ONLY | include > enemy_attack_steps_f2.h */
#ifndef ENEMY_ATTACK_STEPS_F2_H
#define ENEMY_ATTACK_STEPS_F2_H

#include "common.h"
#include "enemy_f2_steps.h"
#include "common_update.h"
#include "object.h"
#include "thing.h"
#include "actord.h"
#include "vu0.h"
#include "actor_f2.h"

/* The place of an enemy set's row (0x60 bytes). */
typedef struct {
    s32 x;              /* 0x00 */
    s32 y;              /* 0x04 */
    s32 z;              /* 0x08 */
    u8 unkC[0x54];
} EnemyRowPlace;

/* An attack: action, step and two more. */
typedef struct {
    u8 v[4];
} AttackChance;

/* Where a zombie belongs and how far it may go. */
typedef struct {
    s16 x;              /* 0x00 */
    s16 unk2;
    s16 z;              /* 0x04 */
    s16 dist;           /* 0x06 */
} HomeSpot;

extern u8 gFrameStep;
extern f32 D_002492E0;
extern s32 gNavNodeCount;
extern Vec3 D_006E5548;    /* from its set's place */
extern EnemyRowPlace D_0071A040[];
extern s32 D_00249CB4[];
extern SpeedRow gEnemySpeeds[];
extern s16 D_0024B2D0;
extern u8 D_0024B2C8;
extern AttackChance D_00750090[][16];    /* by distance and chance */
extern u8 D_00750093[][16][4];
extern s16 D_24A598[4];    /* by chance: the wait */
extern u8 D_0071CD50[];
extern HomeSpot D_006E5380[];

u16 random_number(s32 n);
f32 Math_SafeSqrt(f32 x);
s8 Nav_NextPoint();
s16 S16_ClampAbs(s16 v, s16 lim);
s16 func_00346C50(const f32 *a, const f32 *b);
f32 flAbs(f32 x);
void request_spatial_actor_sound_bank12();
s32 Enemy_TakeCachedTarget();
void Enemy_EnterState();
void Dog_ChangeMotion(Thing *, s32, f32);
void attach_contact_descriptor_from_three_banks_to_owner_packet();
void Dog_ChooseNextAction();
s32 Enemy_HasTouchedCharacter();
void Enemy16_ChooseStep();
void func_0058D5F0();
s32 func_00701F00();
s16 draw_signed_byte_row_value_divide_clock(u8 row);
void Enemy45_ChooseNextStep();
s8 flGetHierarchySI();
void Nav_GetNodePos();
void Enemy45_GoOnWithMotion();
s32 Zombie_CanAttackTarget();
void Zombie_SetWait();
void Enemy_SetEventCode();
void Actor_ChangeMotionSlow(ActorD *, s32, f32);
void Enemy32_ChooseNextAction();

void Enemy16_StepHoldTarget(ActorF2 *o);
void Enemy18_PickStepByDistance(ActorF2 *o, ActorF2 *who);
void Enemy32_StepWindUpAttack(ActorF2 *o);
f32 Enemy32_SteerAlongNav(ActorF2 *o, f32 *to, s32 going);
s32 Enemy41_PickCloseAttack(ActorF2 *o);
void Enemy45_StepGoToTargetNode(ActorF2 *o);
void Dog_StepLeap(ActorF2 *o);
void Zombie_HoldSetOffset();
void Zombie_ChooseHomeAction(ActorF2 *o);

#endif
