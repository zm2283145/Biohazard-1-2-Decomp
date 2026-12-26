/* FILE 2 ONLY | include > char_death_and_door_walk_f2.h */
#ifndef CHAR_DEATH_AND_DOOR_WALK_F2_H
#define CHAR_DEATH_AND_DOOR_WALK_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "motion_ref.h"
#include "effect.h"

extern RoomObjRec gRoomObjects[];
extern MotRef D_0071DE98[];

s32 Char_CheckZonesAndIdle();
void ItemSlot_PutAway(u8 slot);
s32 is_session_submode_1_or_2();
s32 Char_TakeMotionChange();
void Char_SaveStart();
void serialize_actor_state_message_candidate();
void or_primary_animation_track_flags_82();
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m);
s32 is_session_offline();
void restore_actor_by_mode();
s32 is_locally_controlled_actor();
s32 Char_DropHeldItems();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);
void Char_StepCollapse();
void Char_StepTerminalMotion();
void enter_zero_health_action_four_and_publish_authority_event_zero_once_candidate();
void Char_StepDeathFall();
void enter_zero_health_stop_then_tick_animation_with_root_delta_cleared_candidate();
void Char_RemoveFromPlayA();
void Char_RemoveFromPlayB();
void Char_RemoveFromPlayQuietly();
void Char_RemoveFromPlayC();
void Char_StepLeaveGame();
void Char_StartCollapseA();
void Char_StartCollapseB();
DrawObjFull *Char_GetLinked();
u16 Char_GetNetId(DrawObjFull *o);
s32 turn_actor_yaw_to_stick_heading();
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, u8 kind, u8 item);
void ItemSlot_RemoveObj();
s32 remove_item_object_for_actor();
void Char_StepWalk();

void Char_RunDeathAction(DrawObjFull *o);
void align_scripted_target_wait_then_move(DrawObjFull *o);
void validate_room_object_play_descriptor21c(DrawObjFull *o);
s32 Char_CheckShoulderedStep(DrawObjFull *o);
s32 Char_CheckTakeItemStep(DrawObjFull *o);
DrawObjFull *Char_TakeIfNearer(DrawObjFull *o, DrawObjFull *p, f32 *best, s32 how);

#endif
