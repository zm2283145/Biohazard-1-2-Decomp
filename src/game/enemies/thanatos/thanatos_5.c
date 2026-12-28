/* BOTH GAMES | game > enemies > thanatos > thanatos_5.c */
/* Thanatos Tyrant (type 43).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] the sub-step, where in the step it is (0xFF:
 * start, and tell the others). The functions of its actions are in D_00707AB0, in order: Thanatos_SetUp (setting up),
 * Thanatos_Roam (walking its route), Thanatos_Attack, Thanatos_Hurt (hurt), tick_actor_6f18a0_primary_four (sliding to
 * a
 * saved place), Thanatos_Wait (waiting), Thanatos_Chase, func_006C23B0, Thanatos_GoToNextRoom (heading for the next
 * room),
 * Thanatos_ComeIntoRoom (coming into a room) and Thanatos_Hidden (hidden). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "savedtarget.h"
#include "vu0.h"
#include "options.h"

/* The next point of its route. */
typedef struct {
    u8 pad0[VER(0xC44, 0xC60)];
    Vec3 goal;              /* 0xC44 (File 2: 0xC60) */
} GoalView;

/* The door it is heading for, and where to stand for it. */
typedef struct {
    u8 pad0[0xABC];
    Vec3 saved;             /* 0xABC */
    s32 savedYaw;           /* 0xAC8 */
    s32 padACC;
    u8 link;                /* 0xAD0: the door's switch */
} LinkView;

