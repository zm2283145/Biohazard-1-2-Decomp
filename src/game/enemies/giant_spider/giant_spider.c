/* BOTH GAMES | game > enemies > giant spider > giant_spider.c */
/* Giant spider (type 7), both games: its steps for idling, turning, attacking, spitting, leaping and dropping, and the
 * surface helpers.
 *
 * It holds on to a surface: t->posture is 0 the floor, 1 a wall, 2 the ceiling. Its actions are 1 moving, 2 attacking,
 * 3 hurt and 4 down or dead. One function runs each action and calls the step in act[1] from a table:
 *   Action 1 (GiantSpider_Move, in giant_spider_f1.c and giant_spider_f2.c): 0 IdleStep, 1 WalkAboutStep,
 *     2 TurnInPlaceStep, 3 StandStep, 4 ChaseStep, 5 TurnToTargetStep, 6 DropToFloor, 7 TurnOntoSurface, 8
 * SlideBackStep.
 *   Action 2 (GiantSpider_Attack): 0 SpitStep, 1 LeapAtTargetStep, 2 SpitSlowStep, 3 BiteStep.
 *   Action 3 (GiantSpider_Hurt): 0 Flinch, 1 JumpOffSurfaceStep, 2 Drop.
 *   Action 4 (GiantSpider_Down): 0 FallDownStep, 1 GetUpStep, 2 DieStep, 3 StaggerStep, 4 GetUpOtherSideStep,
 *     5 DieOtherSideStep. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "script.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy_ai.h"

void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void Char_BounceHeadingOffWall(Thing *t, f32 *v);

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

typedef struct {
    f32 speed;
    u8 pad[8];
} Speed12;

extern Speed12 gEnemySpeedsColumn2[];

/* The slide of a spider to a saved pose: where it ends, the step of each of its 20 frames and what to go back to. */
typedef struct {
    u8 pad0[VER(0xCA4, 0xCBC)];
    Vec3 savedPos;  /* 0xCA4 */
    f32 step[3];    /* 0xCB0 */
    s16 count;      /* 0xCBC */
    s16 savedYaw;   /* 0xCBE */
    s16 yawStep;    /* 0xCC0 */
    u8 savedAct[4]; /* 0xCC2 */
    s16 savedC;     /* 0xCC6 */
    s16 savedE;     /* 0xCC8 */
    u8 alt;         /* 0xCCA */
} SlideView;
extern void (*jtbl_006FD110[])(Thing *t);


s16 Enemy_RandomWaitFrames();
void GiantSpider_RollTurnSide(Thing *t);
s16 func_00346C50(f32 *a, f32 *b);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void flQuatMul(f32 *a, f32 *b, f32 *out);

Vec3 D_006FD210 = { 0.0f, 1.0f, 0.0f };

Vec3 D_006FD220 = { 0.0f, -1.0f, 0.0f };

void GiantSpider_BiteStep();
void GiantSpider_LeapAtTargetStep(Enemy *t);
void GiantSpider_SpitSlowStep(Enemy *t);
void GiantSpider_SpitStep(Enemy *t);

/* Attacking. */
void (*jtbl_006FD110[4])(Enemy *t) = {
    (void (*)(Enemy *t))GiantSpider_SpitStep, (void (*)(Enemy *t))GiantSpider_LeapAtTargetStep,
    (void (*)(Enemy *t))GiantSpider_SpitSlowStep, (void (*)(Enemy *t))GiantSpider_BiteStep,
};

Vec3 D_006FD158 __attribute__((aligned(8))) = { 0.0f, 20.0f, 20.0f };

Vec3 D_006FD168 __attribute__((aligned(8))) = { 0.0f, 20.0f, 20.0f };

Vec3 D_006FD178 __attribute__((aligned(8))) = { 0.0f, 0.0f, 1.0f };

#ifdef VERSION_F2
typedef struct {
    s8 bank;
    u8 pad1[3];
    s16 frame0;
    s16 frame1;
} CategoryMot8F2;
#else
typedef struct {
    s8 bank;
    u8 pad1[7];
    s16 frame1;
    s16 frame0;
} CategoryMot12F1;
#endif

