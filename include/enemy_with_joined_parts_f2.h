/* FILE 2 ONLY | include > enemy_with_joined_parts_f2.h */
#ifndef ENEMY_WITH_JOINED_PARTS_F2_H
#define ENEMY_WITH_JOINED_PARTS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "game.h"
#include "thing.h"
#include "actor_f2.h"

extern u8 gFrameStep;
extern u32 gEventFlags[];
extern u32 gGlobalFlags[];
extern void (*D_007507D0[])();    /* by action */
extern u8 D_00750840[];    /* by knockback */
extern EnemyRowShort D_0076064E[];

void Thing_UpdateTargetRelation();
u8 Enemy44_TakeHit();
void Enemy44_SetStepTimer();
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
void Char_RotatedDisplacement();
void enqueue_work_pointer_with_tags2_7();
void Enemy_RunKnockbacks();
void Enemy44_UpdateGlow();
void Enemy44_SwingSideArms();
s32 get_first_room_owner(s32 room);
void EvFlag_PutAsOurs();
void Net_ReportHit();
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed);
void attach_contact_descriptor_from_three_banks_to_owner_packet();
void Enemy44_PickMotion();
s32 func_0070FA20();
void Enemy44_ChooseStep();
s32 Enemy_TakeCachedTarget();
void func_0070DE40();
/* match: Enemy44_GetTurnTo has no prototype here, as its caller saw it */
s16 S16_ClampAbs(s16 v, s16 lim);

void Enemy44_Update(ActorF2 *o);
s32 Enemy44_CheckScriptedDeath(ActorF2 *o);
f32 Enemy44_HurtFirstPart(ActorF2 *a, s16 n);
s32 Enemy44_HurtSecondPart(ActorF2 *a, s32 all, s16 n);
void Enemy44_StepGrabMotion(ActorF2 *o);

#endif
