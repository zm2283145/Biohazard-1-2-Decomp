/* FILE 1 ONLY | game > enemies > type 30 > type_30_5_f1.c */
/* GAME.BIN: more action states: the players' played and held motions (actions 0x25, 0x30, 0x31, 0x34, 0xA0) and the
   interrupts on control loss, and the enemies' motion steps, chases, retreats and hidden waits. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(Thing *t, s32 act, s32 step);
void spawn_linked_effects_72_73_74(Thing *t);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion);
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);   /* a DrawObjFull or a Thing */

/* Starts motion 0x10 with linked effects, then moves the actor to action 4, substate 3 when the animation ends.
   File 1 only. */
void tick_actor_60bd20_primary_four_effect(Thing *o) {
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 0x10);
        spawn_linked_effects_72_73_74(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(o, 4, 3);
        }
        break;
    }
}

/* Starts motion 0x13 with linked effects, then moves the actor to action 4, substate 7 when the animation ends.
   File 1 only. */
void tick_actor_60bd20_primary_effect(Thing *o) {
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x201;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(o, 0x13);
        spawn_linked_effects_72_73_74(o);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(o, 4, 7);
        }
        break;
    }
}
