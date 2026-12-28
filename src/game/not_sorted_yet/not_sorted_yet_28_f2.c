/* FILE 2 ONLY | game > not sorted yet > not_sorted_yet_28_f2.c */
/* File 2 code that has no folder of its own yet. It holds, in this order: per-frame functions of enemies and characters
 * (Enemy_RunFrameByAction and the checks that choose no action in steps 0xD9 and 0xDA), small tasks that play a sound or end a
 * job, the text task of special items, the step and motion helpers of characters, and the effect starters
 * that the other files of this group call. The crow's attack and move helpers at the
 * end belong to the crow (crow.c in File 1). */

#include "common.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "motion.h"
#include "motionm.h"
#include "talkcond.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"

void func_003404F0(f32 *out, f32 *a, f32 *b);

/* A thing that moves by a velocity and an acceleration and spins. */
typedef struct {
    u8 pad0[8];
    u8 act[4];          /* 0x08 */
    s16 unkC;           /* 0x0C */
    s16 timer;          /* 0x0E */
    u8 pad10[0x38 - 0x10];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x90 - 0x44];
    s16 rot[3];         /* 0x90 */
    u8 pad96[2];
    s16 rotVel[3];      /* 0x98 */
    u8 pad9E[0xCC - 0x9E];
    f32 accel[3];       /* 0xCC */
    u8 padD8[0xD18 - 0xD8];
    f32 velocity[3];    /* 0xD18 */
} TurnView;

void func_005B8020(void *t);
void Crow_StartActionF2(TurnView *t, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(TurnView *t, f32 speed);
void Crow_SetMotion(TurnView *t, s32 a, f32 b);
void activate_actor_animation_track_banks(TurnView *t);
void SetVector(Vec3 *v, f32 x, f32 y, f32 z);
extern f32 D_00239D7C;

f32 Enemy_MeasureTargetDistance();
s16 Thing_GetTargetAngle(Thing *t, void *target);
extern void (*D_00715C60[])(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

extern u8 gFrameStep;

void func_00551560(Thing *t);
void func_00551360(Thing *t);
s32 get_first_room_owner(u16 room);

Obj250L *Effect_Spawn();
Obj250L *func_005B2910(s32 id, Mat44 *m, f32 *ofs, s16 life);
void Effect_SetTint(Obj250L *fx, f32 a, f32 b, f32 c);

extern u32 D_00718828[];
void func_00590010(Job *j, Thing *t);

/* A task that plays a sound once triggered, with an event flag bit that ends it. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 flag;           /* 0x00C: the event flag bit that ends it */
    s16 wait;           /* 0x00E */
    u8 pad10[0x38 - 0x10];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 trigger;         /* 0x116 */
} FlagSoundFx;

extern u32 gEventFlags[];
void clear_pose_work_active_and_render_flags_then_return_pool_record(void *w);

Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags);
Obj250L *Effect_AllocForId(s16 id);
void Effect_UpdateStandard(Obj250L *e);
void func_00563A60(Obj250L *e);
void func_00341EB0(void *e);
extern u8 D_0071F5AD[];
extern u8 D_0071F5C7[];
extern u8 D_0071F5D2[];

/* A task that falls to the floor. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[0x28 - 9];
    Thing *owner;       /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floor;          /* 0x170 */
} FallTask;

void Effect_StartBelowActor(FallTask *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
void Job_Clear(Job *job);
void func_0059D490(void *o, u8 model);
void Task_FlickerThenFadeLight(void *task);
s32 Enemy_IsRunByThisMachine(Thing *t);
void Effect_UpdateSimple(Obj250L *e);

/* A callback task that follows an owner thing. */
typedef struct {
    u8 pad0[8];
    u8 state;           /* 0x08 */
    u8 pad9[0x28 - 9];
    Thing *owner;       /* 0x28 */
} OwnerTask;

extern s8 D_3134E4[];
extern u8 D_003AEF75[];

/* A task that plays a sound when triggered. */
typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 pad2[6];
    u8 state;           /* 0x008 */
    u8 pad9[3];
    s16 timer;          /* 0x00C */
    u8 padE[0x38 - 0xE];
    f32 pos[3];         /* 0x038 */
    u8 pad44[0x115 - 0x44];
    u8 flags;           /* 0x115 */
    u8 trigger;         /* 0x116 */
} SoundFx;

void finish_pose_request_clear_two_session_flags_and_recycle_candidate(Job *j, void *a);

s32 Char_TakeMotionChange(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

s32 Char_FindItemSlot(DrawObjFull *obj, u16 a);

/* The hit a character has to answer. */
typedef struct {
    u8 pad0[0x13D];
    u8 reaction;        /* 0x13D: the action 3 step it answers with */
    u8 pad13E[2];
    u8 unk140;          /* 0x140 */
    u8 pad141[2];
    u8 flags;           /* 0x143 */
} HitView;

void Effect_WaitThenStart(Obj250L *e);

extern DrawObjFull gPlayers[];
extern u8 D_0048C01D[];

/* What the special item's text task shows and clears. */
typedef struct {
    u8 unk0[0x3C];
    u8 unk3C;
} ItemTextTarget;

typedef struct {
    s32 itemId;
    ItemTextTarget *target;
} ItemTextData;

extern u16 D_00491166[];       /* the facts collected */
extern u8 D_00490109[];        /* how many */

void set_callback_cancel_phase(u8 *task, s32 a, s32 b);
void initialize_confirmation_selection_and_register_draw_callback_candidate(Job *task, s32 a);
void tick_confirmation_input_and_route_parent_task_phase_candidate(Job *task, s32 a, s32 b);
void display_two_cached_confirmation_strings(s32 a);
char *get_message_table_entry_text(s32 id);
char *get_interaction_prompt_string(s32 id);
s32 sprintf(char *out, const char *format, ...);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 d, s32 e, char *text);
void Actor_QueueReaction(DrawObjFull *o, s32 code);
void TimedText_ShowMode2WithPriority(s32 a, s32 b, s32 c);

void func_005A36D0(Thing *t);
u8 Char_IsFloorKind1Ahead(DrawObjFull *o, f32 *out);
void Coll_PutOnFloor(const f32 *p, f32 *m, s32 want);
extern f32 kTinyX;
extern u16 D_0023A8E8[2];
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);

typedef struct {
    u8 unk0[4];
    s8 unk4;
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[5];
    s16 delay;          /* 0x0E: frames before the item object is made */
    u16 item;           /* 0x10 */
    u8 unk12[0x28 - 0x12];
    DrawObjFull *owner; /* 0x28 */
    s32 obj;            /* 0x2C */
} OwnerItemFx;

extern u8 gOptionsHalfRate[];
s32 lookup_resource_compatibility_type_and_extra_halfword_candidate(void *slot, s16 id, s16 *out);
s8 Item_TypeOfId(s16 id);
s32 ItemObj_New(u16 id, s32 a);
void Item_FollowBoneBasis(DrawObjFull *o, void *fx, s32 joint);
void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(OwnerItemFx *fx);

void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, s32 a, f32 speed, s32 b);

/* A callback task that follows an effect. */
typedef struct {
    u8 pad0[4];
    u8 id;              /* 0x04: which effect to follow */
    u8 sound;           /* 0x05: the first of two sounds */
    u8 pad6[2];
    u8 state;           /* 0x08 */
    u8 pad9[0x24 - 9];
    Obj250L *owner;     /* 0x24 */
    u8 pad28[0x70 - 0x28];
    f32 level;          /* 0x70: the height it watches for */
    f32 prevY;          /* 0x74: the effect's height last frame */
} FollowTask;

Obj250L *func_005ABAA0(u8 id);
void Effect_SetDefaultTint(Obj250L *fx);

void Effect_UpdateThenFadeOut(void *fx);
extern f32 D_00239CF0;
extern f32 D_00239D80;
extern f32 D_00239CCC;

void Actor_PlayKindSound();

extern void (*D_0071A1C8[])(Thing *);
void func_005B29C0(Thing *t, s32 a);

s32 Thing_Notices(Thing *t, void *p, s32 range, s32 b, f32 far);
void Crow_StartStepTimersF2(Thing *t);

s16 Enemy_RandomWaitFrames(void);
extern void (*gActionOneStepChecks[])(ActorD *);
void func_00631CE0(void);
extern void (*D_00726600[])(ActorF2 *);

void send_once_actor_event_from_four_scenario_tables_candidate(ActorF2 *a, s32 mode);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(ActorF2 *a, s32 motion, f32 start,
    f32 blend);

