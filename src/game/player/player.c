// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > player > player.c */
/* GAME.BIN: the characters' per-frame work: head and eye turning, looking for things in view, movement, pushing and
   floors, the hit shapes, bleeding, poison and breathing, picking up and using items, and their action handlers
   (D_006DEC90). */

#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "face_bones.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"

/* A character's skeleton: its bones by number (0x14 the neck, 0x15 the head); none when [0] is. */
#define OBJ_BONES(o) ((FlBone **)((u8 *)(o)->model + 0x820))

/* An angle in radians as the game's (0x10000 a turn), rounded. */
#define ANG(r) ((s16)(0.5f + 65536.0f * (r) / kTwoPi) & 0xFFFF)

/* An eye (or a pair of them) of a face: a chain of bones turned to look at a point ahead. */
typedef struct {
    u16 bones;          /* 0x0: D_006DB730's (first bone, end) */
    u16 flags;          /* 0x2: 1: clamp every bone, not just the first */
    s16 aim;            /* 0x4: D_006DB780: how far ahead */
    s16 pos;            /* 0x6: D_006DB790: the point, in the head's frame */
    s16 reach;          /* 0x8: D_006DB850: the head sphere's radius per bone */
    s16 ofs;            /* 0xA: D_006DB740 (-1: none) */
    s16 lim;            /* 0xC: D_006DB7D0: the turn's limits (-1: none) */
    s16 decay;          /* 0xE: D_0023ABB0 */
    s16 pull;           /* 0x10: D_006DB7C0 */
} EyeDef;

/* A capsule (a segment and its radius), as hit_cap_pk builds a matrix for. */
typedef struct {
    f32 p0[3];
    f32 p1[3];
    f32 r;
} Capsule;

/* A capsule ready for tests: the segment, its radius, direction and middle, and a sphere about
   the middle that holds it all. */
typedef struct {
    f32 p0[3];          /* 0x00 */
    f32 p1[3];          /* 0x0C */
    f32 r;              /* 0x18 */
    f32 dir[3];         /* 0x1C: p1 - p0 */
    f32 mid[3];         /* 0x28 */
    f32 bound;          /* 0x34: the sphere's radius */
} CapsuleInfo;

/* The step that moves o to to in frames frames (none when it's further than 500: it is put
   there). */
typedef struct {
    f32 v[3];
} MoveVec;

typedef struct {
    u8 unk0[4];
    f32 crit;           /* 0x4: % chance of a critical hit */
    u8 unk8[0x44 - 8];
} WeaponDef;

typedef struct {
    s32 corner[4][2];
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
} PickShape;            /* (D_006EF080's) */

/* Action 1's step tables (0x20 bytes per set in File 1, 0x18 in File 2, by Char_CheckWalk's a). */
typedef struct {
    u16 s[VER(16, 12)];          /* 1, 2 turning (left, right); 3 forward; 4, 5 turning on the spot (or
                           walking: 8 and 4); 6 running; 9 backing away (5: while aiming); 7, 8,
                           10, 11, 13, 14 turning in the other motions */
} StepSet;

typedef struct {
    s16 v[4];
} Rot4;

/* Per weapon (0x44 bytes): what it allows, and how it sits in the hand. */
typedef struct {
    u32 flags;          /* 0x00: 1 aiming, 4 its run */
    u8 unk4;
    u8 hold;            /* 0x05: how it is held (0xC: two-handed, its own way in motion 0x80) */
    u8 unk6[0xA];
    f32 ofs[2][3];      /* 0x10: in the hand (own, shared motions) */
    u16 rot[2][4];      /* 0x28: its turn in the hand (0x10000 a turn) */
    u8 unk38[0xC];
} WeaponInfo;

/* An enemy set slot as Char_Get sees it (0x60 bytes). */
typedef struct {
    u8 unk0;
    u8 thing;           /* 0x01: its thing in gEnemyPool */
    u8 unk2[0x60 - 0x2];
} SetThing;

/* unkCDD read signed: the low 7 bits a count, bit 7 doubles what reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate takes. */
#define CDD(o) (*(s8 *)&(o)->unkCDD)

/* A character's step, by its action (act[0]) and then the action's kind (act[1]): tables of
   handlers, each reached by a tail call. */
typedef void (*CharStep)(DrawObjFull *o);

typedef struct {
    u8 heavy; /* 0x00 */
    u8 unk1; /* 0x01: its turn-speed column (action 0x80) */
    u8 unk2[0x42];
} WeaponTurn;

typedef struct {
    s32 w[8];
} MotLayer32;

/* The motion layers as Char_StepWalkLayer sees them (cf. objmot_f2.c ObjLayer at 0x1E4). */
typedef struct {
    u8 unk0[0x1E4];
    f32 frame0; /* 0x1E4: the first layer's frame */
    f32 len0; /* 0x1E8: the first layer's length */
    u8 unk1EC[0x1F1 - 0x1EC];
    s8 flags0; /* 0x1F1 */
    u8 unk1F2[0x364 - 0x1F2];
    f32 frame; /* 0x364: the extra layer's frame */
    f32 len; /* 0x368: its length */
    u8 unk36C[0x4FC - 0x36C];
    f32 root[3]; /* 0x4FC */
} MotLayers;

/* Back to standing after picking up. */
#define PICKUP_DONE(o) \
    (o)->motionKind = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, 10.0f); \
    activate_actor_animation_track_banks(o)

/* The task that hides the item being taken in hand (Char_StepTakeInHand) for timer frames. */
typedef struct {
    s8 active; /* 0x00 */
    u8 unk1[7];
    u8 state; /* 0x08: 0xFF ends it */
    u8 unk9[3];
    s16 timer; /* 0x0C */
    u8 unkE[0x28 - 0xE];
    DrawObjFull *owner; /* 0x28 */
} HandTask;

typedef struct {
    s16 v[4];
} CmMotRef;

typedef struct {
    u8 unk0[8];
    s16 frame1; /* 0x8 */
    s16 frame0; /* 0xA */
} CmMotInfo;

extern Thing gEnemyPool[50];
extern u32 D_0023ACC0; /* how long it keeps looking at someone: the random part */
extern u32 D_0023ACC4; /* and the fixed part */
extern f32 D_00477EE8[3]; /* a point in the room (mode 2 looks 170 above it) */
extern s8 D_0048BF88[];
extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;
extern u16 D_00389692[];
extern u8 D_003065A8[];

/* The character's expression (its face's motion table, by kind or NPC model). */
extern u8 D_0023ABA0[8]; /* per character kind */

extern u8 D_0023ABA8[8]; /* (the zombie forms) */
extern u8 D_006DB4FF[]; /* per NPC model (from 1) */
extern s16 D_006DB6C0[][4]; /* per face: its eyes, -1 ended */
extern u16 D_006DB730[][2];
extern f32 D_006DB740[][3];
extern f32 D_006DB780[];
extern f32 D_006DB790[][3];
extern f32 D_006DB7C0[];
extern f32 D_006DB7D0[][6];
extern f32 D_006DB850[][2];
extern f32 D_0023ABB0[2];
extern s8 D_0023ABE8[8]; /* Cindy's: the four bones the pairs hang from, then the four */
extern s8 D_0023ABF0[8]; /* (her zombie form) */
extern f32 D_006DB8A0[2][3]; /* where the pairs hang, from the bones */
extern f32 D_00239E98; /* how far the first of a pair hangs */
extern f32 D_00239E9C; /* and the second */
extern void *D_006DB890[]; /* the faces' other links (by the same number) */
extern u8 D_0048BF92[];
extern u32 D_006E6C90[]; /* per character: its virus per second */
extern f32 D_006E6BF0[]; /* (NPC models, by unkBBE & 7) its rate */
extern f32 D_00239DC8; /* the % at which the virus is full */
extern u8 D_006FB3E0[][4]; /* per hit kind: its damage set, health set and stagger chance */
extern u16 D_006F9BE0[][4][8]; /* damage sets: by difficulty, eight to pick from */
extern u16
    D_006FA7E0[][4]
              [8]; /* the second set (adjust_actor_bac_progression_gauge_with_authority_modifier_and_cap_event_gates) */
extern WeaponDef D_006E5948[];
extern PickShape D_006EF080[];
extern f32 D_006E76E0[4]; /* the heights of the four ways to pick up */
extern Vec3 D_006DEC28; /* the ground samples: ahead */
extern Vec3 D_006DEC38; /* ahead to the left */
extern Vec3 D_006DEC48; /* ahead to the right */
extern Vec3 D_006DEC58; /* up */
extern StepSet gWalkStepSets[]; /* [0] on ordinary floors, [1] on kind 3 */
extern void (*D_006DEC90[])(DrawObjFull *o);
extern void (*D_006DDA80[])(DrawObjFull *o); /* the reactions */
extern void (*gActionOneStepChecks[])(DrawObjFull *o); /* action 1's steps */
extern WeaponInfo gWeapons[];
extern Npc gNpcPool[];
extern SetThing gEnemySets[];
extern f32 D_00239D84; /* (two-handed in motion 0x80) its turn */
extern f32 D_00239D88;
extern f32 D_00239D8C;
extern f32 D_00239D90; /* and place */
extern f32 D_00239D94;
extern f32 D_00239D98;
extern u8 D_0048C01D[];
extern u8 D_003AEF54[]; /* the camera cut this frame */
extern f32 gCameraTarget[3]; /* what it looks at */
extern u16 D_006DEC10[5][2]; /* (motion 0x16) the stick's sectors against the heading */
extern u16 D_006DEBF0[5][2]; /* (the others) */
extern s16 gRoomItemCount[][0x1E]; /* per item: (+0) ... */
extern void (*jtbl_006DEC90[])(DrawObjFull *o); /* per action: its step */
extern void (*jtbl_006DECD0[])(DrawObjFull *o); /* per action: after the step */
extern u8 D_0023BF14; /* the action before the step */
extern u8 D_0023BF10; /* its sub-step */
extern s16 D_0023AE70[];
extern s8 D_00389694[];
extern CharStep jtbl_006DECD0[];
extern CharStep jtbl_006DED10[];
extern WeaponTurn D_006E5944[];
extern s16 D_006E7210[][13]; /* (action 0x80) by condition */
extern s16 *D_006E72E0[]; /* by the action's kind: [condition * 5 + heavy] */
extern s16 *D_006E7690[]; /* (the same while 0xBA0 & 0x2000) */
extern s16 D_006E76C0[]; /* (0xBA0 & 0x80) by the action's kind */
extern s16 D_006E7280[][8]; /* 0x8000 | n: per character */
extern s16 D_006E7630[][8];
extern f32 D_00239DFC;
extern u16 D_006E7C10[][3]; /* the walk motions (by condition), per kind 0-2 */

extern f32 D_006E76F0[][4][6]; /* pick-up motions' frame to take the item (shared motions, condition,
                                   height) */

extern s16 D_006E77E0[]; /* the pick-up motions by height (0xC79) */
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
s16 func_00346C50(const f32 *a, const f32 *b);
Thing *Char_FindThingInView(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
void flCalcTransSISub(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
void Char_TurnHead(DrawObjFull *o, s16 *ang);
void apply_three_signed_angles_to_selected_model_node_matrix40(DrawObjFull *o, s32 bone, s16 *ang);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void Char_UpdateHeadLook(DrawObjFull *o, u8 mode);
void advance_actor_ce8_highbyte_increase_candidate(DrawObjFull *o, s32 flags);
void advance_actor_ce8_highbyte_decrease_candidate(DrawObjFull *o, s32 flags);
void *memset(void *p, s32 c, u32 n);
void Char_SaveStart(DrawObjFull *o);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
void flCalcTransSI(FlBone *b, f32 *parent);
void Face_UpdateEyes(DrawObjFull *o, u8 n);
s32 Coll_SphereCapsule(f32 *p, CapsuleInfo *c, f32 *out, f32 r);
#ifdef VERSION_F2
void func_005F7600(DrawObjFull *o);
#else
void Char_UpdateHangingBones(DrawObjFull *o);
#endif
void Char_UpdateFace(DrawObjFull *o);
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 kind);
s16 Angle_GetTurnStep();
void Char_MoveCollSphere(DrawObjFull *o);
u16 func_005445D0(f32 *p);
void Char_GetStepTo(DrawObjFull *o, f32 *to, f32 *step, u32 frames);
void Char_GetTurnStepTo(DrawObjFull *o, s16 *to, s16 *step, u32 frames);
s32 Char_TiltToGround(DrawObjFull *o);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
s32 gate_actor_health_adjustment_and_refresh_remote_class_candidate(DrawObjFull *o, u16 dmg, s32 a);
s32 admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(DrawObjFull *o);
void Char_Recover(DrawObjFull *o, s32 cond);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 kind);
#ifdef VERSION_F2
s32 is_locally_controlled_actor(void *o);
#else
s32 is_locally_controlled_actor(DrawObjFull *o);
#endif
s32 Menu_IsOptionsPageOpen(void);
void set_actor_flag400_and_reset_motion_candidate(DrawObjFull *o);
void Char_EnterDownOrDead(DrawObjFull *o, s32 a);
void notify_progression_gauge_threshold_crossings_candidate(DrawObjFull *o, u32 from, u32 to);
void relocate_single_actor_to_admitted_plain_node_candidate(DrawObjFull *o); /* SINGLE.BIN */
s32 Player_UpdateVirus(DrawObjFull *o);
s32 tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate(DrawObjFull *o);
s32 is_session_submode_1_or_2(void);
void adjust_actor_bac_progression_gauge_with_authority_modifier_and_cap_event_gates(DrawObjFull *o, u16 a, s32 b);
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 a);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o, u16 item);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
s32 Char_StartPickUp(DrawObjFull *o, u8 item);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
f32 func_00340100(s16 a);

s32 Char_HandleJointRequest(DrawObjFull *o);
void Command_UpdateEndFlags(DrawObjFull *o);
void Char_TakePendingHit(DrawObjFull *o);
void func_005C41A0(DrawObjFull *o);
void Char_PickEndAction(DrawObjFull *o, s32 a);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
f32 func_003400C0(s16 a);
u8 Grid_ShortenSegment(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void dispatch_first_proxy_outside_polygon(f32 *pos, DrawObjFull *o, u8 a);
void ready_held_item_use(DrawObjFull *o);
s8 calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(DrawObjFull *o);
void Char_SetStopStatus(DrawObjFull *o);
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
s32 test_actor_action_one_substate_admission_set_candidate(DrawObjFull *o);
void Char_ChoosePushStep(DrawObjFull *o);
s32 Char_StepNetPush(DrawObjFull *o);
u16 get_resource_action_class_as_signed_byte_adapter_candidate(u8 item);
void Char_PlaceHandItem(DrawObjFull *o, u8 item, s32 bone);
void set_head_node_height_by_mode(DrawObjFull *o, s32 a);
DrawObjFull *Char_GetLinked(DrawObjFull *o);
u16 Char_GetNetId(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_RunSecondaryAction(DrawObjFull *o);
void remove_item_object_for_actor(DrawObjFull *o, s32 a, u8 b);
void Player_PutAwayHandItem(DrawObjFull *o);
void clear_actor_ba0_bit_80000(DrawObjFull *o);
void clear_nonnull_class_zero_actor_d28_word(DrawObjFull *o);
void Char_GuardBlockFrontHit(DrawObjFull *o);
void *Char_Get(u8 type, u8 n);
s32 override_hit_reaction(DrawObjFull *o);
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *to);
void Char_RunKindStep(DrawObjFull *o);
void func_005E91A0(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);

void Char_ClearStart(DrawObjFull *o);
s16 Char_GetTurnSpeed(DrawObjFull *o);
f32 Char_GetMotionLoopFrame(DrawObjFull *o, u16 motion, s32 a);
DrawObjFull *func_00634C00(s32 i);

/* What o holds on to (0xC66: a player, or with 0x8000 a thing; 0xFFFF: nothing). */

u8 classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate(DrawObjFull *o);
f32 Char_MapFrameToMotion(DrawObjFull *o, u16 id, s32 c);
void copy_matching_model_component_parameters_into_instance_component_bank_candidate(DrawObjFull *o, s32 a);
void Char_StartWalkMotion(DrawObjFull *o, u8 n);
void Char_StepWalkLayer(DrawObjFull *o);
f32 Char_GetStrideFrame(DrawObjFull *o, u16 motion);
void Char_TakeStepMove(DrawObjFull *o);
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out);
s8 advance_animation_track_frame_and_boundary_flags(void *l, f32 speed);
void Anim_PoseLayer(f32 frame, s32 a, s32 b);
s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, void *b);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
Npc *Npc_FindByModel(s32 id);
#ifdef VERSION_F2
void ItemSlot_Release(u8 slot, u8 owner);
#else
void ItemSlot_Release(u8 item, u8 who);
#endif
#ifdef VERSION_F2
s32 pickup_confirmation_ui_service(DrawObjFull *o);
#else
s32 pickup_confirmation_ui_service(DrawObjFull *o, s32 a);
#endif
s32 execute_single_inventory_admission_result_candidate(DrawObjFull *o, u8 item, u8 at, s8 how);
void Char_StepPickUp(DrawObjFull *o);
void *ItemSlot_ShowInHand(u8 slot);
s16 Char_GetHeldWeaponKind(void *o);
void Char_StepTakeInHand(DrawObjFull *o);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b);
void Char_StepDoor(DrawObjFull *o);
s32 Char_SlideToDoorSpot(DrawObjFull *o);
CmMotRef *Char_GetMotionRef(DrawObjFull *o, u16 motion);
void Char_UnpackMotionRef(DrawObjFull *o, CmMotInfo *info, CmMotRef *m);
void configure_animation_from_actor_resource518_then_store_selected_motion_halfword(DrawObjFull *o, s32 frame, s32 a,
                                                                                    f32 start, f32 blend);
void select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate(DrawObjFull *o, u16 a, u16 b,
                                                                                      f32 c);
s8 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o,
                                                                                                 f32 speed, f32 w);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, s32 a, s32 b, f32 speed);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, s32 a, f32 w, f32 inv);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
void interpolate_position_smooth(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);

#ifndef VERSION_F2
extern u8 Char_StartStepD9[];
extern u8 Char_StartStepDASynced[];
extern u8 Char_StartStepDB[];
extern u8 Char_StartStepDCSynced[];
extern u8 Char_StartStepDFSynced[];
extern u8 Reaction18_EnterStep12[];
extern u8 Reaction21_EnterAction3Step13[];
extern u8 enter_actor_action_one_substate_e1[];
extern u8 enter_primary_one_secondary_be_and_publish_state_mode_three[];
extern u8 enter_primary_one_secondary_c2_and_publish_state_mode_three[];
extern u8 enter_primary_one_secondary_c3_and_publish_state_mode_three[];
extern u8 enter_primary_one_secondary_ce_and_publish_state_mode_three[];
extern u8 enter_primary_one_secondary_cf_and_publish_state_mode_three[];
extern u8 set_actor_action_one_secondary_1a_snapshot_and_publish_selector_3[];
extern u8 set_actor_action_one_secondary_1d_snapshot_and_publish_selector_3[];
extern u8 set_actor_action_one_secondary_2e_variant_2_and_snapshot[];
extern u8 set_actor_action_one_secondary_2e_variant_3_and_snapshot[];
extern u8 set_actor_action_one_secondary_2e_variant_4_and_snapshot[];
extern u8 set_actor_action_one_secondary_39_snapshot_and_publish_selector_3[];
extern u8 set_actor_action_one_secondary_61_snapshot_and_publish_selector_3[];
extern u8 set_actor_action_one_secondary_6b_snapshot_and_publish_selector_3[];
extern u8 set_actor_action_one_secondary_6c_and_tail_snapshot[];
extern u8 set_actor_action_one_secondary_70_and_tail_snapshot[];
extern u8 set_actor_action_one_secondary_7f_snapshot_and_publish_selector_3[];
extern u8 set_actor_action_one_secondary_80_and_tail_snapshot[];
extern u8 set_actor_action_one_snapshot[];
extern u8 set_actor_ba0_command_bit200000_and_pending_byte[];
extern u8 set_actor_ba0_transient_command_bit200000[];
extern u8 set_cdd_metric_sixty_then_enter_primary_one_state_b9[];

s32 Char_RunItemActionStep();

s32 actor_action_five_primary_dispatch();
void Char_RunStep(Character *o);
void actor_action_three_primary_dispatch();
void actor_dispatch_noop();
#endif
extern u8 clear_actor_transient_command_then_set_secondary6f_and_snapshot_candidate[];
extern u8 conditionally_set_actor_secondary_e0_from_type2b_and_state6d_candidate[];
extern u8 enter_actor_action_one_d7[];
extern u8 initialize_actor_zero_health_flags[];
extern u8 restore_actor_saved_transform[];
extern u8 set_actor_action_one_secondary_0[];
extern u8 set_actor_action_one_secondary_0_snapshot_and_publish_selector_1_005F4C70[];
extern u8 set_actor_action_one_secondary_2e_variant_0_and_snapshot[];
extern u8 set_actor_action_one_secondary_2e_variant_1_and_snapshot[];
extern u8 set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate[];
extern u8 set_actor_command_pending_flag_and_global_notification_byte[];
extern u8 set_actor_secondary8c_or8d[];
void clear_actor_transient_command_and_restore_saved_word_candidate(Character *o);
#ifdef VERSION_F2
extern u8 Char_StartStep2EVariant2[];
extern u8 Char_StartStep2EVariant3[];
extern u8 Char_StartStep2EVariant4[];
extern u8 Char_StartStepBEAndTell[];
extern u8 Char_StartStepCFAndTell[];
extern u8 Char_StartStepD9F2[];
extern u8 Char_StartStepDBF2[];
extern u8 Char_StartStepDFSyncedF2[];
extern u8 Char_StartStepDFSyncedVariant1[];
extern u8 Reaction16_EnterStepDC[];
extern u8 Reaction23_EnterStepDA[];
extern u8 Reaction24_SetCommandFlag[];
extern u8 Reaction28_SetCommandFlagAndMark[];
extern u8 Reaction2B_EnterStepB9[];
extern u8 Reaction1B_EnterStepCE[];
extern u8 Reaction14_EnterStepC2[];
extern u8 Reaction15_EnterStepC3[];
extern u8 Reaction02_EnterStep1D[];
extern u8 Reaction03_EnterStep1A[];
extern u8 Reaction04_EnterStep6B[];
extern u8 Reaction11_EnterStep6C[];
extern u8 Reaction0F_EnterStep70[];
extern u8 Reaction1D_EnterStep61[];
extern u8 Reaction1E_EnterStep39[];
extern u8 Reaction1F_EnterStep7F[];
extern u8 Reaction20_EnterStep80[];
extern u8 func_00601BB0[];
extern u8 Reaction2A_EnterStep41[];
extern u8 Reaction18_EnterStep12[];
extern u8 Reaction21_EnterAction3Step13[];
extern u8 func_006DEF10[];
void Char_RunActionOneChecks();
void actor_action_five_primary_dispatch();
void Char_CheckAimStep();
void func_00567840();
void func_00640860();
#endif

u8 D_006DB500[224] = {
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    0,   255, 255, 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
};

u8 D_006DB5E0[224] = {
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 3,   255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 3,   255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 2,   255, 255, 255, 255, 255, 255, 255,
    1,   255, 255, 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
};

s16 D_006DB6C0[4][4] = {
    {0, -1, -1, -1},
    {1, -1, -1, -1},
    {2, -1, -1, -1},
    {3, -1, -1, -1},
};

EyeDef D_006DB6E0[4] = {
    {0, 0, 1, 0, 0, 0, -1, 0, 3},
    {1, 0, 1, 0, 0, 0, -1, 0, 3},
    {2, 0, 1, 0, 0, 0, -1, 0, 3},
    {3, 0, 1, 0, 0, 4, -1, 0, 3},
};

u16 D_006DB730[4][2] = {
    {36, 38},
    {73, 75},
    {75, 77},
    {73, 75},
};

f32 D_006DB740[5][3] = {
    {0.0f, -0.3f, -1.0f}, {0.0f, -0.2f, -1.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.3f, -1.0f},
};

f32 D_006DB780[4] = {
    -0.200000003f,
    -1.0f,
    -1.5f,
    0.0f,
};

f32 D_006DB790[4][3] = {
    {0.0f, -0.5f, 0.0f},
    {0.0f, 0.0f, -1.0f},
    {0.0f, -0.4f, -0.2f},
    {0.0f, 0.0f, 0.0f},
};

f32 D_006DB7C0[4] = {
    0.5f,
    1.0f,
    0.300000012f,
    1.5f,
};

f32 D_006DB7D0[5][6] = {
    {-0.01f, 0.01f, 0.1f, 100.0f, -0.05f, 100.0f},  {-100.0f, 0.2f, -0.8f, 100.0f, -100.0f, 0.01f},
    {-0.2f, 100.0f, -0.8f, 100.0f, -100.0f, 0.01f}, {-0.1f, 0.1f, 0.3f, 100.0f, 0.05f, 100.0f},
    {-0.01f, 0.01f, -0.3f, 0.3f, 0.5f, 100.0f},
};

f32 D_006DB850[6][2] = {
    {8.0f, 13.0f}, {10.5f, 11.0f}, {6.0f, 0.0f}, {12.0f, 0.0f}, {8.0f, 8.0f}, {0.0f, 0.0f},
};

#ifdef VERSION_F2
void *D_006DB880[4] = {
    (void *)0x249ba8,
    (void *)0x249bb0,
    (void *)0x249bb4,
    (void *)0x249bb8,
};

void (*D_006DDA80[48])(Character *o) = {
    (void (*)(Character *o))clear_actor_transient_command_and_restore_saved_word_candidate,
    (void (*)(Character *o))set_actor_action_one_secondary_0_snapshot_and_publish_selector_1_005F4C70,
    (void (*)(Character *o))Reaction02_EnterStep1D,
    (void (*)(Character *o))Reaction03_EnterStep1A,
    (void (*)(Character *o))Reaction04_EnterStep6B,
    (void (*)(Character *o))set_actor_command_pending_flag_and_global_notification_byte,
    (void (*)(Character *o))set_actor_action_one_secondary_2e_variant_0_and_snapshot,
    (void (*)(Character *o))set_actor_action_one_secondary_2e_variant_1_and_snapshot,
    (void (*)(Character *o))Char_StartStep2EVariant2,
    (void (*)(Character *o))Char_StartStep2EVariant3,
    (void (*)(Character *o))Char_StartStep2EVariant4,
    (void (*)(Character *o))Char_StartStepDBF2,
    (void (*)(Character *o))enter_actor_action_one_d7,
    (void (*)(Character *o))set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate,
    (void (*)(Character *o))set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate,
    (void (*)(Character *o))Reaction0F_EnterStep70,
    (void (*)(Character *o))clear_actor_transient_command_then_set_secondary6f_and_snapshot_candidate,
    (void (*)(Character *o))Reaction11_EnterStep6C,
    (void (*)(Character *o))set_actor_secondary8c_or8d,
    (void (*)(Character *o))Char_StartStepBEAndTell,
    (void (*)(Character *o))Reaction14_EnterStepC2,
    (void (*)(Character *o))Reaction15_EnterStepC3,
    (void (*)(Character *o))Reaction16_EnterStepDC,
    (void (*)(Character *o))Char_StartStepD9F2,
    (void (*)(Character *o))Reaction18_EnterStep12,
    (void (*)(Character *o))Char_StartStepDFSyncedF2,
    (void (*)(Character *o))Char_StartStepCFAndTell,
    (void (*)(Character *o))Reaction1B_EnterStepCE,
    (void (*)(Character *o))conditionally_set_actor_secondary_e0_from_type2b_and_state6d_candidate,
    (void (*)(Character *o))Reaction1D_EnterStep61,
    (void (*)(Character *o))Reaction1E_EnterStep39,
    (void (*)(Character *o))Reaction1F_EnterStep7F,
    (void (*)(Character *o))Reaction20_EnterStep80,
    (void (*)(Character *o))Reaction21_EnterAction3Step13,
    (void (*)(Character *o))func_006DEF10,
    (void (*)(Character *o))Reaction23_EnterStepDA,
    (void (*)(Character *o))Reaction24_SetCommandFlag,
    (void (*)(Character *o))initialize_actor_zero_health_flags,
    (void (*)(Character *o))restore_actor_saved_transform,
    (void (*)(Character *o))set_actor_action_one_secondary_0,
    (void (*)(Character *o))Reaction28_SetCommandFlagAndMark,
    (void (*)(Character *o))func_00601BB0,
    (void (*)(Character *o))Reaction2A_EnterStep41,
    (void (*)(Character *o))Reaction2B_EnterStepB9,
    (void (*)(Character *o))Char_StartStepDFSyncedVariant1,
    NULL,
    NULL,
    NULL,
};
#else
void *D_006DB880[4] = {
    (void *)0x23abb8,
    (void *)0x23abc0,
    (void *)0x23abc4,
    (void *)0x23abc8,
};

void *D_006DB890[4] = {
    (void *)0x23abd0,
    (void *)0x23abd8,
    (void *)0x23abdc,
    (void *)0x23abe0,
};

void (*D_006DDA80[44])(Character *o) = {
    (void (*)(Character *o))clear_actor_transient_command_and_restore_saved_word_candidate,
    (void (*)(Character *o))set_actor_action_one_secondary_0_snapshot_and_publish_selector_1_005F4C70,
    (void (*)(Character *o))set_actor_action_one_secondary_1d_snapshot_and_publish_selector_3,
    (void (*)(Character *o))set_actor_action_one_secondary_1a_snapshot_and_publish_selector_3,
    (void (*)(Character *o))set_actor_action_one_secondary_6b_snapshot_and_publish_selector_3,
    (void (*)(Character *o))set_actor_command_pending_flag_and_global_notification_byte,
    (void (*)(Character *o))set_actor_action_one_secondary_2e_variant_0_and_snapshot,
    (void (*)(Character *o))set_actor_action_one_secondary_2e_variant_1_and_snapshot,
    (void (*)(Character *o))set_actor_action_one_secondary_2e_variant_2_and_snapshot,
    (void (*)(Character *o))set_actor_action_one_secondary_2e_variant_3_and_snapshot,
    (void (*)(Character *o))set_actor_action_one_secondary_2e_variant_4_and_snapshot,
    (void (*)(Character *o))Char_StartStepDB,
    (void (*)(Character *o))enter_actor_action_one_d7,
    (void (*)(Character *o))set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate,
    (void (*)(Character *o))set_actor_ad5_selected_action_snapshot_and_publish_selector_three_candidate,
    (void (*)(Character *o))set_actor_action_one_secondary_70_and_tail_snapshot,
    (void (*)(Character *o))clear_actor_transient_command_then_set_secondary6f_and_snapshot_candidate,
    (void (*)(Character *o))set_actor_action_one_secondary_6c_and_tail_snapshot,
    (void (*)(Character *o))set_actor_secondary8c_or8d,
    (void (*)(Character *o))enter_primary_one_secondary_be_and_publish_state_mode_three,
    (void (*)(Character *o))enter_primary_one_secondary_c2_and_publish_state_mode_three,
    (void (*)(Character *o))enter_primary_one_secondary_c3_and_publish_state_mode_three,
    (void (*)(Character *o))Char_StartStepDCSynced,
    (void (*)(Character *o))Char_StartStepD9,
    (void (*)(Character *o))Reaction18_EnterStep12,
    (void (*)(Character *o))Char_StartStepDFSynced,
    (void (*)(Character *o))enter_primary_one_secondary_cf_and_publish_state_mode_three,
    (void (*)(Character *o))enter_primary_one_secondary_ce_and_publish_state_mode_three,
    (void (*)(Character *o))conditionally_set_actor_secondary_e0_from_type2b_and_state6d_candidate,
    (void (*)(Character *o))set_actor_action_one_secondary_61_snapshot_and_publish_selector_3,
    (void (*)(Character *o))set_actor_action_one_secondary_39_snapshot_and_publish_selector_3,
    (void (*)(Character *o))set_actor_action_one_secondary_7f_snapshot_and_publish_selector_3,
    (void (*)(Character *o))set_actor_action_one_secondary_80_and_tail_snapshot,
    (void (*)(Character *o))Reaction21_EnterAction3Step13,
    (void (*)(Character *o))enter_actor_action_one_substate_e1,
    (void (*)(Character *o))Char_StartStepDASynced,
    (void (*)(Character *o))set_actor_ba0_transient_command_bit200000,
    (void (*)(Character *o))initialize_actor_zero_health_flags,
    (void (*)(Character *o))restore_actor_saved_transform,
    (void (*)(Character *o))set_actor_action_one_secondary_0,
    (void (*)(Character *o))set_actor_ba0_command_bit200000_and_pending_byte,
    (void (*)(Character *o))set_actor_action_one_snapshot,
    (void (*)(Character *o))set_cdd_metric_sixty_then_enter_primary_one_state_b9,
    NULL,
};
#endif

u16 D_006DEBF0[5][2] = {
    {0xFF00, 256}, {0xC800, 0x3800}, {0xB000, 0x5000}, {0x8800, 0x7800}, {0x8000, 0x8000},
};

u16 D_006DEC10[5][2] = {
    {0xFD00, 768}, {0xC800, 0x3800}, {0xB000, 0x5000}, {0x8800, 0x7800}, {0x8000, 0x8000},
};

#ifdef VERSION_F2
void (*D_006DEC90[16])(Character *o) = {
    (void (*)(Character *o))func_00640860,
    (void (*)(Character *o))Char_RunActionOneChecks,
    (void (*)(Character *o))Char_CheckAimStep,
    (void (*)(Character *o))func_00567840,
    (void (*)(Character *o))func_00640860,
    (void (*)(Character *o))actor_action_five_primary_dispatch,
    (void (*)(Character *o))func_00640860,
    (void (*)(Character *o))func_00640860,
    (void (*)(Character *o))func_00640860,
    (void (*)(Character *o))func_00640860,
    (void (*)(Character *o))func_00640860,
    (void (*)(Character *o))func_00640860,
    (void (*)(Character *o))func_00640860,
    NULL,
    NULL,
    NULL,
};

