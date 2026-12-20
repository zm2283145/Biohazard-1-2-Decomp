/* FILE 1 ONLY | game > enemies > gamma hunter > gamma_hunter_get_up_f1.c */
/* Gamma hunter (type 23), File 1: the steps of action 4 that collapse, lie down again and get up (steps 1 to 4, 6
   and 7).
 * File 2's twins of the get-up steps are in gamma_hunter_get_up_f2.c. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
#include "job.h"
#include "relation.h"
#include "thing.h"

extern u8 gEnemySetTimer[];
extern EnemySet gEnemySets[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void GammaHunter_PlayMotion(Thing *t, s32 motion, f32 start);
void GammaHunter_StartAction(Thing *t, s32 a, s32 b);
void GammaHunter_ChooseAction(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
void refresh_actor_control_and_snapshot_current_substate_candidate(Thing *t);
void Enemy_ForgetTargets(Thing *t);
void GammaHunter_AlignToFloor(Thing *t, s32 a);

/* Action 4, step 1: gets up with its first get-up motion, first turning round when it was lying in the motion 0x2C,
   refilling its health if it had none; when the motion ends it chooses its next action.
   File 1 only. */
void GammaHunter_GetUpTurnedStep(Thing *t) {
    s32 r = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x2C) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x2E, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        } else if (!(t->layers[0].frame <= 80.0f)) {
            r = 2;
        }
        break;
    }
    GammaHunter_AlignToFloor(t, r);
}

/* Action 4, step 2: collapses with one motion, health set to 0, then goes to action 4, step 0 to lie there.
   File 1 only. */
void GammaHunter_CollapseStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        if (t->motion == 0x25 || t->motion == 0x2A) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x2D, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 0);
        }
        break;
    }
    GammaHunter_AlignToFloor(t, 0);
}

/* Action 4, step 3: lies in a second lying motion until its wait is over (or, with no wait, until its enemy set's
   timer is off), then gets up in action 4, step 4.
   File 1 only. */
void GammaHunter_LieDownAgainStep(Thing *t) {
    s16 n;

    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GammaHunter_PlayMotion(t, 0x2F, 0.0f);
        activate_actor_animation_track_banks(t);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0) {
            GammaHunter_StartAction(t, 4, 4);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            GammaHunter_StartAction(t, 4, 4);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        GammaHunter_PlayMotion(t, 0x2F, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
    GammaHunter_AlignToFloor(t, 0);
}

/* Action 4, step 4: gets up with its second get-up motion, refilling its health if it had none; when the motion
   ends it chooses its next action.
   File 1 only. */
void GammaHunter_GetUpStep(Thing *t) {
    s32 r = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GammaHunter_PlayMotion(t, 0x31, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        } else if (!(t->layers[0].frame <= 80.0f)) {
            r = 2;
        }
        break;
    }
    GammaHunter_AlignToFloor(t, r);
}

/* Action 4, step 6: lies in a third lying motion until its wait is over (or its enemy set's timer is off), then
   gets up in action 4, step 7.
   File 1 only. */
void GammaHunter_LieDownLastStep(Thing *t) {
    s16 n;

    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x28) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x32, 0.0f);
        activate_actor_animation_track_banks(t);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        n = t->timer1 - 1;
        t->timer1 = n;
        if (n < 0) {
            GammaHunter_StartAction(t, 4, 7);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            GammaHunter_StartAction(t, 4, 7);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        GammaHunter_PlayMotion(t, 0x32, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
}

/* Action 4, step 7: gets up with the last of its three get-up motions, refilling its health if it had none; when
   the motion ends it chooses its next action.
   File 1 only. */
void GammaHunter_GetUpLastStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GammaHunter_PlayMotion(t, 0x34, 0.0f);
        gEnemySetTimer[t->set] = 0xFF;
        if (t->hp <= 0) {
            t->hp = t->maxHp;
        }
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}
