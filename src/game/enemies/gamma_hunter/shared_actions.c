/* BOTH GAMES | game > enemies > gamma hunter > shared_actions.c */
/* Shared idle, target chase, and knockdown recovery actions for the gamma hunter (type 23). */

#include "gamma_hunter.h"

/* Cycles between the gamma hunter's base idle motion and the alternate motion pair in D_006D62F0 until its loop count
   runs out or it picks a target. */
void GammaHunter_IdleCycle(Thing *t) {
    GammaMotionPair pair;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 3, 0.0f);
        } else {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 <= 0) {
                reset_actor_family_to_primary_one_with_random_idle_choice_candidate(t);
            } else {
                t->act[2]++;
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        }
        break;
    case 2:
        t->act[2] = 1;
        pair = D_006D62F0;
        if (t->inWater != 0) {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, pair.m[1][t->act[3]],
                                                                                           0.0f);
        } else {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, pair.m[0][t->act[3]],
                                                                                           0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    }
}

/* Pursues the gamma hunter's target along route nodes in motion 6 (or 5 in water) until its timer expires, it closes
   within 120 units, or its water flag changes. */
void GammaHunter_ChaseTarget(Thing *t) {
    if (t->timer2 < 0x7FFF) {
        t->timer2++;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 5, 0.0f);
        } else {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 6, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (D_0023BED8 > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 4) {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 0);
            } else {
                maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
            }
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        } else if (t->targetDist < 120.0f) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        } else if ((t->motion == 6 && t->inWater != 0) || (t->motion == 5 && t->inWater == 0)) {
            t->act[2] = 0;
        } else if (D_0023BED8 > 0) {
            t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], t->turnSpeed2);
            maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
            GammaHunter_CheckWaterEdge(t);
        } else {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_006F4DC0[t->speedRow][1]);
        break;
    }
}

/* Plays the gamma hunter's knockdown motion for land or water and hit side, calls func_0057E760 past frame 30, and
   enters the matching down or dead step of action 4 when the motion finishes. */
void GammaHunter_FinishFall(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            if (t->hitWhere == 0) {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x27, 0.0f);
            } else {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x28, 0.0f);
            }
        } else {
            if (t->hitWhere == 0) {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x25, 0.0f);
            } else {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x26, 0.0f);
            }
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                if (t->inWater != 0) {
                    set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 6);
                } else if (t->hitWhere == 0) {
                    set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 0);
                } else {
                    set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 3);
                }
            } else {
                if (t->inWater != 0) {
                    set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 8);
                } else if (t->hitWhere == 0) {
                    set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 2);
                } else {
                    set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 5);
                }
            }
        } else if (t->motionTracks[0].frame > 30.0f) {
            func_0057E760(t, 1);
        }
        break;
    }
}

/* Glides the gamma hunter over 20 frames to slideEnd/slideHeading while matching land or water motion. */
// src: BEHAVIOUR (action 0, network glide)
void GammaHunter_GlideToSavedSpot(Thing *t) {
    t->moveFlags = 5;
    t->unkC82 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->slideTime = 20;
        t->slideStep[0] /= t->slideTime;
        t->slideStep[1] /= t->slideTime;
        t->slideStep[2] /= t->slideTime;
        t->slideTurn /= t->slideTime;
        if (t->inWater != 0) {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 5, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (t->unkCCA[0] != 0) {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 6, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 4, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if ((t->motion == 4 || t->motion == 6) && t->inWater != 0) {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 5, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        } else if (t->motion == 5 && t->inWater == 0) {
            if (t->unkCCA[0] != 0) {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 6, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else {
                select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 4, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
        }
        func_003404F0(t->pos, t->slideStep, t->pos);
        t->rot[1] += t->slideTurn;
        if (--t->slideTime <= 0) {
            *(Vec3 *)t->pos = *(Vec3 *)t->slideEnd;
            t->rot[1] = t->slideHeading;
            t->act[0] = t->slideAct[0];
            t->act[1] = t->slideAct[1];
            t->act[2] = t->slideAct[2];
            t->act[3] = t->slideAct[3];
            t->timer0 = t->unkCC6;
            t->timer1 = t->unkCC8;
        }
        break;
    }
}