extern void (*D_0023B298[2])(Thing *t);
extern void (*D_0023B2A0[2])(Thing *t);
extern void (*jtbl_00707B38[])(Thing *t);
extern void (*jtbl_00707AE0[])(Thing *t);
extern u8 gFrameStep;
extern s16 D_0023B2F8[4];
extern u8 D_0023BFF8;
extern f32 D_0023BFEC;
extern f32 D_0023BFE8;
extern f32 D_0023BFE4;
extern s16 D_00707EA6[];
extern s16 gSharedLoopCounter;
extern void *D_0023BFF4;
extern DrawObjFull gPlayers[];
extern u32 gEventFlags[];
extern s16 D_0070950A[];
extern s16 D_0023B2F0[4];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 resolve_interaction_pose_through_two_id_banks_candidate(s32 id, Thing *t, Vec3 *pos, s32 *yaw, s32 z);
void clear_active_byte_zero_for_both_actor_animation_track_banks(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 Thing_IsInView(Thing *t, f32 *to, u32 range);
void Thanatos_PickSpottedAction(Thing *t);
u32 func_006C21E0(Thing *t);
void or_primary_animation_track_flags_82(Thing *t);
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 Thanatos_GetRoomFloorBand(u16 scenario, f32 *pos);
u8 flGetHierarchySI(f32 *pos, s32 idx);
void Nav_GetNodePos(f32 *out, u8 node);
u8 Nav_RandomNeighbour(f32 *out, f32 *pos, s8 from, s32 a);
void func_006C4410(Thing *t);
s32 Thanatos_ShouldLeaveForTarget(Thing *t);
s16 periodically_recompute_target_heading_and_return_limited_turn_step_candidate(Thing *t, void *pos, s32 a, u16 view,
                                                                                 s8 frames);
s8 Enemy_FindNextRouteDoorPose(Thing *t, u8 *id, s32 *yaw, Vec3 *pos);
u8 resolve_actor_route_goal_with_trace(Thing *t, Vec3 *goal, Vec3 *from, f32 *pos);
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c);
s32 Thanatos_IsRouteSetToDoor(Thing *t);
void Thanatos_PickAttack(Thing *t);
void Enemy_ForgetTargets(Thing *t);
s32 dispatch_interaction_update_mode_zero_through_five_adapter_candidate(s32 mode, s32 id, Thing *t);
void EvFlag_PutAsOurs(s32 flag, s32 v);
void queue_camera_mode_five_task_parameters_and_clear_phase_candidate(f32 a, s32 b, s32 c, s16 d);
int is_session_submode_1_or_2(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s8 code);
s32 Enemy_IsRunByThisMachine(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void func_003404F0(f32 *out, f32 *a, f32 *b);

#ifndef VERSION_F2
void func_006D0150();
void func_006D0360();
void func_006D1150();
void func_006D12F0();
void func_006D20F0();
void func_006D3320();
void func_006D3510();
void tick_actor_6f18a0_primary_four(Enemy *t);
#endif

/* Rotate the local Z step, replace its Y component, then set the two
   movement parameters at 0xD0 and 0xD4. */
f32 D_00707B70[4] = { 22.0f, 32.0f, -2.0f, 0.25f };

#ifndef VERSION_F2
void (*D_00709210[8])(Enemy *t) = {
    (void (*)(Enemy *t))func_006D0150, (void (*)(Enemy *t))func_006D0360, (void (*)(Enemy *t))func_006D12F0,
    (void (*)(Enemy *t))func_006D3320, (void (*)(Enemy *t))func_006D3510, (void (*)(Enemy *t))func_006D1150,
    (void (*)(Enemy *t))func_006D20F0, (void (*)(Enemy *t))tick_actor_6f18a0_primary_four,
};
#endif

#ifndef VERSION_F2
void Thanatos_Attack();
void Thanatos_Chase();
void Thanatos_ComeIntoRoom(Enemy *t);
void Thanatos_GoToNextRoom(Enemy *t);
void Thanatos_Hidden(Enemy *t);
void Thanatos_Hurt();
void Thanatos_PauseAfterEntryStep();
void Thanatos_ReturnHomeStep();
void Thanatos_Roam(Enemy *t);
void Thanatos_RouteAheadStep();
void Thanatos_SetUp(Enemy *t);
void Thanatos_StepDoorBreakthrough();
void Thanatos_TurnAndWaitStep();
void Thanatos_Wait();
void Thanatos_WanderStep(Enemy *t);
void func_006C23B0();
void func_006C3940(Enemy *t);
#endif

#ifndef VERSION_F2
/* Actions. */
void (*D_00707AB0[11])(Enemy *t) = {
    (void (*)(Enemy *t))Thanatos_SetUp, (void (*)(Enemy *t))Thanatos_Roam, (void (*)(Enemy *t))Thanatos_Attack,
    (void (*)(Enemy *t))Thanatos_Hurt, (void (*)(Enemy *t))tick_actor_6f18a0_primary_four,
    (void (*)(Enemy *t))Thanatos_Wait, (void (*)(Enemy *t))Thanatos_Chase, (void (*)(Enemy *t))func_006C23B0,
    (void (*)(Enemy *t))Thanatos_GoToNextRoom, (void (*)(Enemy *t))Thanatos_ComeIntoRoom,
    (void (*)(Enemy *t))Thanatos_Hidden,
};

/* Roaming. */
void (*jtbl_00707AE0[5])(Enemy *t) = {
    (void (*)(Enemy *t))Thanatos_WanderStep, (void (*)(Enemy *t))Thanatos_TurnAndWaitStep,
    (void (*)(Enemy *t))Thanatos_RouteAheadStep, (void (*)(Enemy *t))Thanatos_RouteAheadStep,
    (void (*)(Enemy *t))Thanatos_ReturnHomeStep,
};

/* Entering the room. */
void (*jtbl_00707B38[3])(Enemy *t) = {
    (void (*)(Enemy *t))Thanatos_StepDoorBreakthrough, (void (*)(Enemy *t))func_006C3940,
    (void (*)(Enemy *t))Thanatos_PauseAfterEntryStep,
};
#endif

#ifdef VERSION_F2
void func_006D0360();
void func_006D12F0();
void func_006D3320();
void func_006D5890();
void func_006DA2B0();
void func_006DB4C0();
void func_006DC4F0();
void Thanatos_StepDieB();
#endif

#ifdef VERSION_F2
void (*D_00709210[8])(Enemy *t) = {
    (void (*)(Enemy *t))func_006DA2B0, (void (*)(Enemy *t))func_006D0360, (void (*)(Enemy *t))func_006D12F0,
    (void (*)(Enemy *t))func_006D3320, (void (*)(Enemy *t))Thanatos_StepDieB, (void (*)(Enemy *t))func_006DB4C0,
    (void (*)(Enemy *t))func_006DC4F0, (void (*)(Enemy *t))func_006D5890,
};
#endif

#ifndef VERSION_F2
typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;
#endif

extern unsigned char D_00707C70[];
extern unsigned char D_00707CB0[];
extern unsigned char D_00707CF0[];
extern unsigned char D_00707D30[];

void *D_00707D70[4] = {
    (void *)D_00707C70, (void *)D_00707CB0, (void *)D_00707CF0, (void *)D_00707D30,
};

#ifndef VERSION_F2
/* MAIN holds the two hit list pointers at 0x23B318 in File 1 and
   0x24A320 in File 2. The first list has three spheres, the second five. */
ActorHitSphere D_00707D80[] = {
    { { 0.0f, 50.0f, 0.0f }, 50.0f,  1 },
    { { 0.0f,  0.0f, 0.0f }, 50.0f,  2 },
    { { 0.0f,  0.0f, 0.0f }, 40.0f, 18 },
    { { 0.0f,  0.0f, 0.0f }, -1.0f,  0 },
};

ActorHitSphere D_00707DD0[] = {
    { { 0.0f,  50.0f, 0.0f }, 50.0f,  1 },
    { { 0.0f,   0.0f, 0.0f }, 50.0f, 14 },
    { { 0.0f, -20.0f, 0.0f }, 50.0f,  2 },
    { { 0.0f,   0.0f, 0.0f }, 30.0f, 20 },
    { { 0.0f,   0.0f, 0.0f }, 45.0f, 17 },
    { { 0.0f,   0.0f, 0.0f }, -1.0f,  0 },
};

u32 D_00707E50[4] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x42480000U,
};

