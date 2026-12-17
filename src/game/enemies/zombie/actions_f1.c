// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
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

/* match: inline return keeps probe.z reload order identical to the retail register schedule. */
static inline f32 Z_F32(f32 v) {
    return v;
}

/* Executes one decoded op (0..7) from the zombie's scripted command stream. */
// src: BEHAVIOUR (kind 1 scripted command execution)
s32 Zombie_RunScriptOp(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    ZombieShortVec *tbl;
    ZombieShortVec *pt;
    s32 ok = 1;

    switch (v->op) {
    case 0:
        v->cmdTarget = v->arg0;
        break;
    case 1:
        v->cmdTarget = v->arg0;
        v->cmdSub = v->arg1;
        break;
    case 2:
        tbl = D_006E4E60[v->arg0];
        v->cmdGoal.x = (f32)tbl[t->unkBA7].x;
        v->cmdGoal.y = (f32)tbl[t->unkBA7].y;
        v->cmdGoal.z = (f32)tbl[t->unkBA7].z;
        break;
    case 3:
        v->cmdLatch = 0;
        v->link = v->arg0;
        if (resolve_interaction_pose_through_two_id_banks_candidate(
                (u8)v->arg0, (Character *)t, &v->spotPos.x, &t->standHeading, 0) == 0) {
            func_006651B0(t);
        } else {
            v->cmdGoal = v->spotPos;
        }
        break;
    case 4:
        v->cmdLatch = 0;
        v->link = v->arg0;
        if (resolve_interaction_pose_through_two_id_banks_candidate(
                (u8)(v->arg0 + 16), (Character *)t, &v->spotPos.x, &t->standHeading, 0) == 0) {
            func_006651B0(t);
        } else {
            v->cmdGoal = v->spotPos;
        }
        break;
    case 5:
        v->cmdTarget = v->arg0;
        break;
    case 6:
        pt = D_0023AD48[v->arg0];
        v->cmdGoal.x = (f32)pt->x;
        v->cmdGoal.y = (f32)pt->y;
        v->cmdGoal.z = (f32)pt->z;
        break;
    case 7:
        ok = 0;
        t->unk_4 = v->arg0;
        break;
    }
    return ok;
}

/* Chases the target while enforcing the variant's D_006E5380 home-circle radius. */
// src: BEHAVIOUR (action 1, step 0x13 home-limited chase)
void Zombie_ChaseInHomeCircle(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    s8 anim;
    f32 dx;
    f32 dz;
    f32 r;
    f32 dist;
    s16 halfSight;

    anim = tick_actor_animation_tracks_candidate((DrawObjFull *)t, t->unkC40 * D_006F4DC0[t->speedRow][1]);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, t->goalPos, t->turnSpeed);
    dx = (f32)D_006E5380[t->unkBA7].x - t->pos[0];
    dz = (f32)D_006E5380[t->unkBA7].z - t->pos[2];
    r = (f32)D_006E5380[t->unkBA7].radius;
    dist = func_00341860(dx * dx + dz * dz);
    halfSight = (u32)t->sightAngle >> 1;
    if (t->targetAngle >= -halfSight && t->targetAngle <= halfSight && t->targetDist < 100.0f) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(t->enemyFlags & 0x800)) {
        if (v->arg0 != 5) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 5);
        } else {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    } else if (dist > r) {
        if (v->arg0 != 5) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 5);
        } else {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    } else if (anim == 1 && --t->timer1 <= 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
}

/* Holds motion 0x58 until the door opens or triggers, stepping toward spotPos. */
// src: BEHAVIOUR (door wait and approach)
void Zombie_HoldDoorAndStepToSpot(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    s32 status;
    Vec3 probe;
    Vec3 rot;
    f32 dz;
    f32 dx;
    s16 yaw;

    t->moveFlags = 5;
    t->unkC82 = 1;
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
    status = classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(v->link);
    if (status == 1 || status == 6 || status == 5) {
        t->act[2]++;
        t->contactFlags |= 1;
        func_00678E60(t, 0x59, 0);
        return;
    }
    probe.x = 0.0f;
    probe.y = 0.0f;
    probe.z = 25.0f;
    Thing_RotateVector(t, &probe.x, &rot.x);
    probe.x = t->pos[0] + rot.x;
    probe.y = t->pos[1] + rot.y;
    probe.z = t->pos[2] + rot.z;
    t->doorPending = 0;
    t->doorAction = 0;
    Zone_Trigger(50.0f, &probe.x, (DrawObjFull *)t, 4);
    if (t->doorPending != 0) {
        switch (t->doorAction) {
        case 7:
            t->act[2]++;
            t->contactFlags |= 1;
            func_00678E60(t, 0x59, 0);
            break;
        }
    } else {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
    }
    probe = v->spotPos;
    probe.x += t->accel[0];
    probe.z += t->accel[2];
    dx = probe.x - t->pos[0];
    dz = Z_F32(probe.z) - t->pos[2];
    if (func_00341860(dx * dx + dz * dz) > 5.0f) {
        yaw = func_00346C50(t->pos, &probe.x);
        t->pos[0] += 5.0f * func_003400C0(yaw);
        t->pos[2] += 5.0f * func_00340100(yaw);
    }
}

