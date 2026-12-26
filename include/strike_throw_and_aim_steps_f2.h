/* FILE 2 ONLY | include > strike_throw_and_aim_steps_f2.h */
#ifndef STRIKE_THROW_AND_AIM_STEPS_F2_H
#define STRIKE_THROW_AND_AIM_STEPS_F2_H

#include "row_views_f2.h"
#include "curve_matrix.h"
#include "char_step_helpers_f2.h"
#include "row_views_f2.h"
#include "motion_ref.h"

/* A motion, by the kind of weapon. */
typedef struct {
    s16 v;
    u8 unk2[0x1E];
} StyleMotion;

/* When the blows of a row follow each other, by motion. */
typedef struct {
    f32 a;              /* 0x00 */
    f32 second;         /* 0x04 */
    f32 b;              /* 0x08 */
    f32 third;          /* 0x0C */
    f32 fourth;         /* 0x10 */
} BlowTimes;

/* What a character holds, as far as its model. */
typedef struct {
    void *model;
    u8 unk4[0x38];
} HandThing;

/* A weapon (0x44 bytes), as far as what it can do. */
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} WeaponAbilities;

extern MotRef D_0071E028[];
extern MotRef D_006DC4E0[];
extern s32 D_00389658[];
extern u8 D_00389695[];
extern WeaponRowKind D_006E5945[];
extern StyleMotion D_0073285E[];
extern u8 D_007327A0[];
extern BlowTimes *D_007293F8[];
extern HandThing D_003967EC[];
extern MotRef D_0071E030[];
extern MotRef D_0071E038[];
extern MotRef D_0071E040[];
extern MotRef D_0071E048[];
extern MotRef D_0071E050[];
extern MotRef D_0071E058[];
extern s32 D_0038ADE4[];
extern s16 D_006F17BA[][16];
extern s16 D_006F17C4[][16];
extern s16 D_006F17B8[][16];
extern u16 gRoomItemId[][30];
extern WeaponAbilities gWeapons[];
extern s16 gRoomItemCount[][30];
extern s16 D_006F17B2[][16];

f32 flAbs(f32);
void func_00557680();
s32 is_locally_controlled_actor();
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate();
void func_00631C50();
s16 Char_GetHeldWeaponKind();
void func_005A7750();
s32 func_005A8320();
s32 advance_actor_animation_track_and_extract_motion_candidate(DrawObjFull *, u16, f32);
u8 Char_AdvanceWithAimTrack(TrackedCharF2 *, f32);
void Char_TurnRootMoveToStick();
void Char_StopAtTarget();
void Room_ClearUnusedScratch();
void request_actor_sound_or_class1_remap();
void Char_StartWeaponKindMotion();
void Char_ClearStart();

void Char_StepRowOfBlows(DrawObjFull *o);
void Char_StepSingleShot(DrawObjFull *o);
void Char_StepAimWhileWalking(DrawObjFull *o);

#endif
