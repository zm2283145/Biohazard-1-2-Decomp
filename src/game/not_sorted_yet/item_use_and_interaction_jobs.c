/* BOTH GAMES | game > not sorted yet > item_use_and_interaction_jobs.c */
/* Using an item, the interaction and pose jobs, enemy sync messages and a few effects. A catch-all file whose subjects
 * are not split yet.
 *
 * How a character uses an item (action 2). act[1] is the step; Char_RunItemActionStep calls one function per step:
 *   step 0 Char_ItemStepReady; steps 2 and 14 and 17 Char_ItemStepRepeatUseBroad / Char_ItemStepRepeatUseNarrow;
 *   step 7 Char_ItemStepLeaveOnControl;
 *   steps 8 and 12 Char_ItemStep8ZoneCheck / Char_ItemStep12ZoneCheck; the rest are in other files.
 *   enter_character_specific_secondary_action_fourteen_to_twentyseven starts each character's own special action;
 *   select_actor_resource_action_exit_by_locality_and_flag2_candidate ends the use;
 *   test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate says when it may not start.
 *
 * Jobs (a character's interaction with a room part, one job step table each): the interaction job runs one
 * step function a frame, is started by InteractionJob_Start and ended by one that also has a version for a single player
 * (InteractionJob_FinishForPlayer), waiting on its claim in InteractionJob_WaitForClaim and resumed or cancelled by
 * InteractionJob_ResumeOrCancel. The pose job is finish_pose_request_clear_two_session_flags_and_recycle_candidate,
 * PoseJob_FinishForPlayer and PoseJob_ResumeOrCancel. Other jobs: Job_SpawnPoseShot, Job_SpawnListedEffects,
 * Job_SpawnEffectsOnPlayer, Job_SetPlayerFlagAfterRandomDelay, Job_ForceRoomCameraUntilReleased, CameraJob_Finish,
 * Job_SetStepOfOwnJob.
 *
 * Enemy sets told to the other players (online): EnemySet_MoveAndTell, write_record_position_flag,
 * EnemySet_SetPoseResetAndTell, write_record_pose, write_record_position_flags, EnemySet_MoveToRoomAndTell. Effects:
 * tick_surface_mark, JointEffect_FadeOutWhenOwnerGone, Effect_SpawnFloorBurst and others. Pools: Shot_Free,
 * func_005A9890. The four-digit code lock's editing is CodeInput_EditDigits. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "vu0.h"
#include "game.h"
#include "zonerec.h"
#include "job.h"
#include "relation.h"
#include "talkcond.h"
#include "savedtarget.h"
#include "options.h"
#include "enemy.h"
#include "map_state.h"

/* Labels the code reads by their absolute addresses (File 1, File 2). */
extern u8 D_003065AC[];
extern u8 D_003137BC[];

/* What an effect's unk1F4 points at. */
typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} RenderWorkView;

/* What a sliding actor moves with (its 0xC40). */
typedef struct ActorSlideRoot {
    u8 pad0[0x4C];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    Vec3 unk58;
} ActorSlideRoot;

/* The members of a sliding actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x115];
    u8 unk115;
    u8 pad116[VER(0xC40, 0xC40) - VER(0x116, 0x116)];
    ActorSlideRoot *unkC40;
} SlideView;

typedef struct {
    u8 pad0[2];
    u8 unk2;
} ProxyInfo;

typedef struct {
    s32 box[10];
    u8 pad28[0x34 - 0x28];
    ProxyInfo *info;
    u8 pad38[0x3C - 0x38];
    u8 unk3C;
    u8 pad3D[0x44 - 0x3D];
    s32 unk44;
} CollisionProxy;

/* The members of the phase counters' task and of the actor it belongs to that object.h does not name yet. */
typedef struct PhaseView {
    u8 pad0[0x28];
    struct PhaseView *unk28;
    u8 pad2C[VER(0xD24, 0xD24) - VER(0x2C, 0x2C)];
    f32 unkD24;
    f32 unkD28;
} PhaseView;
extern u32 D_0048ADDC[];
extern Vec3 D_006D5F38;

void flSetRenderState(s32 cmd, u32 arg);
Obj250L *Effect_SpawnStandard();
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void Eff_SpawnJitterBurst7B(void *a, f32 *pos, s32 count, s32 mode);
void Effect_SetTint(Obj250L *p, f32 r, f32 g, f32 b);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);
void request_bank2_sound_remapped(f32 *pos, s32 a);
s32 Effect_Free(Obj250L *p);

