#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > alpha_hunter_actions.h */
#ifndef ALPHA_HUNTER_ACTIONS_H
#define ALPHA_HUNTER_ACTIONS_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    u8 v[4];
} HunterStepSet;

#include "game_enemies_alpha_hunter_file_types.h"
#include "game_enemies_alpha_hunter_types.h"

typedef struct {
    u8 pad0[8];
    u8 act[4];
    s16 waitA;
    s16 waitB;
    u8 pad10[0x38 - 0x10];
    f32 pos[3];
    u8 pad44[0x90 - 0x44];
    s16 rot[3];
    u8 pad96[VER(0x54A, 0x546) - 0x96];
    s16 moveKind;
    u8 pad54C[VER(0xC82, 0xC9E) - (VER(0x54A, 0x546) + 2)];
    u8 gliding;
    u8 padC83[VER(0xCA4, 0xCBC) - (VER(0xC82, 0xC9E) + 1)];
    Vec3 savedPos;
    f32 stepPos[3];
    s16 steps;
    s16 savedYaw;
    s16 stepYaw;
    u8 savedAct[4];
    s16 savedWaitA;
    s16 savedWaitB;
    u8 useRun;
} GlideActor;

typedef struct {
    u8 pad0[8];
    u8 act[4];
    u8 padC[0x544 - 0xC];
    s16 hp;
    s16 maxHp;
    u8 pad548[0x54F - 0x548];
    u8 equipKind;
#ifdef VERSION_F1_PAL
    u8 pad550[0xBB8 - 0x550];       /* PAL File 1: the player's status is at 0xBB8 (character.h) */
#else
    u8 pad550[0xBA0 - 0x550];
#endif
    u32 statusFlags;
} HunterTarget;

extern HunterStepSet gAlphaHunterMidRangePicks;
extern u8 gFrameStep;
extern f32 kTwoPi;
extern f32 D_00239E3C;
extern HunterWork *gHunterWork;
extern u8 gEnemySetTimer[];
extern Vec3 D_006DAF18;
extern HunterPoseSource *gHunterPoseSources[];
extern EnemySet gEnemySets[];

void Actor_SetTrackRestartMarks(DrawObjFull *t);
void AlphaHunter_StartIdleOrRoam(Thing *t);
void AlphaHunter_ChooseNextAction(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 a);
void AlphaHunter_ClearAim();
void AlphaHunter_AimBodyAtTarget(Thing *t, s32 aim);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion);
void AlphaHunter_ChangeAction(Thing *t, s32 act, s32 step);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
s32 Enemy_IsRunByThisMachine(Thing *t);
u8 Enemy_TurnBy(Actor *t, s16 diff, s16 step);
s8 Actor_AdvanceMotionTracks(DrawObjFull *t, f32 speed);

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s32 Coll_IsLineBlocked(const f32 *a, const f32 *b, s32 c, s32 d);
f32 Angle_Sin16();
f32 Angle_Cos16();
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

void AlphaHunter_GlideToSentPose(GlideActor *a);
void AlphaHunter_BackHop(Thing *t);
void AlphaHunter_TurnAndPounce(Thing *t);
void AlphaHunter_RiseAndDropIn(Thing *t);
s32 AlphaHunter_TryStartAttack(Thing *t);

typedef struct {
    u8 pad0[0x40];
    Mat44 mtx;
    u8 pad80[0x110 - 0x80];
    f32 euler[3];
} HunterJointNode;

typedef struct {
    u8 pad0[0x820];
    HunterJointNode *joints[24];
} HunterJointModel;

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void AlphaHunter_StepAimJoints(Thing *t, s16 *v);

s32 AlphaHunter_TryStartAttackF2(Thing *t);

#endif
#elif defined(UPSTREAM_F2_PORT)
#ifndef ALPHA_HUNTER_ACTIONS_H
#define ALPHA_HUNTER_ACTIONS_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    u8 v[4];
} HunterStepSet;

