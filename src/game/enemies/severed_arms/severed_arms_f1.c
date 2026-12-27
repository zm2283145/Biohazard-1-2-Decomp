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

void begin_actor_6edec0_interaction_wait();
void finish_actor_6edec0_interaction();
void tick_actor_6edec0_interaction_entry();
void tick_actor_6edec0_interaction_repeat();
void wait_actor_6edec0_link_state_b0(Enemy *t);

/* Holding a victim. */
void (*D_006FFFD0[6])(Enemy *) = {
    (void (*)(Enemy *))begin_actor_6edec0_interaction_wait, (void (*)(Enemy *))wait_actor_6edec0_link_state_b0,
    (void (*)(Enemy *))tick_actor_6edec0_interaction_entry, (void (*)(Enemy *))tick_actor_6edec0_interaction_repeat,
    (void (*)(Enemy *))finish_actor_6edec0_interaction, (void (*)(Enemy *))finish_actor_6edec0_interaction,
};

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