typedef struct {
    s16 v[8];
} Delays16;
extern u16 D_003065B2[];
extern u8 D_0048BF50[];
extern f32 D_00239DAC;
extern void (*jtbl_006D4EC0[])(Obj250L *e);
extern void (*jtbl_006D53B8[])(Obj250L *e);
extern void (*jtbl_006D5DB0[])(Job *j);
extern u16 gOptionsRoom[];
extern u8 D_0048C019[];
extern DrawObjFull gPlayers[];
extern u8 D_0048C027[];
extern u32 D_0023BE14;
extern u8 D_00341EB0[];
extern u8 gGamePlayerNo[];
extern Delays16 D_006D66E0;
extern u32 D_006D67A0[];
extern u16 D_0048AFB2[][6];
extern u8 D_004747C2[];
s32 Zone_Contains(void *z, f32 *p);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
s32 is_session_offline(void);
void func_005719B0(Job *r, DrawObjFull *o);
void finish_pose_request_clear_two_session_flags_and_recycle_candidate(Job *j, void *a);
void Actor_QueueReaction(void *o, u8 code);
s32 Job_IsOtherPlayerInStepC5OrC8(Job *j, DrawObjFull *self);
void TimedText_ShowMode0WithPriority(u16 msg, s32 a, s32 b);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 slot, s32 a, s32 b);
void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_005426E0(Obj250L *e);
void Effect_UpdateParentJointParts(Obj250L *e);
s32 is_locally_controlled_actor(DrawObjFull *o);
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 id, u16 duration);
void RoomCamera_ReleaseForced(void);
void Licker_AlignAndMove(void *a);
void GiantBee_ApplyTiltAndMove(void *a);
void GiantSpider_AlignAndMove(void *a);
void refresh_scripted_actor_up_alignment_and_commit_local_world_motion(void *a);
void refresh_actor_up_alignment_quaternion_then_consume_local_world_motion_and_commit_matrix(void *a);
Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where);
void Eff_UpdatePlayerWaterSplash(Obj250L *e);
#ifdef VERSION_F2
void func_00341EB0(DrawObjFull *obj);
#endif
void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(u8 *t);
s32 ItemObj_Free(void *o);
s32 Task_Free(void *p);
u16 random_number(s32 n);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckReload(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_RunAction(DrawObjFull *o);
extern EnemySet gEnemySets[];
extern u16 gOptionsScenario[];
extern void *D_006DA3A0[];
extern void *D_006D4F20[];
extern void *D_006FD7C0[];
extern void *D_006FD720[];
extern void *D_00707F30[];

typedef struct {
    u32 flags;
    u8 unk4;
    u8 cls;
    u8 unk6[0x44 - 6];
} ActionWeaponRow;
extern ActionWeaponRow gWeapons[];
extern u8 gEffectMasks[];
extern s16 D_0023A7C0[4];
extern u8 D_0023BE2C;
extern u8 gMaterials[];
extern u16 D_0038E77C[];
extern f32 D_006D5E00[][3];
extern s16 D_006D5E40[];
extern s32 D_006D5E50[];
extern u8 gRoomCamerasCurrent[];
extern s16 D_003AEF56[];
extern u8 D_003AEF84[][0x198];
extern u16 D_006DC3CE[];
extern u16 D_006DC3D6[];
extern u8 D_006DC3C8[];
extern u8 D_006DC3D0[];
extern Thing *gEnemyList;
s32 Char_TakeMotionChange(DrawObjFull *o);
s32 rescache_lookup_current(s32 id);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
void Effect_SpawnThreeAtSpot(f32 *pos, s32 yaw, s32 a);
s32 Char_ItemStepReady(DrawObjFull *o);
s32 Char_ItemStepRepeatUseBroad(DrawObjFull *o);
s32 Char_ItemStepRepeatUseNarrow(DrawObjFull *o);
s32 allow_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o);
s32 interrupt_direction_eight_state_on_control_loss_primary_request_or_target_reset(DrawObjFull *o);
s32 interrupt_direction_four_state_on_control_loss_primary_request_or_target_reset(DrawObjFull *o);
s32 Char_ItemStepLeaveOnControl(DrawObjFull *o);
s32 Char_ItemStep8ZoneCheck(DrawObjFull *o);
s32 enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero(DrawObjFull *o);
s32 actor_action_two_default_zero_stub(DrawObjFull *o);
s32 allow_narrow_action_interrupt_only_when_ce2_bit80_and_control_mask440(DrawObjFull *o);
s32 Char_ItemStep12ZoneCheck(DrawObjFull *o);
s32 Char_PickFollowUpOrInterrupt(DrawObjFull *o);
s32 allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F7EC0(DrawObjFull *o);
s32 steer_actor_yaw(DrawObjFull *o);
s32 gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(DrawObjFull *o);
s32 route_actor_phase2_3_request_release_to_phase5_or_action2f_candidate_005F8110(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F81F0(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F8230(DrawObjFull *o);
s32 end_actor_phase4_when_f80_bit10_released_candidate(DrawObjFull *o);
s32 actor_category_zero_transition_predicate_candidate_005F82E0(DrawObjFull *o);
void update_local_actor_resource_pose_pitch_candidate(DrawObjFull *o, s32 smooth);
s16 Char_GetHeldWeaponKind(void *o);
s32 Item_SelectUseAction(DrawObjFull *o);
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(DrawObjFull *o);
s32 check_inventory_content_198_and_remove_inactive_first_match(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, void *m);
s32 Enemy_IsRunByThisMachine(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* A record of the pool Shot_Free gives back to. */
typedef struct PoolRecA {
    u8 active;          /* 0x00 */
    u8 unk1[0x1C - 1];
    struct PoolRecA *next; /* 0x1C */
    struct PoolRecA *prev; /* 0x20 */
} PoolRecA;

/* A record of the pool func_005A9890 gives back to. */
typedef struct PoolRecB {
    struct PoolRecB *next; /* 0x00 */
    struct PoolRecB *prev; /* 0x04 */
    u8 unk8[4];
    u8 active;          /* 0x0C */
} PoolRecB;

extern s16 gFreeShotCount;
extern PoolRecA *D_0023BDA8;
extern PoolRecA *D_0023BDAC;
extern PoolRecA *gFreeShotStack[];
extern s16 D_0023BD98;
extern PoolRecB *D_0023BD9C;
extern PoolRecB *D_0023BDA0;
extern PoolRecB *D_00386750[];
extern Vec3 gPoseShotPosition;
extern Vec3 D_006D66D0;
void create_pose_shot(s32 a, f32 *m, Vec3 *pos, s32 b);
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);
s32 classify_timed_claim_slot_against_local(s32 slot);
void spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(DrawObjFull *o, f32 *m,
    Vec3 *pos, s32 a);

s32 is_session_submode_1_or_2(void);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
u8 *encode_float_xyz(f32 *v, u8 *p, s8 bit, s8 *end);
void EnemySet_ApplyToEnemy(void *entity, EnemySet *rec);
#ifdef VERSION_F2
void func_0057D4E0(void *entity, EnemySet *rec);
#endif

extern u8 gEnemyPool[][ENEMY_SIZE];
extern u8 D_0071A005[];
extern u8 D_0071A006[];
extern u8 gNetMsg[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
extern u8 D_0071A00B[];
extern u16 D_0071A00C[];
extern u8 D_0071A00E[];

/* The code being typed. */
typedef struct CodeInput {
    u8 pad0[4];
    s8 step;                    /* 0x04: of the screen that asked for it */
    u8 pad5[0x12 - 5];
    s16 cursor;                 /* 0x12: the digit being changed */
    s16 digit[4];               /* 0x14 */
} CodeInput;

extern u32 D_003063F8[];        /* directions pressed, repeating while held */
extern s32 gMenuPad[];        /* directions pressed this frame */
extern s32 D_0048C020[];        /* buttons pressed this frame */
extern u8 *D_0070E2A4[];        /* the line showing the code */

void play_bank_sound_default(s32 id, s32 bank);
void CodeEntry_WriteCellsWithLetters(CodeInput *e);
#ifdef VERSION_F2
void func_006DFF00(CodeInput *e); /* File 2's copy of CodeEntry_WriteCellsWithLetters */
#endif
void display_indexed_task_message_without_extra_parameter_candidate(s32 msg, u16 color);
void display_at_most_two_resource_pointer_lines_at_coordinates_candidate(u8 **lines, u16 color, u8 n, s32 x, s32 y);
s32 Grid_ShortenSegment(const f32 *from,
                                                                                           const f32 *to, f32 *hit,
                                                                                           f32 *normal, s32 mask, s32 b,
                                                                                           s32 *kind);
s32 Grid_FirstTriangleHit(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d,
                                                                u8 *kind);
void func_003404F0(f32 *out, f32 *a, f32 *b);

void Actor_PlaceAtModelZone(Thing *t, void *rec, s32 kind);
void Actor_PlaceFromScenarioRecord(Thing *t, void *rec);
void Zone_PlaceActorAtSide(Thing *t, void *rec);
void refresh_single_actor_active_room_transition_candidate(Thing *t, s32 a);

extern s32 D_00281DB4[];    /* 0 when the display draws half the lines */
extern s32 D_00281DBC[];    /* the screen's width and height */
extern s32 D_00281DC0[];

u16 D_006D53E0[4][4] = {
    { 133, 134, 135, 0xFFFF },
    { 133, 134, 135, 136 },
    { 122, 124, 0xFFFF, 0xFFFF },
    { 133, 134, 135, 0xFFFF },
};

f32 D_006D5400[4][6] = {
    { 0.6f, 1.0f, 0.95f, 1.0f, 0.7f, 1.0f },
    { 0.5f, 1.0f, 0.6f, 0.6f, 0.45f, 0.8f },
    { 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f },
    { 0.6f, 1.0f, 0.6f, 0.6f, 0.45f, 0.8f },
};

s8 D_006D5460[32] = {
    -1, -1, -1, -1, -1, -1, -1, 3, -1, -1, 0, -1, -1, -1, -1, -1, -1, -1, -1, 1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    2, 0, 0,
};

#ifndef VERSION_F2
f32 D_006D5E00[5][3] = {
    { 9950.0f, 360.0f, 12428.0f },
    { 8274.0f, 170.0f, 13700.0f },
    { 7635.0f, 1240.0f, 9197.0f },
    { 10235.0f, 260.0f, 13012.0f },
    { 9154.0f, 660.0f, 12248.0f },
};

s16 D_006D5E40[8] = {
    -16384, -32768, -16384, 16384, 0, 0, 0, 0,
};

s32 D_006D5E50[8] = {
    4, 3, 189, 4, 4, -1, 0, 0,
};

Vec3 D_006D66D0 = {
    4400.0f, -3600.0f, 8730.0f,
};

Delays16 D_006D66E0 = {
    { 0, 0, 0, 450, 600, 750, 900, 1350 },
};

u8 D_006DC3D0[16] = {
    0x10, 0, 0, 0, 0xF5, 0, 0xF5, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif

#ifndef VERSION_F2
void Eff_PlaySoundCrossHeight();
void Task_PlaySoundAtFollowedPart();
void below_freezing_play_ambient_sound();
void below_freezing_play_fixed_sound();
void below_freezing_play_flag_sounds();
void below_freezing_play_kind16_sound();
void below_freezing_play_low_param_sound();
void below_freezing_play_yaw_limit_sound();
void below_freezing_reserve_side_sound();
void below_freezing_wait_for_event_sound();
void emit_random_sound_below_height();
void hive_play_ambient_sound();
void hive_play_height_sound();
void repeat_npc_sound();
void tick_position_sounds();
void update_periodic_sound_effect();
void update_z_crossing_sound_effect();
#endif

#ifndef VERSION_F2
/* Hellfire */
void *D_006D4F20[8] = {
    (void *)update_periodic_sound_effect, (void *)update_z_crossing_sound_effect, NULL, NULL, NULL, NULL, NULL, NULL,
};

/* Outbreak */
void *D_006DA3A0[8] = {
    (void *)repeat_npc_sound, (void *)emit_random_sound_below_height, (void *)tick_position_sounds, NULL, NULL, NULL,
    NULL, NULL,
};

/* Below Freezing Point */
void *D_006FD720[10] = {
    (void *)below_freezing_play_yaw_limit_sound, (void *)below_freezing_play_ambient_sound,
    (void *)below_freezing_play_kind16_sound, (void *)below_freezing_play_low_param_sound,
    (void *)below_freezing_play_flag_sounds, (void *)below_freezing_play_fixed_sound,
    (void *)below_freezing_reserve_side_sound, (void *)below_freezing_wait_for_event_sound, NULL, NULL,
};

/* The Hive */
void *D_006FD7C0[8] = {
    (void *)hive_play_height_sound, (void *)hive_play_ambient_sound, NULL, NULL, NULL, NULL, NULL, NULL,
};

/* Decisions, Decisions */
void *D_00707F30[8] = {
    (void *)Eff_PlaySoundCrossHeight, (void *)Task_PlaySoundAtFollowedPart, NULL, NULL, NULL, NULL, NULL, NULL,
};
#endif

#ifdef VERSION_F2
extern u8 Effect_FreePartsAndSlotAF2[];
void Effect_StartWithNoMotion(Obj250L *e);
#else
void InteractionJob_ClaimItemSlot();
void InteractionJob_QueueMarker();
void InteractionJob_ResumeOrCancel(Job *j, Character *a);
void InteractionJob_Start(Job *a, void *b);
void InteractionJob_WaitForClaim(Job *j);
#endif

#ifdef VERSION_F2
void (*jtbl_006D53B8[4])(Obj250L *e) = {
    (void (*)(Obj250L *e))Effect_StartWithNoMotion, (void (*)(Obj250L *e))Effect_UpdateParentJointParts,
    (void (*)(Obj250L *e))Effect_FreePartsAndSlotAF2, NULL,
};
#else
void (*jtbl_006D5DB0[8])(Job *j) = {
    (void (*)(Job *j))InteractionJob_Start, (void (*)(Job *j))InteractionJob_ClaimItemSlot,
    (void (*)(Job *j))InteractionJob_QueueMarker, (void (*)(Job *j))func_005719B0,
    (void (*)(Job *j))InteractionJob_WaitForClaim, (void (*)(Job *j))InteractionJob_ResumeOrCancel, NULL, NULL,
};
#endif

#ifndef VERSION_F2
Vec3 D_006D5F38 = { 500.0f, 400.0f, 150.0f };
#endif

/* Appends the packet that draws one sprite of the map texture and returns where the next one goes.
   Both games. */
#ifdef NON_MATCHING /* register allocation: the sprite's corner and texture corner are computed into other registers */
u8 *Map_AddTileSprite(MapState *st, u8 *p) {
    s32 ofx = ((0x1000 - D_00281DBC[0]) / 2) << 4;
    s32 ofy = ((0x1000 - D_00281DC0[0]) / 2) << 4;
    f32 scale = (f32)D_00281DBC[0] / 640.0f;
    s32 x = ofx + (s32)(16.0f * (st->spriteX * scale));
    s32 y = st->spriteY << 4;
    u32 w = 16.0f * (st->spriteW * scale);
    u32 h = st->spriteH << 4;
    u32 u = st->u << 4;
    u32 v = st->v << 4;
    u32 uw = st->uw << 4;
    u32 vh = st->vh << 4;
    u32 u1;
    u32 v1;
    u64 *q = (u64 *)p;

    if (D_00281DB4[0] == 0) {
        y >>= 1;
        h >>= 1;
        vh >>= 1;
    }
    y += ofy;
    u1 = u + uw;
    v1 = v + vh;
    if (u >= 8) {
        u -= 8;
    }
    if (u1 >= 8) {
        u1 -= 8;
    }
    if (v >= 8) {
        v -= 8;
    }
    if (v1 >= 8) {
        v1 -= 8;
    }
    ((u32 *)p)[0] = 0x10000008;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0x51000008;
    q[2] = 3 | ((u64)0x10000000 << 32);
    q[3] = 0xE;
    q[4] = 0;
    q[5] = 0x3F;
    q[6] = (u64)(u32)st->tbp | ((u64)(st->width >> 6) << 14) | (0x14 << 20) | ((u64)st->tw << 26) | ((u64)st->th << 30) |
           ((u64)1 << 34) | ((u64)(u32)(st->tbp2 + st->palette) << 37) | ((u64)1 << 61);
    q[7] = 6;
    q[8] = 0x60;
    q[9] = 0x14;
    q[10] = 0x8001 | ((u64)0x64000000 << 32);
    q[11] = 0x535310;
    q[12] = 0x156;
    q[13] = st->rgba;
    q[14] = (u64)(u + 8) | ((u64)(v + 8) << 16);
    q[15] = ((u64)st->spriteZ << 32) | ((s64)x | ((s64)y << 16));
    q[16] = (u64)(u1 + 8) | ((u64)(v1 + 8) << 16);
    q[17] = ((u64)st->spriteZ << 32) | ((s64)(s32)(x + w) | ((s64)(s32)(y + h) << 16));
    return p + 0x90;
}
#endif

/* Keeps an effect for 240 frames (150 in File 2), lowers its fade value to zero over the next 60 frames, then frees
   it.
   Both games. */
void tick_surface_mark(Obj250L *e) {
    switch (e->act[0]) {
    case 0:
        e->act[0]++;
        e->visible = 1;
        e->unk1F8 = ((RenderWorkView *)e->unk1F4)->unk18;
        e->timer0 = VER(0xF0, 0x96);
    case 1:
        if (--e->timer0 < 0) {
            e->act[0]++;
            e->timer0 = 0x3C;
            e->unkF0 = *(f32 *)&e->unk208[0x214 - 0x208] / 60.0f;
        }
        break;
    case 2:
        *(f32 *)&e->unk208[0x214 - 0x208] -= e->unkF0;
        if (--e->timer0 > 0) {
            break;
        }
        *(f32 *)&e->unk208[0x214 - 0x208] = 0;
    default:
        Effect_Free(e);
        break;
    }
}

/* Runs an effect's current step; when the effect has no target, or its target is in another room, it first goes to
   step 2 and clears a flag byte on the target.
   File 1 only. */
void Effect_RunStepOrEndIfTargetGone(Obj250L *e) {
    DrawObjFull *p = e->target;

    if (p == NULL || gOptionsRoom[0] != p->room) {
        e->act[0] = 2;
        if (p != NULL) {
#ifdef VERSION_F1_PAL
            FIELD(p, u8, ENM(0xD33)) = 0;       /* the target is an enemy: 0x18 further on */
#else
            p->unkD33[0] = 0;
#endif
        }
    }
    jtbl_006D4EC0[e->act[0]](e);
}

/* Shows an effect, starts its step 1 and runs it.
   File 1 only. */
void Effect_ShowAndRunStep1(Obj250L *e) {
    e->act[0] = 1;
    e->visible = 1;
    func_005426E0(e);
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Returns the entry of the current scenario's callback table for the given index, or NULL for a scenario without a
   table.
   File 1 only. */
void *resolve_scenario_callback_pointer(u8 idx) {
    switch (gOptionsScenario[0]) {
    case 1:
        return D_006DA3A0[idx];
    case 2:
        return D_006D4F20[idx];
    case 0x1C:
        return D_006FD7C0[idx];
    case 0x23:
        return D_006FD720[idx];
    case 0x29:
        return D_00707F30[idx];
    }
    return NULL;
}

/* Flips a material's texture through a run of pictures, holding each picture for a set number of frames.
   Both games. */
void func_00547530(DrawObjFull *o) {
    u8 *a;
    u8 *row;
    s32 v;

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->timer0 = o->timer1 = D_0023A7C0[o->hitStop];
        /* @bug: overwrites the time just taken from the table, which is then never used. */
        o->timer0 = o->timer1 = o->hitStop;
    case 1:
        if (--*(s16 *)o->unk10 <= 0) {
            o->act[0]++;
            *(s16 *)o->unk10 = 0;
        } else {
            break;
        }
    case 2:
        if (o->timer0 <= 0) {
            o->timer0 = o->timer1;
            a = &o->hitPending;
            ++*a;
            if (o->hitPending > o->hitMotion) {
                *a = FIELD(o, u8, 0x13D);
            }
            row = gMaterials + D_0038E77C[FIELD(o, u8, 0x13B)] * 0x4C;
            v = rescache_lookup_current((D_0023BE2C << 7) + 0x1800 + *a);
            if (v != 0) {
                FIELD(row, s32, 0x44) = v;
            }
        }
        o->timer0--;
        break;
    }
}

/* Runs an effect's current step from the table for its type.
   Both games. */
void Effect_RunStepByType(Obj250L *e) {
    jtbl_006D53B8[e->act[0]](e);
}

/* Shows an effect, clears its movement, loads its time from its data and runs step 1.
   Both games. */
void Effect_StartWithNoMotion(Obj250L *e) {
    e->visible = 1;
    e->act[0] = 1;
    e->act[2] = 0;
    e->act[3] = 0;
    e->unk1F8 = FIELD(e->unk1F4, s32, 0x18);
    FIELD(e, s32, 0xC8) = 0;
    FIELD(e, s32, 0xC4) = 0;
    FIELD(e, s32, 0xC0) = 0;
    Effect_UpdateParentJointParts(e);
}

/* Creates a burst effect at a point, then drops the point down to the floor and emits a short delayed burst there.
   Both games. */
void Effect_SpawnFloorBurst(void *owner, f32 *pos, s32 count) {
    Obj250L *e;
    Vec3 burst;
    u8 kind;

    e = Effect_SpawnStandard(NULL, pos, 0, 0x7A, 0, 0x1A193);
    if (e != NULL) {
        e->timer0 = count;
        burst = *(Vec3 *)pos;
        burst.y = Coll_GetFloorHeight(pos, &kind, 0xFF);
        Eff_SpawnJitterBurst7B(owner, (f32 *)&burst, count, 1);
    }
}

extern s8 D_006D5460[];
extern u16 D_006D53E0[][4];
extern f32 D_006D5400[][6];
extern u8 D_0023A7C8[8];
void func_005488B0(Obj250L *e);
void Effect_InitScaledAndTinted(Obj250L *e, s32 type, s32 id, f32 *params);
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);

typedef struct {
    s16 v[4];
} ShotRot;

typedef struct ShotFxView {
    u8 pad0[3];
    u8 kind;            /* 0x03 */
    u8 unk4;            /* 0x04 */
    u8 unk5;            /* 0x05 */
    u8 pad6[0x0C - 0x06];
    s16 timer0;         /* 0x0C */
    u8 padE[0x24 - 0x0E];
    void *target;       /* 0x24 */
    void *unk_28;       /* 0x28 */
    u8 pad2C[0x32 - 0x2C];
    u8 unk32[2];        /* 0x32 */
    u8 pad34[0x38 - 0x34];
    Vec3 pos;           /* 0x38 */
    u8 pad44[0x90 - 0x44];
    ShotRot rot90;      /* 0x90 */
    u8 pad98[0xC0 - 0x98];
    Vec3 vecC0;         /* 0xC0 */
    Vec3 vecCC;         /* 0xCC */
} ShotFxView;

/* Spawns the hit effects of a shot fx owned by owner, by the owner's kind (byte 3) and the effect kind: kinds 0 and 2
   one effect at pos (or fx's position), kind 3 the same dropped to a floor of kind 0x81 (nothing when the floor is
   another kind), kind 1 five effects that follow fx, each timer0 a further step on. The effect and its scale and tint
   come from per-kind tables.
   match: local typed views in this order place id, i, kind, fx, owner and e in $s0..$s5.
   Both games. */
void func_00548520(void *ownerIn, void *fxIn, u32 kindIn, f32 *pos, s32 tint) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: the disc's code needs this order of the locals */
    Vec3 at;
    u8 floor;
    f32 *params;
    u8 *step;
    s32 row;
    ShotFxView *owner;
    ShotFxView *fx;
    s32 k;
    s32 i;
    u32 id;
    ShotFxView *e;
#else
    Vec3 at;
    u8 floor;
    f32 *params;
    u8 *step;
    s32 row;
    ShotFxView *e;
    ShotFxView *owner;
    ShotFxView *fx;
    s32 k;
    s32 i;
    u32 id;
#endif

    owner = (ShotFxView *)ownerIn;
    fx = (ShotFxView *)fxIn;
    k = (s32)kindIn;
    if (k >= 4 || owner->kind > 0x1E) {
        return;
    }
    if ((row = D_006D5460[owner->kind]) < 0 || (id = D_006D53E0[row][k]) == 0xFFFF) {
        return;
    }
    params = D_006D5400[row];
    if (pos == NULL) {
        pos = (f32 *)&fx->pos;
    }
    at = *(Vec3 *)pos;
    switch (k) {
    case 3:
        at.y += 200.0f;
        at.y = Coll_GetFloorHeight((f32 *)&at, &floor, 0x81);
        at.y += 2.9f;
        if (floor != 0x81) {
            break;
        }
    case 0:
    case 2:
        Effect_InitScaledAndTinted(Effect_SpawnStandard(NULL, (f32 *)&at, gEffectMasks[id], id, 0, 0x1A193), k, tint,
                                   params);
        break;
    case 1:
        step = &D_0023A7C8[row];
        for (i = 0; i < 5; i++) {
            e = (ShotFxView *)Effect_Spawn(NULL, (f32 *)&at, 0, id, 0, 0x1A193, func_005488B0);
            if (e != NULL) {
                Effect_InitScaledAndTinted((Obj250L *)e, k, tint, params);
                e->unk5 = i;
                e->target = fx;
                e->unk_28 = owner;
                e->pos = at;
                e->vecC0 = fx->vecC0;
                e->vecCC = fx->vecCC;
                e->rot90 = fx->rot90;
                e->unk32[0] = owner->kind;
                e->timer0 += (s16)(*step * i);
            }
        }
        break;
    }
}

/* Fills in an effect of type 13 from a parameter block: its scale, then an optional new tint and size.
   Both games. */
void Effect_InitScaledAndTinted(Obj250L *e, s32 type, s32 id, f32 *params) {
    if (e != NULL) {
        e->kind = 0xD;
        e->unk4 = type;
        e->timer0 = id;
        if (params[0] != 1.0f) {
            e->unk23E = 4;
            e->velocity[0] = e->velocity[1] = e->velocity[2] = params[0];
        } else {
            e->unk23E = 0;
        }
        if (params[1] != 0.0f) {
            Effect_SetTint(e, params[2], params[3], params[4]);
            e->scale = params[5];
            e->unk23E |= 0x100;
        }
    }
}

/* Returns the data of the newest zone of kind 12 with this key when the point is inside it, else NULL.
   File 1 only. */
u8 *Zone_FindContainingPoint(s32 key, f32 *pos) {
    ZoneRec *z;

    if (gFreeZoneCount == 0x80) {
        return NULL;
    }
    for (z = gZoneList; z != NULL; z = z->prev) {
        if (z->kind == 0xC && z->id == 1 && z->at44.id2 == key) {
            if (Zone_Contains(z, pos) == 1) {
                return (u8 *)z + 0x48;
            }
            break;
        }
    }
    return NULL;
}

/* Gives a shot back to its pool of 64 and unlinks it from the active list; returns 0 when the pool is already full.
   Both games. */
s32 Shot_Free(PoolRecA *n) {
    if (gFreeShotCount == 0x40) {
        return 0;
    }
    n->active = 0;
    gFreeShotStack[gFreeShotCount] = n;
    gFreeShotCount++;
    if (D_0023BDAC == n) {
        if (n->next == NULL) {
            D_0023BDA8 = NULL;
            D_0023BDAC = NULL;
        } else {
            n->next->prev = NULL;
            D_0023BDAC = n->next;
        }
        return 1;
    }
    if (D_0023BDA8 == n) {
        if (n->prev == NULL) {
            D_0023BDA8 = NULL;
            D_0023BDAC = NULL;
        } else {
            n->prev->next = NULL;
            D_0023BDA8 = n->prev;
        }
        return 1;
    }
    n->prev->next = n->next;
    n->next->prev = n->prev;
    return 1;
}

/* Waits until a shot has finished its work, then marks it done and gives it back to its pool.
   File 1 only. */
void Shot_ReleaseWhenDone(DrawObjFull *o) {
    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
    case 1:
        if (o->hitPending != 0) {
            o->act[0]++;
            o->contactFlags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(o);
        }
        break;
    }
}

/* Starts a 30-frame fade of an effect on a joint of a model when its owner is gone, dead or no longer the one it
   was made for.
   @bug: the owner's enemy set is read before the test that there is an owner.
   Both games. */
void JointEffect_FadeOutWhenOwnerGone(Obj250L *e) {
    Thing *owner = e->target;
    u8 id = owner->set;
    s32 flags = gEnemySets[id].dead & 8;

    if (e->unk32[0] == 0 && e->unk4 != 3) {
        if (flags == 0 || owner == NULL || owner->active == 0 || e->unk32[1] != id) {
            e->unk32[0] = 1;
            e->act[1] = 1;
            e->timer3 = 0x1E;
        }
    }
}

/* Runs the step of a character's action 2 (using an item) that its current step number names, unless a motion
   change is waiting.
   File 1 only. */
s32 Char_RunItemActionStep(DrawObjFull *o) {
    s32 r;

    if ((r = Char_TakeMotionChange(o)) != 0) {
        o->flags |= 4;
        return r;
    }
    switch (o->act[1]) {
    case 0:
        return Char_ItemStepReady(o);
    case 1:
        return apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o);
    case 2:
        return Char_ItemStepRepeatUseBroad(o);
    case 3:
        return Char_ItemStepRepeatUseNarrow(o);
    case 4:
        return allow_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(o);
    case 5:
        return interrupt_direction_eight_state_on_control_loss_primary_request_or_target_reset(o);
    case 6:
        return interrupt_direction_four_state_on_control_loss_primary_request_or_target_reset(o);
    case 7:
        return Char_ItemStepLeaveOnControl(o);
    case 8:
        return Char_ItemStep8ZoneCheck(o);
    case 9:
        return enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero(o);
    case 10:
        return actor_action_two_default_zero_stub(o);
    case 11:
        return allow_narrow_action_interrupt_only_when_ce2_bit80_and_control_mask440(o);
    case 12:
        return Char_ItemStep12ZoneCheck(o);
    case 13:
        return Char_PickFollowUpOrInterrupt(o);
    case 14:
        return Char_ItemStepRepeatUseNarrow(o);
    case 15:
        return allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(o);
    case 16:
        return allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(o);
    case 17:
        return Char_ItemStepRepeatUseNarrow(o);
    case 18:
        return actor_action_two_default_zero_stub(o);
    case 19:
        return actor_action_two_default_zero_stub(o);
    case 20:
        return actor_category_zero_transition_predicate_candidate_005F7EC0(o);
    case 21:
        return steer_actor_yaw(o);
    case 22:
        return gate_actor_phase4_5_exit_by_gauge_cap_and_ce2_pair_candidate(o);
    case 23:
        return route_actor_phase2_3_request_release_to_phase5_or_action2f_candidate_005F8110(o);
    case 24:
        return actor_category_zero_transition_predicate_candidate_005F81F0(o);
    case 25:
        return actor_category_zero_transition_predicate_candidate_005F8230(o);
    case 26:
        return end_actor_phase4_when_f80_bit10_released_candidate(o);
    case 27:
        return actor_category_zero_transition_predicate_candidate_005F82E0(o);
    default:
        return actor_action_two_default_zero_stub(o);
    }
}