/* File 2 near misses and unmatched drafts that behave like the original (build with -DNON_MATCHING to compile them),
   after those that match. */

extern void (*D_00726820[])(ActorF2 *a);
s32 Thing_PickTarget(ActorF2 *a, s32 range);
void Enemy_UpdatePlayerInterest(ActorF2 *a, f32 x, f32 y, s32 n, u8 m);
extern void (*jtbl_00726850[])(Thing *t);
extern void (*jtbl_007268B0[])(Thing *t);
extern void (*jtbl_0074EE20[])(Thing *t);
extern void (*jtbl_00750F80[])(Thing *t);
s32 Char_IsOutOfGame(DrawObjFull *t, s32 a);
s32 test_actor_category_two_substate_forty_one_candidate(DrawObjFull *t);

void Enemy_WaitLookingForTarget();
void func_00548800();
void func_00548B10();

void (*D_00715C60[4])(Enemy *t) = {
    (void (*)(Enemy *t))func_00548800, (void (*)(Enemy *t))Enemy_WaitLookingForTarget,
    (void (*)(Enemy *t))func_00548B10, NULL,
};

char D_00751880[24] = "<p1><c5>%s<c7>%s";

void Crow_AttackStep0();
void Crow_AttackStep1();
void Crow_PeckGrabbedPlayer();

/* Attacking. */
void (*D_0071A1C8[3])(Enemy *) = {
    (void (*)(Enemy *))Crow_AttackStep0, (void (*)(Enemy *))Crow_AttackStep1,
    (void (*)(Enemy *))Crow_PeckGrabbedPlayer,
};

s32 Char_CheckObstacleInStep3A();
s32 Char_CheckStep1AConfirm();
s32 Char_CheckStep1DConfirm();
s32 Char_CheckStep2CInterrupt_f2();
s32 Char_CheckStepEndButton();
s32 Char_ChooseActionRunning();
s32 Char_ChooseActionSteps0F1034();
s32 Char_ChooseActionTurningBackingAway();
s32 Char_ChooseActionTurningOnSpot();
s32 Char_ChooseActionTurningRunning();
s32 Char_ChooseActionTurningWalking();
s32 Char_ChooseActionWalking();
s32 Char_ChooseNoActionInStepD9(void);
s32 Char_ChooseNoActionInStepDA(void);
s32 Char_ChooseNoActionInStepDF();
s32 check_player_zones_and_idle();
s32 check_virus_gauge_full();
s32 choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window();
s32 consume_control_requests_then_choose_d0_d1_or_primary_three_state14();
s32 func_005582B0();
s32 func_00558300();
s32 func_0055BA30();
s32 func_0055BA40();
s32 func_0055BA50();
s32 func_0055BA60();
s32 func_0055BA70();
s32 func_0055BB50();
s32 func_0055BB60();
s32 func_0055BCA0();
s32 func_0055BCB0();
s32 func_0055BED0();
s32 func_0055BEE0();
s32 func_0055BEF0();
s32 func_00601D60();
s32 func_00601D70();
s32 func_00601D80();
s32 func_00601E60();
s32 func_00601E70();
s32 func_00601E80();
s32 func_00601E90();
s32 func_00601EA0();
s32 func_00602590();
s32 func_006025A0();
s32 func_006025B0();
s32 func_00602600();
s32 func_00602810();
s32 func_00602860();
s32 func_006028B0();
s32 func_006028C0();
s32 func_00602910();
s32 func_00602920();
s32 func_00602970();
s32 func_00602980();
s32 func_00602990();
s32 func_00602AC0();
s32 func_00604230();
s32 func_00604240();
s32 func_006049E0();
s32 func_00604AC0();
s32 func_00604B00();
s32 func_00604B40();
s32 func_00604B80();
s32 func_00604CA0();
s32 func_00620110();
s32 func_00620160();
s32 func_00620E30();
s32 func_006212A0();
s32 func_006213F0();
s32 func_00621630();
s32 func_006222E0();
s32 func_00622430();
s32 func_006A3F90();
s32 func_006DEF60();
s32 handle_zone_action_phase();
s32 init_actor_frame_counts();
s32 preempt_actor_category_zero_control();
s32 preempt_actor_control_chain();
s32 preempt_actor_control_chain_or_select();
s32 preempt_actor_control_chain_or_select_secondary74_when_f80_bit1_clear_candidate();
s32 preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate();
s32 preempt_actor_reduced_control_chain_or_select_secondary74_when_f80_bit2_clear_candidate();
s32 route_actor_by_stick();
s32 tick_actor_cdd_metric_and_enter_d8();
s32 tick_actor_cdd_metric_and_enter_d9();
void Char_CheckStandActions();
void Char_ChooseActionReadyRunning();
void Char_ChooseActionReadyTurningOnSpot();
void Char_ChooseActionReadyTurningRunning();
void Char_ChooseActionReadyTurningWalking();
void Char_ChooseActionReadyWalking();
void Char_ChooseActionStopping();
void Char_PrioritizeControls();
void Char_SteerPair();
void Char_StepClip101CRelease();
void PoseJob_Run();
void func_0055BCC0();
void func_00602610();
void func_006039C0();
void func_00603C10();
void func_00603ED0();
void func_00604250();
void func_00604720();
void func_006227C0();
void func_006FA250();
void func_006FA960();
void func_006FABB0();
void func_006FADD0();
void func_006FB020();
void func_006FB080();
void func_006FB410();
void func_006FB7B0();
void func_006FB9F0();
void func_006FBAE0();
void func_006FBEC0();
void func_006FC2D0();
void func_006FC910();
void func_006FCB30();
void func_006FCCF0();
void func_006FCEC0();
void func_006FCFF0();
void func_006FD260();
void func_00713EE0();
void func_00714160();
void func_00714410();
void func_007144D0();
void func_00714650();
void tick_message64_then_flag60();