#ifndef HUNTER_POSE_SOURCE_DEFINED
#define HUNTER_POSE_SOURCE_DEFINED
typedef struct {
    Vec4f *pose0;
    Vec4f *pose;
} HunterPoseSource;
#endif

typedef struct {
    u8 pad0[0x40];
    u8 active;
    u8 pad41[3];
    s16 framesLeft;
    s16 stepAngles[3];
    s16 aimAngles[6];
    f32 startY;
    s16 midCooldown;
    s16 wideCooldown;
} HunterWork;

typedef struct {
    u8 pad0[8];
    u8 act[4];
    s16 waitA;
    s16 waitB;
    u8 pad10[0x38 - 0x10];
    f32 pos[3];
    u8 pad44[0x90 - 0x44];
    s16 rot[3];
    u8 pad96[VER(0x54A, 0x546) - 0x96];
    s16 moveKind;
    u8 pad54C[VER(0xC82, 0xC9E) - (VER(0x54A, 0x546) + 2)];
    u8 gliding;
    u8 padC83[VER(0xCA4, 0xCBC) - (VER(0xC82, 0xC9E) + 1)];
    Vec3 savedPos;
    f32 stepPos[3];
    s16 steps;
    s16 savedYaw;
    s16 stepYaw;
    u8 savedAct[4];
    s16 savedWaitA;
    s16 savedWaitB;
    u8 useRun;
} GlideActor;

typedef struct {
    u8 pad0[8];
    u8 act[4];
    u8 padC[0x544 - 0xC];
    s16 hp;
    s16 maxHp;
    u8 pad548[0x54F - 0x548];
    u8 equipKind;
#ifdef VERSION_F1_PAL
    u8 pad550[VER(0xBB8, 0xBB8) - VER(0x550, 0x550)];       /* PAL File 1: the player's status is at 0xBB8 (character.h) */
#else
    u8 pad550[VER(0xBA0, 0xBA0) - VER(0x550, 0x550)];
#endif
    u32 statusFlags;
} HunterTarget;

extern HunterStepSet D_0023AB4C;
extern u8 gFrameStep;
extern f32 kTwoPi;
extern f32 D_00239E3C;
extern HunterWork *D_0023BEC0;
extern u8 gEnemySetTimer[];
extern Vec3 D_006DAF18;
extern HunterPoseSource *D_006F4CD8[];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *t);
void AlphaHunter_StartIdleOrRoam(Thing *t);
void AlphaHunter_ChooseNextAction(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void AlphaHunter_ClearAim();
void AlphaHunter_AimBodyAtTarget(Thing *t, s32 aim);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion);
void AlphaHunter_ChangeAction(Thing *t, s32 act, s32 step);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
s32 Enemy_IsRunByThisMachine(Thing *t);
u8 Thing_TurnBy(Thing *t, s16 diff, s16 step);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *t, f32 speed);

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s32 Coll_IsLineBlocked(const f32 *a, const f32 *b, s32 c, s32 d);
f32 func_003400C0();
f32 func_00340100();
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

void AlphaHunter_GlideToSentPose(GlideActor *a);
void AlphaHunter_BackHop(Thing *t);
void AlphaHunter_TurnAndPounce(Thing *t);
void AlphaHunter_RiseAndDropIn(Thing *t);
s32 AlphaHunter_TryStartAttack(Thing *t);

typedef struct {
    u8 pad0[0x40];
    Mat44 mtx;
    u8 pad80[0x110 - 0x80];
    f32 euler[3];
} HunterJointNode;

typedef struct {
    u8 pad0[0x820];
    HunterJointNode *joints[24];
} HunterJointModel;

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void AlphaHunter_StepAimJoints(Thing *t, s16 *v);

#endif

#else
#ifndef ALPHA_HUNTER_ACTIONS_H
#define ALPHA_HUNTER_ACTIONS_H

#include "common.h"
#include "ver.h"
#include "options.h"
#include "thing.h"
#include "object.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"

