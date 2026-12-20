// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > tentacle tip > actions_f1.c */
/* Item-seeking crawl and pool surface height checks for the File 1 severed tentacle tip (type 55). */

#include "tentacle_tip.h"

/* Crawls in motion 2 toward the nearest room item, updating its target item if a closer one appears, and enters step 8
   once within 20 units (or falls back to target selection if no item remains).
   File 1 only. */
void TentacleTip_SeekItem(Thing *t) {
    u8 pick;
    f32 dx;
    f32 dz;
    f32 dist;
    s16 ang;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 2, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->pickup = t->act[3];
        t->goalPosVec = *(Vec3 *)D_003967D8[t->pickup];
        break;
    case 1:
        pick = ItemObj_FindNearestPickup(t->pos, t->goalPos);
        if (pick == 0) {
            t->act[2]++;
            break;
        }
        if (t->pickup != pick) {
            t->pickup = pick;
            t->goalPosVec = *(Vec3 *)D_003967D8[pick];
        }
        dx = t->goalPos[0] - t->pos[0];
        dz = t->goalPos[2] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        ang = func_00346C50(t->pos, t->goalPos) - t->rot[1];
        if (dist < 20.0f) {
            set_variant_f_action_state_and_initialize_counters_candidate(t, 1, 8);
            t->act[3] = t->pickup;
        } else {
            t->rot[1] += S16_ClampAbs(ang, t->turnSpeed);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow][1]);
        break;
    case 2:
        if (--t->timer1 < 0) {
            choose_variant_f_target_action_or_turn_from_relationship_candidate(t);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, gEnemySpeeds[t->speedRow][1]);
        break;
    }
}

/* In scenario 0x1C, rooms 0x1D and 0x21, keeps the tentacle tip riding 3 units below a kind 0x81 water surface without
   a shadow, or restores its floor height and shadow when over dry ground.
   File 1 only. */
void TentacleTip_CheckPoolFloor(Thing *t) {
    Vec3 probe;
    u8 kind;

    if (gOptionsScenario[0] != 0x1C) {
        return;
    }
    if (gOptionsScenario[1] != 0x1D && gOptionsScenario[1] != 0x21) {
        return;
    }
    probe = *(Vec3 *)t->pos;
    probe.y += 200.0f;
    probe.y = Coll_GetFloorHeight(&probe.x, &kind, 0x81) - 3.0f;
    if (kind == 0x81 && probe.y > t->floorY) {
        t->inWater = 1;
        t->noFloor = 1;
        t->floorY = probe.y;
        t->castsShadow = 0;
        if (t->pos[1] < probe.y) {
            t->pos[1] = probe.y;
        }
        if (t->act[0] == 2 || t->act[0] == 5 || (t->act[0] == 4 && t->act[1] == 2)) {
            return;
        }
        t->pos[1] = probe.y;
    } else {
        t->inWater = 0;
        probe.y = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (kind != 0xFF && probe.y - t->pos[1] < 100.0f) {
            t->floorY = probe.y;
        }
        t->castsShadow = 1;
    }
}

/* Launches the killed tentacle tip along +x in motion 0xC until it hits the floor, plays splash effects and sound 0xC
   in motion 0xD, and enters action 4, step 3 to fade out.
   File 1 only. */
void TentacleTip_FallDead(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    f32 h;

    if (t->partner == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->noFloor = 1;
        if (t->room == 0x1A) {
            t->rot[1] = -0x4000;
        }
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0xC, 0.0f);
        tt->fallVel[0] = 5.0f;
        tt->fallVel[2] = 0.0f;
        h = t->pos[1] - t->floorY;
        if (h <= 0.001f) {
            h = 0.001f;
        }
        initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0(t, h, 4.0f);
        if (t->timer1 > 0) {
            t->unkC40 = t->motionTracks[0].endFrame / (f32)t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        Enemy_ForgetTargets(t);
        t->hp = 0;
        break;
    case 1:
        t->noFloor = 1;
        tt->fallVel[1] -= t->accel[1];
        func_003404F0(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->pos[1] = t->floorY;
        } else if (t->pos[1] < t->floorY) {
            t->act[2]++;
            t->pos[1] = t->floorY;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, t->unkC40);
        break;
    case 2:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0xD, 0.0f);
        spawn_linked_effects_72_73_74((DrawObjFull *)t);
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 0xC, 0);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(t, 4, 3);
        }
        break;
    }
}

/* Plays climb-out motion 0xE, drops in motion 0xF to the floor, lands in motion 0x10, clears its set's respawn byte,
   and enters a random idle step of action 1.
   File 1 only. */