#ifdef VERSION_F2
CategoryMot8F2 D_0073E260[28] = {
    { 2, { 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0 }, 203, 203 },
    { 2, { 0, 0, 0 }, 204, 204 },
    { 2, { 0, 0, 0 }, 205, 205 },
    { 2, { 0, 0, 0 }, 206, 206 },
    { 2, { 0, 0, 0 }, 207, 207 },
    { 2, { 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0 }, 400, 400 },
    { 2, { 0, 0, 0 }, 401, 401 },
    { 2, { 0, 0, 0 }, 402, 402 },
    { 2, { 0, 0, 0 }, 403, 403 },
    { 2, { 0, 0, 0 }, 404, 404 },
    { 2, { 0, 0, 0 }, 405, 405 },
    { 2, { 0, 0, 0 }, 406, 406 },
    { 2, { 0, 0, 0 }, 411, 411 },
    { 2, { 0, 0, 0 }, 412, 412 },
    { 2, { 0, 0, 0 }, 407, 407 },
    { 2, { 0, 0, 0 }, 408, 408 },
    { 2, { 0, 0, 0 }, 409, 409 },
    { 2, { 0, 0, 0 }, 410, 410 },
    { 2, { 0, 0, 0 }, 408, 408 },
    { 2, { 0, 0, 0 }, 409, 409 },
};
#else
CategoryMot12F1 D_006FD2D0[28] = {
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 100, 100 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 200, 200 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 201, 201 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 202, 202 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 203, 203 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 204, 204 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 205, 205 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 206, 206 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 207, 207 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 300, 300 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 301, 301 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 302, 302 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 303, 303 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 400, 400 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 401, 401 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 402, 402 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 403, 403 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 404, 404 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 405, 405 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 406, 406 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 411, 411 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 412, 412 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 407, 407 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 408, 408 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 409, 409 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 410, 410 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 408, 408 },
    { 2, { 0, 0, 0, 0, 0, 0, 0 }, 409, 409 },
};
#endif

#ifndef VERSION_F2
typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;
#endif

#ifndef VERSION_F2
ActorHitSphere D_006FD270[] = {
    { { 0.0f, 0.0f,   0.0f }, 36.0f,  3 },
    { { 0.0f, 0.0f, -36.0f }, 42.0f, 34 },
    { { 0.0f, 0.0f,   0.0f }, -1.0f,  0 },
};

/* In File 2 these are reached through a separate table at D_0073E250. */
Vec4f D_006FD2B0 = { { 0.0f,   0.0f, 0.0f, 120.0f } };

Vec4f D_006FD2C0 = { { 0.0f, 120.0f, 0.0f, 120.0f } };
#endif

/* Plays its idle motion and counts down its wait; when a target appears or the wait ends it picks its next action.
   Both games. */
