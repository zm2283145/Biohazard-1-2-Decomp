/* BOTH GAMES | game > enemies > crow > crow_motion_and_next_step.c */
/* The crow (enemy type 5): changing its motion (Crow_SetMotion), choosing its next step in the moving action, and
   starting an action (Crow_StartAction). */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "crow.h"
#include "enemy_update.h"

extern u8 gFrameStep;           /* frames per game frame (1, or 2 at 30 fps) */
extern s8 D_006D8030[][3];      /* four rounds of three resting steps */

#ifndef VERSION_F2
s8 D_006D8030[5][3] = {
    {0, 5, 3}, {0, 2, 3}, {0, 6, 4}, {0, 0, 0}, {0, 0, 0},
};
#endif

/* Changes motion only when the crow is playing a different one. Action 1 blends for five frames per game
   frame, with the sign reversed in step 11. Actions 0 and 5 start without a blend.
   Both games. */
void Crow_SetMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;

    if (t->motion != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if (t->act[1] == 11) {
                blend = -5.0f * gFrameStep;
            } else {
                blend = 5.0f * gFrameStep;
            }
        } else if (t->act[0] == 5) {
            blend = 0.0f;
        }
#ifdef VERSION_F2
        Enemy_StartMotionLayers(t, motion, start, blend);
#else
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, blend);
#endif
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_30_f2.c. */
/* Goes on to another step of action 1 and tells the other players: from steps 0 to 6 one or two on, at random, in the
   round of three that the crow's variant picks; from step 7 up, step 9.
   File 1 only. */
void Crow_ChooseNextMoveStep(Thing *t) {
    s8 i;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_006D8030[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->nextStep = D_006D8030[(u8)t->unkB9F & 3][(s8)((i + (random_number(1) & 1) + 1) % 3)];
            break;
        }
    } else {
        t->nextStep = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Crow_StartStepTimers(t);
    t->tellOthers = 1;
}

/* With a target, takes off (action 1, step 7), or goes on to the next move step when its interest in the target is
   under 250 and its timer is clear.
   File 1 only. */
void Crow_TakeOffOrChooseNextStep(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->timer3 == 0 && t->interest[(u8)t->unkC25][t->targetIndex] <= 249) {
        Crow_ChooseNextMoveStep(t);
        return;
    }
    t->nextStep = 7;
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    t->act[3] = 0;
    t->act[2] = 0;
    Crow_StartStepTimers(t);
    t->tellOthers = 1;
}

/* Starts an action at a step, keeps the old pair and tells the other players.
   File 1 only. */
void Crow_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Crow_StartStepTimers(t);
    t->tellOthers = 1;
}
