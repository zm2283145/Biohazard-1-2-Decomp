/* FILE 2 ONLY | game > enemies > giant spider > giant_spider_f2.c */
/* Giant spider (type 7), File 2: GiantSpider_Move (action 1; D_0073E050), GiantSpider_Hurt (action 3;
   jtbl_0073E090) and
 * GiantSpider_Down (action 4; jtbl_0073E0A0) and the steps that go with them. The steps of all actions are listed in
 * giant_spider.c. */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"

/* The spider's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0xAC];
    f32 fallSpeed;           /* 0xAC */
    u8 padB0[0xD18 - 0xB0];
    f32 normal[3];           /* 0xD18: the wall's normal */
    u8 padD24[0xD30 - 0xD24];
    f32 tilt[4];             /* 0xD30: the quaternion that turns it to the surface it holds on to */
} GiantSpider;

extern u8 gFrameStep; /* frames per game frame */
extern EnemySet gEnemySets[];
extern void (*D_0073E050[])(Thing *t); /* the steps of action 1 */
extern void (*jtbl_0073E090[])(Thing *t); /* the steps of action 3 */
extern void (*jtbl_0073E0A0[])(Thing *t); /* the steps of action 4 */

u16 random_number(s32 n);
f32 Math_SafeSqrt(f32 x); /* square root */
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */

void GiantSpider_ChaseStep();
void GiantSpider_DieOtherSideStep();
void GiantSpider_DieStep();
void GiantSpider_Drop();
void GiantSpider_DropToFloor();
void GiantSpider_FallDownStep(Enemy *t);
void GiantSpider_Flinch();
void GiantSpider_GetUpOtherSideStep(Enemy *t);
void GiantSpider_GetUpStep(Enemy *t);
void GiantSpider_IdleStep();
void GiantSpider_JumpOffSurfaceStep();
void GiantSpider_SlideBackStep();
void GiantSpider_StaggerStep();
void GiantSpider_StandStep(Enemy *t);
void GiantSpider_TurnInPlaceStep();
void GiantSpider_TurnOntoSurface();
void GiantSpider_TurnToTargetStep(Enemy *t);
void GiantSpider_WalkAboutStep();

/* Moving on a surface. */
void (*D_0073E050[9])(Enemy *t) = {
    (void (*)(Enemy *t))GiantSpider_IdleStep, (void (*)(Enemy *t))GiantSpider_WalkAboutStep,
    (void (*)(Enemy *t))GiantSpider_TurnInPlaceStep, (void (*)(Enemy *t))GiantSpider_StandStep,
    (void (*)(Enemy *t))GiantSpider_ChaseStep, (void (*)(Enemy *t))GiantSpider_TurnToTargetStep,
    (void (*)(Enemy *t))GiantSpider_DropToFloor, (void (*)(Enemy *t))GiantSpider_TurnOntoSurface,
    (void (*)(Enemy *t))GiantSpider_SlideBackStep,
};

/* Hurt. */
void (*jtbl_0073E090[3])(Enemy *t) = {
    (void (*)(Enemy *t))GiantSpider_Flinch, (void (*)(Enemy *t))GiantSpider_JumpOffSurfaceStep,
    (void (*)(Enemy *t))GiantSpider_Drop,
};

/* Falling and getting up. */
void (*jtbl_0073E0A0[6])(Enemy *t) = {
    (void (*)(Enemy *t))GiantSpider_FallDownStep, (void (*)(Enemy *t))GiantSpider_GetUpStep,
    (void (*)(Enemy *t))GiantSpider_DieStep, (void (*)(Enemy *t))GiantSpider_StaggerStep,
    (void (*)(Enemy *t))GiantSpider_GetUpOtherSideStep, (void (*)(Enemy *t))GiantSpider_DieOtherSideStep,
};

/* Action 1, moving about: updates how interested the spider is in each player, looks for a target in steps 3 to 6,
   and runs the step it is in.
   File 2 only. */
