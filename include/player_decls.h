#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > player_decls.h */
#ifndef PLAYER_DECLS_H
#define PLAYER_DECLS_H

#include "common.h"
#include "model.h"
#include "npc.h"

extern Thing gEnemyPool[50];
extern f32 D_00239DC8; /* the % at which the virus is full */
extern Npc gNpcPool[];
extern f32 gCameraTarget[3]; /* what it looks at */
extern s16 gRoomItemCount[][0x1E]; /* per item: (+0) ... */
extern s8 D_00389694[];
extern s16 *D_006E72E0[]; /* by the action's kind: [condition * 5 + heavy] */
extern s16 *D_006E7690[]; /* (the same while 0xBA0 & 0x2000) */
Thing *Char_FindThingInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
void flCalcTransSISub(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s16 Angle_GetTurnStep();
void Char_MoveCollSphere(DrawObjFull *o);
u16 func_005445D0(f32 *p);
s32 Char_PoisonGivesOffEffect(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
s32 Char_HandleJointRequest(DrawObjFull *o);
void Command_UpdateEndFlags(DrawObjFull *o);
void func_005C41A0(DrawObjFull *o);
s32 Grid_ShortenSegment(const f32 *from,
const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void dispatch_first_proxy_outside_polygon(f32 *pos, void *o, u8 a);
s32 ready_held_item_use(DrawObjFull *o);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o);
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Player_PutAwayHandItem(DrawObjFull *o);
s32 override_hit_reaction(DrawObjFull *o);
DrawObjFull *func_00634C00(s32 i);
u8 classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate(DrawObjFull *o);
f32 Char_MapFrameToMotion(DrawObjFull *o, s32 id, u16 which);
f32 Char_GetStrideFrame(DrawObjFull *o, u16 motion);
void Char_TakeStepMove(DrawObjFull *o);
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
void start_motion_with_second_motion(DrawObjFull *o, s16 id, s16 id2,
f32 w);
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o,
f32 speed, f32 w);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
void Char_FindFloor(Actor *o, f32 *p, s32 want);
void Char_Breathe(DrawObjFull *o, f32 s);
#ifdef VERSION_F2
extern u32 D_00728520[];
extern f32 D_00728480[];
void Char_EnterDownOrDead(DrawObjFull *o, s32 a);
void func_7DC7A0(DrawObjFull *o);
#endif
#ifdef VERSION_F2
extern u16 D_0038AE12[];
#endif
#ifdef VERSION_F2
Thing *Char_FindThingInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
#endif
typedef struct {
    u16 bones;
    u16 flags;
    s16 aim;
    s16 pos;
    s16 reach;
    s16 ofs;
    s16 lim;
    s16 decay;
    s16 pull;
} EyeDef;
typedef struct {
    u8 unk0[4];
    f32 crit;
    u8 unk8[0x44 - 8];
} WeaponDef;
typedef struct {
    s32 corner[4][2];
    s32 top;
    s32 bottom;
} PickShape;
typedef struct {
    u8 heavy;
    u8 unk1;
    u8 unk2[0x42];
} WeaponTurn;
typedef struct {
    s8 active;
    u8 unk1[7];
    u8 state;
    u8 unk9[3];
    s16 timer;
    u8 unkE[0x28 - 0xE];
    DrawObjFull *owner;
} HandTask;
extern EyeDef D_006DB6E0[];
extern WeaponDef D_006E5948[];
extern PickShape D_006EF080[];
extern WeaponTurn D_006E5944[];
void Task_HideTakenItem(HandTask *t);

#ifdef VERSION_F2
/* File 2's own versions of three helpers Player_Step calls (two still assembly). */
void func_005C8A00(DrawObjFull *o);
void func_00638EE0(DrawObjFull *o);
#endif

#endif

#else
/* BOTH GAMES | include > player_decls.h */
#ifndef PLAYER_DECLS_H
#define PLAYER_DECLS_H

#include "common.h"
#include "model.h"
#include "npc.h"

extern Thing gEnemyPool[50];
extern f32 D_00239DC8; /* the % at which the virus is full */
extern Npc gNpcPool[];
extern f32 gCameraTarget[3]; /* what it looks at */
extern s16 gRoomItemCount[][0x1E]; /* per item: (+0) ... */
extern s8 D_00389694[];
extern s16 *D_006E72E0[]; /* by the action's kind: [condition * 5 + heavy] */
extern s16 *D_006E7690[]; /* (the same while 0xBA0 & 0x2000) */
Thing *Char_FindThingInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
void flCalcTransSISub(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s16 Angle_GetTurnStep();
void Char_MoveCollSphere(DrawObjFull *o);
u16 func_005445D0(f32 *p);
s32 admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
s32 Char_HandleJointRequest(DrawObjFull *o);
void Command_UpdateEndFlags(DrawObjFull *o);
void func_005C41A0(DrawObjFull *o);
s32 Grid_ShortenSegment(const f32 *from,
const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void dispatch_first_proxy_outside_polygon(f32 *pos, void *o, u8 a);
s32 ready_held_item_use(DrawObjFull *o);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o);
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Player_PutAwayHandItem(DrawObjFull *o);
s32 override_hit_reaction(DrawObjFull *o);
DrawObjFull *func_00634C00(s32 i);
u8 classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate(DrawObjFull *o);
f32 Char_MapFrameToMotion(DrawObjFull *o, s32 id, u16 which);
f32 Char_GetStrideFrame(DrawObjFull *o, u16 motion);
void Char_TakeStepMove(DrawObjFull *o);
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
void select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate(DrawObjFull *o, s16 id, s16 id2,
f32 w);
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o,
f32 speed, f32 w);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
void Char_FindFloor(Actor *o, f32 *p, s32 want);
void Char_Breathe(DrawObjFull *o, f32 s);
#ifdef VERSION_F2
extern u32 D_00728520[];
extern f32 D_00728480[];
void func_00633540(DrawObjFull *o, s32 a);
void func_7DC7A0(DrawObjFull *o);
#endif
#ifdef VERSION_F2
extern u16 D_0038AE12[];
#endif
#ifdef VERSION_F2
Thing *Char_FindThingInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
#endif
typedef struct {
    u16 bones;
    u16 flags;
    s16 aim;
    s16 pos;
    s16 reach;
    s16 ofs;
    s16 lim;
    s16 decay;
    s16 pull;
} EyeDef;
typedef struct {
    u8 unk0[4];
    f32 crit;
    u8 unk8[0x44 - 8];
} WeaponDef;
typedef struct {
    s32 corner[4][2];
    s32 top;
    s32 bottom;
} PickShape;
typedef struct {
    u8 heavy;
    u8 unk1;
    u8 unk2[0x42];
} WeaponTurn;
typedef struct {
    s8 active;
    u8 unk1[7];
    u8 state;
    u8 unk9[3];
    s16 timer;
    u8 unkE[0x28 - 0xE];
    DrawObjFull *owner;
} HandTask;
extern EyeDef D_006DB6E0[];
extern WeaponDef D_006E5948[];
extern PickShape D_006EF080[];
extern WeaponTurn D_006E5944[];
void Task_HideTakenItem(HandTask *t);

#ifdef VERSION_F2
/* File 2's own versions of three helpers Player_Step calls (two still assembly). */
void func_005C8A00(DrawObjFull *o);
void func_00638EE0(DrawObjFull *o);
#endif

#endif

#endif