void (*gActionOneStepChecks[296])(ActorD *) = {
    (void (*)(ActorD *))Char_CheckStandActions, (void (*)(ActorD *))Char_ChooseActionTurningOnSpot,
    (void (*)(ActorD *))Char_ChooseActionTurningOnSpot, (void (*)(ActorD *))Char_ChooseActionWalking,
    (void (*)(ActorD *))Char_ChooseActionTurningWalking, (void (*)(ActorD *))Char_ChooseActionTurningWalking,
    (void (*)(ActorD *))Char_ChooseActionRunning, (void (*)(ActorD *))Char_ChooseActionTurningRunning,
    (void (*)(ActorD *))Char_ChooseActionTurningRunning, (void (*)(ActorD *))func_00620E30,
    (void (*)(ActorD *))Char_ChooseActionTurningBackingAway, (void (*)(ActorD *))Char_ChooseActionTurningBackingAway,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))Char_ChooseActionSteps0F1034, (void (*)(ActorD *))Char_ChooseActionSteps0F1034,
    (void (*)(ActorD *))route_actor_by_stick, (void (*)(ActorD *))func_006A3F90, (void (*)(ActorD *))func_00620160,
    (void (*)(ActorD *))func_00620160, (void (*)(ActorD *))Char_ChooseActionStopping,
    (void (*)(ActorD *))func_006212A0, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))Char_CheckStep1AConfirm, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))Char_CheckStep1DConfirm, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))check_player_zones_and_idle, (void (*)(ActorD *))check_player_zones_and_idle,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_006227C0,
    (void (*)(ActorD *))check_player_zones_and_idle, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))Char_CheckStep2CInterrupt_f2, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))check_player_zones_and_idle,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))check_player_zones_and_idle,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))Char_ChooseActionSteps0F1034, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00621630, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))check_player_zones_and_idle, (void (*)(ActorD *))func_006213F0,
    (void (*)(ActorD *))Char_CheckObstacleInStep3A, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00604CA0, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))Char_CheckStepEndButton,
    (void (*)(ActorD *))Char_CheckStepEndButton, (void (*)(ActorD *))Char_CheckStepEndButton,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620160, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))Char_PrioritizeControls, (void (*)(ActorD *))Char_ChooseActionReadyTurningOnSpot,
    (void (*)(ActorD *))Char_ChooseActionReadyTurningOnSpot, (void (*)(ActorD *))Char_ChooseActionReadyWalking,
    (void (*)(ActorD *))Char_ChooseActionReadyTurningWalking,
    (void (*)(ActorD *))Char_ChooseActionReadyTurningWalking, (void (*)(ActorD *))Char_ChooseActionReadyRunning,
    (void (*)(ActorD *))Char_ChooseActionReadyTurningRunning,
    (void (*)(ActorD *))Char_ChooseActionReadyTurningRunning, (void (*)(ActorD *))func_006222E0,
    (void (*)(ActorD *))func_00622430, (void (*)(ActorD *))func_00622430, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))Char_StepClip101CRelease, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00604B00, (void (*)(ActorD *))func_00604B80,
    (void (*)(ActorD *))func_00620160, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00601D60, (void (*)(ActorD *))func_00601D70, (void (*)(ActorD *))func_00601D80,
    (void (*)(ActorD *))func_00601E60, (void (*)(ActorD *))func_00601E70, (void (*)(ActorD *))func_00601E80,
    (void (*)(ActorD *))func_00601EA0, (void (*)(ActorD *))func_00601EA0, (void (*)(ActorD *))func_00601EA0,
    (void (*)(ActorD *))preempt_actor_category_zero_control, (void (*)(ActorD *))preempt_actor_control_chain,
    (void (*)(ActorD *))preempt_actor_control_chain,
    (void (*)(ActorD *))preempt_actor_control_chain_or_select_secondary74_when_f80_bit1_clear_candidate,
    (void (*)(ActorD *))preempt_actor_control_chain_or_select,
    (void (*)(ActorD *))preempt_actor_control_chain_or_select,
    (void (*)(ActorD *))preempt_actor_reduced_control_chain_or_select_secondary74_when_f80_bit2_clear_candidate,
    (void (*)(ActorD *))preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate,
    (void (*)(ActorD *))preempt_actor_control_or_select_secondary74_or7a_by_f80_bit2_candidate,
    (void (*)(ActorD *))func_00602590, (void (*)(ActorD *))func_006025A0, (void (*)(ActorD *))init_actor_frame_counts,
    (void (*)(ActorD *))func_00602600, (void (*)(ActorD *))func_00602610, (void (*)(ActorD *))func_00602810,
    (void (*)(ActorD *))func_00602860, (void (*)(ActorD *))func_0055BEF0, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_006028B0,
    (void (*)(ActorD *))func_006028C0, (void (*)(ActorD *))func_00602910, (void (*)(ActorD *))func_00602920,
    (void (*)(ActorD *))func_00602970, (void (*)(ActorD *))func_00602980, (void (*)(ActorD *))func_00602990,
    (void (*)(ActorD *))func_00602990, (void (*)(ActorD *))handle_zone_action_phase,
    (void (*)(ActorD *))handle_zone_action_phase, (void (*)(ActorD *))func_00602AC0,
    (void (*)(ActorD *))func_00602AC0, (void (*)(ActorD *))func_00602AC0, (void (*)(ActorD *))func_00602AC0,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))Char_SteerPair,
    (void (*)(ActorD *))Char_SteerPair, (void (*)(ActorD *))Char_SteerPair, (void (*)(ActorD *))Char_SteerPair,
    (void (*)(ActorD *))Char_SteerPair, (void (*)(ActorD *))Char_SteerPair, (void (*)(ActorD *))Char_SteerPair,
    (void (*)(ActorD *))Char_SteerPair, (void (*)(ActorD *))Char_SteerPair, (void (*)(ActorD *))Char_SteerPair,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_006039C0, (void (*)(ActorD *))func_006039C0,
    (void (*)(ActorD *))func_006039C0, (void (*)(ActorD *))func_006039C0, (void (*)(ActorD *))func_006039C0,
    (void (*)(ActorD *))func_006039C0, (void (*)(ActorD *))func_006039C0, (void (*)(ActorD *))func_006039C0,
    (void (*)(ActorD *))func_006039C0, (void (*)(ActorD *))func_006039C0,
    (void (*)(ActorD *))check_player_zones_and_idle, (void (*)(ActorD *))func_00603C10,
    (void (*)(ActorD *))func_00603ED0, (void (*)(ActorD *))func_00604230, (void (*)(ActorD *))func_00604240,
    (void (*)(ActorD *))func_00604250, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00604720,
    (void (*)(ActorD *))Char_SteerPair, (void (*)(ActorD *))func_006049E0, (void (*)(ActorD *))func_00604AC0,
    (void (*)(ActorD *))func_00604B40, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))check_virus_gauge_full,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))choose_phase_three_or_four_from_scripted_probability_or_frame120_to130_input_window,
    (void (*)(ActorD *))func_0055BA30, (void (*)(ActorD *))func_0055BA40, (void (*)(ActorD *))func_0055BA50,
    (void (*)(ActorD *))func_0055BA60, (void (*)(ActorD *))func_0055BA70, (void (*)(ActorD *))func_0055BB50,
    (void (*)(ActorD *))func_0055BB60, (void (*)(ActorD *))func_0055BCA0, (void (*)(ActorD *))func_0055BCB0,
    (void (*)(ActorD *))func_0055BCC0, (void (*)(ActorD *))func_0055BED0, (void (*)(ActorD *))func_0055BEE0,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))consume_control_requests_then_choose_d0_d1_or_primary_three_state14,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_005582B0,
    (void (*)(ActorD *))func_00558300, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110,
    (void (*)(ActorD *))tick_actor_cdd_metric_and_enter_d8, (void (*)(ActorD *))tick_actor_cdd_metric_and_enter_d9,
    (void (*)(ActorD *))Char_ChooseNoActionInStepD9, (void (*)(ActorD *))Char_ChooseNoActionInStepDA,
    (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))func_00620110, (void (*)(ActorD *))Char_SteerPair,
    (void (*)(ActorD *))func_006025B0, (void (*)(ActorD *))Char_ChooseNoActionInStepDF,
    (void (*)(ActorD *))func_00601E90, (void (*)(ActorD *))func_006DEF60, NULL, NULL, (void (*)(ActorD *))0x140001,
    (void (*)(ActorD *))0xff1cff11, NULL, (void (*)(ActorD *))0xc1200000, NULL, NULL, NULL, NULL, NULL,
    (void (*)(ActorD *))0xc1200000, NULL, NULL, NULL, NULL, NULL, NULL, (void (*)(ActorD *))0x140001,
    (void (*)(ActorD *))0xff1cff10, NULL, (void (*)(ActorD *))0xc1200000, NULL, NULL, NULL, NULL, NULL,
    (void (*)(ActorD *))0xc1200000, NULL, NULL, NULL, NULL, NULL, NULL, NULL, (void (*)(ActorD *))0xc1200000,
    (void (*)(ActorD *))0x41200000, (void (*)(ActorD *))0x41f00000, (void (*)(ActorD *))0x5, NULL,
    (void (*)(ActorD *))0xc1200000, NULL, (void (*)(ActorD *))0x41f00000, (void (*)(ActorD *))0x13, NULL, NULL, NULL,
    (void (*)(ActorD *))0xbf800000, NULL, NULL, NULL, (void (*)(ActorD *))0xc1200000, (void (*)(ActorD *))0x41200000,
    (void (*)(ActorD *))0x42200000, (void (*)(ActorD *))0x5, NULL, (void (*)(ActorD *))0xc1200000, NULL,
    (void (*)(ActorD *))0x42200000, (void (*)(ActorD *))0x13, NULL, NULL, NULL, (void (*)(ActorD *))0xbf800000, NULL,
    NULL, NULL, NULL, NULL, (void (*)(ActorD *))0x428c0000,
};

u8 gEffectMasks[16] = {
    0, 0, 0, 0, 0, 255, 0, 255, 0, 0, 1, 1,
    1, 3, 1, 1,
};

void (*jtbl_0074EE20[20])(Enemy *t) = {
    (void (*)(Enemy *t))func_006FA250, (void (*)(Enemy *t))func_006FA960, (void (*)(Enemy *t))func_006FABB0,
    (void (*)(Enemy *t))func_006FADD0, (void (*)(Enemy *t))func_006FB020, (void (*)(Enemy *t))func_006FB080,
    (void (*)(Enemy *t))func_006FB410, (void (*)(Enemy *t))func_006FB7B0, (void (*)(Enemy *t))func_006FB9F0,
    (void (*)(Enemy *t))func_006FBAE0, (void (*)(Enemy *t))func_006FBEC0, (void (*)(Enemy *t))PoseJob_Run,
    (void (*)(Enemy *t))func_006FC2D0, (void (*)(Enemy *t))func_006FC910, (void (*)(Enemy *t))func_006FCB30,
    (void (*)(Enemy *t))func_006FCCF0, (void (*)(Enemy *t))func_006FCEC0, (void (*)(Enemy *t))func_006FCFF0,
    (void (*)(Enemy *t))tick_message64_then_flag60, (void (*)(Enemy *t))func_006FD260,
};

