/* BOTH GAMES | game > enemies > giant bee > giant_bee_actions.c */
/* Giant bee (type 6), both games: starting motions and actions, turning, choosing a hit step and an attack,
   flying on. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern u8 gFrameStep; /* frames per game frame */
extern f32 D_006FC1E8[]; /* the point the bees with unk4 at 1 stay near */
extern void (*D_0023B078[2])(Thing *t); /* by unk4: how it picks an action toward its target */

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed); /* > 0: the motion has ended */
void GiantBee_SetStepTimers(Thing *t);
s16 func_00346C50(const f32 *from, const f32 *to);
void GiantBee_TurnBy(Thing *t, s16 a);
s16 S16_ClampAbs(s16 v, s16 lim);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);
#ifdef VERSION_F2
void Enemy_StartMotionLayers(Thing *t, s16 motion, f32 start, f32 blend);
#endif

/* Starts a motion, blending into it over 10 frames (no blend in action 0, and none in action 1 after some motions
   or into one motion); a motion that is already playing plays on.
   Both games. */
void GiantBee_PlayMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 10.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if (cur == 9 || cur == 10) {
                blend = 0.0f;
            } else if (cur == 5) {
                blend = 0.0f;
            } else if (motion == 3) {
                blend = 0.0f;
            }
        }
#ifdef VERSION_F2
        Enemy_StartMotionLayers(t, motion, start, blend);
#else
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
#endif
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

s16 Enemy_RandomWaitFrames(void);

#ifndef VERSION_F2
/* Does nothing: all that is left of it is a read of the bee's step.
   match: being static and above GiantBee_SetStepTimers keeps the caller's values out of v0.
   File 1 only. */
static void GiantBee_ReadStepOnly(Thing *t) {
    if (t->target != NULL && t->act[0] == 1) {
        (void)*(volatile u8 *)&t->act[2];
    }
}

/* Sets the wait (timer1) and the heading to keep that each step of action 1 starts with. File 2's twin is in
   giant_bee_move_f2.c.
   File 1 only. */
void GiantBee_SetStepTimers(Thing *t) {
    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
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
            t->timer1 = (random_number(1) & 0xFFFF) % 2 * 30 + 30;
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
            *(s16 *)t->unkC = t->unk9A;
            t->timer1 = (random_number(1) % 3 + 1) * 10;
            break;
        case 16:
            *(s16 *)t->unkC = t->unk9A;
            t->timer1 = (random_number(1) % 3 + 1) * 10;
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
    GiantBee_ReadStepOnly(t);
}
#endif

/* Starts the given action at the given step and sets that step's timers.
   Both games. */
void GiantBee_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    GiantBee_SetStepTimers(t);
    if ((u8)act == 10) {
        t->tellOthers = 0x20;
    } else {
        t->tellOthers = 1;
    }
}

/* Turns the bee toward the point its type stays near (type 1) or toward its target.
   Both games. */
void GiantBee_TurnTowardTarget(Thing *t) {
    s16 a;

    if (t->unk4 == 1) {
        a = func_00346C50(t->pos, D_006FC1E8) - t->rot[1];
    } else {
        a = t->targetAngle;
    }
    GiantBee_TurnBy(t, a);
}

/* Turns the bee by the given angle, at most 18 degrees at a time; an angle of 5 degrees or less is left alone.
   Both games. */
void GiantBee_TurnBy(Thing *t, s16 a) {
    if (a >= 0x38F || a < -0x38E) {
        t->rot[1] += S16_ClampAbs(a, 0xCCD);
    }
}

/* Starts action 3 at the step that fits what the bee clings to: step 9 on the floor, 7 on a wall, 10 in the air, and
   (an original bug) 10 on the ceiling instead of 8.
   Both games. */
void GiantBee_ChooseHitStep(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->posture) {
    case 0:
        t->act[1] = 9;
        break;
    case 1:
        t->act[1] = 7;
        break;
    case 2:
        /* @bug: no break, so step 8 (it lets go of the ceiling) becomes step 10. */
        t->act[1] = 8;
    case 3:
        t->act[1] = 10;
        break;
    }
}

/* Picks its next action toward its target, the way its type does.
   Both games. */
void GiantBee_ChooseAttack(Thing *t) {
    if (t->target != NULL) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        D_0023B078[t->unk4](t);
    }
}

/* Flies on: hovers near its point when its type is 1, otherwise chases (action 1, step 4).
   Both games. */
void GiantBee_FlyOn(Thing *t) {
    if (t->unk4 == 1) {
        GiantBee_StartAction(t, 1, 0xE);
    } else {
        GiantBee_StartAction(t, 1, 4);
    }
}

s32 Thing_PickTarget(Thing *t, s32 range);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(Thing *t, s32 range, s32 a, f32 far);

#ifdef VERSION_F2
#define GIANT_BEE_LEAVES_ALONE(p) ((p)->status & 0x8DC8)
#else
#define GIANT_BEE_LEAVES_ALONE(p) (((p)->status & 0x02000178) || (p)->act[0] == 5)
#endif

/* Chooses the next action of the bee type that stays near one point: attacks a target in reach in one of two ways
   (not a player in a state it leaves alone), otherwise hovers, or flies on one time in 4.
   Both games. */
void GiantBee_PickAttackNearPoint(Thing *t) {
    DrawObjFull *target;
    s32 code;

    if (Thing_PickTarget(t, 250) == 0) {
        GiantBee_StartAction(t, 1, 0xE);
        return;
    }
    target = t->target;
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(t, 0x10000, 0x18, 400.0f);
    switch (code) {
    case 4:
        if (GIANT_BEE_LEAVES_ALONE(target)) {
            t->act[0] = 1;
            t->act[1] = 0xE;
        } else {
            t->act[0] = 2;
            if (random_number(1) & 1) {
                t->act[1] = 0;
            } else {
                t->act[1] = 1;
            }
        }
        break;
    case 1:
    case 2:
    case 3:
    default:
        if (random_number(1) & 3) {
            t->act[0] = 1;
            t->act[1] = 0xE;
        } else {
            t->act[0] = 1;
            t->act[1] = 0xF;
        }
        break;
    }
    GiantBee_SetStepTimers(t);
    t->tellOthers = 1;
}
