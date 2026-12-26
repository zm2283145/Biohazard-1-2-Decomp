/* FILE 2 ONLY | include > walk_through_door_steps_f2.h */
#ifndef WALK_THROUGH_DOOR_STEPS_F2_H
#define WALK_THROUGH_DOOR_STEPS_F2_H

#include "row_views_f2.h"
#include "char_step_helpers_f2.h"
#include "doormot.h"
#include "motion_ref.h"

void announce_own_player_left_room();
extern f32 D_006E78FC[];        /* the last word of each DoorMot: the frame the door opens */
void Char_SetStopStatus();
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate();
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate();
s16 func_00346C50();
void start_actor_ce8_highbyte_increase();
void Actor_StartDoorModelProgram(void *o, u8 model);
MotRef *Char_GetMotionRef();
void Char_UnpackMotionRef(DrawObjFull *, MotInfo *, MotRef *);
void Actor_StartTrackMotionSet1(DrawObjFull *, s32, u16, f32, f32);
void Char_StartColorFade();
void Char_StepWalk();
void actor_action_one_states_09_0a_0b();
void Char_UpdateFloor();
f32 flAbs(f32);
s32 Char_ProbeAhead(DrawObjFull *o, s32 a, s32 b, f32 far);

s32 Char_SlideToDoorSpot(DrawObjFull *o);
void Char_WalkThroughDoorForActions42And65(DrawObjFull *o);
void Char_WalkThroughDoorAndLeave(DrawObjFull *o);
void Char_StepWalkInFromDoor(DrawObjFull *o);
void Char_StepProbeWalkTo(DrawObjFull *o);
void Char_StepCrawlUnder(DrawObjFull *o);

#endif