void GiantSpider_IdleStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                GiantSpider_StartRandomIdle(t);
            }
        } else {
            if (t->timer3 == 0 && Thing_PickTarget(t, 0xFA) != 0) {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Plays a turning motion and turns the spider on the spot, to the side its variant says, until the wait ends; then
   it chooses its next action.
   Both games. */
void GiantSpider_TurnInPlaceStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->act[3] != 0) {
            t->unk9A = gFrameStep * -0xCC;
            GiantSpider_PlayMotion(t, 7, 0.0f);
        } else {
            t->unk9A = gFrameStep * 0xCC;
            GiantSpider_PlayMotion(t, 8, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        if (--t->timer1 < 0) {
            GiantSpider_StartRandomIdle(t);
        } else if (t->timer3 == 0 && Thing_PickTarget(t, 0xFA) != 0) {
            GiantSpider_ChooseAction(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* The spider falls from the surface it clings to to the floor and lands, then chooses what to do next, or goes to
   its death action when it has no health left.
   Both games. */
void GiantSpider_DropToFloor(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    f32 height;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 4, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            t->act[2]++;
            t->noFloor = 1;
            height = t->pos[1] - (166.0f + v->lowerHeight);
            t->unkC40 = height;
            if (height == 0.0f) {
                t->unkC40 = D_00239E14;
            }
            GiantSpider_SetFallTimer(t, t->unkC40, -10.0f);
            t->timer1 *= gFrameStep;
            GiantSpider_PlayMotion(t, 5, 0.0f);
        }
        break;
    case 2:
        t->noFloor = 1;
        t->forward[1] -= t->accel[1];
        t->pos[1] += t->forward[1];
        if (tick_actor_animation_tracks_candidate(t, 20.0f / t->timer1) > 0 || t->pos[1] < 166.0f + v->lowerHeight) {
            t->act[2]++;
            t->noFloor = 0;
            t->posture = 0;
            Char_BounceHeadingOffWall(t, &v->refVec.x);
            t->pos[1] = v->lowerHeight;
            GiantSpider_PlayMotion(t, 6, 0.0f);
            t->tellOthers = 7;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantSpider_ChooseAction(t);
            } else {
                GiantSpider_StartAction(t, 4, 5);
            }
        }
        break;
    }
}

/* Gets the spider back to the action it was in before a turn onto another surface: restores the saved step and the
   motion for the new surface. File 1 also limits the timer in one scenario.
   Both games. */
static inline void restore_surface_action(Thing *t) {
    t->unkC82 = 1;
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[1] = t->act[3];
    t->act[2] = 1;
    t->act[3] = 0;
#ifdef VERSION_F1
    if (gOptionsScenario[0] == 0x29 && gOptionsRoom[0] == 0x25) {
        t->timer1 &= 0xF;
    }
#endif
    GiantSpider_PlayWalkOrStandMotion(t, (s8)t->act[1]);
}

/* Plays the turn onto another surface, then goes back to what the spider was doing, now standing on the new surface.
   Both games. */
void GiantSpider_TurnOntoSurface(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;

    t->noFloor = 1;
    t->moveFlags |= 0xD;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->unkC82 = 1;
        GiantSpider_PlayMotion(t, 2, 0.0f);
        break;
    case 1:
        t->act[2] = 4;
        t->unkC82 = 1;
        GiantSpider_PlayMotion(t, 3, 0.0f);
        break;
    case 2:
        t->act[2] = 5;
        t->unkC82 = 1;
        GiantSpider_PlayMotion(t, 2, 0.0f);
        break;
    case 3:
        t->act[2] = 6;
        t->unkC82 = 1;
        GiantSpider_PlayMotion(t, 2, 0.0f);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            restore_surface_action(t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, &v->refVec.x, (s8)t->posture);
            GiantSpider_SnapToWall(t);
            t->tellOthers = 7;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            restore_surface_action(t);
            if (t->posture == 1) {
                t->posture = 0;
            } else {
                t->posture = 1;
            }
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, &v->refVec.x, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            restore_surface_action(t);
            if (t->posture == 1) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, &v->refVec.x, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

/* Slides the spider back to the position and heading it saved, over 20 frames, while it plays its walking motion;
   then goes back to its saved action.
   Both games. */
void GiantSpider_SlideBackStep(Thing *t) {
    SlideView *p = (SlideView *)t;

    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        p->count = 0x14;
        p->step[0] /= (f32)p->count;
        p->step[1] /= (f32)p->count;
        p->step[2] /= (f32)p->count;
        p->yawStep /= p->count;
        GiantSpider_PlayMotion(t, 1, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        func_003404F0(t->pos, p->step, t->pos);
        t->rot[1] += p->yawStep;
        if (--p->count <= 0) {
            *(Vec3 *)t->pos = p->savedPos;
            t->rot[1] = p->savedYaw;
            t->act[0] = p->savedAct[0];
            t->act[1] = p->savedAct[1];
            t->act[2] = p->savedAct[2];
            t->act[3] = p->savedAct[3];
            t->timer0 = p->savedC;
            t->timer1 = p->savedE;
        }
        break;
    }
}

/* Action 2, attacking: runs the attack step the spider is in.
   Both games. */
void GiantSpider_Attack(Thing *t) {
    jtbl_006FD110[t->act[1]](t);
}

/* While it has a target, plays one motion and at frame 16 spits a shot at the target; then chooses its next action.
   Both games. */
void GiantSpider_SpitStep(Thing *t) {
    Vec3 v;

    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            GiantSpider_PlayMotion(t, 9, 0.0f);
            t->parts[33] &= 0xFE;
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[t->speedRow].speed) > 0) {
                GiantSpider_ChooseAction(t);
                t->timer3 = 0x12C / gFrameStep;
            }
            if (t->layers[0].frame == 16.0f) {
                v = D_006FD158;
                flvecApplyMat33_2(&v.x, t->mtx);
                func_003404F0(&v.x, &v.x, (f32 *)(FIELD(t->model, s32, 0x860) + 0x30));
                Shot_Create((DrawObjFull *)t, t->mtx, &v.x, t->rot, VER(0xC, 7), 0);
            }
            break;
        }
    }
}