/* Plays slope-matched wait motions until timer1 expires and crosses the linked door. */
// src: BEHAVIOUR (directional slope wait)
void Zombie_WaitSlopeAndCrossDoor(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    u8 active;
    u8 bank;
    u8 id;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
    if (--t->timer1 <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(v->link + 16, &active, &bank, &id) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 2);
            return;
        }
        if (active == 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        } else {
            advance_actor_route_and_publish_randomized_interaction_transition_candidate(t, bank, (u8)(v->link + 16));
        }
    } else {
        switch (t->act[3]) {
        case 0:
            if (t->unkD45 == 1) {
                t->act[2] = 1;
                func_00678E60(t, 0xC, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == -1) {
                t->act[2] = 2;
                func_00678E60(t, 0xE, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        case 1:
            if (t->unkD45 == 0) {
                t->act[2] = 0;
                func_00678E60(t, 8, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == -1) {
                t->act[2] = 2;
                func_00678E60(t, 0xE, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        case 2:
            if (t->unkD45 == 0) {
                t->act[2] = 0;
                func_00678E60(t, 8, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else if (t->unkD45 == 1) {
                t->act[2] = 1;
                func_00678E60(t, 0xC, 0);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            }
            break;
        }
    }
}

/* Selects category-0 idle, wall-probe, or pursuit step from target distance and probes. */
// src: BEHAVIOUR (category 0 action choice)
void Zombie_ChooseBaseAction(Thing *t) {
    Thing *target = t->target;
    Vec3 hit;
    Vec3 nrm;
    Vec3 ofs;
    Vec3 origin = {0};
    f32 dx;
    f32 dz;

    if (target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[t->targetIsNpc][t->targetIndex] < 4000) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        return;
    }
    if ((((ZombieTargetFlagsView *)target)->targetFlags & 0x20000000) && t->targetDist <= 150.0f) {
        ofs.x = 0.0f;
        ofs.y = 110.0f;
        ofs.z = 120.0f;
        if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(
                (u8 *)t, &ofs.x, (s16)func_00346C50(t->pos, target->pos), &hit.x, &nrm.x) == 2) {
            t->spin[1] = func_00346C50(&nrm.x, &origin.x);
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x1D);
            return;
        }
    }
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0 &&
        select_actor_height_and_related_flag_action_transition_candidate(t) != 0) {
        return;
    }
    ofs.x = 0.0f;
    ofs.y = 110.0f;
    ofs.z = 150.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(
            (u8 *)t, &ofs.x, t->rot[1], &hit.x, &nrm.x) == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x12);
        return;
    }
    dx = target->pos[0] - t->pos[0];
    dz = target->pos[2] - t->pos[2];
    {
        f32 dist = func_00341860(dx * dx + dz * dz);
        t->act[0] = 1;
        if (dist > 150.0f) {
            select_actor_substate(t);
        } else {
            t->act[1] = 6;
        }
    }
    func_006782F0((WaitThing *)t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* match: inline event-flag test loads the D_0048AD90 word before shifting the bit mask. */
static inline s32 Zombie_FlagSet(s16 id) {
    u32 word = D_0048AD90[id >> 5];

    return word & (1 << (id & 0x1F));
}

/* Evaluates the active scripted command's completion condition (countdown, event flag, goal proximity, or door latch)
   and advances the zombie's script cursor through func_006651B0 when satisfied. */
void Zombie_TickScriptWait(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    f32 dx;
    f32 dz;
    s32 flag;

    if (D_0071A030[t->set].unk39 > v->scriptSeq) {
        func_006651B0(t);
        return;
    }
    switch (v->op) {
    case 0:
        if (--v->cmdTarget <= 0) {
            func_006651B0(t);
        }
        break;
    case 1:
        if (v->cmdTarget >= 0 && --v->cmdTarget <= 0) {
            func_006651B0(t);
            break;
        }
        flag = v->arg2;
        if (flag >= 0 && v->flagLatched == 0 && Zombie_FlagSet(flag)) {
            if (!(v->arg3 < v->cmdTarget)) {
                func_006651B0(t);
            } else {
                v->cmdTarget = v->arg3;
                v->flagLatched = 1;
            }
        }
        break;
    case 2:
        dx = v->cmdGoal.x - t->pos[0];
        dz = v->cmdGoal.z - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            func_006651B0(t);
        }
        break;
    case 3:
    case 4:
        if (v->cmdLatch != 0) {
            func_006651B0(t);
        }
        break;
    case 5:
        if (v->cmdTarget >= 0 && --v->cmdTarget <= 0) {
            func_006651B0(t);
            break;
        }
        flag = v->arg1;
        if (flag >= 0 && v->flagLatched == 0 && Zombie_FlagSet(flag)) {
            if (!(v->arg2 < v->cmdTarget)) {
                func_006651B0(t);
            } else {
                v->cmdTarget = v->arg2;
                v->flagLatched = 1;
            }
        }
        break;
    case 6:
        dx = v->cmdGoal.x - t->pos[0];
        dz = v->cmdGoal.z - t->pos[2];
        if (func_00341860(dx * dx + dz * dz) <= 50.0f) {
            func_006651B0(t);
        }
        break;
    case 7:
    case 8:
        break;
    }
}

/* Waits out the enemy set's initial D_006E5650 start delay while matching flat (8), uphill (0xC), or downhill (0xE)
   idle posture, then enters the zombie's initial authority bank. */
void Zombie_WaitInitialIncline(Thing *t) {
    ZombieInitInclineView *z = (ZombieInitInclineView *)t;

    t->moveFlags = 0xD;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        if (t->unkD45 == 1) {
            z->slopeStep = 1;
            func_00679370(t, 0xC, 0);
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            func_00679370(t, 0xE, 0);
        } else {
            z->slopeStep = 0;
            func_00679370(t, 8, 0);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        D_0071A06E[t->set].waitIdx = D_0071A030[t->set].startDelay % 8;
        t->timer1 = D_006E5650[D_0071A06E[t->set].waitIdx];
        if (t->unk_4 == 1) {
            z->scriptReset = 0;
            D_0071A030[t->set].unk39 = 0;
        }
        reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
            break;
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
        break;
    }
}
