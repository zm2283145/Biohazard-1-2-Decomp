/* BOTH GAMES | game > enemies > gamma hunter > grab_attack_steps.c */
/* Gamma hunter (type 23): its two grab attacks (action 2, steps 3 and 5). */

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
#ifdef VERSION_F2
/* File 2 takes the target with its own routine. */
s32 func_0057E600(Thing *t);
#define Thing_TakeCandidateTarget func_0057E600
#endif

/* Action 2, step 3: reaches for its target with one attack motion and its sound; when the motion ends it goes back
   to idling, and when the target answers the grab it takes the target and goes to action 2, step 4. File 2 also sets enemy
   flag 0x2000 when it takes the target.
   Both games. */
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
#ifdef VERSION_F2
                    o->enemyFlags |= 0x2000;
#endif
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
   target and goes to action 2, step 6. File 2 also sets enemy
   flag 0x2000 when it takes the target.
   Both games. */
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
#ifdef VERSION_F2
                    o->enemyFlags |= 0x2000;
#endif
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