u32 D_00707E60[4] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x42A00000U,
};

u32 D_00707E70[4] = {
    0x00000000U, 0x00000000U, 0x41A00000U, 0x42A00000U,
};

u32 D_00707E80[4] = {
    (u32)D_00707E50, (u32)D_00707E60, (u32)D_00707E70, 0x00000000U,
};
#endif

unsigned char D_00707C70[56] = {
    1, 0, 0x28, 0, 0, 0xFF, 0x12, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

unsigned char D_00707CB0[56] = {
    1, 0, 0x28, 0, 0, 0xFF, 0x12, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

unsigned char D_00707CF0[56] = {
    1, 0, 0x32, 0, 0, 0xFF, 0x32, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

unsigned char D_00707D30[56] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* match: the divisor is read first.
   File 1 only. */
static inline s16 S16Val(s16 v) {
    return v;
}

#ifdef VERSION_F1
/* Action 0, setting up: runs the function of its current step.
   File 1 only. */
void Thanatos_SetUp(Thing *t) {
    D_0023B298[t->act[1]](t);
}
#endif

typedef struct {
    s32 v;
    u8 pad[0x5C];
} SetRowW;

extern SetRowW D_0071A040[];
extern SetRowW D_0071A044[];
extern SetRowW D_0071A048[];
extern void *D_00707D70[];
extern void *D_0023B318[];       /* MAIN: its two hit sphere lists (hit_shapes.c) */
extern Vec4f **D_006F4D2C[];
u8 Enemy_FindFirstPlayerInPlay(Thing *t);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void *memset(void *p, s32 c, u32 n);
extern EnemySet gEnemySets[];
void Thanatos_Hide(Thing *t);

/* Action 0, step 0: sets it up when it appears. It targets the first player in play, builds its matrix, clears its
   steps and timers, then starts the action its spawn kind (0xC2B) asks for: 0 waiting (action 5), 1 to 3 out of view
   in action 9 or its current action (1 also sets three values of its enemy set), 4 hidden, any other waiting in
   sub-step 1. Then it sets its first motion, its hp, its shadow, its hit spheres (D_0023B318) and collision.
   Both games. */
void Thanatos_Init(Thing *t) {
    t->enemyFlags &= ~0x20;
    t->target = D_0023BFF4 = &gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    FIELD(t, u8, VER(0xD25, 0xD3D)) = 0;
    t->unkD68 = 0;
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 0;
    t->castsShadow = 0;
    t->unk_D4A = 1;
    memset(t->prevAct, 0, 4);
    memset(&t->timer0, 0, 8);
    t->timer0 = (60 / gFrameStep) * gEnemySets[t->set].startDelay;
    t->timer0 = 0xB4 / gFrameStep; /* the line above is overwritten at once */
    t->enemyFlags |= 0x201;
    t->turnSpeed = 0x71C;
    t->turnSpeed2 = 0x71C;
    FIELD(t, s16, VER(0xD52, 0xD6A)) = 1;
    FIELD(t, s16, VER(0xD54, 0xD6C)) = 0;
    switch (t->unkC2B) {
    case 0:
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 1;
        t->castsShadow = 1;
        break;
    case 1:
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->moveFlags = 0xF;
        t->noHitTimer = 0xFF;
        t->timer0 = 0xA;
        D_0071A040[t->set].v = 0x12C0;
        D_0071A044[t->set].v = 0;
        D_0071A048[t->set].v = 0x21FC;
        break;
    case 2:
        t->act[0] = 9;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->moveFlags = 0xF;
        t->noHitTimer = 0xFF;
        break;
    case 3:
        t->act[0] = 9;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->moveFlags = 0xF;
        t->noHitTimer = 0xFF;
        break;
    case 4:
        Thanatos_Hide(t);
        break;
    default:
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 1;
        t->act[3] = 0;
        t->visible = 1;
        t->castsShadow = 1;
        break;
    }
    func_006C4300(t, 0, 0, 0.0f, 0.0f);
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    FIELD(t, s16, 0x520) = -1;
    t->knockDown = 0;
    FIELD(t, u8, VER(0xD67, 0xD83)) = 0;
    t->nextNode = 0;
    t->node = 0;
    t->targetIndex = 0;
    t->maxHp = t->hp;
    for (gSharedLoopCounter = 0; gSharedLoopCounter < ((u8 *)t->anims)[1]; gSharedLoopCounter++) {
        t->motionTracks[gSharedLoopCounter].unk1B = 0;
    }
    FIELD(t, u8, VER(0xD31, 0xD49)) = 8;
    FIELD(t, u8, VER(0xD43, 0xD5B)) = 0xC;
    t->shadowDef = D_00707D70[0];
    t->hitShape = D_0023B318[0];
    *(Vec4f *)&t->unkC70 = **D_006F4D2C[0];
    *(Vec4f *)t->sphere = *(Vec4f *)&t->unkC70;
    *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->unk551 = 0x10;
    t->lookBone = 0x16;
    t->unkC84 = 1;
}

/* Its fall: speed (0xD58) and what the speed gains a frame (0xCC). */
typedef struct {
    u8 pad0[0xCC];
    f32 accel[3];           /* 0xCC */
    u8 padD8[VER(0xD58, 0xD74) - VER(0xD8, 0xD8)];
    f32 vel[3];             /* 0xD58 (File 2: 0xD74) */
} LeapView;

extern u32 D_0048ADA0[];
extern f32 D_00707B70[4];
void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 a);
void *Effect_SpawnWithCounter(s32 id, Mat44 *m, f32 *ofs, s32 counter);
void PlayerFlag_Put(s32 id, s32 on, u8 player);

/* Its entrance by a leap into the room. It waits out its timer (at once when bit 31 of D_0048ADA0 is set), shows
   itself with motion 0x11, marks its enemy set released, sets event flag 0x9F and aims at (4800, 0, 8700). Then it
   leaps 22 ahead and 32 up, falling 2 a frame (D_00707B70; the first values set are overwritten), lands
   on its floor with motion 0xF and effect 0x81, and picks its next action once the motion and a short wait are over.
   Meanwhile it sets event flag 0x42 after 6 frames and player flag 0x50 30 frames after that.
   File 2 keeps its goal and fall speed 0x1C further on, and leaves flag 0x50 alone in scenarios 0x15 to 0x17.
   Both games. */
void Thanatos_LeapIntoRoom(Thing *t) {
    LeapView *v = (LeapView *)t;
    Mat44 m;
    Vec3 out;
    Vec3 dir;

    send_once_actor_event_from_four_scenario_tables_candidate(t, 0);
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        if (D_0048ADA0[0] & 0x80000000) {
            t->timer0 = 1;
        }
        if (--t->timer0 <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->castsShadow = 1;
            func_006C4300(t, 0x11, 0, 0.0f, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            t->unkC2B = 0;
            gEnemySets[t->set].released = 1;
            EvFlag_PutAsOurs(0x9F, 1);
            t->timer0 = 0x32 / gFrameStep;
            ((GoalView *)t)->goal.x = 4800.0f;
            ((GoalView *)t)->goal.y = 0.0f;
            ((GoalView *)t)->goal.z = 0x21FC;
            t->tellOthers = 0x1E;
        }
        break;
    case 1:
        if (--t->timer0 <= 0) {
            t->act[2]++;
            t->act[3] = 1;
            t->timer1 = 6 / gFrameStep;
        }
        break;
    case 2:
        t->act[2] = 3;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 50.0f;
        func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
        flvecApplyMat33(&out, &dir, &m);
        *(Vec3 *)v->vel = out;
        v->vel[1] = 40.0f;
        v->accel[0] = 0.0f;
        v->accel[1] = -4.0f;
        v->accel[2] = 2.5f;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = D_00707B70[0];
        func_00340310(t->rot[0], t->rot[1], t->rot[2], &m);
        flvecApplyMat33(&out, &dir, &m);
        *(Vec3 *)v->vel = out;
        v->vel[1] = D_00707B70[1];
        v->accel[1] = D_00707B70[2];
        v->accel[2] = D_00707B70[3];
        break;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[0] += v->vel[0];
        v->vel[0] += v->accel[0];
        t->pos[2] += v->vel[2];
        v->vel[2] += v->accel[2];
        if (v->vel[1] < 0.0f) {
            t->act[2]++;
        }
        break;
    case 4:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        t->noFloor = 1;
        t->moveFlags = 1;
        t->pos[1] += v->vel[1];
        v->vel[1] += v->accel[1];
        t->pos[2] += v->vel[2];
        if (t->pos[1] < t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            func_006C4300(t, 0xF, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
        }
        break;
    case 5:
        t->act[2]++;
        Effect_SpawnWithCounter(0x81, (Mat44 *)t->mtx, NULL, 0);
        /* fall through */
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 0x14 / gFrameStep;
        }
        break;
    case 7:
        if (--t->timer0 <= 0) {
            Enemy_ForgetTargets(t);
            func_006C4410(t);
        }
        break;
    }
    switch (t->act[3]) {
    case 0:
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->act[3]++;
            t->timer1 = 0x1E / gFrameStep;
            EvFlag_PutAsOurs(0x42, 1);
        }
        break;
    case 2:
        if (--t->timer1 <= 0) {
            t->act[3]++;
#ifdef VERSION_F2
            /* File 2 leaves the flag alone in scenarios 0x15 to 0x17 */
            if (gOptions.scenario < 0x15 || gOptions.scenario > 0x17) {
                PlayerFlag_Put(0x50, 1, 0);
            }
#else
            PlayerFlag_Put(0x50, 1, 0);
#endif
        }
        break;
    }
}

#ifdef VERSION_F1

/* Action 10: hides it and takes it out of play.
   File 1 only. */
void Thanatos_Hidden(Thing *t) {
    t->visible = 0;
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
}

/* Action 1, walking its route: runs the function of its current step.
   File 1 only. */
void Thanatos_Roam(Thing *t) {
    jtbl_00707AE0[t->act[1]](t);
}

/* Action 1, step 0: wanders from node to node of the room's route map, turning to the next one when it is within 100.
   Goes for a target as soon as it has one; now and then stops to wait (action 5), and starts step 4 when
   Thanatos_ShouldLeaveForTarget
   says so. Sub-steps 2 and 3 turn it half round when the first node is behind it.
   File 1 only. */
void Thanatos_WanderStep(Thing *t) {
    GoalView *g = (GoalView *)t;
    f32 speed;
    s8 from;

    t->parts[33] |= 1;
    if (t->unkD65 == 0 && Thing_PickTarget(t, 0xFA)) {
        Thanatos_PickSpottedAction(t);
        if (t->act[0] == 1) {
            if (t->act[1] == 0) {
                speed = (f32)func_006C21E0(t);
                if (speed) {
                    t->act[1] = 1;
                    t->parts[33] = 0;
                    or_primary_animation_track_flags_82(t);
                    func_006C4300(t, 4, 0, speed, 10.0f);
                    return;
                }
            }
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = flGetHierarchySI(t->pos, Thanatos_GetRoomFloorBand(t->scenario, t->pos));
        Nav_GetNodePos(&g->goal.x, t->nextNode);
        if (t->nextNode == 0xFF) {
            func_006C4410(t);
            return;
        }
        if ((u16)t->layers[0].motion != 0xC8) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        if (Thing_IsInView(t, &g->goal.x, 0x7FF8) == 0) {
            t->act[2] = 2;
            func_006C4300(t, 7, 0, 0.0f, 10.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks(t);
            return;
        }
        t->act[2] = 1;
        t->act[3] = 0;
        t->timer1 = D_0023B2F8[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        t->tellOthers = 0x3B;
        return;
    case 0:
        t->act[2]++;
        if ((u16)t->layers[0].motion != 0x6E) {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        } else {
            tick_actor_animation_tracks_candidate(t, 1.0f);
        }
        break;
    case 1:
        D_0023BFEC = g->goal.x - t->pos[0];
        D_0023BFE8 = g->goal.z - t->pos[2];
        D_0023BFE4 = Math_SafeSqrt(D_0023BFEC * D_0023BFEC + D_0023BFE8 * D_0023BFE8);
        if (D_0023BFE4 <= 100.0f) {
            D_0023BFF8 = random_number(1) & 0xF;
            if (D_0023BFF8 > 0xD) {
                t->act[0] = 5;
                t->act[1] = D_0023BFF8 & 1;
                t->act[2] = 0xFF;
                t->act[3] = 0;
                tick_actor_animation_tracks_candidate(t, 1.0f);
                return;
            }
            from = t->node;
            t->node = t->nextNode;
            t->nextNode = Nav_RandomNeighbour(&g->goal.x, t->pos, from, 0);
            if (t->nextNode == 0xFF) {
                func_006C4410(t);
                return;
            }
            t->tellOthers = 0x44;
            t->act[2] = 1;
            t->timer1 = D_0023B2F8[random_number(1) & 3];
            t->timer1 = t->timer1 / gFrameStep;
        }
        if (t->targetHidden != 0) {
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                t->turnSpeed2, 0xE38, 0);
        } else {
            t->rot[1] += periodically_recompute_target_heading_and_return_limited_turn_step_candidate(t, &g->goal,
                t->turnSpeed, 0x6AA4, t->unkC84);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (Thanatos_ShouldLeaveForTarget(t) != 0) {
            t->act[0] = 1;
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(t, 1.0f)) {
            t->act[2]++;
            t->timer0 = 4 / gFrameStep;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        return;
    case 3:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer0 <= 0) {
            t->act[2] = 1;
            t->rot[1] ^= 0x8000;
        }
        return;
    }
    if (--t->timer1 <= 0) {
        func_006C4410(t);
    }
}

/* Whether attack kind (1 to 3) still reaches its target: returns kind, or 0 when the target is further than 300, 150 or
   200. An enemy that doesn't know the target well (under 250) always gets kind back.
   File 1 only. */
s32 filter_kind_by_distance(Thing *t, s32 kind) {
    if (t->interest[0][t->targetIndex] < 250) {
        return kind;
    }
    switch ((u8)kind) {
    case 1:
        if (t->targetDist <= 300.0f) {
            return 1;
        }
        break;
    case 2:
        if (t->targetDist <= 150.0f) {
            return 2;
        }
        break;
    case 3:
        if (t->targetDist <= 200.0f) {
            return 3;
        }
        break;
    }
    return 0;
}

/* Action 8, heading for the next room: runs the function of its current step.
   File 1 only. */
void Thanatos_GoToNextRoom(Thing *t) {
    D_0023B2A0[t->act[1]](t);
}

/* Action 9, coming into a room: takes it out of play and runs the function of its current step.
   File 1 only. */
void Thanatos_ComeIntoRoom(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    jtbl_00707B38[t->act[1]](t);
}

/* Puts it where it comes into the room: in rooms 0x51, 0x53, 0x56 and 0x5B at a fixed place and heading, returning 1 in
   0x53 and 0x5B while event flag 0x3E or 0x6C is not set yet, else 0; in any other room at door id, returning 2.
   File 1 only. */
s32 Thanatos_PlaceAtRoomEntry(Thing *t, u8 id) {
    switch (t->scenario) {
    case 0x51:
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 9168.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x53:
        if (gEventFlags[1] & 0x40000000) {
            t->pos[0] = 6945.0f;
            t->pos[1] = 0.0f;
            t->pos[2] = 8954.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 6945.0f;
        t->pos[1] = 0.0f;
        t->pos[2] = 8918.0f;
        t->rot[1] = 0;
        return 1;
    case 0x56:
        t->pos[0] = 8429.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 8156.0f;
        t->rot[1] = -0x8000;
        return 0;
    case 0x5B:
        if (gEventFlags[3] & 0x1000) {
            t->pos[0] = 8429.0f;
            t->pos[1] = 400.0f;
            t->pos[2] = 8043.0f;
            t->rot[1] = 0;
            return 0;
        }
        t->pos[0] = 8428.0f;
        t->pos[1] = 400.0f;
        t->pos[2] = 7985.0f;
        t->rot[1] = 0;
        return 1;
    default:
        dispatch_interaction_update_mode_zero_through_five_adapter_candidate(2, (u8)(id - 0x10), t);
        return 2;
    }
}

#endif

#ifdef VERSION_F2
/* File 2's camera shake takes one more argument. */
void func_00595390(f32 strength, s32 a, s32 b, s16 frames, s32 c);
#define SHAKE_CAMERA(strength, a, b, frames) func_00595390(strength, a, b, frames, 0)
#else
#define SHAKE_CAMERA queue_camera_mode_five_task_parameters_and_clear_phase_candidate
#endif
/* Action 9, step 1: comes into room 0x53 or 0x5B. From frame 26 of the motion it sets the room's event flag (0x3E or
   0x6C) and shakes the camera; after the motion and two seconds more it picks its next action, having forgotten
   everyone.
   File 2 shakes the camera through its own call.
   Both games. */
void func_006C3940(Thing *t) {
    switch (t->act[2]) {
    case 0:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (!(t->layers[0].frame < 26.0f)) {
            t->act[2]++;
            switch (t->scenario) {
            case 0x53:
                EvFlag_PutAsOurs(0x3E, 1);
                SHAKE_CAMERA(2.0f, 0, 0, 30 / gFrameStep);
                break;
            case 0x5B:
                EvFlag_PutAsOurs(0x6C, 1);
                SHAKE_CAMERA(2.0f, 0, 0, 30 / gFrameStep);
                break;
            }
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if ((s8)t->layers[0].unk4[9] & 0x40) {
            t->act[2]++;
            t->timer0 = 120 / gFrameStep;
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->timer0 <= 0) {
            func_006C4410(t);
            Enemy_ForgetTargets(t);
        }
        break;
    }
}

#ifdef VERSION_F1

/* Between frames 240 and 770 of the motion D_0070950A[0], turns it a quarter turn and clears the turn of bone 1.
   File 1 only. */
void adjust_actor_6f18a0_yaw_during_motion_65_frame_window_candidate(Thing *t) {
    if (D_0070950A[0] == (u16)t->layers[0].motion) {
        if (!(t->layers[0].frame < 240.0f) && t->layers[0].frame <= 770.0f) {
            t->rot[1] += 0x4000;
            flmatInit33(((FlBone **)t->model->blockTable)[1]->local[0]);
            return;
        }
    }
}

/* Online, tells the others about this frame's event (unkC36).
   File 1 only. */
void forward_actor_6f18a0_one(Thing *t) {
    if (is_session_submode_1_or_2() == 1) {
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, t->tellOthers);
    }
}

/* When another player's console runs this enemy, makes it wait (action 5) for a random time and returns 1; else returns
   0.
   File 1 only. */
s32 Thanatos_WaitIfNotRoomOwner(Thing *t) {
    if (!(Enemy_IsRunByThisMachine(t) & 0xFF)) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->timer1 = D_0023B2F0[random_number(1) & 3];
        t->timer1 = t->timer1 / gFrameStep;
        return 1;
    }
    return 0;
}

/* Whether bit 0x40 of byte 0x143 is set.
   File 1 only. */
s32 func_006C4DA0(Thing *t) {
    return (t->parts2[3] & 0x40) != 0;
}
#endif

/* Whether the saved action (0xCC2) is 1, 5 or 6.
   File 1 only. */
#ifdef VERSION_F1
/* match: both arms test the same actions, as the original has two copies. */
s32 test_actor_6f18a0_target_class_is_one(Thing *t) {
    u8 act = t->slideAct[0];

    if (act == 1) {
        return 1;
    }
    if (t->def != 0) {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    } else {
        if (act == 6) {
            return 1;
        }
        if (act == 5) {
            return 1;
        }
    }
    return 0;
}

/* Action 4: slides to a saved place over 20 frames (position and heading in equal parts), walking when it is near and
   in motion 4 when it is far, then goes back to the saved action, step and timers.
   File 1 only. */
void tick_actor_6f18a0_primary_four(Thing *t) {
    u8 step;
    s16 n;

    t->moveFlags = 5;
    t->unkC82 = 1;
    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        t->slideTime = 20;
        t->slideStep[0] /= (f32)t->slideTime;
        t->slideStep[1] /= (f32)t->slideTime;
        t->slideStep[2] /= (f32)t->slideTime;
        t->slideTurn /= S16Val(t->slideTime);
        if (((SavedTargetThing *)t)->farBand != 0) {
            func_006C4300(t, 4, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(t);
        } else {
            func_006C4300(t, 3, 0, 0.0f, 10.0f);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        n = t->slideTime - 1;
        t->slideTime = n;
        if (n <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            *(s16 *)t->unkC = t->unkCC6;
            t->timer1 = t->unkCC8;
        }
        break;
    }
}
#endif

typedef struct {
    s16 v[4];
} ThanatosRot4;

extern u8 D_0023BFE0;
extern void (*D_00707AB0[])(Thing *t);
s16 count_frames_in_same_cell(Thing *t);
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thanatos_TakeHit(Thing *t);
void Enemy_DecayKnockDown(Thing *t);
void Thanatos_CountTargetApartFrames(Thing *t, u8 slot);
void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 a);
void func_006C4B00(Thing *t);
void Actor_MoveByMotionStep(Thing *t);
void Char_RotatedDisplacement(Thing *t);
void *memset(void *p, s32 c, u32 n);
void request_spatial_actor_sound_bank12(Thing *t, s32 se, s32 unused);
void Thanatos_TurnHeadToTarget(Thing *t, u8 mode);
void enqueue_work_pointer_with_tags2_7(Thing *t);
void forward_actor_6f18a0_one(Thing *t);
s32 Enemy_IsSetInOtherRoom(Thing *t);
void Thanatos_Hide(Thing *t);

extern Thing *D_0023C028;
extern u8 D_0023C010;
extern u8 D_0023C014;
extern void (*D_00709210[])(Thing *t);
s32 Thanatos_TakeHitB(Thing *t);
void Enemy_SpawnEffect80OnBody(Thing *t);
void Thanatos_StepRampValue(Thing *t);
void Scr_StepNodeAnglePair(Thing *t);
void Thing_StepCameraSequence(Thing *t);
void func_006D34D0(Thing *t);

#ifdef VERSION_F2
/* File 2's own name for this. */
#define Thanatos_TakeHitB func_006DE5B0
#endif

/* The update of a Thanatos with a def entry (a scripted one), once a frame. Like Thanatos_Update it saves where it
   was (and notes in D_0023C010 whether it moved), clears the frame's flags and motion move, measures how far its
   target is, watches for the players (not in actions 3 and 4) and answers a pending hit (not in actions 0 and 4), but
   it takes its collision sphere from the model's data until unkC80 is set, runs the functions of D_00709210, keeps
   the dead flags (0x201) in step with its health, and counts down unkD48 and unk_D50. It roars every 30 frames.
   File 2 also sets byte 0xC4A, notes in byte 0xD81 whether unkD48 is counting, and sends byte 0xC54 on itself.
   Both games. */
/* match: the action tests are && chains, not switches. */
void Thanatos_UpdateScripted(Thing *t) {
#ifdef VERSION_F2
    FIELD(t, u8, 0xC4A) = 1;
#endif
    D_0023C028 = t->target;
    if (t->pos[0] == t->prevPos[0] && t->pos[2] == t->prevPos[2]) {
        D_0023C010 = 0;
    } else {
        D_0023C010 = 1;
    }
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(ThanatosRot4 *)t->prevRot = *(ThanatosRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x201;
    t->noHitTimer = 0;
    t->noFloor = 0;
    t->unkC82 = 0;
    D_0023C014 = 0;
    t->rootMove[0] = t->rootMove[1] = t->rootMove[2] = 0.0f;
    if ((s8)t->unkC80 == 0) {
        *(Vec4f *)&t->unkC70 = *D_006F4D2C[0][1];
        *(Vec4f *)t->sphere = *(Vec4f *)&t->unkC70;
        *(Vec4f *)t->prevSphere = *(Vec4f *)t->sphere;
    }
    if ((D_0023C028 = t->target) != NULL) {
        t->targetDist = Thing_GetPlayerDistance(t, D_0023C028->kind);
    }
    if (t->act[0] != 3 && t->act[0] != 4) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
    }
    if (t->act[0] != 0 && t->act[0] != 4 && t->hitPending != 0) {
        Thanatos_TakeHitB(t);
    }
    Enemy_DecayKnockDown(t);
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    D_00709210[t->act[0]](t);
    if (t->unk_4 != 0) {
        Enemy_SpawnEffect80OnBody(t);
    }
    if (t->unkC82 == 0) {
        if (D_0023C014 != 0) {
            Actor_MoveByMotionStep(t);
        } else {
            Char_RotatedDisplacement(t);
        }
    } else {
        memset(t->vel, 0, 12);
    }
    if (t->unkD48 > 0) {
#ifdef VERSION_F2
        FIELD(t, u8, 0xD81) = 1; /* File 2 also notes whether it is counting */
#endif
        t->unkD48--;
    } else {
#ifdef VERSION_F2
        FIELD(t, u8, 0xD81) = 0;
#endif
        t->unkD48 = 0;
    }
    if (--t->unk_D4A <= 0) {
        t->unk_D4A = 30;
        request_spatial_actor_sound_bank12(t, 6, 0);
    }
    if (t->unk_D50 != 0) {
        if (--t->unk_D50 <= 0) {
            t->unk_D50 = 0;
        }
    }
    Thanatos_TurnHeadToTarget(t, 1);
    Thanatos_StepRampValue(t);
    enqueue_work_pointer_with_tags2_7(t);
    Scr_StepNodeAnglePair(t);
    Thing_StepCameraSequence(t);
#ifdef VERSION_F2
    /* File 2 copies byte 0xC54 to 0xBCC and sends it on itself */
    FIELD(t, u8, 0xBCC) = FIELD(t, u8, 0xC54);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(t, FIELD(t, s8, 0xC54));
#else
    func_006D34D0(t);
#endif
}

/* The Thanatos's update, once a frame. A Thanatos with a def entry runs Thanatos_UpdateScripted instead. Otherwise it saves
   where it was, clears the frame's flags and motion move, measures how far its target is, watches for the players
   (not in actions 3, 4 and 10), answers a pending hit (not in actions 0 and 4) and runs the function of its action
   (D_00707AB0). Then it moves by its motion (by its motion's step when D_0023BFE0 is set), roars every 30 frames
   (not in action 10), and hides when its set's room is not ours.
   File 1 only. */
#ifdef VERSION_F1
/* match: the action tests are switches, with the cases in the original's compare order. */
void Thanatos_Update(Thing *t) {
    if (t->def != 0) {
        Thanatos_UpdateScripted(t);
        return;
    }
    D_0023BFF4 = t->target;
    count_frames_in_same_cell(t);
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(ThanatosRot4 *)t->prevRot = *(ThanatosRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x201;
    t->noHitTimer = 0;
    t->noFloor = 0;
    t->unkC82 = 0;
    D_0023BFE0 = 0;
    t->rootMove[0] = t->rootMove[1] = t->rootMove[2] = 0.0f;
    if ((D_0023BFF4 = t->target) != NULL) {
        t->targetDist = Thing_GetPlayerDistance(t, ((Thing *)D_0023BFF4)->kind);
    }
    switch (t->act[0]) {
    case 10:
    case 4:
    case 3:
        break;
    default:
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0);
        break;
    }
    switch (t->act[0]) {
    case 4:
    case 0:
        break;
    default:
        if (t->hitPending != 0) {
            Thanatos_TakeHit(t);
        }
        break;
    }
    switch (t->act[0]) {
    case 3:
        break;
    default:
        Enemy_DecayKnockDown(t);
        break;
    }
    Thanatos_CountTargetApartFrames(t, t->targetIndex);
    if (t->act[0] != 0) {
        send_once_actor_event_from_four_scenario_tables_candidate(t, 0);
    }
    Enemy_DecayKnockDown(t);
    D_00707AB0[t->act[0]](t);
    func_006C4B00(t);
    if (t->unkC82 == 0) {
        if (D_0023BFE0 != 0) {
            Actor_MoveByMotionStep(t);
        } else {
            Char_RotatedDisplacement(t);
        }
    } else {
        memset(t->vel, 0, 12);
    }
    if (t->act[0] != 10) {
        if (--t->unk_D4A <= 0) {
            t->unk_D4A = 30;
            request_spatial_actor_sound_bank12(t, 6, 0);
        }
    }
    Thanatos_TurnHeadToTarget(t, 0);
    enqueue_work_pointer_with_tags2_7(t);
    forward_actor_6f18a0_one(t);
    if (t->act[0] != 0 && t->act[0] != 10 && Enemy_IsSetInOtherRoom(t)) {
        Thanatos_Hide(t);
    }
}
#endif

