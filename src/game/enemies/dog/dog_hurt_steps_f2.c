/* FILE 2 ONLY | game > enemies > dog > dog_hurt_steps_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: going down after a hit (Dog_LieDownStepF2) and choosing what
   follows a hit (Dog_ChooseAfterHitF2). */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void Dog_ChangeMotion(Thing *t, s32 motion, f32 start);
void Dog_StartDown(Thing *t);

void Dog_StartAction(Thing *t, s32 a, s32 b);

/* File 2: plays motion 0x23 with its flags set, then takes the exit that its health decides. The name is a guess.
   File 2 only. */
void Dog_LieDownStepF2(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->motion = -1;
        Dog_ChangeMotion(t, 0x23, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            Dog_StartDown(t);
        }
        break;
    }
}

/* File 2's version of Dog_ChooseAfterHit. When its health has run out or its knock-down counter reaches 1000, it goes
   to action 3, step 3 (from step 2) or to action 4, step 3, and health below 0 becomes 0. Otherwise, with its target
   more than 300 units away it goes to action 1, step 4, and else it makes its usual choice.
   File 2 only. */
void Dog_ChooseAfterHitF2(Thing *t) {
    s16 hp = t->hp;

    if (hp <= 0 || t->knockDown >= 1000) {
        if (hp < 0) {
            t->hp = 0;
        }
        if (t->act[1] == 2) {
            Dog_StartAction(t, 3, 3);
        } else {
            Dog_StartAction(t, 4, 3);
        }
    } else {
        if (t->targetDist > 300.0f) {
            Dog_StartAction(t, 1, 4);
        } else {
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
        }
    }
}
