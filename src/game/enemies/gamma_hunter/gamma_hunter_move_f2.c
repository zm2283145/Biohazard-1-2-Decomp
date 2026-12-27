/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_move_f2.c */
/* Gamma hunter (type 23), File 2: moving about (action 1) and turning on the spot. */

#include "common.h"
#include "thing.h"
#include "gamma_hunter.h"

void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);
void GammaHunter_ChooseAction(Thing *t);

/* The gamma hunter's own fields, which thing.h does not have yet. */
typedef struct {
    u8 thing[0x188];
    u8 unk188;               /* 0x188: not 0: it moves in another way, with motions of its own */
} GammaHunter;

extern u8 gFrameStep; /* frames per game frame */

void activate_actor_animation_track_banks(Thing *t);
s32 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

void GammaHunter_ChaseTarget();
void GammaHunter_GlideToSavedSpot();
void GammaHunter_IdleCycle();
void GammaHunter_IdleStep();
void GammaHunter_LeapStep();
void GammaHunter_SideStepTurnStep();
void GammaHunter_TurnInPlaceStep(Enemy *t);
void GammaHunter_WalkRoute();

/* Movement. */
void (*D_00718460[8])(Enemy *t) = {
    (void (*)(Enemy *t))GammaHunter_IdleCycle, (void (*)(Enemy *t))GammaHunter_WalkRoute,
    (void (*)(Enemy *t))GammaHunter_TurnInPlaceStep, (void (*)(Enemy *t))GammaHunter_IdleStep,
    (void (*)(Enemy *t))GammaHunter_ChaseTarget, (void (*)(Enemy *t))GammaHunter_SideStepTurnStep,
    (void (*)(Enemy *t))GammaHunter_LeapStep, (void (*)(Enemy *t))GammaHunter_GlideToSavedSpot,
};

/* Action 1, moving about: updates how interested the gamma hunter is in each player, then runs the step it is in.
   File 2 only. */
void GammaHunter_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x11);
    D_00718460[t->act[1]](t);
}

/* Action 1, step 2: turns on the spot to one side with a matching motion until its wait ends (then it idles) or it
   finds a target.
   File 2 only. */
void GammaHunter_TurnInPlaceStep(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (((GammaHunter *)t)->unk188 != 0) {
            if (t->act[3] != 0) {
                t->unk9A = gFrameStep * -0xB6;
                GammaHunter_PlayMotion(t, 9, 0.0f);
            } else {
                t->unk9A = gFrameStep * 0xB6;
                GammaHunter_PlayMotion(t, 0xA, 0.0f);
            }
        } else if (t->act[3] != 0) {
            t->unk9A = gFrameStep * -0xA3;
            GammaHunter_PlayMotion(t, 7, 0.0f);
        } else {
            t->unk9A = gFrameStep * 0xA3;
            GammaHunter_PlayMotion(t, 8, 0.0f);
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        t->rot[1] += t->unk9A;
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            GammaHunter_StartMoving(t);
        } else if (Thing_PickTarget(t, 250) != 0) {
            GammaHunter_ChooseAction(t);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