void (*jtbl_00750F80[8])(Enemy *t) = {
    (void (*)(Enemy *t))func_00713EE0, (void (*)(Enemy *t))func_00714160, (void (*)(Enemy *t))func_00714410,
    (void (*)(Enemy *t))func_007144D0, (void (*)(Enemy *t))func_00714650, NULL, NULL, NULL,
};

void Zombie_ChaseLoop();
void Zombie_ChaseSetOff();
void Zombie_ChaseStart();
void Zombie_IdleLoop();
void Zombie_WaitThenReact();
void func_006757F0();

void (*gZombieIdlePieces[3])(Enemy *t) = {
    (void (*)(Enemy *t))func_006757F0, (void (*)(Enemy *t))Zombie_IdleLoop, (void (*)(Enemy *t))Zombie_WaitThenReact,
};

/* Zombie_Chase */
void (*gZombieChasePieces[3])(Enemy *t) = {
    (void (*)(Enemy *t))Zombie_ChaseStart, (void (*)(Enemy *t))Zombie_ChaseSetOff,
    (void (*)(Enemy *t))Zombie_ChaseLoop,
};

void Enemy_RunStepWhileTargetInMotionB0();
void Zombie_Drop();
void Zombie_HalfTurnGrab();
void Zombie_MoveKind7();
void Zombie_MoveStepOffFloor();
void Zombie_NoLungeStep(void);
void Zombie_PlacedGrab();
void Zombie_ReachGrab();
void Zombie_RunMoveStep();
void Zombie_SecondGrab();
void Zombie_Swipe();
void Zombie_ThirdGrab();
void Zombie_TurnAttack();
void Zombie_TurnGrab();
void f2_func_0067C1A0();
void func_0067B130();

/* Zombie_RunGrab */
void (*gZombieGrabSteps[13])(ActorF2 *) = {
    (void (*)(ActorF2 *))Enemy_RunStepWhileTargetInMotionB0, (void (*)(ActorF2 *))Zombie_SecondGrab,
    (void (*)(ActorF2 *))Zombie_ThirdGrab, (void (*)(ActorF2 *))Zombie_TurnGrab,
    (void (*)(ActorF2 *))Zombie_NoLungeStep, (void (*)(ActorF2 *))Zombie_ReachGrab,
    (void (*)(ActorF2 *))Zombie_HalfTurnGrab, (void (*)(ActorF2 *))func_0067B130,
    (void (*)(ActorF2 *))Zombie_PlacedGrab, (void (*)(ActorF2 *))Zombie_TurnAttack, (void (*)(ActorF2 *))Zombie_Drop,
    (void (*)(ActorF2 *))Zombie_Swipe, (void (*)(ActorF2 *))f2_func_0067C1A0,
};

/* Zombie_Move */
void (*gZombieMoveByKind[11])(ActorF2 *a) = {
    (void (*)(ActorF2 *a))Zombie_RunMoveStep, (void (*)(ActorF2 *a))Zombie_RunMoveStep,
    (void (*)(ActorF2 *a))Zombie_RunMoveStep, (void (*)(ActorF2 *a))Zombie_MoveStepOffFloor,
    (void (*)(ActorF2 *a))Zombie_MoveStepOffFloor, (void (*)(ActorF2 *a))Zombie_RunMoveStep,
    (void (*)(ActorF2 *a))Zombie_RunMoveStep, (void (*)(ActorF2 *a))Zombie_MoveKind7,
    (void (*)(ActorF2 *a))Zombie_RunMoveStep, (void (*)(ActorF2 *a))Zombie_RunMoveStep,
    (void (*)(ActorF2 *a))Zombie_RunMoveStep,
};

/* Runs one frame of this enemy: finds the distance and angle to its target, runs the handler for its current
   action, marks it as down once its health is gone and sends what changed to the other players.
   File 2 only. */
void Enemy_RunFrameByAction(Thing *t) {
    void *target;

    t->moveFlags = 0x17;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->tellOthers = 0;
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Thing_GetTargetAngle(t, target);
    }
    D_00715C60[t->act[0]](t);
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
}

/* Switches the enemy to a new action and remembers the old one. Action 1 also picks a random variant and a wait of
   one to two seconds.
   File 2 only. */
void func_00548D70(Thing *t, u8 state) {
    t->prevAct[0] = t->act[0];
    t->act[0] = state;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    if (t->act[0] == 1) {
        t->act[3] = random_number(1) & 3;
        *(s16 *)t->unkC = ((t->act[3] >> 1) & 1) + 1;
        t->timer1 = (random_number(1) % 0x3C + 0x3C) / gFrameStep;
    }
    t->tellOthers = 0x18;
}

/* Step 0xD9 of action 1 never chooses a new action: it always returns 0.
   File 2 only. */
s32 Char_ChooseNoActionInStepD9(void) {
    return 0;
}

/* Step 0xDA of action 1 never chooses a new action: it always returns 0.
   File 2 only. */
s32 Char_ChooseNoActionInStepDA(void) {
    return 0;
}

/* Counts down this enemy's idle wait on the machine that owns its room. When the wait ends it makes the enemy's
   next move and sets a new wait of three to five seconds.
   File 2 only. */
void Enemy_TickWaitAsRoomOwner(Thing *t) {
    u8 me;

    t->noHitTimer = 0xFF;
    func_00551560(t);
    me = gGame.playerNo;
    if (me == get_first_room_owner(t->scenario) && t->act[1] == 0) {
        if (--*(s16 *)t->unk10 < 0) {
            func_00551360(t);
            *(s16 *)t->unk10 = (random_number(1) % 0x78 + 0xB4) / gFrameStep;
            t->tellOthers = 1;
        }
    }
}

/* A task that drops an effect 51 units a frame. When it is below the floor it plays sound 1 where it landed and
   ends.
   File 2 only. */
void func_00553FE0(FallTask *t) {
    Thing *owner = t->owner;
    u8 kind;

    switch (t->state) {
    case 0:
        t->state++;
        Effect_StartBelowActor(t);
    case 1:
        t->pos[1] -= 51.0f;
        t->floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (t->pos[1] < t->floor) {
            *(Vec3 *)owner->pos = *(Vec3 *)t->pos;
            request_spatial_actor_sound_bank12(owner, 1, 0);
            *(Vec3 *)owner->pos = *(Vec3 *)owner->prevPos;
            t->state++;
            t->flags |= 1;
            clear_pose_work_active_and_render_flags_then_return_pool_record(t);
        }
        break;
    }
}

/* A task that plays a sound each time it is triggered, at most once every quarter of a second, and ends when its
   event flag is set.
   File 2 only. */
void func_005540D0(FlagSoundFx *fx) {
    s16 id;
    u32 word;

    switch (fx->state) {
    case 0:
        fx->state++;
        fx->visible = 1;
        fx->wait = 0;
        break;
    }
    if (fx->wait > 0) {
        fx->wait--;
    }
    if (fx->wait <= 0 && fx->trigger != 0) {
        fx->trigger = 0;
        request_bank2_sound_remapped(fx->pos, 0x36);
        fx->wait = 0xF;
    }
    id = fx->flag;
    word = gEventFlags[id >> 5];
    if (word & (1 << (id & 0x1F))) {
        fx->flags |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(fx);
    }
}

/* A task that plays one of two sounds, picked at random, each time it is triggered and ends when its time is up.
   File 2 only. */
void func_005541A0(SoundFx *fx) {
    switch (fx->state) {
    case 0:
        fx->state++;
        fx->visible = 1;
        break;
    }
    if (fx->trigger != 0) {
        fx->trigger = 0;
        request_bank2_sound_remapped(fx->pos, (random_number(1) & 1) + 0x88);
    }
    /* @bug: the trigger was cleared just above, so its test here never holds and only the timer ends the task. */
    if (fx->trigger != 0 || --fx->timer <= 0) {
        fx->flags |= 1;
        clear_pose_work_active_and_render_flags_then_return_pool_record(fx);
    }
}

/* Ends this job at once. It is slot 0 of a job table that does nothing else.
   File 2 only. */
void Job_EndAtOnceA(Job *job) {
    Job_Clear(job);
}

/* Ends this job at once. It is slot 1 of a job table that does nothing else.
   File 2 only. */
void Job_EndAtOnceB(Job *job) {
    Job_Clear(job);
}

/* The task of a special item's text. It asks the player to confirm with the item's name and a prompt. On yes it
   files the item among the facts collected and takes the item's marker away.
   File 2 only. */