/* Leaps at its target: plays the jump motion with a hit zone, falls under its own weight when high above the floor,
   and chooses its next move when it lands.
   Both games. */
void GiantSpider_LeapAtTargetStep(Thing *t) {
    f32 floor = t->floorY;

    if (!t->target) {
        return;
    }
    t->moveFlags |= 8;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 10, 0.0f);
        t->contactFlags &= ~1;
        attach_contact_descriptor_from_three_banks_to_owner_packet(t, 0x51, 1);
        break;
    case 2:
        t->forward[1] -= t->accel[1];
        t->pos[1] += t->forward[1];
        if (t->pos[1] < floor) {
            t->act[2] = 1;
        }
        /* fall through */
    case 1:
        floor = t->floorY;
        if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[t->speedRow].speed) > 0) {
            t->noFloor = 0;
            t->pos[1] = floor;
            GiantSpider_ChooseAction(t);
            t->timer3 = 300 / gFrameStep;
        }
        if (t->floorKind != 0xFF) {
            if (t->pos[1] < floor) {
                t->noFloor = 0;
            }
            if (t->act[2] == 1 && t->pos[1] > floor + 50.0f) {
                t->act[2]++;
                t->forward[1] = 0.0f;
                t->accel[1] = gFrameStep;
            }
        }
        break;
    }
}

/* While it has a target, plays one motion and at frame 30 spits a shot at the target; then chooses its next action.
   Both games. */
void GiantSpider_SpitSlowStep(Thing *t) {
    Vec3 v;

    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            t->act[2]++;
            GiantSpider_PlayMotion(t, 0xB, 0.0f);
            t->parts[33] &= 0xFE;
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(t, gEnemySpeedsColumn2[t->speedRow].speed) > 0) {
                GiantSpider_ChooseAction(t);
                t->timer3 = 0x12C / gFrameStep;
            }
            if (t->layers[0].frame == 30.0f) {
                v = D_006FD168;
                flvecApplyMat33_2(&v.x, t->mtx);
                func_003404F0(&v.x, &v.x, (f32 *)(FIELD(t->model, s32, 0x860) + 0x30));
                Shot_Create((DrawObjFull *)t, t->mtx, &v.x, t->rot, VER(0xC, 7), 0);
            }
            break;
        }
    }
}

/* Starts the fall of a drop from a surface: it is falling, so no floor holds it, and it turns to face along the
   surface it left. unkC40 is the height it falls.
   Both games. */
static inline void prepare_drop(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    f32 height;

    t->act[2]++;
    t->noFloor = 1;
    height = t->pos[1] - (D_00239E58 + v->lowerHeight);
    t->unkC40 = height;
    if (height == 0.0f) {
        t->unkC40 = D_00239E14;
    }
    t->posture = 0;
    Char_BounceHeadingOffWall(t, &v->refVec.x);
}

/* The fall of a drop: both start differently, then run the falling motion until the timer ends, then land.
   Both games. */
