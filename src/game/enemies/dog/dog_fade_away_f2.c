/* FILE 2 ONLY | game > enemies > dog > dog_fade_away_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: Dog_FadeAwayStepF2. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"

extern EnemySet gEnemySets[];
extern u8 gFrameStep;

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void Dog_StartAction(ActorD *a, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 x, s32 slot, s32 y);

/* File 2's version of Dog_FadeAwayStep: step 0 clears its health and starts a 60-tick timer; step 1 fades its colour
   and opacity as the timer runs down, then hands over to action 5, step 4.
   File 2 only. */
void Dog_FadeAwayStepF2(ActorD *a) {
    s16 left;
    s32 q;
    s32 slot;

    a->noHitTimer = 0xFF;
    a->unkCB0 |= 0x201;
    a->moveFlags |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->hp = 0;
        q = 60 / gFrameStep;
        a->timer0 = q;
        a->timer1 = q;
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Dog_StartAction(a, 5, 4);
            a->unkC48 = 5;
            slot = a->unkBB0;
            gEnemySets[slot].hiddenStep = 5;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 5);
        } else {
            q = (a->timer1 * 0xFF) / a->timer0;
            a->unkCE6 = q;
            a->unkCE5 = q;
            a->unkCE4 = q;
            a->unkCE7 = q;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(a, 0.0f);
}
