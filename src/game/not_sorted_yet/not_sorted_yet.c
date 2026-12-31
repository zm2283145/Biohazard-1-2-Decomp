/* BOTH GAMES | game > not sorted yet > not_sorted_yet.c */
/* Not sorted yet. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "camera.h"

/* An effect's part lists (Obj250L.partIds and parts).
   match: both are reached through one pointer; the members themselves are each addressed from the effect. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} PartTab;

typedef struct {
    u8 pad0[0x34];
    s16 unk34;
} EffectPart;

typedef struct {
    u8 v;               /* 0x06: the sound it fires with */
    u8 pad[0x44 - 1];
} WeaponSoundByte;
extern WeaponSoundByte D_006E5946[];

void claim_timed_slot(s32 slot, s32 a, s32 b, s32 owner);
s32 classify_timed_claim_slot_with_explicit_owner_fallback(s32 slot, s32 owner);
void TimedText_ShowMode0WithPriority(u16 text, s32 life, s32 delay);
s32 apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate(Obj250L *e, void *part, s16 id);
void attach_contact_descriptor_from_three_banks_to_owner_packet(DrawObjFull *o, s32 a, s32 b);

extern void (*jtbl_006D4F10[])(Thing *t);
extern void (*jtbl_006D53C8[])(Thing *t);
extern void (*jtbl_006D5480[])(Thing *t);
extern void (*jtbl_006D5BD8[])(Thing *t);

void func_00548970(Thing *t);
extern f32 D_00239CBC;

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern u16 gOptionsRoom[];
extern u32 D_00387F50[];
extern DrawObjFull gPlayers[];
extern void (*D_006D52D0[])(DrawObjFull *o);
extern void (*D_006D5300[])(DrawObjFull *o);
extern u8 D_006D54C0[];
extern Vec3 gSlidingModelHome;
extern void (*D_006D65A0[])(DrawObjFull *o);
extern void (*D_006D6600[])(DrawObjFull *o);
extern s32 D_006D67C4[];
extern u8 gNetMsg[];
extern u8 D_0071A001[];
extern u8 D_0071A003[];
extern u8 D_0071A004[];
#ifdef VERSION_F2
extern void (*D_0074DE40[])(DrawObjFull *o);
extern void (*D_0074DEA0[])(DrawObjFull *o);
#endif

s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_FindItemSlot(DrawObjFull *o, u16 id);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
s32 Char_TakeMotionChange(DrawObjFull *o);
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot);
void Char_TidyItems(DrawObjFull *o);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(Job *j);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void activate_actor_animation_track_banks(DrawObjFull *o);
s32 apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(DrawObjFull *o);
void apply_x_displacement_to_bound_pose_and_linked_entity_candidate(DrawObjFull *o);
void destroy_first_matching_inventory_content(DrawObjFull *o, s32 content);
void func_001AF000(s32 kind, u8 *buf, s32 a, s32 size);
s32 Effect_Free(Obj250L *p);
void install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(u8 slot, u8 kind, s32 fn,
                                                                                      u8 player);
void integrate_slider_velocity(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 is_session_submode_1_or_2(void);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
void Effect_ReleaseParts(Obj250L *p);
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(DrawObjFull *o, s32 a);
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(DrawObjFull *o, s32 a);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */
void update_effect_subrecords_candidate(Obj250L *p);

/* A motion layer's play state (0x20 bytes from 0x1E4). */
typedef struct {
    f32 frame;          /* 0x00 */
    f32 end;            /* 0x04 */
    f32 loopStart;      /* 0x08 */
    s8 loop;            /* 0x0C */
    s8 flags;           /* 0x0D: 0x10 held */
    u8 unkE[0x20 - 0xE];
} MotLayer;
void dispatch_ce_three_motion_indexed_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_nine_motion_indexed_surface(DrawObjFull *o, f32 speed);
void Enemy_RunMotionEvents(DrawObjFull *o, f32 speed);

/* Item motions' timed events (sounds and effects at frames), by the motion (unk212) and the
   second motion (unk1F2). */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);

void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void dispatch_actor_ce_effect(DrawObjFull *o, f32 speed);

/* One channel group of a camera chunk: the channels in the mask share these keys. */
typedef struct CutEntry {
    u32 unk0;
    u32 mask;           /* 0x04: bit (5 + channel) per channel */
    u32 keyCount;       /* 0x08 */
    u32 size;           /* 0x0C: bytes to the next entry */
    CutKey keys[1];     /* 0x10 */
} CutEntry;

/* A camera chunk: the entries follow at 0x24. */
typedef struct CutChunk {
    u8 unk0[0x1C];
    u32 entryCount;     /* 0x1C */
    u32 unk20;
} CutChunk;

/* partIds and parts as one table. */
typedef struct EffectPartTable {
    s16 ids[16];
    void *parts[16];
} EffectPartTable;

/* The previous position of the target an effect follows is kept at 0x70. */
typedef struct EffectFollow {
    u8 unk0[0x70];
    Vec3 lastPos;       /* 0x70 */
} EffectFollow;
extern Obj250L *D_0023BDDC;
extern u16 D_0023A794[4];
extern u16 D_0023A798[4];
extern u8 Effect_DrawQueuedPart[];
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id);
void Effect_PushPartTowardCamera(Obj250L *o, EffectPart *e, f32 s);
Obj250L *Effect_AllocForId(s16 id);
void Effect_SelectVariant(Obj250L *p, u16 id, s16 variant);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
void Effect_InitParts();
void Effect_UpdateStandard(Obj250L *p);

extern u8 *D_0030660C[];

typedef struct {
    s32 offset;
    s32 count;
} PackEntry;

void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);
void apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(s32 mode, s32 n);

/* Shows up to two text lines of the given message at fixed screen positions. */
void display_at_most_two_indexed_resource(s32 msg, u16 color, s32 mode);

#ifndef VERSION_F2
extern u8 Job_AskAllInRoomThenSetFlags[];
extern u8 Job_AskThenPutPlayerFlag[];
extern u8 Job_AskThenSetThreeFlags[];
extern u8 Job_AskThenSwapNotices[];
extern u8 Job_AskThreeChoicesThenReply[];
extern u8 Job_EndKind20[];
extern u8 Job_GiveEventToPlayer[];
extern u8 Job_OfferClaimedChoice[];
extern u8 Job_OfferItem135Use[];
extern u8 Job_PlayModelCurvesOnCountdowns[];
extern u8 Job_ReturnPlayerFromZone[];
extern u8 Job_RollRandomScenarioChoices[];
extern u8 Job_RollRoomPairFlags[];
extern u8 Job_RunCodeMenuForTwoFlags[];
extern u8 Job_RunKind1ZoneForLocalPlayer[];
extern u8 Job_RunLiftMenu[];
extern u8 Job_SetPlayerFlagAfterRandomDelay[];
extern u8 Job_SlideTwoDoorSlots[];
extern u8 Job_SpawnEffectOnRoomPlayers[];
extern u8 Job_SpawnEffectsOnPlayer[];
extern u8 Job_SpawnShotAndEffectsFromTables[];
extern u8 Job_StandPlayerThenSetFlag[];
extern u8 Job_StepRoom18VisitGate[];
extern u8 tick_four_alphanumeric_code_menu[];
extern u8 tick_four_decimal_digit_code_menu[];
extern u8 tick_message64_then_flag60[];
extern u8 tick_message_with_optional_notification[];
extern u8 tick_record_selected_transition_channel[];
extern u8 tick_selected_player_request8_message[];
void Effect_Release();
void Job_AskThenRecoverPlayer();
void consume_inventory_content34C2(Job *j);
#endif
void Effect_InitSpinningParticle();
void Effect_UpdateScatteredFragment();
#ifdef VERSION_F2
void Effect_ReturnToPool();
void Job_RunCountdownPuzzle();
void Job_AskThenTryToOpen();
void Job_ShowCameraWithTwoSounds();
void Job_RunLetterLock();
void Job_AskThenSetFlag();
void Job_AskWhenFlag35IsUpC();
void Job_RaiseModelWithCamera();
void Job_ShowCameraForASecond();
void Job_AskWhenFlag35IsUpB();
void Job_SwapRoomModels();
void Job_HoldPlayerWithCamera();
void Job_ShowModelsTurnAndMove();
void Job_RaiseModelAsEventRuns();
void Job_ShowDoorBlowsB();
void Job_AskWhenTwoFlagsAreUp();
void Job_TurnTwoModelsUntilRoll();
void func_006E4290();
void Job_SpawnEffectListThenSound();
void func_006E4480();
void Job_ShowCameraAndPromptB();
void Job_AskWhenFlag35IsUp();
void Job_WatchDoorDamage();
void Job_RollSoundAndFlag();
void func_006E5030();
#endif

#ifdef VERSION_F2
void (*jtbl_006D5BD8[3])(Enemy *t) = {
    (void (*)(Enemy *t))Effect_InitSpinningParticle, (void (*)(Enemy *t))Effect_UpdateScatteredFragment,
    (void (*)(Enemy *t))Effect_ReturnToPool,
};

void (*D_0074DE40[24])(Character *o) = {
    (void (*)(Character *o))Job_AskThenTryToOpen, (void (*)(Character *o))Job_ShowCameraWithTwoSounds,
    (void (*)(Character *o))Job_RunLetterLock, (void (*)(Character *o))Job_AskThenSetFlag,
    (void (*)(Character *o))Job_AskWhenFlag35IsUpC, (void (*)(Character *o))Job_RaiseModelWithCamera,
    (void (*)(Character *o))Job_ShowCameraForASecond, (void (*)(Character *o))Job_AskWhenFlag35IsUpB,
    (void (*)(Character *o))Job_SwapRoomModels, (void (*)(Character *o))Job_HoldPlayerWithCamera,
    (void (*)(Character *o))Job_ShowModelsTurnAndMove, (void (*)(Character *o))Job_RunCountdownPuzzle,
    (void (*)(Character *o))Job_RaiseModelAsEventRuns, (void (*)(Character *o))Job_ShowDoorBlowsB,
    (void (*)(Character *o))Job_AskWhenTwoFlagsAreUp, (void (*)(Character *o))Job_TurnTwoModelsUntilRoll,
    (void (*)(Character *o))func_006E4290, (void (*)(Character *o))Job_SpawnEffectListThenSound,
    (void (*)(Character *o))func_006E4480, (void (*)(Character *o))Job_ShowCameraAndPromptB,
    (void (*)(Character *o))Job_AskWhenFlag35IsUp, (void (*)(Character *o))Job_WatchDoorDamage,
    (void (*)(Character *o))Job_RollSoundAndFlag, (void (*)(Character *o))func_006E5030,
};

void (*D_0074DEA0[24])(Character *o) = {
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
};
#else
void (*D_006D52D0[12])(Character *o) = {
    (void (*)(Character *o))Job_RollRoomPairFlags, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_RunCodeMenuForTwoFlags, (void (*)(Character *o))Job_AskThreeChoicesThenReply,
    (void (*)(Character *o))Job_AskAllInRoomThenSetFlags, (void (*)(Character *o))Job_SlideTwoDoorSlots,
    (void (*)(Character *o))Job_RunLiftMenu, (void (*)(Character *o))Job_SpawnShotAndEffectsFromTables,
    (void (*)(Character *o))Job_AskThenRecoverPlayer, (void (*)(Character *o))Job_AskThenSwapNotices,
    (void (*)(Character *o))Job_AskThenSetThreeFlags, (void (*)(Character *o))Job_Clear,
};

