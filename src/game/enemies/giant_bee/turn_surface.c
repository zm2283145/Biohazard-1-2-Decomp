/* BOTH GAMES | game > enemies > giant bee > turn_surface.c */
/* Giant bee (type 6): surface transition step (action 1, step 7). */

#include "giant_bee.h"

/* Action 1, step 7. Changes to another surface and restores the saved step and motion. */
void GiantBee_TurnOnSurface(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 9, 0.0f);
        break;
    case 1:
        t->act[2] = 4;
        t->unkC82 = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0xA, 0.0f);
        break;
    case 2:
        t->act[2] = 5;
        t->unkC82 = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 9, 0.0f);
        break;
    case 3:
        t->act[2] = 6;
        t->unkC82 = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 9, 0.0f);
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, bee->oldMotion, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 0;
            } else {
                t->posture = 1;
            }
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, bee->oldMotion, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    case 6:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC82 = 1;
            t->prevAct[0] = t->act[0];
            t->prevAct[1] = t->act[1];
            t->act[1] = t->act[3];
            t->act[2] = 1;
            t->act[3] = 0;
            if (t->posture == 1) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, bee->oldMotion, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(bee->tilt, bee->normal, (s8)t->posture);
            t->tellOthers = 7;
        }
        break;
    }
    t->mtx[12] = t->pos[0];
    t->mtx[13] = t->pos[1];
    t->mtx[14] = t->pos[2];
}