void TentacleTip_ClimbOutAndDrop(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    f32 h;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0xE, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0xF, 0.0f);
        tt->fallVel[2] = 0.0f;
        tt->fallVel[0] = 0.0f;
        h = t->pos[1] - (14.8f + t->floorY);
        if (h <= 0.001f) {
            h = 0.001f;
        }
        initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0(t, h, 1.0f);
        if (t->timer1 > 0) {
            f32 r = 16.0f;

            r /= (u32)gFrameStep;
            t->unkC40 = r / t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        break;
    case 3:
        tt->fallVel[1] -= t->accel[1];
        func_003404F0(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0x10, 0.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)t, t->unkC40);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            choose_variant_f_random_primary_one_state_zero_to_two_candidate(t);
        }
        break;
    }
}

/* Plays ceiling-entry motion 6 until frame 50, drops to the floor if still above it, finishes motion 6, and enters
   action 1, step 0.
   File 1 only. */
void TentacleTip_DropFromCeiling(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;

    t->moveFlags |= 1;
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 6, 0.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (t->motionTracks[0].frame == 50.0f) {
            if (t->pos[1] - t->floorY > 1.0f) {
                t->act[2] = 2;
                tt->fallVel[0] = t->vel[0];
                tt->fallVel[2] = t->vel[2];
                initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0(
                    t, (t->pos[1] - t->floorY <= 0.001f) ? 0.001f : (t->pos[1] - t->floorY), t->rootMove[1]);
            } else {
                t->act[2] = 3;
            }
        }
        break;
    case 2:
        tt->fallVel[1] -= t->accel[1];
        func_003404F0(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->pos[1] = t->floorY;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate(t, 1, 0);
        }
        break;
    }
}

/* Restores full health, drops into the room in motion 0xF, lands in motion 0x10, clears its set's respawn byte, and
   enters a random idle step of action 1.
   File 1 only. */
void TentacleTip_DropAndEnterRoom(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    f32 h;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->hp = t->maxHp;
        gEnemySets[t->set].unk45 = 0;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0xF, 0.0f);
        tt->fallVel[2] = 0.0f;
        tt->fallVel[0] = 0.0f;
        h = t->pos[1] - (14.8f + t->floorY);
        if (h <= 0.001f) {
            h = 0.001f;
        }
        initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0(t, h, 1.0f);
        if (t->timer1 > 0) {
            f32 r = 16.0f;

            r /= (u32)gFrameStep;
            t->unkC40 = r / t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        break;
    case 1:
        tt->fallVel[1] -= t->accel[1];
        func_003404F0(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->pos[1] = t->floorY;
            select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 0x10, 0.0f);
        } else {
            tick_actor_animation_tracks_candidate((DrawObjFull *)t, t->unkC40);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            choose_variant_f_random_primary_one_state_zero_to_two_candidate(t);
        }
        break;
    }
}

/* Turns toward its resource goal in motion 5, leaps in motion 6, and re-enters action 1, step 7.
   File 1 only. */
// src: BEHAVIOUR (action 5 resource leap entry)
void TentacleTip_LeapToItem(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->visible = 1;
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 5, 0.0f);
        t->unkC40 = 1.0f / (f32)(t->set % 3 + 1);
        t->pickup = t->act[3];
        t->goalPosVec = *(Vec3 *)D_003967D8[t->pickup];
        t->spin[1] = func_00346C50(t->pos, t->goalPos);
        if (t->room == 0x1A && t->spin[1] < 0) {
            t->spin[1] = 0;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, t->unkC40) > 0) {
            t->act[2]++;
            t->rot[1] = t->spin[1];
        } else {
            t->rot[1] += S16_ClampAbs(t->spin[1] - t->rot[1], t->turnSpeed);
        }
        break;
    case 2:
        t->act[2]++;
        select_variant_f_motion_or_tick_when_already_selected_candidate_005B8390(t, 6, 0.0f);
        break;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (t->motionTracks[0].frame == 50.0f) {
            if (t->pos[1] - t->floorY > 1.0f) {
                t->act[2] = 4;
                tt->fallVel[0] = t->vel[0];
                tt->fallVel[2] = t->vel[2];
                initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0(
                    t, (t->pos[1] - t->floorY <= 0.001f) ? 0.001f : (t->pos[1] - t->floorY), t->rootMove[1]);
            } else {
                t->act[2] = 5;
            }
        }
        break;
    case 4:
        tt->fallVel[1] -= t->accel[1];
        func_003404F0(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->act[2]++;
            t->pos[1] = t->floorY;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
            set_variant_f_action_state_and_initialize_counters_candidate(t, 1, 7);
            t->act[3] = t->pickup;
        }
        break;
    }
}

