/* FILE 1 ONLY | game > enemies > default_enemy_f1.c */
/* An enemy that only stands there: no behaviour of its own, one motion. */

#include "common.h"
#include "thing.h"

void activate_actor_animation_track_banks(Thing *t);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(Thing *t, s32 motion, f32 start, f32 blend);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

/* Runs the enemy for a frame: the first time it appears in motion 0x64, after that the motion runs on.
   File 1 only. */
void initialize_model_work_bank_motion64_then_advance_unit_step_candidate(Thing *t) {
    t->moveFlags = 0x17;
    t->noHitTimer = 0xFF;
    t->noFloor = 0;
    t->enemyFlags |= 0x301;
    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(t, 0x64, 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    default:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    }
}
