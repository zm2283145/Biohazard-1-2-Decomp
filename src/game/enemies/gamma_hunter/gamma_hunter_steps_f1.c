/* FILE 1 ONLY | game > enemies > gamma hunter > gamma_hunter_steps_f1.c */
/* Gamma hunter (type 23): movement, grab attacks and death. */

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

extern u8 gFrameStep;
s32 Thing_TakeCandidateTarget(Thing *t);

/* Action 1, moving about: updates how interested the gamma hunter is in each player, then runs the step it is in.
   File 1 only. */
void GammaHunter_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x11);
    D_006D6250[t->act[1]](t);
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
    GammaHunter_AlignToFloor(t, 0);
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