typedef struct {
    u8 v[4];
} HunterStepSet;

typedef struct {
    Vec4f *pose0;
    Vec4f *pose;
} HunterPoseSource;

typedef struct {
    u8 pad0[0x40];
    u8 active;
    u8 pad41[3];
    s16 framesLeft;
    s16 stepAngles[3];
    s16 aimAngles[6];
    f32 startY;
    s16 midCooldown;
    s16 wideCooldown;
} HunterWork;

typedef struct {
    u8 pad0[8];
    u8 act[4];
    s16 waitA;
    s16 waitB;
    u8 pad10[0x38 - 0x10];
    f32 pos[3];
    u8 pad44[0x90 - 0x44];
    s16 rot[3];
    u8 pad96[VER(0x54A, 0x546) - 0x96];
    s16 moveKind;
    u8 pad54C[VER(0xC82, 0xC9E) - (VER(0x54A, 0x546) + 2)];
    u8 gliding;
    u8 padC83[VER(0xCA4, 0xCBC) - (VER(0xC82, 0xC9E) + 1)];
    Vec3 savedPos;
    f32 stepPos[3];
    s16 steps;
    s16 savedYaw;
    s16 stepYaw;
    u8 savedAct[4];
    s16 savedWaitA;
    s16 savedWaitB;
    u8 useRun;
} GlideActor;

typedef struct {
    u8 pad0[8];
    u8 act[4];
    u8 padC[0x544 - 0xC];
    s16 hp;
    s16 maxHp;
    u8 pad548[0x54F - 0x548];
    u8 equipKind;
#ifdef VERSION_F1_PAL
    u8 pad550[VER(0xBB8, 0xBB8) - VER(0x550, 0x550)];       /* PAL File 1: the player's status is at 0xBB8 (character.h) */
#else
    u8 pad550[VER(0xBA0, 0xBA0) - VER(0x550, 0x550)];
#endif
    u32 statusFlags;
} HunterTarget;

extern HunterStepSet D_0023AB4C;
extern u8 gFrameStep;
extern f32 kTwoPi;
extern f32 D_00239E3C;
extern HunterWork *D_0023BEC0;
extern u8 gEnemySetTimer[];
extern Vec3 D_006DAF18;
extern HunterPoseSource *D_006F4CD8[];
extern EnemySet gEnemySets[];

void activate_actor_animation_track_banks(DrawObjFull *t);
void AlphaHunter_StartIdleOrRoam(Thing *t);
void AlphaHunter_ChooseNextAction(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void AlphaHunter_ClearAim();
void AlphaHunter_AimBodyAtTarget(Thing *t, s32 aim);
void AlphaHunter_ChangeMotionNoBlend(Thing *t, s32 motion);
void AlphaHunter_ChangeAction(Thing *t, s32 act, s32 step);
void AlphaHunter_ChangeMotion(Thing *t, s32 motion);
void AlphaHunter_ChangeMotionF2(Thing *t, s32 motion);
s32 Enemy_IsRunByThisMachine(Thing *t);
u8 Thing_TurnBy(Thing *t, s16 diff, s16 step);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *t, f32 speed);

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s32 Coll_IsLineBlocked(const f32 *a, const f32 *b, s32 c, s32 d);
f32 func_003400C0();
f32 func_00340100();
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

void AlphaHunter_GlideToSentPose(GlideActor *a);
void AlphaHunter_BackHop(Thing *t);
void AlphaHunter_TurnAndPounce(Thing *t);
void AlphaHunter_RiseAndDropIn(Thing *t);
s32 AlphaHunter_TryStartAttack(Thing *t);

typedef struct {
    u8 pad0[0x40];
    Mat44 mtx;
    u8 pad80[0x110 - 0x80];
    f32 euler[3];
} HunterJointNode;

typedef struct {
    u8 pad0[0x820];
    HunterJointNode *joints[24];
} HunterJointModel;

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void AlphaHunter_StepAimJoints(Thing *t, s16 *v);

#endif

#endif
