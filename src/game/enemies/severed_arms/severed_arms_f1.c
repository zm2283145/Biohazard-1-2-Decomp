/* FILE 1 ONLY | game > enemies > severed arms > severed_arms_f1.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "thing.h"
#include "object.h"

extern void (*D_0023B240[2])(Thing *t);
extern u8 D_0023BF7C;
extern void (*D_006FFFD0[])(Thing *);

void func_00604750(Thing *t, f32 c, s32 a, f32 d, u8 b);
s32 Thing_PickTarget(Thing *t, s32 range);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 Thing_TakeCandidateTarget(Thing *t);
void func_006BBB60(Thing *t, s32 a, s32 b);
void activate_actor_animation_track_banks(Thing *t);
void func_006BBF30(Thing *t, s32 motion);
s16 func_00603480(void);

/* Action 1: keeps track of its target and runs the function of its current step. */
void tick_actor_6edec0_primary_one_tracking(Thing *t) {
    if (t->unkB9C != 1) {
        func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, t->unkD55);
    }
    Thing_PickTarget(t, 0xFA0);
    D_0023B240[t->act[1]](t);
}

/* Plays its motion until it touches someone, whom it then grabs (action 2, step 1). When its target stays 500 or more
   away for 300 frames it gives up (action 3). */
void tick_actor_6edec0_link_response(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (t->unkB1E == 1) {
        if (Thing_TakeCandidateTarget(t) != 0) {
            if (t->unkB1F == 0) {
                t->unkC39 = 0;
            } else {
                t->unkC39 = 1;
            }
            func_006BBB60(t, 2, 1);
        }
    } else if (!(t->unkBD4 < 500.0f)) {
        if (t->unkE != 0) {
            if (--t->unkE <= 0) {
                t->parts[33] |= 1;
                func_006BBB60(t, 3, 0);
            }
        } else {
            t->unkE = 300 / D_0023BF7C;
        }
    }
}

/* Action 2, the grab: runs the function of its current sub-step, and gives up (action 3) when its target leaves motion
   0xB0, being held, during sub-steps 2 to 4. */
void tick_actor_6edec0_link_interaction(Thing *t) {
    DrawObjFull *target = t->target;

    t->unk54A = 0x2C;
    if (target->unk54F != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        func_006BBB60(t, 3, 0);
    }
    D_006FFFD0[t->act[2]](t);
}

/* Waits for its target to start motion 0xB0, being held, then starts its own motion 4 or 7 by the side it grabbed from.
   Gives up (action 3) when its wait runs out. */
void wait_actor_6edec0_link_state_b0(Thing *t) {
    DrawObjFull *target = t->target;

    if (target->unk54F == 0xB0) {
        t->act[2] += 2;
        t->unkE = 3;
        if (t->unkC39 != 0) {
            func_006BBF30(t, 4);
        } else {
            func_006BBF30(t, 7);
        }
        activate_actor_animation_track_banks(t);
        target->unkB1C[2] = 0x62;
        return;
    }
    if (--FIELD(t, s16, 0x10) <= 0) {
        func_006BBB60(t, 3, 0);
    }
}

/* Reads its sub-step when it has a target (no effect on the game). */
/* match: the original's read of act[2] goes nowhere and only a volatile read keeps it; being static and above its
   caller keeps the caller's values out of v0. */
static void func_006BBBB0(Thing *t) {
    if (t->target != NULL) {
        (void)*(volatile u8 *)&t->act[2];
    }
}

/* Sets how long the step it is starting waits: at random for action 1 step 0, 90 frames for step 1. */
void func_006BBBD0(Thing *t) {
    u8 action;

    t->unkE = 0;
    *(s16 *)t->unkC = 0;
    action = t->act[0];
    switch (action) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
            t->unkE = 90;
            break;
        }
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    func_006BBBB0(t);
}
