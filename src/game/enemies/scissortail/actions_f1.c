/* FILE 1 ONLY | game > enemies > scissortail > actions_f1.c */
/* Route patrol, turn-away, probe-point approach, and ceiling drop-in actions for the File 1 scissortail (type 36). */

#include "scissortail.h"

/* Walks along the scissortail's route in motion 8, steering toward the next route node or switching to step 3 on a wall
   when routes are absent, until its timer expires or it spots a target.
   File 1 only. */
void Scissortail_WalkRoute(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 2) {
                Enemy_UpdateRouteGoal(t, 0, t->routeGroup);
            } else {
                Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
            }
        }
        break;
    case 1:
        if (--t->timer1 < 0) {
            select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
        } else if (Thing_PickTarget(t, 0xFA)) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        } else {
            if (gNavNodeCount > 0) {
                Enemy_UpdateRouteGoal(t, 1, t->routeGroup);
                t->rot[1] += S16_ClampAbs(func_00346C50(t->pos, t->goalPos) - t->rot[1], 0xB6);
            } else if (t->wallFlags != 0) {
                Scissortail_SetAction(t, 1, 3);
                return;
            }
            func_0062A8A0(t);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    case 0xA:
    case 0xB:
        run_phase_a_motion6_then_clear_phase_after_positive_completion(t);
        break;
    }
}

/* Plays motion 6, then turns away from its target in motion 0x10 or 0x11 until its timer ends or it faces within 0x1000
   of the opposite direction, before entering action 1, step 10 or 11.
   File 1 only. */
void Scissortail_TurnAway(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 6);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            if (t->act[3] != 0) {
                select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x11);
            } else {
                select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x10);
            }
            activate_actor_animation_track_banks((DrawObjFull *)t);
            t->spin[1] = gFrameStep * 0xB6;
        }
        break;
    case 2:
        if (--t->timer1 < 0 || t->targetAngle > 0x7000 || t->targetAngle < -0x7000) {
            if ((random_number(1) & 0xF) < 6) {
                Scissortail_SetAction(t, 1, 0xA);
            } else {
                Scissortail_SetAction(t, 1, 0xB);
            }
        } else {
            /* match: casting to u16 before S16_ClampAbs keeps the 16-bit mask after adding 0x8000. */
            t->rot[1] += S16_ClampAbs((u16)(t->targetAngle + 0x8000), t->spin[1]);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    case 0xA:
        t->act[2] = 0;
        break;
    }
}

/* Walks in motion 8 toward the probe point in D_006DE6C0 selected by its step and probeIndex, then picks its target
   response once within 100 units.
   File 1 only. */
void Scissortail_GoToProbePoint(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;
    u8 idx;
    f32 dx;
    f32 dz;

    if (t->act[1] == 0x12) {
        t->moveFlags |= 5;
        t->enemyFlags |= 0x201;
        t->noHitTimer = 0xFF;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 8);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        idx = ((t->act[1] - 0x11) + (scis->probeIndex << 1)) & 3;
        t->goalPosVec = D_006DE6C0[idx];
        break;
    case 1:
        idx = ((t->act[1] - 0x11) + (scis->probeIndex << 1)) & 3;
        t->rot[1] += S16_ClampAbs(
                heading_to_target_aligned((HeadingView *)t, &D_006DE6C0[idx].x) - t->rot[1], t->turnSpeed);
        dx = D_006DE6C0[idx].x - t->pos[0];
        dz = D_006DE6C0[idx].z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) < 100.0f) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow][0]);
        break;
    }
}

/* Waits hidden until this machine owns the room and selects a target, then drops to the floor in motion 0x2C, plays
   landing motion 0x15, and chooses its next action.
   File 1 only. */
void Scissortail_DropInOnTarget(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;

    t->noFloor = 1;
    t->moveFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (admit_room_owned_actor_record_flag_then_select_related_target_by_score(t) != 0) {
            t->act[2]++;
            Enemy_ForgetTargets(t);
            t->tellOthers = 7;
        }
        break;
    case 1:
        t->act[2]++;
        t->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x2C);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->unkC40 = t->pos[1] - (64.0f + scis->floorY);
        if (t->unkC40 == 0.0f) {
            t->unkC40 = D_00239E14;
        }
        derive_actor_ballistic_duration_from_global_acceleration_height_and_initial_velocity(t, t->unkC40, 0.0f);
        t->unkC2B = 0;
        gEnemySets[t->set].hiddenStep = 0;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        break;
    case 2:
        t->forward[1] -= t->accel[1];
        t->pos[1] += t->forward[1];
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->pos[1] = scis->floorY;
            select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x15);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            } else {
                select_actor_base_state_with_scene_override_random_idle_and_previous_state_restore_phase(t);
            }
        }
        break;
    }
}

#pragma opt_propagation off /* match: loads 21.875f into $f1 before the u32-to-f32 conversion. */
/* Enters at full health in motion 0x14 while advancing forward, snaps to floorY for landing motion 0x15, clears its
   set's respawn byte, and picks a target response.
   File 1 only. */
