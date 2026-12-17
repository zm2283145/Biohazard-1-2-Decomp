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

/* match: inline return keeps py/pz temporaries ordered identically to the retail register allocation. */
static inline f32 Gamma_F32Val(f32 v) {
    return v;
}

/* Scales and rotates rootMove into vel for the active action/step and advances pos. */
// src: BEHAVIOUR (root-motion step)
void GammaHunter_ApplyRootMotion(Thing *t) {
    f32 py;
    f32 pz;
    GammaScaleTable scaleTbl = D_006D6360;
    f32 rotMat[16];
    f32 scaleMat[16];

    flmatInit(rotMat);
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)rotMat);
    if (t->act[0] == 1 && t->act[1] == 6) {
        flmatMakeScale(scaleMat, 1.0f, scaleTbl.s[t->unkC37][0], scaleTbl.s[t->unkC37][1]);
        flmatMul33_2(rotMat, scaleMat);
    } else if (t->act[0] == 1 && t->act[1] == 7) {
        flmatMakeScale(scaleMat, 1.0f, 2.5f, 1.0f);
        flmatMul33_2(rotMat, scaleMat);
    } else if (t->act[0] == 2 && t->act[1] == 0) {
        flmatMakeScale(scaleMat, 1.0f, t->unkC40, 1.0f);
        flmatMul33_2(rotMat, scaleMat);
    } else if (!(t->moveFlags & 8)) {
        flmatMakeScale(scaleMat, t->scale[0], t->scale[1], t->scale[2]);
        flmatMul33_2(rotMat, scaleMat);
    }
    t->moveFlags &= ~8;
    flvecApplyMat33(t->vel, t->rootMove, rotMat);
    t->vel[0] *= t->moveScale;
    t->vel[1] *= t->moveScale;
    t->vel[2] *= t->moveScale;
    t->pos[0] += t->vel[0];
    py = Gamma_F32Val(t->pos[1]);
    t->pos[1] = py + t->vel[1];
    pz = Gamma_F32Val(t->pos[2]);
    t->pos[2] = pz + t->vel[2];
}

/* Probes floor and water surfaces below the hunter and updates its water posture and collision sphere. */
// src: BEHAVIOUR (water/floor probe)
void GammaHunter_UpdateWaterFloor(Thing *t) {
    GammaHunterView *gh = (GammaHunterView *)t;
    Vec3 probe;
    u8 waterKind;

    if (t->act[0] != 0 && (t->act[0] != 2 || t->act[2] == 0)) {
        t->floorY = Coll_GetFloorHeight(t->pos, &t->floorKind, 0xFF);
        probe = *(Vec3 *)t->pos;
        probe.y += 500.0f;
        t->waterY = Coll_GetFloorHeight(&probe.x, &waterKind, 0x81);
        if (waterKind == 0x81 && t->floorKind == 3) {
            t->noFloor = 1;
            t->inWater = 1;
            if (t->act[0] == 1 && (t->act[1] == 6 || t->act[1] == 7)) {
                return;
            }
            if (t->act[0] == 3 && t->act[1] == 3) {
                return;
            }
            t->pos[1] = t->waterY - 135.0f;
            t->castsShadow = 0;
            t->unkC38 = 0x81;
        } else if ((waterKind != 0x81 && t->floorKind == 3) || t->floorKind == 0xFF) {
            t->noFloor = 1;
            t->pos[1] = gh->savedFloorY;
        } else {
            t->inWater = 0;
            t->castsShadow = 1;
            t->unkC38 = 0;
        }
        t->unkC70 = *(ThingVec4 *)D_0023AB70[t->inWater];
        *(ThingVec4 *)t->sphere = t->unkC70;
        *(ThingVec4 *)t->prevSphere = *(ThingVec4 *)t->sphere;
    }
}

/* Runs the 5-step standing grab-and-swallow sequence in motions 0x14..0x17. */
// src: BEHAVIOUR (action 2, step 4 standing swallow)
void GammaHunter_GrabSwallowFront(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x14, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        ofs = D_006D6330;
        flvecRotY(&ofs.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        t->timer1 = 4;
        break;
    case 1:
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x17, 10.0f);
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x16, 0.0f);
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++;
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x15, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 1, 3);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 1);
        }
        break;
    }
    if (t->act[0] != 2) {
        t->timer0 = 360 / D_0023BF7C;
    }
}