DoorMot D_006E78F0[53] = {
    {0, 0, {0.0f, 0.0f}, 0.0f},    {8237, 0, {0.0f, 0.0f}, 80.0f}, {8238, 0, {0.0f, 0.0f}, 80.0f},
    {8239, 0, {0.0f, 0.0f}, 0.0f}, {8240, 0, {0.0f, 0.0f}, 0.0f},  {8241, 0, {0.0f, 0.0f}, 0.0f},
    {8242, 0, {0.0f, 0.0f}, 0.0f}, {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 0.0f},
    {8281, 0, {0.0f, 0.0f}, 0.0f}, {8282, 0, {0.0f, 0.0f}, 0.0f},  {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 60.0f},   {0, 0, {0.0f, 0.0f}, 60.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {4125, 0, {0.0f, 0.0f}, 0.0f},  {0, 0, {0.0f, 0.0f}, 30.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 30.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 10.0f},
    {0, 0, {0.0f, 0.0f}, 30.0f},   {0, 0, {0.0f, 0.0f}, 30.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {0, 0, {0.0f, 0.0f}, 2.0f},     {0, 0, {0.0f, 0.0f}, 2.0f},
    {875, 0, {0.0f, 0.0f}, 0.0f},  {880, 0, {0.0f, 0.0f}, 0.0f},   {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 0.0f},
    {8307, 0, {0.0f, 0.0f}, 0.0f}, {8308, 0, {0.0f, 0.0f}, 0.0f},  {0, 0, {0.0f, 0.0f}, 10.0f},
    {875, 0, {0.0f, 0.0f}, 0.0f},  {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {8237, 0, {0.0f, 0.0f}, 0.0f},  {0, 0, {0.0f, 0.0f}, 2.0f},
    {0, 0, {0.0f, 0.0f}, 2.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},
};
#else
void (*D_006DEC90[16])(Character *o) = {
    (void (*)(Character *o))actor_dispatch_noop,
    (void (*)(Character *o))Char_RunStep,
    (void (*)(Character *o))Char_RunItemActionStep,
    (void (*)(Character *o))actor_action_three_primary_dispatch,
    (void (*)(Character *o))actor_dispatch_noop,
    (void (*)(Character *o))actor_action_five_primary_dispatch,
    (void (*)(Character *o))actor_dispatch_noop,
    (void (*)(Character *o))actor_dispatch_noop,
    (void (*)(Character *o))actor_dispatch_noop,
    (void (*)(Character *o))actor_dispatch_noop,
    (void (*)(Character *o))actor_dispatch_noop,
    (void (*)(Character *o))actor_dispatch_noop,
    (void (*)(Character *o))actor_dispatch_noop,
    NULL,
    NULL,
    NULL,
};

f32 D_006E6BF0[8] = {
    0.5f, 0.699999988f, 0.899999976f, 1.0f, 1.20000005f, 1.39999998f, 1.60000002f, 1.0f,
};

u32 D_006E6C90[8] = {
    0x0000001Eu, 0x0000003Cu, 0x00000018u, 0x0000003Cu, 0x0000003Cu, 0x0000001Eu, 0x0000001Eu, 0x0000000Fu,
};

u32 D_006E6EF0[20] = {
    0x016C016CU, 0x016C016CU, 0x00000000U, 0x00000000U, 0x00000000U, 0x016C016CU, 0x02220222U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x016C016CU, 0x02220222U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00800080U, 0x00800080U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E6F40[20] = {
    0x80048004U, 0x00910091U, 0x00000000U, 0x00000000U, 0x00000000U, 0x80048004U, 0x00910091U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00500050U, 0x00E000E0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00500050U, 0x00600060U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E6F90[20] = {
    0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00A000A0U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00500050U, 0x00C000C0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00400040U, 0x00400040U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E6FE0[20] = {
    0x80058005U, 0x00DC00DCU, 0x00000000U, 0x00000000U, 0x00000000U, 0x80058005U, 0x00DC00DCU,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00820082U, 0x01000100U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00820082U, 0x00600060U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E7030[20] = {
    0x01400140U, 0x01400140U, 0x00000000U, 0x00000000U, 0x00000000U, 0x01400140U, 0x01400140U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x01400140U, 0x01400140U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x01400140U, 0x01400140U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E7080[20] = {
    0x00400040U, 0x00400040U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00400040U, 0x00400040U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00400040U, 0x00400040U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00400040U, 0x00400040U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E70D0[20] = {
    0x00790079U, 0x00790079U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00790079U, 0x00790079U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00790079U, 0x00790079U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00790079U, 0x00790079U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E7120[20] = {
    0x00800080U, 0x00800080U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00800080U, 0x00800080U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00800080U, 0x00800080U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00800080U, 0x00800080U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E7170[20] = {
    0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00A000A0U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E71C0[20] = {
    0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00A000A0U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

s16 D_006E7210[4][13] = {
    {364, -32767, -32768, -32765, 546, 546, 546, 546, 436, 436, -32765, 436, 256},
    {364, -32767, -32768, -32765, 546, 546, 546, 546, 436, 436, -32765, 436, 256},
    {364, -32766, 364, 364, 436, 436, 546, 546, 312, 436, 364, 436, 256},
    {234, 234, -32768, 436, 546, 546, 546, 546, 546, 546, 546, 546, 546},
};

s16 D_006E7280[6][8] = {
    {292, 303, 546, 546, 546, 546, 546, 546}, {303, 303, 303, 303, 303, 182, 182, 182},
    {436, 436, 436, 436, 436, 546, 546, 546}, {436, 436, 436, 436, 436, 445, 445, 445},
    {145, 120, 120, 110, 125, 130, 130, 120}, {220, 200, 220, 170, 210, 200, 190, 200},
};

s16 *D_006E72E0[12] = {
    (s16 *)D_006E6EF0,
    (s16 *)D_006E6F40,
    (s16 *)D_006E6F90,
    (s16 *)D_006E6FE0,
    (s16 *)D_006E7030,
    (s16 *)D_006E7080,
    (s16 *)D_006E70D0,
    (s16 *)D_006E7120,
    (s16 *)D_006E7170,
    (s16 *)D_006E71C0,
    NULL,
    NULL,
};

u32 D_006E7310[20] = {
    0x016C016CU, 0x016C016CU, 0x00000000U, 0x00000000U, 0x00000000U, 0x016C016CU, 0x02220222U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x016C016CU, 0x02220222U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00EA00EAU, 0x02220222U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E7360[20] = {
    0x80048004U, 0x00910091U, 0x00000000U, 0x00000000U, 0x00000000U, 0x80048004U, 0x00910091U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x016C016CU, 0x00E000E0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00500050U, 0x00600060U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E73B0[20] = {
    0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00A000A0U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00500050U, 0x00C000C0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00400040U, 0x00400040U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E7400[20] = {
    0x80058005U, 0x00DC00DCU, 0x00000000U, 0x00000000U, 0x00000000U, 0x80058005U, 0x00DC00DCU,
    0x00000000U, 0x00000000U, 0x00000000U, 0x01A401A4U, 0x01000100U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00600060U, 0x00600060U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E7450[20] = {
    0x01400140U, 0x01400140U, 0x00000000U, 0x00000000U, 0x00000000U, 0x01400140U, 0x01400140U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x01400140U, 0x01400140U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x01400140U, 0x01400140U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E74A0[20] = {
    0x00400040U, 0x00400040U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00400040U, 0x00400040U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00400040U, 0x00400040U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00400040U, 0x00400040U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E74F0[20] = {
    0x00790079U, 0x00790079U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00790079U, 0x00790079U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00790079U, 0x00790079U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00790079U, 0x00790079U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E7540[20] = {
    0x00800080U, 0x00800080U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00800080U, 0x00800080U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00800080U, 0x00800080U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00800080U, 0x00800080U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E7590[20] = {
    0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00A000A0U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E75E0[20] = {
    0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00A000A0U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00A000A0U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

s16 D_006E7630[6][8] = {
    {292, 303, 546, 546, 546, 546, 546, 546}, {303, 303, 303, 303, 303, 546, 546, 546},
    {436, 436, 436, 436, 436, 546, 546, 546}, {436, 436, 436, 436, 436, 445, 445, 445},
    {364, 364, 364, 364, 364, 364, 364, 364}, {420, 420, 420, 420, 420, 420, 420, 420},
};

s16 *D_006E7690[12] = {
    (s16 *)D_006E7310,
    (s16 *)D_006E7360,
    (s16 *)D_006E73B0,
    (s16 *)D_006E7400,
    (s16 *)D_006E7450,
    (s16 *)D_006E74A0,
    (s16 *)D_006E74F0,
    (s16 *)D_006E7540,
    (s16 *)D_006E7590,
    (s16 *)D_006E75E0,
    NULL,
    NULL,
};

s16 D_006E76C0[16] = {
    80, 80, 80, 80, 80, 64, 64, 64, 64, 64, 0, 0, 0, 0, 0, 0,
};

f32 D_006E76E0[4] = {
    40.0f,
    90.0f,
    175.0f,
    185.0f,
};

DoorMot D_006E78F0[50] = {
    {0, 0, {0.0f, 0.0f}, 0.0f},    {8237, 0, {0.0f, 0.0f}, 80.0f}, {8238, 0, {0.0f, 0.0f}, 80.0f},
    {8239, 0, {0.0f, 0.0f}, 0.0f}, {8240, 0, {0.0f, 0.0f}, 0.0f},  {8241, 0, {0.0f, 0.0f}, 0.0f},
    {8242, 0, {0.0f, 0.0f}, 0.0f}, {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 0.0f},
    {8281, 0, {0.0f, 0.0f}, 0.0f}, {8282, 0, {0.0f, 0.0f}, 0.0f},  {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 60.0f},   {0, 0, {0.0f, 0.0f}, 60.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {4125, 0, {0.0f, 0.0f}, 0.0f},  {0, 0, {0.0f, 0.0f}, 30.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 30.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 10.0f},
    {0, 0, {0.0f, 0.0f}, 30.0f},   {0, 0, {0.0f, 0.0f}, 30.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {0, 0, {0.0f, 0.0f}, 2.0f},     {0, 0, {0.0f, 0.0f}, 2.0f},
    {875, 0, {0.0f, 0.0f}, 0.0f},  {880, 0, {0.0f, 0.0f}, 0.0f},   {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 0.0f},
    {8303, 0, {0.0f, 0.0f}, 0.0f}, {8304, 0, {0.0f, 0.0f}, 0.0f},  {0, 0, {0.0f, 0.0f}, 10.0f},
    {875, 0, {0.0f, 0.0f}, 0.0f},  {0, 0, {0.0f, 0.0f}, 0.0f},     {0, 0, {0.0f, 0.0f}, 0.0f},
    {0, 0, {0.0f, 0.0f}, 0.0f},    {8237, 0, {0.0f, 0.0f}, 0.0f},  {0, 0, {0.0f, 0.0f}, 2.0f},
    {0, 0, {0.0f, 0.0f}, 2.0f},    {0, 0, {0.0f, 0.0f}, 0.0f},
};
#endif

u16 D_006E7C10[5][3] = {
    {0x2003, 0x2004, 0x2005}, {0x2012, 0x2014, 0x2012}, {0x2015, 0x2011, 0x2015}, {0, 0, 0}, {0, 0, 0},
};

#ifdef VERSION_F2
f32 D_00728480[8] = {
    0.5f, 0.699999988f, 0.899999976f, 1.0f, 1.20000005f, 1.39999998f, 1.60000002f, 1.0f,
};

u32 D_00728520[8] = {
    0x0000001Eu, 0x0000003Cu, 0x00000018u, 0x0000003Cu, 0x0000003Cu, 0x0000001Eu, 0x0000002Du, 0x0000000Fu,
};
#else
u16 D_006F9BE0[48][4][8] = {
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{300, 300, 300, 350, 350, 350, 400, 400},
     {500, 550, 550, 600, 600, 600, 650, 650},
     {550, 600, 600, 600, 650, 650, 650, 700},
     {600, 600, 650, 650, 650, 700, 750, 750}},
    {{100, 100, 110, 110, 110, 120, 120, 150},
     {110, 110, 110, 120, 120, 150, 150, 200},
     {110, 120, 120, 150, 150, 200, 200, 250},
     {120, 150, 150, 200, 200, 250, 250, 300}},
    {{300, 300, 350, 350, 400, 400, 450, 450},
     {400, 400, 400, 500, 500, 500, 550, 550},
     {450, 450, 500, 500, 550, 550, 600, 600},
     {500, 500, 500, 600, 600, 700, 700, 800}},
    {{100, 100, 100, 100, 100, 100, 100, 100},
     {100, 100, 100, 100, 200, 200, 200, 300},
     {100, 100, 100, 200, 200, 200, 200, 300},
     {200, 200, 200, 300, 300, 300, 400, 400}},
    {{350, 350, 350, 400, 400, 400, 450, 450},
     {450, 450, 450, 450, 450, 450, 550, 600},
     {500, 500, 550, 550, 600, 600, 650, 650},
     {550, 550, 550, 650, 650, 750, 750, 850}},
    {{100, 100, 100, 100, 100, 100, 100, 100},
     {100, 100, 100, 100, 100, 200, 200, 300},
     {100, 100, 100, 200, 200, 200, 200, 300},
     {200, 200, 200, 300, 300, 300, 400, 400}},
    {{100, 100, 100, 150, 150, 150, 200, 200},
     {100, 100, 150, 150, 150, 200, 200, 250},
     {100, 200, 200, 200, 200, 200, 200, 300},
     {100, 200, 200, 200, 200, 200, 200, 300}},
    {{20, 20, 30, 30, 30, 30, 40, 40},
     {20, 30, 30, 30, 30, 40, 40, 40},
     {30, 30, 30, 40, 40, 40, 40, 50},
     {30, 40, 40, 40, 40, 50, 50, 50}},
    {{200, 200, 200, 200, 300, 300, 300, 300},
     {300, 300, 300, 300, 400, 400, 400, 400},
     {300, 300, 400, 400, 450, 450, 500, 600},
     {400, 400, 450, 500, 500, 600, 650, 700}},
    {{100, 100, 100, 100, 100, 100, 100, 150},
     {100, 100, 100, 100, 100, 100, 150, 200},
     {100, 100, 100, 100, 100, 150, 200, 200},
     {100, 100, 100, 150, 200, 200, 250, 300}},
    {{200, 200, 200, 250, 250, 250, 300, 300},
     {250, 250, 300, 300, 350, 400, 450, 500},
     {300, 300, 350, 350, 400, 450, 450, 500},
     {350, 350, 400, 450, 450, 500, 500, 550}},
    {{100, 100, 100, 100, 100, 100, 100, 200},
     {100, 100, 100, 100, 100, 200, 200, 300},
     {100, 100, 100, 200, 200, 200, 200, 300},
     {200, 200, 200, 300, 300, 300, 400, 400}},
    {{100, 100, 120, 120, 120, 140, 140, 140},
     {120, 120, 120, 140, 140, 160, 160, 180},
     {120, 140, 140, 160, 160, 180, 200, 200},
     {140, 160, 160, 180, 200, 200, 220, 240}},
    {{20, 20, 30, 30, 30, 30, 40, 40},
     {20, 30, 30, 30, 30, 40, 40, 40},
     {30, 30, 30, 40, 40, 40, 40, 50},
     {30, 40, 40, 40, 40, 50, 50, 50}},
    {{300, 300, 300, 350, 350, 400, 400, 500},
     {300, 300, 350, 400, 400, 400, 500, 500},
     {300, 350, 400, 400, 500, 500, 500, 600},
     {400, 400, 400, 500, 500, 500, 600, 600}},
    {{100, 100, 100, 100, 150, 150, 200, 200},
     {100, 100, 100, 100, 150, 150, 200, 200},
     {100, 100, 100, 150, 200, 250, 300, 300},
     {100, 150, 200, 200, 200, 250, 300, 400}},
    {{300, 300, 300, 350, 350, 400, 400, 500},
     {300, 300, 350, 400, 400, 400, 500, 500},
     {300, 350, 400, 400, 500, 500, 500, 600},
     {400, 400, 400, 500, 500, 500, 600, 600}},
    {{100, 100, 100, 100, 150, 150, 200, 200},
     {100, 100, 100, 100, 150, 150, 200, 200},
     {100, 100, 100, 150, 200, 250, 300, 300},
     {100, 150, 200, 200, 200, 250, 300, 400}},
    {{400, 400, 400, 400, 500, 500, 600, 600},
     {400, 400, 500, 500, 600, 600, 600, 600},
     {500, 500, 600, 600, 600, 600, 600, 600},
     {600, 600, 600, 600, 600, 600, 700, 800}},
    {{100, 100, 100, 100, 150, 150, 200, 200},
     {100, 100, 100, 100, 150, 150, 200, 200},
     {100, 100, 100, 150, 200, 250, 300, 300},
     {100, 150, 200, 200, 200, 250, 300, 400}},
    {{400, 400, 400, 500, 600, 700, 800, 900},
     {300, 300, 400, 500, 600, 700, 800, 900},
     {300, 400, 500, 600, 700, 800, 900, 1000},
     {400, 500, 600, 700, 800, 900, 1000, 1100}},
    {{100, 100, 100, 100, 150, 150, 200, 200},
     {100, 100, 100, 100, 150, 150, 200, 200},
     {100, 100, 100, 150, 200, 250, 300, 300},
     {100, 150, 200, 200, 200, 250, 300, 400}},
    {{10, 10, 10, 10, 10, 20, 20, 30},
     {10, 10, 10, 10, 10, 20, 20, 30},
     {10, 10, 10, 10, 10, 20, 20, 30},
     {10, 10, 10, 10, 10, 20, 20, 30}},
    {{5, 5, 5, 5, 5, 5, 5, 5}, {5, 5, 5, 5, 5, 5, 5, 5}, {5, 5, 5, 5, 5, 5, 5, 5}, {5, 5, 5, 5, 5, 5, 5, 5}},
    {{300, 300, 320, 320, 340, 340, 360, 360},
     {400, 420, 420, 460, 460, 480, 500, 500},
     {400, 420, 460, 480, 480, 500, 500, 500},
     {460, 480, 480, 500, 500, 600, 600, 700}},
    {{100, 100, 100, 120, 140, 160, 180, 200},
     {100, 120, 140, 160, 180, 200, 220, 240},
     {140, 160, 180, 200, 220, 240, 260, 280},
     {180, 200, 220, 240, 260, 280, 300, 320}},
    {{350, 350, 350, 450, 450, 450, 550, 650},
     {450, 450, 450, 450, 450, 450, 550, 650},
     {450, 450, 450, 550, 550, 650, 650, 750},
     {550, 550, 550, 650, 650, 750, 750, 850}},
    {{100, 100, 100, 100, 100, 100, 100, 200},
     {100, 100, 100, 100, 100, 200, 200, 300},
     {100, 100, 100, 200, 200, 200, 200, 300},
     {200, 200, 200, 300, 300, 300, 400, 400}},
    {{300, 300, 300, 400, 400, 400, 500, 600},
     {400, 400, 400, 400, 400, 400, 500, 600},
     {400, 400, 400, 500, 500, 600, 600, 700},
     {500, 500, 500, 600, 600, 700, 700, 800}},
    {{100, 100, 100, 100, 100, 100, 100, 200},
     {100, 100, 100, 100, 100, 200, 200, 300},
     {100, 100, 100, 200, 200, 200, 200, 300},
     {200, 200, 200, 300, 300, 300, 400, 400}},
    {{300, 300, 300, 400, 400, 400, 500, 600},
     {400, 400, 400, 400, 400, 400, 500, 600},
     {400, 400, 400, 500, 500, 600, 600, 700},
     {500, 500, 500, 600, 600, 700, 700, 800}},
    {{100, 100, 100, 100, 100, 100, 100, 200},
     {100, 100, 100, 100, 100, 200, 200, 300},
     {100, 100, 100, 200, 200, 200, 200, 300},
     {200, 200, 200, 300, 300, 300, 400, 400}},
    {{200, 200, 200, 250, 250, 300, 300, 350},
     {500, 550, 550, 600, 600, 600, 650, 650},
     {550, 600, 600, 600, 650, 650, 650, 700},
     {600, 600, 650, 650, 650, 700, 750, 750}},
    {{100, 100, 110, 110, 110, 120, 120, 150},
     {110, 110, 110, 120, 120, 150, 150, 200},
     {110, 120, 120, 150, 150, 200, 200, 250},
     {120, 150, 150, 200, 200, 250, 250, 300}},
    {{300, 300, 300, 350, 350, 400, 400, 400},
     {500, 500, 500, 550, 550, 600, 600, 600},
     {700, 700, 700, 750, 750, 800, 800, 800},
     {800, 800, 800, 900, 900, 900, 1000, 1000}},
    {{100, 100, 100, 100, 100, 100, 100, 200},
     {100, 100, 100, 100, 100, 200, 200, 300},
     {100, 100, 100, 200, 200, 200, 200, 300},
     {200, 200, 200, 300, 300, 300, 400, 400}},
    {{350, 350, 350, 450, 450, 450, 550, 550},
     {550, 550, 550, 550, 650, 650, 650, 750},
     {750, 750, 750, 750, 750, 850, 850, 950},
     {850, 850, 850, 950, 950, 950, 950, 1050}},
    {{100, 100, 100, 100, 100, 100, 100, 200},
     {100, 100, 100, 100, 100, 200, 200, 300},
     {100, 100, 100, 200, 200, 200, 200, 300},
     {200, 200, 200, 300, 300, 300, 400, 400}},
    {{50, 50, 50, 60, 60, 60, 70, 70},
     {80, 80, 80, 90, 90, 90, 100, 100},
     {100, 100, 100, 110, 110, 110, 120, 120},
     {120, 120, 120, 130, 130, 130, 140, 140}},
    {{10, 10, 10, 10, 10, 10, 10, 20},
     {10, 10, 10, 10, 10, 20, 20, 30},
     {10, 10, 10, 20, 20, 20, 20, 30},
     {20, 20, 20, 30, 30, 30, 40, 40}},
    {{300, 300, 300, 300, 350, 350, 350, 400},
     {400, 400, 400, 400, 400, 400, 500, 600},
     {400, 400, 400, 500, 500, 600, 600, 700},
     {500, 500, 500, 600, 600, 700, 700, 800}},
    {{50, 50, 50, 60, 60, 60, 70, 70},
     {80, 80, 80, 90, 90, 90, 100, 100},
     {100, 100, 100, 110, 110, 110, 120, 120},
     {120, 120, 120, 130, 130, 130, 140, 140}},
    {{200, 200, 200, 200, 250, 250, 250, 250},
     {300, 300, 300, 300, 350, 350, 350, 350},
     {400, 400, 400, 400, 450, 450, 450, 450},
     {500, 500, 500, 500, 600, 600, 600, 600}},
    {{50, 50, 50, 60, 60, 60, 70, 70},
     {80, 80, 80, 90, 90, 90, 100, 100},
     {100, 100, 100, 110, 110, 110, 120, 120},
     {120, 120, 120, 130, 130, 130, 140, 140}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
};

u16 D_006FA7E0[48][4][8] = {
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{1200, 1200, 1200, 1800, 1800, 1800, 1800, 1800},
     {3000, 3000, 3000, 3000, 3600, 3600, 3600, 3600},
     {3600, 3600, 3600, 3600, 4200, 4200, 4200, 4200},
     {4200, 4200, 4200, 4200, 4800, 4800, 4800, 4800}},
    {{600, 600, 600, 600, 900, 900, 900, 900},
     {900, 900, 900, 900, 1200, 1200, 1200, 1200},
     {1200, 1200, 1200, 1200, 1500, 1500, 1500, 1500},
     {1800, 1800, 1800, 1800, 2400, 2400, 2400, 2400}},
    {{1500, 1500, 1500, 1500, 2100, 2100, 2100, 2100},
     {3300, 3300, 3300, 3900, 3900, 3900, 3900, 3900},
     {3900, 3900, 3900, 4500, 4500, 4500, 4500, 4500},
     {4500, 4500, 4500, 5100, 5100, 5100, 5100, 5100}},
    {{600, 600, 600, 600, 900, 900, 900, 900},
     {900, 900, 900, 900, 1200, 1200, 1200, 1200},
     {1200, 1200, 1200, 1200, 1500, 1500, 1500, 1500},
     {1800, 1800, 1800, 1800, 2400, 2400, 2400, 2400}},
    {{1800, 1800, 1800, 1800, 2400, 2400, 2400, 2400},
     {3000, 3600, 3600, 3600, 4200, 4200, 4800, 5400},
     {3600, 3600, 4200, 4200, 4200, 4200, 4800, 5400},
     {4200, 4200, 4200, 4200, 4800, 4800, 4800, 5400}},
    {{600, 600, 1200, 1200, 1200, 1800, 1800, 2400},
     {1200, 1200, 1200, 1800, 1800, 1800, 1800, 2400},
     {1200, 1200, 1800, 1800, 1800, 1800, 2400, 2400},
     {1800, 1800, 1800, 1800, 1800, 2400, 2400, 3000}},
    {{600, 600, 1200, 1200, 1200, 1800, 1800, 2400},
     {1200, 1200, 1200, 1800, 1800, 1800, 1800, 2400},
     {1200, 1200, 1800, 1800, 1800, 1800, 2400, 2400},
     {1800, 1800, 1800, 1800, 1800, 2400, 2400, 3000}},
    {{600, 600, 1200, 1200, 1200, 1800, 1800, 2400},
     {1200, 1200, 1200, 1800, 1800, 1800, 1800, 2400},
     {1200, 1200, 1800, 1800, 1800, 1800, 2400, 2400},
     {1800, 1800, 1800, 1800, 1800, 2400, 2400, 3000}},
    {{1800, 1800, 1800, 1800, 2400, 2400, 2400, 2400},
     {2400, 2400, 3000, 3600, 3600, 3600, 3600, 3600},
     {3000, 3000, 3600, 3600, 3600, 3600, 4200, 4200},
     {3600, 3600, 3600, 4200, 4200, 4200, 4200, 4800}},
    {{600, 600, 600, 900, 900, 900, 1200, 1200},
     {600, 900, 900, 900, 1200, 1200, 1200, 1500},
     {900, 900, 1200, 1200, 1200, 1500, 1500, 1800},
     {1200, 1200, 1200, 1500, 1500, 1800, 1800, 2100}},
    {{300, 300, 300, 300, 300, 300, 300, 300},
     {600, 600, 600, 600, 600, 600, 600, 600},
     {900, 900, 900, 900, 900, 900, 900, 900},
     {1200, 1200, 1200, 1200, 1200, 1200, 1200, 1200}},
    {{300, 300, 300, 300, 300, 300, 300, 300},
     {600, 600, 600, 600, 600, 600, 600, 600},
     {900, 900, 900, 900, 900, 900, 900, 900},
     {1200, 1200, 1200, 1200, 1200, 1200, 1200, 1200}},
    {{1800, 2400, 2400, 3000, 3000, 3000, 3600, 3600},
     {2400, 2400, 3000, 3600, 3600, 3600, 3600, 3600},
     {3000, 3000, 3600, 3600, 3600, 3600, 4200, 4200},
     {3600, 3600, 3600, 4200, 4200, 4200, 4200, 4800}},
    {{300, 360, 420, 480, 540, 600, 660, 720},
     {300, 360, 420, 480, 540, 600, 660, 720},
     {300, 360, 420, 480, 540, 600, 660, 720},
     {300, 360, 420, 480, 540, 600, 660, 720}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{2400, 2400, 2400, 2400, 3000, 3000, 3000, 3000},
     {3000, 3600, 3600, 3600, 4200, 4200, 4800, 5400},
     {3600, 3600, 4200, 4200, 4200, 4200, 4800, 5400},
     {4200, 4200, 4200, 4200, 4800, 4800, 4800, 5400}},
    {{0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0},
     {0, 0, 0, 0, 0, 0, 0, 0},
     {600, 600, 600, 600, 600, 600, 600, 600}},
    {{3000, 3600, 3600, 3600, 4200, 4200, 4800, 5400},
     {3000, 3600, 3600, 3600, 4200, 4200, 4800, 5400},
     {3600, 3600, 4200, 4200, 4200, 4200, 4800, 5400},
     {4200, 4200, 4200, 4200, 4800, 4800, 4800, 5400}},
    {{600, 600, 1200, 1200, 1200, 1800, 1800, 2400},
     {1200, 1200, 1200, 1800, 1800, 1800, 1800, 2400},
     {1200, 1200, 1800, 1800, 1800, 1800, 2400, 2400},
     {1800, 1800, 1800, 1800, 1800, 2400, 2400, 3000}},
    {{3000, 3600, 3600, 3600, 4200, 4200, 4800, 5400},
     {3000, 3600, 3600, 3600, 4200, 4200, 4800, 5400},
     {3600, 3600, 4200, 4200, 4200, 4200, 4800, 5400},
     {4200, 4200, 4200, 4200, 4800, 4800, 4800, 5400}},
    {{600, 600, 1200, 1200, 1200, 1800, 1800, 2400},
     {1200, 1200, 1200, 1800, 1800, 1800, 1800, 2400},
     {1200, 1200, 1800, 1800, 1800, 1800, 2400, 2400},
     {1800, 1800, 1800, 1800, 1800, 2400, 2400, 3000}},
    {{3000, 3600, 3600, 3600, 4200, 4200, 4800, 5400},
     {3000, 3600, 3600, 3600, 4200, 4200, 4800, 5400},
     {3600, 3600, 4200, 4200, 4200, 4200, 4800, 5400},
     {4200, 4200, 4200, 4200, 4800, 4800, 4800, 5400}},
    {{600, 600, 1200, 1200, 1200, 1800, 1800, 2400},
     {1200, 1200, 1200, 1800, 1800, 1800, 1800, 2400},
     {1200, 1200, 1800, 1800, 1800, 1800, 2400, 2400},
     {1800, 1800, 1800, 1800, 1800, 2400, 2400, 3000}},
    {{3000, 3600, 3600, 3600, 4200, 4200, 4800, 5400},
     {3000, 3600, 3600, 3600, 4200, 4200, 4800, 5400},
     {3600, 3600, 4200, 4200, 4200, 4200, 4800, 5400},
     {4200, 4200, 4200, 4200, 4800, 4800, 4800, 5400}},
    {{300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300}},
    {{1800, 1800, 1800, 1800, 2400, 2400, 2400, 2400},
     {2400, 2400, 2400, 2400, 3000, 3000, 3000, 3000},
     {3000, 3000, 3000, 3000, 3600, 3600, 3600, 3600},
     {3600, 3600, 3600, 3600, 4200, 4200, 4200, 4200}},
    {{600, 600, 600, 600, 1200, 1200, 1200, 1200},
     {1200, 1200, 1200, 1200, 1800, 1800, 1800, 1800},
     {1200, 1200, 1800, 1800, 1800, 1800, 2400, 2400},
     {1800, 1800, 1800, 1800, 1800, 2400, 2400, 3000}},
    {{1800, 1800, 1800, 1800, 2400, 2400, 2400, 2400},
     {2400, 2400, 2400, 2400, 3000, 3000, 3000, 3000},
     {3000, 3000, 3000, 3000, 3600, 3600, 3600, 3600},
     {3600, 3600, 3600, 3600, 4200, 4200, 4200, 4200}},
    {{600, 600, 1200, 1200, 1200, 1200, 1200, 1200},
     {1200, 1200, 1200, 1800, 1800, 1800, 1800, 1800},
     {1200, 1200, 1800, 1800, 1800, 1800, 2400, 2400},
     {1800, 1800, 1800, 1800, 1800, 2400, 2400, 3000}},
    {{600, 600, 1200, 1200, 1200, 1200, 1200, 1200},
     {1200, 1200, 1200, 1800, 1800, 1800, 1800, 1800},
     {1200, 1200, 1800, 1800, 1800, 1800, 2400, 2400},
     {1800, 1800, 1800, 1800, 1800, 2400, 2400, 3000}},
    {{300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300}},
    {{600, 600, 1200, 1200, 1200, 1200, 1200, 1200},
     {1200, 1200, 1200, 1800, 1800, 1800, 1800, 1800},
     {1200, 1200, 1800, 1800, 1800, 1800, 2400, 2400},
     {1800, 1800, 1800, 1800, 1800, 2400, 2400, 3000}},
    {{300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300}},
    {{600, 600, 1200, 1200, 1200, 1200, 1200, 1200},
     {1200, 1200, 1200, 1800, 1800, 1800, 1800, 1800},
     {1200, 1200, 1800, 1800, 1800, 1800, 2400, 2400},
     {1800, 1800, 1800, 1800, 1800, 2400, 2400, 3000}},
    {{300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300},
     {300, 300, 300, 300, 300, 300, 300, 300}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
    {{0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}},
};

u8 D_006FB3E0[48][4] = {
    {0, 0, 0, 0},          {1, 1, 0, 0},          {2, 2, 0, 0},          {3, 3, 0, 0},          {4, 4, 5, 0},
    {5, 5, 0x14, 0},       {6, 6, 8, 0},          {7, 7, 0x1E, 0},       {8, 8, 0, 0},          {9, 9, 0, 0},
    {0x0A, 0x0A, 5, 0},    {0x0B, 0x0B, 0x0A, 0}, {0x0C, 0x0C, 0x14, 0}, {0x0D, 0x0D, 0x28, 0}, {0x0E, 0x0E, 0, 0},
    {0x0F, 0x0F, 0, 0},    {0x10, 0x10, 0, 0},    {0x11, 0x11, 0, 0},    {0x12, 0x12, 0x0A, 0}, {0x13, 0x13, 0x0A, 0},
    {0x14, 0x14, 0x14, 0}, {0x15, 0x15, 0x14, 0}, {0x16, 0x16, 0x19, 0}, {0x17, 0x17, 0x19, 0}, {0x18, 0x18, 0, 0},
    {0x19, 0x19, 0, 0},    {0x1A, 0x1A, 0, 0},    {0x1B, 0x1B, 0x0A, 0}, {0x1C, 0x1C, 2, 0},    {0x1D, 0x1D, 5, 0},
    {0x1E, 0x1E, 8, 0},    {0x1F, 0x1F, 0x14, 0}, {0x20, 0x20, 0, 0},    {0x21, 0x21, 0, 0},    {0x22, 0x22, 0, 0},
    {0x23, 0x23, 0, 0},    {0x24, 0x24, 0, 0},    {0x25, 0x25, 0, 0},    {0x26, 0x26, 0, 0},    {0x27, 0x27, 0, 0},
    {0x28, 0x28, 0, 0},    {0x29, 0x29, 0, 0},    {0x2A, 0x2A, 0, 0},    {0x2B, 0x2B, 0, 0},    {0x2C, 0x2C, 0, 0},
    {0x2D, 0x2D, 0, 0},    {0, 0, 0, 0},          {0, 0, 0, 0},
};
#endif

#ifndef VERSION_F2
void Actor_RunActionFive();
void actor_action_four_secondary_dispatch();
void actor_action_three_secondary_dispatch();
void func_0064A660();
#endif
void Char_ActAppear(Character *o);
void Char_StepWeaponAction();
void actor_action_six_secondary_initialize_and_tick();
#ifdef VERSION_F2
extern unsigned char Char_RunDeathAction[];
void Actor_RunActionFiveF2();
void func_0059CC00();
void func_00652CA0();
#endif

#ifdef VERSION_F2
void (*jtbl_006DECD0[14])(Character *o) = {
    (void (*)(Character *o))Char_ActAppear, (void (*)(Character *o))Char_RunKindStep,
    (void (*)(Character *o))Char_StepWeaponAction, (void (*)(Character *o))func_0059CC00,
    (void (*)(Character *o))Char_RunDeathAction, (void (*)(Character *o))Actor_RunActionFiveF2,
    (void (*)(Character *o))actor_action_six_secondary_initialize_and_tick, (void (*)(Character *o))func_00652CA0,
    (void (*)(Character *o))func_00640860, (void (*)(Character *o))func_00640860,
    (void (*)(Character *o))func_00640860, (void (*)(Character *o))func_00640860,
    (void (*)(Character *o))func_00640860, (void (*)(Character *o))func_00640860,
};
#else
/* Actions. */
void (*jtbl_006DECD0[14])(Character *o) = {
    (void (*)(Character *o))Char_ActAppear, (void (*)(Character *o))Char_RunKindStep,
    (void (*)(Character *o))Char_StepWeaponAction, (void (*)(Character *o))actor_action_three_secondary_dispatch,
    (void (*)(Character *o))actor_action_four_secondary_dispatch, (void (*)(Character *o))Actor_RunActionFive,
    (void (*)(Character *o))actor_action_six_secondary_initialize_and_tick, (void (*)(Character *o))func_0064A660,
    (void (*)(Character *o))actor_dispatch_noop, (void (*)(Character *o))actor_dispatch_noop,
    (void (*)(Character *o))actor_dispatch_noop, (void (*)(Character *o))actor_dispatch_noop,
    (void (*)(Character *o))actor_dispatch_noop, (void (*)(Character *o))actor_dispatch_noop,
};
#endif

#ifdef VERSION_F2
extern unsigned char Char_WalkToSpotThenHoldMotionWithFlag[];
extern unsigned char Char_StepGoIntoHiding[];
extern unsigned char Char_StepLeanOnPartner[];
extern unsigned char Char_StepPushRoomModel[];
extern unsigned char Char_StepClimbOnto[];
extern unsigned char Char_StepClimbDown[];
extern unsigned char Char_StepLieThenGetUp[];
extern unsigned char Char_StepHitByOwnDoor[];
extern unsigned char Char_StepStunned[];
extern unsigned char Char_StepScriptedStand[];
extern unsigned char Char_StepTurnRoundAtDoor[];
extern unsigned char Char_StepWalkInFromDoor[];
extern unsigned char Char_StepClimbOntoRoomModel[];
extern unsigned char Char_StepClimbOffRoomModel[];
void Char_AlignAction30ToGoal();
void Char_AlignAndHoldForPickupConfirm();
void Char_PlayConditionMotion();
void Char_PlayShortMotionThenStand();
void Char_ShoulderPartner();
void Char_SlideIntoSpotThenEndState();
void Char_StepCombineItems();
void Char_StepCrawlUnder();
void Char_StepDoorAlign();
void Char_StepDoorMotion();
void Char_StepDoorWalkOn();
void Char_StepGetRevived();
void Char_StepHoldMotionUntilTold();
void Char_StepLeaveLadder();
void Char_StepProbeWalkTo();
void Char_StepReleasePair();
void Char_StepReload();
void Char_StepRun(Character *o);
void Char_StepScriptedMotionD7();
void Char_StepScriptedMotionD8();
void Char_StepScriptedMotionD9();
void Char_StepSideRoll();
void Char_StepStand();
void Char_StepThrownDown();
void Char_StepTurn(Character *o);
void Char_StepTurnRound(Character *o);
void Char_StepWalk(Character *o);
void Char_UseHandItemAtDoorSpot();
void Char_WaitByGoalThenTurnAway();
void Char_WalkThroughDoorAndLeave();
void Char_WalkThroughDoorForActions42And65();
void Char_WalkToDoorSpotThenPlayMotion();
void Char_WalkToSpotThenPlayDoorEntry();
void Char_WalkToSpotThenPlayThreeMotions();
void Char_WalkToSpotThenSlideWithMotion();
void actor_action_one_state18_align();
void actor_action_one_state1e_motion_three();
void actor_action_one_state24_request_wait_and_motion_candidate();
void actor_action_one_state25_completion();
void actor_action_one_state2d_snap();
void actor_action_one_state30_clear_actor_active1_candidate();
void actor_action_one_state31_motion2017();
void actor_action_one_state39_anchor();
void actor_action_one_state4a_motion1010_hold();
void actor_action_one_state56_align_mode0();
void actor_action_one_state59_motion101a();
void actor_action_one_state5a_halfturn();
void actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate();
void actor_action_one_states21_22_motion();
void actor_action_one_states4b_4c_turn();
void actor_action_one_states53_54_55();
void actor_action_one_states_09_0a_0b();
void align_actor_then_play_descriptor2d3();
void align_actor_to_saved_goal();
void align_scripted_target_wait_then_move();
void align_state64_play_two_descriptors_turn();
void align_states71_72();
void align_then_play_descriptor399();
void clear_interaction_flags_play_ab9_pair();
void complete_interaction_and_wait_timed();
void delay_action3d_motion();
void delay_resource_release();
void f2_func_0055C520();
void finish_interaction_then_loop_ab9_pair();
void finish_shared_room_object_descriptor21b();
void func_0055C870();
void func_0055D440();
void func_0055D830();
void func_0055DA90();
void func_005FABC0();
void func_00605820();
void func_00606390();
void func_00607050();
void func_00608D70();
void func_0060E6C0();
void func_0063FC40();
void func_00641A80();
void func_00641C10();
void func_00644680();
void func_006448A0();
void func_00645DD0();
void func_00647490();
void func_006481F0();
void func_0064B9D0();
void func_0064BDD0();
void func_0064BF20();
void func_0064C1B0();
void func_0064C340();
void func_0064C4F0();
void hold_visual1e_secondary_descriptor();
void initialize_action3b_then_play();
void initialize_numeric_action27_contact();
void initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion();
void loop_ab9_pair_descriptor_plus_three();
void play_ab9_pair_descriptor_plus_four();
void play_ba0_ba4_flagged_action30();
void play_ba0_ba4_flagged_action30_c5();
void play_ba0_flagged_action30();
void play_ba0_flagged_action30_with_banks();
void play_d2_d3_recovery_motion();
void play_d4_d5_two_stage_motion();
void play_descriptor2e3_turn_half_circle();
void play_descriptor_2d6_with_task();
void play_descriptor_2dd_then_state_74();
void play_descriptor_2e1_then_return();
void play_descriptors39c_39e_clear_mask2();
void play_hidden_flag_action30();
void play_paired_related_actor_motion();
void play_resource_release_descriptors2d7_26e();
void play_side_motion_and_classify_collision();
void play_visual33_exit_descriptors();
void play_visual36_descriptors125_126();
void play_visual37_descriptorf6();
void play_visual3f_motion2034_and_emit_sound();
void play_visual_42_then_return();
void request_room_object_sound();
void send_object_action4_play_descriptor21d();
void snap_saved_target_and_loop_descriptor2d4();
void steer_by_state_75_76();
void steer_states77_78_79();
void steer_states7a_7b_7c();
void validate_room_object();
void validate_room_object_play_descriptor21c();
#endif

/* Char_TiltToGround samples ahead, left and right and compares the slope to up. */
Vec3 D_006DEC28 __attribute__((aligned(8))) = {
    0.0f, 0.0f, -40.0f,
};

Vec3 D_006DEC38 __attribute__((aligned(8))) = {
    0.0f, 0.0f, 40.0f,
};

Vec3 D_006DEC48 __attribute__((aligned(8))) = {
    0.0f, 0.0f, 40.0f,
};

Vec3 D_006DEC58 __attribute__((aligned(8))) = {
    0.0f, 1.0f, 0.0f,
};

#ifdef VERSION_F2
/* Action 1, character movement and scripted motions. */
CharStep jtbl_006DED10[226] = {
    (void (*)(Character *o))Char_StepStand, (void (*)(Character *o))Char_StepTurn,
    (void (*)(Character *o))Char_StepTurn, (void (*)(Character *o))Char_StepWalk,
    (void (*)(Character *o))Char_StepWalk, (void (*)(Character *o))Char_StepWalk,
    (void (*)(Character *o))Char_StepRun, (void (*)(Character *o))Char_StepRun, (void (*)(Character *o))Char_StepRun,
    (void (*)(Character *o))actor_action_one_states_09_0a_0b,
    (void (*)(Character *o))actor_action_one_states_09_0a_0b,
    (void (*)(Character *o))actor_action_one_states_09_0a_0b, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_StepStand, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))func_00641A80, (void (*)(Character *o))func_00641C10,
    (void (*)(Character *o))hold_visual1e_secondary_descriptor,
    (void (*)(Character *o))Char_WalkToSpotThenPlayThreeMotions, (void (*)(Character *o))Char_StepClimbOnto,
    (void (*)(Character *o))Char_StepClimbDown, (void (*)(Character *o))Char_StepTurnRound,
    (void (*)(Character *o))Char_StepPickUp, (void (*)(Character *o))Char_StepDoor,
    (void (*)(Character *o))actor_action_one_state18_align, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_AlignAndHoldForPickupConfirm, (void (*)(Character *o))func_00644680,
    (void (*)(Character *o))func_006448A0, (void (*)(Character *o))Char_StepTurnRoundAtDoor,
    (void (*)(Character *o))actor_action_one_state1e_motion_three, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_StepStand, (void (*)(Character *o))actor_action_one_states21_22_motion,
    (void (*)(Character *o))actor_action_one_states21_22_motion,
    (void (*)(Character *o))initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion,
    (void (*)(Character *o))actor_action_one_state24_request_wait_and_motion_candidate,
    (void (*)(Character *o))actor_action_one_state25_completion, (void (*)(Character *o))Char_StepDoorMotion,
    (void (*)(Character *o))Char_StepDoorMotion, (void (*)(Character *o))Char_StepDoorMotion,
    (void (*)(Character *o))Char_StepDoorMotion, (void (*)(Character *o))Char_StepDoorWalkOn,
    (void (*)(Character *o))func_00645DD0, (void (*)(Character *o))Char_StepWalkInFromDoor,
    (void (*)(Character *o))actor_action_one_state2d_snap, (void (*)(Character *o))Char_StepHoldMotionUntilTold,
    (void (*)(Character *o))Char_StepTakeInHand,
    (void (*)(Character *o))actor_action_one_state30_clear_actor_active1_candidate,
    (void (*)(Character *o))actor_action_one_state31_motion2017, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_StepDoorAlign, (void (*)(Character *o))func_006481F0,
    (void (*)(Character *o))Char_StepLeaveLadder, (void (*)(Character *o))Char_StepClimbOntoRoomModel,
    (void (*)(Character *o))Char_StepClimbOffRoomModel, (void (*)(Character *o))Char_StepReload,
    (void (*)(Character *o))actor_action_one_state39_anchor, (void (*)(Character *o))Char_StepProbeWalkTo,
    (void (*)(Character *o))Char_StepClimbDown, (void (*)(Character *o))play_visual_42_then_return,
    (void (*)(Character *o))func_0060E6C0, (void (*)(Character *o))Char_StepReload,
    (void (*)(Character *o))Char_StepReload, (void (*)(Character *o))Char_StepCombineItems,
    (void (*)(Character *o))Char_StepClimbDown, (void (*)(Character *o))Char_WalkThroughDoorForActions42And65,
    (void (*)(Character *o))Char_StepCrawlUnder, (void (*)(Character *o))func_0063FC40,
    (void (*)(Character *o))func_00647490, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_StepClimbOnto, (void (*)(Character *o))func_0064B9D0,
    (void (*)(Character *o))func_0064B9D0, (void (*)(Character *o))actor_action_one_state4a_motion1010_hold,
    (void (*)(Character *o))actor_action_one_states4b_4c_turn,
    (void (*)(Character *o))actor_action_one_states4b_4c_turn, (void (*)(Character *o))func_0064BDD0,
    (void (*)(Character *o))func_0064BDD0, (void (*)(Character *o))func_0064BDD0,
    (void (*)(Character *o))func_0064BF20, (void (*)(Character *o))func_0064BF20,
    (void (*)(Character *o))func_0064BF20, (void (*)(Character *o))actor_action_one_states53_54_55,
    (void (*)(Character *o))actor_action_one_states53_54_55, (void (*)(Character *o))actor_action_one_states53_54_55,
    (void (*)(Character *o))func_0064C1B0, (void (*)(Character *o))func_0064C340,
    (void (*)(Character *o))func_0064C4F0, (void (*)(Character *o))actor_action_one_state59_motion101a,
    (void (*)(Character *o))actor_action_one_state5a_halfturn, (void (*)(Character *o))func_0063FC40,
    (void (*)(Character *o))func_00647490, (void (*)(Character *o))Char_StepDoorAlign,
    (void (*)(Character *o))Char_StepLeaveLadder,
    (void (*)(Character *o))actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate,
    (void (*)(Character *o))Char_StepLieThenGetUp, (void (*)(Character *o))align_scripted_target_wait_then_move,
    (void (*)(Character *o))Char_PlayConditionMotion, (void (*)(Character *o))Char_StepLeaveLadder,
    (void (*)(Character *o))align_state64_play_two_descriptors_turn,
    (void (*)(Character *o))Char_WalkThroughDoorForActions42And65, (void (*)(Character *o))Char_StepCrawlUnder,
    (void (*)(Character *o))Char_WalkThroughDoorAndLeave, (void (*)(Character *o))Char_StepWalkInFromDoor,
    (void (*)(Character *o))Char_StepDoorMotion, (void (*)(Character *o))Char_StepDoorMotion,
    (void (*)(Character *o))align_actor_then_play_descriptor2d3, (void (*)(Character *o))Char_StepGoIntoHiding,
    (void (*)(Character *o))func_00605820, (void (*)(Character *o))play_resource_release_descriptors2d7_26e,
    (void (*)(Character *o))play_descriptor_2d6_with_task,
    (void (*)(Character *o))snap_saved_target_and_loop_descriptor2d4, (void (*)(Character *o))align_states71_72,
    (void (*)(Character *o))align_states71_72, (void (*)(Character *o))align_states71_72,
    (void (*)(Character *o))func_00606390, (void (*)(Character *o))steer_by_state_75_76,
    (void (*)(Character *o))steer_by_state_75_76, (void (*)(Character *o))steer_states77_78_79,
    (void (*)(Character *o))steer_states77_78_79, (void (*)(Character *o))steer_states77_78_79,
    (void (*)(Character *o))steer_states7a_7b_7c, (void (*)(Character *o))steer_states7a_7b_7c,
    (void (*)(Character *o))steer_states7a_7b_7c, (void (*)(Character *o))play_descriptor_2dd_then_state_74,
    (void (*)(Character *o))play_descriptor_2e1_then_return, (void (*)(Character *o))align_then_play_descriptor399,
    (void (*)(Character *o))play_descriptors39c_39e_clear_mask2, (void (*)(Character *o))func_00607050,
    (void (*)(Character *o))play_side_motion_and_classify_collision,
    (void (*)(Character *o))play_side_motion_and_classify_collision,
    (void (*)(Character *o))play_ba0_flagged_action30_with_banks, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_StepStand, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_WalkToSpotThenPlayDoorEntry,
    (void (*)(Character *o))finish_interaction_then_loop_ab9_pair,
    (void (*)(Character *o))clear_interaction_flags_play_ab9_pair,
    (void (*)(Character *o))loop_ab9_pair_descriptor_plus_three,
    (void (*)(Character *o))play_ab9_pair_descriptor_plus_four, (void (*)(Character *o))func_005FABC0,
    (void (*)(Character *o))actor_action_one_state56_align_mode0,
    (void (*)(Character *o))actor_action_one_state56_align_mode0,
    (void (*)(Character *o))complete_interaction_and_wait_timed,
    (void (*)(Character *o))complete_interaction_and_wait_timed,
    (void (*)(Character *o))play_visual33_exit_descriptors, (void (*)(Character *o))play_visual33_exit_descriptors,
    (void (*)(Character *o))play_visual33_exit_descriptors, (void (*)(Character *o))play_visual33_exit_descriptors,
    (void (*)(Character *o))Char_StepStand, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))func_00608D70, (void (*)(Character *o))func_00608D70,
    (void (*)(Character *o))func_00608D70, (void (*)(Character *o))func_00608D70,
    (void (*)(Character *o))func_00608D70, (void (*)(Character *o))func_00608D70,
    (void (*)(Character *o))func_00608D70, (void (*)(Character *o))func_00608D70,
    (void (*)(Character *o))func_00608D70, (void (*)(Character *o))Char_ShoulderPartner,
    (void (*)(Character *o))Char_StepReleasePair, (void (*)(Character *o))Char_StepLeanOnPartner,
    (void (*)(Character *o))Char_StepLeanOnPartner, (void (*)(Character *o))Char_StepLeanOnPartner,
    (void (*)(Character *o))Char_StepLeanOnPartner, (void (*)(Character *o))Char_StepLeanOnPartner,
    (void (*)(Character *o))Char_StepLeanOnPartner, (void (*)(Character *o))Char_StepLeanOnPartner,
    (void (*)(Character *o))Char_StepLeanOnPartner, (void (*)(Character *o))Char_StepLeanOnPartner,
    (void (*)(Character *o))Char_StepLeanOnPartner, (void (*)(Character *o))Char_StepGetRevived,
    (void (*)(Character *o))validate_room_object, (void (*)(Character *o))validate_room_object_play_descriptor21c,
    (void (*)(Character *o))request_room_object_sound, (void (*)(Character *o))send_object_action4_play_descriptor21d,
    (void (*)(Character *o))Char_StepPushRoomModel, (void (*)(Character *o))Char_StepHitByOwnDoor,
    (void (*)(Character *o))finish_shared_room_object_descriptor21b, (void (*)(Character *o))Char_StepReleasePair,
    (void (*)(Character *o))play_visual36_descriptors125_126, (void (*)(Character *o))play_visual37_descriptorf6,
    (void (*)(Character *o))play_visual3f_motion2034_and_emit_sound, (void (*)(Character *o))Char_StepStunned,
    (void (*)(Character *o))Char_StepScriptedStand, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_StepStand, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_SlideIntoSpotThenEndState, (void (*)(Character *o))f2_func_0055C520,
    (void (*)(Character *o))play_hidden_flag_action30, (void (*)(Character *o))func_0055C870,
    (void (*)(Character *o))Char_AlignAction30ToGoal, (void (*)(Character *o))Char_WaitByGoalThenTurnAway,
    (void (*)(Character *o))delay_action3d_motion, (void (*)(Character *o))func_0055D440,
    (void (*)(Character *o))play_ba0_flagged_action30, (void (*)(Character *o))play_ba0_ba4_flagged_action30,
    (void (*)(Character *o))func_0055D830, (void (*)(Character *o))play_ba0_ba4_flagged_action30_c5,
    (void (*)(Character *o))func_0055DA90, (void (*)(Character *o))play_paired_related_actor_motion,
    (void (*)(Character *o))initialize_action3b_then_play,
    (void (*)(Character *o))initialize_numeric_action27_contact, (void (*)(Character *o))align_actor_to_saved_goal,
    (void (*)(Character *o))align_actor_to_saved_goal, (void (*)(Character *o))Char_StepSideRoll,
    (void (*)(Character *o))Char_StepSideRoll, (void (*)(Character *o))play_d2_d3_recovery_motion,
    (void (*)(Character *o))play_d2_d3_recovery_motion, (void (*)(Character *o))play_d4_d5_two_stage_motion,
    (void (*)(Character *o))play_d4_d5_two_stage_motion, (void (*)(Character *o))Char_StepThrownDown,
    (void (*)(Character *o))Char_StepScriptedMotionD7, (void (*)(Character *o))Char_StepScriptedMotionD8,
    (void (*)(Character *o))Char_StepScriptedMotionD9, (void (*)(Character *o))Char_WalkToSpotThenSlideWithMotion,
    (void (*)(Character *o))Char_PlayShortMotionThenStand, (void (*)(Character *o))Char_WalkToDoorSpotThenPlayMotion,
    (void (*)(Character *o))Char_StepReleasePair, (void (*)(Character *o))play_descriptor2e3_turn_half_circle,
    (void (*)(Character *o))Char_WalkToSpotThenHoldMotionWithFlag, (void (*)(Character *o))delay_resource_release,
    (void (*)(Character *o))Char_UseHandItemAtDoorSpot,
};
#else
/* Straight ahead: Char_GuardBlockFrontHit turns it to the hitter's heading. */
Vec3 gGuardAheadDir __attribute__((aligned(8))) = {
    0.0f, 0.0f, 1.0f,
};
#endif

#ifndef VERSION_F2
extern u8 Char_AlignAction30ToGoal[];
extern u8 Char_AlignAndHoldForPickupConfirm[];
extern u8 Char_ClimbToDoorLevelThenPlayAction[];
extern u8 Char_FallDownLieAndGetUp[];
extern u8 Char_PlayShortMotionThenStand[];
extern u8 Char_PushTogether[];
extern u8 Char_ShoulderPartner[];
extern u8 Char_SlideIntoSpotThenEndState[];
extern u8 Char_StepBeingRevived[];
extern u8 Char_StepCombineItems[];
extern u8 Char_StepCrawlUnder[];
extern u8 Char_StepDoorAlign[];
extern u8 Char_StepDoorMotion[];
extern u8 Char_StepDoorWalkOn[];
extern u8 Char_StepGetRevived[];
extern u8 Char_StepProbeWalkTo[];
extern u8 Char_StepReleasePair[];
extern u8 Char_StepReload[];
extern u8 Char_StepScriptedPickUp[];
extern u8 Char_StepSideRoll[];
extern u8 Char_StepSinkToDeath[];
extern u8 Char_StepStand[];
extern u8 Char_UseHandItemAtDoorSpot[];
extern u8 Char_WaitByGoalThenTurnAway[];
extern u8 Char_WalkOnThroughDoorway[];
extern u8 Char_WalkThroughDoorAndLeave[];
extern u8 Char_WalkThroughDoorForActions42And65[];
extern u8 Char_WalkToDoorSpotThenPlayMotion[];
extern u8 Char_WalkToSpotThenHoldMotionWithFlag[];
extern u8 Char_WalkToSpotThenPlayDoorEntry[];
extern u8 Char_WalkToSpotThenPlayThreeMotions[];
extern u8 Char_WalkToSpotThenSlideForActions13And47[];
extern u8 Char_WalkToSpotThenSlideWithDoorMotion[];
extern u8 Char_WalkToSpotThenSlideWithMotion[];
extern u8 actor_action_one_state0c_secondary_noop[];
extern u8 actor_action_one_state0f_motion205d[];
extern u8 actor_action_one_state10_motion205e[];
extern u8 actor_action_one_state18_align[];
extern u8 actor_action_one_state19_secondary_noop[];
extern u8 actor_action_one_state1b_root_distance[];
extern u8 actor_action_one_state1c_motion204c[];
extern u8 actor_action_one_state1d_motion_three[];
extern u8 actor_action_one_state1e_motion_three[];
extern u8 actor_action_one_state1f_secondary_noop[];
extern u8 actor_action_one_state20_motion204d[];
extern u8 actor_action_one_state24_request_wait_and_motion_candidate[];
extern u8 actor_action_one_state25_completion[];
extern u8 actor_action_one_state2d_snap[];
extern u8 actor_action_one_state30_clear_actor_active1_candidate[];
extern u8 actor_action_one_state31_motion2017[];
extern u8 actor_action_one_state32_noop[];
extern u8 actor_action_one_state34_motion205f_hold[];
extern u8 actor_action_one_state36_align[];
extern u8 actor_action_one_state37_disable[];
extern u8 actor_action_one_state39_anchor[];
extern u8 actor_action_one_state46_motion2018[];
extern u8 actor_action_one_state4a_motion1010_hold[];
extern u8 actor_action_one_state56_align_mode0[];
extern u8 actor_action_one_state57_align_mode3[];
extern u8 actor_action_one_state58_vertical[];
extern u8 actor_action_one_state59_motion101a[];
extern u8 actor_action_one_state5a_halfturn[];
extern u8 actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate[];
extern u8 actor_action_one_state62_class[];
extern u8 actor_action_one_states21_22_motion[];
extern u8 actor_action_one_states45_5c_consume[];
extern u8 actor_action_one_states48_49_direct[];
extern u8 actor_action_one_states4b_4c_turn[];
extern u8 actor_action_one_states4d_4e_4f[];
extern u8 actor_action_one_states50_51_52[];
extern u8 actor_action_one_states53_54_55[];
extern u8 actor_action_one_states_09_0a_0b[];
extern u8 actor_motion02fe_phase_sequence[];
extern u8 actor_phase_sequence_motion02fc[];
extern u8 actor_phase_sequence_motion02fd[];
extern u8 align_actor_then_play_descriptor2d3[];
extern u8 align_actor_to_saved_goal[];
extern u8 align_scripted_target_wait_then_move[];
extern u8 align_state64_play_two_descriptors_turn[];
extern u8 align_states71_72[];
extern u8 align_states8e_8f[];
extern u8 align_then_play_descriptor399[];
extern u8 clear_interaction_flags_play_ab9_pair[];
extern u8 complete_interaction_and_wait_timed[];
extern u8 delay_action3d_motion[];
extern u8 delay_resource_release[];
extern u8 finish_interaction_then_loop_ab9_pair[];
extern u8 finish_shared_room_object_descriptor21b[];
extern u8 func_005FABC0[];
extern u8 func_005FBF80[];
extern u8 func_0063F5D0[];
extern u8 func_0063FC40[];
extern u8 hold_action30_descriptor7092c8[];
extern u8 hold_action30_descriptor7092d8[];
extern u8 hold_visual1e_secondary_descriptor[];
extern u8 initialize_action2a_motion[];
extern u8 initialize_action2a_motion_transition[];
extern u8 initialize_action3b_then_play[];
extern u8 initialize_numeric_action27_contact[];
extern u8 initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion[];
extern u8 initialize_resource_flag[];
extern u8 initialize_visual31_and_loop[];
extern u8 initialize_visual_state2d[];
extern u8 loop_ab9_pair_descriptor_plus_three[];
extern u8 play_ab9_pair_descriptor_plus_four[];
extern u8 play_action2a_descriptor709268[];
extern u8 play_action2a_descriptor709270[];
extern u8 play_action30_descriptor709288[];
extern u8 play_action30_descriptor709298[];
extern u8 play_ba0_ba4_flagged_action30[];
extern u8 play_ba0_ba4_flagged_action30_c5[];
extern u8 play_ba0_flagged_action30[];
extern u8 play_d2_d3_recovery_motion[];
extern u8 play_d4_d5_two_stage_motion[];
extern u8 play_descriptor2e3_turn_half_circle[];
extern u8 play_descriptor_2d6_with_task[];
extern u8 play_descriptor_2dd_then_state_74[];
extern u8 play_descriptor_2e1_then_return[];
extern u8 play_descriptors39c_39e_clear_mask2[];
extern u8 play_hidden_flag_action30[];
extern u8 play_numeric_action2a_descriptor[];
extern u8 play_paired_related_actor_motion[];
extern u8 play_resource_flagged_descriptor2d5[];
extern u8 play_resource_release_descriptors2d7_26e[];
extern u8 play_side_motion_and_classify_collision[];
extern u8 play_single_descriptor10_transition[];
extern u8 play_visual33_exit_descriptors[];
extern u8 play_visual34_descriptor16d[];
extern u8 play_visual34_descriptor16e[];
extern u8 play_visual36_descriptors125_126[];
extern u8 play_visual37_descriptorf6[];
extern u8 play_visual3f_motion2034_and_emit_sound[];
extern u8 play_visual_42_then_return[];
extern u8 request_room_object_sound[];
extern u8 send_object_action4_play_descriptor21d[];
extern u8 snap_saved_target_and_loop_descriptor2d4[];
extern u8 steer_by_state_75_76[];
extern u8 steer_states77_78_79[];
extern u8 steer_states7a_7b_7c[];
extern u8 validate_room_object[];
extern u8 validate_room_object_play_descriptor21c[];

s32 Char_CheckNothingInStep19();

s32 Char_CheckObstacleInStep3A();

s32 Char_CheckStandActions();

s32 Char_CheckStep1AConfirm();

s32 Char_CheckStep1DConfirm();

s32 Char_CheckStep2CInterrupt();

s32 Char_CheckStepEndButton();

s32 Char_CheckZonesInStep16();

s32 Char_CheckZonesInStep39();

s32 Char_ChooseActionBackingAway();

s32 Char_ChooseActionQuickTurning();

s32 Char_ChooseActionReadyBackingAway();

s32 Char_ChooseActionReadyRunning();

s32 Char_ChooseActionReadyTurnBackAway();

s32 Char_ChooseActionReadyTurningOnSpot();

s32 Char_ChooseActionReadyTurningRunning();

s32 Char_ChooseActionReadyTurningWalking();

s32 Char_ChooseActionReadyWalking();

s32 Char_ChooseActionRunning();

s32 Char_ChooseActionStep0C();

s32 Char_ChooseActionSteps0D0E();

s32 Char_ChooseActionSteps0F1034();

s32 Char_ChooseActionStopping();

s32 Char_ChooseActionTurningBackingAway();

s32 Char_ChooseActionTurningOnSpot();

s32 Char_ChooseActionTurningRunning();

s32 Char_ChooseActionTurningWalking();

s32 Char_ChooseActionWalking();

s32 Char_JoinSharedObjectPush();

s32 Char_StepAlwaysZero();

s32 Char_TryZoneOrIdleAction();

s32 Char_WaitForServerAnswer();

s32 actor_action_one_ce2_f80_transition();

s32 actor_category_zero_transition_predicate_candidate_005F7CA0();

s32 actor_category_zero_transition_predicate_candidate_005F7CE0();

s32 actor_category_zero_transition_predicate_candidate_005F7D20();

s32 actor_category_zero_transition_predicate_candidate_005F7E80();

s32 arbitrate_shared_object();

s32 choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window();

s32 consume_control_requests_then_choose_d0_d1_or_primary_three_state14();

s32 coordinate_phase_two_against_eight_roster_actor_states_c4_c5_c8_c9();

s32 enter_primary_one_state_bc();

s32 enter_primary_one_state_cd_when_f7c_bit4_is_set();

s32 enter_primary_one_state_cd_when_f7c_bit8_is_set();

s32 func_0054E960();

s32 func_0054E970();

s32 func_0054E980();

s32 func_00558920();

s32 func_00558A40();

s32 func_00558A50();

s32 func_00558BE0();

s32 func_00558BF0();

s32 func_00558C00();

s32 func_00558C10();

s32 func_00558D00();

s32 func_00558E50();

s32 func_00558E60();

s32 func_00559000();

s32 func_00559010();

s32 func_005F5520();

s32 func_005F5530();

s32 func_005F55C0();

s32 func_005F55D0();

s32 func_005F55E0();

s32 func_005F55F0();

s32 func_005F5600();

s32 func_005F5CF0();

s32 func_005F5D00();

s32 func_005F5D10();

s32 func_005F5D60();

s32 func_005F5FE0();

s32 func_005F6040();

s32 func_005F60A0();

s32 func_005F60B0();

s32 func_005F60C0();

s32 func_005F61B0();

s32 func_005F7770();

s32 func_005F7780();

s32 func_005F7D60();

s32 func_0068F680();

s32 interrupt_metric_state_to_bc();

s32 interrupt_on_early_roster_c3_else_consume_metric_with_old_zero_timeout();

s32 interrupt_to_c4_on_roster_c3_phase_two_else_consume_twenty_metric_units();

s32 preempt_actor_category_zero_control();

s32 preempt_actor_control_chain();

s32 preempt_actor_control_chain_or_select();

s32 preempt_actor_control_chain_or_select_secondary74_when_f80_bit1_clear_candidate();

s32 preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate();

s32 preempt_actor_reduced_control_chain_or_select_secondary74_when_f80_bit2_clear_candidate();

s32 return_zero_o2_terminal_adapter();

s32 roll_gauge_boost_or_reset();

s32 route_actor_by_stick();

s32 route_actor_f78_flag_to_d10_mode_and_optional_secondary6e_candidate();

s32 route_control_request();

s32 route_related_actor_release();

s32 route_room_object_request_count_and_direction_states_candidate();

s32 route_shared_room_object_flag_owner_and_phase3_direction_candidate();

s32 seed_actor_cdd_and_edge_timer();

s32 select_actor_secondary81_from_f7c_bit4_candidate();

s32 select_actor_secondary81_from_f7c_bit8_candidate();

s32 select_actor_secondary8a_from_second_f80_bit1_clear_adapter_candidate();

s32 select_actor_secondary8a_when_f80_bit1_clear_candidate();

s32 tick_actor_cdd_metric_and_enter_d8();

s32 tick_actor_cdd_metric_and_enter_d9();

s32 wait_for_item_action_confirmation();
void Char_PrioritizeControls();
void Char_SteerPair();
void Char_StepCddEdgeAction();
void Char_StepClip101CRelease();
void Char_StepRun(Character *o);
void Char_StepTurn(Character *o);
void Char_StepTurnRound(Character *o);
void Char_StepWalk(Character *o);
#endif

#ifdef VERSION_F2
void *D_006DB890[4] = {
    (void *)0x249bc0, (void *)0x249bc8, (void *)0x249bcc, (void *)0x249bd0,
};

u32 D_00728780[20] = {
    0x01F401F4U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x01F401F4U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x01F401F4U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00800080U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007287D0[20] = {
    0x80028002U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x80028002U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00500050U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00500050U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728820[20] = {
    0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00500050U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00400040U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728870[20] = {
    0x80038003U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x80038003U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00820082U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00820082U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007288C0[20] = {
    0x00400040U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00400040U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00400040U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00400040U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728910[20] = {
    0x00790079U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00790079U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00790079U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00790079U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728960[20] = {
    0x00800080U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00800080U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00800080U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00800080U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007289B0[20] = {
    0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728A00[20] = {
    0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

s16 D_006E7210[4][13] = {
    { 500, 500, -32768, -32767, 546, 546, 500, -32768, 436, 500, -32767, 436, 256 },
    { 500, 500, -32768, -32767, 546, 546, 500, -32768, 436, 500, -32767, 436, 256 },
    { 500, 500, -32768, -32768, 436, 436, 500, -32768, 436, 500, -32767, 436, 256 },
    { 256, 256, 256, 256, 256, 256, 256, 256, 256, 256, 256, 256, 256 },
};

s16 D_006E7280[4][8] = {
    { 292, 303, 546, 546, 546, 546, 546, 546 },
    { 436, 436, 436, 436, 436, 445, 445, 445 },
    { 145, 120, 120, 110, 125, 130, 130, 120 },
    { 220, 200, 220, 170, 210, 200, 190, 200 },
};

s16 *D_006E72E0[12] = {
    (s16 *)D_00728780, (s16 *)D_007287D0, (s16 *)D_00728820, (s16 *)D_00728870, (s16 *)D_007288C0, (s16 *)D_00728910,
    (s16 *)D_00728960, (s16 *)D_007289B0, (s16 *)D_00728A00, NULL, NULL, NULL,
};

u32 D_00728B30[20] = {
    0x01F401F4U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x01F401F4U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x01F401F4U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00EA00EAU,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728B80[20] = {
    0x80008000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x80008000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x016C016CU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00500050U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728BD0[20] = {
    0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00500050U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00400040U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728C20[20] = {
    0x80018001U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x80018001U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x01A401A4U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00600060U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728C70[20] = {
    0x00400040U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00400040U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00400040U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00400040U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728CC0[20] = {
    0x00790079U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00790079U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00790079U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00790079U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728D10[20] = {
    0x00800080U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00800080U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00800080U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00800080U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728D60[20] = {
    0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728DB0[20] = {
    0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00A000A0U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00A000A0U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

s16 D_006E7630[2][8] = {
    { 364, 364, 364, 364, 364, 364, 364, 364 },
    { 420, 420, 420, 420, 420, 420, 420, 420 },
};

s16 *D_006E7690[12] = {
    (s16 *)D_00728B30, (s16 *)D_00728B80, (s16 *)D_00728BD0, (s16 *)D_00728C20, (s16 *)D_00728C70, (s16 *)D_00728CC0,
    (s16 *)D_00728D10, (s16 *)D_00728D60, (s16 *)D_00728DB0, NULL, NULL, NULL,
};

s16 D_006E76C0[16] = {
    200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 0, 0, 0, 0, 0, 0,
};

f32 D_006E76F0[2][4][6] = {
    {
        { 30.0f, 30.0f, 30.0f, 30.0f, 30.0f, 30.0f },
        { 30.0f, 30.0f, 30.0f, 30.0f, 30.0f, 30.0f },
        { 40.0f, 40.0f, 40.0f, 36.0f, 36.0f, 40.0f },
        { 34.0f, 34.0f, 34.0f, 34.0f, 34.0f, 34.0f },
    },
    {
        { 20.0f, 20.0f, 30.0f, 30.0f, 30.0f, 30.0f },
        { 20.0f, 20.0f, 30.0f, 30.0f, 30.0f, 30.0f },
        { 38.0f, 38.0f, 40.0f, 36.0f, 36.0f, 40.0f },
        { 38.0f, 38.0f, 38.0f, 38.0f, 38.0f, 38.0f },
    },
};
#else
void (*gActionOneStepChecks[264])(Character *o) = {
    (void (*)(Character *o))Char_CheckStandActions, (void (*)(Character *o))Char_ChooseActionTurningOnSpot,
    (void (*)(Character *o))Char_ChooseActionTurningOnSpot, (void (*)(Character *o))Char_ChooseActionWalking,
    (void (*)(Character *o))Char_ChooseActionTurningWalking, (void (*)(Character *o))Char_ChooseActionTurningWalking,
    (void (*)(Character *o))Char_ChooseActionRunning, (void (*)(Character *o))Char_ChooseActionTurningRunning,
    (void (*)(Character *o))Char_ChooseActionTurningRunning, (void (*)(Character *o))Char_ChooseActionBackingAway,
    (void (*)(Character *o))Char_ChooseActionTurningBackingAway,
    (void (*)(Character *o))Char_ChooseActionTurningBackingAway, (void (*)(Character *o))Char_ChooseActionStep0C,
    (void (*)(Character *o))Char_ChooseActionSteps0D0E, (void (*)(Character *o))Char_ChooseActionSteps0D0E,
    (void (*)(Character *o))Char_ChooseActionSteps0F1034, (void (*)(Character *o))Char_ChooseActionSteps0F1034,
    (void (*)(Character *o))route_actor_by_stick, (void (*)(Character *o))func_0068F680,
    (void (*)(Character *o))actor_action_one_ce2_f80_transition,
    (void (*)(Character *o))actor_action_one_ce2_f80_transition,
    (void (*)(Character *o))Char_ChooseActionQuickTurning, (void (*)(Character *o))Char_CheckZonesInStep16,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_CheckNothingInStep19, (void (*)(Character *o))Char_CheckStep1AConfirm,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_TryZoneOrIdleAction,
    (void (*)(Character *o))Char_CheckStep1DConfirm, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_TryZoneOrIdleAction,
    (void (*)(Character *o))Char_TryZoneOrIdleAction, (void (*)(Character *o))Char_TryZoneOrIdleAction,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))wait_for_item_action_confirmation,
    (void (*)(Character *o))Char_TryZoneOrIdleAction, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_CheckStep2CInterrupt,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_TryZoneOrIdleAction, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_TryZoneOrIdleAction, (void (*)(Character *o))Char_ChooseActionStopping,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_ChooseActionSteps0F1034,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_WaitForServerAnswer,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_TryZoneOrIdleAction,
    (void (*)(Character *o))Char_CheckZonesInStep39, (void (*)(Character *o))Char_CheckObstacleInStep3A,
    (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))actor_category_zero_transition_predicate_candidate_005F7E80,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_CheckStepEndButton,
    (void (*)(Character *o))Char_CheckStepEndButton, (void (*)(Character *o))Char_CheckStepEndButton,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_CheckStandActions,
    (void (*)(Character *o))actor_action_one_ce2_f80_transition, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_PrioritizeControls,
    (void (*)(Character *o))Char_ChooseActionReadyTurningOnSpot,
    (void (*)(Character *o))Char_ChooseActionReadyTurningOnSpot,
    (void (*)(Character *o))Char_ChooseActionReadyWalking,
    (void (*)(Character *o))Char_ChooseActionReadyTurningWalking,
    (void (*)(Character *o))Char_ChooseActionReadyTurningWalking,
    (void (*)(Character *o))Char_ChooseActionReadyRunning,
    (void (*)(Character *o))Char_ChooseActionReadyTurningRunning,
    (void (*)(Character *o))Char_ChooseActionReadyTurningRunning,
    (void (*)(Character *o))Char_ChooseActionReadyBackingAway,
    (void (*)(Character *o))Char_ChooseActionReadyTurnBackAway,
    (void (*)(Character *o))Char_ChooseActionReadyTurnBackAway, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepClip101CRelease,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))actor_category_zero_transition_predicate_candidate_005F7CE0,
    (void (*)(Character *o))func_005F7D60, (void (*)(Character *o))actor_action_one_ce2_f80_transition,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))func_005F5520, (void (*)(Character *o))func_005F5530,
    (void (*)(Character *o))route_actor_f78_flag_to_d10_mode_and_optional_secondary6e_candidate,
    (void (*)(Character *o))func_005F55C0, (void (*)(Character *o))func_005F55D0,
    (void (*)(Character *o))func_005F55E0, (void (*)(Character *o))func_005F5600,
    (void (*)(Character *o))func_005F5600, (void (*)(Character *o))func_005F5600,
    (void (*)(Character *o))preempt_actor_category_zero_control, (void (*)(Character *o))preempt_actor_control_chain,
    (void (*)(Character *o))preempt_actor_control_chain,
    (void (*)(Character *o))preempt_actor_control_chain_or_select_secondary74_when_f80_bit1_clear_candidate,
    (void (*)(Character *o))preempt_actor_control_chain_or_select,
    (void (*)(Character *o))preempt_actor_control_chain_or_select,
    (void (*)(Character *o))preempt_actor_reduced_control_chain_or_select_secondary74_when_f80_bit2_clear_candidate,
    (void (*)(Character *o))preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate,
    (void (*)(Character *o))preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate,
    (void (*)(Character *o))func_005F5CF0, (void (*)(Character *o))func_005F5D00,
    (void (*)(Character *o))seed_actor_cdd_and_edge_timer, (void (*)(Character *o))func_005F5D60,
    (void (*)(Character *o))Char_StepCddEdgeAction,
    (void (*)(Character *o))select_actor_secondary81_from_f7c_bit8_candidate,
    (void (*)(Character *o))select_actor_secondary81_from_f7c_bit4_candidate,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))func_005F5FE0,
    (void (*)(Character *o))select_actor_secondary8a_when_f80_bit1_clear_candidate,
    (void (*)(Character *o))func_005F6040,
    (void (*)(Character *o))select_actor_secondary8a_from_second_f80_bit1_clear_adapter_candidate,
    (void (*)(Character *o))func_005F60A0, (void (*)(Character *o))func_005F60B0,
    (void (*)(Character *o))func_005F60C0, (void (*)(Character *o))func_005F60C0,
    (void (*)(Character *o))route_control_request, (void (*)(Character *o))route_control_request,
    (void (*)(Character *o))func_005F61B0, (void (*)(Character *o))func_005F61B0,
    (void (*)(Character *o))func_005F61B0, (void (*)(Character *o))func_005F61B0,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_SteerPair, (void (*)(Character *o))Char_SteerPair,
    (void (*)(Character *o))Char_SteerPair, (void (*)(Character *o))Char_SteerPair,
    (void (*)(Character *o))Char_SteerPair, (void (*)(Character *o))Char_SteerPair,
    (void (*)(Character *o))Char_SteerPair, (void (*)(Character *o))Char_SteerPair,
    (void (*)(Character *o))Char_SteerPair, (void (*)(Character *o))Char_SteerPair,
    (void (*)(Character *o))Char_SteerPair, (void (*)(Character *o))route_related_actor_release,
    (void (*)(Character *o))route_related_actor_release, (void (*)(Character *o))route_related_actor_release,
    (void (*)(Character *o))route_related_actor_release, (void (*)(Character *o))route_related_actor_release,
    (void (*)(Character *o))route_related_actor_release, (void (*)(Character *o))route_related_actor_release,
    (void (*)(Character *o))route_related_actor_release, (void (*)(Character *o))route_related_actor_release,
    (void (*)(Character *o))route_related_actor_release, (void (*)(Character *o))route_related_actor_release,
    (void (*)(Character *o))route_room_object_request_count_and_direction_states_candidate,
    (void (*)(Character *o))route_shared_room_object_flag_owner_and_phase3_direction_candidate,
    (void (*)(Character *o))func_005F7770, (void (*)(Character *o))func_005F7780,
    (void (*)(Character *o))arbitrate_shared_object, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_JoinSharedObjectPush, (void (*)(Character *o))Char_SteerPair,
    (void (*)(Character *o))roll_gauge_boost_or_reset,
    (void (*)(Character *o))actor_category_zero_transition_predicate_candidate_005F7CA0,
    (void (*)(Character *o))actor_category_zero_transition_predicate_candidate_005F7D20,
    (void (*)(Character *o))func_00558920, (void (*)(Character *o))interrupt_metric_state_to_bc,
    (void (*)(Character *o))enter_primary_one_state_bc, (void (*)(Character *o))func_00558A40,
    (void (*)(Character *o))func_00558A50,
    (void (*)(Character *o))choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window,
    (void (*)(Character *o))func_00558BE0, (void (*)(Character *o))func_00558BF0,
    (void (*)(Character *o))func_00558C00, (void (*)(Character *o))func_00558C10,
    (void (*)(Character *o))coordinate_phase_two_against_eight_roster_actor_states_c4_c5_c8_c9,
    (void (*)(Character *o))func_00558D00,
    (void (*)(Character *o))interrupt_to_c4_on_roster_c3_phase_two_else_consume_twenty_metric_units,
    (void (*)(Character *o))func_00558E50, (void (*)(Character *o))func_00558E60,
    (void (*)(Character *o))interrupt_on_early_roster_c3_else_consume_metric_with_old_zero_timeout,
    (void (*)(Character *o))func_00559000, (void (*)(Character *o))func_00559010,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))consume_control_requests_then_choose_d0_d1_or_primary_three_state14,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))enter_primary_one_state_cd_when_f7c_bit8_is_set,
    (void (*)(Character *o))enter_primary_one_state_cd_when_f7c_bit4_is_set,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))tick_actor_cdd_metric_and_enter_d8,
    (void (*)(Character *o))tick_actor_cdd_metric_and_enter_d9, (void (*)(Character *o))func_0054E960,
    (void (*)(Character *o))func_0054E970, (void (*)(Character *o))Char_StepAlwaysZero,
    (void (*)(Character *o))Char_StepAlwaysZero, (void (*)(Character *o))Char_SteerPair,
    (void (*)(Character *o))func_005F5D10, (void (*)(Character *o))func_0054E980,
    (void (*)(Character *o))func_005F55F0, (void (*)(Character *o))return_zero_o2_terminal_adapter, NULL, NULL,
    (void (*)(Character *o))0x140001, (void (*)(Character *o))0xff1cff11, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, (void (*)(Character *o))0xc1200000,
    (void (*)(Character *o))0x41200000, (void (*)(Character *o))0x41f00000, (void (*)(Character *o))0x5, NULL,
    (void (*)(Character *o))0xc1200000, NULL, (void (*)(Character *o))0x41f00000, (void (*)(Character *o))0x13, NULL,
    NULL, NULL, (void (*)(Character *o))0xbf800000, NULL, NULL, NULL, NULL, NULL, (void (*)(Character *o))0x428c0000,
};

CharStep jtbl_006DED10[228] = {
    (void (*)(Character *o))Char_StepStand, (void (*)(Character *o))Char_StepTurn,
    (void (*)(Character *o))Char_StepTurn, (void (*)(Character *o))Char_StepWalk,
    (void (*)(Character *o))Char_StepWalk, (void (*)(Character *o))Char_StepWalk,
    (void (*)(Character *o))Char_StepRun, (void (*)(Character *o))Char_StepRun, (void (*)(Character *o))Char_StepRun,
    (void (*)(Character *o))actor_action_one_states_09_0a_0b,
    (void (*)(Character *o))actor_action_one_states_09_0a_0b,
    (void (*)(Character *o))actor_action_one_states_09_0a_0b,
    (void (*)(Character *o))actor_action_one_state0c_secondary_noop,
    (void (*)(Character *o))actor_action_one_state0c_secondary_noop,
    (void (*)(Character *o))actor_action_one_state0c_secondary_noop,
    (void (*)(Character *o))actor_action_one_state0f_motion205d,
    (void (*)(Character *o))actor_action_one_state10_motion205e,
    (void (*)(Character *o))hold_visual1e_secondary_descriptor,
    (void (*)(Character *o))Char_WalkToSpotThenPlayThreeMotions,
    (void (*)(Character *o))Char_WalkToSpotThenSlideForActions13And47,
    (void (*)(Character *o))Char_WalkToSpotThenSlideWithDoorMotion, (void (*)(Character *o))Char_StepTurnRound,
    (void (*)(Character *o))Char_StepPickUp, (void (*)(Character *o))Char_StepDoor,
    (void (*)(Character *o))actor_action_one_state18_align,
    (void (*)(Character *o))actor_action_one_state19_secondary_noop,
    (void (*)(Character *o))Char_AlignAndHoldForPickupConfirm,
    (void (*)(Character *o))actor_action_one_state1b_root_distance,
    (void (*)(Character *o))actor_action_one_state1c_motion204c,
    (void (*)(Character *o))actor_action_one_state1d_motion_three,
    (void (*)(Character *o))actor_action_one_state1e_motion_three,
    (void (*)(Character *o))actor_action_one_state1f_secondary_noop,
    (void (*)(Character *o))actor_action_one_state20_motion204d,
    (void (*)(Character *o))actor_action_one_states21_22_motion,
    (void (*)(Character *o))actor_action_one_states21_22_motion,
    (void (*)(Character *o))initialize_or_advance_scripted_actor_motion_and_apply_pending_track_two_motion,
    (void (*)(Character *o))actor_action_one_state24_request_wait_and_motion_candidate,
    (void (*)(Character *o))actor_action_one_state25_completion, (void (*)(Character *o))Char_StepDoorMotion,
    (void (*)(Character *o))Char_StepDoorMotion, (void (*)(Character *o))Char_StepDoorMotion,
    (void (*)(Character *o))Char_StepDoorMotion, (void (*)(Character *o))Char_StepDoorWalkOn,
    (void (*)(Character *o))func_0063F5D0, (void (*)(Character *o))Char_WalkOnThroughDoorway,
    (void (*)(Character *o))actor_action_one_state2d_snap, (void (*)(Character *o))Char_StepScriptedPickUp,
    (void (*)(Character *o))Char_StepTakeInHand,
    (void (*)(Character *o))actor_action_one_state30_clear_actor_active1_candidate,
    (void (*)(Character *o))actor_action_one_state31_motion2017,
    (void (*)(Character *o))actor_action_one_state32_noop, (void (*)(Character *o))Char_StepDoorAlign,
    (void (*)(Character *o))actor_action_one_state34_motion205f_hold,
    (void (*)(Character *o))Char_ClimbToDoorLevelThenPlayAction,
    (void (*)(Character *o))actor_action_one_state36_align, (void (*)(Character *o))actor_action_one_state37_disable,
    (void (*)(Character *o))Char_StepReload, (void (*)(Character *o))actor_action_one_state39_anchor,
    (void (*)(Character *o))Char_StepProbeWalkTo, (void (*)(Character *o))Char_WalkToSpotThenSlideWithDoorMotion,
    (void (*)(Character *o))play_visual_42_then_return, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_StepReload, (void (*)(Character *o))Char_StepReload,
    (void (*)(Character *o))Char_StepCombineItems, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_WalkThroughDoorForActions42And65, (void (*)(Character *o))Char_StepCrawlUnder,
    (void (*)(Character *o))func_0063FC40, (void (*)(Character *o))actor_action_one_states45_5c_consume,
    (void (*)(Character *o))actor_action_one_state46_motion2018,
    (void (*)(Character *o))Char_WalkToSpotThenSlideForActions13And47,
    (void (*)(Character *o))actor_action_one_states48_49_direct,
    (void (*)(Character *o))actor_action_one_states48_49_direct,
    (void (*)(Character *o))actor_action_one_state4a_motion1010_hold,
    (void (*)(Character *o))actor_action_one_states4b_4c_turn,
    (void (*)(Character *o))actor_action_one_states4b_4c_turn,
    (void (*)(Character *o))actor_action_one_states4d_4e_4f, (void (*)(Character *o))actor_action_one_states4d_4e_4f,
    (void (*)(Character *o))actor_action_one_states4d_4e_4f, (void (*)(Character *o))actor_action_one_states50_51_52,
    (void (*)(Character *o))actor_action_one_states50_51_52, (void (*)(Character *o))actor_action_one_states50_51_52,
    (void (*)(Character *o))actor_action_one_states53_54_55, (void (*)(Character *o))actor_action_one_states53_54_55,
    (void (*)(Character *o))actor_action_one_states53_54_55,
    (void (*)(Character *o))actor_action_one_state56_align_mode0,
    (void (*)(Character *o))actor_action_one_state57_align_mode3,
    (void (*)(Character *o))actor_action_one_state58_vertical,
    (void (*)(Character *o))actor_action_one_state59_motion101a,
    (void (*)(Character *o))actor_action_one_state5a_halfturn, (void (*)(Character *o))func_0063FC40,
    (void (*)(Character *o))actor_action_one_states45_5c_consume, (void (*)(Character *o))Char_StepDoorAlign,
    (void (*)(Character *o))Char_ClimbToDoorLevelThenPlayAction,
    (void (*)(Character *o))actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate,
    (void (*)(Character *o))Char_FallDownLieAndGetUp, (void (*)(Character *o))align_scripted_target_wait_then_move,
    (void (*)(Character *o))actor_action_one_state62_class,
    (void (*)(Character *o))Char_ClimbToDoorLevelThenPlayAction,
    (void (*)(Character *o))align_state64_play_two_descriptors_turn,
    (void (*)(Character *o))Char_WalkThroughDoorForActions42And65, (void (*)(Character *o))Char_StepCrawlUnder,
    (void (*)(Character *o))Char_WalkThroughDoorAndLeave, (void (*)(Character *o))Char_WalkOnThroughDoorway,
    (void (*)(Character *o))Char_StepDoorMotion, (void (*)(Character *o))Char_StepDoorMotion,
    (void (*)(Character *o))align_actor_then_play_descriptor2d3,
    (void (*)(Character *o))play_resource_flagged_descriptor2d5, (void (*)(Character *o))initialize_resource_flag,
    (void (*)(Character *o))play_resource_release_descriptors2d7_26e,
    (void (*)(Character *o))play_descriptor_2d6_with_task,
    (void (*)(Character *o))snap_saved_target_and_loop_descriptor2d4, (void (*)(Character *o))align_states71_72,
    (void (*)(Character *o))align_states71_72, (void (*)(Character *o))align_states71_72,
    (void (*)(Character *o))initialize_visual_state2d, (void (*)(Character *o))steer_by_state_75_76,
    (void (*)(Character *o))steer_by_state_75_76, (void (*)(Character *o))steer_states77_78_79,
    (void (*)(Character *o))steer_states77_78_79, (void (*)(Character *o))steer_states77_78_79,
    (void (*)(Character *o))steer_states7a_7b_7c, (void (*)(Character *o))steer_states7a_7b_7c,
    (void (*)(Character *o))steer_states7a_7b_7c, (void (*)(Character *o))play_descriptor_2dd_then_state_74,
    (void (*)(Character *o))play_descriptor_2e1_then_return, (void (*)(Character *o))align_then_play_descriptor399,
    (void (*)(Character *o))play_descriptors39c_39e_clear_mask2, (void (*)(Character *o))initialize_visual31_and_loop,
    (void (*)(Character *o))play_side_motion_and_classify_collision,
    (void (*)(Character *o))play_side_motion_and_classify_collision, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_StepStand, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))Char_StepStand, (void (*)(Character *o))Char_WalkToSpotThenPlayDoorEntry,
    (void (*)(Character *o))finish_interaction_then_loop_ab9_pair,
    (void (*)(Character *o))clear_interaction_flags_play_ab9_pair,
    (void (*)(Character *o))loop_ab9_pair_descriptor_plus_three,
    (void (*)(Character *o))play_ab9_pair_descriptor_plus_four, (void (*)(Character *o))func_005FABC0,
    (void (*)(Character *o))align_states8e_8f, (void (*)(Character *o))align_states8e_8f,
    (void (*)(Character *o))complete_interaction_and_wait_timed,
    (void (*)(Character *o))complete_interaction_and_wait_timed,
    (void (*)(Character *o))play_visual33_exit_descriptors, (void (*)(Character *o))play_visual33_exit_descriptors,
    (void (*)(Character *o))play_visual33_exit_descriptors, (void (*)(Character *o))play_visual33_exit_descriptors,
    (void (*)(Character *o))play_visual34_descriptor16d, (void (*)(Character *o))play_visual34_descriptor16e,
    (void (*)(Character *o))func_005FBF80, (void (*)(Character *o))func_005FBF80,
    (void (*)(Character *o))func_005FBF80, (void (*)(Character *o))func_005FBF80,
    (void (*)(Character *o))func_005FBF80, (void (*)(Character *o))func_005FBF80,
    (void (*)(Character *o))func_005FBF80, (void (*)(Character *o))func_005FBF80,
    (void (*)(Character *o))func_005FBF80, (void (*)(Character *o))Char_ShoulderPartner,
    (void (*)(Character *o))Char_StepReleasePair, (void (*)(Character *o))Char_StepBeingRevived,
    (void (*)(Character *o))Char_StepBeingRevived, (void (*)(Character *o))Char_StepBeingRevived,
    (void (*)(Character *o))Char_StepBeingRevived, (void (*)(Character *o))Char_StepBeingRevived,
    (void (*)(Character *o))Char_StepBeingRevived, (void (*)(Character *o))Char_StepBeingRevived,
    (void (*)(Character *o))Char_StepBeingRevived, (void (*)(Character *o))Char_StepBeingRevived,
    (void (*)(Character *o))Char_StepBeingRevived, (void (*)(Character *o))Char_StepGetRevived,
    (void (*)(Character *o))validate_room_object, (void (*)(Character *o))validate_room_object_play_descriptor21c,
    (void (*)(Character *o))request_room_object_sound, (void (*)(Character *o))send_object_action4_play_descriptor21d,
    (void (*)(Character *o))Char_PushTogether, (void (*)(Character *o))Char_StepStand,
    (void (*)(Character *o))finish_shared_room_object_descriptor21b, (void (*)(Character *o))Char_StepReleasePair,
    (void (*)(Character *o))play_visual36_descriptors125_126, (void (*)(Character *o))play_visual37_descriptorf6,
    (void (*)(Character *o))play_visual3f_motion2034_and_emit_sound,
    (void (*)(Character *o))play_numeric_action2a_descriptor, (void (*)(Character *o))initialize_action2a_motion,
    (void (*)(Character *o))initialize_action2a_motion_transition,
    (void (*)(Character *o))play_action2a_descriptor709268, (void (*)(Character *o))play_action2a_descriptor709270,
    (void (*)(Character *o))Char_SlideIntoSpotThenEndState, (void (*)(Character *o))play_action30_descriptor709288,
    (void (*)(Character *o))play_hidden_flag_action30, (void (*)(Character *o))play_action30_descriptor709298,
    (void (*)(Character *o))Char_AlignAction30ToGoal, (void (*)(Character *o))Char_WaitByGoalThenTurnAway,
    (void (*)(Character *o))delay_action3d_motion, (void (*)(Character *o))hold_action30_descriptor7092c8,
    (void (*)(Character *o))play_ba0_flagged_action30, (void (*)(Character *o))play_ba0_ba4_flagged_action30,
    (void (*)(Character *o))hold_action30_descriptor7092d8, (void (*)(Character *o))play_ba0_ba4_flagged_action30_c5,
    (void (*)(Character *o))Char_StepSinkToDeath, (void (*)(Character *o))play_paired_related_actor_motion,
    (void (*)(Character *o))initialize_action3b_then_play,
    (void (*)(Character *o))initialize_numeric_action27_contact, (void (*)(Character *o))align_actor_to_saved_goal,
    (void (*)(Character *o))align_actor_to_saved_goal, (void (*)(Character *o))Char_StepSideRoll,
    (void (*)(Character *o))Char_StepSideRoll, (void (*)(Character *o))play_d2_d3_recovery_motion,
    (void (*)(Character *o))play_d2_d3_recovery_motion, (void (*)(Character *o))play_d4_d5_two_stage_motion,
    (void (*)(Character *o))play_d4_d5_two_stage_motion, (void (*)(Character *o))play_single_descriptor10_transition,
    (void (*)(Character *o))actor_phase_sequence_motion02fc, (void (*)(Character *o))actor_phase_sequence_motion02fd,
    (void (*)(Character *o))actor_motion02fe_phase_sequence,
    (void (*)(Character *o))Char_WalkToSpotThenSlideWithMotion, (void (*)(Character *o))Char_PlayShortMotionThenStand,
    (void (*)(Character *o))Char_WalkToDoorSpotThenPlayMotion, (void (*)(Character *o))Char_StepReleasePair,
    (void (*)(Character *o))play_descriptor2e3_turn_half_circle,
    (void (*)(Character *o))Char_WalkToSpotThenHoldMotionWithFlag, (void (*)(Character *o))delay_resource_release,
    (void (*)(Character *o))Char_UseHandItemAtDoorSpot, NULL, NULL,
};
#endif

#ifndef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F1;

typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;
#endif

#ifndef VERSION_F2
CategoryMot8F1 D_006DDF50[92] = {
    { 2, { 0, 0, 0 }, 0, 0 },
    { 100, { 0, 100, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 105, { 0, 105, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 106, 106 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 110, { 0, 110, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -55, { 0, 201, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 203, 203 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -52, { 0, 204, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 205, 205 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -46, { 0, 210, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 207, 207 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -47, { 0, 209, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 213, 213 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -42, { 0, 214, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 215, 215 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -39, { 0, 217, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 52, { 1, 52, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 44, { 1, 44, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 46, { 1, 46, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 54, { 1, 54, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 415, 415 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -96, { 1, 160, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 417, 417 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -112, { 1, 144, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 401, 401 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -110, { 1, 146, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 403, 403 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -108, { 1, 148, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 405, 405 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -106, { 1, 150, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 413, 413 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -100, { 1, 156, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 414, 414 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -105, { 1, 151, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 408, 408 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -103, { 1, 153, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 410, 410 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -101, { 1, 155, 1 }, 2, 0 },
    { 0, { 0, 0, 0 }, 410, 410 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { -48, { 0, 208, 0 }, 2, 0 },
    { 0, { 0, 0, 0 }, 211, 211 },
    { 2, { 0, 0, 0 }, 0, 0 },
    { 49, { 1, 49, 1 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 1, { 0, 30, 0 }, 2822, 5907 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 16840 },
    { 15, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 160, 65 }, 4, 0 },
    { 0, { 0, 0, 0 }, 0, -15888 },
    { 0, { 0, 0, 0 }, 0, 16880 },
    { 16, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 0 },
    { 0, { 0, 128, 191 }, 0, 0 },
    { 0, { 0, 0, 0 }, 0, 16968 },
    { 0, { 0, 32, 65 }, 0, 16968 },
};

CategoryMot12F1 D_006DE230[49] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 101, 101 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 103, 103 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 150, 150 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 151, 151 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 152, 152 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 153, 153 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 154, 154 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 155, 155 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 156, 156 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 157, 157 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 158, 158 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 159, 159 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 160, 160 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 161, 161 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 103, 103 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 104, 104 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 250, 250 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 251, 251 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 252, 252 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 253, 252 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 253, 253 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 350, 350 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 351, 351 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 304, 304 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 305, 305 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 306, 306 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 307, 307 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 308, 308 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 309, 309 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 310, 310 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 311, 311 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 312, 312 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 313, 313 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 314, 314 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 315, 315 },
};
#endif

#ifdef VERSION_F2
StepSet gWalkStepSets[4] = {
    { { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 } },
    { { 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85 } },
    { { 116, 117, 118, 119, 120, 121, 119, 120, 121, 122, 123, 124 } },
    { { 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85 } },
};
#endif

/* Where o's bone b is (its position when it has no skeleton).
   File 1 only. */
void Char_GetBonePos(DrawObjFull *o, u8 b, f32 *out) {
    FlBone **bones = OBJ_BONES(o);
    Vec3 *p;

    if (bones[0] != NULL) {
        p = (Vec3 *)bones[b]->world[3];
    } else {
        p = (Vec3 *)o->pos;
    }
    *(Vec3 *)out = *p;
}

/* NOT USED BY FILE 2: its own is in game/player/char_hits_bleeding_and_head_turn_f2.c. */
/* Turns the head toward ang (x, y; limited to +-0x17FF and +-0x1FFF) over the frames left in
   unkBD2, a step a call, and poses the head bone (its matrix kept at 0xBF0).
   match: without opt_common_subs the head bone is read again after the angles are stored, as the original does;
   x and y then hold the new turn, and the neck bone is read once through a local.
   File 1 only. */
#pragma push
#pragma opt_common_subs off
void Char_TurnHead(DrawObjFull *o, s16 *ang) {
    FlBone **bones = OBJ_BONES(o);
    FlBone *neck;
    s16 x;
    s16 y = ang[1];

    x = ang[0];

    if (y >= 0x2000) {
        y = 0x1FFF;
    }
    if (y < -0x1FFF) {
        y = -0x1FFF;
    }
    if (x >= 0x1800) {
        x = 0x17FF;
    }
    if (x < -0x17FF) {
        x = -0x17FF;
    }
    if (o->lookTime == 0) {
        o->lookTime = 1;
    }
    o->lookStep[0] = (x - o->headAngle[0]) / o->lookTime;
    o->lookStep[1] = (y - o->headAngle[1]) / o->lookTime;
    o->lookTime--;
    o->headAngle[0] += o->lookStep[0];
    o->headAngle[1] += o->lookStep[1];
    x = o->headAngle[0];
    y = o->headAngle[1];
    func_00340310(o->headAngleSet[0] = x, o->headAngleSet[1] = y, ANG(bones[0x15]->cur[1][2]),
                  (Mat44 *)bones[0x15]->local);
    neck = bones[0x14];
    flCalcTransSISub(bones[0x15], neck->world[0], neck->cur[0][0], neck->cur[0][1], neck->cur[0][2]);
    flmatCopy(o->headMtx, bones[0x15]->local[0]);
}
#pragma pop

/* The head's turn (from the skeleton's head bone) as angles.
   File 1 only. */
void Char_ReadHeadTurn(DrawObjFull *o) {
    u8 *m = (u8 *)o->model;

    o->headAngle[0] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110) / kTwoPi;
    o->headAngle[1] = 0.5f + 65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114) / kTwoPi;
    o->lookStep[1] = 0;
    o->lookStep[0] = 0;
    o->lookMode = 0;
    o->lookTime = 0;
    o->lookWait = 0;
    o->lookAt = NULL;
}
/* Where the head looks (mode, from the caller; forced to 0 while hurt (0xBA0 0x8038), and on
   motions with 0x211 bits 0x18 it is taken as already done): 0 back to the motion's own turn,
   1 at the nearest character in view within 1000 (0xBE0; another one after unkC30 frames), 2
   along the room's point D_00477EE8 (170 up), 4 at 0xB48's target for 0xB60 frames, 5 by the
   left stick, 6 at the room's origin (170 up).
   Both games. */
#define ACTOR_BONES(o) OBJ_BONES(o)
#define TWO_PI 6.2831855f
#define ANG_LITERAL(r) ((s16)(0.5f + 65536.0f * (r) / TWO_PI) & 0xFFFF)

/* NOT USED BY FILE 2: its own is in game/player/player_head_look_f2.c. */
/* Where the head looks (mode, from the caller; forced to 0 while hurt (0xBA0 0x8038), and on
   motions with 0x211 bits 0x18 it is taken as already done): 0 back to the motion's own turn,
   1 at the nearest character in view within 1000 (0xBE0; another one after unkC30 frames), 2
   along the room's point D_00477EE8 (170 up), 4 at 0xB48's target for 0xB60 frames, 5 by the
   left stick, 6 at the room's origin (170 up).
   File 1 only. */
void Char_UpdateHeadLook(DrawObjFull *o, u8 mode) {
    f32 m[4][4];
    s16 ang[3];
    Vec3 from;
    Vec3 tgt;
    Vec3 tmp;
    Vec3 d;
    Vec3 eye;
    Vec3 to;
    s32 dir;
    FlBone **bones;
    DrawObjFull *t;
    DrawObjFull *near;
    DrawObjFull *at;
    f32 dist;
    f32 a;
    s16 hx;
    s16 hy;
    u32 div;
    f32 rate = gOptions.halfRate ? 6 : 12;

    if (D_0023BB98 == 1 && D_0048BF88[0] == 0) {
        return;
    }
    bones = ACTOR_BONES(o);
    if (o->status & 0x8000) {
        mode = 0;
    }
    if (o->status & 0x38) {
        mode = 0;
    }
    if ((((s8 *)o->unk204)[0xD] & 0x18) && mode != 0) {
        mode = 0;
        o->lookMode = 1;
    }
    t = o->lookAt;
    hx = ANG_LITERAL(bones[0x15]->cur[1][0]);
    hy = ANG_LITERAL(bones[0x15]->cur[1][1]);
    if (t != NULL && (t->active == 0 || t->model == NULL)) {
        o->lookAt = NULL;
    }
    switch (mode) {
    case 0:
        if (o->lookMode != 0) {
            o->lookMode = 0;
            if (D_0048BF88[0] != 0) {
                if (o->lookFrames > 0) {
                    o->lookTime = o->lookFrames;
                    o->lookTime = (gOptions.halfRate ? o->lookTime / 2 : o->lookTime) + 1;
                } else {
                    o->lookTime = 10;
                }
            } else {
                o->lookTime = 10;
            }
        }
        if (o->lookMode == 0 && o->lookTime != 0) {
            ang[0] = 0.5f + 65536.0f * bones[0x15]->cur[1][0] / TWO_PI;
            ang[1] = 0.5f + 65536.0f * bones[0x15]->cur[1][1] / TWO_PI;
            ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / TWO_PI;
            Char_TurnHead(o, ang);
            if (o->lookTime == 0) {
                Char_ReadHeadTurn(o);
            }
        }
        break;
    case 1:
        near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 0, 1000.0f);
        if (o->lookMode == 0) {
            if (o->lookTime != 0) {
                Char_UpdateHeadLook(o, 0);
                break;
            }
            if (o->lookWait == 0) {
                if (o->lookAt == NULL && near == NULL) {
                    break;
                }
                o->lookAt = near;
                o->lookTime = 1;
                div = gOptions.halfRate ? 2 : 1;
                o->lookWait = (D_0023ACC4 + (random_number(1) & 0xFFFF) % D_0023ACC0) / div;
            } else {
                o->lookWait--;
                break;
            }
        }
        at = o->lookAt;
        if (at != NULL) {
            eye = *(Vec3 *)ACTOR_BONES(o)[0x14]->world[3];
            if (ACTOR_BONES(at)[0] != NULL) {
                to = *(Vec3 *)ACTOR_BONES(at)[at->lookBone]->world[3];
            } else {
                to = *(Vec3 *)at->pos;
            }
            d.x = to.x - eye.x;
            d.y = to.y - eye.y;
            d.z = to.z - eye.z;
            dir = func_00346C50(&eye.x, &to.x);
            dist = flvecCalcLength(&d.x);
            a = flAbs((s16)((s16)dir - o->unk92));
            if (a > flAbs(16384.0f)) {
                o->lookTime = 0;
                o->lookWait = 0;
            }
            if (dist > 1000.0f) {
                o->lookTime = 0;
                o->lookWait = 0;
            }
        }
        if (o->lookTime == 0) {
            if (o->lookWait == 0) {
                near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 1, 1000.0f);
                if (near == o->lookAt) {
                    near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 0, 1000.0f);
                } else if (near == NULL) {
                    near = (DrawObjFull *)Char_FindThingInView(o, 1, -0x8000, 0, 1000.0f);
                }
                o->lookMode = 0;
                o->lookAt = near;
                div = gOptions.halfRate ? 2 : 1;
                o->lookWait = (D_0023ACC4 + (random_number(1) & 0xFFFF) % D_0023ACC0) / div;
            } else {
                o->lookWait--;
            }
        }
        t = o->lookAt;
        if (t == NULL) {
            o->lookMode = 1;
            Char_UpdateHeadLook(o, 0);
            break;
        }
        Char_GetBonePos(t, t->lookBone, &tgt.x);
        flmatInvert(m[0], bones[0x14]->world[0]);
        from.x = bones[0x15]->cur[2][0];
        from.y = bones[0x15]->cur[2][1];
        from.z = bones[0x15]->cur[2][2];
        flvecApplyMat33_2(&tgt.x, m[0]);
        tgt.x += ((Vec3 *)m[3])->x;
        tgt.y += ((Vec3 *)m[3])->y;
        tgt.z += ((Vec3 *)m[3])->z;
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] = ang[1] - ANG_LITERAL(bones[0x15]->cur[1][1]);
        ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / TWO_PI;
        if (o->lookMode != 1) {
            if (flAbs(ang[0] - o->headAngle[0]) > flAbs(ang[1] - o->headAngle[1])) {
                o->lookTime = 1.0f + flAbs(ang[0] - o->headAngle[0]) / (6144.0f / rate);
            } else {
                o->lookTime = 1.0f + flAbs(ang[1] - o->headAngle[1]) / (8192.0f / rate);
            }
        }
        o->lookMode = 1;
        Char_TurnHead(o, ang);
        break;
    case 2:
        if (o->lookMode == 2 && o->lookTime != 0) {
            o->lookTime--;
            o->headAngle[0] += o->lookStep[0];
            o->headAngle[1] += o->lookStep[1];
            ang[0] = o->headAngle[0];
            ang[1] = o->headAngle[1];
            ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / TWO_PI;
            apply_three_signed_angles_to_selected_model_node_matrix40(o, 0x15, ang);
            break;
        }
        tgt = *(Vec3 *)D_00477EE8;
        tgt.y += 170.0f;
        Char_GetBonePos(o, 0x15, &from.x);
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] = ang[1] - o->unk92;
        o->lookMode = 2;
        break;
    case 4:
        if (o->lookFrames > 0) {
            o->lookTime = o->lookFrames;
            o->lookTime = (gOptions.halfRate ? o->lookTime / 2 : o->lookTime) + 1;
            o->lookMode = 4;
        }
        if (o->lookFrames != 0) {
            switch (o->lookAtKind) {
            case 0:
                tgt = *(Vec3 *)o->lookAtPos;
                break;
            case 1:
                Char_GetBonePos(o->lookAtChar, 0, &tmp.x);
                Char_GetBonePos(o->lookAtChar, 2, &tgt.x);
                tgt.y = tmp.y + o->unkB50;
                break;
            }
            Char_GetBonePos(o, 0x15, &from.x);
            flmatInvert(m[0], bones[0x14]->world[0]);
            flvecApplyMat33_2(&from.x, m[0]);
            from.x += ((Vec3 *)m[3])->x;
            from.y += ((Vec3 *)m[3])->y;
            from.z += ((Vec3 *)m[3])->z;
            flvecApplyMat33_2(&tgt.x, m[0]);
            tgt.x += ((Vec3 *)m[3])->x;
            tgt.y += ((Vec3 *)m[3])->y;
            tgt.z += ((Vec3 *)m[3])->z;
            Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
            ang[0] = -ang[0];
            ang[1] = ang[1] - ANG_LITERAL(bones[0x15]->cur[1][1]);
            ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / TWO_PI;
            Char_TurnHead(o, ang);
            break;
        }
        Char_UpdateHeadLook(o, 0);
        break;
    case 5:
        if (o->lookMode != 5) {
            o->lookMode = 5;
            o->lookTime = 1;
            o->headAngle[0] = hx;
            o->headAngle[1] = hy;
        }
        ang[0] = hx + (s16)((f32)(o->ctrl.ly * 0x1800) / 127.0f);
        ang[1] = hy - (s16)((f32)(o->ctrl.lx << 13) / 127.0f);
        ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / TWO_PI;
        Char_TurnHead(o, ang);
        break;
    case 6:
        if (o->lookMode == 6 && o->lookTime != 0) {
            o->lookTime--;
            o->headAngle[0] += o->lookStep[0];
            o->headAngle[1] += o->lookStep[1];
            ang[0] = o->headAngle[0];
            ang[1] = o->headAngle[1];
            ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / TWO_PI;
            Char_TurnHead(o, ang);
            break;
        }
        tgt.y = 0.0f;
        tgt.x = 0.0f;
        tgt.z = 0.0f;
        /* match: through the array, or the compiler keeps the address of tgt.y */
        ((f32 *)&tgt)[1] += 170.0f;
        Char_GetBonePos(o, 0x15, &from.x);
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] = ang[1] - o->unk92;
        if (o->lookMode != 6) {
            if (flAbs(ang[0]) > flAbs(ang[1])) {
                o->lookTime = 1.0f + flAbs(ang[0] - o->headAngle[0]) / (6144.0f / rate);
            } else {
                o->lookTime = 1.0f + flAbs(ang[1] - o->headAngle[1]) / (8192.0f / rate);
            }
        }
        o->lookMode = 6;
        Char_TurnHead(o, ang);
        break;
    }
}

/* Runs advance_actor_ce8_highbyte_increase_candidate for flag 0x4000 (unkBA4), else advance_actor_ce8_highbyte_decrease_candidate for 0x8000.
   Both games. */
void tick_actor_ce8_highbyte_direction_from_ba4_priority_adapter(DrawObjFull *o) {
    s32 f = o->flags;

    if (f & 0x4000) {
        advance_actor_ce8_highbyte_increase_candidate(o, f);
        return;
    }
    if (f & 0x8000) {
        advance_actor_ce8_highbyte_decrease_candidate(o, f);
        return;
    }
}

#ifdef VERSION_F2
extern u16 D_0038AE12[];
void Log_EventRecordWithValues();
typedef struct {
    u8 pad0[0x148];
    u8 attackerKind; /* 0x148 */
    u8 attackerSlot; /* 0x149 */
    u8 attackerKind2; /* 0x14A */
    u8 attackerSlot2; /* 0x14B */
    u8 pad14C[CHR(0xB3C) - CHR(0x14C)];
    DrawObjFull *target; /* 0xB3C */
} ReportView;
typedef struct {
    u8 pad0[CHR(0x1096)];
    u8 hitBy; /* 0x1096 */
    u8 hitTo; /* 0x1097 */
} HitLinkView;
#endif
/* o was hit by its attacker (unkB24) on behalf of player 0x149 (or 0x14B): an online hit counts
   (D_00389692) and is reported (messages 7 and 8) unless both are on the same team.
   Both games. */
void Net_ReportHit(DrawObjFull *o) {
    DrawObjFull *q;
#ifdef VERSION_F2
    DrawObjFull *p = ((ReportView *)o)->target;
#else
    DrawObjFull *p = FIELD(o, DrawObjFull *, CHR(0xB24));
#endif

#ifdef VERSION_F2
    if (((ReportView *)o)->attackerKind != 0) {
        if (((ReportView *)o)->attackerKind2 != 0) {
#else
    if (o->hitterType != 0) {
        if (o->hitterOwnerType != 0) {
#endif
            return;
        }
#ifdef VERSION_F2
        if (((ReportView *)o)->attackerSlot2 >= D_0023BE14) {
#else
        if (o->hitterOwnerIndex >= D_0023BE14) {
#endif
            return;
        }
#ifdef VERSION_F2
        q = &gPlayers[((ReportView *)o)->attackerSlot2];
#else
        q = &gPlayers[o->hitterOwnerIndex];
#endif
    } else {
#ifdef VERSION_F2
        if (((ReportView *)o)->attackerSlot >= D_0023BE14) {
#else
        if (o->hitterIndex >= D_0023BE14) {
#endif
            return;
        }
#ifdef VERSION_F2
        q = &gPlayers[((ReportView *)o)->attackerSlot];
#else
        q = &gPlayers[o->hitterIndex];
#endif
    }
    if (p == NULL || p->active == 0 || p->visible == 0) {
        return;
    }
#ifdef VERSION_F2
    if (p->type == 0 && q->kind == p->kind) {
#else
    if (p->type == 0 && q->character == p->character) {
#endif
        return;
    }
    if (is_locally_controlled_actor(q) == 1) {
#ifdef VERSION_F2
        D_0038AE12[0]++;
#else
        D_00389692[0]++;
#endif
        if (p->type == 0) {
#ifdef VERSION_F2
            Log_EventRecordWithValues(7, (u16)(((p->character & 0xF) << 12) | (p->npcModel & 0xFFF)), 0);
#else
            Log_EventRecordWithValues(7, p->character, 0);
#endif
        }
    }
    if (is_locally_controlled_actor(p) == 1 && p->type == 0) {
#ifdef VERSION_F2
        Log_EventRecordWithValues(8, (u16)(((q->character & 0xF) << 12) | (q->npcModel & 0xFFF)), 0);
    }
    if (q->type == 0) {
        ((HitLinkView *)q)->hitTo = 0;
        ((HitLinkView *)q)->hitBy = 0;
    }
    if (p->type == 0) {
        ((HitLinkView *)p)->hitTo = 0;
        ((HitLinkView *)p)->hitBy = 0;
    }
    if (q->type == 0) {
        switch (p->type) {
        case 0:
            ((HitLinkView *)q)->hitBy = p->kind + 1;
            ((HitLinkView *)p)->hitTo = q->kind + 1;
            break;
#else
        Log_EventRecordWithValues(8, q->character, 0);
#endif
        }
    }
#ifdef VERSION_F2
}
#endif

/* o stops (unkBD0) with status 0x10000; for our own player D_003065A8 is set.
   Both games. */
void Char_SetStopStatus(DrawObjFull *o) {
    o->unkBD0 = 0;
    o->status |= VER(0x10000, 0x2000000);
    if (is_locally_controlled_actor(o) == 1) {
        D_003065A8[0] = 1;
    }
}

/* Status bits (unkBA0) Player_StepHeldStill reads (what sets them isn't known yet); File 2 numbers them otherwise. */
#ifdef VERSION_F2
#define ST_HOLD_ANY 0x160       /* any of these, with flag 0x80 (unkBA4), sets ST_HOLD_SET */

#define ST_HOLD_SET 0x4001C0

#define ST_HOLD 0x80            /* our player is held still */

#define ST_HOLD_HIDE 0x400000   /* and hidden meanwhile */
#else
#define ST_HOLD_ANY 0x1A0

#define ST_HOLD_SET 0x1160

#define ST_HOLD 0x40

#define ST_HOLD_HIDE 0x1000
#endif

/* Our player's control step while it is held still (ST_HOLD): hidden, or shown standing (action 4, 1).
   Both games. */
void Player_StepHeldStill(DrawObjFull *o) {
    s32 f;

    if ((o->flags & 0x80) && (o->status & ST_HOLD_ANY)) {
        o->status |= ST_HOLD_SET;
    }
    if (o->room != gOptions.room) {
        return;
    }
    f = o->status;
    if (!(f & ST_HOLD)) {
        return;
    }
    if (f & ST_HOLD_HIDE) {
        o->visible = 0;
        return;
    }
    o->visible = 1;
    if (o->act[0] != 4 || o->act[1] != 1) {
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
}

/* Links the face's bones (a list ended by 0xFF) to their parents.
   Both games. */
void Face_LinkBones(void *bones, void *face, u8 n) {
    u8 **b = bones;
    BoneLink *l = face;
    u8 *p;

    for (; l->bone != 0xFF; l++) {
        if (l->parent == 0xFF) {
            p = NULL;
        } else {
            p = b[l->parent];
        }
        switch (l->kind) {
        case 0:
            *(u8 **)(b[l->bone] + 0xC8) = p;
            break;
        case 1:
            *(u8 **)(b[l->bone] + 0xD0) = p;
            break;
        case 2:
            *(u8 **)(b[l->bone] + 0xCC) = p;
            break;
        }
    }
}

/* Links the bones of the character's face, picked by kind, costume, NPC model and the zombie
   form (0x54D); nothing for a character without one (0xFF).
   Both games. */
void Char_LinkFace(DrawObjFull *o) {
    u8 n;

    if (o->active != 0 && o->visible != 0 && !(o->moveFlags & 0x40)) {
        switch (o->type) {
        case 0:
            if (o->npcModel == 0) {
                if (o->form == 1) {
                    n = D_0023ABA8[o->character];
                    switch (n) {
                    case 0xFF:
                        return;
                    }
                } else if (o->costume == 0) {
                    n = D_0023ABA0[o->character];
                    switch (n) {
                    case 0xFF:
                        return;
                    }
                } else {
                    return;
                }
            } else {
                n = D_006DB4FF[o->npcModel];
                switch (n) {
                case 0xFF:
                    return;
                }
            }
            break;
        default:
            return;
        case 1:
            if (o->form == 1) {
                n = D_006DB5E0[o->npcModel];
                switch (n) {
                case 0xFF:
                    return;
                }
            } else {
                n = D_006DB500[o->npcModel];
                switch (n) {
                case 0xFF:
                    return;
                }
            }
            break;
        }
        Face_LinkBones((u8 *)o->model + 0x820, D_006DB880[n], n);
    }
}
s32 get_push_past_sphere(f32 *p, f32 *c, f32 *dir, f32 *out, f32 r);

typedef struct {
    EyeDef *p[4];
} EyeDefs;

/* match: narrowing inside an int-taking inline numbers the s16 index after the -1 test so D_006DB6E0 stays in $a1 */
static inline s16 Eye_Narrow(s32 id) {
    s16 idx = id;

    return idx;
}

/* Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its
   motion and drifting (0xE58), within its limits.
   Both games. */
void Face_UpdateEyes(DrawObjFull *o, u8 n) {
    f32 dir[3];
    f32 pos[3];
    f32 tgt[3];
    f32 a[3];
    f32 d[3];
    f32 c[3];
    f32 out[3];
    f32 x[3];
    f32 y[3];
    f32 v[3];
    f32 lv[3];
    f32 wpos[3];
    EyeDef *defs[4];
    f32 hm[16];
    f32 pm[16];
    f32 m[16];
    FlBone **bones;
    u16 first;
    s32 count;
    u8 *eyes;
    s32 end;
#if !defined(VERSION_F1_PAL) && !defined(VERSION_F1_US)
    s16 k;
#endif
    s32 ki;
    s16 *l;
    s16 i;
    s16 cnt;
    s16 limIdx;
    s16 b;
    s16 j;
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    s16 k; /* match: the US and PAL File 1 discs keep k in memory and j in a register, the other way round */
#endif
    FlBone **bp;
    f32 *e;
    f32 ry;
    f32 rx;

    l = D_006DB6C0[n];
    i = 0;
    cnt = 0;
    for (; i < 4; i++) {
        if (*l == -1) {
            break;
        }
        defs[i] = &D_006DB6E0[Eye_Narrow(*l)];
        cnt++;
        l++;
    }
    count = cnt;
    if (count == 0) {
        return;
    }
    bones = OBJ_BONES(o);
    /* match: earlier lives of bp and e sort their inner-loop lives below &defs[ki] ($s3) and j ($s2) into $s1/$s0 */
    bp = &bones[0x15];
    e = (*bp)->world[0];
    flmatCopy(hm, e);
    for (k = 0; (ki = k) < count; k++) {
        /* match: separate struct view of defs keeps 0x1D0 folded into lw here instead of hoisting addiu */
        EyeDefs *dv = (void *)defs;
        EyeDef *d0 = dv->p[ki];

        if (d0->ofs != -1) {
            flvecCopy(c, D_006DB740[d0->ofs]);
            flvecApplyMat33_2(c, OBJ_BONES(o)[0xA]->world[0]);
        }
        a[0] = 0.0f;
        a[1] = D_006DB780[defs[ki]->aim];
        a[2] = 0.0f;
        v[0] = D_006DB790[defs[ki]->pos][0];
        v[1] = D_006DB790[defs[ki]->pos][1];
        v[2] = D_006DB790[defs[ki]->pos][2];
        flvecApplyMat33_2(v, hm);
        func_003404F0(a, a, v);
        eyes = (u8 *)o + ki * 0x48;
        first = D_006DB730[defs[ki]->bones][0];
        end = D_006DB730[defs[ki]->bones][1];
        for (j = 0, b = first; b < end; b++, j++) {
            bp = &bones[b];
            flmatGetTrans(pos, (*bp)->world[0]);
            flmatGetTrans(lv, (*bp)->local[0]);
            if (j == 0) {
                flmatCopy(pm, hm);
            } else {
                flmatMul(m, (*bp)->parent->local[0], pm);
                flmatCopy(pm, m);
            }
            flvecApplyMat33_2(lv, pm);
            func_003404F0(wpos, &pm[12], lv);
            lv[1] = -10.0f;
            lv[2] = 0.0f;
            lv[0] = 0.0f;
            flvecApplyMat33(dir, lv, (*bp)->world[0]);
            PointToPoint(d, pos, wpos);
            Vec3_Scale(d, d, D_006DB7C0[defs[ki]->pull]);
            func_003404F0(dir, dir, d);
            flvecOuterProduct(x, dir, a);
            flvecOuterProduct(y, x, dir);
            flvecNormalize(y);
            Vec3_Scale(y, y, flvecInnerProduct(y, a));
            e = (f32 *)(eyes + ((u32)((DrawObjFull *)0)->eyes) + j * 0x24);
            func_003404F0(e, e, y);
            func_003404F0(dir, dir, e);
            func_003404F0(tgt, wpos, dir);
            flmatInvert(m, pm);
            if (defs[ki]->ofs == -1) {
                d[0] = -dir[0];
                d[1] = -dir[1];
                d[2] = -dir[2];
                flvecApplyMat33_2(d, m);
                flvecNormalize(d);
            } else {
                rx = ((f32 *)D_006DB850)[defs[ki]->reach * 2 + j];
                if (get_push_past_sphere(tgt, OBJ_BONES(o)[0x15]->world[3], c, out, rx)) {
                    func_003404F0(tgt, tgt, out);
                }
                PointToPoint(d, wpos, tgt);
                flvecApplyMat33_2(d, m);
                flvecNormalize(d);
            }
            if ((j == 0 || (defs[ki]->flags & 1)) && (limIdx = defs[ki]->lim) != -1) {
                f32 *lim = D_006DB7D0[limIdx];

                /* match: Vec3 view in the upper-bound check lets the back end share d[0] in $f0 */
                if (d[0] < lim[0]) {
                    d[0] = lim[0];
                } else if (!(((Vec3 *)d)->x <= lim[1])) {
                    d[0] = lim[1];
                }
                if (d[1] < lim[2]) {
                    d[1] = lim[2];
                } else if (!(d[1] <= lim[3])) {
                    d[1] = lim[3];
                }
                if (d[2] < lim[4]) {
                    d[2] = lim[4];
                } else if (!(d[2] <= lim[5])) {
                    d[2] = lim[5];
                }
            }
            ry = flArcTan2(d[2], d[1]);
            rx = flArcTan2(-d[0], Math_SafeSqrt(d[1] * d[1] + d[2] * d[2]));
            flmatInit(m);
            flmatRotZ33(m, rx);
            flmatRotX33(m, ry);
            flvecCopy((*bp)->local[0], &m[0]);
            flvecCopy((*bp)->local[1], &m[4]);
            flvecCopy((*bp)->local[2], &m[8]);
            Vec3_Scale(e, e, D_0023ABB0[defs[ki]->decay]);
        }
    }
    flCalcTransSI(bones[first], hm);
}

/* Both games. */
// src: MH1-SYM 0x0028CD20
void hit_cap_pk(Capsule *c, CapsuleInfo *out) {
    flvecCopy(out->p0, c->p0);
    flvecCopy(out->p1, c->p1);
    out->r = c->r;
    out->dir[0] = c->p1[0] - c->p0[0];
    out->dir[1] = c->p1[1] - c->p0[1];
    out->dir[2] = c->p1[2] - c->p0[2];
    out->mid[0] = 0.5f * (c->p0[0] + c->p1[0]);
    out->mid[1] = 0.5f * (c->p0[1] + c->p1[1]);
    out->mid[2] = 0.5f * (c->p0[2] + c->p1[2]);
    out->bound = flvecCalcDistance(c->p0, out->mid);
    out->bound += c->r;
}

/* Sets up the character's face for its expression table (as Char_LinkFace, with the other
   links; online players by 0xFAC, the zombie forms by 0x54D). */
/* Which face tables o uses: its type, or for online players 0 (0xFF: none) by 0xFAC.
   Both games. */
static inline u8 Char_FaceType(DrawObjFull *o) {
    if (D_0023BB98 == 1 && D_0048BF88[0] == 0) {
        switch (o->unkFAC) {
        case 0:
        case 1:
        case 3:
        case 4:
            return 0;
        }
        return 0xFF;
    }
    return o->type;
}

/* A player's face table: 1 once 0xBB4 is set, else 3 (zombie form 1) or 0.
   Both games. */
static inline u8 Char_FaceForm(DrawObjFull *o) {
    if (o->npcModel == 0) {
        if (o->form == 1) {
            return 3;
        }
        return 0;
    }
    return 1;
}

/* Both games. */
void Char_UpdateFace(DrawObjFull *o) {
    u8 n;

    if (o->active != 0 && o->visible != 0 && !(o->moveFlags & 0x40)) {
        switch (Char_FaceType(o)) {
        case 0:
            switch (Char_FaceForm(o)) {
            case 0:
#ifdef VERSION_F2
                if (o->character == 7 && o->costume == 0) {
                    func_005F7600(o);
                }
#else
                Char_UpdateHangingBones(o);
#endif
                n = D_0023ABA0[o->character];
                if (n == 0xFF) {
                    goto out;
                }
                if (o->costume == 0) {
                    break;
                }
                goto out;
            case 1:
#ifdef VERSION_F2
                if (o->character == 0xCF) {
                    func_005F7600(o);
                }
#endif
                n = D_006DB500[o->character];
                switch (n) {
                case 0xFF:
                    goto out;
                }
                break;
            case 3:
#ifdef VERSION_F2
                if (o->character == 7 && o->costume == 0) {
                    func_005F7600(o);
                }
#else
                Char_UpdateHangingBones(o);
#endif
                n = D_0023ABA8[o->character];
                switch (n) {
                case 0xFF:
                    goto out;
                }
                break;
            case 4:
#ifdef VERSION_F2
                if (o->character == 0xCF) {
                    func_005F7600(o);
                }
#endif
                n = D_006DB5E0[o->character];
                switch (n) {
                case 0xFF:
                    goto out;
                }
                break;
            }
            break;
        default:
            return;
        case 1:
#ifdef VERSION_F2
            if (o->npcModel == 0xCF) {
                func_005F7600(o);
            }
#endif
            if (o->form == 1) {
                n = D_006DB5E0[o->npcModel];
                switch (n) {
                case 0xFF:
                    goto out;
                }
            } else {
                n = D_006DB500[o->npcModel];
                if (n == 0xFF) {
                    goto out;
                }
            }
            break;
        }
        Face_UpdateEyes(o, n);
        Face_LinkBones((u8 *)o->model + 0x820, D_006DB890[n], n);
    /* match: single early-out target keeps speculative delay-slot hoisting active at the entry branch */
    out:;
    }
}

/* A character's move for the frame (ours, or anyone's with D_0048BF88): the step itself
   (Char_MoveCollSphere, noting how far it went in 0xCF4), the floor it ends on (its height, kept
   halfway on stairs unless 0xBA4 has 0x80) and the walls (constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate).
   File 1 only. */
void Char_StepMove(DrawObjFull *o) {
    MoveVec v;
    FlBone **b;
    f32 y;
    f32 d;
    f32 d2;
    f32 y2;

    if (o->active == 0) {
        return;
    }
    if (D_0048BF88[0] == 0 && o->room != gOptions.room) {
        return;
    }
    if (!(o->moveFlags & 1)) {
        *(MoveVec *)o->lastMove = *(MoveVec *)o->pos;
        if (o->status & 0x80) {
            o->collMask = 0x41FFFF;
        }
        Char_MoveCollSphere(o);
        o->lastMove[0] = o->pos[0] - o->lastMove[0];
        o->lastMove[1] = o->pos[1] - o->lastMove[1];
        o->lastMove[2] = o->pos[2] - o->lastMove[2];
    } else {
        Char_MoveCollSphere(o);
    }
    if (!(o->moveFlags & 2)) {
        if (o->motionKind != 0x14) {
            switch (o->floorKind) {
            case 1:
                break;
            case 3:
                y = o->pos[1];
                d = o->waterY - 160.0f - y;
                if (o->flags & 0x80) {
                    o->floorY = y + d;
                } else {
                    o->floorY = y + d / 2.0f;
                }
                break;
            case 2:
                y2 = o->pos[1];
                d2 = o->floorY - y2;
                if (o->flags & 0x80) {
                    o->floorY = y2 + d2;
                } else {
                    o->floorY = y2 + d2 / 2.0f;
                }
                break;
            }
            if (o->pushTime == 0 || (o->moveFlags & 0x4000)) {
                o->pos[1] = o->floorY;
            }
            o->floorId = func_005445D0(o->pos);
        } else {
            b = (FlBone **)((Slot1468 *)o->model)->blockTable;
            query_floor_height_and_return_class_with_local_scratch_candidate(b[2]->world[3], &o->floorSubKind, 0xFF);
            o->floorId = func_005445D0(b[2]->world[3]);
        }
    }
    switch (o->floorKind) {
    case 1:
        break;
    case 2:
        o->castsShadow = 0;
        break;
    case 3:
        o->castsShadow = 0;
        break;
    }
    if (!(o->moveFlags & 1) || ((o->moveFlags & 1) && (o->status & 0x4000))) {
        if (!(o->moveFlags & 2)) {
            constrain_xz_movement_by_room_grid_footprint_and_bounded_slide_candidate(o->pos, o->prevPos, v.v);
            *(MoveVec *)o->pos = v;
        }
    }
}
/* match: optimization_level 4 keeps the saved element pointers for d[1] and d[2] across Math_SafeSqrt */
#pragma push
#pragma optimization_level 4
/* Steps from o's position to to over frames frames (snapping straight to to when more than 500 away).
   Both games. */
void Char_GetStepTo(DrawObjFull *o, f32 *to, f32 *step, u32 frames) {
    f32 d[3];

    if (frames == 0) {
        step[0] = 0.0f;
        step[1] = 0.0f;
        step[2] = 0.0f;
        return;
    }
    d[0] = to[0] - o->pos[0];
    d[1] = to[1] - o->pos[1];
    d[2] = to[2] - o->pos[2];
    if (!(Math_SafeSqrt((*(Vec3 *)d).x * (*(Vec3 *)d).x + (*(Vec3 *)d).y * (*(Vec3 *)d).y +
                        (*(Vec3 *)d).z * (*(Vec3 *)d).z) <= 500.0f)) {
        o->pos[0] = to[0];
        o->pos[1] = to[1];
        o->pos[2] = to[2];
        d[0] = 0.0f;
        d[1] = 0.0f;
        d[2] = 0.0f;
    }
    d[0] /= (f32)frames;
    d[1] /= (f32)frames;
    d[2] /= (f32)frames;
    *(Vec3 *)step = *(Vec3 *)d;
}
#pragma pop

/* An s16 read into a local: the call loads it before its other arguments (as the original does).
   Both games. */
static inline s32 S16Val(s16 v) {
    return v;
}

/* The turn per frame from o's heading to to over frames frames.
   Both games. */
void Char_GetTurnStepTo(DrawObjFull *o, s16 *to, s16 *step, u32 frames) {
    if (frames == 0) {
        *step = 0;
        return;
    }
    *step = Angle_GetTurnStep(o->unk92, S16Val(*to), frames);
}

/* Sets up o's push (0xD74 and 0xD8C over 0xD90 frames).
   Both games. */
void Char_SetUpPush(DrawObjFull *o) {
    Char_GetStepTo(o, o->pushEnd, o->pushStep, o->pushTime);
    Char_GetTurnStepTo(o, &o->pushEndHeading, &o->pushTurn, o->pushTime);
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* o is put down (status 0x18) with action 1 step 0x60 (sub-step step); one that is out (0x800) or
   held (0x143 bit 8) instead goes to action 4 (status 0x40000800, motion 0xA0).
   File 1 only. */
void Char_PickEndAction(DrawObjFull *o, s32 step) {
    if ((o->status & 0x800) || (o->hitFlags & 8)) {
        o->status |= 0x40000800;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        Char_DropHeldItems(o, 0);
    } else {
        o->status &= ~0xA8;
        o->status |= 0x18;
        o->act[0] = 1;
        o->act[1] = 0x60;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
    }
}

/* NOT USED BY FILE 2: its own is in game/player/char_hits_bleeding_and_head_turn_f2.c. */
/* Bleeding (0xBA0 & 1: 1 damage every 20 frames) and poison (& 2: 5 every 60, for a random
   40-150 seconds, then it wears off), while above 1 health; 0x18 cleared while alive. Counts
   are halved at 30 fps (Options.unkC).
   File 1 only. */
void Char_UpdateBleedPoison(DrawObjFull *o) {
    u16 bleed = gOptions.halfRate ? 10 : 20;
    u16 hurt = gOptions.halfRate ? 30 : 60;
    s32 lo = gOptions.halfRate ? 1200 : 2400;
    s32 hi = gOptions.halfRate ? 4500 : 9000;
    u16 last = (gOptions.halfRate ? 1200 : 2400) + (u16)((random_number(1) & 0xFFFF) % (u16)(hi - lo));

    if (D_0048BF88[0] != 0) {
        return;
    }
    if (o->status & 0x400000) {
        return;
    }
    if ((o->status & 0x18) && o->hp != 0) {
        o->status &= ~0x18;
    }
    if ((o->status & 1) && o->hp > 1) {
        if (D_0048BF92[0] % 4 == 0 && D_0048BF93[0] == 0) {
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
        }
        if (o->bleedTick > bleed) {
            o->bleedTick = bleed;
        }
        if (o->bleedTick != 0) {
            if (--o->bleedTick == 0) {
                gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, 1, 0);
            }
        } else {
            o->bleedTick = bleed;
        }
    }
    if (o->status & 2) {
        if (o->poisonTime > last) {
            o->poisonTime = last;
        }
        if (o->poisonTime == 0) {
            return;
        }
        if (o->hp > 1) {
            if (o->poisonTick > hurt) {
                o->poisonTick = hurt;
            }
            if (o->poisonTick != 0) {
                if (--o->poisonTick == 0 &&
                    admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(o)) {
                    gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, 5, 0);
                    if (o->hp == 0) {
                        o->hp = 1;
                    }
                    request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
                }
            } else {
                o->poisonTick = hurt;
            }
        }
        if (--o->poisonTime == 0 || o->hp < 2) {
            o->poisonTime = 0;
            o->poisonTick = 0;
            Char_Recover(o, 3);
        }
    }
}

/* Our player's virus (0xBAC) for this frame: it grows by the character's rate once a second
   (every frame, faster, while 0x10 or the character's grapple holds it), less what the three
   anti-virus timers (0xBB6-0xBBA, set by 0xBA4 8, 0x10, 0x20) hold back. At 100% it turns:
   1 when it did. */
/* match: opt_lifetimes off (the add amount stays in a saved register across the calls, as in the original). The declaration order
   gives the original's load order of the constants. */
#pragma push
#pragma opt_lifetimes off
#ifdef VERSION_F2
extern u32 D_00728520[];
extern f32 D_00728480[];
extern u8 D_0048BF93[];
extern u8 gGamePlayerNo[];
void Char_EnterDownOrDead(DrawObjFull *o, s32 a);
void func_7DC7A0(DrawObjFull *o);
#endif
/* Both games. */
s32 Player_UpdateVirus(DrawObjFull *o) {
    f32 cur = (f32)(u32)o->virus;
#ifdef VERSION_F2
    f32 hold1 = 1.0f;
    f32 hold2 = hold1;
    f32 hold3 = hold1;
    f32 add = (f32)D_00728520[o->character];
    u8 step = 60;
#else
    f32 hold1 = 100.0f;
#endif
    f32 rate = 0.0f;
#ifndef VERSION_F2
    f32 hold2 = hold1;
    u32 add = D_006E6C90[o->character];
    u8 step = 60;
    f32 hold3 = hold1;
#endif
    f32 t;
    u32 max;
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    u32 nv;
#endif

#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    if (disabled_feature_query_zero(8) != 0) {
        return 0;
    }
#endif
    if (D_0048BF88[0] != 0) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->kind != gGamePlayerNo[0]) {
        return 0;
    }
#ifdef VERSION_F2
    if (o->status & 0x10000000) {
#else
    if (o->status & 0x400000) {
#endif
        return 0;
    }
#ifdef VERSION_F2
    if (o->status & 4) {
        if (gOptions.scenario == 10) {
            if (o->status & 8) {
                rate = 90.0f;
            } else if (o->character == 2 && o->motionKind == 0x41 && o->act[2] >= 3) {
                rate = 12.0f;
            } else {
                rate = 2.0f;
            }
        } else {
            if (o->status & 8) {
                rate = 120.0f;
            } else if (o->character == 2 && o->motionKind == 0x41 && o->act[2] >= 3) {
                rate = 20.0f;
            } else {
                rate = 60.0f;
            }
        }
    } else {
        if (o->status & 8) {
#else
    if (o->status & 0x10) {
#endif
            rate = 60.0f;
        }
        if (o->character == 2 && o->motionKind == 0x41 && o->act[2] >= 3) {
            rate = 10.0f;
        }
#ifdef VERSION_F2
    }
    if (o->motionKind == 0x46) {
        rate = 30.0f;
    }
#endif
    if (o->npcModel != 0) {
#ifdef VERSION_F2
        add *= D_00728480[o->virusRate & 7];
    }
    if (Char_FindItemSlot(o, 0x1A4) != 0) {
        add *= 0.75f;
#else
        rate *= D_006E6BF0[o->virusRate & 7];
#endif
    }
    if (rate != 0.0f) {
#ifdef VERSION_F2
        if (disabled_feature_query_zero(0xAD) == 0) {
#endif
            if (is_locally_controlled_actor(o) == 1) {
                show_virus_meter();
            }
#ifdef VERSION_F2
        }
        add = add * rate / (f32)(gOptions.halfRate ? 30 : 60);
#else
        add = (f32)add * rate / (f32)(gOptions.halfRate ? 30 : 60);
#endif
        step = 2;
    } else if (D_0048BF93[0] != 0) {
        return 0;
    }
    if (o->status & 0x1E0) {
        o->virusHold1 = 0;
        o->virusHold2 = 0;
        o->virusHold3 = 0;
        return 0;
    }
#ifdef VERSION_F2
    if (o->status & 0x10) {
#else
    if (o->status & 0x400) {
#endif
        o->virusHold1 = 0;
        o->virusHold2 = 0;
        o->virusHold3 = 0;
    }
    if (o->flags & 0x80000) {
        o->flags &= ~0x80000;
        return 0;
    }
    if (o->flags & 8) {
        o->flags &= ~8;
        o->virusHold1 = 5400;
    }
    if (o->virusHold1 != 0) {
        t = (f32)o->virusHold1 - (f32)step;
        hold1 = 0.0f;
        if (t <= hold1) {
            t = hold1;
        }
        o->virusHold1 = t;
    }
#ifdef VERSION_F2
    add *= hold1;
#else
    add = (f32)add * (hold1 / 100.0f);
#endif
    if (o->flags & 0x10) {
        o->flags &= ~0x10;
        o->virusHold2 = 10800;
    }
    if (o->virusHold2 != 0) {
        t = (f32)o->virusHold2 - (f32)step;
        hold2 = 0.0f;
        if (t <= hold2) {
            t = hold2;
        }
        o->virusHold2 = t;
    }
#ifdef VERSION_F2
    add *= hold2;
#else
    add = (f32)add * (hold2 / 100.0f);
#endif
    if (o->flags & 0x20) {
        o->flags &= ~0x20;
        o->virusHold3 = 1800;
    }
    if (o->virusHold3 != 0) {
        t = (f32)o->virusHold3 - (f32)step;
        hold3 = 0.0f;
        if (t <= hold3) {
            t = hold3;
        }
        o->virusHold3 = t;
    }
#ifdef VERSION_F2
    add *= hold3;
    cur += add;
#else
    add = (f32)add * (hold3 / 100.0f);
    cur += (f32)add;
#endif
    max = gVirusMax[o->character];
    if (!(100.0f * (cur / (f32)max) < D_00239DC8)) {
        cur = (f32)max;
    }
    if (!(cur < (f32)max)) {
        if (is_locally_controlled_actor(o) == 1 && !Menu_IsOptionsPageOpen()) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
        }
        set_actor_flag400_and_reset_motion_candidate(o);
        o->virus = gVirusMax[o->character];
        if (!(o->flags & 0x100)) {
            return 0;
        }
        o->hp = 0;
        if (is_locally_controlled_actor(o) == 1 && !(o->flags & 0x10000000)) {
            o->flags |= 0x10000000;
            Log_EventRecordWithValues(0x24, 0, 0);
        }
#ifdef VERSION_F2
        if (o->status & 8) {
            o->status &= ~8;
#else
        if (o->status & 0x18) {
            o->status &= ~0x18;
#endif
            switch (o->type) {
            case 0:
                if (o->isNpc && o->room != gOptions.room) {
#ifdef VERSION_F2
                    o->status |= 0xC0;
#else
                    o->status |= 0x60;
#endif
                    Char_DropHeldItems(o, 0);
                    o->motionKind = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 1;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
#ifdef VERSION_F2
                    func_7DC7A0(o);
#else
                    relocate_single_actor_to_admitted_plain_node_candidate(o);
#endif
                } else {
#ifdef VERSION_F2
                    o->status |= 0x40;
#else
                    o->status |= 0x20;
#endif
                    if (is_session_offline() == 1) {
#ifdef VERSION_F2
                        o->status |= 0x10000;
#else
                        o->status |= 0x40000000;
#endif
                    }
                    Char_DropHeldItems(o, 0);
                    o->motionKind = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
                break;
            case 1:
#ifdef VERSION_F2
                o->status |= 0x80;
#else
                o->status |= 0x40;
#endif
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                break;
            }
        } else {
#ifdef VERSION_F2
            Char_EnterDownOrDead(o, 2);
#else
            Char_EnterDownOrDead(o, 2);
#endif
            if (o->type == 0 && o->isNpc && o->room != gOptions.room) {
#ifdef VERSION_F2
                func_7DC7A0(o);
#else
                relocate_single_actor_to_admitted_plain_node_candidate(o);
#endif
            }
        }
        return 1;
    }
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
    nv = cur;
    notify_progression_gauge_threshold_crossings_candidate(o, o->virus, nv);
    o->virus = nv;
#else
    add = cur;
    notify_progression_gauge_threshold_crossings_candidate(o, o->virus, add);
    o->virus = add;
#endif
    return 0;
}
#pragma pop

/* NOT USED BY FILE 2: its own is in game/player/char_hits_bleeding_and_head_turn_f2.c. */
/* Character o is hit by kind: our own player (or, online, a character we run) takes damage from
   the kind's sets, picked at random by difficulty, and staggers by its chance (in %).
   File 1 only. */
void Char_TakeHitByKind(DrawObjFull *o, u8 kind) {
    u16 dmg;
    u16 dmg2;
    f32 chance;

    switch (o->type) {
    case 0:
        if (o->kind != gGame.playerNo) {
            return;
        }
        if (is_locally_controlled_actor(o) == 1) {
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
            show_virus_meter();
        }
        break;
    case 1:
        if (is_session_submode_1_or_2() == 1 && !test_first_room_owner_by_session_mode(gGame.playerNo)) {
            return;
        }
        break;
    }
    if (o->status & 0x400000) {
        return;
    }
    dmg = D_006F9BE0[D_006FB3E0[kind][0]][gGameDifficulty[0] & 3][random_number(1) & 7];
    dmg2 = D_006FA7E0[D_006FB3E0[kind][1]][gGameDifficulty[0] & 3][random_number(1) & 7];
    chance = D_006FB3E0[kind][2];
    if (gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, dmg, 0)) {
        o->hp = 1;
    }
    adjust_actor_bac_progression_gauge_with_authority_modifier_and_cap_event_gates(o, dmg2, 0);
    if ((f32)(random_number(1) % 100) < chance) {
        set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 2);
    }
}

/* Damage factor of o's hit with item: 2 on a critical (the weapon's chance plus o's unkBB0, sure
   with status 0x800), else 1.
   File 1 only. */
f32 Char_GetCritFactor(DrawObjFull *o, u8 *item) {
    f32 c;

    if (item[0xD] >= 100) {
        c = 0.0f;
    } else {
        c = D_006E5948[item[0xD]].crit;
    }
    if (c == 0.0f) {
        return 1.0f;
    }
    c += o->critChance;
    if (!(c < 100.0f)) {
        c = 100.0f;
    }
    if (c < 0.0f) {
        c = 0.0f;
    }
    if (!(o->flags & 0x800)) {
        if (!((f32)((u16)random_number(1) % 100) < c)) {
            return 1.0f;
        }
    }
    if (is_locally_controlled_actor(o) == 1) {
        start_pad0_vibration(8);
    }
    return 2.0f;
}

/* o is knocked down: facing the hit (from model point 0x874) or not picks the motion; already
   hurt (unk544) or out (status 0x80) it goes to action 3 step 0x11 / 0x10 instead.
   File 1 only. */
void Char_KnockDown(DrawObjFull *o) {
    s32 front = (u16)((s16)func_00346C50(o->pos, (f32 *)(FIELD((u8 *)o->model, u8 *, 0x874) + 0x30)) - o->unk92 +
                      0x4000) < 0x8000;

    if (o->hp == 0 && !(o->status & 0x80)) {
        if (o->type == 1) {
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            o->act[0] = 4;
            o->act[1] = 0;
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            Char_PickEndAction(o, 10);
        }
        switch (o->motion) {
        case 0x1043:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        case 0x1044:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        default:
            or_primary_animation_track_flags_82(o);
            if (front) {
                Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, 10.0f);
            }
            break;
        }
    } else {
        o->act[0] = 3;
        o->act[1] = front ? 0x11 : 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
    serialize_actor_state_message_candidate(o, 1);
}

#ifdef VERSION_F2
/* File 2's knock-down (0x0063C500): Char_KnockDown with a second argument. When it is set the motion starts with no
   blend, and act[3] keeps whether it was. "Out" is status 0x20 here.
   File 2 only. */
void Char_KnockDownF2(DrawObjFull *o, s32 quick) {
    s32 front = (u16)((s16)func_00346C50(o->pos, (f32 *)(FIELD((u8 *)o->model, u8 *, 0x874) + 0x30)) - o->unk92 +
                      0x4000) < 0x8000;

    if (o->hp == 0 && !(o->status & 0x20)) {
        if (o->type == 1) {
            Char_DropHeldItems(o, 0);
            o->motionKind = 0xA0;
            o->act[0] = 4;
            o->act[1] = 0;
            o->act[2] = 10;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            Char_PickEndAction(o, 10);
        }
        switch (o->motion) {
        case 0x1043:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        case 0x1044:
            tick_actor_animation_tracks_candidate(o, 1.0f);
            break;
        default:
            or_primary_animation_track_flags_82(o);
            if (front) {
                Char_StartMotion(o, 0x1043, 0.0f, quick ? 0.0f : 10.0f);
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, quick ? 0.0f : 10.0f);
            }
            break;
        }
    } else {
        o->act[0] = 3;
        o->act[1] = front ? 0x11 : 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
    o->act[3] = quick != 0;
    serialize_actor_state_message_candidate(o, 1);
}
#endif

/* tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate for o, unless it's ours and the map's request is on, or in motion 0x15.
   Both games. */
void Char_TickAuxiliary(DrawObjFull *o) {
    if ((is_locally_controlled_actor(o) != 1 || !func_006AC490()) && o->motionKind != 0x15) {
        tick_room29_type3717_inventory_quantities_and_transform_at_zero_candidate(o);
    }
}

/* Infected for good (0xBA4 & 0x1000): no virus gauge, and once dying (0xBA0 & 0x18) it turns
   after 3 (6 at 60 fps) minutes.
   Both games. */
void Player_UpdateDyingInfection(DrawObjFull *o) {
    if ((o->flags & 0x1000) && o->act[0] != 4) {
        o->virus = 0;
        if (o->status & VER(0x18, 0x8)) {
            if (o->turnTime != 0) {
                if (--o->turnTime == 0) {
                    o->status |= VER(0x40000000, 0x10000);
                    Char_DropHeldItems(o, 0);
                    o->motionKind = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
            } else {
                o->turnTime = gOptions.halfRate ? 10800 : 21600;
            }
        }
    }
}

/* Whether o (character 2) is in motion 0x41.
   Both games. */
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *o) {
    if (o->character != 2) {
        return 0;
    }
    return o->motionKind == 0x41;
}

/* NOT USED BY FILE 2: its own is in game/player/char_hits_bleeding_and_head_turn_f2.c. */
/* Mark (character 1) guarding, in motion kind 0x41 or motion 0x1049, blocks a hit from in front unless it is of
   strength 2: the hit comes along the line from the hitter to Mark (along the hitter's heading turned by unk14C when
   either is set, or along hitDir with no hitter), and when that line meets Mark's forward vector head on, the hit is
   marked as blocked (hitFlags 1) and its damage dropped.
   File 1 only. */
void Char_GuardBlockFrontHit(DrawObjFull *o) {
    Vec3 dir = gGuardAheadDir;
    DrawObjFull *hitter;

    if (o->type == 0 && o->character == 1 && (o->motionKind == 0x41 || o->motion == 0x1049) && o->hitStrength != 2) {
        /* match: a switch, not an if; it puts the call after the partner case. */
        switch (o->hitterType) {
        case 9:
            hitter = o->partner;
            break;
        default:
            hitter = Char_Get(o->hitterType, o->hitterIndex);
            break;
        }
        if (hitter == NULL) {
            dir = *(Vec3 *)o->hitDir;
        } else if (hitter->unk92 == 0 && o->unk14C == 0) {
            dir.x = o->pos[0] - hitter->pos[0];
            dir.y = o->pos[1] - hitter->pos[1];
            dir.z = o->pos[2] - hitter->pos[2];
            flvecNormalize(&dir);
        } else {
            flvecRotY(&dir, D_00239D30 * (s32)(u16)(hitter->unk92 + ((s16)o->unk14C << 8)) / 65536.0f);
        }
        if (flvecInnerProduct(o->forward, &dir) < 0.0f) {
            o->hitFlags |= 1;
            if (o->damage > 0) {
                o->damage = 0;
            }
        }
    }
}

/* o starts to use item (motion 0x17, action 1/0x2F) unless it's gone or o can't now.
   Both games. */
s32 Char_StartUseItem(DrawObjFull *o, u8 item) {
    if (gRoomItems[item].active == 0) {
        return 1;
    }
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 1) != 0) {
        return 1;
    }
    o->useItem = item;
    o->motionKind = 0x17;
    o->act[0] = 1;
    o->act[1] = 0x2F;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    return 0;
}

#pragma push

#pragma optimization_level 4

/* o starts to pick up item (motion 9, action 1/0x16) at the height it lies (or 2: carried by
   someone); 1 if it can't.
   File 1 only. */
s32 Char_StartPickUp(DrawObjFull *o, u8 item) {
    u32 i;
    f32 h;

    if (gRoomItems[item].active == 0) {
        return 1;
    }
    if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o, item) != 0) {
        return 1;
    }
    o->motionKind = 9;
    o->act[0] = 1;
    o->act[1] = 0x16;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    o->pickUpItem = item;
    if ((u16)gRoomItems[item].owner != 0) {
        o->pickUpHeight = 2;
    } else {
        h = gRoomItems[item].pos[1] +
            (f32)((D_006EF080[(s8)gRoomItems[item].unk2C].bottom + D_006EF080[(s8)gRoomItems[item].unk2C].top) / 2) -
            o->pos[1];
        for (i = 0; i < 4; i++) {
            if (h < D_006E76E0[i]) {
                break;
            }
        }
        o->pickUpHeight = i;
    }
    return 0;
}

#pragma pop

/* (Offline) a player not in our scenario: kept still.
   Both games. */
void Char_TickGaugeFlags(DrawObjFull *o) {
    o->flags |= 0x100;
    Char_UpdateBleedPoison(o);
    Player_UpdateVirus(o);
    Char_TickAuxiliary(o);
    Player_UpdateDyingInfection(o);
    Player_StepHeldStill(o);
}

/* Starts o's colour fade (status 0x8000): alpha a over b frames, as 0xFFFFFF | a << 24 and the
   step (a / b) << 24.
   Both games. */
void Char_StartColorFade(DrawObjFull *o, s32 a, s32 b) {
    u8 k = a;

    o->flags |= 0x8000;
    o->fadeColor = (k << 24) | 0xFFFFFF;
    o->fadeTime = b;
    o->fadeStep = (k / (u32)o->fadeTime) << 24;
}
/* Tilts o to the ground under it (when 0x548 bit 0 is on; players and NPCs start it when 0xBA0
   bit 3 is set): three floor heights around it give the slope, and the matrix is blended toward
   it by unkB90 (which runs 0-1 by unkB94). Gives up on steps over 80 or slopes too steep.
   Both games. */
#ifdef VERSION_F2
extern f32 D_2492C0; /* 0.1: File 2's own address of D_00239CD0 */
#endif
s32 Char_TiltToGround(DrawObjFull *o) {
    u8 kind;
    Vec3 pa;
    Vec3 pb;
    Vec3 pc;
    Vec3 n;
    Vec3 a = D_006DEC28;
    Vec3 b = D_006DEC38;
    Vec3 c = D_006DEC48;
    Vec3 up;
    f32 m[16];
    f32 m2[16];

    switch (o->type) {
    case 0:
    case 1:
        if ((o->status & 8) && !(o->unk548 & 1)) {
            o->unk548 |= 1;
            o->tiltStep = VER_LABEL(D_00239CD0, D_2492C0);
        }
        if (!(o->unk548 & 1)) {
            return 1;
        }
        break;
    default:
        if (!(o->unk548 & 1)) {
            return 1;
        }
        break;
    }
    o->tilt += o->tiltStep;
    if (o->tiltStep > 0.0f) {
        if (o->tilt > 1.0f) {
            o->tilt = 1.0f;
        }
    } else if (o->tilt < 0.0f) {
        o->tilt = 0.0f;
    }
    flvecRotY((f32 *)&a, kTwoPi * (f32)(s32)(u16)o->unk92 / 65536.0f);
    flvecRotY((f32 *)&b, kTwoPi * (f32)((o->unk92 - 0x71C) & 0xFFFF) / 65536.0f);
    flvecRotY((f32 *)&c, kTwoPi * (f32)((o->unk92 + 0x71C) & 0xFFFF) / 65536.0f);
    pa.x = a.x + o->pos[0];
    ((f32 *)&pa)[1] = ((f32 *)&a)[1] + o->pos[1];
    ((f32 *)&pa)[2] = ((f32 *)&a)[2] + o->pos[2];
    pb.x = b.x + o->pos[0];
    ((f32 *)&pb)[1] = ((f32 *)&b)[1] + o->pos[1];
    ((f32 *)&pb)[2] = ((f32 *)&b)[2] + o->pos[2];
    pc.x = c.x + o->pos[0];
    ((f32 *)&pc)[1] = ((f32 *)&c)[1] + o->pos[1];
    ((f32 *)&pc)[2] = ((f32 *)&c)[2] + o->pos[2];
    pa.y = Coll_GetFloorHeight(&pa.x, &kind, 0xFF);
    pb.y = Coll_GetFloorHeight(&pb.x, &kind, 0xFF);
    pc.y = Coll_GetFloorHeight(&pc.x, &kind, 0xFF);
    ((f32 *)&b)[0] = ((f32 *)&pb)[0] - ((f32 *)&pa)[0];
    ((f32 *)&b)[1] = ((f32 *)&pb)[1] - ((f32 *)&pa)[1];
    ((f32 *)&b)[2] = ((f32 *)&pb)[2] - ((f32 *)&pa)[2];
    ((f32 *)&c)[0] = ((f32 *)&pc)[0] - ((f32 *)&pa)[0];
    ((f32 *)&c)[1] = ((f32 *)&pc)[1] - ((f32 *)&pa)[1];
    ((f32 *)&c)[2] = ((f32 *)&pc)[2] - ((f32 *)&pa)[2];
    flvecOuterProduct(&n.x, (f32 *)&b, (f32 *)&c);
    if (flAbs(pa.y - pc.y) > 80.0f || flAbs(pa.y - pb.y) > 80.0f) {
        o->unk548 &= ~1;
        o->tilt = 0.0f;
        return 0;
    }
    up = D_006DEC58;
    if (flvecInnerProduct((f32 *)((u8 *)o + 0x178), &up.x) > func_00340100(0x100)) {
        o->unk548 &= ~1;
        o->tilt = 0.0f;
        return 0;
    }
    Mat_MakeBasisYAxisYZ(m, &n.x, (f32 *)&o->unkA8);
    flmatCopy(m2, &o->mtx[0]);
    m[14] = 0.0f;
    m[13] = 0.0f;
    m[12] = 0.0f;
    m2[14] = 0.0f;
    m2[13] = 0.0f;
    m2[12] = 0.0f;
    flmatBlend(o->mtx, m2, m, 1.0f - o->tilt, o->tilt);
    return 0;
}

#define N_WALK_STEPS VER(16, 12) /* entries in a StepSet */

/* Walking from one kind of floor onto the other: a character in action 1 (and without 0x54A
   bit 1) whose step is in the other floor's table takes the same step from this one's (set 1 on
   kind 3). Stepping onto kind 3 with no such step starts step 0's; when hit (0xBA0 0x88) it goes
   back to where it was instead.
   File 2 has 12 steps a set and does not step back onto its old spot for status bits 0x88.
   Both games. */
void remap_actor_substate_after_surface_type_change_candidate(DrawObjFull *o) {
    Vec3 p;
    u8 kind;
    u8 was;
    u8 i;

    if (!(o->moveFlags & 2) && o->act[0] == 1) {
        p = *(Vec3 *)o->pos;
        p.y += 50.0f;
        was = o->floorKind;
        Coll_GetFloorHeight(&p.x, &kind, 0xFF);
        switch (was) {
        case 2:
        case 0:
        case 1:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (gWalkStepSets[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    break;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->motionPassed |= 0x20;
                break;
            case 3:
#ifdef VERSION_F1 /* File 2 does not step back here */
                if (o->status & 0x88) {
                    *(Vec3 *)o->pos = *(Vec3 *)o->prevPos;
                    *(Rot4 *)&o->unk90 = *(Rot4 *)o->prevRot;
                    break;
                }
#endif
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (o->act[1] == gWalkStepSets[0].s[i]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->motionPassed |= 0x20;
                break;
            }
            break;
        case 3:
            switch (kind) {
            case 2:
            case 0:
            case 1:
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (gWalkStepSets[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    i = 0;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[0].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->motionPassed |= 0x20;
                break;
            case 3:
                for (i = 0; i < N_WALK_STEPS; i++) {
                    if (o->act[1] == gWalkStepSets[0].s[i]) {
                        break;
                    }
                }
                if (i == N_WALK_STEPS) {
                    break;
                }
                o->act[0] = 1;
                o->act[1] = gWalkStepSets[1].s[i];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->motionPassed |= 0x20;
                break;
            }
        }
    }
}

/* *h eased (Hermite, 0 to 1) from *from to *to over n frames, t in.
   Both games. */
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n) {
    f32 r;

    if (n == 0.0f) {
        r = 1.0f;
    } else {
        r = t / n;
    }
    r = plFCVFcurveInterpolateHermite(r, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
    {
        f32 d = (s16)(*to - *from);

        *h = *from + (s16)(d * r);
    }
}

/* Whether the character is out of the game (gone, or status 0x5E0); with a != 0 always 0.
   Both games. */
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a) {
    u8 r;

    if (a != 0) {
        return 0;
    }
    r = (p->status & VER(0x5E0, 0x1F0)) != 0;
    if (p->active == 0) {
        r = 1;
    }
    return r;
}

/* Remembers o's position and heading as where its action started.
   Both games. */
void Char_SaveStart(DrawObjFull *o) {
    *(Vec3 *)o->startPos = *(Vec3 *)o->pos;
    o->startHeading = o->unk92;
}

/* Clears the remembered start (0xD94-0xDA0).
   Both games. */
void Char_ClearStart(DrawObjFull *o) {
    FIELD(o, s32, CHR_VER(0xD94, 0xD98)) = 0;
    FIELD(o, s32, CHR_VER(0xD98, 0xD9C)) = 0;
    FIELD(o, s32, CHR_VER(0xD9C, 0xDA0)) = 0;
    o->startHeading = 0;
}

/* Takes o's pending motion change (unkBA4 4): 0 none (or the step is 0xFF), 2 with flag 0x80,
   else 1.
   Both games. */
s32 Char_TakeMotionChange(DrawObjFull *o) {
    if (o->flags & 4) {
        o->flags &= ~4;
        o->motion = 0;
        if (o->act[2] == 0xFF) {
            return 0;
        }
        return (o->flags & 0x80) ? 2 : 1;
    }
    return 0;
}
void Char_FindFloor(DrawObjFull *o, f32 *p, s32 want);

/* The floor under a character (50 above its feet), and its fall: on kind-3 ground the height it
   falls from (0x170) is reset; when it is hit (status 0x88) there, it goes back to where it was
   last frame (0x44, heading 0xA0).
   Both games. */
void Char_UpdateFloor(DrawObjFull *o) {
#ifdef VERSION_F2
    Vec3 probe;
    f32 *probeY = &probe.y;
#else
    Vec3 p;
#endif

#ifdef VERSION_F2
    probe = *(Vec3 *)o->pos;
    *probeY += 50.0f;
    Char_FindFloor(o, &probe.x, 0xFF);
#else
    p = *(Vec3 *)o->pos;
    p.y += 50.0f;
    Char_FindFloor(o, &p.x, 0xFF);
#endif
    switch (o->floorKind) {
    case 3:
        o->floorKind = 3;
        o->castsShadow = 0;
        if (o->inWater != 0) {
            o->floorY = o->waterY;
        } else {
            o->floorY = 160.0f + o->pos[1];
        }
        break;
#ifdef VERSION_F2
    case 0:
    case 1:
        o->inWater = 0;
#endif
    default:
#ifdef VERSION_F2
        if (o->floorY == *probeY) {
#else
        if (o->floorY == p.y) {
#endif
            o->floorY = o->pos[1];
        }
        break;
    }
#ifndef VERSION_F2
    if ((o->status & 0x88) && o->floorKind == 3) {
        *(Vec3 *)o->pos = *(Vec3 *)o->prevPos;
        *(Rot4 *)&o->unk90 = *(Rot4 *)o->prevRot;
#endif
    }
#ifndef VERSION_F2
}
#endif
void Char_Breathe(DrawObjFull *o, f32 s);

/* The kind 0x81 surface at o (looked for from 1000 above it): 0x188 whether there is one, 0x184
   its height.
   Both games. */
void sample_actor_surface_height_type81_candidate(DrawObjFull *o) {
    f32 p[3];
    f32 *y;
    u8 kind;

    y = &p[1];
    *(Vec3 *)p = *(Vec3 *)o->pos;
    *y += 1000.0f;
    *y = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        o->waterY = *y;
        o->inWater = 1;
    } else {
        o->waterY = 0.0f;
        o->inWater = 0;
    }
}

/* Clears a player's unkD2C.
   Both games. */
void clear_class_zero_actor_d2c_word_candidate(DrawObjFull *o) {
    if (o != NULL && o->type == 0) {
        o->unkD2C = 0;
    }
}

/* Runs o's action handler (D_006DEC90).
   Both games. */
void Char_RunAction(DrawObjFull *o) {
    D_006DEC90[o->act[0]](o);
}

/* Counts a hit on player o (unkD30, up to 0xFFFF).
   Both games. */
void Player_CountHit(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && *(u16 *)o->unkD30 < 0xFFFF) {
        (*(u16 *)o->unkD30)++;
    }
}

/* A player's frame counters (0xD2C, 0xD28): counting unless stopped (-1).
   Both games. */
void increment_actor_counter_d2c_unless_disabled(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD2C != -1) {
        o->unkD2C++;
    }
}

/* A player's second frame counter (0xD28), as increment_actor_counter_d2c_unless_disabled's.
   File 1 only. */
void increment_actor_counter_d28_unless_disabled(DrawObjFull *o) {
    if (o != NULL && o->type == 0 && o->unkD28 != -1) {
        o->unkD28++;
    }
}

/* Restores o's health (1), clears status bits 1 / 2, or both, by what; then serialize_actor_state_message_candidate 0xE.
   File 1 only. */
void Char_Recover(DrawObjFull *o, s32 what) {
    switch ((u8)what) {
    case 0:
        break;
    case 1:
        o->hp = o->maxHp;
        break;
    case 2:
        o->status &= ~1;
        break;
    case 3:
        o->status &= ~2;
        break;
    case 4:
        o->hp = o->maxHp;
        o->status &= ~1;
        o->status &= ~2;
        break;
    case 5:
        o->status &= ~1;
        o->status &= ~2;
        break;
    case 6:
        o->hp = o->maxHp;
        o->status &= ~1;
        break;
    case 7:
        o->hp = o->maxHp;
        o->status &= ~2;
        break;
    case 8:
        break;
    case 9:
        o->hp = o->maxHp;
        o->status &= ~1;
        o->status &= ~2;
        break;
    }
    serialize_actor_state_message_candidate(o, 0xE);
}

/* Out of health, standing or walking (action 1, 2): NPCs die at once (action 4/0); players
   die (4/3, 0xBA0 |= 0x120) unless something holds them (0x1F0: 0x80 waits 0xC5E frames for
   0xBA4 & 0x100, 0x10 stops it).
   Both games. */
void Char_CheckDeath(DrawObjFull *o) {
    s32 f;

    if (D_0048BF88[0] == 0 && D_0023BB98 != 1 && o->hp == 0) {
        switch (o->act[0]) {
        case 1:
        case 2:
            f = o->status;
            if (!(f & VER(0x1F0, 0x1E8))) {
                if (o->type == 1) {
                    Char_DropHeldItems(o, 0);
                    o->motionKind = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 0;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                } else if (o->flags & 0x100) {
                    Char_PickEndAction(o, 0);
                }
            } else if (f & VER(0x80, 0x20)) {
                if (o->deathWait != 0) {
                    o->deathWait--;
                }
                if (o->deathWait == 0 && (o->flags & 0x100)) {
                    o->status |= VER(0x120, 0x140);
                    Char_DropHeldItems(o, 0);
                    o->motionKind = 0xA0;
                    o->act[0] = 4;
                    o->act[1] = 3;
                    o->act[2] = 0;
                    o->act[3] = 0;
                    Char_SaveStart(o);
                }
            } else if (!(f & VER(0x10, 0x8))) {
                o->status = f | VER(0x120, 0x140);
                Char_DropHeldItems(o, 0);
                o->motionKind = 0xA0;
                o->act[0] = 4;
                o->act[1] = 3;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
            break;
        }
    }
}
void clear_actor_transient_command_and_restore_saved_word_candidate(DrawObjFull *o);

/* Probes dist ahead of o (10 up) for what is there (mask, 0: all but walls): its kind (0x528 the
   point, 0x534 the surface), 0 for nothing.
   Both games. */
s32 Char_ProbeAhead(DrawObjFull *o, s32 mask, s32 b, f32 dist) {
    s32 kind;
    f32 p[3];

    if (mask == 0) {
        mask = 0xFFFF003E;
    }
    p[0] = o->pos[0] + dist * func_003400C0(o->unk92);
    p[2] = o->pos[2] + dist * func_00340100(o->unk92);
    p[1] = 10.0f + o->pos[1];
    o->probeHitSomething = Grid_ShortenSegment(o->pos, p, o->probeHit, o->probeNormal, mask, b, &kind);
    if (o->probeHitSomething) {
#ifdef VERSION_F2
        return kind;
#else
        return (u16)kind;
#endif
    }
    return 0;
}

/* Character n of type 0 (a player), 1 (an NPC) or 2 (the thing of enemy set slot n).
   Both games. */
void *Char_Get(u8 type, u8 n) {
    void *p = NULL;

    switch (type) {
    case 0:
        p = &gPlayers[n];
        break;
    case 1:
        p = &gNpcPool[n];
        break;
    case 2:
        p = &gEnemyPool[gEnemySets[n].thing];
        break;
    }
    return p;
}

/* Takes calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate (twice with bit 7 set) from the low 7 bits of unkCDD, down to 0; returns
   what is left.
   Both games. */
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o) {
    s8 n;
    s32 k;

    ready_held_item_use(o);
    n = CDD(o) & 0x7F;
    k = (CDD(o) & 0x80) ? 2 : 1;
    n -= (s8)(calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate(o) * k);
    if (n <= 0) {
        n = 0;
    }
    CDD(o) = (CDD(o) & 0x80) | n;
    return CDD(o) & 0x7F;
}

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* Sets off the trigger zones at the player (what 0), just ahead of it (1, 3) or what is in
   front of it (2, dispatch_first_proxy_outside_polygon), for zone kind kind.
   File 1 only. */
void Char_TouchZones(DrawObjFull *o, u8 what, s32 kind) {
    f32 p[3];

    switch (what) {
    case 0:
        p[0] = o->pos[0];
        p[1] = o->pos[1];
        p[2] = o->pos[2];
        Zone_Trigger(50.0f, p, o, kind);
        break;
    case 1:
        p[0] = o->pos[0] + (46.0f + o->unk1B4[0]) * func_003400C0(o->unk92);
        p[2] = o->pos[2] + (46.0f + o->unk1B4[0]) * func_00340100(o->unk92);
        p[1] = o->pos[1];
        Zone_Trigger(50.0f, p, o, kind);
        break;
    case 2:
        p[0] = o->pos[0] + 46.0f * func_003400C0(o->unk92);
        p[2] = o->pos[2] + 46.0f * func_00340100(o->unk92);
        p[1] = o->pos[1];
        dispatch_first_proxy_outside_polygon(p, o, o->unkCB0);
        break;
    case 3:
        p[0] = o->pos[0] + o->unk1B4[0] * func_003400C0(o->unk92);
        p[2] = o->pos[2] + o->unk1B4[0] * func_00340100(o->unk92);
        p[1] = o->pos[1];
        Zone_Trigger(60.0f, p, o, kind);
        break;
    }
}
/* (Online) another player's push (0xD80 a frame for 0xD90 frames, ending at 0xD74 facing
   0xD8C), while standing or walking: 2 while it lasts, 1 on its last frame, 0 when there's
   none (out of those steps it is put at the end at once). 0x54A & 0x4000: test_actor_action_one_substate_admission_set_candidate says it
   can't be pushed (any push is dropped).
   File 1 only. */
#ifndef VERSION_F2
s32 Char_StepNetPush(DrawObjFull *o) {
    f32 *vy;
    f32 *vz;

    if (!is_session_submode_1_or_2()) {
        return 0;
    }
    if (is_session_offline() == 1) {
        return 0;
    }
    if (o->type != 0) {
        return 0;
    }
    if (o->kind == gGamePlayerNo[0]) {
        return 0;
    }
    if (!(o->moveFlags & 0x4000)) {
        if (test_actor_action_one_substate_admission_set_candidate(o)) {
            o->moveFlags &= ~0x4000;
        } else {
            o->moveFlags |= 0x4000;
        }
    }
    if (o->moveFlags & 0x4000) {
        o->pushTime = 0;
        o->pushStep[0] = 0.0f;
        o->pushStep[1] = 0.0f;
        o->pushStep[2] = 0.0f;
        o->pushTurn = 0;
        return 0;
    }
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0:
        case 1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x31:
        case 0x32:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0x24:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            goto step_push;
        default:
            if (o->pushTime != 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->pushEnd;
                o->unk92 = o->pushEndHeading;
                o->pushTime = 0;
                o->pushStep[0] = 0.0f;
                o->pushStep[1] = 0.0f;
                o->pushStep[2] = 0.0f;
                o->pushTurn = 0;
            }
            return 0;
        }
    default:
        if (o->pushTime != 0) {
            *(Vec3 *)o->pos = *(Vec3 *)o->pushEnd;
            o->unk92 = o->pushEndHeading;
            o->pushTime = 0;
            o->pushStep[0] = 0.0f;
            o->pushStep[1] = 0.0f;
            o->pushStep[2] = 0.0f;
            o->pushTurn = 0;
        }
        return 0;
    }
step_push:
    Char_SetUpPush(o);
    vy = &o->pushStep[1];
    vz = &o->pushStep[2];
    o->pos[0] += o->pushStep[0];
    o->pos[1] += *vy;
    o->pos[2] += *vz;
    o->unk92 += o->pushTurn;
    Char_ChoosePushStep(o);
    if (o->pushTime == 0) {
        return 0;
    }
    if (--o->pushTime != 0) {
        o->moveFlags |= 1;
        return 2;
    }
    *(Vec3 *)o->pos = *(Vec3 *)o->pushEnd;
    o->unk92 = o->pushEndHeading;
    if (o->pushTime == 0) {
        o->pushStep[0] = 0.0f;
        *vy = 0.0f;
        *vz = 0.0f;
        o->pushTurn = 0;
    }
    return 1;
}
#endif
#ifdef VERSION_F1
/* match: optimization_level 4 and opt_propagation off keep r[0] loaded before 65536.0f so the switch delay slot stays empty */
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
/* Puts the item in o's hand on bone bone (15: the left hand, mirrored): its matrix from the
   bone's, turned and moved as the weapon table says for the character.
   File 1 only. */
void Char_PlaceHandItem(DrawObjFull *o, u8 item, s32 bone) {
    f32 m[16];
    Vec3 p;
    ItemObj *it;
    u8 **b;
    WeaponInfo *e;
    u16 *r;
    f32 *py;
    f32 *pz;

    if (item == 0) {
        return;
    }
    it = gRoomItems[item].obj;
    if (it == NULL) {
        return;
    }
    if (o->model == NULL) {
        return;
    }
    b = (u8 **)((bone << 2) + (s32)o->model + 0x820);
    if (*b == NULL) {
        return;
    }
    flmatInit(m);
    *(Mat44 *)it->mat = *(Mat44 *)*b;
    flvecNormalize(&it->mat[0]);
    flvecNormalize(&it->mat[4]);
    flvecNormalize(&it->mat[8]);
    e = &gWeapons[get_resource_action_class_as_signed_byte_adapter_candidate(item)];
    if (e == NULL) {
        return;
    }
    {
        s32 grp = (u8)o->motionGroup;
        py = &p.y;
        pz = &p.z;
        p = ((Vec3 *)e->ofs)[grp];
        r = e->rot[grp];
    }
    p.x *= o->scale[0];
    *py *= o->scale[1];
    *pz *= o->scale[2];
    if (bone == 15) {
        p.x *= -1.0f;
    }
    if (o->motionKind == 0x80) {
        switch (o->act[1]) {
        case 0:
        case 7:
            if (gWeapons[(u16)o->weaponKind].hold == 0xC) {
                flmatMul(it->mat, it->parts[5].m[0], it->mat);
                flmatGetTrans(it->pos, it->mat);
                return;
            }
            break;
        default:
            if (gWeapons[(u16)o->weaponKind].hold == 0xC) {
                flmatSetXYZ33(m, D_00239D84, D_00239D88, D_00239D8C);
                m[12] = D_00239D90;
                m[13] = D_00239D94;
                m[14] = D_00239D98;
                if (bone == 15) {
                    m[0] *= -1.0f;
                    m[4] *= -1.0f;
                    m[8] *= -1.0f;
                }
                flmatMul(it->mat, m, it->mat);
                flmatGetTrans(it->pos, it->mat);
                return;
            }
            break;
        }
    }
    {
        f32 twoPi;
        f32 full;
        s32 r0 = r[0];
        full = 65536.0f;
        twoPi = D_00239D30;
        flmatSetXYZ33(m, twoPi * (f32)r0 / full, twoPi * (f32)(s32)r[1] / full, twoPi * (f32)(s32)r[2] / full);
    }
    m[12] = p.x;
    m[13] = *py;
    m[14] = *pz;
    if (bone == 15) {
        m[0] *= -1.0f;
        m[4] *= -1.0f;
        m[8] *= -1.0f;
    }
    flmatMul(it->mat, m, it->mat);
    flmatGetTrans(it->pos, it->mat);
}
#pragma pop
#endif

/* Action 1 (standing, walking): its step, unless held (0xBA4 & 4).
   File 1 only. */
void Char_RunStep(DrawObjFull *o) {
    if (!(o->flags & 4)) {
        gActionOneStepChecks[o->act[1]](o);
    }
}

/* A pending reaction (0xAD4, which 0xAD5) starts, unless the player is busy (0xBA0 & 0x80).
   Both games. */
void Char_StartReaction(DrawObjFull *o) {
    if (o->reactionPending) {
        o->reactionPending = 0;
        if (!(o->status & VER(0x80, 0x20))) {
            clear_actor_transient_command_and_restore_saved_word_candidate(o);
            o->status &= ~VER(0x80000, 0x8000000);
            D_006DDA80[o->reaction](o);
        }
    }
}

/* Turns the player's left stick into direction buttons (0xF80's low 4 bits: 1 forward, 2 back,
   4 and 8 turning; 0x10 running), by the stick's angle against the camera and the heading:
   8 ways for the motions that use them, otherwise by sectors (D_006DEBF0). */
/* What Player_SetStickButtons reads where the games differ: the status bits (unkBA0) for the stick being out and for
   (meaning not known yet) the free turn on a held back button, the computer-partner flag, and the nearest-target
   search (File 2's own, as Char_FindThingInView). File 2 also waits out a floor of kind 3, keeps the stick's heading
   (unkBCE) turning with it across a camera cut, and leaves it in action 2, 0x32. */
#ifdef VERSION_F2
#define WALK_ST_STICK 0x800000

#define WALK_ST_FREE 0x20

#define WALK_NPC(o) ((o)->isNpc)

#define WALK_NEAR func_006328D0

Thing *func_006328D0(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
#else
#define WALK_ST_STICK 0x2000

#define WALK_ST_FREE 0x80

#define WALK_NPC(o) ((o)->isNpc)

#define WALK_NEAR Char_FindThingInView
#endif

/* Sets the stick buttons of a character from its stick and the camera; the WALK_ macros above hold what the
   games read differently.
   Both games. */
void Player_SetStickButtons(DrawObjFull *o) {
    s32 dir;
    u8 eight;
    u16 d;
    u16 sect;
    u8 hold;
    u8 walk;
    u16 i;
    s32 a;
    s32 r;

    dir = 0;
    hold = 1;
    walk = hold;
    eight = 0;
#if defined(VERSION_F2) || defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    if (o->unkBD0 || D_0048C01D[0]) { /* SLES_515.89 has File 2's test */
#else
    if (o->unkBD0 || ((o->status & 0x80) && D_0048C01D[0])) {
#endif
        memset(&o->ctrl, 0, sizeof(Ctrl));
    }
    if (is_locally_controlled_actor(o) == 1 && (D_0048BF7E[0] || func_006AC490())) {
        walk = 1;
    }
    if (o->ctrl.rmag < 0x10) {
        o->keepDirection = 0;
#ifdef VERSION_F2
        o->cutStick = 0;
        o->status &= ~WALK_ST_STICK;
        if (o->floorKind != 3 && (o->status & WALK_ST_FREE) && (o->ctrl.cur & 2)) {
#else
        o->status &= ~WALK_ST_STICK;
        if ((o->status & WALK_ST_FREE) && (o->ctrl.cur & 2)) {
#endif
            dir &= ~2;
            r = o->ctrl.cur & 0xC;
            dir |= r ? r : 4;
            o->ctrl.cur &= ~0xF;
            o->ctrl.cur |= dir;
            o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
            o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        }
        return;
    }
    o->status |= WALK_ST_STICK;
    switch (o->motionKind) {
#ifdef VERSION_F2
    case 0x1A:
    case 0xB0:
    case 0x27:
    case 0x31:
        eight = 1;
        break;
    case 0x80:
        if (o->act[1] != 0x32) {
            eight = 1;
        }
        break;
#else
    case 0x1A:
    case 0xB0:
    case 0x80:
    case 0x27:
    case 0x31:
        eight = 1;
        break;
#endif
    case 0x15:
        hold = 1;
    case 0x16:
        walk = 1;
        break;
    }
    if (o->character == 1 && o->motionKind == 0x41) {
        eight = 1;
    }
    if (eight) {
        switch ((o->ctrl.rangle + 0x2000) & 0xC000) {
        case 0:
            dir = 1;
            break;
        case 0x2000:
            dir = 5;
            break;
        case 0x4000:
            dir = 4;
            break;
        case 0x6000:
            dir = 6;
            break;
        case 0x8000:
            dir = 2;
            break;
        case 0xA000:
            dir = 10;
            break;
        case 0xC000:
            dir = 8;
            break;
        case 0xE000:
            dir = 9;
            break;
        }
        o->ctrl.cur &= ~0xF;
        o->ctrl.cur |= dir;
        if (o->unkBD0) {
            o->ctrl.cur = 0;
        }
        o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
        o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
        return;
    }
    if (D_003AEF54[0] && !WALK_NPC(o)) {
#ifdef VERSION_F2
        if (o->keepDirection) {
            o->stickHeading += (s16)((o->ctrl.rangle & 0xFFF0) - (o->cutStick & 0xFFF0));
        }
#endif
        o->keepDirection = 1;
        o->cutStick = o->ctrl.rangle;
    }
    D_003AEF54[0] = 0;
    a = (s16)((s16)func_00346C50(gCameraPos, gCameraTarget) & 0xFFF0);
    a = a + (s16)(o->ctrl.rangle & 0xFFF0);
    d = a - o->unk92;
#ifdef VERSION_F2
    if (!(o->keepDirection && o->act[0] == 2 && o->act[1] == 0x32)) {
        o->stickHeading = a;
    }
#else
    o->stickHeading = a;
#endif
    for (i = 0; i < 5; i++) {
        if (o->motionKind == 0x16) {
            if (d >= D_006DEC10[i][0] || d <= D_006DEC10[i][1]) {
                sect = i;
                break;
            }
        } else {
            if (d >= D_006DEBF0[i][0] || d <= D_006DEBF0[i][1]) {
                sect = i;
                break;
            }
        }
    }
    if (o->keepDirection) {
        if ((u16)(o->cutStick - o->ctrl.rangle + 0x71C) < 0xE39) {
            if (o->motionKind == 2) {
                sect = 4;
            } else {
                sect = 0;
            }
        }
    }
    switch (sect) {
    case 0:
        dir |= 1;
        break;
    case 1:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 2:
        dir |= 1;
        dir |= (d & 0x8000) ? 8U : 4U;
        break;
    case 3:
    case 4:
        if (WALK_NPC(o)) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
#ifdef VERSION_F2
        if ((o->status & WALK_ST_FREE) && o->floorKind != 3) {
#else
        if (o->status & WALK_ST_FREE) {
#endif
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
            break;
        }
        if (o->keepDirection) {
            hold = 1;
        }
        r = (s32)WALK_NEAR(o, 0, -0x8000, 0, o->motionKind == 2 ? 320.0f : 300.0f);
        if (r && !(o->ctrl.cur & 0x10)) {
            walk = 1;
            hold = 0;
        }
        if (o->motionKind == 2 && o->keepDirection && ((o->ctrl.pressed & 0x10) || !r)) {
            walk = 0;
            hold = 1;
        }
        if (hold && walk) {
            dir |= 1;
            dir |= (d & 0x8000) ? 8U : 4U;
        } else {
            dir |= 2;
        }
        if (!walk) {
            dir |= 0x10;
            o->ctrl.prev[0] &= ~0x10;
        }
        break;
    }
    o->ctrl.cur &= ~0xF;
    o->ctrl.cur |= dir;
    if (o->unkBD0) {
        o->ctrl.cur = 0;
    }
    o->ctrl.pressed = o->ctrl.cur & ~o->ctrl.prev[0];
    o->ctrl.released = o->ctrl.prev[0] & ~o->ctrl.cur;
}

/* Whether the player may be interrupted (by act/step) in its current action. */

/* likely: Char_IsMinorStepChange (medium; Player_Step sends no message for these changes)
   File 2 does not let action 1 steps 0xC to 0xE or 0x32 through, and in action 2 takes step 0x32 instead of 7.
   Both games. */
s32 test_actor_action_one_or_two_substate_context_admission_candidate(DrawObjFull *o, u8 act, u8 step) {
    switch (o->act[0]) {
    case 1:
        switch (o->act[1]) {
        case 0x1:
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x31:
        case 0x9:
        case 0xA:
        case 0xB:
#ifdef VERSION_F1 /* not in File 2 */
        case 0xC:
        case 0xD:
        case 0xE:
        case 0x32:
#endif
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
        case 0xA0:
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x4A:
        case 0x4B:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x53:
        case 0x54:
        case 0x55:
        case 0xCD:
        case 0xD0:
        case 0xD1:
        case 0x81:
        case 0x82:
        case 0x83:
            return 1;
        }
        break;
    case 2:
        if (act == 2) {
            switch (step) {
            case 1:
                switch (o->act[1]) {
                case 2:
                    if (gRoomItemCount[o->handItem][0] == 0) {
                        return 1;
                    }
                    break;
                }
                break;
            case 5:
            case 6:
                switch (o->act[1]) {
                case 9:
                    return 1;
                case 2:
                    if (gRoomItemCount[o->handItem][0] == 0) {
                        return 1;
                    }
                    break;
                }
                break;
            }
        }
        switch (o->act[1]) {
        case 2:
            if (gRoomItemCount[o->handItem][0] == 0) {
                return 1;
            }
            break;
        case 0:
        case 1:
#ifdef VERSION_F1
        case 7:
#endif
        case 5:
        case 6:
        case 10:
#ifdef VERSION_F2 /* File 2 lets 0x32 through here instead of 7 */
        case 0x32:
#endif
            return 1;
        }
        break;
    }
    return 0;
}

/* Our player, every 30 ticks while standing or walking (action 1 and these steps): the
   serialize_actor_state_message_candidate 2 message. */

/* likely: Player_SendWalkUpdate (medium; every 30 frames serialize_actor_state_message_candidate(o, 2) while walking)
   File 1 only. */
void periodically_serialize_selected_actor_substate_set_candidate(DrawObjFull *o) {
    if (D_0048BF88[0] == 0 && D_0048BF93[0] % 30 == 0 && o->kind == gGamePlayerNo[0]) {
        switch (o->act[0]) {
        case 1:
            switch (o->act[1]) {
            case 0:
            case 1:
            case 0x2:
            case 0x3:
            case 0x4:
            case 0x5:
            case 0x6:
            case 0x7:
            case 0x8:
            case 0x9:
            case 0xA:
            case 0xB:
            case 0xC:
            case 0xD:
            case 0xE:
            case 0x99:
            case 0x9A:
            case 0x9B:
            case 0x9C:
            case 0x9D:
            case 0x9E:
            case 0x9F:
            case 0xA0:
            case 0x24:
            case 0x74:
            case 0x75:
            case 0x76:
            case 0x77:
            case 0x78:
            case 0x79:
            case 0x7A:
            case 0x7B:
            case 0x7C:
            case 0x4A:
            case 0x4B:
            case 0x4C:
            case 0x4D:
            case 0x4E:
            case 0x4F:
            case 0x50:
            case 0x51:
            case 0x52:
            case 0x53:
            case 0x54:
            case 0x55:
            case 0xCD:
            case 0xD0:
            case 0xD1:
            case 0x81:
            case 0x82:
            case 0x83:
                serialize_actor_state_message_candidate(o, 2);
                break;
            }
            break;
        }
    }
}

#ifdef VERSION_F2
void func_0063AB00(DrawObjFull *o);
#define increment_actor_counter_d28_unless_disabled func_0063AB00
void func_005C8A00(DrawObjFull *o);
void func_00638EE0(DrawObjFull *o);
extern void (*D_006DEC90[])(DrawObjFull *o);
#endif
/* A player's frame: the position and angles before the move kept, controls and the action's
   step (for those we run), then the after-step, breathing and 0xBA0 & 0x80's set_head_node_height_by_mode.
   Both games. */
void Player_Step(DrawObjFull *o) {
    sample_actor_surface_height_type81_candidate(o);
    Char_UpdateFloor(o);
    *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
    *(Rot4 *)o->prevRot = *(Rot4 *)&o->unk90;
    increment_actor_counter_d2c_unless_disabled(o);
    increment_actor_counter_d28_unless_disabled(o);
    if (o->type != 0 || (D_0048BF88[0] == 0 && (is_session_submode_1_or_2() != 1 || o->kind == gGamePlayerNo[0]))) {
        D_0023BF14 = o->act[0];
        D_0023BF10 = o->act[1];
#ifdef VERSION_F2
        func_005C8A00(o);
#else
        func_005C41A0(o);
#endif
        Char_UpdateBleedPoison(o);
        Char_CheckDeath(o);
        Char_TakePendingHit(o);
        Player_UpdateVirus(o);
        Char_TickAuxiliary(o);
        Player_UpdateDyingInfection(o);
        if (o->type == 0) {
            Char_StartReaction(o);
            Player_SetStickButtons(o);
#ifdef VERSION_F2
            if (Char_HandleJointRequest(o)) {
                Char_CheckZonesAndIdle(o);
            } else
#else
            Char_HandleJointRequest(o);
#endif
                if (is_locally_controlled_actor(o) == 1) {
                if (D_0048BF7E[0] == 0) {
#ifdef VERSION_F2
                    D_006DEC90[o->act[0]](o);
#else
                    jtbl_006DEC90[o->act[0]](o);
#endif
                } else {
                    Char_CheckZonesAndIdle(o);
                }
            } else {
#ifdef VERSION_F2
                D_006DEC90[o->act[0]](o);
#else
                jtbl_006DEC90[o->act[0]](o);
#endif
            }
            if (o->act[0] != D_0023BF14 || o->act[1] != D_0023BF10 || o->act[2] == 0xFF) {
                if (o->act[2] == 0xFF) {
                    Char_SaveStart(o);
                }
                switch (o->act[0]) {
                case 3:
                case 4:
                case 5:
                    serialize_actor_state_message_candidate(o, 5);
                    break;
                default:
                    if (!test_actor_action_one_or_two_substate_context_admission_candidate(o, D_0023BF14, D_0023BF10)) {
                        serialize_actor_state_message_candidate(o, 1);
                    }
                    break;
                }
            }
#ifdef VERSION_F2
            func_00638EE0(o);
#else
            periodically_serialize_selected_actor_substate_set_candidate(o);
#endif
        }
    }
    o->status &= ~VER(0x800000, 0x2000);
    o->flags &= ~0x10100;
    if (is_session_submode_1_or_2() == 1) {
        if (o->room == gOptions.room || D_0048BF88[0] != 0) {
            jtbl_006DECD0[o->act[0]](o);
        }
    } else {
        jtbl_006DECD0[o->act[0]](o);
    }
    o->flags &= ~0x400;
    if (o->unkBD0) {
        o->flags &= ~0x100;
    }
    Char_Breathe(o, 1.0f);
    if (o->status & VER(0x80, 0x20)) {
        set_head_node_height_by_mode(o, 3);
    }
}

/* The reduced per-frame step: the floor, a pending event, death and the action, breathing.
   Both games. */
void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(DrawObjFull *o) {
    Char_UpdateFloor(o);
    Char_HandleJointRequest(o);
    Command_UpdateEndFlags(o);
    Char_Breathe(o, 1.0f);
}

/* A hit taken this frame (0x13F set): falls in a pit (kind-2 floor, 9), bleeds (status 0x80),
   or takes the damage (0x138) and reacts with action 3 (or 5 for strong hits, 0x13D >= 0x80).
   match: HitView names the fields the function reads at many offsets (one address register per FIELD otherwise); the slot's owner
   is read into `cur` before the compare so it joins the compare first. */
typedef struct {
    u8 pad115[0x115];
    u8 f115;
    u8 pad138[0x22];
    s32 f138;
    u8 pad13D[0x1];
    u8 f13D;
    u8 pad13F[0x1];
    u8 f13F;
    u8 f140;
    u8 pad143[0x2];
    u8 f143;
    u8 pad148[0x4];
    u8 f148;
    u8 f149;
    u8 pad14E[0x4];
    u16 f14E;
    u8 f150;
    u8 padC5E[CHR(0xC5E) - CHR(0x151)];
    u16 fC5E;
} HitView;

/* NOT USED BY FILE 2: its own is in game/player/player_46_f2.c.
   File 1 only. */
void Char_TakePendingHit(DrawObjFull *o) {
    HitView *h = (HitView *)o;
    s16 hp;
    s32 id;

#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    if (gGame.unk28 != 0 || gGame.unkBD != 0) {
#else
    if (gGame.unk28 != 0) {
#endif
        h->f13F = 0;
        return;
    }
    if (h->f13F == 0) {
        return;
    }
    h->f13F = 0;
    h->f115 |= 1;
    if (o->type == 0 && h->f150 == 2 && h->f13D == 9) {
        o->status |= 0x40000800;
        o->hp = 0;
        o->status |= 0x20;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        h->f115 |= 1;
        serialize_actor_state_message_candidate(o, 5);
        return;
    }
    if (o->status & 0x200008) {
        return;
    }
    if (o->type == 1 && test_first_room_owner_by_session_mode(gGame.playerNo) == 0) {
        return;
    }
    if (o->unkBD0 != 0 && h->f148 == 0) {
        return;
    }
    if (o->status & 0x80) {
        if ((s16)h->fC5E - D_0023AE70[h->f140] <= 0) {
            h->fC5E = 1;
        } else {
            h->fC5E -= D_0023AE70[h->f140];
        }
        if (h->f13D >= 0x10) {
            h->f13D = 1;
        }
        o->act[0] = 3;
        o->act[1] = h->f13D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        h->f115 |= 1;
        return;
    }
    if (h->f148 == 0 && is_locally_controlled_actor(o) == 1 && (gPlayers[h->f149 & 3].status & 0x80)) {
        Log_EventRecordWithValues(0x25, gPlayers[h->f149].character, 0);
    }
    if ((h->f143 & 2) && !(o->status & 0x400000)) {
        set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 1);
    }
    if ((h->f143 & 4) && !(o->status & 0x400000)) {
        set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 2);
    }
    o->unkC64 = 0;
    o->doorPending = 0;
    o->reactionPending = 0;
    if (is_locally_controlled_actor(o) == 1) {
        clear_gameplay_ui_owner_gate_and_close_candidate();
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x16) {
        if (o->type == 0) {
            id = o->kind + 1;
        } else {
            id = o->npcModel + 5;
        }
        {
            u16 cur = gRoomItems[o->pickUpItem].owner;

            if (cur != id) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
            }
        }
    }
    if (o->type == 0 && o->act[0] == 1 && o->act[1] == 0x24) {
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->useItem);
        remove_item_object_for_actor(o, 0, o->useItem);
    }
    if (o->type == 0 && o->act[0] == 2 && o->act[1] == 0xB) {
        o->status |= 0x80000000;
        Player_PutAwayHandItem(o);
    }
    clear_actor_ba0_bit_80000(o);
    clear_nonnull_class_zero_actor_d28_word(o);
    if (h->f14E != 0) {
        adjust_actor_bac_progression_gauge_with_authority_modifier_and_cap_event_gates(o, h->f14E, 0);
    }
    if (is_locally_controlled_actor(o) == 1) {
        show_virus_meter();
    }
    Char_GuardBlockFrontHit(o);
    if (is_locally_controlled_actor(o) == 1 && !(h->f143 & 1)) {
        D_00389694[0] = 1;
    }
    if (h->f13D >= 0x80) {
        if (o->status & 0x800000) {
            return;
        }
        if (o->status & 0xB8) {
            return;
        }
        if (override_hit_reaction(o) != 0) {
            return;
        }
        o->act[0] = 5;
        o->act[1] = (s8)h->f13D - 0x80;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F1_PAL
        memset((u8 *)o + 0xB34, 0, 0x18); /* SLES_515.89 keeps these 0x18 bytes after the ones it adds */
#else
        memset(&o->unk_B1C_2, 0, 0x18);
#endif
    } else {
        hp = o->hp;
        if (h->f138 > 0) {
            request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 3);
        }
        if (gate_actor_health_adjustment_and_refresh_remote_class_candidate(o, h->f138, 0) != 0) {
            o->hp = 0;
            if (override_hit_reaction(o) != 0) {
                return;
            }
            if (hp > 1) {
                o->hp = 1;
            }
            o->act[0] = 3;
            o->act[1] = h->f13D;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 5);
        } else {
            if (override_hit_reaction(o) != 0) {
                return;
            }
            o->act[0] = 3;
            o->act[1] = h->f13D;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 5);
        }
    }
    h->f115 |= 1;
    if (is_session_submode_1_or_2() == 1 && o->type == 1) {
        o->status |= 0x10000000;
        serialize_actor_state_message_candidate(o, 5);
        o->status &= ~0x10000000;
    }
}

/* Runs the action's after-step (jtbl_006DECD0 by act[0]).
   Both games. */
void Char_RunSecondaryAction(DrawObjFull *o) {
    jtbl_006DECD0[o->act[0]](o);
}

/* Action 0: the character appears (then the action's kind runs at once).
   Both games. */
void Char_ActAppear(DrawObjFull *o) {
    o->act[0]++;
    o->visible = 1;
    func_005E91A0(o);
    o->flags |= 0x8000000;
    if (o->type == 0) {
        o->unkBD0 = 0;
    }
    route_session_op_two_zero_args(o->kind);
    Char_RunKindStep(o);
}

/* Clears the status bit before calling the handler for this step of the action.
   Both games. */
void Char_RunKindStep(DrawObjFull *o) {
    o->status &= ~VER(0x200, 0x400);
    jtbl_006DED10[o->act[1]](o);
}
/* How fast the character turns this frame (0x10000 a turn): by its action, condition and
   weapon, doubled at 30 fps; while aiming (0xBA0 & 0x2000) scaled by how far it has to turn.
   Both games. */
s16 Char_GetTurnSpeed(DrawObjFull *o) {
    s16 sp;
    u8 cond = o->condition;
    s16 t;
    f32 f;
    s16 d;
    u8 w;

    if (o->pushTime != 0) {
        return 0;
    }
    if (o->status & VER(0x18, 8)) {
        cond = 3;
    }
    if (o->status & VER(0x20, 0x40)) {
        cond = 0;
    }
    /* Which row of the tables (t) and whether the animation's speed scales the turn (f). */
    switch (o->motionKind) {
    case 0xA:
    case 0:
        f = o->motionSpeed;
        t = 0;
        break;
    case 1:
        f = 1.0f;
        t = 1;
        break;
    case 2:
        f = 1.0f;
        t = 2;
        break;
    case 3:
        f = 1.0f;
        t = 3;
        break;
#ifndef VERSION_F2
    case 4:
        f = 1.0f;
        t = 4;
        break;
#endif
    case 7:
    case 0x2D:
    case 0x2F:
    case 0x2E:
        f = 1.0f;
        t = VER(5, 4);
        break;
    case 0x80:
        f = o->motionSpeed;
        t = 0;
        break;
    case 0x21:
        f = o->motionSpeed;
        t = VER(6, 5);
        break;
    case 0x22:
        f = 1.0f;
        t = VER(7, 6);
        break;
    case 0x23:
        f = 1.0f;
        t = VER(8, 7);
        break;
    case 0x24:
        f = 1.0f;
        t = VER(9, 8);
        break;
    default:
        f = 1.0f;
        t = 0;
        break;
    }
    /* The turn from the tables. */
    if (o->motionKind != 0x80) {
        w = D_006E5944[(u16)o->weaponKind].heavy;
        if (o->status & VER(0x2000, 0x800000)) {
            sp = D_006E7690[t][cond * 10 + w];
        } else {
            sp = D_006E72E0[t][cond * 10 + w];
        }
        if (o->status & VER(0x80, 0x20)) {
            sp = D_006E76C0[t];
        }
    } else {
        sp = D_006E7210[cond][D_006E5944[(u16)o->weaponKind].unk1];
    }
    /* Bit 0x8000: the value is a row of the per-character tables. */
    if (sp & 0x8000) {
        if (o->status & VER(0x2000, 0x800000)) {
            sp = D_006E7630[sp & 0x7FFF][o->character];
        } else {
            sp = D_006E7280[sp & 0x7FFF][o->character];
        }
    }
    /* Twice as much at 30 frames a second; scaled by the animation's speed. */
    sp *= (s16)(gOptions.halfRate ? 2 : 1);
    if (f > 0.0f) {
        sp = sp * f;
    }
    /* With the buttons, or in motionKind 0x80, that is all. With the stick, fit the turn still to make. */
    if (!(o->status & VER(0x2000, 0x800000))) {
        return sp;
    }
    if (o->motionKind == 0x80) {
        return sp;
    }
    switch (o->act[1]) {
    case 4:
    case 5:
    case 7:
    case 8:
        if (o->unk1E4 < FIELD(o, f32, 0x1EC)) {
            sp *= 2;
        }
        break;
    }
    switch (o->act[1]) {
    case 9:
    case 10:
    case 11:
        if (flAbs(o->stickHeading - 0x8000 - o->rot[1]) <= sp) {
            sp = flAbs(o->stickHeading - 0x8000 - o->rot[1]);
        }
        break;
    default:
        d = o->stickHeading - o->rot[1];
        d = d == -0x8000 ? 0x7FFF : d;
        d = flAbs(d);
        if (d < sp) {
            sp = d;
        } else if (d > 0x6000) {
            sp *= 4;
        } else if (d > 0x4000) {
            sp *= 2;
        }
        break;
    }
    return sp;
}

/* Kind 1/2 of action 1: turning on the spot (act[1] 1 one way, else the other).
   Both games; File 2 tests other status bits.
   Both games. */
void Char_StepTurn(DrawObjFull *o) {
    s16 m;

    o->flags |= 0x100;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    if (o->act[1] == 1) {
        o->unk92 -= Char_GetTurnSpeed(o);
    } else {
        o->unk92 += Char_GetTurnSpeed(o);
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        if (o->status & 8) {
            o->motionSpeed = 1.0f;
        }
        if (o->status & VER(0x80, 0x20)) {
            o->motionSpeed = D_00239DFC;
        }
    case 1:
        o->act[2]++;
        if (!(o->status & VER(0x2000, 0x800000))) {
            or_primary_animation_track_flags_82(o);
            switch (o->motion) {
            case 0x2003:
                m = 0x2003;
                break;
            case 0x2004:
                m = 0x2004;
                break;
            default:
                m = 0x2003;
                break;
            }
            if (o->motion != m) {
                Char_StartMotion(o, m, Char_GetMotionLoopFrame(o, m, 0), 14.0f);
                activate_actor_animation_track_banks(o);
            } else {
                tick_actor_animation_tracks_candidate(o, o->motionSpeed);
                activate_actor_animation_track_banks(o);
            }
        } else {
            tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        }
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 0xFF:
    default:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 12.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* How far pos is from o.
   Both games. */
f32 Char_GetDistance(DrawObjFull *o, f32 *pos) {
    f32 d[3];

    d[0] = pos[0] - o->pos[0];
    d[1] = pos[1] - o->pos[1];
    d[2] = pos[2] - o->pos[2];
    return flvecCalcLength(d);
}

/* How far pos is from o across the floor (the height left out).
   Both games. */
f32 Char_GetFloorDistance(DrawObjFull *o, f32 *pos) {
    Vec3 d;
    f32 *p = &d.x;

    p[0] = pos[0] - o->pos[0];
    p[1] = pos[1] - o->pos[1];
    p[2] = pos[2] - o->pos[2];
    d.y = 0.0f;
    return flvecCalcLength(p);
}

/* The character 0xC66 names (a player's number, or with 0x8000 func_00634C00's); NULL for 0xFFFF.
   Both games. */
DrawObjFull *Char_GetLinked(DrawObjFull *o) {
    DrawObjFull *r = NULL;
    u16 h = o->unkC66;

    if (h == 0xFFFF) {
        return r;
    }
    switch ((s32)(h & 0x8000) >> 15) {
    case 0:
        r = &gPlayers[h & 0x7FFF];
        break;
    case 1:
        r = func_00634C00(h & 0x7FFF);
        break;
    }
    return r;
}

/* o's identity for the network: a player's number, or an NPC's model + 1 with bit 0x8000.
   Both games. */
u16 Char_GetNetId(DrawObjFull *o) {
    switch (o->type) {
    case 0:
        return o->kind;
    case 1:
        return o->npcModel | 0x8000;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c. */
/* Whether the floor 30 ahead of o (50 up; behind it when it moves backwards, 0x4EC < 0) is of
   kind 1; out gets the point.
   File 1 only. */
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out) {
    u8 kind;
    u8 r = 0xFF;

    out[0] = 0.0f;
    out[1] = 50.0f;
    out[2] = 30.0f;
    if (!(*(f32 *)&o->unk4E4[2] < 0.0f)) {
        flvecRotY(out, D_00239D30 * (s32)(u16)o->unk92 / 65536.0f);
    } else {
        flvecRotY(out, D_00239D30 * (s32)((o->unk92 + 0x7FFF + 1) & 0xFFFF) / 65536.0f);
    }
    out[0] += o->pos[0];
    out[1] += o->pos[1];
    out[2] += o->pos[2];
    Coll_GetFloorHeight(out, &kind, 1);
    if (kind == 1) {
        r = 1;
    }
    Coll_GetFloorHeight(out, &kind, 0xFF);
    return r;
}

/* Starts walk motion n (0-2) unless it already plays (act[2] = 1), carrying the frame over when
   the walk kind is the same; on a floor of another kind (or while walk motion 0x2010-0x2015
   plays) it uses the first condition's motion.
   Both games. */
void Char_StartWalkMotion(DrawObjFull *o, u8 n) {
    f32 frame;
    u8 kind;
    u8 r;
    u16 *id;
    f32 tmp[4];

    /* match: a switch keeps the original's empty delay slot */
    switch (o->act[2]) {
    case 0xFF:
        return;
    }
    r = Char_IsFloorKind1Ahead(o, tmp);
    switch (n) {
    case 0:
        kind = 1;
        break;
    case 1:
        kind = 2;
        break;
    case 2:
        kind = 3;
        break;
    }
    if (r == 1) {
        id = &D_006E7C10[classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate(o) & 3][n];
        if (o->motion == *id) {
            o->act[2] = 1;
            return;
        }
        if (o->motionKind == kind) {
            frame = Char_MapFrameToMotion(o, *id, 0);
            *(MotLayer32 *)((u8 *)o + 0x364) = *(MotLayer32 *)((u8 *)o + 0x1E4);
            copy_matching_model_component_parameters_into_instance_component_bank_candidate(o, 0);
        } else {
            frame = 0.0f;
            memset((u8 *)o + 0x364, 0, 0x20);
        }
        o->motionSpeed = 1.0f;
        o->motionSpeed *= o->walkScale;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, *id, frame, 30.0f);
        activate_actor_animation_track_banks(o);
        o->motionKind = kind;
        o->act[2] = 2;
        return;
    }
    switch (o->motion) {
    case 0x2010:
    case 0x2011:
    case 0x2012:
    case 0x2013:
    case 0x2014:
    case 0x2015:
        id = &D_006E7C10[0][n];
        frame = Char_MapFrameToMotion(o, *id, 0);
        *(MotLayer32 *)((u8 *)o + 0x364) = *(MotLayer32 *)((u8 *)o + 0x1E4);
        copy_matching_model_component_parameters_into_instance_component_bank_candidate(o, 0);
        o->motionSpeed = 1.0f;
        o->motionSpeed *= o->walkScale;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, *id, frame, 30.0f);
        activate_actor_animation_track_banks(o);
        o->motionKind = kind;
        o->act[2] = 2;
        break;
    }
}

/* Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed.
   File 2 carries the stride over from motion kind 3 only, speeds up on status bit 0x20 and works the speed out again
   on every step.
   Both games. */
void Char_StepWalk(DrawObjFull *o) {
    f32 start = 0.0f;
    u8 r;
    f32 tmp[4];

    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, start, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[1]) {
    case 3:
    case 4:
    case 5:
        o->flags |= 0x100;
        break;
    }
    switch (o->act[1]) {
    case 3:
        break;
    case 4:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 5:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    r = Char_IsFloorKind1Ahead(o, tmp);
    Char_StartWalkMotion(o, 0);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (r != 1) {
            switch (o->motionKind) {
            case 3:
#ifndef VERSION_F2
            case 4: /* File 2 carries the stride over from motion kind 3 only */
#endif
                Char_StepWalkLayer(o);
                start = Char_GetStrideFrame(o, 0x2003);
                break;
            }
        }
        o->motionKind = 1;
        o->unkD10[0] = 1;
        if (o->motion != 0x2003) {
            Char_StartMotion(o, 0x2003, start, 10.0f);
        }
        break;
    case 1:
        if (r != 1 && o->motion != 0x2003) {
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            Char_StartMotion(o, 0x2003, 0.0f, 10.0f);
        }
        o->act[2]++;
        o->motionKind = 1;
        o->unkD10[0] = 1;
        switch (o->act[1]) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            Char_ClearStart(o);
            break;
        }
        activate_actor_animation_track_banks(o);
#ifdef VERSION_F2
    case 2: /* File 2 works the speed out again on every step */
#endif
        o->motionSpeed = 1.0f;
        if (o->status & VER(0x80, 0x20)) {
            o->motionSpeed *= D_00239DFC;
        }
        o->motionSpeed *= o->walkScale;
#ifndef VERSION_F2
    case 2:
#endif
        Char_StepWalkLayer(o);
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 0xFF:
    default:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
    Char_TakeStepMove(o);
}

/* Action 1, step 0x15 (?): turning round on the spot (motion 0x200A, then 0x200B), then
   standing.
   Both games. */
void Char_StepTurnRound(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    o->flags |= 0x100;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 5;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x200A, 0.0f, 10.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            Char_StartMotion(o, 0x200B, 0.0f, 0.0f);
            o->unk92 += 0x8000;
            o->act[2]++;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 12.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

/* Action 1, steps 6-8: running, its motion 0x2005. File 2 starts the motion banks before working out the speed,
   works it out again on every step and slows down in water (0x188, below 0x184). Both games. */
#ifdef VERSION_F2
extern f32 D_00239D80;
#endif
/* Both games. */
void Char_StepRun(DrawObjFull *o) {
    f32 start = 0.0f;
    u8 r;
    f32 tmp[4];

    o->flags |= 0x100;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, start, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[1]) {
    case 6:
    case 7:
    case 8:
        o->flags |= 0x100;
        break;
    }
    switch (o->act[1]) {
    case 6:
        break;
    case 7:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 8:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    r = Char_IsFloorKind1Ahead(o, tmp);
    Char_StartWalkMotion(o, 2);
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (r != 1) {
            switch (o->motionKind) {
            case 1:
                Char_StepWalkLayer(o);
                start = Char_GetStrideFrame(o, 0x2005);
                break;
            }
        }
        o->motionKind = 3;
        o->unkD10[0] = 2;
        if (o->motion != 0x2005) {
            if (o->character == 0 && o->motion != 0x2003 && start < 1.0f) {
                or_primary_animation_track_flags_82(o);
                Char_StartMotion(o, 0x2005, start, -10.0f);
            } else {
                Char_StartMotion(o, 0x2005, start, 10.0f);
            }
        }
        break;
    case 1:
        if (r != 1 && o->motion != 0x2005) {
            Char_StartMotion(o, 0x2005, 0.0f, 10.0f);
        }
        o->act[2]++;
        o->motionKind = 3;
        o->unkD10[0] = 2;
        switch (o->act[1]) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            Char_ClearStart(o);
            break;
        }
#ifdef VERSION_F2
        activate_actor_animation_track_banks(o);
    case 2: /* File 2 works the speed out again on every step, and slows down in water */
        o->motionSpeed = 1.0f;
        if (o->status & 0x20) {
            o->motionSpeed *= D_00239DFC;
        }
        o->motionSpeed *= o->walkScale;
        if (o->inWater && r != 1 && FIELD(o, u8, 0xBB2) < 2 && o->pos[1] < o->waterY) {
            o->motionSpeed *= D_00239D80;
        }
#else
        o->motionSpeed = 1.0f;
        if (o->status & 0x80) {
            o->motionSpeed *= D_00239DFC;
        }
        o->motionSpeed *= o->walkScale;
        activate_actor_animation_track_banks(o);
    case 2:
#endif
        Char_StepWalkLayer(o);
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 0xFF:
    default:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
    Char_TakeStepMove(o);
}

/* Steps an extra motion layer along with the main one (twice as fast with gOptionsHalfRate set).
   Both games. */
void Char_StepWalkLayer(DrawObjFull *o) {
    MotLayers *l = (MotLayers *)o;
    f32 tmp[4];
    f32 len;
    f32 k;
    s32 a;

    if (Char_IsFloorKind1Ahead(o, tmp) == 1) {
        len = l->len;
        if (len != 0.0f && (l->flags0 & 8)) {
            k = 1.0f;
            if (gOptionsHalfRate[0]) {
                k *= 2.0f;
            }
            advance_animation_track_frame_and_boundary_flags(&l->frame, k * (o->motionSpeed * (len / l->len0)));
            a = **(s32 **)((u8 *)o->model + 4);
            if (a != 0) {
                Anim_PoseLayer(l->frame, a, 0);
                flCalcTransVelocity(l->frame - o->motionSpeed * (k * (l->len / l->len0)), l->frame, l->root,
                                    *(void **)((u8 *)o->model + 0xA24));
                (*(s32 **)((u8 *)o->model + 0xA24))[0x70 / 4] = 0;
                (*(s32 **)((u8 *)o->model + 0xA24))[0x74 / 4] = 0;
                (*(s32 **)((u8 *)o->model + 0xA24))[0x78 / 4] = 0;
            }
        }
    }
}
/* Action 1/0x16: picking up item unkC7A (Char_StartPickUp): (0-2) the motion for its height (or a
   carried one's), (3) until the frame it's taken, then asks for it (online: the server answers
   in unkB34, 4), (5) partners wait and take it (execute_single_inventory_admission_result_candidate), players until pickup_confirmation_ui_service says,
   (6) the rest of the motion, (7) back to standing.
   File 1 only. */
#define TAKE_ITEM_DONE(o) \
    (o)->motionKind = 0; \
    (o)->unk548 &= ~1; \
    (o)->act[0] = 1; \
    (o)->act[1] = 0; \
    (o)->act[2] = 1; \
    (o)->act[3] = 0; \
    Char_SaveStart(o); \
    Char_StartMotion(o, 0x2050, 0.0f, 10.0f); \
    activate_actor_animation_track_banks(o)

/* SLES_515.89 also stops waiting once the virus is full, as File 2 does. */
#if defined(VERSION_F2) || defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
#define PICK_UP_TIME_IS_UP(o) ((o)->timer1 == 0 || (u32)(o)->virus >= gVirusMax[(o)->character])
#else
#define PICK_UP_TIME_IS_UP(o) ((o)->timer1 == 0)
#endif
#ifdef VERSION_F2
#define PICK_UP_ANSWERED(o) (pickup_confirmation_ui_service(o) != 0)
#else
#define PICK_UP_ANSWERED(o) (pickup_confirmation_ui_service(o, 0) != 0)
#endif

/* Action 1/0x16: picking up item unkC7A (Char_StartPickUp): (0-2) the motion for its height (or a
   carried one's), (3) until the frame it's taken, then asks for it (online: the server answers
   in unkB34, 4), (5) partners wait and take it (execute_single_inventory_admission_result_candidate),
           players until pickup_confirmation_ui_service says,
   (6) the rest of the motion, (7) back to standing.
   In File 2 a character whose virus is at its limit stops waiting for the answer in (5).
   Both games. */
void Char_StepPickUp(DrawObjFull *o) {
    u8 cond = o->condition;
    u8 own;
    DrawObjFull *q;

    if (o->status & 8) {
        cond = 3;
    }
    o->moveFlags |= 0xC;
    o->unk31[1] = 0xFF;
    if (o->flags & 0x400) {
        if (o->kind == gGame.playerNo) {
            if (o->kind + 1 != (u16)gRoomItems[o->pickUpItem].owner) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
            }
            o->unkC64 = 0;
            if (o->act[2] == 0) {
                o->act[0] = 1;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                serialize_actor_state_message_candidate(o, 1);
                TAKE_ITEM_DONE(o);
                return;
            }
            o->act[2] = 6;
            serialize_actor_state_message_candidate(o, 1);
        }
    }
    if (Char_TakeMotionChange(o) != 0) {
        TAKE_ITEM_DONE(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 9;
        o->unk_D10 = 1;
        Char_SaveStart(o);
        o->timer1 = gOptions.halfRate != 0 ? 900 : 1800;
        if (o->type == 0 && is_session_offline() == 1 && o->isNpc != 0) {
            o->timer1 = gOptions.halfRate != 0 ? 15 : 30;
        }
        /* fall through */
    case 1:
        o->act[2]++;
        /* fall through */
    case 2:
        o->act[2]++;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        if ((u16)gRoomItems[o->pickUpItem].owner != 0) {
            o->pickUpHeight = 2;
            Char_StartMotion(o, 0x2036, 0.0f, 10.0f);
            o->act[3] = 5;
        } else {
            Char_StartMotion(o, D_006E77E0[o->pickUpHeight], 0.0f, 10.0f);
            o->act[3] = o->pickUpHeight;
        }
        if (o->type == 1) {
            o->act[2] = 6;
        }
        break;
    case 3:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E76F0[(u8)o->motionGroup][cond][o->act[3]],
                                                             o->motionSpeed) != 0) {
            o->act[2]++;
            o->timer0 = gOptions.halfRate != 0 ? 600 : 1200;
            if (is_session_submode_1_or_2() == 1) {
                if (o->kind == gGame.playerNo) {
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->pickUpItem);
                } else {
                    o->act[2]++;
                }
            } else {
                o->act[2]++;
            }
        }
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 4:
        if (is_session_submode_1_or_2() != 1) {
            break;
        }
        own = (u8)gRoomItems[o->pickUpItem].owner;
        if (own && own != o->kind + 1) {
            if (own < 5) {
                if (gPlayers[own - 1].motionKind != 0x15) {
                    o->act[2] = 6;
                    serialize_actor_state_message_candidate(o, 1);
                    if (is_session_offline() == 1) {
                        o->serverAnswer = 0;
                        ItemSlot_Release(o->pickUpItem, o->kind);
                    }
                    break;
                }
            } else {
                q = (Character *)Npc_FindByModel(own - 1);
                if (q == NULL) {
                    o->act[2] = 6;
                    serialize_actor_state_message_candidate(o, 1);
                    if (is_session_offline() == 1) {
                        o->serverAnswer = 0;
                        ItemSlot_Release(o->pickUpItem, o->kind);
                    }
                    break;
                }
                if (q->motionKind != 0x15) {
                    o->act[2] = 6;
                    serialize_actor_state_message_candidate(o, 1);
                    if (is_session_offline() == 1) {
                        o->serverAnswer = 0;
                        ItemSlot_Release(o->pickUpItem, o->kind);
                    }
                    break;
                }
            }
        }
        if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
            o->serverAnswer = 0;
        }
        if (o->serverAnswer == 1) {
            o->serverAnswer = 0;
            o->act[2] = 5;
            break;
        }
        if (--o->timer0 == 0 || o->serverAnswer == 2) {
            o->serverAnswer = 0;
            o->act[2] = 6;
            if (o->timer0 == 0) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
            }
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 5:
        o->unk31[1] = 0;
        if (is_session_offline() == 1 && o->isNpc != 0) {
            if (o->timer1 != 0) {
                o->timer1--;
                break;
            }
            o->act[2]++;
            if ((s8)execute_single_inventory_admission_result_candidate(o, o->wantItem, o->itemPlace, o->itemFound) ==
                0) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->wantItem);
            }
            break;
        }
        if (o->kind != gGame.playerNo) {
            break;
        }
        if (o->timer1 != 0) {
            o->timer1--;
        }
        if (PICK_UP_TIME_IS_UP(o)) {
            o->ctrl.pressed = 0x10;
            o->ctrl.prev[0] = 0;
        }
        own = (u8)gRoomItems[o->pickUpItem].owner;
        if (own && gPlayers[own - 1].motionKind != 0x15) {
            o->ctrl.pressed = 0x10;
            o->ctrl.prev[0] = 0;
        }
        if (PICK_UP_ANSWERED(o)) {
            o->act[2]++;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 6:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[o->act[3]], D_006E76F0[(u8)o->motionGroup][cond][o->act[3]], 10.0f);
        /* fall through */
    case 7:
        o->unk31[1] = 0;
        if ((s8)tick_actor_animation_tracks_candidate(o, o->motionSpeed) <= 0) {
            break;
        }
        TAKE_ITEM_DONE(o);
        break;
    }
}
void Task_HideTakenItem(HandTask *t);

/* Action 1/0x2F: taking item unkC7F in hand (Char_StartUseItem): (0) the motion, the item into the
   hand (or put away if it's the one held), its effect's frames; (1) until the motion ends, then
   standing (or action 0x40 if asked).
   File 2 can also go on to step 0x3E.
   Both games. */
void Char_StepTakeInHand(DrawObjFull *o) {
    s16 *e;
    s32 n;

    o->moveFlags |= 0xC;
    if (Char_TakeMotionChange(o) != 0) {
        PICKUP_DONE(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x17;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        Char_StartMotion(o, 0x2055, 0.0f, 10.0f);
        if (is_session_submode_1_or_2() == 1 && o->kind != gGame.playerNo) {
            break;
        }
        if (o->useItem == 0) {
            break;
        }
        if (o->handItem != 0) {
            if (o->handItem == o->useItem) {
                /* match: the put-away block sits after the case body */
                goto same_item;
            }
            ItemSlot_PutAway(o->handItem);
        }
        o->handItem = o->useItem;
        if (o->type == 0) {
            n = o->kind + 1;
        } else {
            n = o->npcModel + 5;
        }
        gRoomItems[o->handItem].owner = n;
        ItemSlot_ShowInHand(o->handItem);
        o->weaponKind = Char_GetHeldWeaponKind(o);
        e = create_callback_task(o, Task_HideTakenItem);
        if (e != NULL) {
            e[6] = gOptions.halfRate != 0 ? (o->condition == 2 ? 0x22 : 0x1A) / 2 : (o->condition == 2 ? 0x22 : 0x1A);
        }
        break;
    same_item:
        ItemSlot_PutAway(o->handItem);
        o->handItem = 0;
        o->weaponKind = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        if (*(f32 *)&o->unk204[0] < *(f32 *)&o->unk204[4]) {
            break;
        }
        Char_StartMotion(o, 0x2051, 0.0f, 20.0f);
        /* match: written as a switch */
        switch (o->act[3]) {
#ifdef VERSION_F2
        case 0x3E: /* File 2 can also go on to step 0x3E */
            o->act[0] = 1;
            o->act[1] = 0x3E;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
#endif
        case 0x40:
            o->act[0] = 1;
            o->act[1] = 0x40;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        default:
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        break;
    }
}
static inline void vec_add_yz(f32 *d, const f32 *a, const f32 *b) {
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

/* Going through a door (collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate set it up): (0) stands where it should,
   (1-3) Char_StepToDoorSpot until (4) the door motion (D_006E78F0 by unkAB9), (5) its root moves
   start, (6) until the door opens (Actor_StartDoorModelProgram) and the motion's done (then it's moved by the
   root moves, Char_StartColorFade), (7) the room change (online the partner waits, execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate),
   then standing.
   Both games. */
#pragma push
#pragma optimization_level 4 /* match: -O4 schedules case 5/6 bone-offset CSE as in retail */
void Char_StepDoor(DrawObjFull *o) {
    f32 v[3];
    f32 d[3];
    f32 m[16];
    ObjModel *mdl;

    mdl = (ObjModel *)o;
    ((DrawObjFull *)mdl)->moveFlags |= 0xD;
    ((DrawObjFull *)mdl)->flags |= 0x10000;
    ((DrawObjFull *)mdl)->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (*(u8 *)((u8 *)o + 0xA)) {
    case 0:
        o->motionKind = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
        break;
    default:
        if (Char_StepToDoorSpot(o, 1) != 0) {
            o->act[2] = 4;
            o->motionKind = 10;
        }
        break;
    case 4:
        o->act[2]++;
        o->motionKind = 10;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->unk92 = o->moveHeading;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->motion) {
        case 0x201B:
        case 0x201C:
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, -10.0f);
            break;
        default:
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, 2.0f);
            break;
        }
        if (o->atDoor != 0 && o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        o->status |= VER(0x10000, 0x2000000);
        break;
    case 5:
        o->act[2]++;
        mdl = o->model;
        o->moveSum[0] = 0.0f;
        o->moveSum[1] = 0.0f;
        o->moveSum[2] = 0.0f;
        o->moveSum[0] += o->rootMove[0];
        vec_add_yz(o->moveSum, o->moveSum, o->rootMove);
        d[0] = o->moveSum[0] * (1.0f / o->scale[1]);
        d[1] = o->moveSum[1] * (1.0f / o->scale[1]);
        d[2] = o->moveSum[2] * (1.0f / o->scale[1]);
        ((f32 *)mdl->unk828)[0x11C / 4] += ((Vec3 *)d)->x;
        ((f32 *)mdl->unk828)[0x120 / 4] += ((Vec3 *)d)->y;
        ((f32 *)mdl->unk828)[0x124 / 4] += ((Vec3 *)d)->z;
        ((f32 *)mdl->unk828)[0x70 / 4] += ((Vec3 *)d)->x;
        ((f32 *)mdl->unk828)[0x74 / 4] += ((Vec3 *)d)->y;
        ((f32 *)mdl->unk828)[0x78 / 4] += ((Vec3 *)d)->z;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 6:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->doorAction].frame[(u8)o->motionGroup],
                                                             o->motionSpeed) != 0) {
            Actor_StartDoorModelProgram(o, o->doorModel);
        }
        if (o->type == 0 && animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->doorAction].open,
                                                                             o->motionSpeed) != 0) {
            Char_SetStopStatus(o);
        }
        if ((s8)tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            flmatInit(m);
            func_00340310(0, o->unk92, 0, (Mat44 *)m);
            flvecApplyMat33(v, o->moveSum, m);
            ((Vec3 *)o->pos)->x += ((Vec3 *)v)->x;
            ((Vec3 *)o->pos)->y += ((Vec3 *)v)->y;
            ((Vec3 *)o->pos)->z += ((Vec3 *)v)->z;
            o->act[2]++;
            Char_StartColorFade(o, 0xFF, gOptions.halfRate != 0 ? 15 : 30);
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            break;
        }
        mdl = o->model;
        o->moveSum[0] += o->rootMove[0];
        vec_add_yz(o->moveSum, o->moveSum, o->rootMove);
        d[0] = o->moveSum[0] * (1.0f / o->scale[1]);
        d[1] = o->moveSum[1] * (1.0f / o->scale[1]);
        d[2] = o->moveSum[2] * (1.0f / o->scale[1]);
        ((f32 *)mdl->unk828)[0x11C / 4] += ((Vec3 *)d)->x;
        ((f32 *)mdl->unk828)[0x120 / 4] += ((Vec3 *)d)->y;
        ((f32 *)mdl->unk828)[0x124 / 4] += ((Vec3 *)d)->z;
        ((f32 *)mdl->unk828)[0x70 / 4] += ((Vec3 *)d)->x;
        ((f32 *)mdl->unk828)[0x74 / 4] += ((Vec3 *)d)->y;
        ((f32 *)mdl->unk828)[0x78 / 4] += ((Vec3 *)d)->z;
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        break;
    case 7:
        if (is_session_offline() == 1 && o->type == 0) {
            if (o->fadeTime == 0) {
                execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(o);
            }
            break;
        }
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}
#pragma pop

#ifndef VERSION_F2
/* (Char_StepToDoorSpot's how 1, or when 0xBA0 & 0x80) Getting to a door's spot by sliding there: near
   enough (40) in 8 / 16 frames with the door's motion (0xF0), else walking the start motion's
   frames (0xF1); 1 once there.
   File 1 only. */
#pragma push
#pragma optimization_level 4 /* match: -O4 matches retail register and branch layout */
s32 Char_SlideToDoorSpot(DrawObjFull *o) {
    f32 d[3];
    CmMotInfo info;
    CmMotRef ref;
    f32 n;
    f32 near;
    s16 m;
    u32 w;

    switch (o->act[2]) {
    case 0:
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        FIELD(o, s16, CHR(0xC4E)) = o->unk92;
        if (o->status & 0x80) {
            Char_StartMotion(o, 0x2003, 0.0f, -16.0f);
            o->timer3 = gOptions.halfRate != 0 ? 8 : 16;
            o->act[2] = 0xF0;
            break;
        }
        switch (o->doorAction) {
        case 1:
        case 3:
        case 5:
        case 9:
        case 0x21:
        case 0x27:
        case 0x2A:
        case 0x2E:
        default:
            m = 0x201B;
            near = 40.0f;
            if ((u16)((s16)func_00346C50(o->pos, o->moveStart) - o->moveHeading) < 0x8000) {
                m = 0x201C;
                near = 40.0f;
            }
            break;
        case 2:
        case 4:
        case 6:
        case 0xA:
        case 0x22:
        case 0x28:
        case 0x13:
            m = 0x201C;
            near = 40.0f;
            if ((u16)((s16)func_00346C50(o->pos, o->moveStart) - o->moveHeading) > 0x8000) {
                m = 0x201B;
                near = 40.0f;
            }
            break;
        }
        d[0] = o->moveStart[0] - o->pos[0];
        d[1] = o->moveStart[1] - o->pos[1];
        d[2] = o->moveStart[2] - o->pos[2];
        if (!(flAbs(flvecCalcLength(d)) <= near)) {
            Char_StartMotion(o, m, 0.0f, 2.0f);
            w = *(u32 *)&D_006E78F0[o->doorAction];
            if (w & 0xF000) {
                ref = *Char_GetMotionRef(o, w & 0xFFFF);
                Char_UnpackMotionRef(o, &info, &ref);
                configure_animation_from_actor_resource518_then_store_selected_motion_halfword(
                    o, info.frame1, 1, 0.0f, -1.0f * o->motionTracks[0].endFrame);
                FIELD(o, f32, 0x388) = 0.0f;
            } else if (w & 0xFFF) {
                configure_animation_from_actor_resource518_then_store_selected_motion_halfword(
                    o, w & 0xFFF, 1, 0.0f, -1.0f * o->motionTracks[0].endFrame);
                FIELD(o, f32, 0x388) = 0.0f;
            }
            o->timer3 = gOptions.halfRate != 0 ? o->motionTracks[0].endFrame / 2.0f : o->motionTracks[0].endFrame;
            o->act[2] = 0xF1;
        } else {
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, -16.0f);
            o->timer3 = gOptions.halfRate != 0 ? 8 : 16;
            o->act[2] = 0xF0;
        }
        break;
    case 0xF0:
    case 0xF1:
        if (o->timer3 != 0) {
            switch (o->act[2]) {
            case 0xF0:
                n = gOptions.halfRate != 0 ? 8 : 16;
                break;
            case 0xF1:
                n = gOptions.halfRate != 0 ? o->motionTracks[0].endFrame / 2.0f : o->motionTracks[0].endFrame;
                break;
            }
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, n - o->timer3, n);
            Angle_Ease(&o->unk92, &FIELD(o, s16, CHR(0xC4E)), &o->moveHeading, n - o->timer3, n);
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->unk92 = o->moveHeading;
                return 1;
            }
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    }
    return 0;
}
#pragma pop
#endif
