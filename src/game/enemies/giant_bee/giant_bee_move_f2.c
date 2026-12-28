/* FILE 2 ONLY | game > enemies > giant bee > giant_bee_move_f2.c */
/* Giant bee (type 6), File 2: moving about, changing surface and committing its movement. */

#include "common.h"
#include "thing.h"
#include "vu0.h"

/* A vector that is copied as a whole, float by float. */
typedef struct {
    f32 v[3];
} V3F;

/* The bee's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xD8];
    f32 move[3];             /* 0xD8: how far to move it this frame, as it is turned */
    f32 push[3];             /* 0xE4: the same, in the room's directions */
    u8 padF0[0xD18 - 0xF0];
    f32 normal[3];           /* 0xD18: the wall's normal */
    u8 padD24[0xD30 - 0xD24];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
    u8 padD40[0xD5E - 0xD40];
    u16 oldMotion;           /* 0xD5E: the motion it goes back to */
} GiantBee;

extern u8 gFrameStep; /* frames per game frame */
extern void (*D_0073CC00[])(Thing *t); /* the steps of action 1 */

void activate_actor_animation_track_banks(Thing *t);
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void Actor_BuildRotationFromTurns(s32 rx, s32 ry, s32 rz, f32 *m);
u16 random_number(s32 n);
void Mtx_RotAngles();
void func_00340310(s32 x, s32 y, s32 z, f32 *m);
void func_003404F0(f32 *out, f32 *a, f32 *b);
s16 Enemy_RandomWaitFrames(void);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start);
s32 Grid_ShortenSegment(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void GiantBee_ReadStepOnly(Thing *t);

void GiantBee_ChangeSurfaceStep(Enemy *t);
void GiantBee_ChaseTarget();
void GiantBee_Descend();
void GiantBee_DescendAndWatchStep();
void GiantBee_EmergeOntoWallStep();
void GiantBee_FlyToPointHeightStep();
void GiantBee_GlideStopAndGo();
void GiantBee_HoverNearPointStep();
void GiantBee_IdleStep();
void GiantBee_StandStep();
void GiantBee_SwoopAndBob();
void GiantBee_TakeOffFromWallStep();
void GiantBee_TakeOffStep();
void GiantBee_TurnInPlaceStep();
void GiantBee_WaitUnhittableStep();
void GiantBee_WalkAboutStep();
void GiantBee_WanderInAir();

/* Moving. */
void (*D_0073CC00[17])(Enemy *t) = {
    (void (*)(Enemy *t))GiantBee_IdleStep, (void (*)(Enemy *t))GiantBee_WalkAboutStep,
    (void (*)(Enemy *t))GiantBee_TakeOffStep, (void (*)(Enemy *t))GiantBee_TakeOffFromWallStep,
    (void (*)(Enemy *t))GiantBee_ChaseTarget, (void (*)(Enemy *t))GiantBee_Descend,
    (void (*)(Enemy *t))GiantBee_EmergeOntoWallStep, (void (*)(Enemy *t))GiantBee_ChangeSurfaceStep,
    (void (*)(Enemy *t))GiantBee_TurnInPlaceStep, (void (*)(Enemy *t))GiantBee_WaitUnhittableStep,
    (void (*)(Enemy *t))GiantBee_StandStep, (void (*)(Enemy *t))GiantBee_WanderInAir,
    (void (*)(Enemy *t))GiantBee_DescendAndWatchStep, (void (*)(Enemy *t))GiantBee_FlyToPointHeightStep,
    (void (*)(Enemy *t))GiantBee_HoverNearPointStep, (void (*)(Enemy *t))GiantBee_SwoopAndBob,
    (void (*)(Enemy *t))GiantBee_GlideStopAndGo,
};

/* Action 1, moving about: updates how interested the bee is in each player, then runs the step it is in.
   File 2 only. */
void GiantBee_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x18);
    D_0073CC00[t->act[1]](t);
}

/* Action 1, step 7: changes to another surface: starts the turn motion, waits for it to end, then goes back to the
   step it was in with the motion it had, now clinging to the floor, a wall or the ceiling as the turn says.
   File 2 only. */
