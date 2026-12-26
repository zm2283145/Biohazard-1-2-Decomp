/* FILE 2 ONLY | include > type_45_go_through_door_f2.h */
#ifndef TYPE_45_GO_THROUGH_DOOR_F2_H
#define TYPE_45_GO_THROUGH_DOOR_F2_H

#include "common.h"
#include "options.h"
#include "game.h"
#include "world_state.h"
#include "vu0.h"
#include "job.h"
#include "npc.h"
#include "enemy_f2_steps.h"
#include "object.h"
#include "item.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"
#include "zone.h"
#include "clearbytes.h"
#include "game_player_types.h"

extern Vec3 D_0071CD50;

void Enemy45_SetStep();
void func_003404F0();
void Enemy45_GoOnWithMotion();
void Thing_RotateVector();
void Zone_Trigger(f32, f32 *, DrawObjFull *, s32);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *a, u8 *b, u8 *c);
void Enemy45_GoIdle();

void Enemy45_GoThroughDoor(ActorF2 *o);

#endif
