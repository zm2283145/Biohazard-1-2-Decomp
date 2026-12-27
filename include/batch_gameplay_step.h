#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > batch_gameplay_step.h */
#ifndef BATCH_GAMEPLAY_STEP_H
#define BATCH_GAMEPLAY_STEP_H

/* Shared views, data declarations, and prototypes for player, effect, collision, and job step routines. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "character.h"
#include "effect.h"
#include "job.h"
#include "model.h"
#include "object.h"

typedef struct ModelMotion ModelMotion;
typedef struct EffectChild EffectChild;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} StepVec3;

typedef struct {
    f32 m[16];
} Mat16Block;

typedef struct {
    u8 pad0[0x820];
    Mat16Block *bones[16];
} D0ModelView;

typedef struct {
    u8 pad0[8];
    u8 act0;
    u8 act1;
    u8 padA[0x34 - 0xA];
    D0ModelView *model;
    u8 pad38[0x212 - 0x38];
    u16 clip;
} D0OwnerView;

typedef struct {
    u8 pad0[8];
    u8 step;
    u8 pad9[3];
    s16 timer;
    s16 packed;
    u8 pad10[0x28 - 0x10];
    D0OwnerView *owner;
    u8 pad2C[0x70 - 0x2C];
    f32 pos[3];
} D0JointFx;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 sub;
    u8 pad5[7];
    s16 wait;
    u8 padE[4];
    s16 waitCopy;
    u8 pad14[0x24 - 0x14];
    void *owner;
    u8 pad28[0x23C - 0x28];
    s16 life;
} Burst7BChild;

typedef struct {
    s32 zero;
    f32 blend;
    s16 flags;
    u8 padA[0x20 - 0xA];
} PoseLayerSlot;

typedef struct {
    u8 pad0[0x34];
    ModelMotion **model;
    u8 pad38[0x1F4 - 0x38];
    PoseLayerSlot layers[4];
    u8 pad274[0x4E4 - 0x274];
    StepVec3 prevRoot;
    u8 pad4F0[0x4FC - 0x4F0];
    StepVec3 curRoot;
    u8 pad508[0x524 - 0x508];
    u8 layerCount;
    u8 pad525[CHR(0xBC8) - 0x525];
    s16 angA;                        /* 0xBC8 */
    u8 padBCA[CHR(0xCD4) - CHR(0xBC8) - 2];
    s16 angB;                        /* 0xCD4 */
} DirPoseActor;

typedef struct {
    u8 b[4];
} ScenarioFlagQuad;

typedef struct {
    u8 pad0[8];
    u8 act[4];
    u8 padC[6];
    s16 timer;
    u8 pad14[0x54F - 0x14];
    u8 motionKind;
    u8 pad550[0xCDD - 0x550];
    s8 cdd;
    u8 padCDE[0xF78 - 0xCDE];
    u32 pressedBtns;      /* 0xF78: buttons pressed this frame (ctrl.pressed) */
    u8 padF7C[4];
    u32 heldBtns;         /* 0xF80: buttons held (ctrl.cur) */
    u8 padF84[0xFF0 - 0xF84];
    u8 lockDir;
} CddActorView;

typedef struct {
    u8 pad0[2];
    u8 type;
    u8 kind;
    u8 pad4[4];
    u8 act[4];
    u8 padC[0x1E4 - 0xC];
    f32 frame0;
    u8 pad1E8[0x520 - 0x1E8];
    s16 clip;
    u8 pad522[CHR_VER(0xF78, 0xF88) - 0x522];   /* the controls: 0xF78, File 2 0xF88 */
    u32 pressedBtns;      /* 0xF78: buttons pressed this frame (ctrl.pressed) */
    u8 padF7C[4];
    u32 heldBtns;         /* 0xF80: buttons held (ctrl.cur) */
} MoveCtrlView;

typedef struct {
    u8 pad0[8];
    u8 act[4];
    u8 padC[0x548 - 0xC];
    s16 actionFlags;
    u8 pad54A[5];
    u8 motionKind;
    u8 pad550[0xB9C - 0x550];
    u8 lifeState;
    u8 padB9D[3];
    u32 status;
    u8 padBA4[0xC5E - 0xBA4];
    s16 downTimer;
} DownActorView;

extern StepVec3 D_006D79C0;
extern ScenarioFlagQuad D_006D5E80[];
extern ScenarioFlagQuad D_006D5EC0[];
extern s32 gScriptCounters[];
extern u8 D_0048BF7E[];