void (*D_006D5300[12])(Character *o) = {
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_SlideTwoDoorSlots, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_ReturnPlayerFromZone,
};

u8 D_006D54C0[16] = {
    0x10, 0, 0, 0, 0xFE, 2, 0xFE, 2, 0x10, 0, 0, 0, 0xFF, 2, 0xFF, 2,
};

u8 D_006D54D0[16] = {
    0x10, 0, 0, 0, 0x93, 3, 0x93, 3, 0x10, 0, 0, 0, 0x94, 3, 0x94, 3,
};

u8 D_006D54E0[16] = {
    0x10, 0, 0, 0, 0x95, 3, 0x95, 3, 0x10, 0, 0, 0, 0x96, 3, 0x96, 3,
};

u8 D_006D54F0[48] = {
    0x10, 0, 0, 0, 0x97, 3, 0x97, 3, 0, 0, 0, 0, 0, 0, 0x20, 0xC1, 0, 0, 0xA0, 0x41, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0x20, 0xC1, 0, 0, 0xC8, 0x41, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

void (*jtbl_006D5BD8[3])(Enemy *t) = {
    (void (*)(Enemy *t))Effect_InitSpinningParticle, (void (*)(Enemy *t))Effect_UpdateScatteredFragment,
    (void (*)(Enemy *t))Effect_Release,
};

void (*D_006D65A0[24])(Character *o) = {
    (void (*)(Character *o))tick_four_decimal_digit_code_menu,
    (void (*)(Character *o))tick_selected_player_request8_message, (void (*)(Character *o))Job_StandPlayerThenSetFlag,
    (void (*)(Character *o))Job_AskThenPutPlayerFlag, (void (*)(Character *o))tick_message_with_optional_notification,
    (void (*)(Character *o))Job_RollRandomScenarioChoices, (void (*)(Character *o))Job_StepRoom18VisitGate,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_OfferClaimedChoice,
    (void (*)(Character *o))tick_message64_then_flag60,
    (void (*)(Character *o))tick_record_selected_transition_channel, (void (*)(Character *o))Job_SpawnEffectsOnPlayer,
    (void (*)(Character *o))Job_SpawnEffectOnRoomPlayers, (void (*)(Character *o))Job_RunKind1ZoneForLocalPlayer,
    (void (*)(Character *o))Job_OfferItem135Use, (void (*)(Character *o))tick_four_alphanumeric_code_menu,
    (void (*)(Character *o))Job_PlayModelCurvesOnCountdowns,
    (void (*)(Character *o))Job_SetPlayerFlagAfterRandomDelay, (void (*)(Character *o))consume_inventory_content34C2,
    (void (*)(Character *o))Job_GiveEventToPlayer, (void (*)(Character *o))Job_EndKind20, NULL, NULL, NULL,
};

void (*D_006D6600[24])(Character *o) = {
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear,
    (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, (void (*)(Character *o))Job_Clear, NULL,
    NULL, NULL,
};

Vec3 D_006D7B18 = { 0.0f, 0.0f, -106.362f };

u32 D_006DC3E0[4] = {
    0x8A000010U, 0x22228222U, 0x00000010U, 0x02370237U,
};

u32 D_006DC3F0[4] = {
    0x9A000010U, 0x02239223U, 0x00000010U, 0x02360236U,
};

u32 D_006DC400[4] = {
    0x00000010U, 0x00F700F7U, 0x00000010U, 0x00F800F8U,
};

u8 D_006FBAD0[16] = {
    0x10, 0, 0, 0, 0xDD, 2, 0xDD, 2, 0x10, 0, 0, 0, 0xDE, 2, 0xDE, 2,
};

u8 D_006FBAE0[80] = {
    0x10, 0, 0, 0, 0xE1, 2, 0xE1, 2, 0, 0x78, 0xA6, 0x45, 0, 0x40, 0x67, 0xC5, 0, 0xAC, 0x0F, 0x46, 0, 0, 0, 0, 0,
    0xB8, 0x92, 0x45, 0, 0, 0x61, 0xC5, 0, 0x30, 0x0A, 0x46, 0, 0, 0, 0, 0, 0xB8, 0x92, 0x45, 0, 0, 0x61, 0xC5, 0,
    0x30, 0x0A, 0x46, 0, 0, 0, 0, 0, 0x80, 0x8A, 0x45, 0, 0, 0x61, 0xC5, 0, 0xB4, 8, 0x46, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0,
};
#endif

#ifndef VERSION_F2
extern u8 Effect_FreePartsAndSlotD[];
void Effect_StartColourParticle();
void integrate_local_effect_motion();
void tick_effect_fade_after_delay(Obj250L *p);
#endif
extern u8 Effect_UpdateRoomMotionTrack[];
void func_005488D0(Enemy *t);
#ifdef VERSION_F2
extern u8 Effect_FreePartsAndSlotCF2[];
void Eff_StepSpinShrinkFade();
void Effect_FreePartsAndSlotBF2();
void Effect_UpdateSpinParticle();
#endif

#ifdef VERSION_F2
void (*jtbl_006D5480[4])(Enemy *t) = {
    (void (*)(Enemy *t))func_005488D0, (void (*)(Enemy *t))func_00548970,
    (void (*)(Enemy *t))Effect_UpdateRoomMotionTrack, (void (*)(Enemy *t))Effect_FreePartsAndSlotCF2,
};

void (*jtbl_006D53C8[4])(Enemy *t) = {
    (void (*)(Enemy *t))Eff_StepSpinShrinkFade, (void (*)(Enemy *t))Effect_UpdateSpinParticle,
    (void (*)(Enemy *t))Effect_FreePartsAndSlotBF2, NULL,
};
#else
void (*jtbl_006D4F10[4])(Enemy *t) = {
    (void (*)(Enemy *t))Effect_StartColourParticle, (void (*)(Enemy *t))integrate_local_effect_motion,
    (void (*)(Enemy *t))tick_effect_fade_after_delay, NULL,
};

void (*jtbl_006D5480[4])(Enemy *t) = {
    (void (*)(Enemy *t))func_005488D0, (void (*)(Enemy *t))func_00548970,
    (void (*)(Enemy *t))Effect_UpdateRoomMotionTrack, (void (*)(Enemy *t))Effect_FreePartsAndSlotD,
};
#endif

/* match: the original builds the "no tags left" test as a value before branching on it.
   File 1 only. */
static inline s32 NoTagsLeft(s32 tags) {
    return !(tags != 0);
}

typedef struct {
    u8 kind;            /* 0x00 */
    u8 flags;           /* 0x01: 1 ..., 2 ..., 4 ..., 8 a blink, 0x10 its own matrix */
    u8 mtx;             /* 0x02: the room matrix it follows */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 blink[2];        /* 0x05 */
    u8 unk7;            /* 0x07 */
    u16 unk8;           /* 0x08 */
    u16 unkA;           /* 0x0A */
    u8 unkC[0x1C - 0xC];
    s32 unk1C;          /* 0x1C */
    f32 unk20[2];       /* 0x20 */
    f32 range[2];       /* 0x28: (flag 0x20) its fade by distance (camera_halfspace_ramp) */
} RoomLight;            /* 0x30 */

typedef struct {
    u8 kind;            /* 0x0: 0xFF none; 0x80 a light of its own */
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} RoomFx;               /* 0x8 */

typedef struct {
    u8 unk0[2];
    s16 unk2;           /* 0x2 */
    f32 unk4[2];        /* 0x4 */
} RoomFx2;              /* 0xC */

/* A light effect as instantiate_scene_render_program_work sets it up (an Obj250L). */
typedef struct {
    s16 a;
    s16 b;
    s32 c;
} LightPart;

typedef struct {
    s32 first;
    s32 n;
} LightGroup;

typedef struct {
    s16 a;
    s16 b;              /* 0x2: (the last of a run) its frames */
} LightKey;

typedef struct {
    u8 unk0[8];
    LightGroup *groups; /* 0x08 */
    LightPart *parts;   /* 0x0C */
    LightKey *keys;     /* 0x10 */
    u8 unk14[0x18 - 0x14];
    s32 unk18;          /* 0x18 */
} LightDef;

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 unk2[2];
    u8 unk4;
    u8 index;           /* 0x005: its number among the room's lights */
    u8 unk6[2];
    u8 state;           /* 0x008 */
    u8 step;            /* 0x009 */
    u8 unkA[2];
    s16 timer;          /* 0x00C: the blink's */
    s16 period;         /* 0x00E */
    s16 blinkA;         /* 0x010 */
    s16 blinkB;         /* 0x012 */
    void *update;       /* 0x014 */
    void *draw;         /* 0x018 */
    u8 unk1C[0x24 - 0x1C];
    RoomLight *light;   /* 0x024 */
    u8 unk28[0x30 - 0x28];
    u8 mtxId;           /* 0x030 */
    u8 unk31;
    u8 group;           /* 0x032: its group in def + 1 (0: none) */
    u8 unk33[5];
    f32 pos[3];         /* 0x038 */
    f32 ofs[3];         /* 0x044 */
    Mat44 own;          /* 0x050 */
    s16 rot[3];         /* 0x090 */
    u8 unk96[0xB4 - 0x96];
    f32 scale[3];       /* 0x0B4 */
    f32 unkC0[3];       /* 0x0C0 */
    u8 unkCC[0xF0 - 0xCC];
    s16 frames[0x12];   /* 0x0F0: per channel (Effect_StepKeyedChannel) */
    u8 unk114[0x130 - 0x114];
    f32 stepA;          /* 0x130 */
    f32 stepB;          /* 0x134 */
    u8 countA;          /* 0x138 */
    u8 countB;          /* 0x139 */
    s8 blink;           /* 0x13A */
    u8 unk13B[0x18C - 0x13B];
    s32 delay;          /* 0x18C */
    u8 unk190[0x198 - 0x190];
    f32 unk198;         /* 0x198 */
    f32 unk19C;         /* 0x19C */
    u8 unk1A0[0x1F0 - 0x1A0];
    Mat44 *mtx;         /* 0x1F0 */
    LightDef *def;      /* 0x1F4 */
    s32 unk1F8;         /* 0x1F8 */
    u8 unk1FC[4];
    u32 flags;          /* 0x200 */
    u8 unk204[4];
    f32 col[4];         /* 0x208 */
    f32 unk218;         /* 0x218 */
    f32 unk21C;         /* 0x21C */
    f32 unk220;         /* 0x220 */
    f32 unk224;         /* 0x224 */
    f32 unk228;         /* 0x228 */
    f32 unk22C;         /* 0x22C */
    f32 unk230;         /* 0x230 */
    s32 unk234;         /* 0x234 */
    s16 kind;           /* 0x238 */
    s16 unk23A;         /* 0x23A: 1 ..., 0x10 its own matrix at the camera */
    s16 unk23C;         /* 0x23C */
    s16 unk23E;         /* 0x23E */
} LightFx;

extern RoomLight D_00363310[];
extern s32 D_003639A0[];        /* [0]: lights */
extern RoomFx D_00363910[];
extern s32 D_0036399C[];
extern u8 D_00389750[];
extern u8 gMaterials[][0x4C];
extern RoomFx2 D_003632F0[];
extern s32 D_003639A4[];
extern s8 D_0048BF88[];

void tick_scene_render_program_channels_atlas(Obj250L *p);
Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where);
void instantiate_scene_render_program_work(s32 i);
Obj250L *Effect_SpawnWithOwner(Obj250L *at, void *update, u8 list, s8 where);
void func_00547530(Obj250L *p);
void EffectMovie_Request(s32 a);
void SceneColorProg_TickGlobal(Obj250L *p);
void Effect_ShowFromMask(Obj250L *p);
void Effect_StepKeyedChannel(LightFx *p, LightDef *d, s32 ch, s32 n, s32 k);
void func_00347040(f32 x, f32 y, f32 *v, f32 *a, f32 *b);
f32 camera_halfspace_ramp(f32 near, f32 far, f32 *pos);
void add_matrix_translation_xyz(f32 x, f32 y, f32 z, f32 *m);
extern u8 func_00341EB0[];      /* the things' draw function (File 2 has it at another address) */