/* Runs the 5-step leaping grab-and-swallow sequence in motions 0x19..0x1C. */
// src: BEHAVIOUR (action 2, step 6 leaping swallow)
void GammaHunter_GrabSwallowJump(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x19, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        ofs = D_006D6340;
        flvecRotY(&ofs.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = target->pos[0] + ofs.x;
        t->pos[2] = target->pos[2] + ofs.z;
        t->timer1 = 4;
        break;
    case 1:
        if (t->grabAnswer == 6) {
            t->act[2] = 4;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x1C, 10.0f);
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x1B, 0.0f);
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2] = 2;
            target->grabAnswer = 99;
        }
        break;
    case 2:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x1A, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 1, 3);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 4, 7);
        }
        break;
    }
    if (t->act[0] != 2) {
        t->timer0 = 180 / D_0023BF7C;
    }
}

/* Action 2, step 2. Traces wall clearance behind its target, pulls into alignment over 5 ticks in motion 0x11, then
   retreats into the water in motion 0x12 before resuming action 1 or 3 by health. */
void GammaHunter_StepSwallowPull(Thing *t) {
    GammaPullView *gh = (GammaPullView *)t;
    Thing *target = t->target;
    f32 hitPos[3];
    f32 normal1[4];
    f32 probe[4];
    f32 normal2[4];
    union {
        Vec3 v;
        f32 q[4];
    } ofs;
    s32 hitFlags;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0xC;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x11, 18.0f);
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                t->pos, target->pos, hitPos, normal1, -1, 0, &hitFlags) == 0) {
            return;
        }
        func_003405D0(probe, normal1, 200.0f);
        func_003404F0(probe, probe, target->pos);
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                target->pos, probe, hitPos, normal2, -1, 0, &hitFlags) == 0) {
            return;
        }
        func_003405D0(probe, normal1, 50.0f);
        gh->pullVel[0] = (hitPos[0] + probe[0] - t->pos[0]) / 5.0f;
        gh->pullVel[2] = (hitPos[2] + probe[2] - t->pos[2]) / 5.0f;
        t->timer1 = 5;
        break;
    case 1:
        t->moveFlags |= 1;
        if (--t->timer1 >= 0) {
            t->pos[0] += gh->pullVel[0];
            t->pos[2] += gh->pullVel[2];
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        t->timer1 = 16 / D_0023BF7C;
        ofs.v = D_006D6320;
        flvecRotY(&ofs.v.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
        gh->pullVel[0] = ofs.v.x / (f32)t->timer1;
        gh->pullVel[2] = ofs.v.z / (f32)t->timer1;
        gh->pullVel[1] = (t->waterY - 135.0f - t->pos[1]) / (f32)t->timer1;
        select_actor_family_motion_descriptor_with_transition_specific_blend_candidate(t, 0x12, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp > 0) {
                set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 1, 3);
            } else {
                set_actor_family_primary_substate_and_reinitialize_phase_timer(t, 3, 2);
            }
        }
        if (--t->timer1 >= 0) {
            func_003404F0(t->pos, t->pos, gh->pullVel);
        }
        break;
    }
}

/* Applies incoming hit damage, hit-quadrant flag, sound, target rebind, and recoil or knockback slot state to the
   gamma hunter. */
s32 GammaHunter_TakeHit(Thing *t) {
    Thing *hit;
    s8 res;
    u8 act0;

    hit = Thing_GetHeldObject(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    t->hitWhere = ((u32)(u16)(Thing_GetPlayerAngle(t, (s8)hit->kind) + 0x4000)) >> 15;
    D_006F74F0[t->hitKind](t, 0x17);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)hit);
    }
    res = apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, hit, 1000);
    if (res == 1) {
        D_0071A030[t->set].dead = 1;
    } else if (res == 2) {
        D_0071A030[t->set].dead = 2;
    }
    if (res != 0) {
        t->hitStrength = 2;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->hp > 0) {
        bind_cached_target(t, t->unkC24);
    }
    act0 = t->act[0];
    if (act0 == 2) {
        t->contactFlags |= 1;
        if (t->act[1] == 2 || t->act[1] == 4 || t->act[1] == 6) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                t->grabAnswer = 6;
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
        if (t->act[1] == 0) {
            t->act[0] = 3;
            t->act[1] = 3;
        } else {
            t->act[0] = 3;
            t->act[1] = t->hitStrength;
        }
    } else if (act0 == 3) {
        if (res != 0 && (t->act[1] == 0 || t->act[1] == 1)) {
            t->act[0] = 3;
            t->act[1] = 2;
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (act0 == 4) {
        if (res == 1 && (t->act[1] == 0 || t->act[1] == 3 || t->act[1] == 6)) {
            t->act[0] = 4;
            t->act[1] += 2;
        } else if (res == 1 && (t->act[1] == 1 || t->act[1] == 4 || t->act[1] == 7)) {
            t->act[0] = 3;
            t->act[1] = 2;
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023A830, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (t->act[1] == 6 || t->act[1] == 7) {
        t->act[0] = 3;
        t->act[1] = 3;
    } else {
        t->act[0] = 3;
        t->act[1] = t->hitStrength;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
