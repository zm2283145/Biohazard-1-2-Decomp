/* FILE 1 ONLY | game > enemies > severed arms > severed_arms_f1.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "thing.h"
#include "object.h"

extern void (*D_0023B240[2])(Thing *t);
extern u8 gFrameStep;
extern void (*D_006FFFD0[])(Thing *);

void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, u8 b);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 Thing_TakeCandidateTarget(Thing *t);
void func_006BBB60(Thing *t, s32 a, s32 b);
void activate_actor_animation_track_banks(Thing *t);
void SeveredArms_SetMotion(Thing *t, s32 motion);
s16 Enemy_RandomWaitFrames(void);

/* Action 1: keeps track of its target and runs the function of its current step.
   File 1 only. */
void tick_actor_6edec0_primary_one_tracking(Thing *t) {
    if (t->scripted != 1) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, t->unkD55);
    }
    Thing_PickTarget(t, 0xFA0);
    D_0023B240[t->act[1]](t);
}

/* Plays its motion until it touches someone, whom it then grabs (action 2, step 1). When its target stays 500 or more
   away for 300 frames it gives up (action 3).
   File 1 only. */
void tick_actor_6edec0_link_response(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->grabAnswer == 1) {
        if (Thing_TakeCandidateTarget(t) != 0) {
            if (t->hitWhere == 0) {
                t->hasGoal = 0;
            } else {
                t->hasGoal = 1;
            }
            func_006BBB60(t, 2, 1);
        }
    } else if (!(t->targetDist < 500.0f)) {
        if (t->timer1 != 0) {
            if (--t->timer1 <= 0) {
                t->parts[33] |= 1;
                func_006BBB60(t, 3, 0);
            }
        } else {
            t->timer1 = 300 / gFrameStep;
        }
    }
}

/* Action 2, the grab: runs the function of its current sub-step, and gives up (action 3) when its target leaves motion
   0xB0, being held, during sub-steps 2 to 4.
   File 1 only. */
void tick_actor_6edec0_link_interaction(Thing *t) {
    DrawObjFull *target = t->target;

    t->moveFlags = 0x2C;
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        func_006BBB60(t, 3, 0);
    }
    D_006FFFD0[t->act[2]](t);
}

/* Waits for its target to start motion 0xB0, being held, then starts its own motion 4 or 7 by the side it grabbed from.
   Gives up (action 3) when its wait runs out.
   File 1 only. */
void wait_actor_6edec0_link_state_b0(Thing *t) {
    DrawObjFull *target = t->target;

    if (target->motionKind == 0xB0) {
        t->act[2] += 2;
        t->timer1 = 3;
        if (t->hasGoal != 0) {
            SeveredArms_SetMotion(t, 4);
        } else {
            SeveredArms_SetMotion(t, 7);
        }
        activate_actor_animation_track_banks(t);
        target->unkB1C[2] = 0x62;
        return;
    }
    if (--t->timer2 <= 0) {
        func_006BBB60(t, 3, 0);
    }
}

/* Reads its sub-step when it has a target (no effect on the game).
   File 1 only. */
/* match: the original's read of act[2] goes nowhere and only a volatile read keeps it; being static and above its
   caller keeps the caller's values out of v0. */
static void SeveredArms_UnusedStepRead(Thing *t) {
    if (t->target != NULL) {
        (void)*(volatile u8 *)&t->act[2];
    }
}

/* Sets how long the step it is starting waits: at random for action 1 step 0, 90 frames for step 1.
   File 1 only. */
void func_006BBBD0(Thing *t) {
    u8 action;

    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    action = t->act[0];
    switch (action) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 1:
            t->timer1 = 90;
            break;
        }
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    SeveredArms_UnusedStepRead(t);
}