/* i read through this goes second in first + i (as in the original).
   Both games. */
static inline s32 S32Val(s32 v) {
    return v;
}
/* GAME.BIN: showing lines of text. The names are from Monster Hunter's sound code, which compiles to the same bytes;
   here str_play_sub (a_more7.c) shows one or two lines of text.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/sys/adxs03.c. */

void str_play_sub(int ch, int file, int vol, int pause);
void initialize_scene_texture_frame_workers(void);
void instantiate_scene_global_color_program(void);

/* Moves an effect's parts one step of their program on, at the place its followed matrix gives; the frame count
   restarts when it runs out.
   File 1 only. */
void func_005426E0(Obj250L *e) {
    PartTab *t;
    s32 i;
    s32 id;

    e->mtxCopy = *e->mtx;
    flvecApplyMat33(e->ofs, (f32 *)&e->unkC0[0xD8 - 0xC0], (f32 *)e->mtx);
    if (e->timer1 < 0) {
        e->timer1 = e->unk240;
        e->timer2 = 0;
    }
    t = (PartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        id = t->ids[i];
        e->unkF4[i] = apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate(
            e, t->parts[i], id);
    }
    e->timer1 -= 2;
    e->timer2 += 2;
}

/* Runs the handler for the actor's action from jtbl_006D4F10.
   File 1 only. */
void func_00542D00(Thing *t) {
    jtbl_006D4F10[t->act[0]](t);
}

/* Updates an effect, waits out its delay, then fades it out and frees it.
   File 1 only. */
void tick_effect_fade_after_delay(Obj250L *p) {
    f32 fade;
    s16 delay;

    update_effect_subrecords_candidate(p);
    delay = p->timer3 - 1;
    p->timer3 = delay;
    if (delay < 0) {
        fade = FIELD(p, f32, 0x214) - FIELD(p, f32, 0xF0);
        FIELD(p, f32, 0x214) = fade;
        if (fade < 0.0f) {
            Effect_ReleaseParts(p);
            Effect_Free(p);
        }
    }
}

/* As func_005426E0, staying where it is and turning each part by the effect's unk9C.
   File 1 only. */
/* match: s32 local for the s16 part id (loaded before the part pointer), declaration order from perm2. */
void update_effect_subrecords_candidate(Obj250L *e) {
    PartTab *t;
    s32 id;
    EffectPart *p;
    s32 i;

    if (e->timer1 < 0) {
        e->timer1 = e->unk240;
        e->timer2 = 0;
    }
    t = (PartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        id = t->ids[i];
        p = t->parts[i];
        e->unkF4[i] = apply_joint_effect_piece_program_rgb_transform_and_optional_camera_offset_candidate(e, p, id);
        p->unk34 += e->unk9C;
    }
    e->timer1 -= 2;
    e->timer2 += 2;
}

/* Returns 0.
   File 1 only. */
static s32 optional_handler_zero_stub_a(void *a, void *b) {
    return 0;
}

/* Returns 0.
   File 1 only. */
static s32 optional_handler_zero_stub_b(void *a, void *b) {
    return 0;
}

/* Runs the optional handler stub chosen by y (0: a, 1: b) when x is 0; both stubs do nothing and return 0.
   match: the stubs are static and take the two pointers, so the dispatcher keeps them live and masks y in its own register.
   File 1 only. */
s32 dispatch_optional_zero_stubs(void *a, void *b, u8 x, u8 y) {
    s32 r = 0;

    if (y == 0) {
        switch (x) {
        case 0:
            r = optional_handler_zero_stub_a(a, b);
            break;
        }
    }
    if (y == 1) {
        switch (x) {
        case 0:
            r = optional_handler_zero_stub_b(a, b);
            break;
        }
    }
    return r;
}

/* Before the motions advance: characters' and things' own step.
   Both games. */
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed) {
    if (o->type == 0 || o->type == 1) {
        dispatch_actor_ce_effect(o, speed);
    } else if (o->type == 2) {
        Enemy_RunMotionEvents(o, speed);
    }
}

/* Whether layer's motion passes frame in this step of speed (twice as fast when Options.unkC
   is 1), wrapping at the loop.
   Both games. */
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed) {
    MotLayer *l = (MotLayer *)((u8 *)o + layer * 0x20 + 0x1E4);

    if (l->flags & 0x10) {
        return 0;
    }
    if (gOptions.halfRate == 1) {
        speed *= 2.0f;
    }
    if (l->loop != 0) {
        if (l->end < l->frame + speed) {
            if (!(frame < l->frame) && frame <= l->end) {
                return 1;
            }
            if (!(frame < l->loopStart) && frame < l->loopStart + (l->frame + speed - l->end)) {
                return 1;
            }
        } else if (!(frame < l->frame) && frame < l->frame + speed) {
            return 1;
        }
    } else if (!(frame < l->frame) && frame < l->frame + speed) {
        return 1;
    }
    return 0;
}

/* Empty function.
   File 1 only. */
void effect_family_noop(void) {
}

/* Update of an effect that follows the first live effect whose type matches D_0023A794[unk4]; while the target is
   below height 0x45D it plays sound 0x2E or 0x2F (at random) at the target's world position every 60 frames.
   File 1 only. */
