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

/* Action 1's step tables (0x20 bytes per set, by Char_CheckWalk's a). */
typedef struct {
    u16 s[16];          /* 1, 2 turning (left, right); 3 forward; 4, 5 turning on the spot (or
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
    u8 heavy;           /* 0x00 */
    u8 unk1;            /* 0x01: its turn-speed column (action 0x80) */
    u8 unk2[0x42];
} WeaponTurn;

typedef struct {
    s32 w[8];
} MotLayer32;

/* The motion layers as Char_StepWalkLayer sees them (cf. objmot_f2.c ObjLayer at 0x1E4). */
typedef struct {
    u8 unk0[0x1E4];
    f32 frame0;         /* 0x1E4: the first layer's frame */
    f32 len0;           /* 0x1E8: the first layer's length */
    u8 unk1EC[0x1F1 - 0x1EC];
    s8 flags0;          /* 0x1F1 */
    u8 unk1F2[0x364 - 0x1F2];
    f32 frame;          /* 0x364: the extra layer's frame */
    f32 len;            /* 0x368: its length */
    u8 unk36C[0x4FC - 0x36C];
    f32 root[3];        /* 0x4FC */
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
    s8 active;          /* 0x00 */
    u8 unk1[7];
    u8 state;           /* 0x08: 0xFF ends it */
    u8 unk9[3];
    s16 timer;          /* 0x0C */
    u8 unkE[0x28 - 0xE];
    DrawObjFull *owner; /* 0x28 */
} HandTask;

/* Adds the motion's root moves into unkC40 and moves the model's bones by them (unscaled). */
#define DOOR_ROOT(o) \
    do { \
        f32 d[3]; \
        f32 *r; \
        (o)->moveSum[0] += *(f32 *)&(o)->unk4E4[0]; \
        (o)->moveSum[1] += *(f32 *)&(o)->unk4E4[1]; \
        (o)->moveSum[2] += *(f32 *)&(o)->unk4E4[2]; \
        d[0] = (o)->moveSum[0] * (1.0f / (o)->scale[1]); \
        d[1] = (o)->moveSum[1] * (1.0f / (o)->scale[1]); \
        d[2] = (o)->moveSum[2] * (1.0f / (o)->scale[1]); \
        r = (f32 *)(o)->model->unk828; \
        r[0x11C / 4] += d[0]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x120 / 4] += d[1]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x124 / 4] += d[2]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x70 / 4] += d[0]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x74 / 4] += d[1]; \
        r = (f32 *)(o)->model->unk828; \
        r[0x78 / 4] += d[2]; \
        (o)->unk4E4[0] = 0; \
        (o)->unk4E4[1] = 0; \
        (o)->unk4E4[2] = 0; \
    } while (0)

typedef struct {
    s16 v[4];
} CmMotRef;

typedef struct {
    u8 unk0[8];
    s16 frame1;         /* 0x8 */
    s16 frame0;         /* 0xA */
} CmMotInfo;

extern Thing gEnemyPool[50];
extern u32 D_0023ACC0;          /* how long it keeps looking at someone: the random part */
extern u32 D_0023ACC4;          /* and the fixed part */
extern f32 D_00477EE8[3];      /* a point in the room (mode 2 looks 170 above it) */
extern s8 D_0048BF88[];
extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;
extern u16 D_00389692[];
extern u8 D_003065A8[];

/* The character's expression (its face's motion table, by kind or NPC model). */
extern u8 D_0023ABA0[8];        /* per character kind */

extern u8 D_0023ABA8[8];        /* (the zombie forms) */
extern u8 D_006DB4FF[];         /* per NPC model (from 1) */
extern u8 D_006DB500[];
extern u8 D_006DB5E0[];
extern void *D_006DB880[];
extern s16 D_006DB6C0[][4];     /* per face: its eyes, -1 ended */
extern EyeDef D_006DB6E0[];
extern u16 D_006DB730[][2];
extern f32 D_006DB740[][3];
extern f32 D_006DB780[];
extern f32 D_006DB790[][3];
extern f32 D_006DB7C0[];
extern f32 D_006DB7D0[][6];
extern f32 D_006DB850[][2];
extern f32 D_0023ABB0[2];
extern s8 D_0023ABE8[8];        /* Cindy's: the four bones the pairs hang from, then the four */
extern s8 D_0023ABF0[8];        /* (her zombie form) */
extern f32 D_006DB8A0[2][3];    /* where the pairs hang, from the bones */
extern f32 D_00239E98;          /* how far the first of a pair hangs */
extern f32 D_00239E9C;          /* and the second */
extern void *D_006DB890[];      /* the faces' other links (by the same number) */
extern u8 D_0048BF92[];
extern u32 D_006E6C90[];        /* per character: its virus per second */
extern f32 D_006E6BF0[];        /* (NPC models, by unkBBE & 7) its rate */
extern f32 D_00239DC8;          /* the % at which the virus is full */
extern u8 D_006FB3E0[][4];      /* per hit kind: its damage set, health set and stagger chance */
extern u16 D_006F9BE0[][4][8];  /* damage sets: by difficulty, eight to pick from */
extern u16 D_006FA7E0[][4][8];  /* the second set (adjust_actor_bac_progression_gauge_with_authority_modifier_and_cap_event_gates) */
extern WeaponDef D_006E5948[];
extern PickShape D_006EF080[];
extern f32 D_006E76E0[4];       /* the heights of the four ways to pick up */
extern Vec3 D_006DEC28;         /* the ground samples: ahead */
extern Vec3 D_006DEC38;         /* ahead to the left */
extern Vec3 D_006DEC48;         /* ahead to the right */
extern Vec3 D_006DEC58;         /* up */
extern StepSet gWalkStepSets[];   /* [0] on ordinary floors, [1] on kind 3 */
extern void (*D_006DEC90[])(DrawObjFull *o);
extern void (*D_006DDA80[])(DrawObjFull *o);    /* the reactions */
extern void (*gActionOneStepChecks[])(DrawObjFull *o);    /* action 1's steps */
extern WeaponInfo gWeapons[];
extern Npc gNpcPool[];
extern SetThing gEnemySets[];
extern f32 D_00239D84;          /* (two-handed in motion 0x80) its turn */
extern f32 D_00239D88;
extern f32 D_00239D8C;
extern f32 D_00239D90;          /* and place */
extern f32 D_00239D94;
extern f32 D_00239D98;
extern u8 D_0048C01D[];
extern u8 D_003AEF54[];         /* the camera cut this frame */
extern f32 gCameraTarget[3];       /* what it looks at */
extern u16 D_006DEC10[5][2];    /* (motion 0x16) the stick's sectors against the heading */
extern u16 D_006DEBF0[5][2];    /* (the others) */
extern s16 gRoomItemCount[][0x1E];  /* per item: (+0) ... */
extern void (*jtbl_006DEC90[])(DrawObjFull *o);    /* per action: its step */
extern void (*jtbl_006DECD0[])(DrawObjFull *o);    /* per action: after the step */
extern u8 D_0023BF14;           /* the action before the step */
extern u8 D_0023BF10;           /* its sub-step */
extern s16 D_0023AE70[];
extern s8 D_00389694[];
extern CharStep jtbl_006DECD0[];
extern CharStep jtbl_006DED10[];
extern WeaponTurn D_006E5944[];
extern s16 D_006E7210[][13];    /* (action 0x80) by condition */
extern s16 *D_006E72E0[];       /* by the action's kind: [condition * 5 + heavy] */
extern s16 *D_006E7690[];       /* (the same while 0xBA0 & 0x2000) */
extern s16 D_006E76C0[];        /* (0xBA0 & 0x80) by the action's kind */
extern s16 D_006E7280[][8];     /* 0x8000 | n: per character */
extern s16 D_006E7630[][8];
extern f32 D_00239DFC;
extern u16 D_006E7C10[][3];     /* the walk motions (by condition), per kind 0-2 */