static inline void tick_drop(Thing *t, s32 landingMotion) {
    SpiderTail *v = (SpiderTail *)t;

    t->noFloor = 1;
    t->forward[1] -= t->accel[1];
    t->pos[1] += t->forward[1];
    if (--t->timer1 < 0) {
        t->act[2]++;
        t->noFloor = 0;
        t->pos[1] = v->lowerHeight;
        GiantSpider_PlayMotion(t, landingMotion, 0.0f);
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* The end of a drop: when the landing motion ends it goes to action 4, step 1 alive, else step 2.
   Both games. */
static inline void finish_drop(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        if (t->hp > 0) {
            GiantSpider_StartAction(t, 4, 1);
        } else {
            GiantSpider_StartAction(t, 4, 2);
        }
    }
}

/* Jumps off the surface it clings to in an arc, hangs for a moment, then falls.
   Both games. */
void GiantSpider_JumpOffSurfaceStep(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 25, 0.0f);
        t->timer0 = 20 / gFrameStep;
        Vec3_Scale(t->forward, &v->refVec.x, 5.0f * gFrameStep);
        t->forward[1] = 0.0f;
        t->accel[1] = gFrameStep;
        break;
    case 1:
        t->forward[1] -= t->accel[1];
        func_003404F0(t->pos, t->pos, t->forward);
        if (--t->timer0 > 0) {
            v->refVec.y -= D_00239D7C;
            flvecNormalize(&v->refVec.x);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, &v->refVec.x, 1);
        } else if (t->timer0 == 0) {
            t->forward[0] = t->forward[2] = 0.0f;
            v->refVec.y = -2.0f;
            flvecNormalize(&v->refVec.x);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, &v->refVec.x, 1);
        }
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            prepare_drop(t);
            GiantSpider_SetFallTimer(t, t->unkC40, t->forward[1]);
            GiantSpider_PlayMotion(t, 26, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        tick_drop(t, 27);
        break;
    case 3:
        finish_drop(t);
        break;
    }
}

/* Drops from the surface the spider clings to and falls, faster every frame.
   Both games. */
void GiantSpider_Drop(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 22, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            prepare_drop(t);
            GiantSpider_SetFallTimer(t, t->unkC40, -10.0f);
            GiantSpider_PlayMotion(t, 23, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        tick_drop(t, 24);
        break;
    case 3:
        finish_drop(t);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/giant_spider/giant_spider_f2.c. */
/* Saves its state and starts action 1 at a random step (0 to 2; only 0 or 1 after step 2).
   File 1 only. */
void GiantSpider_StartRandomIdle(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 2) {
        t->nextStep = random_number(1) & 1;
    } else {
        t->nextStep = random_number(1) % 3;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    GiantSpider_SetStepTimers(t);
    t->tellOthers = 7;
}

/* The giant spider picks its next move from the distance and angle of its target and the surface it clings to:
   chase, bite, lunge, or turn to face it first.
   Both games. */
void GiantSpider_ChooseAction(Thing *t) {
    DrawObjFull *target = t->target;
    s32 angle;

    if (target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 250 || t->timer3 > 0) {
        GiantSpider_StartRandomIdle(t);
        return;
    }
    switch (t->posture) {
    case 0:
        angle = 0x3FFC;
        t->chaseRange = 600.0f;
        break;
    case 1:
        angle = 0x3FFC;
        t->chaseRange = 250.0f;
        break;
    case 2:
        angle = 0x10000;
        t->chaseRange = 100.0f;
        break;
    }
    switch ((s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, angle, 3, t->chaseRange)) {
    case 1:
        t->act[0] = 1;
        t->act[1] = 4;
        break;
    case 2:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    case 3:
        if (t->posture == 0 && t->targetDist < 200.0f && (t->targetAngle >= 0x4000 || t->targetAngle <= -0x4000) &&
            !(target->status & VER(0x2000000, 0x8DC8)) && t->prevAct[0] != 2) {
            t->act[0] = 2;
            t->act[1] = 3;
        } else if (t->targetDist < t->chaseRange) {
            t->act[0] = 1;
            t->act[1] = 3;
        } else if (t->posture == 2 && t->targetDist < 200.0f && !(random_number(1) & 3)) {
            t->act[0] = 1;
            t->act[1] = 6;
        } else {
            t->act[0] = 1;
            t->act[1] = 4;
        }
        break;
    case 4:
        if (!(target->status & VER(0x2000000, 0x8DC8))) {
            switch (t->posture) {
            case 0:
                if (t->targetDist < 250.0f) {
                    t->act[0] = 2;
                    t->act[1] = 0;
                } else if (t->targetDist < 600.0f) {
                    t->act[0] = 2;
                    t->act[1] = 1;
                } else {
                    t->act[0] = 1;
                    t->act[1] = 4;
                }
                break;
            case 1:
                if (t->targetDist < 250.0f) {
                    Vec3 forward = D_006FD178;

                    flvecApplyMat33_2(&forward.x, t->mtx);
                    if (forward.y <= 0.5f) {
                        t->act[0] = 2;
                        t->act[1] = 0;
                    } else {
                        t->act[0] = 1;
                        t->act[1] = 3;
                    }
                } else {
                    t->act[0] = 1;
                    t->act[1] = 4;
                }
                break;
            case 2:
                if (t->targetDist < 100.0f) {
                    t->act[0] = 2;
                    t->act[1] = 2;
                } else {
                    t->act[0] = 1;
                    t->act[1] = 4;
                }
                break;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 3;
        }
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 3;
        break;
    }
    if (t->act[0] == 1 && (t->targetAngle > 0x2000 || t->targetAngle < -0x2000)) {
        t->act[3] = t->act[1];
        t->act[0] = 1;
        t->act[1] = 5;
    }
    GiantSpider_SetStepTimers(t);
    t->tellOthers = 7;
}

/* NOT USED BY FILE 2: its own is in game/enemies/giant_spider/giant_spider_f2.c. */
/* In action 1, step 2, picks at random which way it turns (0 or 1).
   File 1 only. */
void GiantSpider_RollTurnSide(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        default:
            return;
        case 2:
            t->act[3] = random_number(1) & 1;
            break;
        }
    }
}

/* Clears the spider's timers, arms the wait of the step it starts (a random time for some steps) and rolls its turn
   side.
   Both games. */
void GiantSpider_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    t->timer0 = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames(1);
            break;
        case 4:
            t->timer1 = (random_number(1) % 180 + 0x78) / gFrameStep;
            break;
        case 2:
        case 3:
            t->timer1 = (random_number(1) % 60 + 0x3C) / gFrameStep;
            break;
        case 1:
        case 5:
            t->timer1 = (random_number(1) % 120 + 0x3C) / gFrameStep;
            break;
        }
        break;
    }
    GiantSpider_RollTurnSide(t);
}