void update_periodic_sound_effect(Obj250L *p) {
    Obj250L *target;
    f32 pos[3];

    switch (p->act[0]) {
    case 0:
        for (target = D_0023BDDC; target != NULL; target = target->next) {
            if (target->active != 0 && target->unk30 == D_0023A794[p->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            p->act[0] = 2;
            break;
        }
        p->target = target;
        p->timer0 = 0;
        p->act[0]++;
    case 1:
        target = p->target;
        flmatGetTrans(pos, (f32 *)target->mtx);
        pos[0] += target->pos.x;
        pos[1] += target->pos.y;
        pos[2] += target->pos.z;
        if (p->timer0 == 0) {
            if (pos[1] < (f32)0x45D) {
                if (random_number(1) & 1) {
                    request_bank2_sound_remapped(pos, 0x2E);
                } else {
                    request_bank2_sound_remapped(pos, 0x2F);
                }
                p->timer0 = 0x3C;
            }
        } else {
            p->timer0--;
        }
        break;
    case 2:
        Task_Free(p);
        break;
    }
}

/* Update of an effect that follows the first live effect whose type matches D_0023A798[unk4]; plays sound 0x72 at
   the target's world position when the target crosses z = 0 going positive.
   File 1 only. */
void update_z_crossing_sound_effect(Obj250L *p) {
    Obj250L *target;
    f32 pos[3];

    switch (p->act[0]) {
    case 0:
        for (target = D_0023BDDC; target != NULL; target = target->next) {
            if (target->active != 0 && target->unk30 == D_0023A798[p->unk4]) {
                break;
            }
        }
        if (target == NULL) {
            p->act[0] = 2;
            break;
        }
        p->target = target;
        p->act[0]++;
        ((EffectFollow *)p)->lastPos = target->pos;
    case 1:
        target = p->target;
        flmatGetTrans(pos, (f32 *)target->mtx);
        pos[0] += target->pos.x;
        pos[1] += target->pos.y;
        pos[2] += target->pos.z;
        if (target->pos.z > 0.0f && ((EffectFollow *)p)->lastPos.z <= 0.0f) {
            request_bank2_sound_remapped(pos, 0x72);
        }
        ((EffectFollow *)p)->lastPos = target->pos;
        break;
    case 2:
        Task_Free(p);
        break;
    }
}

/* Runs the callback for the actor's class: one table when the game is idle and the actor is flagged, another
   otherwise.
   File 1 only. */
void dispatch_work_class_callback_through(DrawObjFull *o) {
    if (is_session_offline() == 1 && o->unkF4[0xC] != 0) {
        D_006D5300[o->type](o);
    } else {
        D_006D52D0[o->type](o);
    }
}

/* Rewrites the colour tags of a message so that the selected choice shows in one colour and the others in another.
   The message's first 64 bytes are searched.
   File 1 only. */
void patch_selected_color_markup(s32 msg, s32 sel, s32 tags) {
    s32 left = 0x40;
    u8 *pack = D_0030660C[0];
    s32 seen = 0;
    PackEntry *table = (PackEntry *)(pack + 4);
    PackEntry *e;
    s8 *p;

    if (table->offset != 0) {
        /* match: built in two steps for the original's operand order. */
        e = (PackEntry *)(msg * sizeof(PackEntry));
        e = (PackEntry *)((s32)e + (s32)table);
        if (e->count != 0) {
            p = (s8 *)(pack + *(s32 *)(pack + e->offset + 4));
            for (; !NoTagsLeft(tags) && left-- != 0; p++) {
                if (p[0] == '<' && p[1] == 'c' && p[3] == '>') {
                    if (sel == seen++) {
                        p[2] = '1';
                    } else {
                        p[2] = '7';
                    }
                    tags--;
                }
            }
        }
    }
}

/* Sets up the light effect for room light i.
   Both games. */
void instantiate_scene_render_program_work(s32 i) {
    LightFx *p;
    RoomLight *l;
    s32 k;
    u8 *blink;

    if (D_003639A0[0] == 0) {
        return;
    }
    if (i > D_003639A0[0]) {
        return;
    }
    l = &D_00363310[i];
    if ((p = (LightFx *)Effect_Alloc(NULL, 1, 0)) == NULL) {
        return;
    }
    p->active = 1;
    p->update = tick_scene_render_program_channels_atlas;
    p->unk4 = 0;
    p->draw = func_00341EB0;
    p->ofs[0] = 0;
    p->ofs[1] = 0;
    p->ofs[2] = 0;
    p->timer = 0;
    p->period = 0;
    p->blinkA = 0;
    for (k = 0; k < 32; k++) {
        ((s16 *)p->frames)[k] = 0;
    }
    p->flags = 0xC3D3;
    if (l->flags & 1) {
        p->flags |= 0x800;
        if (l->flags & 2) {
            p->flags |= 0x1000;
        }
    }
    p->unk23A = 0;
    p->unk228 = 0;
    p->unk22C = 0;
    if (l->flags & 4) {
        p->unk23A = 1;
    }
    if (l->flags & 0x10) {
        p->unk23A = 0x10;
    }
    /* match: the original sets the flag through its address, formed before the test. */
    blink = (u8 *)&p->blink;
    *blink = 0;
    if (l->flags & 8) {
        p->stepA = 1.0f / l->blink[0];
        p->stepB = 1.0f / l->blink[1];
        p->countA = l->blink[0];
        p->countB = l->blink[1];
        *blink = 1;
        p->delay = l->unk1C;
        p->timer = l->unk7;
        p->period = l->unk7;
    }
    p->blinkA = 0;
    p->blinkB = 0;
    p->group = l->unk3 + 1;
    p->mtxId = l->mtx;
    p->kind = l->kind;
    p->unk23C = l->unk8;
    p->unk23E = l->unkA;
    p->def = (LightDef *)D_0036397C;
    p->unk198 = l->unk20[0];
    p->unk19C = l->unk20[1];
    p->light = l;
    if (!(p->unk23A & 0x10)) {
        p->mtx = (Mat44 *)(*(u8 **)((u8 *)&gOptions + VER(0x68, 0x78)) + (p->mtxId << 6));
    } else {
        flmatInit((f32 *)&p->own);
        p->mtx = &p->own;
        p->flags |= 0x10000;
    }
    p->index = i;
}

/* Starts the scene's texture, colour and render program workers.
   Both games. */
void initialize_scene_texture_color_and_render_program_workers_candidate(void) {
    s32 i;

    initialize_scene_texture_frame_workers();
    instantiate_scene_global_color_program();
    for (i = 0; i < D_003639A0[0]; i++) {
        instantiate_scene_render_program_work(i);
    }
    if (D_0023BB98 == 1 || D_0023BB94 != 0) {
        gScriptGlobalMask[0] = -1;
    }
}

/* Creates a render work item for each texture animation record of the scene, and hooks up the texture of the first
   plain one.
   Both games. */
void initialize_scene_texture_frame_workers(void) {
    s32 i;
    RoomFx *f;
    Obj250L *p;
    s32 done = 0;
    u16 tex;
    u8 *e;

    for (i = 0, f = D_00363910; i < D_0036399C[0]; i++, f++) {
        if (f->kind == 0xFF) {
            continue;
        }
        if (f->kind & 0x80) {
            if ((p = Effect_SpawnWithOwner(NULL, func_00547530, 0, 1)) != NULL) {
                u8 *q = (u8 *)p;

                q[0x13B] = f->kind & 0x7F;
                q[0x13F] = q[0x13D] = f->unk1;
                q[0x13E] = f->unk2;
                q[0x13C] = f->unk3;
                p->timer2 = f->unk4;
            }
        } else {
            EffectMovie_Request(1);
            if (done == 0) {
                tex = *(u16 *)(D_00389750 + 0x502C + f->kind * 2);
                e = gMaterials[tex];
                *(s32 *)(e + 0x44) = rescache_lookup_current(0xFF0);
                done++;
            }
        }
    }
}

/* Creates a render work item for each global colour record of the scene and fills in its start values.
   Both games. */
void instantiate_scene_global_color_program(void) {
    s32 i;
    RoomFx2 *f;
    Obj250L *p;
    s32 k;

    for (i = 0, f = D_003632F0; i < D_003639A4[0]; i++, f++) {
        p = Effect_SpawnWithOwner(NULL, SceneColorProg_TickGlobal, 0, 1);
        if (p != NULL) {
            u8 *q = (u8 *)p;

            p->active = 1;
            p->visible = 0;
            p->timer0 = 0;
            p->timer1 = 0;
            p->timer2 = 0;
            p->unk1FF = i;
            for (k = 0; k < 32; k++) {
                ((s16 *)(q + 0xF0))[k] = 0;
            }
            q[0x32] = f->unk2 + 1;
            p->unk1F4 = D_0036397C;
            *(f32 *)(q + 0x190) = f->unk4[0];
            *(f32 *)(q + 0x194) = f->unk4[1];
        }
    }
}

#pragma push

#pragma optimization_level 4

/* Both games. */
void tick_scene_render_program_channels_atlas(Obj250L *p0) {
    LightFx *p = (LightFx *)p0;
    s32 *dl;
    s32 i;
    LightDef *d = p->def;
    RoomLight *l;
    LightPart *e;
    f32 f;
    f32 a;
    f32 b;
    f32 v[3];
    f32 w[3];
    Mat44 m;

    if ((gScriptGlobalMask[0] & (1 << p->mtxId)) || D_0048BF88[0] != 0) {
        p->active = p->visible = 1;
    } else {
        p->active = p->visible = 0;
    }
    if (p->active == 0) {
        return;
    }
    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 0;
        p->flags |= 0x8000;
        p->unk1F8 = p->def->unk18;
    case 1:
        break;
    default:
        goto end;
    }
    switch (p->step) {
    case 0:
        p->visible = 1;
        p->step++;
        p->pos[0] = p->ofs[0];
        p->pos[1] = p->ofs[1];
        p->pos[2] = p->ofs[2];
        p->scale[0] = 1.0f;
        p->scale[1] = 1.0f;
        p->scale[2] = 1.0f;
        p->rot[0] = 0;
        p->rot[1] = 0;
        p->rot[2] = 0;
        p->unk234 = 0;
        p->col[3] = 1.0f;
        p->col[0] = 1.0f;
        p->col[1] = 1.0f;
        p->col[2] = 1.0f;
        p->unk21C = 0.0f;
        p->unk218 = 0.0f;
        p->unk220 = 1.0f;
        p->unk224 = 1.0f;
        p->unkC0[0] = 0.0f;
        p->unkC0[1] = 0.0f;
        p->unkC0[2] = 0.0f;
        p->unk230 = 0.0f;
    case 1:
        break;
    default:
        goto end;
    }
    if (p->group != 0) {
        for (i = 0; i < d->groups[p->group - 1].n; i++) {
            e = &d->parts[d->groups[p->group - 1].first + S32Val(i)];
            Effect_StepKeyedChannel(p, d, e->c, e->b, e->a);
        }
    }
    p->col[3] *= p->unk198;
    p->col[0] *= p->unk19C;
    p->col[1] *= p->unk19C;
    p->col[2] *= p->unk19C;
    if (p->unk23A & 1) {
        v[2] = 0.0f;
        v[1] = 0.0f;
        v[0] = 0.0f;
        if (p->mtx != NULL) {
            flmatGetTrans(v, (f32 *)p->mtx);
        }
        v[0] += p->pos[0];
        v[1] += p->pos[1];
        v[2] += p->pos[2];
        func_00347040(p->unk23C / 16.0f, p->unk23E / 16.0f, v, &a, &b);
        p->unk228 = a;
        p->unk22C = b;
    }
    if (p->unk23A & 0x10) {
        p->pos[0] = 0.0f;
        p->pos[1] = 0.0f;
        p->pos[2] = 0.0f;
        flmatSetTrans((f32 *)&p->own, gCameraPos[0], gCameraPos[1], gCameraPos[2]);
    }
    if (p->blink != 0) {
        if (*(dl = &p->delay) != 0) {
            (*dl)--;
            goto end;
        }
        if (p->timer <= 0) {
            p->timer = p->period;
            if (++p->blinkA >= p->countA) {
                p->unk228 = 0.0f;
                p->blinkA = 0;
                if (++p->blinkB >= p->countB) {
                    p->unk22C = 0.0f;
                    p->blinkB = 0;
                } else {
                    p->unk22C += p->stepB;
                }
            } else {
                p->unk228 += p->stepA;
            }
        }
        p->timer--;
    }
    l = p->light;
    if (l->flags & 0x20) {
        if (p->mtx != NULL) {
            flmatCopy((f32 *)&m, (f32 *)p->mtx);
            add_matrix_translation_xyz(p->pos[0], p->pos[1], p->pos[2], (f32 *)&m);
            w[0] = m.m[3][0];
            w[1] = m.m[3][1];
            w[2] = m.m[3][2];
        } else {
            w[0] = p->pos[0];
            w[1] = p->pos[1];
            w[2] = p->pos[2];
        }
        f = camera_halfspace_ramp(l->range[0], l->range[1], w);
        if (!f) {
            p->visible = 0;
            return;
        }
        p->visible = 1;
        p->col[3] *= f;
    }
end:
    Effect_ShowFromMask(p0);
}

#pragma pop

/* Runs the handler for the actor's action from jtbl_006D53C8.
   Both games. */
void func_00547F30(Thing *t) {
    jtbl_006D53C8[t->act[0]](t);
}

/* Runs the handler for the actor's action from jtbl_006D5480.
   Both games. */
void func_005488B0(Thing *t) {
    jtbl_006D5480[t->act[0]](t);
}

/* Starts the thing hidden in action 1, shrinks its value at 0xA8 by its number, seeds its random value and runs its
   first step.
   Both games. */
void func_005488D0(Thing *t) {
    t->act[0] = 1;
    t->act[1] = 0;
    t->act[2] = 0;
    t->visible = 0;
    t->forward[0] *= 1.0f - D_00239CBC * (f32)(u32)t->unk5;
    FIELD(t, s32, 0x234) = random_number(1);
    func_00548970(t);
}

/* Puts the actor in action 1, substate 0xD7 and starts its random counters.
   Both games. */
void enter_actor_action_one_d7(DrawObjFull *o) {
    o->unkCDD = 0x7F;
    set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate(o, 1);
    o->timer0 = 0x3C;
    ENTER_ACTION_ONE(o, 0xD7);
    Char_SaveStart(o);
}

/* Counts down a vibration timer and puts the actor in action 1, substate 0xD8 when its metric changes; returns 0.
   Both games. */
s32 tick_actor_cdd_metric_and_enter_d8(DrawObjFull *o) {
    u8 metric = o->unkCDD;

    if (o->timer0 != 0) {
        o->timer0--;
    } else {
        request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
        o->timer0 = 0x3C;
    }
    if (metric != reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o)) {
        ENTER_ACTION_ONE(o, 0xD8);
        Char_SaveStart(o);
    }
    return 0;
}

/* Counts down a vibration timer and, once the metric has run out and a flag is set, clears a player flag and puts
   the actor in substate 0xD9; returns 0.
   Both games. */