void Effect_SpawnGlint(f32 *pos, s16 *wait);
Obj250L *Effect_Spawn(
    Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Effect_UpdateWithSound(EffectChild *p);
void Actor_RunMotionEvents(DrawObjFull *o, f32 speed);
s8 Actor_AdvanceTrackAndEvaluate(DrawObjFull *o, u16 layer, f32 speed, s32 which);
void Actor_BlendTracks(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void consume_model_root_translation_delta(DrawObjFull *o, ModelMotion *a);
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 Char_CheckNothingAfterStickFlick(DrawObjFull *o);
s32 Char_LookUpMotionVariantEntry(DrawObjFull *o, s32 x);
s8 Player_ReduceMashCount(DrawObjFull *o);
void Char_Recover(DrawObjFull *o, s32 what);
s32 is_locally_controlled_actor(DrawObjFull *o);
void ItemMenu_CloseStatus(void);
s32 Player_SetHealthClass(DrawObjFull *obj);
void Char_DropHeldAndSetFlag400(DrawObjFull *o);

void Eff_StepBonePeriodicD0(Obj250L *fxIn);
void Eff_SpawnJitterBurst7B(void *owner, f32 *pos, s32 baseDelay,
        s32 fast);
u8 Char_StepDirectionalPose(DrawObjFull *actor, f32 speed);
void Job_StepRoom18VisitGate(Job *j);
s32 Char_StepCddEdgeAction(DrawObjFull *actor);
s32 Char_StepClip101CRelease(DrawObjFull *actor);
void Char_EnterDownOrDead(DrawObjFull *actor, u8 kind);
s32 Char_PrioritizeControls(DrawObjFull *actor);
void Job_RandomizeEightFlags(Job *j);

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > batch_gameplay_step.h */
#ifndef BATCH_GAMEPLAY_STEP_H
#define BATCH_GAMEPLAY_STEP_H

/* Shared views, data declarations, and prototypes for player, effect, collision, and job step routines. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "character.h"
#include "effect.h"
#include "job.h"
#include "model.h"
#include "object.h"

typedef struct ModelMotion ModelMotion;
typedef struct EffectChild EffectChild;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} StepVec3;

typedef struct {
    f32 m[16];
} Mat16Block;

typedef struct {
    u8 pad0[0x820];
    Mat16Block *bones[16];
} D0ModelView;

typedef struct {
    u8 pad0[8];
    u8 act0;
    u8 act1;
    u8 padA[0x34 - 0xA];
    D0ModelView *model;
    u8 pad38[0x212 - 0x38];
    u16 clip;
} D0OwnerView;

typedef struct {
    u8 pad0[8];
    u8 step;
    u8 pad9[3];
    s16 timer;
    s16 packed;
    u8 pad10[0x28 - 0x10];
    D0OwnerView *owner;
    u8 pad2C[0x70 - 0x2C];
    f32 pos[3];
} D0JointFx;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 sub;
    u8 pad5[7];
    s16 wait;
    u8 padE[4];
    s16 waitCopy;
    u8 pad14[0x24 - 0x14];
    void *owner;
    u8 pad28[0x23C - 0x28];
    s16 life;
} Burst7BChild;

typedef struct {
    s32 zero;
    f32 blend;
    s16 flags;
    u8 padA[0x20 - 0xA];
} PoseLayerSlot;

typedef struct {
    u8 pad0[0x34];
    ModelMotion **model;
    u8 pad38[0x1F4 - 0x38];
    PoseLayerSlot layers[4];
    u8 pad274[0x4E4 - 0x274];
    StepVec3 prevRoot;
    u8 pad4F0[0x4FC - 0x4F0];
    StepVec3 curRoot;
    u8 pad508[0x524 - 0x508];
    u8 layerCount;
    u8 pad525[CHR(0xBC8) - 0x525];
    s16 angA;                        /* 0xBC8 */
    u8 padBCA[CHR(0xCD4) - CHR(0xBC8) - 2];
    s16 angB;                        /* 0xCD4 */
} DirPoseActor;

typedef struct {
    u8 b[4];
} ScenarioFlagQuad;

typedef struct {
    u8 pad0[8];
    u8 act[4];
    u8 padC[6];
    s16 timer;
    u8 pad14[0x54F - 0x14];
    u8 motionKind;
    u8 pad550[0xCDD - 0x550];
    s8 cdd;
    u8 padCDE[0xF78 - 0xCDE];
    u32 pressedBtns;      /* 0xF78: buttons pressed this frame (ctrl.pressed) */
    u8 padF7C[4];
    u32 heldBtns;         /* 0xF80: buttons held (ctrl.cur) */
    u8 padF84[0xFF0 - 0xF84];
    u8 lockDir;
} CddActorView;

typedef struct {
    u8 pad0[2];
    u8 type;
    u8 kind;
    u8 pad4[4];
    u8 act[4];
    u8 padC[0x1E4 - 0xC];
    f32 frame0;
    u8 pad1E8[0x520 - 0x1E8];
    s16 clip;
    u8 pad522[CHR_VER(0xF78, 0xF88) - 0x522];   /* the controls: 0xF78, File 2 0xF88 */
    u32 pressedBtns;      /* 0xF78: buttons pressed this frame (ctrl.pressed) */
    u8 padF7C[4];
    u32 heldBtns;         /* 0xF80: buttons held (ctrl.cur) */
} MoveCtrlView;

typedef struct {
    u8 pad0[8];
    u8 act[4];
    u8 padC[0x548 - 0xC];
    s16 actionFlags;
    u8 pad54A[5];
    u8 motionKind;
    u8 pad550[0xB9C - 0x550];
    u8 lifeState;
    u8 padB9D[3];
    u32 status;
    u8 padBA4[0xC5E - 0xBA4];
    s16 downTimer;
} DownActorView;

extern StepVec3 D_006D79C0;
extern ScenarioFlagQuad D_006D5E80[];
extern ScenarioFlagQuad D_006D5EC0[];
extern s32 gScriptCounters[];
extern u8 D_0048BF7E[];

void spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(f32 *pos, s16 *wait);
Obj250L *Effect_Spawn(
    Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Effect_UpdateWithSound(EffectChild *p);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, u16 layer, f32 speed, s32 which);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void consume_model_root_translation_delta(DrawObjFull *o, ModelMotion *a);
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 Char_CheckNothingAfterStickFlick(DrawObjFull *o);
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 x);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
void Char_Recover(DrawObjFull *o, s32 what);
s32 is_locally_controlled_actor(DrawObjFull *o);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *obj);
void set_actor_flag400_and_reset_motion_candidate(DrawObjFull *o);