/* Picks the nearest unoccupied gTentacleAttachNodes attachment node on t->target and claims it.
   File 1 only. */
// src: BEHAVIOUR (attachment node selection)
s8 TentacleTip_PickAttachNode(Thing *t) {
    s8 found = 0;
    s8 i;
    s8 best = -1;
    u8 taken = 0;
    Thing *target = t->target;
    TentacleTipActor *tt = (TentacleTipActor *)t;
    Thing *other;
    f32 bestDist = (f32)10000;
    s16 relYaw;
    s8 first;
    s8 last;
    Vec3 worldPos;
    f32 dist;

    if (target == NULL) {
        return 0;
    }
    if (test_actor_and_related_flag176_bit_zero_candidate(t) == 0) {
        return 0;
    }
    for (other = gEnemyList; other != NULL; other = other->next) {
        /* @bug: checks t->act[1] == 1 instead of other->act[1] == 1 when scanning other tentacle tips. */
        if (other != t && other->active != 0 && other->visible != 0 && other->kind == 0x37 &&
            other->act[0] == 2 && t->act[1] == 1 && ((TentacleTipActor *)other)->attachPlayer - 1 == target->kind) {
            taken |= (u8)(1 << ((TentacleTipActor *)other)->attachNode);
        }
    }
    relYaw = target->rot[1] - t->rot[1];
    if (relYaw >= -0x4000 && relYaw <= 0x4000) {
        first = 3;
        if (target->inWater != 0) {
            last = 5;
        } else {
            last = 9;
        }
    } else {
        first = 0;
        last = 2;
    }
    for (i = first; i <= last; i++) {
        if (!(taken & (1 << i))) {
            TentacleAttachNode *node = &gTentacleAttachNodes[i];

            worldPos = node->offset;
            flvecRotY(&worldPos.x, kTwoPi * (s32)(u16)target->rot[1] / 65536.0f);
            func_003404F0(&worldPos.x, &worldPos.x, ((TentacleModelView *)target->model)->bones[node->bone]->world[3]);
            dist = flvecCalcDistance(t->pos, &worldPos.x);
            if (bestDist > dist) {
                best = i;
                bestDist = dist;
            }
        }
    }
    if (best >= 0) {
        found = 1;
        tt->attachPlayer = target->kind + 1;
        tt->attachNode = best;
    }
    return found;
}

/* Positions and orients the tentacle tip at its claimed gTentacleAttachNodes bone or limb bone pair.
   File 1 only. */
// src: BEHAVIOUR (cling bone tracking)
s8 TentacleTip_FollowAttachNode(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    TentacleAttachNode *node;
    Thing *target = t->target;
    TentaclePairBones pairBones = gTentaclePairBones;
    Vec3 rotOfs;
    Vec3 axis;
    Vec3 mid;
    if (target == NULL) {
        return 0;
    }
    if (tt->attachPlayer <= 0) {
        return 0;
    }
    node = &gTentacleAttachNodes[tt->attachNode];
    if (tt->attachNode < 6) {
        Vec3_Scale(&rotOfs.x, &node->offset.x, target->scale[2]);
        flvecRotY(&rotOfs.x, kTwoPi * (s32)(u16)target->rot[1] / 65536.0f);
        func_003404F0(t->pos, &rotOfs.x, ((FlBone **)target->model->blockTable)[node->bone]->world[3]);
    } else {
        flvecApplyMat33(&rotOfs.x, &node->offset.x, ((TentacleModelView *)target->model)->bones[node->bone]->world);
        func_003404F0(&mid.x,
                      ((FlBone **)target->model->blockTable)[pairBones.b[tt->attachNode - 6]]->world[3],
                      ((FlBone **)target->model->blockTable)[node->bone]->world[3]);
        Vec3_Scale(&mid.x, &mid.x, 0.5f);
        func_003404F0(t->pos, &rotOfs.x, &mid.x);
        PointToPoint(&axis.x,
                      ((FlBone **)target->model->blockTable)[node->bone]->world[3],
                      ((FlBone **)target->model->blockTable)[pairBones.b[tt->attachNode - 6]]->world[3]);
        flvecRotY(&axis.x, kTwoPi * (s32)(u16)(-target->rot[1]) / 65536.0f);
        if (axis.y != 0.0f && axis.z != 0.0f) {
            axis.x = 0.0f;
            flvecNormalize(&axis.x);
            t->rot[0] = 0x4000 - (u16)(s16)(s32)(0.5f + 65536.0f * flArcTan2(axis.y, axis.z) / kTwoPi);
        }
    }
    t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)target->kind);
    return 1;
}