s32 tick_actor_cdd_metric_and_enter_d9(DrawObjFull *o) {
    if (o->timer0 != 0) {
        o->timer0--;
    } else {
        request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate(o, 6);
        o->timer0 = 0x3C;
    }
    if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
        if (o->motionTracks[0].event & 0x40) {
            PlayerFlag_Put(0xF, 0, o->kind);
            ENTER_ACTION_ONE(o, 0xD9);
            Char_SaveStart(o);
        }
    }
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_0054E960(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_0054E970(void) {
    return 0;
}

/* Returns 0.
   File 1 only. */
s32 func_0054E980(void) {
    return 0;
}

/* As play_action2a_descriptor709268, for action 0x25 and the motion D_006D54C0.
   File 1 only. */
void actor_motion02fe_phase_sequence(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D54C0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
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
}

extern u8 D_006D54C8[];
extern f32 D_00239D30;          /* 2 pi */
extern f32 D_239D30;
extern f32 D_0239D30;
extern f32 kTwoPiWalk67;
extern f32 D_00239CB0;          /* 2 pi, the copy File 2 reads here */
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
extern f32 D_2491B4;
#else
#define D_2491B4 D_00239CB0
#endif
s32 Char_StepToDoorSpot(DrawObjFull *o, s32 a);
void flCalcTransVelocity(f32 from, f32 to, f32 *out, void *root);
void interpolate_position_smooth(f32 *out, f32 *from, f32 *to, f32 elapsed, f32 total);
void Angle_Ease(s16 *h, const s16 *from, const s16 *to, f32 t, f32 n);

/* Action 0x25 at a door spot: (0) walks to its stand spot (unless within 40), (1) plays motion D_006D54C8, raises
   its event flag (unkAD6, below 0x200: ours, or anyone's offline) and works out where the motion's root travel of 20
   frames, turned to its heading, will take it, (2) slides there and turns to that heading over 20 frames (10 at
   half rate) while the motion plays, (3) stands.
   match: the second and third offsets are read through byte offsets from v, which loads them before the spot.
   File 2 blends the slide motion in from 16 frames back for character type 2 and 8 for the others.
   Both games. */
void Char_WalkToSpotThenSlideWithMotion(DrawObjFull *o) {
    f32 v[3];
    s32 n;
    f32 nf;

    o->moveFlags |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x25;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0x10;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
#ifdef VERSION_F2
        /* File 2 blends in from 16 frames back for character type 2 (byte 0xBB2), 8 for the others */
        Char_StartMotionRef(o, D_006D54C8, 0.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f);
#else
        Char_StartMotionRef(o, D_006D54C8, 0.0f, 10.0f);
#endif
        if (*(u16 *)o->unkAD6 < 0x200 && (o->kind == gGame.playerNo || is_session_offline() == 1)) {
            EvFlag_PutAsOurs(*(u16 *)o->unkAD6, 1);
        }
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, *(void **)((u8 *)o->model + 0x824));
        flvecRotY(v, VER_LABEL(D_239D30, D_2491B4) * (f32)(s32)(u16)o->moveHeading / 65536.0f); /* File 2 reads the other copy of 2 pi */
        o->moveStart[0] += v[0];
        o->moveStart[1] += *(f32 *)((u8 *)v + 4);
        o->moveStart[2] += *(f32 *)((u8 *)v + 8);
        break;
    case 2:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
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
}

extern u32 D_006DC3F0[4];

/* Action 0x3B or 0x14 at a door spot (motion kind 0xB): (0) walks to its stand spot (unless within 40), (1) plays the
   door motion for the action, works out where the motion's root travel of 20 frames, turned to its heading, will take
   it, (2) slides there and turns to that heading over 20 frames (10 at half rate) while the motion plays, (0xFF)
   stands.
   File 1 only. */
void Char_WalkToSpotThenSlideWithDoorMotion(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0xF;
    o->status |= 0x800000;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->motionPassed = 0;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            or_primary_animation_track_flags_82(o);
            if (o->flags & 2) {
                switch (o->act[1]) {
                case 0x14:
                    Char_StartMotionRef(o, D_006DC3F0, 0.0f, 10.0f);
                    break;
                case 0x3B:
                    Char_StartMotionRef(o, (u8 *)D_006DC3F0 + 8, 0.0f, 10.0f);
                    break;
                }
            }
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0xB;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[1]) {
        case 0x14:
            Char_StartMotionRef(o, D_006DC3F0, 0.0f, 10.0f);
            break;
        case 0x3B:
            Char_StartMotionRef(o, (u8 *)D_006DC3F0 + 8, 0.0f, 10.0f);
            break;
        }
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, *(void **)((u8 *)o->model + 0x824));
        flvecRotY(v, D_0239D30 * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        o->standPos[0] = o->moveStart[0] + v[0];
        o->standPos[1] = o->moveStart[1] + v[1];
        o->standPos[2] = o->moveStart[2] + v[2];
        break;
    case 2:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->standPos, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
                o->rot[1] = o->moveHeading;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_animation_track_flags_82(o);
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
}

extern u32 D_006DC3E0[4];

/* Action 0x13 or 0x47 at a door spot, like Char_WalkToSpotThenSlideWithDoorMotion: (0) walks to its stand spot
   (unless within 40), (1) plays the door motion for the action and works out where its root travel will take it,
   (2) slides there over 20 frames (10 at half rate) while the motion plays; for 0x47, passing frame 250 moves on to
   (3), where it keeps playing with unk31[1] set; (0xFF) stands. For 0x47 unk31[1] is left alone until then.
   File 1 only. */
void Char_WalkToSpotThenSlideForActions13And47(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0xF;
    o->status |= 0x800000;
    if (o->act[1] != 0x47) {
        o->unk31[1] = 0xFF;
    }
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0xB;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->motionPassed = 0;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            or_primary_animation_track_flags_82(o);
            if (o->flags & 2) {
                switch (o->act[1]) {
                case 0x13:
                    Char_StartMotionRef(o, D_006DC3E0, 0.0f, 10.0f);
                    break;
                case 0x47:
                    Char_StartMotionRef(o, (u8 *)D_006DC3E0 + 8, 0.0f, 10.0f);
                    break;
                }
            }
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 0xB;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[1]) {
        case 0x13:
            Char_StartMotionRef(o, D_006DC3E0, 0.0f, 10.0f);
            break;
        case 0x47:
            Char_StartMotionRef(o, (u8 *)D_006DC3E0 + 8, 0.0f, 10.0f);
            break;
        }
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, *(void **)((u8 *)o->model + 0x824));
        flvecRotY(v, D_0239D30 * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        o->standPos[0] = o->moveStart[0] + v[0];
        o->standPos[1] = o->moveStart[1] + v[1];
        o->standPos[2] = o->moveStart[2] + v[2];
        break;
    case 2:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->standPos, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
                o->rot[1] = o->moveHeading;
            }
        }
        if (o->act[1] == 0x47 && animation_event_crosses_frame_candidate_00543460(o, 0, 250.0f, 1.0f)) {
            o->act[2]++;
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 3:
        o->unk31[1] = 0xFF;
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        or_primary_animation_track_flags_82(o);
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
}

typedef struct {
    u8 v;
    u8 pad[0x60 - 1];
} SetSlotByte;
extern SetSlotByte D_0071A031[];    /* an enemy set slot's thing */
extern Thing gEnemyPool[50];
extern u32 D_006DC400[4];
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *o);
s16 func_00346C50(f32 *from, f32 *to);

/* Being knocked down (motion kind 0x28): (0-2) falls with the motion for its condition, unless already lying in
   0x1043 or 0x1044, and then lies in 0x1043; (10) reports who knocked it down when it is ours and lies face up
   (0x1043) or face down (0x1044) by the side its waist is on, (11) for 60 frames (30 at half rate), (13) gets up the
   same way, turning round when face down, (0xFF) stands.
   File 1 only. */
void Char_FallDownLieAndGetUp(DrawObjFull *o) {
    Thing *e;

    o->moveFlags |= 0x18;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 10;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->motionKind = 0x28;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->status &= ~0xA8;
        o->status |= 0x18;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
    case 1:
        o->act[2]++;
        switch (o->motion) {
        case 0x1043:
            o->act[2] = 10;
            break;
        case 0x1044:
            o->act[2] = 10;
            break;
        default:
            switch (o->prevCondition) {
            case 0:
            case 1:
                Char_StartMotion(o, 0x1024, 0.0f, 10.0f);
                break;
            case 2:
                Char_StartMotion(o, 0x1025, 0.0f, 10.0f);
                break;
            case 3:
                Char_StartMotion(o, 0x1026, 0.0f, 10.0f);
                break;
            }
            break;
        }
        o->unk548 |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? o->motionTracks[0].endFrame / 2.0f : o->motionTracks[0].endFrame);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2] = 10;
            or_primary_animation_track_flags_82(o);
            Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 10:
        o->act[2]++;
        o->motionKind = 0x28;
        o->status &= ~0xA8;
        o->status |= 0x18;
        o->timer0 = gOptions.halfRate ? 30 : 60;
        if (is_locally_controlled_actor(o) == 1) {
            e = NULL;
            if (o->hitterType == 2) {
                e = &gEnemyPool[D_0071A031[o->hitterIndex].v];
            }
            if (o->hitterOwnerType == 2) {
                e = &gEnemyPool[D_0071A031[o->hitterOwnerIndex].v];
            }
            if (e != NULL) {
                Log_EventRecordWithValues(0xD, e->kind, FIELD(e, u16, CHR(0xBBA)));
            }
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
            if ((u16)((s16)func_00346C50(o->pos, (f32 *)(*(u8 **)((u8 *)o->model + 0x874) + 0x30)) - o->rot[1] + 0x4000) <
                0x8000) {
                Char_StartMotion(o, 0x1043, 0.0f, 10.0f);
            } else {
                Char_StartMotion(o, 0x1044, 0.0f, 10.0f);
            }
            break;
        }
        activate_actor_animation_track_banks(o);
        break;
    case 11:
        if (o->timer0 == 0) {
            o->act[2]++;
        } else {
            o->timer0--;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 12:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 13:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        if ((u16)((s16)func_00346C50(o->pos, (f32 *)(*(u8 **)((u8 *)o->model + 0x874) + 0x30)) - o->rot[1] + 0x4000) <
            0x8000) {
            Char_StartMotionRef(o, D_006DC400, 0.0f, 10.0f);
        } else {
            o->rot[1] += (s16)0x8000;
            Char_StartMotionRef(o, (u8 *)D_006DC400 + 8, 0.0f, 0.0f);
        }
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        break;
    case 14:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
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
}

extern u8 D_006FBAD0[];
extern u8 D_006FBAD8[];
extern u8 D_006FBAE0[];
void PoseJob_FinishForPlayer(DrawObjFull *o);
#ifdef VERSION_F2
void Scenario_RunSpecialStep(void *a);
#endif

/* Action one, step 0x12 (motion kind 7): walks to its spot (unless within 40), plays D_006FBAD0 sliding where its
   root travel takes it, then D_006FBAD8 until it has moved the spot's walk-on distance, then D_006FBAE0, and stands.
   A motion change makes it stand first.
   File 2 also sets flag 0x10000, starts the first motion with a blend of -16 or -8, reads its own copy of 2 pi
   and at the end runs Scenario_RunSpecialStep instead of finishing a pose job.
   Both games. */
