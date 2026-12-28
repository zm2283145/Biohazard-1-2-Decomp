/* FILE 2 ONLY | game > enemies > severed arms > severed_arms_f2.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "ctrl.h"
#include "object.h"
#include "script.h"
#include "options.h"
#include "thing.h"

extern void (*D_00740DD0[])(ActorF2 *);
void func_006BBB60(ActorF2 *a, s32 x, s32 y);
void activate_actor_animation_track_banks(ActorF2 *a);
void SeveredArms_SetMotion();
s16 Enemy_RandomWaitFrames();

void SeveredArms_LetGoStep();
void SeveredArms_WaitForHoldStep(ActorF2 *a);
void begin_actor_6edec0_interaction_wait();
void tick_actor_6edec0_interaction_entry();
void tick_actor_6edec0_interaction_repeat();

/* Holding a victim. */
void (*gSeveredArmsGrabPiecesF2[6])(ActorF2 *) = {
    (void (*)(ActorF2 *))begin_actor_6edec0_interaction_wait, (void (*)(ActorF2 *))SeveredArms_WaitForHoldStep,
    (void (*)(ActorF2 *))tick_actor_6edec0_interaction_entry,
    (void (*)(ActorF2 *))tick_actor_6edec0_interaction_repeat, (void (*)(ActorF2 *))SeveredArms_LetGoStep,
    (void (*)(ActorF2 *))SeveredArms_LetGoStep,
};

/* Runs the handler for the current phase of the action. In phases 2 to 4 it first drops to state 3 when the target has
   left state 0xB0 (byte 0x54B).
   File 2 only. */
void SeveredArms_HoldStep(ActorF2 *a) {
    ActorF2 *target = a->target;

    a->moveFlags = 0x2C;
    a->enemyFlags |= 0x2000;
    if (target->motionKind != 0xB0 && a->act[2] > 1 && a->act[2] < 5) {
        func_006BBB60(a, 3, 0);
        a->enemyFlags &= ~0x2000;
    }
    D_00740DD0[a->act[2]](a);
}

/* When the actor's target is in state 0xB0, moves the actor two action steps on with a 3 frame wait and starts its
   animation banks; otherwise counts down and, at zero, hands over and drops the actor's flag 0x2000.
   File 2 only. */
void SeveredArms_WaitForHoldStep(ActorF2 *a) {
    ActorF2 *target = a->target;

    if (target->motionKind == 0xB0) {
        a->act[2] += 2;
        a->timer1 = 3;
        if (a->unkC57 != 0) {
            SeveredArms_SetMotion(a, 4);
        } else {
            SeveredArms_SetMotion(a, 7);
        }
        activate_actor_animation_track_banks(a);
        target->unkB36 = 0x62;
        return;
    }
    if (--a->timer2 <= 0) {
        func_006BBB60(a, 3, 0);
        a->enemyFlags &= ~0x2000;
    }
}

/* Does nothing for this kind except read the target and action bytes.
   File 2 only. */
static void SeveredArms_UnusedStepRead(ActorF2 *a) {
    if (a->target != NULL) {
        /* match: the unused read of the action byte is what the original leaf compiles to; volatile keeps it */
        (void)*(volatile u8 *)&a->act[2];
    }
}

/* Same counter set-up as func_006F1D20, ending in SeveredArms_UnusedStepRead.
   File 2 only. */
void func_006CBA10(ActorF2 *a) {
    a->timer1 = 0;
    a->timer0 = 0;
    switch (a->act[0]) {
    case 1:
        switch (a->act[1]) {
        case 0:
            a->timer1 = Enemy_RandomWaitFrames(1, a->act[0]);
            break;
        case 1:
            a->timer1 = 0x5A;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    SeveredArms_UnusedStepRead(a);
}

/* Puts the actor in action 3 and returns 1.
   File 2 only. */
s32 enter_actor_6edec0_primary_three_and_classify_byte140_candidate(Thing *t) {
    t->act[0] = 3;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
