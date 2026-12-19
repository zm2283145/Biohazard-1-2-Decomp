/* FILE 2 ONLY | game > enemies > type 30 > type_30_8_f2.c */
/* GAME.BIN, File 2 only: functions that File 1 has once, and File 2 has again at other
   addresses under its own names (same code, other data addresses and offsets). */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
s8 tick_actor_animation_tracks_candidate(void *o, f32 speed);
void switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(Thing *t, s32 motion);
void spawn_linked_effects_72_73_74(void *o);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(Thing *t, s32 act, s32 step);

/* Starts motion 0x10 with linked effects, then moves the actor to action 4, substate 3 when the animation ends.
   File 2 only. */
void Enemy30_FallWithEffectsStep(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0x10);
        spawn_linked_effects_72_73_74(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 3);
        }
        break;
    }
}

/* Starts motion 0x13 with linked effects, then moves the actor to action 4, substate 7 when the animation ends.
   File 2 only. */
void Enemy30_FallOtherWayStep(Thing *t) {
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60bd20_motion_with_zero_offset_and_state_blend_candidate(t, 0x13);
        spawn_linked_effects_72_73_74(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(t, 4, 7);
        }
        break;
    }
}