void Eff_StepBonePeriodicD0(Obj250L *fxIn);
void Eff_SpawnJitterBurst7B(void *owner, f32 *pos, s32 baseDelay,
        s32 fast);
u8 Char_StepDirectionalPose(DrawObjFull *actor, f32 speed);
void Job_StepRoom18VisitGate(Job *j);
s32 Char_StepCddEdgeAction(DrawObjFull *actor);
s32 Char_StepClip101CRelease(DrawObjFull *actor);
void Char_EnterDownOrDead(DrawObjFull *actor, u8 kind);
s32 Char_PrioritizeControls(DrawObjFull *actor);
void Job_RandomizeEightFlags(Job *j);

#endif

#else
#ifndef BATCH_GAMEPLAY_STEP_H
#define BATCH_GAMEPLAY_STEP_H

/* Shared views, data declarations, and prototypes for player, effect, collision, and job step routines. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "character.h"
#include "effect.h"
#include "job.h"
#include "model.h"
#include "object.h"

typedef struct ObjAnim ObjAnim;
typedef struct EffectChild EffectChild;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} StepVec3;

typedef struct {
    f32 m[16];
} Mat16Block;

typedef struct {
    u8 pad0[0x820];
    Mat16Block *bones[16];
} D0ModelView;

typedef struct {
    u8 pad0[8];
    u8 act0;
    u8 act1;
    u8 padA[0x34 - 0xA];
    D0ModelView *model;
    u8 pad38[0x212 - 0x38];
    u16 clip;
} D0OwnerView;

typedef struct {
    u8 pad0[8];
    u8 step;
    u8 pad9[3];
    s16 timer;
    s16 packed;
    u8 pad10[0x28 - 0x10];
    D0OwnerView *owner;
    u8 pad2C[0x70 - 0x2C];
    f32 pos[3];
} D0JointFx;

typedef struct {
    u8 pad0[3];
    u8 kind;
    u8 sub;
    u8 pad5[7];
    s16 wait;
    u8 padE[4];
    s16 waitCopy;
    u8 pad14[0x24 - 0x14];
    void *owner;
    u8 pad28[0x23C - 0x28];
    s16 life;
} Burst7BChild;

typedef struct {
    s32 zero;
    f32 blend;
    s16 flags;
    u8 padA[0x20 - 0xA];
} PoseLayerSlot;

typedef struct {
    u8 pad0[0x34];
    ObjAnim **model;
    u8 pad38[0x1F4 - 0x38];
    PoseLayerSlot layers[4];
    u8 pad274[0x4E4 - 0x274];
    StepVec3 prevRoot;
    u8 pad4F0[0x4FC - 0x4F0];
    StepVec3 curRoot;
    u8 pad508[0x524 - 0x508];
    u8 layerCount;
    u8 pad525[CHR(0xBC8) - 0x525];
    s16 angA;                        /* 0xBC8 */
    u8 padBCA[CHR(0xCD4) - CHR(0xBC8) - 2];
    s16 angB;                        /* 0xCD4 */
} DirPoseActor;

