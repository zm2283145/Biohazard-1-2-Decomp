#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > player_3_decls.h */
#ifndef PLAYER_3_DECLS_H
#define PLAYER_3_DECLS_H

#include "common.h"
#include "actor_step.h"
#include "game_items_types.h"
#include "model.h"

extern u8 D_006DC328[];
s32 Char_TakeMotionChange(DrawObjFull *o);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void Char_SetStopStatus(DrawObjFull *o);
void Npc_TakePartnerThroughDoor(DrawObjFull *o);
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 sample_whole_node_tree_tail_adapter(FlBone *anim, f32 frame);
void Char_CopyMotionTrackBones(DrawObjFull *o, u16 layer);
s32 flBlendMotionEx(FlBone *anim, FlBone *other, u16 layer, f32 w, f32 inv);
void Actor_RunMotionEvents(DrawObjFull *o, f32 speed);
f32 interpolate_key_pairs_and_mark_end(KeyPair *k, s32 t, s32 n, s32 *end);
void Enemy_PlayEitherSoundAtFrame(s32 frame, Thing *t, s32 sound2, s32 sound,
s32 alt, f32 speed);
s32 Enemy_SetAttackAtFrame(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range,
f32 speed);
void Partner_SetGoal(DrawObjFull *o, u16 a);
extern f32 D_006E6C50[];
s32 Char_PickPlayerToHelp(DrawObjFull *o);
extern DrawObjFull *gNpcList;
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
extern u8 gGameOwnCharOut[];
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what);
void get_angles_between_characters(DrawObjFull *o, DrawObjFull *p, s16 *ang);
void Char_TidyItems(DrawObjFull *o);
extern FaceMotionSlot D_0070F7B0[];
extern FaceMotionTarget D_0070F770[];
extern FaceMotionBank D_0070F670[];
extern u8 D_0023BDF8[4];
void Session_SendMessage(s32 kind, void *buf, s32 a, s32 size);
#ifdef VERSION_F2
/* match: declared here as the original's caller saw it. */
s32 MotionSet_FindMotion();
#endif
typedef struct {
    u8 used;
    u8 kind;
    u8 pad2[2];
    s16 id;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
} RoomActor;
typedef struct {
    s8 mult;
    s8 weight;
} WaitRow;
extern RoomActor gRoomEntityRegistry[0x40];
extern WaitRow D_0023B0D0[4];

#endif
#else
/* BOTH GAMES | include > player_3_decls.h */
#ifndef PLAYER_3_DECLS_H
#define PLAYER_3_DECLS_H

#include "common.h"
#include "actor_step.h"
#include "game_items_types.h"
#include "model.h"

extern u8 D_006DC328[];
s32 Char_TakeMotionChange(DrawObjFull *o);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void Char_SetStopStatus(DrawObjFull *o);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o);
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 sample_whole_node_tree_tail_adapter(FlBone *anim, f32 frame);
void Char_CopyMotionTrackBones(DrawObjFull *o, u16 layer);
s32 flBlendMotionEx(FlBone *anim, FlBone *other, u16 layer, f32 w, f32 inv);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
f32 evaluate_float_time_pairs_linear_and_mark_end_candidate(KeyPair *k, s32 t, s32 n, s32 *end);
void Enemy_PlayEitherSoundAtFrame(s32 frame, Thing *t, s32 sound2, s32 sound,
s32 alt, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range,
f32 speed);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *o, u16 a);
extern f32 D_006E6C50[];
s32 Char_PickPlayerToHelp(DrawObjFull *o);
extern DrawObjFull *gNpcList;
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
extern u8 D_0048C007[];
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
void func_00346DE0(DrawObjFull *o, DrawObjFull *p, s16 *ang);
void Char_TidyItems(DrawObjFull *o);
extern FaceMotionSlot D_0070F7B0[];
extern FaceMotionTarget D_0070F770[];
extern FaceMotionBank D_0070F670[];
extern u8 D_0023BDF8[4];
void func_001AF000(s32 kind, void *buf, s32 a, s32 size);
#ifdef VERSION_F2
s32 func_0055F9D0(DrawObjFull *o, s32 m, s32 x);
#endif
typedef struct {
    u8 used;
    u8 kind;
    u8 pad2[2];
    s16 id;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
} RoomActor;
typedef struct {
    s8 mult;
    s8 weight;
} WaitRow;
extern RoomActor gRoomEntityRegistry[0x40];
extern WaitRow D_0023B0D0[4];

#endif
#endif