void Item_RunTextTask(Job *task) {
    ItemTextData *d = (ItemTextData *)task->args;
    char text[0x100];
    DrawObjFull *player;
    char *name;

    set_callback_cancel_phase((u8 *)task, 3, 1);
    if (D_0048C01D[0] != 0) {
        task->step = 3;
    }
    task->unk3 = 3;
    player = &gPlayers[gGamePlayerNo[0]];
    switch (task->step) {
    case 0:
        task->step = 1;
        initialize_confirmation_selection_and_register_draw_callback_candidate(task, 1);
        break;
    case 1:
        tick_confirmation_input_and_route_parent_task_phase_candidate(task, 2, 3);
        display_two_cached_confirmation_strings(1);
        name = get_message_table_entry_text(d->itemId);
        if (name != NULL) {
            sprintf(text, D_00751880, name, get_interaction_prompt_string(0x1D));
        }
        create_text_message_unless_suppressed(0, 0x50, 0x17C, 1, 0x18, text);
        create_text_message_unless_suppressed(0, 0x50, 0x198, 1, 0x18, get_interaction_prompt_string(0x1E));
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        gPlayers[gGamePlayerNo[0]].reactionPending = 2;
        break;
    case 2:
        D_00491166[D_00490109[0]] = d->itemId;
        D_00490109[0]++;
        d->target->unk3C = 0;
        task->step = 3;
        TimedText_ShowMode2WithPriority(0x1F, 0x3C, 2);
        break;
    case 3:
        Actor_QueueReaction(player, 0);
        Job_Clear(task);
        break;
    }
}

/* Finds the job of this character that runs the function in the table slot D_00718828, marks it and steps it once.
   File 2 only. */
void func_00590380(Thing *t) {
    Job *j;
    s32 i;
    u32 fn;

    j = gJobs[is_session_offline() == 1 ? t->kind : 0];
    fn = D_00718828[0];
    for (i = 0; i < 10; j++, i++) {
        if (j->active != 0 && (u32)j->fn == fn && t->kind == j->player) {
            j->unk7[0] = 1;
            func_00590010(j, t);
            return;
        }
    }
}

/* Ends this job at once. It fills most slots of a job table that has one real entry.
   File 2 only. */
void Job_EndAtOnceC(Job *job) {
    Job_Clear(job);
}

/* Ends the character's kind-1 job in slot 7. Offline each character has its own jobs; online ours are the first.
   File 2 only. */
void Char_EndSlot7Job(Thing *o) {
    Job *j;

    if (is_session_offline() == 1) {
        j = &gJobs[o->kind][7];
    } else {
        j = &gJobs[0][7];
    }
    if (o->kind == j->player && j->active != 0 && j->slot == 7 && j->kind == 1) {
        j->count = 1;
        finish_pose_request_clear_two_session_flags_and_recycle_candidate(j, o);
    }
}

/* Does nothing: it is the handler of collision proxy type 10.
   File 2 only. */
void CollisionProxy_DoNothingForType10(void) {
}

/* Kills a character: puts it down (action 4), makes it drop what it holds and tells the other players.
   File 2 only. */
void Char_KillAndDropItems(DrawObjFull *o) {
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->status |= 0x210000;
        o->hp = 0;
        o->status |= 0x40;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        break;
    }
}

/* Passes the character and a model number straight on to the function that sets the model.
   File 2 only. */
void Char_ForwardSetModel(void *o, u8 model) {
    func_0059D490(o, model);
}

/* Runs one helper in two steps of a character: action 1 step 0xBA and action 4 step 9.
   File 2 only. */
void func_005A39E0(Thing *t) {
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0xBA:
            func_005A36D0(t);
            break;
        }
        break;
    case 4:
        switch (t->act[1]) {
        case 9:
            func_005A36D0(t);
            break;
        }
        break;
    }
}

/* Makes a hit harmless when the character holds the charm, or when the difficulty is the lowest and a game option
   is off. Six reactions are turned into the plain one.
   File 2 only. */
void func_005A3A60(HitView *o) {
    if (Char_FindItemSlot((DrawObjFull *)o, 0x1A4) != 0 || (!(gGame.unkC6 & 8) && gGame.difficulty == 0)) {
        switch (o->reaction) {
        case 0x45:
        case 0x48:
        case 0x4B:
        case 0x4C:
        case 0x51:
        case 0x54:
            o->reaction = 0;
            o->unk140 = 2;
            o->flags &= 0xF7;
            break;
        }
    }
}

/* Moves the four motion tracks of an actor on by one step, blends them by the weight given and, for a character,
   notes whether its motion has passed its marked frame.
   File 2 only. */
s32 advance_four_animation_bank_channels_then_blend_and_publish_class_zero_motion_flags_candidate(DrawObjFull *o, f32 speed, f32 w) {
    s32 r;
    dispatch_actor_category_cleanup_candidate(o, speed);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 1, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 1);
    advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 1, speed, 0);
    r = (u8)advance_and_evaluate_actor_animation_channel_in_bank_candidate(o, 0, speed, 0);
    o->unk1F8 = w;
    o->unk218 = w;
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 1, w, 1.0f - w);
    blend_actor_primary_and_secondary_channel_nodes_candidate(o, 0, o->unk1F8, 1.0f - o->unk1F8);
    if (o->type == 0) {
        if (o->motionMark != 0) {
            o->motionPassed = o->unk1E4 >= o->motionMark ? 0x80 : 0;
            if (o->kind == gGamePlayerNo[0]) {
                o->motionPassed |= (o->ctrl.cur & 0xF3F) ? 0x40 : 0;
            }
        } else {
            o->motionPassed = 0;
        }
    }
    return r;
}

/* Tells which way the floor ahead slopes against the character's heading: 0xFF when there is no suitable floor
   ahead, otherwise 2, 0 or 1 by the turn between them.
   File 2 only. */
u8 classify_actor_yaw_relative_to_queried_surface_up_axis_projection_candidate(DrawObjFull *o) {
    f32 n[4];
    f32 p[4];
    f32 m[16];
    f32 v[3];
    u32 i;
    s32 d;
    u8 r = 0xFF;

    if (Char_IsFloorKind1Ahead(o, p) == 1) {
        Coll_PutOnFloor(p, m, 0xFF);
        v[1] = 1.0f;
        v[0] = 0.0f;
        v[2] = 0.0f;
        flvecApplyMat33(n, v, m);
        if (n[0] == 0.0f) {
            n[0] = kTinyX;
        }
        d = (s16)flAbs((s16)(o->unk92 - (s16)flConvertRtoS(flArcTan2(n[0], n[2])))) & 0xFFFF;
        for (i = 0; i < 2; i++) {
            if (d < D_0023A8E8[i]) {
                break;
            }
        }
        switch (i) {
        case 0:
            r = 2;
            break;
        case 1:
            r = 0;
            break;
        case 2:
            r = 1;
            break;
        }
    }
    return r;
}

/* Passes the task on to the cleanup function for tasks.
   File 2 only. */
void func_005A90B0(void *task) {
    Task_FlickerThenFadeLight(task);
}

/* Shows the item a character holds in its hand. It waits a few frames (3 or 6, or 13 or 26 for the second kind of
   item), makes the item object and then keeps it on the character's hand joint every frame.
   File 2 only. */
void resolve_owner_resource_visual_content_delay_then_create_and_follow_joint_f_candidate(OwnerItemFx *fx) {
    DrawObjFull *owner = fx->owner;
    s16 id;
    u32 flags;
    s16 extra;

    switch (fx->step) {
    case 0:
        fx->step++;
        id = lookup_resource_compatibility_type_and_extra_halfword_candidate(&gRoomItems[owner->handItem], 0xC, &extra);
        if (id <= 0) {
            fx->step = 0xFF;
            return;
        }
        fx->item = id;
        flags = gItemInfo[Item_TypeOfId(id)].flags;
        if (flags & 0x400) {
            fx->delay = gOptionsHalfRate[0] != 0 ? 3 : 6;
            fx->unk4 = 0;
        } else if (flags & 0x800) {
            fx->delay = gOptionsHalfRate[0] != 0 ? 0xD : 0x1A;
            fx->unk4 = 1;
        } else {
            fx->step = 0xFF;
            return;
        }
    case 1:
        if (--fx->delay < 0) {
            fx->step++;
            fx->obj = ItemObj_New(fx->item, 0);
    case 2:
            Item_FollowBoneBasis(owner, fx, 0xF);
        }
    }
}

/* A task that follows an effect and, the first time its height falls to the watched level, plays one of two sounds
   where it is.
   File 2 only. */