void Char_WalkToSpotThenPlayThreeMotions(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0x1D;
    o->unk31[1] = 0xFF;
#ifdef VERSION_F2
    o->flags |= 0x10000;
#endif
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
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 7;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 1;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        o->motionKind = 7;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006FBAD0, 0.0f, VER_LABEL(10.0f, *((u8 *)o + 0xBB2) == 2 ? -16.0f : -8.0f));
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, *(void **)((u8 *)o->model + 0x824));
        flvecRotY(v, VER_LABEL(D_00239D30, D_00239CB0) * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
        break;
    case 2:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006FBAD8, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        o->moveSum[2] = flAbs(o->walkOn);
        break;
    case 4:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (o->moveSum[2] <= 0.0f) {
            o->act[2]++;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            o->act[2]++;
        }
        break;
    case 6:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006FBAE0, 0.0f, 10.0f);
        break;
    case 7:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 8:
    case 0xFF:
        VER_LABEL(PoseJob_FinishForPlayer, Scenario_RunSpecialStep)(o); /* File 2 calls its own copy */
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
}

extern u8 D_006DC1B8[];

/* Actions 0x35, 0x5E and 0x63 (motion kind 0x1A): from the door spot it climbs or drops to 50 above it for door action
   0xE, cycling motion 0x205D up or 0x205E down once per 50 of height (with 20 to spare); then it plays the action's
   motion (0x2060, 0x2061 at the new height, or D_006DC1B8) and stands, action 0x63 going on to action 0x74.
   File 1 only. */
void Char_ClimbToDoorLevelThenPlayAction(DrawObjFull *o) {
    f32 dy;

    o->moveFlags |= 0xF;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
        o->motion = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2] = 2;
        o->motionKind = 0x1A;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->standPos[1];
        o->moveHeading = o->standHeading;
        if (o->doorAction == 0xE) {
            dy = (o->moveStart[1] + 50.0f) - o->pos[1];
            o->timer0 = (u32)((flAbs(dy) + 20.0f) / 50.0f);
            if (o->timer0 == 0) {
                o->act[2] = 2;
                break;
            }
            o->act[2] = 1;
            if (dy < 0.0f) {
                if (o->motion != 0x205E) {
                    or_primary_animation_track_flags_82(o);
                    Char_StartMotion(o, 0x205E, 0.0f, 6.0f);
                }
                activate_actor_animation_track_banks(o);
            } else {
                if (o->motion != 0x205D) {
                    or_primary_animation_track_flags_82(o);
                    Char_StartMotion(o, 0x205D, 0.0f, 6.0f);
                }
                activate_actor_animation_track_banks(o);
            }
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) == 1) {
            if (--o->timer0 == 0) {
                o->act[2]++;
            }
        }
        break;
    case 2:
        o->act[2]++;
        if (o->act[1] == 0x5E) {
            o->pos[1] = o->moveStart[1] + 50.0f;
        }
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        switch (o->act[1]) {
        case 0x35:
            Char_StartMotion(o, 0x2060, 0.0f, 6.0f);
            break;
        case 0x5E:
            Char_StartMotion(o, 0x2061, 0.0f, 6.0f);
            break;
        case 0x63:
            Char_StartMotionRef(o, D_006DC1B8, 0.0f, 10.0f);
            break;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed)) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk31[1] = gOptions.halfRate ? 30 : 60;
        or_primary_animation_track_flags_82(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        switch (o->act[1]) {
        case 0x35:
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
        case 0x5E:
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
        case 0x63:
            o->act[0] = 1;
            o->act[1] = 0x74;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            break;
        }
        break;
    }
}

void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 frames);
void Char_StepWalk(DrawObjFull *o);
void Char_UpdateFloor(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 kind);

/* Puts o's floor under the spot at, keeping o where it is.
   File 1 only. */
static inline void Char_FloorUnder(DrawObjFull *o, f32 *at) {
    Vec3 keep;

    keep = *(Vec3 *)o->pos;
    *(Vec3 *)o->pos = *(Vec3 *)at;
    o->pos[1] = keep.y;
    Char_UpdateFloor(o);
    *(Vec3 *)o->pos = keep;
}

/* File 1 only. */
static inline void Vec_AddTo(f32 *d, f32 *a, f32 *b) {
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

/* Walks on through a doorway: steps forward for the spot's walk-on distance (motion kind 0x44, 0xA for action 0x68),
   the model's root pulled back by what is left of it, keeping the floor of the spot; action 0x68 first plays the door's
   model program and motion 0x2051 for 60 frames (30 at double speed). Then it stands.
   File 1 only. */
void Char_WalkOnThroughDoorway(DrawObjFull *o) {
    Vec3 v;
    u8 *model;

    o->moveFlags |= 0xD;
    o->flags |= 0x10000;
    o->unk31[1] = 0xFF;
    if ((FIELD(o, u32, CHR(0xCE8)) & 0xFF000000) != 0xFF000000) {
        o->castsShadow = 0;
    }
    if (o->doorAction == 0x31) {
        o->flags |= 0x4000000;
    }
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[2] = 0;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->motionSpeed = 1.0f;
        o->motion = 0;
        o->rot[1] = o->standHeading;
        start_actor_ce8_highbyte_increase(o, 0, gOptions.halfRate ? 15 : 30);
        o->castsShadow = 0;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = o->walkOn;
        flvecRotY(&v, kTwoPiWalk67 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
        Vec_AddTo(o->pos, o->pos, (f32 *)&v);
        *(Vec3 *)o->prevPos = *(Vec3 *)o->pos;
        o->moveSum[2] = o->walkOn;
        switch (o->act[1]) {
        case 0x68:
            o->motionKind = 0xA;
            Actor_StartDoorModelProgram(o, o->doorModel);
            or_primary_animation_track_flags_82(o);
            Char_StartMotion(o, 0x2051, 0.0f, 0.0f);
            activate_actor_animation_track_banks(o);
            o->act[3] = 1;
            o->timer0 = gOptions.halfRate ? 30 : 60;
            break;
        default:
            o->motionKind = 0x44;
            Char_StepWalk(o);
            o->act[3] = 2;
            o->timer0 = 0;
            break;
        }
        Char_FloorUnder(o, o->standPos);
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            model = (u8 *)o->model;
            *(f32 *)(*(u8 **)(model + 0x828) + 0x124) -= o->moveSum[2];
            *(f32 *)(*(u8 **)(model + 0x828) + 0x78) -= o->moveSum[2];
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        } else {
            o->unk31[1] = gOptions.halfRate ? 30 : 60;
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        if (o->timer0 == 0) {
            o->act[3] = 2;
            o->act[2] = 0;
            o->flags |= 2;
            or_primary_animation_track_flags_82(o);
            o->motionKind = 1;
            Char_StepWalk(o);
            o->motionKind = 0x44;
        } else {
            o->timer0--;
            tick_actor_animation_tracks_candidate(o, 1.0f);
        }
        if (o->act[1] == 0x68) {
            o->motionKind = 0xA;
        }
        Char_FloorUnder(o, (f32 *)(*(u8 **)((u8 *)o->model + 0x828) + 0x30));
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            model = (u8 *)o->model;
            *(f32 *)(*(u8 **)(model + 0x828) + 0x124) -= o->moveSum[2];
            *(f32 *)(*(u8 **)(model + 0x828) + 0x78) -= o->moveSum[2];
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        } else {
            o->unk31[1] = gOptions.halfRate ? 30 : 60;
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    case 2:
        o->motionKind = 1;
        Char_StepWalk(o);
        o->motionKind = 0x44;
        if (o->act[1] == 0x68) {
            o->motionKind = 0xA;
        }
        Char_FloorUnder(o, (f32 *)(*(u8 **)((u8 *)o->model + 0x828) + 0x30));
        o->moveSum[2] -= flAbs(o->rootMove[2]);
        if (!(o->moveSum[2] <= 0.0f)) {
            model = (u8 *)o->model;
            *(f32 *)(*(u8 **)(model + 0x828) + 0x124) -= o->moveSum[2];
            *(f32 *)(*(u8 **)(model + 0x828) + 0x78) -= o->moveSum[2];
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
        } else {
            o->unk31[1] = gOptions.halfRate ? 30 : 60;
            o->rootMove[0] = 0.0f;
            o->rootMove[1] = 0.0f;
            o->rootMove[2] = 0.0f;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

extern u8 D_006D54D0[];
extern u8 D_006D54E0[];
extern u8 D_006D54F0[];

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/effects_pools_and_room_camera_port_f2.c. */
/* Motion kind 0x10 at a spot: walks to it (unless within 40), slides into place on motion D_006D54D0, plays D_006D54E0
   and holds it for 434 frames (217 at double speed), putting on player flag unkAD6 (below 0x200) for our player,
   then plays D_006D54F0 and stands. A motion change makes it stand.
   File 1 only. */
void Char_WalkToSpotThenHoldMotionWithFlag(DrawObjFull *o) {
    f32 v[3];
    f32 nf;

    o->moveFlags |= 0x1D;
    o->unk31[1] = 0xFF;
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
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x10;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        if (flvecCalcDistance(o->moveStart, o->pos) <= 40.0f) {
            o->act[2] = 2;
            break;
        }
        Char_StepToDoorSpot(o, 0);
        break;
    default:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[2] = 2;
        }
        break;
    case 2:
        o->act[2]++;
        o->motionKind = 0x10;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D54D0, 0.0f, 10.0f);
        *(Vec3 *)o->moveSum = *(Vec3 *)o->pos;
        o->unk_C4E = o->rot[1];
        o->timer3 = gOptions.halfRate ? 10 : 20;
        flCalcTransVelocity(0.0f, 20.0f, v, *(void **)((u8 *)o->model + 0x824));
        flvecRotY(v, D_239D30 * (f32)(s32)(u16)o->moveHeading / 65536.0f);
        ((Vec3 *)o->moveStart)->x += ((Vec3 *)v)->x;
        ((Vec3 *)o->moveStart)->y += ((Vec3 *)v)->y;
        ((Vec3 *)o->moveStart)->z += ((Vec3 *)v)->z;
        break;
    case 3:
        if (o->timer3 != 0) {
            nf = gOptions.halfRate ? 10 : 20;
            o->timer3--;
            interpolate_position_smooth(o->pos, o->moveSum, o->moveStart, nf - (f32)o->timer3, nf);
            Angle_Ease(&o->rot[1], &o->unk_C4E, &o->moveHeading, nf - (f32)o->timer3, nf);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->timer3 == 0) {
                *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
                o->rot[1] = o->moveHeading;
            }
        }
        if (tick_actor_animation_tracks_candidate(o, o->motionSpeed) > 0) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D54E0, 0.0f, 4.0f);
        activate_actor_animation_track_banks(o);
        if (FIELD(o, u16, 0xAD6) < 0x200 && o->kind == gGamePlayerNo[0]) {
            PlayerFlag_Put(FIELD(o, u16, 0xAD6), 1, o->kind);
        }
        o->timer0 = gOptions.halfRate ? 0xD9 : 0x1B2;
        break;
    case 5:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (o->timer0-- == 0) {
            o->act[2]++;
        }
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2]++;
        }
        break;
    case 7:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006D54F0, 0.0f, 4.0f);
        break;
    case 8:
        if (tick_actor_animation_tracks_candidate(o, 1.0f)) {
            o->act[2] = 0xFF;
        }
        break;
    case 9:
    case 0xFF:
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
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c. */
/* Update of an effect that samples its parts and shifts each one shown by 15 relative to the camera until its time
   (unkE, down by 2 a frame) is below 0, then frees it; the first call places it at its offset.
   File 1 only. */
