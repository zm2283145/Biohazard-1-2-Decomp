#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_not_sorted_yet_decls.h */
#ifndef GAME_NOT_SORTED_YET_DECLS_H
#define GAME_NOT_SORTED_YET_DECLS_H

#include "common.h"
#include "character.h"
#include "effect.h"

f32 Camera_FovFromZoom(f32 lens);
void Effect_Spawn41AtActor(DrawObjFull *o);
void MotionEvents_Set3(DrawObjFull *o, f32 speed);
void MotionEvents_Set4(DrawObjFull *o, f32 speed);
void MotionEvents_Set9(DrawObjFull *o, f32 speed);
void Task_KeepItemInHand(u8*);
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item);
void create_random_surface_mark(DrawObjFull *o);
void Player_PutAwayHandItem(DrawObjFull *o);
void Player_UpdateGunElevation(DrawObjFull *o, s32 a);
void Effect_NewPoisonEffect(DrawObjFull *o);
s32 Char_TiltToGround(DrawObjFull *o);
s32 Char_FindAimTarget(DrawObjFull *o, f32 range);
s32 Polygon_ContainsPointInt();
s32 Grid_IsAtPushSide(Character *o, u8 item);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void Effect_SpawnRoom14Followers(void);
void Session_SendMessage(s32 type, void *msg, s32 a, s32 b);
s32 Enemy_IsRunByThisMachine(Thing *t);
void Model_SetPartRotation(DrawObjFull *t, u8 arg, s16 *k);
void flQuatMul(const f32 *a, const f32 *b, f32 *out);
s32 get_first_room_owner(s32 room);
void Enemy_EnterAction(Thing *t, s32 act, s32 step);
s32 Effect_Free(Obj250L *p);
s32 classify_timed_claim_slot_against_local(s32 slot);
void clear_push_walls(void);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 Claim_WhoHolds(s32 slot, s32 owner);
void Char_TidyItems(DrawObjFull *o);
void Char_ConsumeItemById(DrawObjFull *o, u16 item);
s32 Effect_SamplePartPose(Obj250L *p, void *part, s32 id);
void start_pad0_vibration(s32 pattern);
void Effect_SpawnUnderOwnerPeriodically(Obj250L *p);
s32 single_actor_special_reason_or_slot_flag(DrawObjFull *o);
void get_angles_between_bones();

#endif
#else
/* BOTH GAMES | include > game_not_sorted_yet_decls.h */
#ifndef GAME_NOT_SORTED_YET_DECLS_H
#define GAME_NOT_SORTED_YET_DECLS_H

#include "common.h"
#include "character.h"
#include "effect.h"

f32 func_00590AE0(f32 lens);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);
void dispatch_ce_three_motion_indexed_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_four_motion_indexed_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_nine_motion_indexed_surface(DrawObjFull *o, f32 speed);
void Task_KeepItemInHand(u8*);
void Shot_Fire(DrawObjFull *o, Mat44 *m, f32 *pos, u8 item);
void create_random_surface_mark(DrawObjFull *o);
void Player_PutAwayHandItem(DrawObjFull *o);
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 a);
void construct_context_attached_type15_effect_with_random_counter_candidate(DrawObjFull *o);
s32 Char_TiltToGround(DrawObjFull *o);
s32 Char_FindAimTarget(DrawObjFull *o, f32 range);
s32 Polygon_ContainsPointInt();
s32 RoomObj_IsAtPushSide(Character *o, u8 item);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void spawn_seven_parentless_follow_work_variants_in_scenario1_room14(void);
void func_001AF000(s32 type, void *msg, s32 a, s32 b);
s32 Enemy_IsRunByThisMachine(Thing *t);
void compose_actor_model_node_basis_from_signed16_angle_triple_candidate(DrawObjFull *t, u8 arg, s16 *k);
void flQuatMul(const f32 *a, const f32 *b, f32 *out);
s32 get_first_room_owner(s32 room);
void Enemy_EnterState(Thing *t, s32 act, s32 step);
s32 Effect_Free(Obj250L *p);
s32 classify_timed_claim_slot_against_local(s32 slot);
void clear_push_walls(void);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 classify_timed_claim_slot_with_explicit_owner_fallback(s32 slot, s32 owner);
void Char_TidyItems(DrawObjFull *o);
void destroy_first_matching_inventory_content(DrawObjFull *o, u16 item);
s32 Effect_SamplePartPose(Obj250L *p, void *part, s32 id);
void start_pad0_vibration(s32 pattern);
void Effect_SpawnUnderOwnerPeriodically(Obj250L *p);
s32 single_actor_special_reason_or_slot_flag(DrawObjFull *o);
void get_angles_between_bones();

#endif
#endif