extern f32 D_006E76F0[][4][6];  /* pick-up motions' frame to take the item (shared motions, condition,
                                   height) */

extern s16 D_006E77E0[];        /* the pick-up motions by height (0xC79) */
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
s32 func_00346C50(const f32 *a, const f32 *b);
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
void Char_UpdateHangingBones(DrawObjFull *o);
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
void relocate_single_actor_to_admitted_plain_node_candidate(DrawObjFull *o);     /* SINGLE.BIN */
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
void select_actor_numeric_locomotion_substate_from_target_delta_candidate(DrawObjFull *o);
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
s32 pickup_confirmation_ui_service(DrawObjFull *o, s32 a);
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
void configure_animation_from_actor_resource518_then_store_selected_motion_halfword(DrawObjFull *o, s16 frame, s32 a, f32 start, f32 blend);
void select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate(DrawObjFull *o, u16 a, u16 b, f32 c);
s8 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o, f32 speed, f32 w);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, s32 a, s32 b, f32 speed);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, s32 a, f32 w, f32 inv);
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *o, u16 layer, f32 speed);
void interpolate_position_smooth(f32 *pos, const f32 *from, const f32 *to, f32 t, f32 n);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);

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
#ifdef NON_MATCHING   /* register allocation; ang[1] through a pointer in the original */
void Char_UpdateHeadLook(DrawObjFull *o, u8 mode) {
    f32 m[4][4];
    s16 ang[3];
    Vec3 from;
    Vec3 tgt;
    Vec3 tmp;
    Vec3 d;
    Vec3 eye;
    Vec3 to;
    s16 dir;
    FlBone **bones;
    DrawObjFull *t;
    DrawObjFull *near;
    f32 dist;
    f32 a;
    s16 hx;
    s16 hy;
    u32 div;
    f32 rate = gOptions.halfRate ? 6 : 12;

    if (D_0023BB98 == 1 && D_0048BF88[0] == 0) {
        return;
    }
    bones = OBJ_BONES(o);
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
    hx = ANG(bones[0x15]->cur[1][0]);
    hy = ANG(bones[0x15]->cur[1][1]);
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
            ang[0] = 0.5f + 65536.0f * bones[0x15]->cur[1][0] / kTwoPi;
            ang[1] = 0.5f + 65536.0f * bones[0x15]->cur[1][1] / kTwoPi;
            ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / kTwoPi;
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
        t = o->lookAt;
        if (t != NULL) {
            eye = *(Vec3 *)OBJ_BONES(o)[0x14]->world[3];
            if (OBJ_BONES(t)[0] != NULL) {
                to = *(Vec3 *)OBJ_BONES(t)[t->lookBone]->world[3];
            } else {
                to = *(Vec3 *)t->pos;
            }
            d.x = to.x - eye.x;
            d.y = to.y - eye.y;
            d.z = to.z - eye.z;
            dir = func_00346C50(&eye.x, &to.x);
            dist = flvecCalcLength(&d.x);
            a = flAbs((s16)(dir - o->unk92));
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
        tgt.x += m[3][0];
        tgt.y += m[3][1];
        tgt.z += m[3][2];
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] -= ANG(bones[0x15]->cur[1][1]);
        ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / kTwoPi;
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
            ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / kTwoPi;
            apply_three_signed_angles_to_selected_model_node_matrix40(o, 0x15, ang);
            break;
        }
        tgt = *(Vec3 *)D_00477EE8;
        tgt.y += 170.0f;
        Char_GetBonePos(o, 0x15, &from.x);
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] -= o->unk92;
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
            from.x += m[3][0];
            from.y += m[3][1];
            from.z += m[3][2];
            flvecApplyMat33_2(&tgt.x, m[0]);
            tgt.x += m[3][0];
            tgt.y += m[3][1];
            tgt.z += m[3][2];
            Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
            ang[0] = -ang[0];
            ang[1] -= ANG(bones[0x15]->cur[1][1]);
            ang[2] = 0.5f + 65536.0f * bones[0x15]->cur[1][2] / kTwoPi;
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
        ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / kTwoPi;
        Char_TurnHead(o, ang);
        break;
    case 6:
        if (o->lookMode == 6 && o->lookTime != 0) {
            o->lookTime--;
            o->headAngle[0] += o->lookStep[0];
            o->headAngle[1] += o->lookStep[1];
            ang[0] = o->headAngle[0];
            ang[1] = o->headAngle[1];
            ang[2] = 0.5f + 65536.0f * bones[0x15]->bind[1][2] / kTwoPi;
            Char_TurnHead(o, ang);
            break;
        }
        tgt.y = 0.0f;
        tgt.x = 0.0f;
        tgt.z = 0.0f;
        tgt.y += 170.0f;
        Char_GetBonePos(o, 0x15, &from.x);
        Geom_PitchAndHeadingTo(ang, &from.x, &tgt.x);
        ang[0] = -ang[0];
        ang[1] -= o->unk92;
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
#endif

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
    u8 attackerKind;    /* 0x148 */
    u8 attackerSlot;    /* 0x149 */
    u8 attackerKind2;   /* 0x14A */
    u8 attackerSlot2;   /* 0x14B */
    u8 pad14C[CHR(0xB3C) - CHR(0x14C)];
    DrawObjFull *target; /* 0xB3C */
} ReportView;
typedef struct {
    u8 pad0[CHR(0x1096)];
    u8 hitBy;           /* 0x1096 */
    u8 hitTo;           /* 0x1097 */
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
/* Turns face n's eyes: each bone of each eye toward a point ahead of the head, pulled by its
   motion and drifting (0xE58), within its limits.
   Both games. */
#ifdef NON_MATCHING   /* stack layout and register allocation; logic follows the asm */
void Face_UpdateEyes(DrawObjFull *o, u8 n) {
    f32 m[16];
    f32 pm[16];
    f32 hm[16];
    EyeDef *defs[4];
    f32 wpos[3];
    f32 v[3];
    f32 y[3];
    f32 x[3];
    f32 out[3];
    f32 c[3];
    f32 d[3];
    f32 a[3];
    f32 tgt[3];
    f32 pos[3];
    f32 dir[3];
    s16 *l;
    s16 i;
    s16 cnt;
    s16 k;
    s16 j;
    s16 b;
    u16 first;
    s32 end;
    FlBone **bones;
    FlBone **bp;
    EyeDef **dp;
    f32 *e;
    s32 count;
    f32 rx;
    f32 ry;
    u8 *eyes;

    l = D_006DB6C0[n];
    cnt = 0;
    for (i = 0; i < 4; i++) {
        if (*l == -1) {
            break;
        }
        defs[i] = &D_006DB6E0[*l++];
        cnt++;
    }
    count = cnt;
    if (count == 0) {
        return;
    }
    bones = OBJ_BONES(o);
    flmatCopy(hm, bones[0x15]->world[0]);
    for (k = 0; k < count; k++) {
        if (defs[k]->ofs != -1) {
            flvecCopy(c, D_006DB740[defs[k]->ofs]);
            flvecApplyMat33_2(c, OBJ_BONES(o)[0xA]->world[0]);
        }
        dp = &defs[k];
        a[0] = 0.0f;
        a[1] = D_006DB780[(*dp)->aim];
        a[2] = 0.0f;
        v[0] = D_006DB790[(*dp)->pos][0];
        v[1] = D_006DB790[(*dp)->pos][1];
        v[2] = D_006DB790[(*dp)->pos][2];
        flvecApplyMat33_2(v, hm);
        func_003404F0(a, a, v);
        eyes = (u8 *)o + k * 0x48;
        first = D_006DB730[(*dp)->bones][0];
        end = D_006DB730[(*dp)->bones][1];
        for (j = 0, b = first; b < end; b++, j++) {
            bp = &bones[b];
            flmatGetTrans(pos, (*bp)->world[0]);
            flmatGetTrans(v, (*bp)->local[0]);
            if (j == 0) {
                flmatCopy(pm, hm);
            } else {
                flmatMul(m, (*bp)->parent->local[0], pm);
                flmatCopy(pm, m);
            }
            flvecApplyMat33_2(v, pm);
            func_003404F0(wpos, &pm[12], v);
            v[1] = -10.0f;
            v[2] = 0.0f;
            v[0] = 0.0f;
            flvecApplyMat33(dir, v, (*bp)->world[0]);
            PointToPoint(d, pos, wpos);
            Vec3_Scale(d, d, D_006DB7C0[(*dp)->pull]);
            func_003404F0(dir, dir, d);
            flvecOuterProduct(x, dir, a);
            flvecOuterProduct(y, x, dir);
            flvecNormalize(y);
            Vec3_Scale(y, y, flvecInnerProduct(y, a));
            e = (f32 *)(eyes + 0xE58 + j * 0x24);
            func_003404F0(e, e, y);
            func_003404F0(dir, dir, e);
            func_003404F0(tgt, wpos, dir);
            flmatInvert(m, pm);
            if ((*dp)->ofs == -1) {
                d[0] = -dir[0];
                d[1] = -dir[1];
                d[2] = -dir[2];
                flvecApplyMat33_2(d, m);
                flvecNormalize(d);
            } else {
                if (get_push_past_sphere(tgt, bones[0x15]->world[3], c, out, D_006DB850[(*dp)->reach][j])) {
                    func_003404F0(tgt, tgt, out);
                }
                PointToPoint(d, wpos, tgt);
                flvecApplyMat33_2(d, m);
                flvecNormalize(d);
            }
            if ((j == 0 || ((*dp)->flags & 1)) && (*dp)->lim != -1) {
                f32 *lim = D_006DB7D0[(*dp)->lim];

                if (d[0] < lim[0]) {
                    d[0] = lim[0];
                } else if (!(d[0] <= lim[1])) {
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
            Vec3_Scale(e, e, D_0023ABB0[(*dp)->decay]);
        }
    }
    flCalcTransSI(bones[first], hm);
}
#endif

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

/* Whether spheres (a, ra) and (b, rb) touch.
   Both games. */
// src: MH1-SYM 0x0028CE50
u8 hit_sphr_sphr(f32 *a, f32 *b, f32 ra, f32 rb) {
    f32 r = ra + rb;
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 dz = a[2] - b[2];

    if (dx * dx + dy * dy + dz * dz <= r * r) {
        return 1;
    }
    return 0;
}
/* Coll_SphereCapsule: collision, sphere capsule.
   Whether a sphere at p of radius r touches capsule c; if so out is where p is pushed out to
   (c's radius from its axis, or from the end it is past).
   Both games. */
#ifdef NON_MATCHING   /* 2 words under 3.0b52 -O4,s (the file's 3.0b38 -O3 is much further off): prologue order */
s32 Coll_SphereCapsule(f32 *p, CapsuleInfo *c, f32 *out, f32 r) {
    f32 dist;
    f32 n[3];
    f32 t[3];
    f32 u[3];
    f32 w[3];
    f32 q[3];
    f32 e[3];
    u8 hit;
    f32 rr;

    hit = hit_sphr_sphr(p, c->mid, r, c->bound);
    if (!hit) {
        return 0;
    }
    flvecCopy(n, c->dir);
    t[0] = c->p0[0] - p[0];
    t[1] = c->p0[1] - p[1];
    t[2] = c->p0[2] - p[2];
    flvecOuterProduct(u, n, t);
    flvecOuterProduct(w, n, u);
    flvecNormalize(w);
    dist = flvecInnerProduct(w, t);
    rr = r + c->r;
    if (!(flAbs(dist) <= rr)) {
        return 0;
    }
    u[0] = dist * w[0];
    u[1] = dist * w[1];
    u[2] = dist * w[2];
    q[0] = p[0] + u[0];
    q[1] = p[1] + u[1];
    q[2] = p[2] + u[2];
    t[0] = q[0] - c->p0[0];
    t[1] = q[1] - c->p0[1];
    t[2] = q[2] - c->p0[2];
    if (flvecInnerProduct(t, n) < 0.0f) {
        if (!(flvecCalcDistance(c->p0, p) <= rr)) {
            return 0;
        }
        t[0] = p[0] - c->p0[0];
        t[1] = p[1] - c->p0[1];
        t[2] = p[2] - c->p0[2];
        flvecNormalize(t);
        t[0] *= c->r;
        t[1] *= c->r;
        t[2] *= c->r;
        out[0] = c->p0[0] + t[0];
        out[1] = c->p0[1] + t[1];
        out[2] = c->p0[2] + t[2];
        return 1;
    }
    t[0] = q[0] - c->p1[0];
    t[1] = q[1] - c->p1[1];
    t[2] = q[2] - c->p1[2];
    n[0] = -n[0];
    n[1] = -n[1];
    n[2] = -n[2];
    if (flvecInnerProduct(t, n) < 0.0f) {
        if (!(flvecCalcDistance(c->p1, p) <= rr)) {
            return 0;
        }
        t[0] = p[0] - c->p1[0];
        t[1] = p[1] - c->p1[1];
        t[2] = p[2] - c->p1[2];
        flvecNormalize(t);
        t[0] *= c->r;
        t[1] *= c->r;
        t[2] *= c->r;
        out[0] = c->p1[0] + t[0];
        out[1] = c->p1[1] + t[1];
        out[2] = c->p1[2] + t[2];
        return 1;
    }
    if (flAbs(dist) < D_00239E88) {
        /* On the axis: any direction across it will do. */
        flvecCopy(e, q);
        e[0] += 5.0f;
        t[0] = e[0] - c->p1[0];
        t[1] = e[1] - c->p1[1];
        t[2] = e[2] - c->p1[2];
        flvecOuterProduct(u, t, n);
        if (flvecInnerProduct(u, u) < D_00239E88) {
            q[1] += 5.0f;
            t[0] = e[0] - c->p1[0];
            t[1] = e[1] - c->p1[1];
            t[2] = e[2] - c->p1[2];
            flvecOuterProduct(u, t, n);
        }
        flvecOuterProduct(t, u, n);
        flvecNormalize(t);
    } else {
        t[0] = p[0] - q[0];
        t[1] = p[1] - q[1];
        t[2] = p[2] - q[2];
        flvecNormalize(t);
    }
    t[0] *= c->r;
    t[1] *= c->r;
    t[2] *= c->r;
    out[0] = q[0] + t[0];
    out[1] = q[1] + t[1];
    out[2] = q[2] + t[2];
    return 1;
}
#endif
/* Cindy's hanging bones (kind 7 in her first costume): two pairs, each hung from two points on
   bones 0 and 2 toward the matching points on the other one, and kept out of the capsules
   between bones 0-1 and 2-3.
   File 1 only. */
#ifdef NON_MATCHING   /* register allocation (the original spills bone 2 to the stack) */
void Char_UpdateHangingBones(DrawObjFull *o) {
    f32 d[3];
    f32 v[3];
    FlBone *a[4];
    FlBone *b[4];
    f32 p[4][3];
    Capsule cap;
    CapsuleInfo m0;
    CapsuleInfo m1;
    s32 i;
    s8 *ids;
    s32 j;

    if (o->character == 7 && o->costume == 0 && o->npcModel == 0) {
        ids = D_0023ABE8;
        if (o->form == 1) {
            ids = D_0023ABF0;
        }
        for (i = 0; i < 4; i++) {
            a[i] = ((FlBone **)((Slot1468 *)o->model)->blockTable)[ids[i]];
            b[i] = ((FlBone **)((Slot1468 *)o->model)->blockTable)[ids[i + 4]];
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                flvecApplyMat33(p[j + i * 2], D_006DB8A0[j], a[i * 2]->world[0]);
                p[j + i * 2][0] += a[i * 2]->world[3][0];
                p[j + i * 2][1] += a[i * 2]->world[3][1];
                p[j + i * 2][2] += a[i * 2]->world[3][2];
            }
        }
        v[0] = 0.0f;
        cap.r = 10.5f;
        v[1] = -100.0f;
        v[2] = 0.0f;
        flvecCopy(cap.p0, a[0]->world[3]);
        flvecCopy(cap.p1, a[1]->world[3]);
        hit_cap_pk(&cap, &m0);
        flvecCopy(cap.p0, a[2]->world[3]);
        flvecCopy(cap.p1, a[3]->world[3]);
        hit_cap_pk(&cap, &m1);
        for (i = 0; i < 2; i++) {
            d[0] = p[i + 2][0] - p[i][0];
            d[1] = p[i + 2][1] - p[i][1];
            d[2] = p[i + 2][2] - p[i][2];
            flvecNormalize(d);
            v[0] = D_00239E98 * d[0];
            v[1] = D_00239E98 * d[1];
            v[2] = D_00239E98 * d[2];
            flmatCopy(b[i]->world[0], a[0]->world[0]);
            b[i]->world[3][0] = v[0] + p[i][0];
            b[i]->world[3][1] = v[1] + p[i][1];
            b[i]->world[3][2] = v[2] + p[i][2];
            if (Coll_SphereCapsule(b[i]->world[3], &m0, v, 1.0f)) {
                b[i]->world[3][0] = v[0];
                b[i]->world[3][1] = v[1];
                b[i]->world[3][2] = v[2];
            }
            v[0] = D_00239E9C * d[0];
            v[1] = D_00239E9C * d[1];
            v[2] = D_00239E9C * d[2];
            flmatCopy(b[i + 2]->world[0], a[2]->world[0]);
            b[i + 2]->world[3][0] = v[0] + p[i + 2][0];
            b[i + 2]->world[3][1] = v[1] + p[i + 2][1];
            b[i + 2]->world[3][2] = v[2] + p[i + 2][2];
            if (Coll_SphereCapsule(b[i + 2]->world[3], &m1, v, 1.0f)) {
                b[i + 2]->world[3][0] = v[0];
                b[i + 2]->world[3][1] = v[1];
                b[i + 2]->world[3][2] = v[2];
            }
        }
    }
}
#endif
/* Sets up the character's face for its expression table (as Char_LinkFace, with the other
   links; online players by 0xFAC, the zombie forms by 0x54D). */
#ifdef NON_MATCHING   /* 52 words: how the face form is carried into its switch, and the branches that follows */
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
    if (o->npcModel != 0) {
        return 1;
    }
    return (o->form == 1) ? 3 : 0;
}

/* Both games. */
void Char_UpdateFace(DrawObjFull *o) {
    u8 n;

    if (o->active != 0 && o->visible != 0 && !(o->moveFlags & 0x40)) {
        switch (Char_FaceType(o)) {
        case 0:
            switch (Char_FaceForm(o)) {
            case 0:
                Char_UpdateHangingBones(o);
                n = D_0023ABA0[o->character];
                switch (n) {
                case 0xFF:
                    return;
                }
                if (o->costume == 0) {
                    break;
                }
                return;
            case 1:
                n = D_006DB500[o->character];
                switch (n) {
                case 0xFF:
                    return;
                }
                break;
            case 3:
                Char_UpdateHangingBones(o);
                n = D_0023ABA8[o->character];
                switch (n) {
                case 0xFF:
                    return;
                }
                break;
            case 4:
                n = D_006DB5E0[o->character];
                switch (n) {
                case 0xFF:
                    return;
                }
                break;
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
        Face_UpdateEyes(o, n);
        Face_LinkBones((u8 *)o->model + 0x820, D_006DB890[n], n);
    }
}
#endif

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
#ifdef NON_MATCHING   /* 2 words: the length reads d[1] and d[2] through the saved element addresses */
/* Both games. */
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
    if (!(Math_SafeSqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) <= 500.0f)) {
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
#endif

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

/* NOT USED BY FILE 2: its own is not finished yet. */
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
                if (--o->poisonTick == 0 && admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(
                        o)) {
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
#ifdef VERSION_F2
    u32 nv;
#endif

#ifdef VERSION_F2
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
#ifdef VERSION_F2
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
    s32 front = (u16)((s16)func_00346C50(o->pos, (f32 *)(FIELD((u8 *)o->model, u8 *, 0x874) + 0x30)) -
                      o->unk92 + 0x4000) < 0x8000;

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
    s32 front = (u16)((s16)func_00346C50(o->pos, (f32 *)(FIELD((u8 *)o->model, u8 *, 0x874) + 0x30)) -
                      o->unk92 + 0x4000) < 0x8000;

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

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Mark (character 1) guarding, in motion kind 0x41 or motion 0x1049, blocks a hit from in front unless it is of
   strength 2: the hit comes along the line from the hitter to Mark (along the hitter's heading turned by unk14C when
   either is set, or along hitDir with no hitter), and when that line meets Mark's forward vector head on, the hit is
   marked as blocked (hitFlags 1) and its damage dropped.
   File 1 only. */
void Char_GuardBlockFrontHit(DrawObjFull *o) {
    Vec3 dir = gGuardAheadDir;
    DrawObjFull *hitter;

    if (o->type == 0 && o->character == 1 && (o->motionKind == 0x41 || o->motion == 0x1049) &&
        o->hitStrength != 2) {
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
#ifdef NON_MATCHING   /* first draft: stack layout and the type branch */
s32 Char_TiltToGround(DrawObjFull *o) {
    f32 m2[16];
    f32 m[16];
    Vec3 up;
    Vec3 n;
    Vec3 a = D_006DEC28;
    Vec3 b = D_006DEC38;
    Vec3 c = D_006DEC48;
    Vec3 pc;
    Vec3 pb;
    Vec3 pa;
    u8 kind;

    if (o->type == 1 || o->type == 0) {
        if ((o->status & 8) && !(o->unk548 & 1)) {
            o->unk548 |= 1;
            o->tiltStep = D_00239CD0;
        }
        if (!(o->unk548 & 1)) {
            return 1;
        }
    } else if (!(o->unk548 & 1)) {
        return 1;
    }
    o->tilt += o->tiltStep;
    if (o->tiltStep > 0.0f) {
        if (o->tilt > 1.0f) {
            o->tilt = 1.0f;
        }
    } else if (o->tilt < 0.0f) {
        o->tilt = 0.0f;
    }
    flvecRotY(&a.x, kTwoPi * (u16)o->unk92 / 65536.0f);
    flvecRotY(&b.x, kTwoPi * (u16)(o->unk92 - 0x71C) / 65536.0f);
    flvecRotY(&c.x, kTwoPi * (u16)(o->unk92 + 0x71C) / 65536.0f);
    pa.x = a.x + o->pos[0];
    pa.y = a.y + o->pos[1];
    pa.z = a.z + o->pos[2];
    pb.x = b.x + o->pos[0];
    pb.y = b.y + o->pos[1];
    pb.z = b.z + o->pos[2];
    pc.x = c.x + o->pos[0];
    pc.y = c.y + o->pos[1];
    pc.z = c.z + o->pos[2];
    pa.y = Coll_GetFloorHeight(&pa.x, &kind, 0xFF);
    pb.y = Coll_GetFloorHeight(&pb.x, &kind, 0xFF);
    pc.y = Coll_GetFloorHeight(&pc.x, &kind, 0xFF);
    b.x = pb.x - pa.x;
    b.y = pb.y - pa.y;
    b.z = pb.z - pa.z;
    c.x = pc.x - pa.x;
    c.y = pc.y - pa.y;
    c.z = pc.z - pa.z;
    flvecOuterProduct(&n.x, &b.x, &c.x);
    if (flAbs(pa.y - pc.y) <= 80.0f && flAbs(pa.y - pb.y) <= 80.0f) {
        up = D_006DEC58;
        if (flvecInnerProduct((f32 *)((u8 *)o + 0x178), &up.x) <= func_00340100(0x100)) {
            Mat_MakeBasisYAxisYZ(m, &n.x, (f32 *)&o->unkA8);
            flmatCopy(m2, (f32 *)((u8 *)o + 0x50));
            m[14] = 0.0f;
            m[13] = 0.0f;
            m[12] = 0.0f;
            m2[14] = 0.0f;
            m2[13] = 0.0f;
            m2[12] = 0.0f;
            flmatBlend((f32 *)((u8 *)o + 0x50), m2, m, 1.0f - o->tilt, o->tilt);
            return 0;
        }
    }
    o->unk548 &= ~1;
    o->tilt = 0.0f;
    return 0;
}
#endif

/* Walking from one kind of floor onto the other: a character in action 1 (and without 0x54A
   bit 1) whose step is in the other floor's table takes the same step from this one's (set 1 on
   kind 3). Stepping onto kind 3 with no such step starts step 0's; when hit (0xBA0 0x88) it goes
   back to where it was instead.
   File 1 only. */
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
                for (i = 0; i < 16; i++) {
                    if (gWalkStepSets[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == 16) {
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
                if (o->status & 0x88) {
                    *(Vec3 *)o->pos = *(Vec3 *)o->prevPos;
                    *(Rot4 *)&o->unk90 = *(Rot4 *)o->prevRot;
                    break;
                }
                for (i = 0; i < 16; i++) {
                    if (o->act[1] == gWalkStepSets[0].s[i]) {
                        break;
                    }
                }
                if (i == 16) {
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
                for (i = 0; i < 16; i++) {
                    if (gWalkStepSets[1].s[i] == o->act[1]) {
                        break;
                    }
                }
                if (i == 16) {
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
                for (i = 0; i < 16; i++) {
                    if (o->act[1] == gWalkStepSets[0].s[i]) {
                        break;
                    }
                }
                if (i == 16) {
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
    o->probeHitSomething = Grid_ShortenSegment(
            o->pos, p, o->probeHit, o->probeNormal, mask, b, &kind);
    if (o->probeHitSomething) {
#ifdef VERSION_F2
        return kind;
#else
        return (u16)kind;
#endif
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Character n of type 0 (a player), 1 (an NPC) or 2 (the thing of enemy set slot n).
   File 1 only. */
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
#ifdef NON_MATCHING /* same code; ours merges the two copies of the put-at-the-end tail and fills the case delay slots */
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
            Char_SetUpPush(o);
            vy = &o->pushStep[1];
            vz = &o->pushStep[2];
            o->pos[0] += o->pushStep[0];
            o->pos[1] += *vy;
            o->pos[2] += *vz;
            o->unk92 += o->pushTurn;
            select_actor_numeric_locomotion_substate_from_target_delta_candidate(o);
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
}
#endif
/* Puts the item in o's hand on bone bone (15: the left hand, mirrored): its matrix from the
   bone's, turned and moved as the weapon table says for the character.
   File 1 only. */
#ifdef NON_MATCHING /* close: the item slot's address operand order; the three angles' evaluation order */
void Char_PlaceHandItem(DrawObjFull *o, u8 item, s32 bone) {
    f32 m[16];
    f32 p[3];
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
    b = (u8 **)((u8 *)o->model + bone * 4 + 0x820);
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
    py = &p[1];
    pz = &p[2];
    r = e->rot[(u8)o->motionGroup];
    *(Vec3 *)p = *(Vec3 *)e->ofs[(u8)o->motionGroup];
    p[0] *= o->scale[0];
    *py *= o->scale[1];
    *pz *= o->scale[2];
    if (bone == 15) {
        p[0] *= -1.0f;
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
    flmatSetXYZ33(m, D_00239D30 * (s32)r[0] / 65536.0f, D_00239D30 * (s32)r[1] / 65536.0f,
                  D_00239D30 * (s32)r[2] / 65536.0f);
    m[12] = p[0];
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

#define WALK_NPC(o) ((o)->prevCondition)

#define WALK_NEAR func_006328D0

Thing *func_006328D0(DrawObjFull *o, s32 mode, s16 fov, u8 nth, f32 range);
#else
#define WALK_ST_STICK 0x2000

#define WALK_ST_FREE 0x80

#define WALK_NPC(o) ((o)->isNpc)

#define WALK_NEAR Char_FindThingInView
#endif

/* NOT USED BY FILE 2: its own is in game/player/player_38_f2.c.
   File 1 only. */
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
#ifdef VERSION_F2
    if (o->unkBD0 || D_0048C01D[0]) {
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

/* A player's frame: the position and angles before the move kept, controls and the action's
   step (for those we run), then the after-step, breathing and 0xBA0 & 0x80's set_head_node_height_by_mode.
   File 1 only. */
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
        func_005C41A0(o);
        Char_UpdateBleedPoison(o);
        Char_CheckDeath(o);
        Char_TakePendingHit(o);
        Player_UpdateVirus(o);
        Char_TickAuxiliary(o);
        Player_UpdateDyingInfection(o);
        if (o->type == 0) {
            Char_StartReaction(o);
            Player_SetStickButtons(o);
            Char_HandleJointRequest(o);
            if (is_locally_controlled_actor(o) == 1) {
                if (D_0048BF7E[0] == 0) {
                    jtbl_006DEC90[o->act[0]](o);
                } else {
                    Char_CheckZonesAndIdle(o);
                }
            } else {
                jtbl_006DEC90[o->act[0]](o);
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
            periodically_serialize_selected_actor_substate_set_candidate(o);
        }
    }
    o->status &= ~0x800000;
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
    if (o->status & 0x80) {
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

    if (gGame.unk28 != 0) {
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
        memset(&o->unk_B1C_2, 0, 0x18);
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
#ifdef NON_MATCHING /* close: delay slots in the action switch and the tail's returns */
s16 Char_GetTurnSpeed(DrawObjFull *o) {
    s16 sp;
    u8 cond;
    s16 t;
    f32 f;
    s16 d;
    s16 r;
    u8 w;

    cond = o->condition;
    if (o->pushTime != 0) {
        return 0;
    }
    if (o->status & 0x18) {
        cond = 3;
    }
    if (o->status & 0x20) {
        cond = 0;
    }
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
    case 4:
        f = 1.0f;
        t = 4;
        break;
    case 7:
    case 0x2D:
    case 0x2F:
    case 0x2E:
        f = 1.0f;
        t = 5;
        break;
    case 0x80:
        f = o->motionSpeed;
        t = 0;
        break;
    case 0x21:
        f = o->motionSpeed;
        t = 6;
        break;
    case 0x22:
        f = 1.0f;
        t = 7;
        break;
    case 0x23:
        f = 1.0f;
        t = 8;
        break;
    case 0x24:
        f = 1.0f;
        t = 9;
        break;
    default:
        t = 0;
        f = 1.0f;
        break;
    }
    switch (o->motionKind) {
    default:
        w = D_006E5944[(u16)o->weaponKind].heavy;
        if (o->status & 0x2000) {
            sp = D_006E7690[t][cond * 10 + w];
        } else {
            sp = D_006E72E0[t][cond * 10 + w];
        }
        if (o->status & 0x80) {
            sp = D_006E76C0[t];
        }
        break;
    case 0x80:
        sp = D_006E7210[cond][D_006E5944[(u16)o->weaponKind].unk1];
        break;
    }
    if (sp & 0x8000) {
        if (o->status & 0x2000) {
            sp = D_006E7630[sp & 0x7FFF][o->character];
        } else {
            sp = D_006E7280[sp & 0x7FFF][o->character];
        }
    }
    sp *= (s16)(gOptions.halfRate ? 2 : 1);
    if (!(f <= 0.0f)) {
        sp = sp * f;
    }
    if (!(o->status & 0x2000)) {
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
        if (flAbs(o->stickHeading - 0x8000 - o->unk92) <= sp) {
            sp = flAbs(o->stickHeading - 0x8000 - o->unk92);
        }
        return sp;
    }
    d = o->stickHeading - o->unk92;
    if (d == -0x8000) {
        d = 0x7FFF;
    }
    r = flAbs(d);
    if (r < sp) {
        sp = r;
    } else if (r > 0x6000) {
        sp *= 4;
    } else if (r > 0x4000) {
        sp *= 2;
    }
    return sp;
}
#endif

/* Kind 1/2 of action 1: turning on the spot (act[1] 1 one way, else the other).
   Both games; File 2 tests other status bits. */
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

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Action 1, steps 3-5: walking (turning left 4, right 5), its motion 0x2003 at the walking speed.
   File 1 only. */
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
            case 4:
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
        o->motionSpeed = 1.0f;
        if (o->status & 0x80) {
            o->motionSpeed *= D_00239DFC;
        }
        o->motionSpeed *= o->walkScale;
    case 2:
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

/* File 1 only. */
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
        o->motionSpeed = 1.0f;
        if (o->status & 0x80) {
            o->motionSpeed *= D_00239DFC;
        }
        o->motionSpeed *= o->walkScale;
        activate_actor_animation_track_banks(o);
    case 2:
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
#ifdef NON_MATCHING /* a first draft (508 vs 526): the finishing block is shared in the original, registers differ */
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
                PICKUP_DONE(o);
                return;
            }
            o->act[2] = 6;
            serialize_actor_state_message_candidate(o, 1);
        }
    }
    if (Char_TakeMotionChange(o) != 0) {
        PICKUP_DONE(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 9;
        o->unkD10[0] = 1;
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
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E76F0[o->motionGroup][cond][o->act[3]],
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
        if (own != 0 && own != o->kind + 1) {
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
                q = Npc_FindByModel(own - 1);
                if (q == NULL || q->motionKind != 0x15) {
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
            if ((s8)execute_single_inventory_admission_result_candidate(o, o->wantItem, o->itemPlace,
                    o->itemFound) == 0) {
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
        if (o->timer1 == 0) {
            o->ctrl.pressed = 0x10;
            o->ctrl.prev[0] = 0;
        }
        own = (u8)gRoomItems[o->pickUpItem].owner;
        if (own != 0 && gPlayers[own - 1].motionKind != 0x15) {
            o->ctrl.pressed = 0x10;
            o->ctrl.prev[0] = 0;
        }
        if (pickup_confirmation_ui_service(o, 0) != 0) {
            o->act[2]++;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 6:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[o->act[3]], D_006E76F0[o->motionGroup][cond][o->act[3]], 10.0f);
        o->unk31[1] = 0;
        if ((s8)tick_actor_animation_tracks_candidate(o, o->motionSpeed) <= 0) {
            break;
        }
        /* fall through */
    case 7:
        PICKUP_DONE(o);
        break;
    }
}
#endif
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
/* Going through a door (collision_proxy_classify_kind_zero_room_mask_contact_and_publish_target_candidate set it up): (0) stands where it should,
   (1-3) Char_StepToDoorSpot until (4) the door motion (D_006E78F0 by unkAB9), (5) its root moves
   start, (6) until the door opens (Actor_StartDoorModelProgram) and the motion's done (then it's moved by the
   root moves, Char_StartColorFade), (7) the room change (online the partner waits, execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate),
   then standing.
   Both games. */
#ifdef NON_MATCHING /* first draft; File 1: 191 instructions differ (original: 376), File 2: 192 instructions differ (original: 376) */
void Char_StepDoor(DrawObjFull *o) {
    f32 m[16];
    f32 v[4];

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
        return;
    default:
        if (Char_StepToDoorSpot(o, 1) != 0) {
            o->act[2] = 4;
            o->motionKind = 10;
        }
        break;
    case 4:
        o->act[2]++;
        o->motionKind = 10;
        o->pos[0] = o->moveStart[0];
        o->pos[1] = o->moveStart[1];
        o->pos[2] = o->moveStart[2];
        o->unk92 = o->moveHeading;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        if (o->motion == 0x201C || o->motion == 0x201B) {
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, -10.0f);
        } else {
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, 2.0f);
        }
        if (o->atDoor != 0 && o->type == 0) {
            announce_own_player_left_room(o->kind);
        }
        o->status |= 0x10000;
        break;
    case 5:
        o->act[2]++;
        o->moveSum[0] = 0;
        o->moveSum[1] = 0;
        o->moveSum[2] = 0;
        DOOR_ROOT(o);
        break;
    case 6:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, D_006E78F0[o->doorAction].frame[o->motionGroup],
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
            o->pos[0] += v[0];
            o->pos[1] += v[1];
            o->pos[2] += v[2];
            o->act[2]++;
            Char_StartColorFade(o, 0xFF, gOptions.halfRate != 0 ? 15 : 30);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            break;
        }
        DOOR_ROOT(o);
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
#endif
#ifdef NON_MATCHING /* first draft; File 1: 423 instructions differ (original: 583), File 2: 449 instructions differ (original: 510) */

/* Getting o to the spot (unkC34) and heading (unkC4C) before a door's motion (how: 0 walking,
   1 ..., 2 / 3 other motions): turning on the spot if it's near (0xF2: in unk12 frames), else
   turning towards it (0xF0) and walking there (0xF1); 1 once it's there (0xF3).
   Both games. */
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how) {
    f32 d[3];
    f32 a[3];
    f32 b[3];
    CmMotRef ref;
    CmMotInfo info;
    f32 sp;
    f32 t;
    f32 n;
    s16 h;
    s32 sgn;
    s8 r;

    if (gOptions.halfRate != 0) {
        sp = 2.0f;
    } else {
        sp = 1.0f;
    }
    o->moveFlags |= 0x4000;
    o->moveFlags &= ~2;
    if (how == 1 || (o->status & 0x80)) {
        return Char_SlideToDoorSpot(o);
    }
    switch (o->act[2]) {
    case 0:
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->stickHeading = o->moveHeading;
        o->timer3 = 0;
        a[0] = o->moveStart[0] - o->pos[0];
        a[2] = o->moveStart[2] - o->pos[2];
        if (!(Math_SafeSqrt(a[0] * a[0] + a[2] * a[2]) < 20.0f) && how != 2 && how != 3) {
            o->act[2] = 0xF0;
            Char_StartMotion(o, 0x2001, 0.0f, -20.0f);
            break;
        }
        FIELD(o, s16, CHR(0xC4E)) = Char_GetTurnSpeed(o);
        if (FIELD(o, s16, CHR(0xC4E)) == 0) {
            o->timer3 = 0.0f;
        } else {
            o->timer3 = flAbs((s16)(o->moveHeading - o->unk92) / FIELD(o, s16, CHR(0xC4E)));
        }
        sgn = 1;
        if ((s16)(o->moveHeading - o->unk92) < 0) {
            sgn = -1;
        }
        switch (how) {
        case 0:
        case 1:
            Char_StartMotion(o, 0x2003, 0.0f, 10.0f);
            break;
        case 2:
            Char_StartMotion(o, 0x2021, 0.0f, 10.0f);
            break;
        case 3:
            Char_StartMotion(o, 0x1011, 0.0f, 20.0f);
            break;
        }
        if (sgn == -1) {
            FIELD(o, s16, CHR(0xC4E)) = -FIELD(o, s16, CHR(0xC4E));
        }
        activate_actor_animation_track_banks(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveSum[0] = o->moveStart[0] - o->pos[0];
        o->moveSum[1] = o->moveStart[1] - o->pos[1];
        o->moveSum[2] = o->moveStart[2] - o->pos[2];
        if (o->timer3 < 7) {
            FIELD(o, s16, CHR(0xC4E)) = FIELD(o, s16, CHR(0xC4E)) * ((1.0f + o->timer3) / 6.0f);
            o->timer3 = 6;
        }
        o->moveSum[0] /= o->timer3;
        o->moveSum[1] /= o->timer3;
        o->moveSum[2] /= o->timer3;
        o->act[2] = 0xF2;
        break;
    case 0xF0:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->motionTracks[0].event & 0x10) {
            break;
        }
        o->act[2]++;
        b[0] = func_003400C0(o->moveHeading);
        b[2] = func_00340100(o->moveHeading);
        b[1] = 0;
        d[0] = o->moveStart[0] - o->pos[0];
        d[1] = o->moveStart[1] - o->pos[1];
        d[2] = o->moveStart[2] - o->pos[2];
        d[1] = 0;
        flvecNormalize(d);
        h = flConvertRtoS(flArcTan2(d[0], d[2]));
        t = flAbs(flvecInnerProduct(d, b));
        select_primary_motion_and_secondary_motion_id_then_blend_both_channels_candidate(o,
                (s16)(o->moveHeading - h) > 0 ? 0x201B : 0x201C, (s16)(o->moveHeading - h) > 0 ? 0x201B : 0x201C, t);
        switch (how) {
        case 0:
            break;
        case 1:
            ref = *Char_GetMotionRef(o, D_006E78F0[o->doorAction].motion);
            Char_UnpackMotionRef(o, &info, &ref);
            configure_animation_from_actor_resource518_then_store_selected_motion_halfword(o, info.frame1, 1, 0.0f, -1.0f * o->motionTracks[0].endFrame);
            FIELD(o, s32, 0x388) = 0;
            break;
        }
        o->timer3 = (o->motionTracks[0].endFrame - 12.0f) / sp;
        FIELD(o, s16, CHR(0xC4E)) = (s16)(o->moveHeading - o->unk92) / o->timer3;
        o->moveSum[0] = o->pos[0];
        o->moveSum[1] = o->pos[1];
        o->moveSum[2] = o->pos[2];
        break;
    case 0xF1:
        if (o->timer3 != 0) {
            o->timer3--;
            o->unk92 += FIELD(o, s16, CHR(0xC4E));
            a[0] = o->moveStart[0] - o->moveSum[0];
            a[1] = o->moveStart[1] - o->moveSum[1];
            a[2] = o->moveStart[2] - o->moveSum[2];
            n = (o->motionTracks[0].endFrame - 12.0f) / sp;
            t = plFCVFcurveInterpolateHermite((n - o->timer3) / n, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
            t *= flvecCalcLength(a);
            flvecNormalize(a);
            a[0] *= t;
            a[1] *= t;
            a[2] *= t;
            o->pos[0] = o->moveSum[0] + a[0];
            o->pos[1] = o->moveSum[1] + a[1];
            o->pos[2] = o->moveSum[2] + a[2];
        }
        r = 0;
        switch (how) {
        case 0:
            r = advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(o,
                    o->motionSpeed, o->motionTracks[0].weight);
            break;
        case 1:
            dispatch_actor_category_cleanup_candidate(o, o->motionSpeed);
            advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, 1, o->motionSpeed);
            r = advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, 0, o->motionSpeed);
            blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, o->motionTracks[0].weight, 1.0f - o->motionTracks[0].weight);
            advance_actor_animation_track_and_extract_motion_candidate(o, 1, o->motionSpeed);
            break;
        }
        if (r > 0) {
            o->act[2] = 0xF3;
        }
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        break;
    case 0xF2:
        if (o->timer3-- != 0) {
            tick_actor_animation_tracks_candidate(o, 1.0f);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            o->unk92 += FIELD(o, s16, CHR(0xC4E));
            o->pos[0] += o->moveSum[0];
            o->pos[1] += o->moveSum[1];
            o->pos[2] += o->moveSum[2];
            break;
        }
        /* fall through */
    case 0xF3:
        o->pos[0] = o->moveStart[0];
        o->pos[1] = o->moveStart[1];
        o->pos[2] = o->moveStart[2];
        o->unk92 = o->moveHeading;
        return 1;
    }
    return 0;
}
#endif
#ifdef NON_MATCHING /* first draft; 184 instructions differ (original: 319) */

/* (Char_StepToDoorSpot's how 1, or when 0xBA0 & 0x80) Getting to a door's spot by sliding there: near
   enough (40) in 8 / 16 frames with the door's motion (0xF0), else walking the start motion's
   frames (0xF1); 1 once there.
   File 1 only. */
s32 Char_SlideToDoorSpot(DrawObjFull *o) {
    f32 d[3];
    CmMotRef ref;
    CmMotInfo info;
    f32 n;
    s16 m;
    u32 w;

    switch (o->act[2]) {
    case 0:
        o->moveSum[0] = o->pos[0];
        o->moveSum[1] = o->pos[1];
        o->moveSum[2] = o->pos[2];
        FIELD(o, s16, CHR(0xC4E)) = o->unk92;
        if (o->status & 0x80) {
            Char_StartMotion(o, 0x2003, 0.0f, -16.0f);
            o->timer3 = gOptions.halfRate != 0 ? 8 : 16;
            o->act[2] = 0xF0;
            break;
        }
        switch (o->doorAction) {
        default:
            m = 0x201B;
            if ((u16)((s16)func_00346C50(o->pos, o->moveStart) - o->moveHeading) < 0x8000) {
                m = 0x201C;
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
            if (!((u16)((s16)func_00346C50(o->pos, o->moveStart) - o->moveHeading) < 0x8001)) {
                m = 0x201B;
            }
            break;
        }
        d[0] = o->moveStart[0] - o->pos[0];
        d[1] = o->moveStart[1] - o->pos[1];
        d[2] = o->moveStart[2] - o->pos[2];
        if (flAbs(flvecCalcLength(d)) <= 40.0f) {
            Char_StartMotion(o, D_006E78F0[o->doorAction].motion, 0.0f, -16.0f);
            o->timer3 = gOptions.halfRate != 0 ? 8 : 16;
            o->act[2] = 0xF0;
            break;
        }
        Char_StartMotion(o, m, 0.0f, 2.0f);
        w = *(u32 *)&D_006E78F0[o->doorAction];
        if (w & 0xF000) {
            ref = *Char_GetMotionRef(o, w & 0xFFFF);
            Char_UnpackMotionRef(o, &info, &ref);
            configure_animation_from_actor_resource518_then_store_selected_motion_halfword(o, info.frame1, 1, 0.0f, -1.0f * o->motionTracks[0].endFrame);
            FIELD(o, s32, 0x388) = 0;
        } else if (w & 0xFFF) {
            configure_animation_from_actor_resource518_then_store_selected_motion_halfword(o, w & 0xFFF, 1, 0.0f, -1.0f * o->motionTracks[0].endFrame);
            FIELD(o, s32, 0x388) = 0;
        }
        if (gOptions.halfRate != 0) {
            o->timer3 = o->motionTracks[0].endFrame / 2.0f;
        } else {
            o->timer3 = o->motionTracks[0].endFrame;
        }
        o->act[2] = 0xF1;
        break;
    case 0xF0:
    case 0xF1:
        if (o->timer3 != 0) {
            if (o->act[2] == 0xF1) {
                if (gOptions.halfRate != 0) {
                    n = o->motionTracks[0].endFrame / 2.0f;
                } else {
                    n = o->motionTracks[0].endFrame;
                }
            } else {
                n = gOptions.halfRate != 0 ? 8 : 16;
            }
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, n - o->timer3, n);
            Angle_Ease(&o->unk92, &FIELD(o, s16, CHR(0xC4E)), &o->moveHeading, n - o->timer3, n);
            if (o->timer3 == 0) {
                o->pos[0] = o->moveStart[0];
                o->pos[1] = o->moveStart[1];
                o->pos[2] = o->moveStart[2];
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
#endif