/* Step 0 of action 2: reads the kind of the held weapon, then uses it on the use control or starts the character's
   own action on the other. Returns 1 when the step is over.
   Both games. */
s32 Char_ItemStepReady(DrawObjFull *o) {
    o->weaponKind = Char_GetHeldWeaponKind(o);
    o->flags &= ~0x800;
    if (!(o->ctrl.cur & 0x440)) {
        return 1;
    }
    if (o->ctrl.pressed & 0x20) {
        if (!(gWeapons[(u16)o->weaponKind].flags & 2)) {
            update_local_actor_resource_pose_pitch_candidate(o, 0);
            if (Item_SelectUseAction(o)) {
                return 1;
            }
        }
    }
    if (o->ctrl.pressed & 0x10) {
        if (enter_character_specific_secondary_action_fourteen_to_twentyseven(o)) {
            o->flags &= ~0x800;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Stops a weapon that is used repeatedly (such as automatic fire) by going to step 8 when its control is let go or
   its item runs out; otherwise any of a wide set of controls interrupts it once the motion allows.
   File 1 only. */
s32 Char_ItemStepRepeatUseBroad(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (gWeapons[(u16)o->weaponKind].flags & 8) {
        f = o->ctrl.cur;
        if (!(f & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (!(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (gRoomItems[o->handItem].count == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if ((o->motionPassed & 0x80) != 0) {
        if ((o->ctrl.cur & 0xB3F) != 0) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* The same as Char_ItemStepRepeatUseBroad, but only the use controls interrupt.
   Both games. */
s32 Char_ItemStepRepeatUseNarrow(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (gWeapons[(u16)o->weaponKind].flags & 8) {
        f = o->ctrl.cur;
        if (!(f & 0x20)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (!(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (gRoomItems[o->handItem].count == 0) {
            o->act[0] = 2;
            o->act[1] = 8;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if ((o->motionPassed & 0x80) != 0) {
        if ((o->ctrl.cur & 0x440) == 0) {
            return 0;
        }
        if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Lets a character leave using an item: a zone action or a reload ends the step, and a held movement control sends
   the character back to action 1, step 0.
   File 1 only. */
s32 Char_ItemStepLeaveOnControl(DrawObjFull *o) {
    u8 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    if (o->type == 0 && Char_CheckReload(o) != 0) {
        return 1;
    }
    f = o->motionPassed;
    if ((f & 0x80) != 0) {
        if ((o->ctrl.cur & 0xF3F) != 0) {
            o->motionPassed = f | 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
    }
    return 0;
}

/* Starts the character's own special action of action 2, one step for each character (steps 20 to 27 in File 1, 30
   to 37 in File 2). Character 4 needs the wrench for it.
   Both games. */
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven(DrawObjFull *o) {
    switch (o->character) {
    case 0:
        o->act[0] = 2;
        o->act[1] = VER(0x14, 0x1E);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 1:
        o->act[0] = 2;
        o->act[1] = VER(0x15, 0x1F);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 2:
        o->act[0] = 2;
        o->act[1] = VER(0x16, 0x20);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 3:
        o->act[0] = 2;
        o->act[1] = VER(0x17, 0x21);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 4:
        if (check_inventory_content_198_and_remove_inactive_first_match(o)) {
            o->act[0] = 2;
            o->act[1] = VER(0x18, 0x22);
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 5:
        o->act[0] = 2;
        o->act[1] = VER(0x19, 0x23);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 6:
        o->act[0] = 2;
        o->act[1] = VER(0x1A, 0x24);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
#ifdef VERSION_F2
        o->act[3] = 0;
#endif
        return 1;
    case 7:
        o->act[0] = 2;
        o->act[1] = VER(0x1B, 0x25);
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Ends using an item: the character of this machine's player (and partners) goes to action 2 step 1, or to step 9
   when the weapon has flag 2; other players' characters go to step 7.
   File 1 only. */
void select_actor_resource_action_exit_by_locality_and_flag2_candidate(DrawObjFull *o) {
    if (o->kind == gGame.playerNo || o->type == 1) {
        if (!(gWeapons[(u16)o->weaponKind].flags & 2)) {
            o->act[0] = 2;
            o->act[1] = 1;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        } else {
            update_local_actor_resource_pose_pitch_candidate(o, 1);
            o->act[0] = 2;
            o->act[1] = 9;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
    } else {
        o->act[0] = 2;
        o->act[1] = 7;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
}

/* Runs the step of a character's interaction job; ends the wait when the character has the end flag, and records
   whether the character is a real player or a partner.
   File 1 only. */
void InteractionJob_Run(Job *a) {
    DrawObjFull *p = &gPlayers[a->player];

#ifdef VERSION_F1_US
    if ((p->status & 0x20000) || FIELD(p, u8, 0x54F) == 0x16 || FIELD(p, u8, 0x54F) == 0x3B) {
        request_or_release_timed_claim_slot_using_local_session_owner(a->args[2], 0, 0);
        Actor_QueueReaction(p, 0);
        a->step = 4;
        FIELD(a, s16, 0xC) = 0;
    }
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    } else {
        D_0048C019[0] = 2;
    }
    ((void (*)(Job *, DrawObjFull *))jtbl_006D5DB0[a->step])(a, p);
#else
    if (p->status & 0x20000) {
        a->step = 4;
        FIELD(a, s16, 0xC) = 0;
    }
    if (p->isNpc == 0) {
        D_0048C019[0] = 3;
    } else {
        D_0048C019[0] = 2;
    }
    jtbl_006D5DB0[a->step](a);
#endif
}

/* Starts an interaction job at step 1, with step 5 to go back to, and starts reaction 5 for the character.
   File 1 only. */
void InteractionJob_Start(Job *a, void *b) {
    a->step = 1;
    a->unk5 = 0;
    a->count = 0;
    a->unk7[0] = 0;
    a->unk7[1] = 0;
    a->unk3 = 5;
    Actor_QueueReaction(b, 5);
}

/* NOT USED BY FILE 2: its own is in game/player/player_39_f2.c. */
/* Completes an interaction job. With a count, the character is sent to a fixed place when another player is in the
   same kind of step, otherwise a real player sees a text; the job then ends. Without a count it releases its claim
   slot and goes to step 4.
   File 1 only. */
void func_005719B0(Job *r, DrawObjFull *o) {
    if ((s8)r->unk7[0] == 0) {
        Actor_QueueReaction(o, 0);
    }
    if (r->count != 0) {
        if (Job_IsOtherPlayerInStepC5OrC8(r, o) == 1) {
            o->standPos[0] = D_00239DAC;
            o->standPos[1] = 1800.0f;
            o->standPos[2] = (f32)0x34E4;
            o->standHeading = 0xC000;
            Actor_QueueReaction(o, 0x15);
        } else if (o->isNpc == 0) {
            TimedText_ShowMode0WithPriority(0x7B, 0x3C, 0);
        }
        PlayerFlag_Put(r->args[1], 0, r->player);
        Job_Clear(r);
    } else {
        if ((s8)r->unk7[1] != 0) {
            request_or_release_timed_claim_slot_using_local_session_owner(r->args[2], 0, 0);
            r->unk7[1] = 0;
            FIELD(r, s16, 0xC) = 0x12C;
        }
        r->step = 4;
    }
}

/* Waits for an interaction job's timed claim to resolve, then clears its flag and ends the job; while it waits it
   asks again every 300 frames.
   Both games. */
void InteractionJob_WaitForClaim(Job *j) {
    s16 t;

    if (classify_timed_claim_slot_against_local(j->args[2]) == 1) {
        PlayerFlag_Put(j->args[1], 0, j->player);
        Job_Clear(j);
        return;
    }
    t = *(s16 *)&j->unk7[0xC - 7] - 1;
    *(s16 *)&j->unk7[0xC - 7] = t;
    if (t < 0) {
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[2], 0, 0);
        *(s16 *)&j->unk7[0xC - 7] = 300;
    }
}

/* Moves an interaction job on to its saved step while the character is still valid; otherwise clears its flag,
   releases its claim and ends the job.
   Both games. */
static inline void InteractionJob_CancelInline(Job *j) {
    PlayerFlag_Put(j->args[1], 0, j->player);
    if ((s8)j->unk7[1] != 0) {
        request_or_release_timed_claim_slot_using_local_session_owner(j->args[2], 0, 0);
        j->unk7[1] = 0;
    }
    Job_Clear(j);
}

/* Both games. */
void InteractionJob_ResumeOrCancel(Job *j, DrawObjFull *a) {
#ifdef VERSION_F2
    if (gOptions.scenario == 6 && a->isNpc != 0) {
        InteractionJob_CancelInline(j);
        return;
    }
#endif
    if ((a->isNpc == 0 || a->room == gOptions.nextRoom) && D_0048BF50[0] == 0 && (a->flags & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 5;
        return;
    }
    InteractionJob_CancelInline(j);
}

/* Finishes this player's interaction job when it is the one of kind 6 in the third job slot, marking it as
   answered.
   File 1 only. */
void InteractionJob_FinishForPlayer(DrawObjFull *o) {
    Job *r;

    if (is_session_offline() == 1) {
        r = &gJobs[o->kind][2];
    } else {
        r = &gJobs[0][2];
    }
    if (o->kind == r->player && r->active != 0 && r->slot == 2 && r->kind == 6) {
        r->unk7[0] = 1;
        func_005719B0(r, o);
    }
}

/* Creates a pose shot at a fixed place and ends the job.
   File 1 only. */
void Job_SpawnPoseShot(Job *j) {
    f32 m[16];
    Vec3 pos = gPoseShotPosition;

    switch (j->step) {    /* match: a one-case switch gives the original's branch over the return */
    case 0:
        flmatInit(m);
        create_pose_shot(0, m, &pos, 0);
        Job_Clear(j);
        break;
    }
}

/* Makes the effects that the job's five numbers name (0 means none) from three tables, then ends the job.
   File 1 only. */
void Job_SpawnListedEffects(Job *job) {
    s32 i;
    s32 id;
    s32 k;

    for (i = 0; i < 5; i++) {
        id = job->args[i];
        if (id != 0) {
            k = id - 1;
            Effect_SpawnThreeAtSpot(D_006D5E00[k], D_006D5E40[k], D_006D5E50[k]);
        }
    }
    Job_Clear(job);
}

/* Ends a pose job: starts reaction 0 for the character when needed, clears the job's two player flags and frees the
   job.
   Both games. */
void finish_pose_request_clear_two_session_flags_and_recycle_candidate(Job *j, void *a) {
    if (j->count == 0) {
        Actor_QueueReaction(a, 0);
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* Finishes this player's pose job when it is the one of kind 12 in the first job slot, marking it as answered.
   File 1 only. */
void PoseJob_FinishForPlayer(DrawObjFull *o) {
    Job *r;

    if (is_session_offline() == 1) {
        r = gJobs[o->kind];
    } else {
        r = gJobs[0];
    }
    if (o->kind == r->player && r->active != 0 && r->slot == 0 && r->kind == 0xC) {
        r->unk7[0] = 1;
        finish_pose_request_clear_two_session_flags_and_recycle_candidate(r, o);
    }
}

/* Moves a pose job on to its saved step while the character is still valid; otherwise clears the job's two flags
   and ends it.
   File 1 only. */
void PoseJob_ResumeOrCancel(Job *j, DrawObjFull *a) {
    if ((a->isNpc == 0 || a->room == D_003065B2[0]) && D_0048BF50[0] == 0 && (a->flags & 0x40)) {
        j->step = j->unk3;
        j->unk3 = 3;
        return;
    }
    PlayerFlag_Put(j->args[0], 0, j->player);
    PlayerFlag_Put(j->args[1], 0, j->player);
    Job_Clear(j);
}

/* Ends a job that forced a room camera: releases the camera when it is the job's own, clears the reaction of this
   machine's player and the job's player flag.
   File 1 only. */
void CameraJob_Finish(Job *job) {
    s32 id = job->args[3];

    if (id != 0xFF) {
        if (gRoomCamerasCurrent[0] == id) {
            D_003AEF56[0] = 0;
            D_003AEF84[gRoomCamerasCurrent[0]][0] = 0;
        }
    }
    Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
    PlayerFlag_Put(job->args[0], 0, job->player);
    Job_Clear(job);
}

/* Shows the first n (one or two) lines of tbl as text, for msg frames.
   Both games. */
void str_play_sub(s32 *tbl, u16 msg, u8 n, s32 a) {
    if (n--) {
        create_text_message_unless_suppressed(a, 0x50, 0x17C, msg, 0x18, tbl[0]);
        if (n) {
            create_text_message_unless_suppressed(a, 0x50, 0x198, msg, 0x18, tbl[1]);
        }
    }
}

/* Starts the sliding action when bit 0 of D_0048ADDC is set: stops the slide's speed, starts three looping sounds
   and plays sound 0x7A.
   File 1 only. */
void start_sliding(DrawObjFull *o) {
    SlideView *v = (SlideView *)o;

    if (D_0048ADDC[0] & 1) {
        o->act[0] = 2;
        o->act[1] = 0;
        o->act[3] = 0;
        v->unk115 &= 0xFE;
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x20, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x21, 1);
        attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x22, 1);
        v->unkC40->unk54 = 0;
        v->unkC40->unk50 = 0;
        v->unkC40->unk4C = 0;
        v->unkC40->unk58 = D_006D5F38;
        request_bank2_sound_remapped(o->pos, 0x7A);
    }
}

/* Sends the first enemy of type 52 into action 2, step 3 for 45 frames when this machine runs it, and tells the
   other players.
   File 1 only. */
void Enemy_StartKind34Action(void) {
    Thing *p;

    for (p = gEnemyList; p != NULL; p = p->next) {
        if (p->active != 0 && p->kind == 0x34) {
            if (Enemy_IsRunByThisMachine(p)) {
                p->act[0] = 2;
                p->act[1] = 3;
                p->act[2] = 0;
                *(s16 *)p->unkC = 0x2D;
                p->contactFlags |= 1;
                p->unkC37 = 1;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(p, 0x14);
            }
            return;
        }
    }
}

/* Stores a new position in an enemy set; in an online game it also tells the other players (event 0x35), unless the
   enemy set is scripted.
   Both games. */
void EnemySet_MoveAndTell(EnemySet *rec, f32 *pos) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x35;
        D_0071A001[0] = 0xC;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        func_001AF000(8, gNetMsg, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->unk39 = 0;
}

/* The same for the position and the enemy set's hidden step, with event 0x4C.
   File 1 only. */
void write_record_position_flag(EnemySet *rec, f32 *pos, u8 value) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x4C;
        D_0071A001[0] = 0xC;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00B[0] = value;
        func_001AF000(8, gNetMsg, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->hiddenStep = value;
}

/* The same for the position, health and two flag bytes, with event 0x4D; for enemy type 1 with its flag set it also
   clears the enemy set's wait byte.
   Both games. */
void EnemySet_SetPoseResetAndTell(EnemySet *rec, f32 *pos, s16 hp, u8 b, u8 c) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x4D;
        D_0071A001[0] = 0x10;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00C[0] = hp;
        D_0071A00E[0] = b;
        D_0071A00B[0] = c;
        func_001AF000(8, gNetMsg, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->hp = hp;
    rec->dead = b;
    rec->unk3B[5] = c;
    if (rec->type == 1 && rec->unk46 == 1) {
        rec->unk39 = 0;
    }
}

/* The same for the position, health and two flag bytes, with event 0x4E.
   Both games. */
void write_record_pose(EnemySet *rec, f32 *pos, s16 hp, u8 b, u8 c) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x4E;
        D_0071A001[0] = 0x10;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00C[0] = hp;
        D_0071A00E[0] = b;
        D_0071A00B[0] = c;
        func_001AF000(8, gNetMsg, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->hp = hp;
    rec->dead = b;
    rec->unk3B[5] = c;
}

/* The same for the position and two flag bytes, with event 0x4F.
   Both games. */
void write_record_position_flags(EnemySet *rec, f32 *pos, u8 a, u8 b) {
    s8 end;

    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x4F;
        D_0071A001[0] = 0xE;
        D_0071A003[0] = rec->index;
        end = 0;
        encode_float_xyz(pos, D_0071A004, 0, &end);
        D_0071A00B[0] = a;
        *(u8 *)D_0071A00C = b;
        func_001AF000(8, gNetMsg, 0, 4);
    }
    rec->pos[0] = pos[0];
    rec->pos[1] = pos[1];
    rec->pos[2] = pos[2];
    rec->hiddenStep = a;
    rec->unk3B[5] = b;
}

/* In an online game, stores a position, room and flag in an enemy set that this machine runs, tells the other
   players (event 0x33) and brings the live enemy up to date when it has one.
   Both games. */
void EnemySet_MoveToRoomAndTell(EnemySet *rec, s32 room, f32 *pos, s32 value) {
    s8 end;

    if (is_session_submode_1_or_2() != 0 && rec->scripted != 1) {
        gNetMsg[0] = 0x33;
        D_0071A001[0] = 0xE;
        D_0071A003[0] = rec->index;
        end = 0;
        D_0071A004[0] = room;
        D_0071A005[0] = value;
        encode_float_xyz(pos, D_0071A006, 0, &end);
        func_001AF000(8, gNetMsg, 0, 4);
        rec->pos[0] = pos[0];
        rec->pos[1] = pos[1];
        rec->pos[2] = pos[2];
        rec->room = room;
        rec->unk23[1] = value;
        rec->unk39 = 0;
        if (rec->obj != 0xFF) {
#ifdef VERSION_F2
            /* File 2 has its own version of EnemySet_ApplyToEnemy. */
            func_0057D4E0(gEnemyPool[rec->obj], rec);
#else
            EnemySet_ApplyToEnemy(gEnemyPool[rec->obj], rec);
#endif
        }
    }
}

/* Sets an enemy upright on the floor below it and moves it, by a function of its own type (the licker, giant bee,
   giant spider and two more).
   File 1 only. */
void Enemy_AlignToFloorByType(Thing *t) {
    switch (t->kind) {
    case 0:
        Licker_AlignAndMove(t);
        break;
    case 6:
        GiantBee_ApplyTiltAndMove(t);
        break;
    case 7:
        GiantSpider_AlignAndMove(t);
        break;
    case 0x12:
        refresh_scripted_actor_up_alignment_and_commit_local_world_motion(t);
        break;
    case 0x24:
        refresh_actor_up_alignment_quaternion_then_consume_local_world_motion_and_commit_matrix(t);
        break;
    }
}
/* Lets the player edit a four-digit code: up and down change the digit under the cursor (0 up to max, wrapping),
   left and right move the cursor, confirm moves on and cancel goes back to step back; then draws the code under
   message msg.
   match: each clamp is written with the original's test (limit <= digit, 0 >= digit), and max is passed as an s32
   and cut to s16 where it is compared.
   Both games. */
void CodeInput_EditDigits(CodeInput *e, s32 max, s32 back, s32 msg) {
    if ((D_003063F8[0] & 3) || (gMenuPad[0] & 0xC)) {
        play_bank_sound_default(0xB, 0);
    }
    if (D_003063F8[0] & 1) {
        e->digit[e->cursor] = ((s16)max <= e->digit[e->cursor]) ? 0 : e->digit[e->cursor] + 1;
    } else if (D_003063F8[0] & 2) {
        e->digit[e->cursor] = (0 >= e->digit[e->cursor]) ? (s16)max : e->digit[e->cursor] - 1;
    } else if (gMenuPad[0] & 4) {
        e->cursor = (0 >= e->cursor) ? 0 : e->cursor - 1;
    } else if (gMenuPad[0] & 8) {
        e->cursor = (e->cursor >= 3) ? 3 : e->cursor + 1;
    } else if (D_0048C020[0] & 0x20) {
        e->step++;
        play_bank_sound_default(0xC, 0);
        return;
    } else if (D_0048C020[0] & 0x10) {
        e->step = back;
    }
#ifdef VERSION_F2
    func_006DFF00(e);
#else
    CodeEntry_WriteCellsWithLetters(e);
#endif
    display_indexed_task_message_without_extra_parameter_candidate(msg, 1);
    display_at_most_two_resource_pointer_lines_at_coordinates_candidate(D_0070E2A4, 1, 1, 0x50, 0x198);
}

/* Spawns a group of contact effects at a fixed place on the selected player's character and ends the job.
   File 1 only. */
void Job_SpawnEffectsOnPlayer(Job *j) {
    f32 m[16];
    Vec3 pos = D_006D66D0;

    flmatInit(m);
    *(s32 *)m = 0;
    spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(
        &gPlayers[gGame.playerNo], m, &pos, 1);
    Job_Clear(j);
}

#ifdef VERSION_F1
/* Spawns bone-attached effect 0x1F on players in the current room when their per-slot timers expire.
   File 1 only. */
void Job_SpawnEffectOnRoomPlayers(void *arg) {
    Vec3 at;
    f32 *py = &at.y;
    f32 *pz = &at.z;
    Job *j = arg;
    DrawObjFull *p;
    f32 *m;
    s32 i;
    Obj250L *e;
    s16 *t;

    for (i = 0; i < 4; i++) {
        p = &gPlayers[i];
        if (FIELD(p, u16, 0x1E2) != *(u16 *)VER_LABEL(D_003065AC, D_003137BC)) {
            continue;
        }
        if (FIELD(p, u32, CHR(0xBA0)) & 0x160) {
            continue;
        }
        t = &(&j->unkC)[i];
        if (--*t >= 0) {
            continue;
        }
        m = FIELD(FIELD(p, u8 *, 0x34), f32 *, 0x874);
        at.x = 0.0f;
        *py = -10.0f;
        *pz = 20.0f;
        flvecApplyMat33_2(&at, m);
        at.x += m[12];
        *py += m[13];
        *pz += m[14];
        if ((e = Effect_SpawnStandard(0, &at, 0, 0x1F, 0, 0x1A193)) != NULL) {
            e->visible = 0;
            e->target = p;
            e->kind = 0x16;
            e->unk4 = 0;
            *t = e->unk240 / 2 + (random_number(1) & 0xF);
        }
    }
}
#endif

/* Waits for one of eight random times and then sets a player flag; a time of 0 ends the job without the flag.
   File 1 only. */
void Job_SetPlayerFlagAfterRandomDelay(Job *j) {
    Delays16 t = D_006D66E0;
    s16 n;

    if (j->step == 0) {
        *(s16 *)&j->unk7[5] = t.v[random_number(1) & 7];
        if (*(s16 *)&j->unk7[5] == 0) {
            Job_Clear(j);
            return;
        }
        j->step = 1;
    }
    n = *(s16 *)&j->unk7[5] - 1;
    *(s16 *)&j->unk7[5] = n;
    if (n < 0) {
        PlayerFlag_Put(j->args[0], 1, j->player);
        Job_Clear(j);
    }
}

/* Sets the step of this machine's player's first active job of a kind that still runs that kind's own function.
   Both games. */
void Job_SetStepOfOwnJob(DrawObjFull *o, s32 cat,
                                                                                              u8 phase) {
    Job *j;
    s32 i;

    if (is_session_offline() == 1) {
        j = gJobs[o->kind];
    } else {
        j = gJobs[0];
    }
    if (o->kind == gGamePlayerNo[0]) {
        for (i = 0; i < 10; j++, i++) {
            if (j->active == 1 && j->kind == cat && (u32)j->fn == D_006D67A0[cat]) {
                j->step = phase;
                break;
            }
        }
    }
}

/* Forces a room camera (the job's first argument) and holds it until another part of the game clears a flag, then
   releases it and ends the job.
   File 1 only. */
void Job_ForceRoomCameraUntilReleased(Job *j) {
    u8 *id = (u8 *)&j->args[0];

    switch (j->step) {
    case 0:
        publish_selected_notification_ID_duration_and_active_record_candidate(*id, 0xFFFF);
        j->step = 1;
        break;
    case 1:
        D_0048C027[0] = 1;
        j->step = 2;
    case 2:
        if (D_0048C027[0] == 0) {
            RoomCamera_ReleaseForced();
            Job_Clear(j);
        }
        break;
    }
}

/* A zone's function: marks the zone as used and, for this machine's player, records it in the room's flags and
   flags the character.
   Both games. */
void Zone_MarkUsedAndFlagPlayer(u8 *p) {
    u8 *z = *(u8 **)(p + 0x40);
    DrawObjFull *a = *(DrawObjFull **)(p + 0x34);

    switch (a->type) {
    case 0:
        if (is_locally_controlled_actor(a)) {
            D_0048AFB2[gOptionsRoom[0]][0] |= (u16)(1 << *(s32 *)(z + 0x40));
            a->flags |= 0x20000;
        }
        if (is_session_offline() == 1) {
            a->flags |= 0x20000;
        }
        break;
    case 1:
    case 2:
        break;
    }
    D_004747C2[*(s32 *)(z + 0x40) * 0x60] = 1;
}

/* Plays a zone's sound at the middle of its box and clears the zone's flag, when its information says it is a sound
   zone.
   Both games. */
void Zone_PlayCenterSound(CollisionProxy *p) {
    f32 pos[3];

    if (p->info->unk2 == 0) {
        pos[0] = (f32)(p->box[0] + p->box[2] + p->box[4] + p->box[6]) / 4.0f;
        pos[2] = (f32)(p->box[1] + p->box[3] + p->box[5] + p->box[7]) / 4.0f;
        pos[1] = (f32)(p->box[8] + p->box[9]) / 2.0f;
        request_bank2_sound_remapped(pos, p->unk44);
        p->unk3C = 0;
    }
}

/* Moves a character's render matrix up by the first or second of two stored heights.
   File 1 only. */
void Char_SetRenderOffset(DrawObjFull *o, s32 which) {
    PhaseView *v = (PhaseView *)o;
    Mat44 m;

    switch (which) {
    case 1:
        flmatMakeTrans((f32 *)&m, 0.0f, v->unkD24, 0.0f);
        flmatSetXYZ33((f32 *)&m, 0.0f, 0.0f, 0.0f);
        flSetRenderState(0x19, (u32)&m);
        break;
    case 2:
        flmatMakeTrans((f32 *)&m, 0.0f, v->unkD28, 0.0f);
        flmatSetXYZ33((f32 *)&m, 0.0f, 0.0f, 0.0f);
        flSetRenderState(0x19, (u32)&m);
        break;
    }
}

/* Replaces the standing and walking motions by one motion and the running and turning ones by another. Returns
   whether the motion id was one of them.
   File 1 only. */
s32 Char_StartOverrideMotion(DrawObjFull *o, s16 id) {
    switch (id) {
    case 0x2050:
    case 0x2002:
    case 0x2051:
        if (o->unk1F2 != D_006DC3CE[0]) {
            Char_StartMotionRef(o, D_006DC3C8);
        }
        return 1;
    case 0x2003:
    case 0x2005:
    case 0x2010:
    case 0x2011:
    case 0x2012:
    case 0x2013:
    case 0x2014:
    case 0x2015:
        if (o->unk1F2 != D_006DC3D6[0]) {
            Char_StartMotionRef(o, D_006DC3D0);
        }
        return 1;
    }
    return 0;
}

/* Keeps an item shown in the hand of its owner while the timer runs and the owner stays in one of four steps of
   action 1; then frees the item and the task.
   Both games. */
void Task_KeepItemInHand(u8 *t) {
    DrawObjFull *owner = *(DrawObjFull **)(t + 0x28);
    s16 n;

    n = *(s16 *)(t + 0xC) - 1;
    *(s16 *)(t + 0xC) = n;
    if (n < 0) {
        t[8] = 0xFF;
    }
    if (owner->act[0] != 1 || (owner->act[1] != 0x3E && owner->act[1] != 0x3F && owner->act[1] != 0x38 &&
                               owner->act[1] != 0x40)) {
        t[8] = 0xFF;
    } else {
        resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(t);
    }
    if (t[8] == 0xFF) {
        if (*(void **)(t + 0x2C) != NULL) {
            ItemObj_Free(*(void **)(t + 0x2C));
        }
        Task_Free(t);
    }
}

/* Gives a sound slot back to its pool of 64 and unlinks it from the active list; returns 0 when the pool is already
   full.
   Both games. */
s32 func_005A9890(PoolRecB *n) {
    if (D_0023BD98 == 0x40) {
        return 0;
    }
    n->active = 0;
    D_00386750[D_0023BD98] = n;
    D_0023BD98++;
    if (D_0023BDA0 == n) {
        if (n->next == NULL) {
            D_0023BD9C = NULL;
            D_0023BDA0 = NULL;
        } else {
            n->next->prev = NULL;
            D_0023BDA0 = n->next;
        }
        return 1;
    }
    if (D_0023BD9C == n) {
        if (n->prev == NULL) {
            D_0023BD9C = NULL;
            D_0023BDA0 = NULL;
        } else {
            n->prev->next = NULL;
            D_0023BD9C = n->prev;
        }
        return 1;
    }
    n->prev->next = n->next;
    n->next->prev = n->prev;
    return 1;
}

/* Traces the segment through the first collision grid and then, up to that hit, the second one. hit gets the nearest
   contact and basis a rotation facing the surface there (not for a first-grid surface with flag 2). Returns 0 for no
   contact, 1 or 2 for the grid that was hit.
   Both games. */
u8 trace_contact_surface(f32 *from, f32 *to, f32 *hit, Mat44 *basis) {
    u8 kindB;
    s32 kindA;
    f32 normalA[3];
    f32 normalB[3];
    f32 start[3];
    f32 dir[3];
    f32 up[3];
    u8 result;
    s32 mask;

    result = 0;
    mask = 0x2FFFF;
    *(Vec3 *)start = *(Vec3 *)to;
    if (Grid_ShortenSegment(
            from, start, hit, normalA, mask, 0, &kindA) == 1) {
        result = 1;
        *(Vec3 *)start = *(Vec3 *)hit;
    }
    if (Grid_FirstTriangleHit(from, start, hit, normalB, 0, 0, &kindB) == 1) {
        result = 2;
        *(Vec3 *)start = *(Vec3 *)hit;
    }
    switch (result) {
    case 1:
        if (!(kindA & 2)) {
            func_003404F0(dir, hit, normalA);
            up[0] = 0.0f;
            up[1] = 1.0f;
            up[2] = 0.0f;
            flmatMakeLookAt(basis, dir, hit, up);
            basis->m[3][0] = basis->m[3][1] = basis->m[3][2] = 0.0f;
        }
        break;
    case 2:
        func_003404F0(dir, hit, normalB);
        up[0] = 0.0f;
        up[1] = 0.0f;
        up[2] = 1.0f;
        flmatMakeLookAt(basis, dir, hit, up);
        basis->m[3][0] = basis->m[3][1] = basis->m[3][2] = 0.0f;
        break;
    }
    return result;
}

#ifdef VERSION_F1
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags, void *update);
void Effect_UpdateSimple(Obj250L *p);
void Effect_UpdateWithRandomScale(Obj250L *p);
void create_delayed_sample_effect(Mat44 *basis, f32 *pos, u8 variant);
void Effect_SpawnBurst72To75();
void spawn_category_selected_effect8f_and_seeded90_cloud_candidate();

/* Makes the contact effect of a kind (1 to 12; none for 0, 9 or above 12) at pos, following m: plain effects 0, 0x84
   or 0x2A, effect 0x66 or (at a random size of 1 to 1.5) 0x73 that last 15, effect 0x78 at a random size, the
   delayed sample effect, o's effect group for the weapon that hit it, the bursts of 0x72 to 0x75, the 0x8F cloud, or
   three effects 0 within 16 of pos.
   match: the pointers to p.y and p.z are set before the loop of kind 12.
   File 1 only. */
void Effect_SpawnContactByKind(DrawObjFull *o, Mat44 *m, f32 *pos, s32 kind) {
    Vec3 p;
    s32 i;
    f32 *py;
    f32 *pz;
    Obj250L *e;
    f32 s;

    switch (kind) {
    case 0:
        break;
    case 1:
        Effect_SpawnStandard(m, pos, 0, 0, -1, 0x1A193);
        return;
    case 2:
        if ((e = Effect_Spawn(m, pos, 0, 0x66, 0, 0x1A193, Effect_UpdateSimple)) != NULL) {
            FIELD(e, s16, 0x23E) = 0x20;
            FIELD(e, f32, 0xEC) = 15.0f;
        }
        break;
    case 3:
        create_delayed_sample_effect(m, pos, 0);
        break;
    case 4:
        Effect_SpawnStandard(m, pos, 0, 0x84, 0, 0x1A193);
        break;
    case 5:
        Effect_Spawn(m, pos, 0, 0x78, 0, 0x1A193, Effect_UpdateWithRandomScale);
        break;
    case 6:
        if (o != NULL) {
            spawn_contact_style_effect_group_with_special_resources_and_mutable_position_candidate(o, (f32 *)m,
                (Vec3 *)pos, o->hitWeapon);
        }
        break;
    case 7:
        Effect_SpawnBurst72To75(o, m, pos);
        break;
    case 8:
        e = Effect_Spawn(m, pos, 0, 0x73, 0, 0x1A193, Effect_UpdateSimple);
        if (e != NULL) {
            s = (f32)(random_number(1) % 6 + 10) / 10.0f;
            e->velocity[2] = s;
            e->velocity[1] = s;
            e->velocity[0] = s;
            FIELD(e, s16, 0x23E) = 0x24;
            FIELD(e, f32, 0xEC) = 15.0f;
        }
        break;
    case 9:
        break;
    case 10:
        spawn_category_selected_effect8f_and_seeded90_cloud_candidate(o, m, pos);
        break;
    case 12:
        i = 0;
        py = &p.y;
        pz = &p.z;
        for (; i < 3; i++) {
            p.x = (pos[0] + (f32)(random_number(1) & 0x1F)) - 16.0f;
            *py = (pos[1] + (f32)(random_number(1) & 0x1F)) - 16.0f;
            *pz = (pos[2] + (f32)(random_number(1) & 0x1F)) - 16.0f;
            Effect_SpawnStandard(m, &p.x, 0, 0, -1, 0x1A193);
        }
        break;
    case 11:
        Effect_SpawnStandard(m, pos, 0, 0x2A, -1, 0x1A193);
        break;
    }
}
#endif

/* Makes one hidden effect of kind 23 for each player's character.
   Both games. */
void construct_type17_effect_for_each_fixed_actor_candidate(void) {
    Obj250L *e;
    u32 i;

    for (i = 0; i < D_0023BE14; i++) {
        e = Effect_Alloc(NULL, 0, 1);
        if (e != NULL) {
            e->active = 1;
            e->visible = 0;
            e->update = Eff_UpdatePlayerWaterSplash;
#ifdef VERSION_F2
            e->draw = func_00341EB0;
#else
            e->draw = D_00341EB0;
#endif
            e->kind = 0x17;
            e->unk4 = i;
            e->target = &gPlayers[i];
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Makes effect number id on a matrix at an offset (or at its middle) and sets its counter.
   File 1 only. */
Obj250L *Effect_SpawnWithCounter(s32 id, Mat44 *m, f32 *ofs,
                                        s32 counter) {
    f32 zero[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *p;

    if (ofs == NULL) {
        ofs = zero;
    }
    p = Effect_SpawnStandard(m, ofs, gEffectMasks[id], id, 0, 0x1A193);
    if (p != NULL) {
        p->timer0 = counter;
    }
    return p;
}

/* Tells whether a character is too busy to use an item: not in action 1, or in one of ten steps; a partner in an
   offline game is free in steps 0 to 11.
   File 2 also counts step 0xBA as busy.
   Both games. */
s32 test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(DrawObjFull *o) {
    if (o->act[0] != 1) {
        return 1;
    }
    if (o->type == 0 && is_session_offline() == 1 && o->isNpc != 0) {
        switch (o->act[1]) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0xA:
        case 0xB:
            return 0;
        default:
            return 1;
        }
    }
    switch (o->act[1]) {
    case 0x1A:
    case 0x34:
    case 0x4A:
    case 0x6D:
    case 0x74:
    case 0x81:
    case 0x98:
    case 0xA3:
    case 0xC5:
    case 0xCD:
#ifdef VERSION_F2
    case 0xBA:
#endif
        return 1;
    }
    return 0;
}

/* When the room matches, places the actor from the room data of the given kind, then stores the room id and
   refreshes the actor's room.
   Both games. */
void Actor_PlaceFromRoomData(Thing *t, s16 id, void *rec, s32 kind) {
    if (*(u16 *)VER_LABEL(D_003065AC, D_003137BC) == (u16)id) {
        switch ((u8)kind) {
        case 1:
        case 5:
            Actor_PlaceAtModelZone(t, rec, kind);
            break;
        case 2:
            Actor_PlaceFromScenarioRecord(t, rec);
            break;
        case 4:
            Zone_PlaceActorAtSide(t, rec);
            break;
        case 6:
            Actor_PlaceFromScenarioRecord(t, rec);
            break;
        }
    }
    FIELD(t, s16, 0x1E2) = id;
    refresh_single_actor_active_room_transition_candidate(t, 1);
}

#ifdef VERSION_F1
s32 test_resource_below_capacity_and_available_compatible_inventory_quantity(DrawObjFull *o, u8 slot);
ItemInfo *ItemSlot_GetInfo(u8 i);

/* Chooses the character action (reload, melee, throw, heal or weapon use) for the held item and weapon flags, starts
   it and saves the action start.
   File 1 only. */
s32 Item_SelectUseAction(DrawObjFull *o) {
    u16 wid = o->weaponKind;
    u8 slot = o->handItem;

    if (wid == 0) {
        o->act[0] = 2;
        o->act[1] = 3;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (gRoomItems[slot].count == 0) {
        switch (o->type) {
        case 1:
            if (test_resource_below_capacity_and_available_compatible_inventory_quantity(o, slot)) {
                o->act[0] = 1;
                o->act[1] = 0x3F;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            break;
        }
        if (gWeapons[(u16)o->weaponKind].flags & 0x10) {
            o->act[0] = 2;
            o->act[1] = 2;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        return 1;
    }
    if (o->character == 4) {
        if (gWeapons[wid & 0xFFFF].flags & 0x400) {
            o->act[0] = 2;
            o->act[1] = 0xD;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if (gWeapons[wid].cls == 6) {
        o->act[0] = 2;
        o->act[1] = 0xB;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (gWeapons[wid].flags & 0x40000) {
        o->act[0] = 2;
        o->act[1] = 0xC;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (gWeapons[wid].flags & 0x10) {
        o->act[0] = 2;
        o->act[1] = 2;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (ItemSlot_GetInfo(slot)->flags & 0x1000000) {
        o->act[0] = 2;
        o->act[1] = 4;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->character == 1 && (gWeapons[(u16)o->weaponKind].flags & 0x10000) && (o->flags & 0x800)) {
        o->act[0] = 2;
        o->act[1] = 0xE;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    o->act[0] = 2;
    o->act[1] = 3;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    return 1;
}
#endif

typedef struct {
    s16 a;
    s16 b;
    s32 c;
} GlobalLightPart;

typedef struct {
    s32 first;
    s32 n;
} GlobalLightGroup;

typedef struct {
    u8 unk0[8];
    GlobalLightGroup *groups;
    GlobalLightPart *parts;
    void *keys;
    u8 unk14[4];
    s32 unk18;
} GlobalLightDef;

typedef struct {
    s8 active;
    s8 visible;
    u8 unk2[6];
    u8 state;
    u8 step;
    u8 unkA[0x32 - 0xA];
    u8 group;
    u8 unk33[0x190 - 0x33];
    f32 unk190;
    f32 unk194;
    u8 unk198[0x1F4 - 0x198];
    GlobalLightDef *def;
    s32 unk1F8;
    u8 unk1FC[3];
    s8 unk1FF;
    u32 flags;
    u8 unk204[4];
    f32 col[4];
} GlobalColorFx;

#include "scene.h"
extern s32 D_003AEF70[];

void Effect_StepKeyedChannel(GlobalColorFx *p, GlobalLightDef *d, s32 ch, s32 n, s32 k);

/* Both games. */
static inline s32 S32Val7680(s32 v) {
    return v;
}

#pragma push
#pragma optimization_level 4
/* Steps the active channel group of a global scene colour effect and writes its scaled colour offsets to the global
   scene lighting state while its script mask bit is set.
   Both games. */
void SceneColorProg_TickGlobal(Obj250L *p0) {
    GlobalColorFx *p = (GlobalColorFx *)p0;
    s32 i;
    GlobalLightDef *d = p->def;
    GlobalLightPart *e;

    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 0;
        p->unk1F8 = p->def->unk18;
    case 1:
        break;
    default:
        goto end;
    }
    switch (p->step) {
    case 0:
        p->step++;
        p->col[3] = 1.0f;
        p->col[0] = 1.0f;
        p->col[1] = 1.0f;
        p->col[2] = 1.0f;
    case 1:
        break;
    default:
        goto end;
    }
    if (p->group != 0) {
        for (i = 0; i < d->groups[p->group - 1].n; i++) {
            e = &d->parts[d->groups[p->group - 1].first + S32Val7680(i)];
            Effect_StepKeyedChannel(p, d, e->c, e->b, e->a);
        }
    }
end:
    if (D_003AEF70[0] & (1 << p->unk1FF)) {
        D_00305FA0.offset1[0] = 255.0f * (p->col[0] * p->unk190);
        D_00305FA0.offset1[1] = 255.0f * (p->col[1] * p->unk190);
        D_00305FA0.offset1[2] = 255.0f * (p->col[2] * p->unk190);
        D_00305FA0.offset1[3] = 255.0f * (p->col[3] * p->unk190);
        D_00305FA0.offset2[0] = 255.0f * (p->col[0] * p->unk190);
        D_00305FA0.offset2[1] = 255.0f * (p->col[1] * p->unk190);
        D_00305FA0.offset2[2] = 255.0f * (p->col[2] * p->unk190);
        D_00305FA0.offset2[3] = 255.0f * (p->col[3] * p->unk190);
        D_00305FA0.unk310.x = p->col[0] * p->unk190;
        D_00305FA0.unk310.y = p->col[1] * p->unk190;
        D_00305FA0.unk310.z = p->col[2] * p->unk190;
        D_00305FA0.unk304.x = p->col[0] * p->unk194;
        D_00305FA0.unk304.y = p->col[1] * p->unk194;
        D_00305FA0.unk304.z = p->col[2] * p->unk194;
    } else {
        D_00305FA0.offset1[0] = 0;
        D_00305FA0.offset1[1] = 0;
        D_00305FA0.offset1[2] = 0;
        D_00305FA0.offset1[3] = 0;
        D_00305FA0.offset2[0] = 0;
        D_00305FA0.offset2[1] = 0;
        D_00305FA0.offset2[2] = 0;
        D_00305FA0.offset2[3] = 0;
        D_00305FA0.unk310.x = 0.0f;
        D_00305FA0.unk310.y = 0.0f;
        D_00305FA0.unk310.z = 0.0f;
        D_00305FA0.unk304.x = 0.0f;
        D_00305FA0.unk304.y = 0.0f;
        D_00305FA0.unk304.z = 0.0f;
    }
}
#pragma pop

#ifdef VERSION_F2
#undef D_006D67A0
extern u8 Job_EndAtOnceA[];
extern u8 Job_EndAtOnceB[];
extern u8 Job_ClearViaTableEntryF2[];
u32 D_006D67A0[3] = {
    (u32)Job_EndAtOnceA, (u32)Job_EndAtOnceB, (u32)Job_ClearViaTableEntryF2,
};
#endif