void Task_SoundWhenEffectDrops(FollowTask *t) {
    Obj250L *fx;
    Vec3 at;

    switch (t->state) {
    case 0:
        fx = func_005ABAA0(t->id);
        t->owner = fx;
        t->prevY = fx->pos.y;
        t->state++;
    case 1:
        fx = t->owner;
        flmatGetTrans((f32 *)&at, (f32 *)fx->mtx);
        at.x += fx->pos.x;
        at.y += fx->pos.y;
        at.z += fx->pos.z;
        if (fx->pos.y <= t->level && t->prevY > t->level) {
            request_bank2_sound_remapped((f32 *)&at, t->sound + (random_number(1) & 1));
        }
        t->prevY = fx->pos.y;
        break;
    default:
        Task_Free(t);
        break;
    }
}

/* A task that follows an effect and plays one of two sounds when the effect's stage counter reaches the watched
   number.
   File 2 only. */
void Task_SoundAtEffectStage(FollowTask *t) {
    Vec3 at;

    switch (t->state) {
    case 0:
        t->owner = func_005ABAA0(t->id);
        t->state++;
    case 1:
        if (FIELD(t->owner, s16, 0xF6) == (u32)t->level) {
            /* @bug: `at` is never set, so the sound plays wherever the stack says. */
            request_bank2_sound_remapped((f32 *)&at, t->sound + (random_number(1) & 1));
        }
        break;
    default:
        Task_Free(t);
        break;
    }
}

/* A task that counts down the allowance of its owner's kind and ends one frame after it runs out. It ends at once
   when the owner is gone or has no health.
   File 2 only. */
void func_005ABAE0(OwnerTask *t) {
    Thing *owner = t->owner;
    s8 *counter;

    if (owner == NULL || owner->hp <= 0 || D_003AEF75[0] != 0) {
        t->state = 0xFF;
    }
    switch (t->state) {
    case 0:
        counter = &D_3134E4[owner->kind];
        if (--*counter < 0) {
            t->state++;
        }
        break;
    default:
        Task_Free(t);
        break;
    }
}

/* Starts effect 0x41 at a bone of the actor at the actor's own height, scaled by `scale` unless that is 1.
   File 2 only. */
void func_005B0640(Thing *o, s32 bone, f32 scale) {
    f32 at[3];
    Obj250L *fx;
    Slot1468 *model = o->model;

    at[0] = ((FlBone **)model->blockTable)[bone]->world[3][0];
    at[1] = o->pos[1];
    at[2] = ((FlBone **)model->blockTable)[bone]->world[3][2];
    fx = Effect_Spawn(NULL, at, -1, 0x41, 0, 0x1A193,
        Effect_UpdateSimple);
    if (fx != NULL && scale != 1.0f) {
        fx->velocity[2] = scale;
        fx->velocity[1] = scale;
        fx->velocity[0] = scale;
    }
}

/* Puts effect 0x89 just above the floor below a point, but only where that floor is of kind 0x81.
   File 2 only. */
void spawn_surface_effect89(f32 *pos) {
    Vec3 p;
    u8 kind;
    Obj250L *fx;

    p = *(Vec3 *)pos;
    p.y += 300.0f;
    p.y = Coll_GetFloorHeight((f32 *)&p, &kind, 0x81);
    if (kind == 0x81) {
        p.y += 2.0f;
        fx = Effect_Spawn(NULL, (f32 *)&p, 0xFF, 0x89, 0, 0x1A193,
            Effect_UpdateSimple);
        if (fx != NULL) {
            fx->unk23E = 0x80;
            Effect_SetDefaultTint(fx);
        }
    }
}

/* Puts a tinted effect (0x1E, 300 frames) just above the floor of kind 0x81 below a point, when the character
   stands at or below that floor.
   File 2 only. */
void Effect_SpawnTintedAtSurface(DrawObjFull *t, f32 *pos) {
    Vec3 p;
    u8 kind;
    Obj250L *fx;

    p = *(Vec3 *)pos;
    p.y += 200.0f;
    p.y = Coll_GetFloorHeight((f32 *)&p, &kind, 0x81);
    if (kind == 0x81 && t->pos[1] <= p.y) {
        p.y += 3.0f;
        fx = Effect_Spawn(NULL, (f32 *)&p, 0xFF, 0x1E, 0, 0x1A193,
            Effect_UpdateThenFadeOut);
        if (fx != NULL) {
            Effect_SetTint(fx, D_00239CF0, 0.0f, 0.0f);
            fx->scale = D_00239D80;
            fx->unk23E |= 0x100;
            fx->timer0 = 0;
            fx->timer3 = 0x12C;
            fx->unkF0 = D_00239CCC;
        }
    }
}

/* Starts an effect like func_005B2910 and then scales it and tints it, each only when asked.
   File 2 only. */
void Effect_StartScaledAndTinted(s32 id, Mat44 *m, f32 *ofs, s16 life, f32 scale, f32 *tint) {
    Obj250L *fx;

    fx = func_005B2910(id, m, ofs, life);
    if (fx != NULL) {
        if (scale != 1.0f) {
            fx->velocity[2] = scale;
            fx->velocity[1] = scale;
            fx->velocity[0] = scale;
            fx->unk23E = 4;
        }
        if (tint != NULL) {
            Effect_SetTint(fx, tint[0], tint[1], tint[2]);
            if (tint[3] != 1.0f) {
                fx->unk23E |= 0x100;
                fx->scale = tint[3];
            }
        }
    }
}

/* Starts effect `id` at an offset from a matrix, or at the origin. A `life` other than 0 delays the start by that
   many frames. Returns the effect.
   File 2 only. */
Obj250L *func_005B2910(s32 id, Mat44 *m, f32 *ofs, s16 life) {
    f32 zero[3] = {0.0f, 0.0f, 0.0f};
    Obj250L *fx;

    if (ofs == NULL) {
        ofs = zero;
    }
    fx = Effect_Spawn(m, ofs, gEffectMasks[id], id, 0, 0x1A193,
        life != 0 ? (void *)Effect_WaitThenStart : (void *)Effect_UpdateSimple);
    if (fx != NULL) {
        fx->timer0 = life;
    }
    return fx;
}

/* Starts effect 0x6D at a point and, with it, a second effect that waits a random 0 to 9 frames.
   File 2 only. */
void Effect_StartPairAtPoint(f32 *pos) {
    Obj250L *fx;

    Effect_Spawn(NULL, pos, D_0071F5AD[0], 0x6D, 0, 0x1A193,
        Effect_UpdateStandard);
    if ((fx = Effect_AllocForId(0x75)) != NULL) {
        fx->active = 1;
        fx->visible = 0;
        fx->update = func_00563A60;
        fx->draw = func_00341EB0;
        fx->kind = 0x35;
        fx->pos = *(Vec3 *)pos;
        fx->timer0 = fx->timer1 = random_number(1) % 10;
    }
}

/* Starts three effects around a point: one 30 units above it and two at it, the second held back for 3 frames.
   File 2 only. */
void Effect_StartThreeAroundPoint(f32 *pos) {
    Vec3 high;
    Obj250L *fx;

    high = *(Vec3 *)pos;
    high.y += 30.0f;
    Effect_SpawnStandard(NULL, (f32 *)&high, D_0071F5C7[0], 0x87, 0,
        0x1A193);
    Effect_SpawnStandard(NULL, pos, D_0071F5D2[0], 0x92, 0, 0x1A193);
    fx = Effect_SpawnStandard(NULL, pos, D_0071F5D2[0], 0x92, 0,
        0x1A193);
    if (fx != NULL) {
        fx->timer0 = 3;
    }
}

/* Plays the sounds, footsteps and attacks that go with each motion of enemy type 41 as its listed frames pass.
   Variant 1 has sounds of its own and no footsteps.
   File 2 only. */
