#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > enemy_room_update.h */
#ifndef ENEMY_ROOM_UPDATE_H
#define ENEMY_ROOM_UPDATE_H

/* Placement copies a frame handler into the new enemy according to its update slot. */
#include "enemy_step.h"
#include "room_model_task.h"
void AlphaHunter_Update(Thing *t);
#ifdef VERSION_F1
#include "giant_bee.h"
#include "enemy_splash.h"
#include "low_detail_zombie.h"
#include "room_variant_step.h"

void start_motion_0x64_then_advance(Thing *t);
void Licker_Update(Thing *t);
void Zombie_Update(Thing *t);
void Dog_Update(Thing *t);
void Enemy_RunActionByParity(Thing *t);
void GiantSpider_Update(Thing *t);
void Moth_Update(Enemy *t);
void Caterpillar_Update(Thing *t);
void Crowd_Update(Thing *t);
void QueenLeech_Update(Thing *t);
void RegisLicker_Update(Thing *t);
void Neptune_Update(Thing *t);
void Leechman_Update(Thing *t);
void func_00655B10(Thing *t);
void Enemy30_Update(Thing *t);
void Scissortail_Update(Thing *t);
void Cocoon_Update(DrawObjFull *o);
void Thanatos_Update(Thing *t);
void SlidingModel_Run(Thing *t);
void TentacleTip_Update(Thing *t);
void RustedRods_Update(Thing *t);
void Enemy58_Update(Thing *t);
void SeveredArms_Update(Thing *t);
void tick_actor_6ffca0_saved_pose_primary(Thing *t);
#else
#include "actord.h"
#include "actor_f2.h"

void run_enemy_action_handler(Thing *t);
void func_0060FFA0(ActorD *a);
void func_005F8070(Thing *t);
void Zombie_Update(Thing *t);
void Dog_Update(Thing *t);
void Enemy_RunActionByParity(Thing *t);
void Crow_UpdateF2();
void GiantBee_Update(Thing *t);
void func_006ACB10(Thing *t);
void Enemy11_Update();
void Enemy12_Update();
void Enemy_Step(Thing *t);
void Enemy_RunFrameUnhittable(Thing *t);
void func_0058B640(Thing *t);
void Enemy18_Update();
void QueenLeech_Update(Thing *t);
void RegisLicker_Update(Thing *t);
void GammaHunter_UpdateF2();
void func_00666FE0(Thing *t);
void update_actor_frame(ActorD *a);
void Enemy32_Update();
void Caterpillar_UpdateF2();
void Enemy_RunFrameByAction(Thing *t);
void Enemy35_Update();
void Scissortail_Update(Thing *t);
void Enemy41_UpdateB();
void Thanatos_Update(Thing *t);
void Enemy44_Update();
void Enemy45_Update();
void Enemy_RunFrameFlagged(Thing *t);
void Enemy48_Update();
void Enemy49_Update();
void Enemy_RunActionTableAndTell(Thing *t);
void TentacleTip_Update(Thing *t);
void RustedRods_Update(Thing *t);
void Enemy_RunFrameByActionWithMessage(ActorF2 *a);
void Enemy_RunActionAndRestorePos(Thing *t);
void SeveredArms_Update(Thing *t);
void tick_actor_6ffca0_saved_pose_primary(Thing *t);
void Enemy_RunFrameSavingPlace(ActorF2 *a);
void Actor_UpdateByTable(Thing *t);
#endif

#endif

#else
#ifndef ENEMY_ROOM_UPDATE_H
#define ENEMY_ROOM_UPDATE_H

/* Placement copies a frame handler into the new enemy according to its update slot. */
#include "enemy_step.h"
#include "room_model_task.h"
#ifdef VERSION_F1
#include "giant_bee.h"
#include "enemy_splash.h"
#include "low_detail_zombie.h"
#include "room_variant_step.h"

void initialize_model_work_bank_motion64_then_advance_unit_step_candidate(Thing *t);
void dispatch_actor_61c3e0_root_with_surface_modes_and_collision_admission_candidate(Thing *t);
void Zombie_Update(Thing *t);
void Dog_Update(Thing *t);
void Enemy_RunActionByParity(Thing *t);
void update_actor_6cf0c0_alignment_contacts_state_and_root_motion_candidate(Thing *t);
void Moth_Update(Thing *t);
void Caterpillar_Update(Thing *t);
void Crowd_Update(Thing *t);
void QueenLeech_Update(Thing *t);
void RegisLicker_Update(Thing *t);
void AlphaHunter_Update(Thing *t);
void Neptune_Update(Thing *t);
void Leechman_Update(Thing *t);
void GMutant_Update(Thing *t);
void tick_enemy_updated_by_action(Thing *t);
void update_aligned_actor(Thing *t);
void dispatch_five_linked_actor_visibility_sequence_states(DrawObjFull *o);
void Thanatos_Update(Thing *t);
void SlidingModel_Run(Thing *t);
void TentacleTip_Update(Thing *t);
void RustedRods_Update(Thing *t);
void update_actor_6d75d0_response_state(Thing *t);
void SeveredArms_Update(Thing *t);
void tick_actor_6ffca0_saved_pose_primary(Thing *t);
#else
#include "actord.h"
#include "actor_f2.h"

void run_enemy_action_handler(Thing *t);
void func_0060FFA0(ActorD *a);
void func_005F8070(Thing *t);
void Zombie_Update(Thing *t);
void Dog_Update(Thing *t);
void Enemy_RunActionByParity(Thing *t);
void func_005B5760(Thing *t);
void func_006A58C0(Thing *t);
void func_006ACB10(Thing *t);
void func_0060FB40(Thing *t);
void func_00569650(Thing *t);
void func_00561940(Thing *t);
void Enemy_RunFrameUnhittable(Thing *t);
void func_0058B640(Thing *t);
void func_006541C0(Thing *t);
void QueenLeech_Update(Thing *t);
void RegisLicker_Update(Thing *t);
void AlphaHunter_Update(Thing *t);
void func_0057E750(Thing *t);
void GMutant_Update(Thing *t);
void update_actor_frame(ActorD *a);
void func_005D4540(Thing *t);
void func_006985B0(Thing *t);
void Enemy_RunFrameByAction(Thing *t);
void func_00579560(Thing *t);
void func_00629A80(Thing *t);
void func_00703AB0(Thing *t);
void func_006CE5B0(Thing *t);
void func_0070B4E0(Thing *t);
void func_005E4B60(Thing *t);
void Enemy_RunFrameFlagged(Thing *t);
void func_006F0950(Thing *t);
void func_006F2B70(Thing *t);
void Enemy_RunActionTableAndTell(Thing *t);
void TentacleTip_Update(Thing *t);
void RustedRods_Update(Thing *t);
void Enemy_RunFrameByActionWithMessage(ActorF2 *a);
void Enemy_RunActionAndRestorePos(Thing *t);
void SeveredArms_Update(Thing *t);
void tick_actor_6ffca0_saved_pose_primary(Thing *t);
void Enemy_RunFrameSavingPlace(ActorF2 *a);
void func_00653730(Thing *t);
#endif

#endif

#endif
