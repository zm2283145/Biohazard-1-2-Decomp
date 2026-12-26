/* FILE 2 ONLY | include > char_swept_push_and_door_steps_f2.h */
#ifndef CHAR_SWEPT_PUSH_AND_DOOR_STEPS_F2_H
#define CHAR_SWEPT_PUSH_AND_DOOR_STEPS_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "motion_ref.h"
#include "row_views_f2.h"
#include "effect.h"

/* The motions of a kind of weapon, by the character's condition. */
typedef struct {
    s16 id[16];
} WeaponMotionIds;

extern f32 D_00239CB0;
extern u8 gOptionsHalfRate[];
extern WeaponRowKind D_006E5945[];
extern RoomObjRec gRoomObjects[];
extern MotRef D_00718ED0[];
extern const char D_00752B48[];
extern const char D_00752B58[];
extern const char D_00752E40[];
extern const char D_00752E80[];
extern const char D_00752F60[];
extern u32 D_004912B8[];
extern MotRef D_0071DEA8[];
extern MotRef D_0071DEB0[];
extern MotRef D_0071DF20[];
extern MotRef D_0071DF28[];
extern MotRef D_0071DC58[];
extern MotRef D_0071DC78[];
extern u16 D_007329F0[];
extern WeaponMotionIds D_006F17B2[];
extern WeaponMotionIds D_006F17BA[];

u16 random_number(s32 n);
s32 is_session_submode_1_or_2();
s32 Char_TakeMotionChange();
void Char_SaveStart();
void serialize_actor_state_message_candidate();
void or_primary_animation_track_flags_82();
void Char_StartMotionRef(DrawObjFull *o, f32 a, f32 b, MotRef *m);
f32 Coll_GetFloorHeight();
s32 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 is_locally_controlled_actor();
void Char_StartMotion(DrawObjFull *, s16, f32, f32);
void set_resource_instance_high_flag(u8 i, s8 on);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, u8 kind, u8 item);
void *Char_Get(u8 type, u8 n);
void request_random_actor_sound_variant(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate();
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
void Actor_StartDoorModelProgram();
void Grid_ReleasePusher();
s32 printf(const char *fmt, ...);
void func_0068AA90(u8 idx, u8 bit);
f32 func_0068B270(u8 idx);
s32 is_session_up();
void func_005A5000(DrawObjFull *o, MotRef *ref, f32 b, f32 c, s32 a);

void Char_StepSweptOff(DrawObjFull *o);
void send_object_action4_play_descriptor21d(DrawObjFull *o);
void finish_shared_room_object_descriptor21b(DrawObjFull *o);
void Char_StepHitByOwnDoor(DrawObjFull *o);
void Char_StepGoIntoHiding(DrawObjFull *o);
void Char_StepClimbOffRoomModel(DrawObjFull *o);
void Char_StartWeaponKindMotion(DrawObjFull *o, s32 how);
void Char_KeepOffWallAhead(DrawObjFull *o);
u8 Char_FindSideOfRoomModel(DrawObjFull *o, s16 side);

#endif