void Enemy41_PlayMotionEvents(MotionActor *t, f32 speed) {
    if (t->unkBD2 != 1) {
        switch ((u16)t->layers[0].motion) {
        case 0x64:
            Enemy_PlayVariedSoundAtFrame(0x5A, t, 0x35, 1, speed);
            break;
        case 0x6E:
            if (Enemy_PlayVariedSoundAtFrame(0x20, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x36, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x5A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x94, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x6F:
            if (Enemy_PlayVariedSoundAtFrame(0x3A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x5E, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x78, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x70:
            if (Enemy_PlayVariedSoundAtFrame(0xE, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x73:
            if (Enemy_PlayVariedSoundAtFrame(0xC, t, 2, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x20, t, 2, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x78, t, 2, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x94, t, 2, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x7B:
            if (Enemy_PlayVariedSoundAtFrame(8, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x28, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x4A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x6A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x82:
            if (t->unk8 == 7 || t->unk8 == 8) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x3D, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x2B, speed);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x4A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x6E, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            Enemy_PlayVariedSoundAtFrame(0x16, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x14, t, 6, 0, speed);
            break;
        case 0x83:
            if (Enemy_PlayVariedSoundAtFrame(0x44, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x98, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0xE8, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x110, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0x89:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 0, 0xA0, speed);
            break;
        case 0x8A:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 2, 0, speed);
            Enemy_PlaySoundAtFrame(0, t, 0x1B, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(0xF8, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xC8:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x22, t, 0, 0xA1, speed);
            Enemy_PlaySoundAtFrame(0x20, t, 7, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x14, t, 0x33, 1, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x72, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x82, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xC9:
            Enemy_PlaySoundAtFrame(0x16, t, 0x37, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x3C, t, 0, 0xA3, speed);
            Enemy_PlaySoundAtFrame(0x3A, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0x8A, t, 0x33, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x88, t, 0, 0xA4, speed);
            Enemy_PlaySoundAtFrame(0x86, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0x82, t, 0x34, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(8, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x2C, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x74, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x10A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x122, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xCA:
            Enemy_PlaySoundAtFrame(0x84, t, 0x37, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xA0, t, 0, 0xA2, speed);
            Enemy_PlaySoundAtFrame(0x8E, t, 7, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x30, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0xA0, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x114, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xCC:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0, t, 0, 0xB1, speed);
            if (Enemy_PlayVariedSoundAtFrame(0xE, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x1A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x4C, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x5A, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xD2:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xAE, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x34, t, 0, 0xC8, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x38, t, 0, 0xAF, speed);
            Enemy_PlayVariedSoundAtFrame(0xE, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x14, t, 7, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x3C, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x3C, t, 7, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x1E, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x46, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0xA0, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xD3:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x94, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xB4, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD4, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x92, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xBA, t, 0, 0xB7, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD2, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xAC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xCC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xEC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x10E, t, 2, 0, speed);
            Enemy_PlaySoundAtFrame(0x44, t, 0x37, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x196, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0x1DE, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            Enemy_PlaySoundAtFrame(0x92, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0xB4, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0xDA, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0xF8, t, 7, 0, speed);
            Enemy_PlaySoundAtFrame(0x126, t, 7, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x92, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xB6, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xD6, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xFA, t, 0x33, 1, speed);
            break;
        case 0xD4:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, t, 0, 0xA6, speed);
            Enemy_PlaySoundAtFrame(0x40, t, 7, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x2A, t, 0x33, 1, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x36, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            if (Enemy_PlayVariedSoundAtFrame(0xAE, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        case 0xCB:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xA5, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x16, t, 7, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x24, t, 0, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x44, t, 0, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xA0, t, 0, 1, speed);
            break;
        case 0x14A:
            Enemy_PlaySoundAtFrame(0xE, t, 0x32, 0, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x114, t, 4, 0, speed)) {
                Actor_PlayKindSound(t, 0, 2);
            }
            break;
        case 0x14B:
            Enemy_PlayVariedSoundAtFrame(0x18, t, 0x30, 1, speed);
            if (Enemy_PlayVariedSoundAtFrame(0x28, t, 0, 1, speed)) {
                Actor_PlayKindSound(t, 0, 0);
            }
            break;
        }
    } else {
        switch ((u16)t->layers[0].motion) {
        case 0x64:
            Enemy_PlayVariedSoundAtFrame(0x5A, t, 0x35, 1, speed);
            break;
        case 0x6E:
            Enemy_PlayVariedSoundAtFrame(0x20, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x54, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x92, t, 0x10, 1, speed);
            break;
        case 0x6F:
            Enemy_PlayVariedSoundAtFrame(0x36, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x58, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x76, t, 0x10, 1, speed);
            break;
        case 0x73:
            Enemy_PlayVariedSoundAtFrame(0xC, t, 0x12, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x20, t, 0x12, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x78, t, 0x12, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x94, t, 0x12, 1, speed);
            break;
        case 0x82:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0x2B, speed);
            Enemy_PlayVariedSoundAtFrame(0x4A, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x6E, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x14, t, 0x16, 0, speed);
            break;
        case 0xCC:
            Enemy_PlayVariedSoundAtFrame(0xE, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x1A, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x4C, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x5A, t, 0x10, 1, speed);
            break;
        case 0xD2:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xAE, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x34, t, 0, 0xC8, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x38, t, 0, 0xAF, speed);
            Enemy_PlayVariedSoundAtFrame(0xE, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x14, t, 0x17, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x3C, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x3C, t, 0x17, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x1E, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x46, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xA8, t, 0x10, 1, speed);
            break;
        case 0xD3:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x94, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xB4, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD4, t, 0, 0xB4, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB5, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x92, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xBA, t, 0, 0xB7, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xD2, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xF6, t, 0, 0xB6, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xAC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xCC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xEC, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x10E, t, 2, 0, speed);
            Enemy_PlaySoundAtFrame(0x44, t, 0x37, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x196, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x1DE, t, 0x10, 1, speed);
            Enemy_PlaySoundAtFrame(0x92, t, 0x17, 0, speed);
            Enemy_PlaySoundAtFrame(0xB4, t, 0x17, 0, speed);
            Enemy_PlaySoundAtFrame(0xDA, t, 0x17, 0, speed);
            Enemy_PlaySoundAtFrame(0xF8, t, 0x17, 0, speed);
            Enemy_PlaySoundAtFrame(0x126, t, 0x17, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x92, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xB6, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xD6, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xFA, t, 0x33, 1, speed);
            break;
        case 0xD4:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x44, t, 0, 0xA6, speed);
            Enemy_PlayVariedSoundAtFrame(0x2A, t, 0x33, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x36, t, 0x10, 1, speed);
            Enemy_PlaySoundAtFrame(0x40, t, 0x17, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0xAE, t, 0x10, 1, speed);
            break;
        case 0xCB:
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x12, t, 0, 0xA5, speed);
            Enemy_PlayVariedSoundAtFrame(0x16, t, 0x33, 1, speed);
            Enemy_PlaySoundAtFrame(0x16, t, 0x17, 0, speed);
            Enemy_PlayVariedSoundAtFrame(0x24, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x44, t, 0x10, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0xA0, t, 0x10, 1, speed);
            break;
        case 0x14A:
            Enemy_PlaySoundAtFrame(0xE, t, 0x32, 0, speed);
            Enemy_PlaySoundAtFrame(0x114, t, 0x14, 0, speed);
            break;
        case 0x14B:
            Enemy_PlayVariedSoundAtFrame(0x18, t, 0x30, 1, speed);
            Enemy_PlayVariedSoundAtFrame(0x28, t, 0x10, 1, speed);
            break;
        }
    }
}

/* Action 2 of the crow, attacking: when it has a target it runs the function of its current step.
   File 2 only. */
void Crow_AttackF2(Thing *t) {
    if (t->target != NULL) {
        D_0071A1C8[t->act[1]](t);
    }
}

/* Attack sub-step 4 of the crow: it moves by its velocity and acceleration and spins; when the time is up it stops,
   starts motion 0xC and goes to the next sub-step.
   File 2 only. */
void Crow_AttackSpinFall(TurnView *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    func_003404F0(t->pos, t->pos, t->velocity);
    func_003404F0(t->velocity, t->velocity, t->accel);
    func_005B8020(t);
    t->rot[0] = t->rot[0] + t->rotVel[0];
    if (--t->timer <= 0) {
        t->act[2]++;
        t->rot[0] = 0;
        SetVector((Vec3 *)t->accel, 0.0f, D_00239D7C, 0.0f);
        SetVector((Vec3 *)t->velocity, 0.0f, 0.0f, 0.0f);
        Crow_SetMotion(t, 0xC, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

/* Attack sub-step 5 of the crow: it keeps moving; when its motion ends it turns round, starts motion 7 and goes to
   action 1, step 8.
   File 2 only. */
void Crow_AttackTurnAway(TurnView *t) {
    func_003404F0(t->pos, t->pos, t->velocity);
    func_003404F0(t->velocity, t->velocity, t->accel);
    func_005B8020(t);
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->rot[1] = t->rot[1] + 0x8000;
        Crow_SetMotion(t, 7, 20.0f);
        activate_actor_animation_track_banks(t);
        Crow_StartActionF2(t, 1, 8);
    }
}

/* When the crow's timer is set and it has fallen to its resting height, it runs its landing and clears the timer.
   File 2 only. */
void Crow_LandWhenOnFloor(Thing *t) {
    /* match: the test reads through an integer address, so the store does not share its base register. */
    if (*(s16 *)((s32)t + 0xC) != 0 && t->pos[1] <= FIELD(t, f32, 0xD40)) {
        func_005B29C0(t, 0);
        t->timer0 = 0;
    }
}

/* Chooses what the crow does about its target: it keeps flying (action 1, step 8) when the target is in a state it
   ignores, is not noticed within 800 units or interests it little; otherwise it attacks (action 2), with step 0 ten
   times in 16. With its timer set it climbs away.
   File 2 only. */
void Crow_ChooseActionF2(Thing *t) {
    DrawObjFull *target = t->target;

    if (target != NULL) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->timer3 != 0) {
            t->act[0] = 1;
            t->act[1] = 0xA;
        } else {
            if (t->interest[(u8)t->unkC25][t->targetIndex] < 250 || (target->status & 0x8DC8)) {
                t->act[0] = 1;
                t->act[1] = 8;
            } else if (Thing_Notices(t, target, 0x10000, 10, 800.0f) == 0) {
                t->act[0] = 1;
                t->act[1] = 8;
            } else if ((random_number(1) & 0xF) < 10) {
                t->act[0] = 2;
                t->act[1] = 0;
            } else {
                t->act[0] = 2;
                t->act[1] = 1;
            }
        }
        Crow_StartStepTimersF2(t);
        t->tellOthers = 1;
    }
}

/* Reads the step of a flying crow with a target and drops it. The read only keeps the registers as the original had
   them.
   File 2 only. */
static void Crow_ReadStepForMatchF2(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            *(volatile u8 *)&t->act[2];
        }
    }
}

/* Sets the timers a step starts with: in action 1 a random wait at step 0 and two to ten seconds at step 8.
   File 2 only. */
void Crow_StartStepTimersF2(Thing *t) {
    u8 phase;

    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        phase = t->act[1];
        switch (phase) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 8:
            t->timer1 = ((random_number(1) & 0xFFFF) % 9 + 2) * 0x3C / gFrameStep;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    Crow_ReadStepForMatchF2(t);
}

/* Shows one of the crow's first two model parts and hides the other, by the motion and, for three motions, by the
   frame.
   File 2 only. */
void Crow_ShowModelPartsF2(DrawObjFull *o) {
    switch (o->unk1F2) {
    case 0x96:
        if (o->unk1E4 < 10.0f) {
            o->unkF4[0] = 0;
            o->unkF4[1] = 1;
        } else {
            o->unkF4[0] = 1;
            o->unkF4[1] = 0;
        }
        break;
    case 0x12C:
    case 0x12D:
        if (o->unk1E4 < 1.0f) {
            o->unkF4[0] = 0;
            o->unkF4[1] = 1;
        } else {
            o->unkF4[0] = 1;
            o->unkF4[1] = 0;
        }
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        o->unkF4[0] = 0;
        o->unkF4[1] = 1;
        break;
    default:
        o->unkF4[0] = 1;
        o->unkF4[1] = 0;
        break;
    }
}

/* Runs the step check of the character's action 1 step, unless a status bit that blocks it is set.
   File 2 only. */
void Char_RunActionOneChecks(ActorD *a) {
    if (!(a->unkBBC.word & 4)) {
        func_00631CE0();
        gActionOneStepChecks[a->act[1]](a);
    }
}

/* Tells the other players about the zombie once, with an event number that depends on its type.
   File 2 only. */
void Zombie_SendEventOnceF2(ActorF2 *a) {
    if (a->unk4 == 0 || a->unk4 == 8) {
        if (a->unkBBF != 0) {
            send_once_actor_event_from_four_scenario_tables_candidate(a, 2);
            return;
        }
    }
    send_once_actor_event_from_four_scenario_tables_candidate(a, 0);
}

/* Action 1 of the zombie, moving: looks for a target (unless its flag says not to), shows the zombie and runs the
   handler for its kind.
   File 2 only. */
void Zombie_Move(ActorF2 *a) {
    if (a->unkBB4 != 1) {
        Enemy_UpdatePlayerInterest(a, a->unkBE4, a->unkBE8, a->unkCA8, a->unkD6D);
    }
    a->visible = 1;
    Thing_PickTarget(a, 0xFA0);
    D_00726820[a->unk4](a);
}

/* Action 1, step 0 (idling): runs the function of its current sub-step. Steps 0x15 and 0x16 use it as well.
   File 2 only. */
void Zombie_Idle(Thing *t) {
    jtbl_00726850[t->act[2]](t);
}

/* Action 1, step 2 (walking up a slope): File 2 does nothing here.
   File 2 only. */
void Zombie_WalkSlopePlus(void) {
}

/* Action 1, step 3 (walking down a slope): File 2 does nothing here.
   File 2 only. */
void Zombie_WalkSlopeMinus(void) {
}

/* Action 1, step 4 (chasing its target): runs the function of its current sub-step.
   File 2 only. */
void Zombie_Chase(Thing *t) {
    jtbl_007268B0[t->act[2]](t);
}

/* Action 2 of the zombie, grabbing: shows the zombie and runs the handler for its step, but only for step 0xB or
   when it has a target.
   File 2 only. */
void Zombie_RunGrab(ActorF2 *a) {
    u8 state;
    void *target = a->target;

    a->visible = 1;
    state = a->act[1];
    if (state == 0xB || target != NULL) {
        D_00726600[state](a);
    }
}

/* Tells whether a character is still in play for the enemy that asks: not in status 8 or 0x400, not out of the game
   and not in one special state. The name is a guess: the caller is not named yet.
   File 2 only. */
u8 Char_IsAvailableToEnemy(DrawObjFull *t) {
    if ((u32)t->status & 0x400) {
        return 0;
    }
    if (Char_IsOutOfGame(t, 0)) {
        return 0;
    }
    if ((u32)t->status & 8) {
        return 0;
    }
    return !test_actor_category_two_substate_forty_one_candidate(t);
}

/* Tells whether this machine owns the enemy's room, where the session asks for an owner.
   File 2 only. */
s32 Enemy_IsRoomOwnedHere(Thing *t) {
    return Enemy_IsRunByThisMachine(t);
}

/* Ends this effect job at once. It is one slot of the effect job table and does nothing else.
   File 2 only. */
void EffectJob_EndAtOnce(Job *job) {
    Job_Clear(job);
}

/* Runs the handler for the task's type from a table (one of the scenario tasks).
   File 2 only. */
void ScenarioTask_RunTypeHandlerA(Thing *t) {
    jtbl_0074EE20[t->type](t);
}

/* In step 0 hides the enemy, stops its shadow and starts motion 0x66 on all tracks.
   File 2 only. */
void Enemy_HideAtStart(ActorF2 *a) {
    switch (a->act[1]) {
    case 0:
        a->act[1]++;
        a->unkCE7 = 0xFF;
        a->visible = 0;
        a->castsShadow = 0;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(a, 0x66, 0.0f, 0.0f);
        break;
    }
}

/* Ends this job at once. It is slot 7 of a job table.
   File 2 only. */
void Job_EndAtOnceD(Job *job) {
    Job_Clear(job);
}

/* Ends this job at once. It is slot 9 of a job table.
   File 2 only. */
void Job_EndAtOnceE(Job *job) {
    Job_Clear(job);
}

/* Runs the handler for the task's type from a second table (scenario tasks of types 27, 29 and 30).
   File 2 only. */
void ScenarioTask_RunTypeHandlerB(Thing *t) {
    jtbl_00750F80[t->type](t);
}

/* Does nothing: the handler of the job slots that need none.
   File 2 only. */
void Job_DoNothing(void) {
}

#include "actor_f2.h"

/* Keeps the crow at or above its floor limit, finds the floor 500 units above its position down to it, and starts
   func_005B29C0 when it dropped through that floor (kind 0x81) this frame. The same as Actor_CheckSpecialFloor.
   File 2 only. */
void func_005B8020(void *arg) {
    ActorF2 *a = arg;
    u8 kind;
    Vec3 probe;

    if (a->floorKind != 0xFF) {
        if (!(a->floorY < a->pos[1])) {
            a->pos[1] = a->floorY;
        }
    }
    probe = *(Vec3 *)a->pos;
    probe.y += 500.0f;
    a->unkD40 = Coll_GetFloorHeight(&probe.x, &kind, 0x81);
    if (kind == 0x81) {
        if (!(a->prevPos[1] <= a->unkD40) && a->pos[1] <= a->unkD40) {
            func_005B29C0((Enemy *)a, 0);
        }
    }
}
