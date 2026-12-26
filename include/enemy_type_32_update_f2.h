/* FILE 2 ONLY | include > enemy_type_32_update_f2.h */
#ifndef ENEMY_TYPE_32_UPDATE_F2_H
#define ENEMY_TYPE_32_UPDATE_F2_H

#include "common.h"
#include "actor_f2.h"
#include "row_views_f2.h"

extern u16 gOptionsRoom[];
extern void (*D_0071C3E0[])(ActorF2 *);

void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Thing_UpdateTargetRelation();
void Enemy_DecayKnockDown();
u8 Enemy32_TakeHit();
void Enemy_RollStepTimer();
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
void Char_RotatedDisplacement();
void enqueue_work_pointer_with_tags2_7();
void send_once_actor_event_from_four_scenario_tables_candidate();

void Enemy32_Update(ActorF2 *o);

#endif
