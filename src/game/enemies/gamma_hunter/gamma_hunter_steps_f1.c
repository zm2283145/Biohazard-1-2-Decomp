/* FILE 1 ONLY | game > enemies > gamma hunter > gamma_hunter_steps_f1.c */
/* Gamma hunter (type 23), File 1 only: GammaHunter_Move (action 1), GammaHunter_Hurt (action 3), GammaHunter_Down
 * (action 4), their first steps, and the grab attack steps of action 2. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"

extern u8 gEnemySetTimer[];
extern u8 gFrameStep;
s32 Thing_TakeCandidateTarget(Thing *t);

/* Action 1, moving about: updates how interested the gamma hunter is in each player, then runs the step it is in.
   File 1 only. */
void GammaHunter_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x11);
    D_006D6250[t->act[1]](t);
}

/* Action 3, being hurt: sets bit 0x10 of its enemy set's dead byte (meaning not known) and runs the hurt step it is
   in.
   File 1 only. */
void GammaHunter_Hurt(Thing *t) {
    gEnemySetsDead[t->set * 0x60] |= 0x10;
    jtbl_006D62A0[t->act[1]](t);
}

/* Action 3, step 0: flinches with one of two motions (a different pair in water), then chooses its next action.
   File 1 only. */
void GammaHunter_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            GammaHunter_PlayMotion(t, (t->act[3] & 1) + 0x1F, 0.0f);
        } else {
            GammaHunter_PlayMotion(t, (t->act[3] & 1) + 0x1D, 0.0f);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* Action 4, being down: runs the step the downed gamma hunter is in.
   File 1 only. */
void GammaHunter_Down(Thing *t) {
    jtbl_006D62B0[t->act[1]](t);
}

/* Action 4, step 0: lies on the ground until its wait ends or, when it fell without one, until its enemy set is
   told to start again; then gets up (action 4, step 1).
   File 1 only. */
void GammaHunter_LieDownStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    if (t->hp <= 0) {
        t->noHitTimer = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x25 || t->motion == 0x2A) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        Enemy_ForgetTargets(t);
        if (t->timer1 < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            GammaHunter_StartAction(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 2:
        if (gEnemySetTimer[t->set] == 0xFF) {
            GammaHunter_StartAction(t, 4, 1);
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 5:
        t->act[2] = 2;
        GammaHunter_PlayMotion(t, 0x2C, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    }
    func_0057E760(t, 0);
}

/* Action 4, step 5: dies: sets its health to 0, plays the fall, then lies still (action 4, step 3).
   File 1 only. */
void GammaHunter_DieStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        GammaHunter_PlayMotion(t, 0x30, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 3);
        }
        break;
    }
    func_0057E760(t, 0);
}

/* Action 4, step 8: dies as in step 5 but with the other fall motion (the one used in water), then lies still
   (action 4, step 6).
   File 1 only. */
void GammaHunter_DieInWaterStep(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    t->noHitTimer = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        GammaHunter_PlayMotion(t, 0x33, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_StartAction(t, 4, 6);
        }
        break;
    }
}

/* Action 2, step 3: reaches for its target with one attack motion and its sound; when the motion ends it goes back
   to idling, and when the target answers the grab it takes the target and goes to action 2, step 4.
   File 1 only. */
void GammaHunter_GrabAttackStep(Thing *o) {
    if (o->target != NULL) {
        o->noFloor = 1;
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->parts[33] &= 0xFE;
            GammaHunter_PlayMotion(o, 0x13, 0.0f);
            o->grabAnswer = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x68, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                GammaHunter_StartAction(o, 1, 3);
            } else if (o->grabAnswer == 1) {
                if (Thing_TakeCandidateTarget(o)) {
                    GammaHunter_StartAction(o, 2, 4);
                }
            }
            break;
        }
        if (o->act[0] != 2) {
            o->timer0 = 0x168 / gFrameStep;
        }
    }
}

/* Action 2, step 5: the same grab as step 3 with another motion and sound; when the target answers it takes the
   target and goes to action 2, step 6.
   File 1 only. */
void GammaHunter_GrabAttackOtherStep(Thing *o) {
    if (o->target != NULL) {
        o->noFloor = 1;
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->parts[33] &= 0xFE;
            GammaHunter_PlayMotion(o, 0x18, 0.0f);
            o->grabAnswer = 0;
            attach_contact_descriptor_from_three_banks_to_owner_packet(o, 0x69, 1);
            break;
        case 1:
            if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
                GammaHunter_StartAction(o, 1, 3);
            } else if (o->grabAnswer == 1) {
                if (Thing_TakeCandidateTarget(o)) {
                    GammaHunter_StartAction(o, 2, 6);
                }
            }
            break;
        }
        if (o->act[0] != 2) {
            o->timer0 = 0xB4 / gFrameStep;
        }
    }
}