void update_camera_adjusted_effect(Obj250L *p) {
    EffectPartTable *table;
    void *part;
    u8 r;
    s32 i;

    switch (p->act[0]) {
    case 0:
        p->act[0]++;
        p->visible = 1;
        p->flags |= 0x8000;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->pos.x = p->ofs[0];
        p->pos.y = p->ofs[1];
        p->pos.z = p->ofs[2];
    case 1:
        p->timer1 -= 2;
        if (p->timer1 < 0) {
            if (p->flags & 0x2000) {
                Effect_ReleaseParts(p);
            }
            Effect_Free(p);
            break;
        }
        table = (EffectPartTable *)p->partIds;
        for (i = 0; i < p->nparts; i++) {
            part = table->parts[i];
            r = Effect_SamplePartPose(p, part, table->ids[i]);
            p->unkF4[i] = r;
            if (r != 0) {
                Effect_PushPartTowardCamera(p, part, 15.0f);
            }
        }
        p->timer2 += 2;
        break;
    case 2:
        break;
    }
}

/* Shows a weapon's object at step 0; at step 1 plays the weapon's sound, or when a hit is recorded (0x116 to 0x11A)
   clears its mark and sets bit 0 of 0x115.
   Both games. */
/* match: the byte store at +0x116 goes through an integer address (a repeated FIELD() makes an address register). */
void replace_resource_pose_descriptor_after_initial_visible_phase_or_end_contact_effect(DrawObjFull *o) {
    s8 w = func_00584800(o->kind);

    switch (o->act[0]) {
    case 0:
        o->act[0]++;
        o->visible = 1;
        break;
    case 1:
        o->act[0]++;
        if (o->touched != 0 && ((o->touch1Type != 0xFF && o->touch1Index != 0xFF) ||
                                           (o->touch2Type != 0xFF && o->touch2Index != 0xFF))) {
            *(u8 *)((s32)o + 0x116) = 0;
            o->contactFlags |= 1;
            o->timer3 = 1;
        } else {
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, D_006E5946[w].v + 0x100, 0);
        }
        break;
    }
}

/* Returns 0.
   File 1 only. */
s32 actor_action_two_default_zero_stub(void) {
    return 0;
}

/* Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is
   pressed and its policy allows it.
   File 1 only. */
s32 allow_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Puts the actor in action 2, substate 1 when its resource and a control bit allow it (returns 1), else applies
   the control policy and returns 0.
   Both games. */
s32 enter_resource_state_one_on_low_control_bits_else_run_policy_but_return_zero(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if ((u16)o->weaponKind != 0 && (o->ctrl.cur & 3)) {
        o->act[0] = 2;
        o->act[1] = 1;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o);
    return 0;
}

/* Tells whether the actor may break off its action: when it is idle in a zone, or when a control in mask 0xB3F is
   pressed and its policy allows it.
   File 1 only. */
s32 allow_second_broad_action_interrupt_only_when_ce2_bit80_and_control_mask_b3f(DrawObjFull *o) {
    if (o->type == 0) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    if (o->motionPassed & 0x80) {
        if (o->ctrl.cur & 0xB3F) {
            if (apply_ordered_action_two_control_resource_target_and_repeat_timing_policy(o)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Returns 1 when the actor holds item 0x198 in an active slot; takes an inactive copy out of its inventory.
   Both games. */
s32 check_inventory_content_198_and_remove_inactive_first_match(DrawObjFull *o) {
    u8 slot = Char_FindItemSlot(o, 0x198);

    if (slot == 0) {
        return 0;
    }
    if (gRoomItems[slot].active == 0) {
        Char_TakeOutItem(o, slot);
        Char_TidyItems(o);
        return 0;
    }
    return 1;
}

/* Runs the handler for the actor's action from jtbl_006D5BD8.
   Both games. */
void func_0055F560(Thing *t) {
    jtbl_006D5BD8[t->act[0]](t);
}

/* Job step: claims the item's slot for o for 300 frames, then waits for the answer: step 3 when o got it, step 2
   (with a message for our player) when somebody else has it. File 1 shows message args[4] when args[0] is 10, File 2
   shows message args[3] unless it is -1.
   Both games. */
/* match: the claim slot is read into a local before the first test (the original loads it in the branch delay slot). */
void InteractionJob_ClaimItemSlot(Job *job, DrawObjFull *o) {
    s32 slot = job->args[2];

    if (*(s8 *)&job->unk5 == 0) {
        claim_timed_slot(slot, 1, 300, o->kind);
        (*(s8 *)&job->unk5)++;
        job->unk7[1] = 1;
        return;
    }
    switch (classify_timed_claim_slot_with_explicit_owner_fallback(slot, o->kind)) {
    case 0:
        job->step = 2;
        job->unk5 = 0;
#ifdef VERSION_F2
        if (o->isNpc == 0 && job->args[3] != -1) {
            TimedText_ShowMode0WithPriority(job->args[3], 0x3C, 0);
        }
#else
        if (o->isNpc == 0 && job->args[0] == 10) {
            TimedText_ShowMode0WithPriority(job->args[4], 0x3C, 0);
        }
#endif
        break;
    case 1:
        job->step = 3;
        job->count = 1;
        break;
    case 2:
        break;
    }
}

/* Tells whether four digit bytes of a task match the given four-digit code.
   Both games. */
s32 compare_four_task_digit_bytes_against_code(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}

/* Both games. */
void display_at_most_two_indexed_resource(s32 msg, u16 color, s32 mode) {
#ifdef VERSION_F1_PAL
    u8 *base = D_0030660C[0];
    PackEntry *e = (PackEntry *)((s32)(base + msg * sizeof(PackEntry)) + 4);
    s32 n;
    s32 i;
    s32 y;
    s32 *p;

    if (e != NULL && e->offset != 0 && (n = e->count) != 0) {
        p = (s32 *)(base + e->offset);
        y = 0x17C;
        for (i = 0; i < n; i++) {
            if (*p != 0) {
                create_text_message_unless_suppressed(mode, 0x50, y, color, 0x18, base + *p);
            }
            y += 28;
            p++;
        }
        apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(0, msg);
    }
}
#else
    s32 *p;
    s32 n;

    if (((PackEntry *)(D_0030660C[0] + 4))->offset != 0) {
        /* match: one pointer holds the entry and then its line offsets, and the entry's address is built in two
           steps; this gives the original's registers and operand order. */
        p = (s32 *)(msg * sizeof(PackEntry));
        p = (s32 *)((s32)p + (s32)(D_0030660C[0] + 4));
        n = ((PackEntry *)p)->count;
        p = (s32 *)(D_0030660C[0] + ((PackEntry *)p)->offset);
        if (n--) {
            create_text_message_unless_suppressed(mode, 0x50, 0x17C, color, 0x18, D_0030660C[0] + p[0]);
            if (n != 0) {
                create_text_message_unless_suppressed(mode, 0x50, 0x198, color, 0x18, D_0030660C[0] + p[1]);
            }
        }
        apply_eight_text_bank_auxiliary_bit_commands_except_selector_two_candidate(0, msg);
    }
}
#endif

/* Shows vol lines of the text table ch, for file frames, with priority 0.
   Both games. */
// src: MH1 0x001009B0
void str_play_vol(int ch, int file, int vol) {
    str_play_sub(ch, file, vol, 0);
}

/* Counts down the actor's wait, then moves it to its next substate with the sliding contact flag set; until then
   slides it.
   File 1 only. */
void enable_sliding_contact_flag(DrawObjFull *o) {
    /* match: the s16 temporary gives the original's sign re-extension of the decremented halfword. */
    s16 t = o->timer0 - 1;

    o->timer0 = t;
    if (t < 0) {
        o->act[1] = 3;
        o->act[2] = 0;
        o->unkF4[0x21] |= 1;
    } else {
        integrate_slider_velocity(o);
        apply_x_displacement_to_bound_pose_and_linked_entity_candidate(o);
    }
}

/* Counts down a pause, then starts the actor's return along positive x with a sound and a 480-frame timer.
   File 1 only. */
void begin_positive_x_return_after_pause(DrawObjFull *o) {
    /* match: the s16 temporary gives the original's sign re-extension of the decremented halfword. */
    s16 t = o->timer0 - 1;

    o->timer0 = t;
    if (t < 0) {
        o->act[1]++;
        o->vel[0] = 5.75f;
        o->accel[0] = 0.0f;
        o->moveScale = 5.75f;
        o->pushLocal[0] = 0.0f;
        o->timer0 = 0x1E0;
        request_bank2_sound_remapped(o->pos, 0x7A);
    }
}

/* Moves the actor along x and, when it reaches its limit, snaps it to its home position and ends the move.
   File 1 only. */
void advance_positive_x_return_and_snap(DrawObjFull *o) {
    integrate_slider_velocity(o);
    apply_x_displacement_to_bound_pose_and_linked_entity_candidate(o);
    if (!(o->pos[0] < FIELD(o, f32, 0x508))) {
        o->act[0] = 3;
        o->act[1] = 0;
        *(Vec3 *)o->pos = gSlidingModelHome;
    }
}

/* Sets byte 0x40 of an enemy set and, in an online session, sends it to the other players as message 0x39; online a set
   whose unk2B is 1 stays as it is.
   Both games. */
void write_record40_and_optionally_send_type39_event_candidate(EnemySet *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x39;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A004[0] = value;
        func_001AF000(8, gNetMsg, 0, 4);
    }
    rec->unk3B[5] = value;
}

/* Sets byte 0x39 of an enemy set the same way, with message 0x34.
   File 1 only. */
void write_record39_and_optionally_send(EnemySet *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x34;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A005[0] = value;
        func_001AF000(8, gNetMsg, 0, 4);
    }
    rec->unk39 = value;
}

/* Sets byte 0x2A of an enemy set the same way, with message 0x32.
   File 1 only. */
void write_record2a_and_optionally_send(EnemySet *rec, u8 value) {
    if (is_session_submode_1_or_2() == 1) {
        if (rec->scripted == 1) {
            return;
        }
        gNetMsg[0] = 0x32;
        D_0071A001[0] = 6;
        D_0071A003[0] = rec->index;
        D_0071A005[0] = value;
        func_001AF000(8, gNetMsg, 0, 4);
    }
    rec->hiddenStep = value;
}

/* Runs the callback for the actor's class: one table when the game is idle and the actor is flagged, another
   otherwise.
   Both games. */
void dispatch_guest_callback_category(DrawObjFull *o) {
    if (is_session_offline() == 1 && o->unkF4[0xC] != 0) {
#ifdef VERSION_F2
        D_0074DEA0[o->type](o);
#else
        D_006D6600[o->type](o);
#endif
    } else {
#ifdef VERSION_F2
        D_0074DE40[o->type](o);
#else
        D_006D65A0[o->type](o);
#endif
    }
}

/* Tells whether four digit bytes of a task match the given four-digit code.
   Both games. */
s32 compare_four_task_digit_bytes_code(u8 *task, u8 *code) {
    if (code[0] == task[0x14] && code[1] == task[0x16] && code[2] == task[0x18] && code[3] == task[0x1A]) {
        return 1;
    }
    return 0;
}

/* Sets event flag 0x28 when the scenario is 0x23 and the room is 0x20.
   File 1 only. */
void set_flag28_only_for_scenario23(void) {
    if (gOptionsScenario[0] == 0x23) {
        if (gOptionsRoom[0] == 0x20) {
            EvFlag_PutAsOurs(0x28, 1);
        }
    }
}

/* Job: destroys the first item 0x34C2 its player carries and ends.
   File 1 only. */
void consume_inventory_content34C2(Job *j) {
    destroy_first_matching_inventory_content(&gPlayers[j->player], 0x34C2);
    Job_Clear(j);
}

/* Job: clears the player flag args[0] for the job's player and ends.
   File 1 only. */
void clear_flag60_for_record_owner(Job *j) {
    PlayerFlag_Put(j->args[0], 0, j->player);
    Job_Clear(j);
}

/* Job: sets the player flag args[0] for the job's player and ends.
   Both games. */
void set_flag60_for_record_owner(Job *j) {
    PlayerFlag_Put(j->args[0], 1, j->player);
    Job_Clear(j);
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_31_f2.c.
   File 1 only. */
void dispatch_ce_three_motion_indexed_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x6E, o, 0, speed);
        MotEvent_Effect(0x22, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x48, o, 6, 0x82, 0, speed);
        MotEvent_Effect(0x6E, o, 6, 0x81, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Footstep(0x72, o, 0, speed);
        MotEvent_Footstep(0xA0, o, 0, speed);
        MotEvent_Effect(0x1C, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, o, 1, speed);
        MotEvent_Footstep(0x36, o, 1, speed);
        MotEvent_Sound(0x3A, o, 2, 8, speed);
        MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
    case 0x173:
    case 0x175:
    case 0x176:
    case 0x177:
    case 0x178:
    case 0x179:
        break;
    case 0x130:
        MotEvent_Sound(0x16, o, 2, 3, speed);
        MotEvent_Attack(0x1E, o, 0, 0x7A, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        break;
    case 0x133:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, o, 0, 1, speed);
        MotEvent_Sound(0x12, o, 2, 3, speed);
        MotEvent_Attack(0xC, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    }
    switch (o->unk1F2) {
    case 0x17A:
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_41_f2.c. */
/* The same for another item's motions.
   File 1 only. */
void dispatch_ce_nine_motion_indexed_surface(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x4E, o, 0, speed);
        MotEvent_Footstep(0x7E, o, 0, speed);
        MotEvent_Footstep(0xB1, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x4E, o, 6, 0x42, 0, speed);
        MotEvent_Effect(0x7E, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0xB1, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x16, o, 1, speed);
        MotEvent_Footstep(0x30, o, 1, speed);
        MotEvent_Sound(0x34, o, 2, 8, speed);
        MotEvent_Effect(0x16, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x30, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x6B:
    case 0x122:
    case 0x123:
    case 0x124:
        break;
    case 0x125:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3E, o, 0, speed);
        break;
    case 0x12C:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Sound(0xA, o, 2, 8, speed);
        break;
    }
}

/* Starts a message's camera cut from a chunk: each channel in an entry's mask (the first one set) gets the entry's
   keys, and the cut ends at the last time of channel 1.
   Both games. */
void install_camera_chunk_channels(u8 *data) {
    CutEntry *entry;
    u32 mask;
    u32 keyCount;
    u32 size;
    CutKey *keys;
    u32 i;
    u32 channel;
    u32 count;
    u32 n;

    D_0035FF60.time = 0.0f;
    D_0035FF60.on = 1;
    count = ((CutChunk *)data)->entryCount;
    data += 0x24;
    for (i = 0; i < 12; i++) {
        D_0035FF60.keys[i] = NULL;
    }
    for (n = 0; n < count; n++) {
        entry = (CutEntry *)data;
        mask = entry->mask;
        keys = entry->keys;
        keyCount = entry->keyCount;
        size = entry->size;
        for (channel = 0; channel < 12; channel++) {
            if (mask & (0x20 << channel)) {
                D_0035FF60.keys[channel] = keys;
                if (channel == 1) {
                    D_0035FF60.end = keys[keyCount - 1].time;
                }
                break;
            }
        }
        data += size & ~3;
    }
}

/* Empty function.
   File 1 only. */
void collision_proxy_type_ten_empty_original(void) {
}

/* For a collision proxy of a locally controlled class 0 actor, queues the actor's callback record and stores the
   proxy's value.
   File 1 only. */
void collision_proxy_request_class_zero_actor(DrawObjFull *proxy) {
    DrawObjFull *a = (DrawObjFull *)proxy->model;

    if (a->type == 0) {
        if (is_locally_controlled_actor(a)) {
            install_callback_record_in_mode_selected_bank_without_clearing_payload_candidate(8, 9, D_006D67C4[0],
                                                                                              a->kind);
            D_00387F50[0] = FIELD(proxy, u8, 0x40);
        }
    }
}

/* Sets the three floats at 4 of o's model's gMaterials entry.
   Both games. */
void set_three_model_instance_scale_fields(void *o, f32 x, f32 y, f32 z) {
    u8 *e = gMaterials[FIELD(FIELD(o, void *, 0x34), u16, 0x8)];

    FIELD(e, f32, 0x4) = x;
    FIELD(e, f32, 0x8) = y;
    FIELD(e, f32, 0xC) = z;
}

/* Creates the effect of resource 1 at pos, following a copy of the matrix when one is given, with a variant number,
   and starts its parts.
   Both games. */
void create_delayed_sample_effect(Mat44 *basis, f32 *pos, u8 variant) {
    Obj250L *p;
    void *table[2];
    void *def;
    void *parts;

    if ((p = Effect_AllocForId(1)) != NULL) {
        Effect_SelectVariant(p, 1, -1);
        Effect_FindDefinition((s32)p, table, (u16)p->unk206);
#ifndef VERSION_F2
        def = table[0];
        parts = table[1];
#endif
        p->active = 1;
        p->update = Effect_UpdateStandard;
        p->unk4 = variant;
        p->draw = Effect_DrawQueuedPart;
#ifdef VERSION_F2
        *(Vec3 *)p->ofs = *(Vec3 *)pos;
#else
        p->ofs[0] = pos[0];
        p->ofs[1] = pos[1];
        p->ofs[2] = pos[2];
#endif
        p->mtx = NULL;
        if (basis != NULL) {
            flmatCopy((f32 *)&p->mtxCopy, (f32 *)basis);
            p->mtx = &p->mtxCopy;
        }
        p->flags = 0x1A193;
#ifdef VERSION_F2
        Effect_InitParts(p, table[0], table[1], -0xF);
#else
        Effect_InitParts(p, def, parts, -0xF);
#endif
    }
}

typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2: its model */
    u32 unk4;           /* 0x4: flags */
    Obj250L *owner;     /* 0x8 */
} ContactPart;

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4: model */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6: id */
    u8 unk7;
} ContactPartDef;

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12: its time */
} ContactDef;

