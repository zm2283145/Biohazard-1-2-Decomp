/* FILE 2 ONLY | include > enemy_type_32_wait_and_appear_f2.h */
#ifndef ENEMY_TYPE_32_WAIT_AND_APPEAR_F2_H
#define ENEMY_TYPE_32_WAIT_AND_APPEAR_F2_H

#include "common.h"
#include "game.h"
#include "enemy_f2_steps.h"
#include "actord.h"
#include "row_views_f2.h"

/* A spot, as far as which way one faces there. */
typedef struct {
    s16 turn;
    u8 unk2[14];
} PerchTurn;

extern u8 gFrameStep;
extern u32 gEventFlags[];
extern SpeedRow gEnemySpeeds[];
extern EnemyRowByte D_0071A05A[];
extern SpeedRow gEnemySpeedsColumn1[];
extern EnemyRowByte D_0071A052[];
extern Vec3 D_0071C4B0[];    /* by its number: the spot it faces */
extern PerchTurn D_007530B2[];

void request_spatial_actor_sound_bank12();
void EvFlag_PutAsOurs(s32 id, s32 on);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Enemy_ForgetTargets();
void Actor_ChangeMotionSlow(ActorD *, s32, f32);
s32 func_005DA710();
s8 Nav_NextPoint();
void Enemy32_ChooseNextAction();
s16 func_00346C50();
s16 S16_ClampAbs(s16 v, s16 lim);
void Actor_SetAction();
s8 Enemy32_CheckWallAhead(ActorF2 *o, s32 a, f32 far);
void activate_actor_animation_track_banks();
void attach_contact_descriptor_from_three_banks_to_owner_packet();
s32 test_registry_entity_owned_by_current_local_actor();

void Enemy32_StepLeaveAtSpot(ActorF2 *o);
void Enemy32_StepLieInWait(ActorF2 *o);
void Enemy32_StepLieInWaitForFlag(ActorF2 *o);
void Enemy32_StepShowItself(ActorF2 *o);

void *Char_Get();
void Enemy32_StepAppearAtSpot(ActorF2 *o);

#endif