void GiantSpider_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 3);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        Thing_PickTarget(t, 250);
    }
    D_0073E050[t->act[1]](t);
}

/* Action 1, step 3: stands still (motion 0) until its wait is over, then picks its next action.
   File 2 only. */
void GiantSpider_StandStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (--t->timer1 < 0) {
            GiantSpider_ChooseAction(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 1, step 5: turns on the spot toward its target until it nearly faces it or its wait ends.
   File 2 only. */
void GiantSpider_TurnToTargetStep(Thing *t) {
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->targetAngle < 0) {
            GiantSpider_PlayMotion(t, 7, 0.0f);
        } else {
            GiantSpider_PlayMotion(t, 8, 0.0f);
        }
        t->unk9A = gFrameStep * 0xCC;
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (--t->timer1 < 0 || (t->targetAngle < 0x800 && t->targetAngle > -0x800)) {
            GiantSpider_ChooseAction(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->unk9A);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}

/* Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (meaning not known) and runs the hurt step it is in;
   without health it cannot be hit (noHitTimer 0xFF).
   File 2 only. */
void GiantSpider_Hurt(Thing *t) {
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
    gEnemySets[t->set].dead |= 0x10;
    jtbl_0073E090[t->act[1]](t);
}

/* Action 4, being down: lets go of what it held on to and runs the step it is in; without health it cannot be hit
   (noHitTimer 0xFF).
   File 2 only. */
void GiantSpider_Down(Thing *t) {
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
    if (t->act[2] == 0) {
        t->posture = 0;
    }
    jtbl_0073E0A0[t->act[1]](t);
}

/* Action 4, step 0: goes down with motion 0xF, then lies there (step 1) or is dead (step 2).
   File 2 only. */
void GiantSpider_FallDownStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0xF, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp > 0) {
                GiantSpider_StartAction(t, 4, 1);
            } else {
                GiantSpider_StartAction(t, 4, 2);
            }
        }
        break;
    }
}

/* Action 4, step 1: gets up with motion 0x11, then picks its next action.
   File 2 only. */
void GiantSpider_GetUpStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0x11, 0.0f);
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartAction(t, 4, 0);
            } else {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Action 4, step 4: gets up with motion 0x10, then picks its next action.
   File 2 only. */
void GiantSpider_GetUpOtherSideStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GiantSpider_PlayMotion(t, 0x10, 0.0f);
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            if (t->hp <= 0) {
                GiantSpider_StartAction(t, 4, 0);
            } else {
                GiantSpider_ChooseAction(t);
            }
        }
        break;
    }
}

/* Starts action 1 at a random step (0 to 2; only 0 or 1 after step 2).
   File 2 only. */
void GiantSpider_StartRandomIdle(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    /* @bug: act[0] was set to 1 just above, so this test only looks at the step; File 1 tests the action it had
       before. */
    if (t->act[0] == 1 && t->act[1] == 2) {
        t->act[1] = random_number(1) & 1;
    } else {
        t->act[1] = random_number(1) % 3;
    }
    GiantSpider_SetStepTimers(t);
    t->tellOthers = 7;
}

/* In action 1, step 2, picks at random which way it turns (0 or 1).
   File 2 only. */
void GiantSpider_RollTurnSide(Thing *t) {
    if (t->act[0] == 1) {
        /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
        switch (t->act[1]) {
        case 2:
            t->act[3] = (u16)random_number(1) & 1;
            break;
        }
    }
}

/* The giant spider turns its matrix to the surface it clings to and moves by this frame's movement, its own and from
   outside, except for one variant of the spider in File 2.
   File 2 only. */