typedef struct {
    u8 b[4];
} ScenarioFlagQuad;

typedef struct {
    u8 pad0[8];
    u8 act[4];
    u8 padC[6];
    s16 timer;
    u8 pad14[0x54F - 0x14];
    u8 motionKind;
    u8 pad550[CHR(0xCDD) - 0x550];
    s8 cdd;
    u8 padCDE[CHR(0xF78) - CHR(0xCDE)];
    u32 heldBtns;
    u8 padF7C[4];
    u32 edgeBtns;
    u8 padF84[0xFF0 - 0xF84];
    u8 lockDir;
} CddActorView;

typedef struct {
    u8 pad0[2];
    u8 type;
    u8 kind;
    u8 pad4[4];
    u8 act[4];
    u8 padC[0x1E4 - 0xC];
    f32 frame0;
    u8 pad1E8[0x520 - 0x1E8];
    s16 clip;
    u8 pad522[CHR_VER(0xF78, 0xF88) - 0x522];   /* the controls: 0xF78, File 2 0xF88 */
    u32 heldBtns;
    u8 padF7C[4];
    u32 edgeBtns;
} MoveCtrlView;

typedef struct {
    u8 pad0[8];
    u8 act[4];
    u8 padC[VER(0x548, 0x544) - 0xC];
    s16 unk548;             /* 0x548, File 2 0x544 */
    u8 pad54A[5];
    u8 motionKind;          /* 0x54F, File 2 0x54B */
    u8 pad550[CHR_VER(0xB9C, 0xBB3) - VER(0x550, 0x54C)];
    u8 lifeState;           /* 0xB9C, File 2 0xBB3 */
    u8 padB9D[VER(3, 4)];
    u32 status;             /* 0xBA0, File 2 0xBB8 */
    u8 padBA4[CHR_VER(0xC5E, 0xC6E) - CHR_VER(0xBA4, 0xBBC)];
    s16 downTimer;          /* 0xC5E, File 2 0xC6E */
} DownActorView;

extern StepVec3 D_006D79C0;
extern ScenarioFlagQuad D_006D5E80[];
extern ScenarioFlagQuad D_006D5EC0[];
extern s32 gScriptCounters[];
extern u8 D_0048BF7E[];

void spawn_random_resource_periodic_effect_and_update_packed_cycle_candidate(f32 *pos, s16 *wait);
Obj250L *Effect_Spawn(
    Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void Effect_UpdateWithSound(EffectChild *p);
void dispatch_actor_category_cleanup_candidate(DrawObjFull *o, f32 speed);
s8 advance_and_evaluate_actor_animation_channel_in_bank_candidate(DrawObjFull *o, u16 layer, f32 speed, s32 which);
void blend_actor_primary_and_secondary_channel_nodes_candidate(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void consume_model_root_translation_delta(DrawObjFull *o, ObjAnim *a);
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
s32 Char_CheckNothingAfterStickFlick(DrawObjFull *o);
s32 lookup_actor_current_descriptor_motion_variant_entry_candidate(DrawObjFull *o, s32 x);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);
void Char_Recover(DrawObjFull *o, s32 what);
s32 is_locally_controlled_actor(DrawObjFull *o);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *obj);
void set_actor_flag400_and_reset_motion_candidate(DrawObjFull *o);

void Eff_StepBonePeriodicD0(Obj250L *fxIn);
void Eff_SpawnJitterBurst7B(void *owner, f32 *pos, s32 baseDelay, s32 fast);
u8 Char_StepDirectionalPose(DrawObjFull *actor, f32 speed);
void Job_StepRoom18VisitGate(Job *j);
s32 Char_StepCddEdgeAction(DrawObjFull *actor);
s32 Char_StepClip101CRelease(DrawObjFull *actor);
void Char_EnterDownOrDead(DrawObjFull *actor, u8 kind);
s32 Char_PrioritizeControls(DrawObjFull *actor);
void Job_RandomizeEightFlags(Job *j);

#endif

#endif