/* Puts the spider on the surface it met: turns it to face along it (turned half way round when it hangs on a ceiling
   and the surface runs across its normal), stands it off the surface by its radius and takes the surface's normal as
   its own.
   Both games. */
static inline void turn_onto_surface(Thing *t, Vec3 *hit, Vec3 *normal, Vec3 *origin) {
    SpiderTail *v = (SpiderTail *)t;
    s32 reverse;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->motion;
    t->act[3] = t->act[1];
    t->act[1] = 7;
    reverse = 0;
    if (!t->posture) {
        t->act[2] = 2;
    } else {
        t->act[2] = 3;
    }
    if (t->posture == 2) {
        if (flvecInnerProduct(&v->refVec.x, &normal->x) == 0.0f) {
            t->rot[1] = func_00346C50(&normal->x, &origin->x);
            reverse = 1;
        } else {
            t->rot[1] = func_00346C50(&origin->x, &normal->x);
        }
    } else {
        t->rot[1] = func_00346C50(&normal->x, &origin->x);
    }
    t->moveFlags |= 1;
    t->pos[0] = hit->x + 131.0f * normal->x;
    t->pos[1] = hit->y + 131.0f * normal->y;
    t->pos[2] = hit->z + 131.0f * normal->z;
    GiantSpider_ApplyMovement(t);
    if (reverse) {
        t->rot[1] += 0x8000;
    }
    t->tellOthers = 7;
    v->contact = *hit;
    v->refVec = *normal;
}

/* The giant spider looks a short way ahead along its path and turns onto a surface it can climb.
   Both games. */
