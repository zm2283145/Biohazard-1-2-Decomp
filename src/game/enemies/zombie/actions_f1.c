/* FILE 1 ONLY | game > enemies > zombie > actions_f1.c */
/* Detour approach, enemy-set offset hold, stand-up, and slope idle actions for the File 1 zombie (types 0 and 1). */

#include "zombie_f1.h"

/* Steps along its detour goal until facing a close target, timing out, arriving within 50 units, losing target lock, or
   switching to a slope step (7 or 8). */
void Zombie_ApproachDetourGoal(Thing *t) {
    f32 goalDist;
    s16 halfCone;

    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0 &&
        select_actor_height_and_related_flag_action_transition_candidate(t) != 0) {
        return;
    }
    if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, t->unkC40 * D_006F4DC0[t->speedRow][1]) == 1) {
        t->timer1--;
        if (t->motion == 8) {
            func_00678E60(t, t->timer0, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
    }
    if (t->unkC39 != 0) {
        f32 dx = t->goalPos[0] - t->pos[0];
        f32 dz = t->goalPos[2] - t->pos[2];

        goalDist = func_00341860(dx * dx + dz * dz);
    } else {
        goalDist = 51.0f;
    }
    halfCone = (u32)t->unkC8C >> 1;
    if ((t->unkBD8 >= -halfCone && t->unkBD8 <= halfCone && t->unkBD4 < 100.0f) ||
        t->timer1 <= 0 || goalDist <= 50.0f) {
        t->act[2]++;
    } else if (!(t->enemyFlags & 0x800)) {
        t->act[2]++;
    } else if (t->unkD45 == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 7);
    } else if (t->unkD45 == -1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 8);
    }
}

/* Holds the zombie at its enemy set's rotated D_006E5548 offset with periodic groans, and enters action 2, step 8 when
   grabAnswer 1 claims a candidate target. */
void Zombie_HoldSetOffset(Thing *t) {
    Vec3 ofs;

    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
    if (--t->timer2 <= 0) {
        t->timer2 = 360 / D_0023BF7C;
        request_spatial_actor_sound_bank12((DrawObjFull *)t, (random_number(1) % 16) + 0x48, 0);
    }
    if (t->grabAnswer == 1) {
        if (Thing_TakeCandidateTarget(t) != 0) {
            request_spatial_actor_sound_bank12((DrawObjFull *)t, 0xE, 0);
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 8);
        }
    }
    ofs = D_006E5548;
    flvecRotY(&ofs.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = ofs.x + D_0071A030[t->set].pos[0];
    t->pos[2] = ofs.z + D_0071A030[t->set].pos[2];
}

/* Plays recovery motion 0x25 (unkBA3 == 2) or 0x26, adjusts slope posture past frame 100, and routes to the matching
   step of action 4 by health and enemy-set status. */
void Zombie_StandUp(Thing *t) {
    t->enemyFlags |= 0x201;
    D_0071A030[t->set].unk45 &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->unkBA3 == 2) {
            func_00678E60(t, 0x25, 0);
        } else {
            func_00678E60(t, 0x26, 0);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (t->unkBA3 == 2) {
                if (test_actor_nonpositive_health_and_roster_status_one_candidate(t) != 0) {
                    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                        t, 4, 0xA);
                } else {
                    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                        t, 4, 0);
                }
            } else {
                if (test_actor_nonpositive_health_and_roster_status_one_candidate(t) != 0) {
                    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                        t, 4, 0xB);
                } else {
                    save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                        t, 4, 2);
                }
            }
        } else if (t->unkD45 != 0 && !(t->motionTracks[0].frame <= 100.0f)) {
            sample_two_actor_joint_surface_heights_and_approach_incline_angles_candidate(t, (s8)(t->act[3] & 1));
        }
        break;
    }
}

/* Counts down t->timer1 before entering action 1, step 1, switching between flat (8), uphill (0xC), and downhill (0xE)
   idle motions as t->unkD45 changes. */
void Zombie_SwitchIdleByIncline(Thing *t) {
    ZombieInclineView *z = (ZombieInclineView *)t;

    t->moveFlags = 0xC;
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
    if (--t->timer1 <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 1);
        return;
    }
    switch (z->slopeStep) {
    case 0:
        if (t->unkD45 == 1) {
            z->slopeStep = 1;
            func_00678E60(t, 0xC, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            func_00678E60(t, 0xE, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        if (t->unkD45 == 0) {
            z->slopeStep = 0;
            func_00678E60(t, 8, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            func_00678E60(t, 0xE, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        if (t->unkD45 == 0) {
            z->slopeStep = 0;
            func_00678E60(t, 8, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (t->unkD45 == 1) {
            z->slopeStep = 1;
            func_00678E60(t, 0xC, 0);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    }
}