void GiantSpider_ApplyMovement(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    f32 w[3];
    f32 q[16];
    f32 *m = t->mtx;

    if (t->unk_4) {
        return;
    }
    flmatInit(m);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)m);
    if (t->posture != 0) {
        flQuatCnv(v->alignQuat, q);
        flmatMul33_2(m, q);
    }
    flvecApplyMat33(w, t->pushLocal, m);
    t->pos[0] = t->pos[0] + (w[0] + t->pushWorld[0]);
    t->pos[1] = t->pos[1] + (w[1] + t->pushWorld[1]);
    t->pos[2] = t->pos[2] + (w[2] + t->pushWorld[2]);
    t->pushLocal[2] = 0.0f;
    t->pushLocal[1] = 0.0f;
    t->pushLocal[0] = 0.0f;
    t->pushWorld[2] = 0.0f;
    t->pushWorld[1] = 0.0f;
    t->pushWorld[0] = 0.0f;
    m[12] = t->pos[0];
    m[13] = t->pos[1];
    m[14] = t->pos[2];
}

/* Keeps the spider on its wall: looks 100 units into the wall and moves it onto the point hit (only while it is on
   a wall).
   File 2 only. */
void GiantSpider_SnapToWall(Thing *t) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    GiantSpider *spider = (GiantSpider *)t;

    if (t->posture == 1) {
        to[0] = t->pos[0] - 100.0f * spider->normal[0];
        to[1] = t->pos[1] - spider->normal[1]; /* @bug: not scaled by 100 as x and z are */
        to[2] = t->pos[2] - 100.0f * spider->normal[2];
        if (Grid_ShortenSegment(
                t->pos, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
            func_003404F0(t->pos, hit, spider->normal);
            *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
        }
    }
}

/* Starts a motion, blending into it over 5 frames in action 1 (except from some motions). Leaving a motion that
   ends facing the other way turns the spider round. A motion that is already playing plays on.
   File 2 only. */
void GiantSpider_PlayMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (cur == 0x11) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x18) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x1B) {
            t->rot[1] += 0x8000;
        } else if (cur == 0xC) {
            t->rot[1] += 0x8000;
        }
        if (t->act[0] == 1 && cur != 2 && cur != 3 && cur != 0x11 && cur != 0x16 && cur != 5 && cur != 0xC) {
            blend = 5.0f * gFrameStep;
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* Starts a jump or fall: keeps its speed and gravity and sets its timer to the number of frames it takes to come
   down the given height.
   File 2 only. */
void GiantSpider_SetFallTimer(Thing *t, f32 h, f32 v) {
    f32 g;

    g = (f32)(u32)gFrameStep;
    ((GiantSpider *)t)->fallSpeed = v;
    t->unkD0 = g;
    t->timer1 = (v + Math_SafeSqrt(v * v + 2.0f * g * h)) / g;
    if (t->timer1 == 0) {
        t->timer1 = 1;
    }
}

/* Builds its tilt from the surface it holds on to and moves it for this frame. While it changes surface (action 1, step
   7) its matrix takes its new place first.
   File 2 only. */
void GiantSpider_ApplyTiltAndMove(Thing *t) {
    GiantSpider *spider = (GiantSpider *)t;

    if (t->act[0] == 1 && t->act[1] == 7) {
        t->mtx[12] = t->pos[0];
        t->mtx[13] = t->pos[1];
        t->mtx[14] = t->pos[2];
    }
    build_up_alignment_quaternion_for_one_or_two_modes_candidate(spider->tilt, spider->normal, t->posture);
    GiantSpider_ApplyMovement(t);
}

/* Starts motion 0x14, 0x15 or 0 by its action.
   File 2 only. */
void GiantSpider_SetRestingMotion(Thing *t) {
    f32 z = 0.0f;

    if (t->act[0] == 4) {
        if (t->act[1] == 2) {
            func_0057CC60(t, 0x15, z, z);
        } else {
            func_0057CC60(t, 0x14, z, z);
        }
    } else {
        func_0057CC60(t, 0, z, z);
    }
    activate_actor_animation_track_banks((DrawObjFull *)t);
}
