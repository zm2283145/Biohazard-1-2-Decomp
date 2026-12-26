/* BOTH GAMES | include > game_enemies_common_update_decls.h */
#ifndef GAME_ENEMIES_COMMON_UPDATE_DECLS_H
#define GAME_ENEMIES_COMMON_UPDATE_DECLS_H

#include "common.h"
#include "actor_f2.h"
#include "actord.h"
#include "enemy.h"

void Actor_TriggerOnMotionFrame(s32 frame, ActorD *a, s32 bit, f32 speed);
extern u8 D_00737A90[];
void EnemySet_ClearFollowFlag(EnemySet *set);
void Enemy_CountKillForPlayer(ActorD *rec, s32 a, s32 b, s32 c, s32 d, s32 e);
s32 Enemy_FollowPendingTargetF2(ActorD *a);
void Enemy_MoveAllOntoFloor(void);
void Enemy_SetFullColour(ActorF2 *a);
s32 choose_random_predicate_admitted_u16_from_ffff_terminated_list_candidate(Thing *t, u16 *list);
void Enemy_ClearHiddenStep(Thing *t, s32 flag);
void store_shared_control_byte_by_low8_index_candidate(u8 index, u8 value);

extern u8 D_0076061A[];

#endif
