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

/* Starts motion from frame start, unless it is the current one, with a blend of -5 (action 1, step 11) or 5 (the rest
   of action 1) per game frame, none otherwise. */
#ifdef NON_MATCHING   /* 7 words: the original also loads 5 for a last act[0] test that does nothing */
#pragma opt_propagation off
/* Mot_ActionBlend: motion action blend.
   The blend for the action t is in: -5 or 5 per game frame for action 1, else blend.
   Both games. */
static inline f32 Mot_ActionBlend(Thing *t, f32 blend) {
    if (t->act[0] == 0) {
        return blend;
    }
    if (t->act[0] == 1) {
        if (t->act[1] == 11) {
            f32 k = -5.0f;
            blend = k * (f32)(u32)gFrameStep;
        } else {
            f32 k = 5.0f;
            blend = k * (f32)(u32)gFrameStep;
        }
    } else if (t->act[0] == 5) {
    }
    return blend;
}

/* Starts a motion from the given frame, unless it is playing already, with the blend that the crow's action gives.
   Both games. */
void Crow_SetMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, start, Mot_ActionBlend(t,
            blend));
    }
}
#pragma opt_propagation reset
#endif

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
