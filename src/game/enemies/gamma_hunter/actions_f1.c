/* FILE 1 ONLY | game > enemies > gamma hunter > actions_f1.c */
/* Route-walk and water-edge transition helpers for the File 1 gamma hunter (type 23). */

#include "gamma_hunter.h"

/* Walks or swims along the gamma hunter's route in motion 4 or 5 until its timer expires, a target comes in range, its
   water flag changes, or it touches a wall when the room has no routes. */
void GammaHunter_WalkRoute(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->inWater != 0) {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 5, 0.0f);
        } else {
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 4, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (D_0023BED8 > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 1) {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 0, t->routeGroup);
            } else {
                refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->routeGroup);
            }
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            reset_actor_family_to_primary_one_with_random_idle_choice_candidate(t);
        } else if (Thing_PickTarget(t, 0xFA)) {
            choose_actor_family_next_state_from_contact_policy_and_target_geometry_candidate(t);
        } else if ((t->motion == 4 && t->inWater != 0) || (t->motion == 5 && t->inWater == 0)) {
            t->act[2] = 0;
        } else if (D_0023BED8 > 0) {
            refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, t->routeGroup);
            t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], 0xB6);
            GammaHunter_CheckWaterEdge(t);
        } else if (t->wallFlags != 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 1, 2);
            return;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_006F4DC0[t->speedRow][0]);
        break;
    }
}

/* When the gamma hunter touches a wall while following a route, probes the floor ahead and at its route goal and
   switches to step 6 (or step 7 at node 0xC in scenario 0x29, room 0xA) to cross into or out of water. */
void GammaHunter_CheckWaterEdge(Thing *t) {
    Vec3 probe;
    Vec3 off = D_006D63B0;
    u8 kindGoal;
    u8 kindAhead;
    s16 diff;

    if (t->wallFlags == 0) {
        return;
    }
    probe = t->goalPosVec;
    probe.y += 500.0f;
    Coll_GetFloorHeight(&probe.x, &kindGoal, 0x81);
    flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    func_003404F0(&probe.x, &off.x, t->pos);
    Coll_GetFloorHeight(&probe.x, &kindAhead, 0x81);
    diff = func_00346C50(t->pos, t->goalPos) - t->rot[1];
    if (D_003065AA[0] == 0x29 && D_003065AA[1] == 0xA && t->inWater != 0 && t->nextNode == 0xC) {
        set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 1, 7);
        return;
    }
    if (t->inWater == 0 && kindGoal == 0x81 && kindAhead == 0x81) {
        if (!(diff >= 0x2000 || diff <= -0x2000)) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 1, 6);
        }
    } else if (t->inWater != 0 && kindGoal != 0x81 && kindAhead != 0x81) {
        if (!(diff >= 0x2000 || diff <= -0x2000)) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 1, 6);
        }
    }
}