void GiantBee_ChangeSurfaceStep(Thing *t) {
    GiantBee *bee = (GiantBee *)t;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->unkC82 = 1;
        GiantBee_PlayMotion(t, 9, 0.0f);
        break;
    case 1:
        t->act[2] = 4;
        t->unkC82 = 1;
        GiantBee_PlayMotion(t, 0xA, 0.0f);
        break;
    case 2:
        t->act[2] = 5;
        t->unkC82 = 1;
        GiantBee_PlayMotion(t, 9, 0.0f);
        break;
    case 3:
        t->act[2] = 6;
        t->unkC82 = 1;
        GiantBee_PlayMotion(t, 9, 0.0f);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            GiantBee_PlayMotion(t, bee->oldMotion, 0.0f);
            activate_actor_animation_track_banks(t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 0;
            } else {
                t->posture = 1;
            }
            GiantBee_PlayMotion(t, bee->oldMotion, 0.0f);
            activate_actor_animation_track_banks(t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            GiantBee_PlayMotion(t, bee->oldMotion, 0.0f);
            activate_actor_animation_track_banks(t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

/* Sets the wait (timer1) and the heading to keep that a step of action 1 starts with. File 1's twin is in
   giant_bee_actions.c.
   File 2 only. */
#ifdef NON_MATCHING /* 148 instructions, not 174: the step is compared in another order, and 15 and 16 share a block */
void GiantBee_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
            t->timer1 = (random_number(1) % 600 + 300) / gFrameStep;
            break;
        case 4:
            if (t->prevAct[0] == 1 && (t->prevAct[1] == 0xB || t->prevAct[1] == 4 || t->prevAct[1] == 0xF)) {
                *(s16 *)t->unkC = t->unk9A;
            } else {
                *(s16 *)t->unkC = t->rot[1];
            }
            t->timer1 = 30;
            break;
        case 8:
            *(s16 *)t->unkC = random_number(1) & 1;
            t->timer1 = (random_number(1) & 1) * 30 + 30;
            break;
        case 14:
            if (t->prevAct[0] == 1 && t->prevAct[1] == 0xF) {
                *(s16 *)t->unkC = t->unk9A;
            } else {
                *(s16 *)t->unkC = t->rot[1];
            }
            t->timer1 = ((random_number(1) % 6 + 3) * 30) / gFrameStep;
            break;
        case 11:
            if (t->prevAct[0] == 1 && t->prevAct[1] == 4) {
                *(s16 *)t->unkC = t->unk9A;
            } else {
                *(s16 *)t->unkC = t->rot[1];
            }
            break;
        case 15:
        case 16:
            *(s16 *)t->unkC = t->unk9A;
            t->timer1 = (random_number(1) % 3 + 1) * 10;
            break;
        }
    }
    GiantBee_ReadStepOnly(t);
}
#endif

/* Builds the bee's matrix from its heading and the surface it clings to, moves it by its own and by the outside
   movement stored for this frame, and clears both.
   File 2 only. */
void GiantBee_CommitMovement(Thing *t) {
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;
    GiantBee *bee = (GiantBee *)t;

    flmatInit(m);
    if (t->posture == 3) {
        Actor_BuildRotationFromTurns(t->rot[0], t->rot[1], t->rot[2], m);
    } else {
        func_00340310(t->rot[0], t->rot[1], t->rot[2], m);
        if (t->posture != 0) {
            flQuatCnv(bee->tilt, q);
            flmatMul33_2(m, q);
        }
    }
    flvecApplyMat33(w, bee->move, m);
    t->pos[0] = t->pos[0] + (w[0] + bee->push[0]);
    t->pos[1] = t->pos[1] + (w[1] + bee->push[1]);
    t->pos[2] = t->pos[2] + (w[2] + bee->push[2]);
    bee->move[2] = 0.0f;
    bee->move[1] = 0.0f;
    bee->move[0] = 0.0f;
    bee->push[2] = 0.0f;
    bee->push[1] = 0.0f;
    bee->push[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Looks for a wall within the given distance ahead at the given angle to its heading; returns 1 with the wall's
   normal and the point hit when there is one.
   File 2 only. */
s32 GiantBee_FindWallAhead(Thing *t, Vec3 *normalOut,
                                                                               Vec3 *pointOut, s16 yawOffset, f32 len) {
    f32 m[16];
    s32 kind;
    V3F hit;
    V3F dir;
    Vec3 end;
    s16 pitch = t->rot[0];
    s16 yaw = t->rot[1] + yawOffset;

    dir.v[2] = len;
    dir.v[1] = 0.0f;
    dir.v[0] = 0.0f;
    flmatInit(m);
    Mtx_RotAngles(pitch, yaw, 0, m);
    flvecApplyMat33(&end.x, dir.v, m);
    func_003404F0(&end.x, &end.x, t->pos);
    if (Grid_ShortenSegment(
            t->pos, &end.x, hit.v, dir.v, 0x20FFFF, 0, &kind) != 0) {
        if ((kind & 0xFF) != 2 && (kind & 0x100000)) {
            *(V3F *)normalOut = dir;
            *(V3F *)pointOut = hit;
            return 1;
        }
    }
    return 0;
}