void Scissortail_LeapInAndLand(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x14);
        {
            Vec3 step = {0.0f, 0.0f, 0.0f};
            f32 k = 21.875f;

            step.z = k * (u32)gFrameStep;
            flvecRotY(&step.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)t->forward = step;
        }
        t->unkC40 = 1.0f;
        t->hp = t->maxHp;
        Enemy_ForgetTargets(t);
        break;
    case 1:
        t->pos[0] += t->forward[0];
        t->pos[2] += t->forward[2];
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        t->pos[1] = scis->floorY;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(t, 0x15);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            select_actor_target_response_then_adjust_approach_turn_and_restore_phase(t);
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
        }
        break;
    }
}
#pragma opt_propagation reset

/* In action 5, step 0, probes forward for a climbable wall (flag 0x100001), aligns the scissortail's pose and
   quaternion to that surface, caches the hit point and normal, and returns 1.
   File 1 only. */
s32 Scissortail_ClingToWall(Thing *t) {
    ScissortailWork *scis = (ScissortailWork *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 dir;
    Vec3 base = D_006DE7A0;
    s32 ok = 0;
    Vec3 zero = {0.0f, 0.0f, 0.0f};
    f32 reach;

    if (t->act[0] != 5 || t->act[1] != 0) {
        return 0;
    }
    reach = 101.0f * t->scale[2];
    Vec3_Scale(&dir.x, &base.x, t->scale[2]);
    flvecRotY(&dir.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    func_003404F0(&end.x, &dir.x, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
            t->pos, &end.x, &hit.x, &normal.x, -1, 0, &kind) != 0) {
        if ((kind & 1) && (kind & 0x100000)) {
            t->rot[1] = func_00346C50(&normal.x, &zero.x);
            t->rot[1] += -0x8000;
            t->pos[0] = hit.x + normal.x * reach;
            t->pos[1] = hit.y + normal.y * reach;
            t->pos[2] = hit.z + normal.z * reach;
            t->unkBA3 = 2;
            build_up_alignment_quaternion_for_one_or_two_modes_candidate(scis->alignment, &normal.x, 2);
            Scissortail_BuildMatrixAndMove(t);
            *(Vec3 *)scis->surfacePoint = hit;
            *(Vec3 *)scis->surfaceNormal = normal;
            ok = 1;
        }
    }
    return ok;
}

/* match: inline bit helper preserves word load and bit mask evaluation order.
   File 1 only. */
static inline u32 Scissortail_BitSet(u32 word, s32 bit) {
    return word & (1 << bit);
}

/* Probes forward type-C triggers in scenario 1, room 0x12 and latches probeActive from gEventFlags.
   File 1 only. */
// src: BEHAVIOUR (scenario 1 room 0x12 gate check)
void Scissortail_CheckRoom12Gate(Thing *t) {
    ScissortailWork *sw = (ScissortailWork *)t;
    s32 *payload;
    u32 i;

    if (gOptionsScenario[0] == 1 && gOptionsRoom[0] == 0x12) {
        Vec3 probe = D_006DE7D0;

        payload = NULL;
        if (t->pos[1] <= 50.0f) {
            flvecRotY(&probe.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
            func_003404F0(&probe.x, &probe.x, t->pos);
            for (i = 0; i < 2; i++) {
                payload = (s32 *)Zone_FindContainingPoint(
                    i, &probe.x);
                if (payload != NULL) {
                    break;
                }
            }
            if (payload == NULL) {
                sw->probeActive = 0;
                return;
            }
            if (i == 0 && t->pos[0] > D_006DE6C0[1].x - 100.0f) {
                sw->probeActive = 0;
                return;
            }
            if (i == 1 && t->pos[0] > D_006DE6C0[3].x - 100.0f) {
                sw->probeActive = 0;
                return;
            }
            sw->probeIndex = i;
            if (sw->probeActive != 0 || Scissortail_BitSet(gEventFlags[*payload >> 5], *payload & 0x1F)) {
                sw->probeActive = 1;
            } else {
                sw->probeActive = 0;
            }
        }
    }
}

/* Pitches rot[0] to match the floor slope ahead while walking on the ground.
   File 1 only. */
// src: BEHAVIOUR (ground slope pitch)
void Scissortail_PitchToSlope(Thing *t) {
    Vec3 base;
    Vec3 pt;
    Vec3 flat;
    Vec3 ahead;
    Vec3 ofs = D_006DE790;
    u8 kind;
    f32 diff;
    f32 horiz;
    f32 hyp;
    f32 angle;

    if (t->unkC37 == 1) {
        return;
    }
    if (t->noFloor == 1) {
        return;
    }
    if (t->posture != 0) {
        t->rot[0] = 0;
        return;
    }
    flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    func_003404F0(&ahead.x, &ofs.x, t->pos);
    ahead.y = Coll_GetFloorHeight(&ahead.x, &kind, 0xFF);
    if (kind == 0xFF) {
        return;
    }
    if (ahead.y > t->pos[1]) {
        diff = ahead.y - t->pos[1];
    } else {
        diff = t->pos[1] - ahead.y;
    }
    if (diff > 2.0f && diff < 99.0f) {
        pt = ahead;
        base.x = t->pos[0];
        base.y = t->floorY;
        base.z = t->pos[2];
    } else {
        t->rot[0] = 0;
        return;
    }
    flat.x = pt.x;
    flat.y = base.y;
    flat.z = pt.z;
    horiz = flvecCalcDistance(&base.x, &flat.x);
    hyp = flvecCalcDistance(&base.x, &pt.x);
    if (hyp == 0.0f) {
        hyp = kTinyX;
    }
    angle = flArcCos(horiz / hyp);
    if (base.y <= pt.y) {
        t->rot[0] = -(s16)(u16)(s16)(s32)(0.5f + 65536.0f * angle / kTwoPi);
    } else {
        t->rot[0] = (s16)(0.5f + 65536.0f * angle / kTwoPi);
    }
}

/* Chooses floor or wall attack/approach step from target range and bearing.
   File 1 only. */
// src: BEHAVIOUR (target distance and bearing choice)
void Scissortail_ChooseTargetAction(Thing *t) {
    ScissortailWork *sw = (ScissortailWork *)t;
    Vec3 ofs = D_006DE720;
    Thing *target = t->target;
    s16 yawErr;
    f32 dy;

    if (target == NULL) {
        return;
    }
    if (((ScissortailTargetView *)target)->targetFlags & 0x02000000) {
        t->act[0] = 1;
        if (t->targetDist <= t->chaseRange) {
            t->act[1] = 5;
        } else {
            t->act[1] = 4;
        }
        return;
    }
    t->chaseRange = 180.0f + flvecCalcDistance(t->pos, ((FlBone **)t->model->blockTable)[25]->world[3]);
    switch (t->posture) {
    case 0:
        if (t->targetDist <= t->chaseRange) {
            t->act[0] = 2;
            t->act[1] = 0;
        } else if (t->targetDist <= 700.0f) {
            if (t->targetAngle > -0x800 && t->targetAngle < 0x800 &&
                flAbs(target->pos[1] - t->pos[1]) < 20.0f) {
                t->act[0] = 2;
                t->act[1] = 1;
            } else {
                t->act[0] = 1;
                t->act[1] = 6;
            }
        } else {
            t->act[0] = 1;
            t->act[1] = 7;
        }
        break;
    case 1:
        func_003404F0(&ofs.x, &ofs.x, t->pos);
        yawErr = heading_to_target_aligned((HeadingView *)t, &ofs.x) - t->rot[1];
        dy = t->pos[1] - sw->floorY;
        if (yawErr >= -0x2000 && yawErr <= 0x2000 &&
            !(t->targetDist < 200.0f) && t->targetDist <= 500.0f && dy > 200.0f && dy < 500.0f) {
            t->act[0] = 2;
            t->act[1] = 2;
            break;
        }
        t->act[0] = 1;
        if (random_number(1) & 1) {
            t->act[1] = 6;
        } else {
            t->act[1] = 4;
        }
        break;
    default:
        t->act[0] = 1;
        t->act[1] = 4;
        break;
    }
}

/* Probes four cardinal segments around the scissortail, writes the nearest wall normal and hit point when requested,
   and returns the signed heading delta toward that hit point.
   File 1 only. */
s16 Scissortail_ProbeNearestWall(Thing *t, Vec3 *outNormal, Vec3 *outHit) {
    Vec3 normal;
    Vec3 bestNormal;
    CardinalPts toPts = D_006DE730;
    CardinalPts fromPts = D_006DE760;
    f32 hitPts[4][3];
    f32 zeroVec[3] = { 0.0f, 0.0f, 0.0f };
    s32 hitFlags;
    f32 bestDist;
    f32 dist;
    s8 bestIdx;
    s16 yawDiff;
    f32 *bestHit;
    s8 i;

    (void)zeroVec;
    bestDist = (f32)10000;
    bestIdx = -1;
    yawDiff = 0;
    for (i = 0; i < 4; i++) {
        func_003404F0(toPts.p[i], toPts.p[i], t->pos);
        func_003404F0(fromPts.p[i], fromPts.p[i], t->pos);
        if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(
                fromPts.p[i], toPts.p[i], hitPts[i], &normal.x, -1, 0, &hitFlags) != 0 &&
            (hitFlags & 1) && (hitFlags & 0x100000)) {
            dist = flvecCalcDistance(t->pos, hitPts[i]);
            if (dist < bestDist) {
                bestIdx = i;
                bestDist = dist;
                bestNormal = normal;
            }
        }
    }
    if (bestIdx >= 0) {
        bestHit = hitPts[bestIdx];
        yawDiff = func_00346C50(t->pos, bestHit) - t->rot[1];
        if (outNormal != NULL) {
            *outNormal = bestNormal;
        }
        if (outHit != NULL) {
            *outHit = *(Vec3 *)bestHit;
        }
    }
    return yawDiff;
}
