#ifndef ALPHA_HUNTER_H
#define ALPHA_HUNTER_H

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
    u8 pad550[0xBA0 - 0x550];
    u32 statusFlags;
} HunterTarget;

extern HunterStepSet D_0023AB4C;
extern u8 D_0023BF7C;
extern f32 D_00239E18;
extern f32 D_00239E3C;
extern HunterWork *D_0023BEC0;
extern u8 D_00386310[];
extern Vec3 D_006DAF18;
extern HunterPoseSource *D_006F4CD8[];
extern EnemySet D_0071A030[];

void activate_actor_animation_track_banks(DrawObjFull *t);
void choose_actor_60f710_idle_or_roam_secondary_with_rng_candidate(Thing *t);
void choose_actor_60f710_next_target_action_or_secondary_three_candidate(Thing *t);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void func_005E3A90();
void func_005E3AF0(Thing *t, s32 aim);
void request_actor_motion_without_blend_or_advance_when_already_current_candidate_005E3FB0(Thing *t, s32 motion);
void save_actor_60f710_state_transition_and_select_event_code_candidate(Thing *t, s32 act, s32 step);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005E3ED0(Thing *t, s32 motion);
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(Thing *t, s32 motion);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
u8 Thing_TurnBy(Thing *t, s16 diff, s16 step);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *t, f32 speed);

f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
s32 Coll_IsLineBlocked(const f32 *a, const f32 *b, s32 c, s32 d);
f32 func_003400C0();
f32 func_00340100();
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

void glide_actor_with_received_transform(GlideActor *a);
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