void GiantSpider_TurnOntoWall(Thing *t) {
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    f32 length;
    s16 angle;

    if (!VER_LABEL(t->hasGoal, t->unk_4)) {
        length = flvecCalcLength(t->vel);
        if (length > 0.0f) {
            Vec3_Scale(&step.x, t->vel, 130.0f / length);
            func_003404F0(&end.x, &step.x, t->pos);
            if (Grid_ShortenSegment(
                    t->pos, &end.x, &hit.x, &normal.x, -1, 0, &kind)) {
                angle = GiantSpider_GetYawToPoint(t, &hit.x) - t->rot[1];
                if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
                    turn_onto_surface(t, &hit, &normal, &origin);
                }
            }
        }
    }
}

/* Remembers what the spider was doing and starts action 1, step 7 (turning onto another surface) at the given
   sub-step.
   Both games. */
static inline void start_surface_turn(Thing *t, s32 step) {
    SpiderTail *v = (SpiderTail *)t;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->motion;
    t->act[3] = t->act[1];
    t->act[1] = 7;
    t->act[2] = step;
}

/* The giant spider follows the surface it clings to round a corner, or goes back to the last place that held it.
   Both games. */
void GiantSpider_FollowSurfaceEdge(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 innerEnd;
    Vec3 start;
    Vec3 innerStart;
    Vec3 step;
    Vec3 origin = {0};
    f32 matrix[16];
    f32 q[4];
    f32 length;
    f32 radius = 131.0f;
    f32 inset = 20.0f;
    s16 angle;
    u8 side;

    if (VER_LABEL(t->hasGoal, t->unk_4)) {
        return;
    }
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    end = *(Vec3 *)t->vel;
    Vec3_Scale(&step.x, &end.x, 130.0f / length);
    end.x += step.x + (t->pos[0] + v->refVec.x);
    end.y += step.y + (t->pos[1] + v->refVec.y);
    end.z += step.z + (t->pos[2] + v->refVec.z);
    if (end.y < v->lowerHeight && !(t->pos[1] - end.y <= 125.0f)) {
        start_surface_turn(t, 2);
        t->rot[1] = func_00346C50(&origin.x, &v->refVec.x);
        t->pos[1] = v->lowerHeight + radius;
        GiantSpider_ApplyMovement(t);
        t->tellOthers = 7;
        return;
    }
    if (!(end.y <= v->upperHeight) && !(end.y - t->pos[1] <= 125.0f)) {
        start_surface_turn(t, 3);
        t->rot[1] = func_00346C50(&v->refVec.x, &origin.x);
        t->pos[1] = v->upperHeight - radius;
        GiantSpider_ApplyMovement(t);
        t->tellOthers = 7;
        return;
    }
    innerEnd.x = end.x - v->refVec.x * inset;
    innerEnd.y = end.y - v->refVec.y * inset;
    innerEnd.z = end.z - v->refVec.z * inset;
    func_003404F0(&start.x, t->prevPos, &v->refVec.x);
    innerStart.x = start.x - v->refVec.x * inset;
    innerStart.y = start.y - v->refVec.y * inset;
    innerStart.z = start.z - v->refVec.z * inset;

    if (Grid_ShortenSegment(
            &start.x, &end.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = GiantSpider_GetYawToPoint(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            start_surface_turn(t, 0);
            side = 2;
            goto align;
        }
    }
    if (Grid_ShortenSegment(
            &end.x, &innerEnd.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = GiantSpider_GetYawToPoint(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            side = 1;
            goto align;
        }
    }
    if (Grid_ShortenSegment(
            &innerEnd.x, &innerStart.x, &hit.x, &normal.x, -1, 0, &kind)) {
        angle = GiantSpider_GetYawToPoint(t, &hit.x) - t->rot[1];
        if ((kind & 1) && (kind & 0x100000) && angle > -0x1000 && angle < 0x1000) {
            start_surface_turn(t, 1);
            side = 3;
            goto align;
        }
    }
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
    Enemy_ForgetTargets(t);
    GiantSpider_SnapToWall(t);
    GiantSpider_StartAction(t, 1, 3);
    return;

align:
    if (side == 1) {
        Vec3_Sub(&v->contact.x, &hit.x, &step.x);
        v->refVec = normal;
        build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, &v->refVec.x, (s8)t->posture);
        return;
    }
    if (side == 2) {
        t->rot[1] = func_00346C50(&normal.x, &origin.x);
        t->pos[0] = hit.x + normal.x * radius;
        t->pos[1] = hit.y + normal.y * radius;
        t->pos[2] = hit.z + normal.z * radius;
    } else if (side == 3) {
        t->rot[1] = func_00346C50(&origin.x, &normal.x);
        t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
        t->pos[1] = hit.y - (innerEnd.y - end.y) - normal.y * radius;
        t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
    }
    GiantSpider_ApplyMovement(t);
    build_direction_pair_quaternion_from_normalized_sum_candidate(&v->refVec.x, &normal.x, q);
    flQuatCnv(q, matrix);
    if (matrix[8] == 1.0f) {
        matrix[8] = D_00239E30;
    }
    angle = (s16)(0.5f + 65536.0f * flArcSin(matrix[8]) / kTwoPi);
    t->rot[1] += (s16)(angle & 0xFFFF);
    v->contact = hit;
    v->refVec = normal;
    t->tellOthers = 7;
}

/* The giant spider looks ahead along its path and turns away from the floor or ceiling limit or a surface in its
   way, and returns 1 when it turned.
   Both games. */
s32 GiantSpider_SteerOffSurface(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    s32 kind;
    Vec3 target;
    Vec3 hit;
    Vec3 normal;
    Vec3 from;
    Vec3 to;
    f32 length;
    f32 reach = 262.0f;
    f32 offset = 20.0f;
    s16 turn = 0;

    if (VER_LABEL(t->hasGoal, t->unk_4)) {
        return 0;
    }
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return 0;
    }
    Vec3_Scale(&target.x, t->vel, reach / length);
    func_003404F0(&target.x, &target.x, t->pos);

    from.x = t->pos[0] - v->refVec.x * offset;
    from.y = t->pos[1];
    from.z = t->pos[2] - v->refVec.z * offset;
    to.x = target.x - v->refVec.x * offset;
    to.y = target.y;
    to.z = target.z - v->refVec.z * offset;
    if (t->posture == 1 && target.y < v->lowerHeight) {
        target = *(Vec3 *)t->pos;
        target.y -= reach;
        turn = 1;
    } else if (t->posture == 1 && !(target.y <= v->upperHeight)) {
        target = *(Vec3 *)t->pos;
        target.y += reach;
        turn = 1;
    } else if (Grid_ShortenSegment(
                   t->pos, &target.x, &hit.x, &normal.x, -1, 0, &kind) &&
               (kind & 1) && (kind & 0x100000)) {
        Vec3_Scale(&target.x, &normal.x, -reach);
        func_003404F0(&target.x, &target.x, t->pos);
        turn = 1;
    } else if (Grid_ShortenSegment(
                   &to.x, &from.x, &hit.x, &normal.x, -1, 0, &kind) &&
               (kind & 1) && (kind & 0x100000)) {
        Vec3_Scale(&target.x, &normal.x, reach);
        func_003404F0(&target.x, &target.x, t->pos);
        turn = 1;
    }
    if (turn) {
        t->rot[1] += S16_ClampAbs(GiantSpider_GetYawToPoint(t, &target.x) - t->rot[1], 0x800);
    }
    return (s8)turn;
}

/* Returns the heading from the spider to a point: in the world on the floor, otherwise in the frame turned to the
   surface it clings to.
   Both games. */
s16 GiantSpider_GetYawToPoint(Thing *t, f32 *target) {
    SpiderTail *v = (SpiderTail *)t;
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006FD210;
    Vec3 a = D_006FD220;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    switch (t->posture) {
    case 0:
        r = func_00346C50(t->pos, target);
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(&v->refVec.x, &b.x, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    case 2:
        build_direction_pair_quaternion_from_normalized_sum_candidate(&a.x, &v->refVec.x, q2);
        build_direction_pair_quaternion_from_normalized_sum_candidate(&v->refVec.x, &b.x, q1);
        flQuatMul(q2, q1, q0);
        flQuatCnv(q0, m);
        PointToPoint(&rel.x, target, t->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    }
    return r;
}