extern Vec3 D_006D7B18;
s16 Effect_FindModelIndex();
ContactPart *Effect_TakePart(void);
void Effect_CreateOwnedByMode(void *owner, f32 *m, f32 *ofs, s32 mode, u32 sel);
void func_00340310(s32 x, s32 y, s32 z, Mat44 *m);
void *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
extern u8 D_00363950[];

/* Makes the contact effect of a style (0 to 8) at pos, following a copy of m when given: styles 3 and 7 are made by
   Effect_CreateOwnedByMode (modes 0 and 4); the others are a standard effect of resource 0xA, 0xB, 0xC, 0xE, 0x11
   or (style 5 with src's timer0 set) 0x13, whose first part is drawn plainly and the rest with flag 0x800; style 6
   adds a second, turned half round, at D_006D7B18 from pos in m's frame.
   File 1 only. */
void Effect_SpawnContactStyle(Obj250L *src, Mat44 *m, f32 *pos, s32 style) {
    Vec3 v = D_006D7B18;
    void *table[2];
    Mat44 rot;
    Obj250L *p;
    PartTab *tab;
    ContactDef *def;
    ContactPartDef *parts;
    ContactPart *e;
    s16 id;
    s32 i;

    switch (style) {
    case 5:
        if (src->timer0 != 0) {
            id = 0x13;
            break;
        }
    case 0:
        id = 0xA;
        break;
    case 1:
        id = 0xC;
        break;
    case 2:
        id = 0xB;
        break;
    case 3:
        Effect_CreateOwnedByMode(src, (f32 *)m, pos, 0, 0);
        return;
    case 7:
        Effect_CreateOwnedByMode(src, (f32 *)m, pos, 4, 0);
        return;
    case 6:
        flmatInit(&rot);
        func_00340310(0, 0x8000, 0, &rot);
        flmatMul33_2(&rot, m);
        flvecApplyMat33_2(&v, m);
        v.x += pos[0];
        v.y += pos[1];
        v.z += pos[2];
        Effect_SpawnStandard(&rot, &v.x, 1, 0xE, -1, 0x1A193);
    case 4:
        id = 0xE;
        break;
    case 8:
        id = 0x11;
        break;
    default:
        return;
    }
    if ((p = Effect_AllocForId(id)) == NULL) {
        return;
    }
    Effect_SelectVariant(p, id, -1);
    Effect_FindDefinition((s32)p, table, (u16)p->unk206);
    def = table[0];
    parts = table[1];
    p->active = 1;
    p->update = Effect_UpdateStandard;
    p->unk4 = 0;
    p->draw = Effect_DrawQueuedPart;
    p->unk1FF = 1;
    *(Vec3 *)p->ofs = *(Vec3 *)pos;
    p->mtx = NULL;
    if (m != NULL) {
        flmatCopy((f32 *)&p->mtxCopy, (f32 *)m);
        p->mtx = &p->mtxCopy;
    }
    p->timer0 = 0;
    p->timer1 = def->unk12;
    p->timer2 = 0;
    p->timer3 = 0;
    p->nparts = 0;
    p->unk1F4 = D_00363950;
    p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
    p->flags = 0x1A193;
    tab = (PartTab *)p->partIds;
    for (i = 0; i < def->nparts; i++, parts++) {
        if ((e = Effect_TakePart()) != NULL) {
            e->owner = p;
            e->unk2 = Effect_FindModelIndex(parts->unk4);
            e->unk1 = parts->unk5;
            tab->ids[i] = parts->unk6;
            tab->parts[i] = e;
            p->nparts++;
            if (i == 0) {
                e->unk4 = 0x1A193;
            } else {
                e->unk4 = 0x1A993;
            }
        } else {
            tab->ids[i] = -1;
            tab->parts[i] = NULL;
        }
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
u8 D_006FBAD8[8] = {
    0x10, 0, 0, 0, 0xDE, 2, 0xDE, 2,
};
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
u8 D_006FBAD0[8] = {
    0x10, 0, 0, 0, 0xDD, 2, 0xDD, 2,
};
#endif
