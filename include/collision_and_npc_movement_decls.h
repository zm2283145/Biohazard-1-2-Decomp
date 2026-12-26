/* BOTH GAMES | include > collision_and_npc_movement_decls.h */
#ifndef COLLISION_AND_NPC_MOVEMENT_DECLS_H
#define COLLISION_AND_NPC_MOVEMENT_DECLS_H

#include "common.h"
#include "pose_anchor_tasks.h"
#include "zone.h"

/* The head every character and thing shares. */
typedef struct {
    s8 active;
    s8 visible;
    u8 type;            /* 0x2: 0 a player, 2 an enemy */
    u8 unk3[0x141 - 0x3];
    u8 unk141;          /* 0x141: (a state) */
    u8 unk142;
    u8 unk143;          /* 0x143: flags */
} HitHead;

s32 admit_collision_proxy_by_actor_class_policy_and_local_identity_candidate(Zone *z, DrawObjFull *o);
void tick_FB7_two_point_approach_using_substate_six_candidate(DrawObjFull *o);
void Npc_WayFaceGoalThenAwaitButton(DrawObjFull *o);
void tick_FB7_four_substate_F_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o);
void tick_FB7_five_substate_10_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o);
void tick_FB7_six_interaction_request_and_substate_completion_candidate(DrawObjFull *o);
void tick_FB7_seven_reverse_point_approach_then_face_away_candidate(DrawObjFull *o);
void tick_FB7_eight_action_one_48_or_49_with_command_halfword_candidate(DrawObjFull *o);
void tick_FB7_nine_enter_action_two_and_acknowledge_dispatch_phase_candidate(DrawObjFull *o);
void tick_FB7_ten_action_two_refresh_then_wait_for_substate_one_candidate(DrawObjFull *o);
void tick_FB7_eleven_action_two_substate_seven_until_return_to_action_one_candidate(DrawObjFull *o);
void tick_FB7_twelve_or_fourteen_repeated_target_action_two_sequence_candidate(DrawObjFull *o);
void tick_FB7_thirteen_align_explicit_command_yaw_and_clear_acknowledgement_candidate(DrawObjFull *o);
void tick_FB7_fifteen_classify_command_yaw_then_point_steer_substate_six_candidate(DrawObjFull *o);
/* Char_MapFrameToMotion and Char_GetMotionEndFrame are declared as the game's code for Char_GetStrideFrame was built:
   the motion first as a u16, then an s32 (the definitions in player code take them the other way round). With the
   definitions' forms Char_GetStrideFrame is 205 instructions against 204. */
f32 Char_MapFrameToMotion(DrawObjFull *o, u16 id, s32 c);
f32 Char_GetMotionEndFrame(DrawObjFull *o, u16 id, s32 c);
void Hit_RollReactionFlag(HitHead *o, void *hit);
void Hit_ChangeReaction3To9(HitHead *o);

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);

void func_003404F0(f32 *out, const f32 *a, const f32 *b);


extern Vec3 D_006D5490;

s32 Segment_IsNearPoint(f32 r, const f32 *a, const f32 *b, const f32 *p, f32 *unused);

#endif
