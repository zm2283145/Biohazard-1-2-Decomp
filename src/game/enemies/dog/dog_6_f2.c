/* FILE 2 ONLY | game > enemies > dog > dog_6_f2.c */
/* GAME.BIN, File 2: actor state handlers that start a motion and wait on a timer or an animation, between 0x5C0000 and
   0x640000. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"

extern EnemySet D_0071A030[];
extern u8 D_24B1D0;

s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(ActorD *a, s32 act, s32 step);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(ActorD *a, s32 x, s32 slot, s32 y);

/* Fade-out step handler of a dead enemy: step 0 clears its health and sets the timers to 60 ticks (over D_24B1D0); step
   1 fades its colour to black and its alpha to 0 as the timer runs down, then hands over to action 5, step 4 and sets
   its set's byte 0x2A to 5. */
void func_005DD6A0(ActorD *a) {
    s16 left;
    s32 q;
    s32 slot;

    a->unk32 = 0xFF;
    a->unkCB0 |= 0x201;
    a->unk546 |= 4;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unk540 = 0;
        q = 0x3C / D_24B1D0;
        a->unkC = q;
        a->unkE = q;
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(a, 5, 4);
            a->unkC48 = 5;
            slot = a->unkBB0;
            D_0071A030[slot].unk2A = 5;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot, 5);
        } else {
            q = (a->unkE * 0xFF) / a->unkC;
            a->unkCE6 = q;
            a->unkCE5 = q;
            a->unkCE4 = q;
            a->unkCE7 = q;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(a, 0.0f);
}
