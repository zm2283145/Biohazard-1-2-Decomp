/* BOTH GAMES | game > enemies > regis licker > regis_licker_4.c */
/* Regis Licker (type 20). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "regis_licker.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Checks whether a target below the Regis Licker is within 100 units and starts the tongue snare (action 2, step 1).
   File 1 only. */
s32 RegisLicker_TryCloseSnare(Thing *t) {
    DrawObjFull *target = t->target;
    s32 i;

    if (t->hp <= 0) {
        return 0;
    }
    if (target == NULL) {
        return 0;
    }
    if (t->pos[1] < target->unk38[1]) {
        return 0;
    }
    if (t->act[0] == 1 && t->act[1] == 2) {
        return 0;
    }
    if (t->act[0] == 1 || t->act[0] == 3 || (t->act[0] == 2 && t->act[1] == 0)) {
        f32 tongueY = ((RegisBones *)t->model)->headBone->world[3][1];

        for (i = 0; i < 4; i++) {
            if (!(gPlayers[t->unkBB6[i]].unk38[1] <= tongueY)) {
                t->unkBB6[i] = 0;
            }
        }
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->unkC8C, t->unkBD0, 0xE);
        Thing_PickTarget(t, 250);
        if (test_and_apply_related_actor_interaction_admission_candidate(t, target, 0x10000, 0xE, 100.0f) != 0) {
            RegisLicker_SetAction(t, 2, 1);
            t->contactFlags |= 1;
            tick_actor_animation_tracks_candidate(t, 1.0f);
            return 1;
        }
    }
    return 0;
}
