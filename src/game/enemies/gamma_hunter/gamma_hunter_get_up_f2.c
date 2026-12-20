// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_get_up_f2.c */
/* Gamma hunter (type 23), File 2: the steps that get it up after it was lying down. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "gamma_hunter.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void GammaHunter_ChooseAction(Thing *t);

extern EnemySet gEnemySets[];
extern u8 gEnemySetTimer[];
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);

/* Gets up with the get-up motion, refilling its health if it had none and telling the other players; when the
   motion ends it chooses its next action.
   File 2 only. */
void GammaHunter_GetUpStep(Thing *t) {
    s32 next = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        GammaHunter_PlayMotion(t, 0x31, 0.0f);
        if (t->hp <= 0) {
            t->hp = t->maxHp;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        }
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        } else if (!(t->layers[0].frame <= 80.0f)) {
            next = 2;
        }
        break;
    }
    GammaHunter_AlignToFloor(t, next);
}

/* Gets up as in the previous step, but first turns round when it was lying in the motion 0x2C, and uses the other
   get-up motion.
   File 2 only. */
void GammaHunter_GetUpTurnedStep(Thing *t) {
    s32 next = 0;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x2C) {
            t->rot[1] += -0x8000;
        }
        GammaHunter_PlayMotion(t, 0x2E, 0.0f);
        if (t->hp <= 0) {
            t->hp = t->maxHp;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        }
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        } else if (!(t->layers[0].frame <= 80.0f)) {
            next = 2;
        }
        break;
    }
    GammaHunter_AlignToFloor(t, next);
}
