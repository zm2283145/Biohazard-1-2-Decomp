/* FILE 1 ONLY | game > enemies > g mutant > actions_f1.c */
/* G-Mutant (type 29): initialization, route chase, damage handling, death, and cue processing in File 1. */

#include "g_mutant.h"

/* Initializes a G-Mutant instance: picks an active player target, builds its initial matrix and collision capsules,
   clears its work buffers, and starts action 4 if already defeated or action 1 otherwise. */
void GMutant_Init(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;

    t->target = D_0023BF28 = &D_00476DD0[find_first_active_player_index_from_actor_bb6_slot_list_candidate(t)];
    func_00340310(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1;
    g->drawReady = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    g->cueMask = 0;
    g->seenFlag = 0;
    g->attackByte = 0;
    g->burstTicks = 0;
    t->unkC94 = 0;
    t->unkC9B = 0;
    t->unkC9A = 0;
    t->unkC26 = 0;
    g->hitPlayerIdx = 0;
    t->unkC94 |= 0x201;
    t->maxHp = t->hp;
    for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
        t->layers[D_0023BF30].unk10[0xB] = 0;
    }
    g->patRow = 0;
    g->patCol = 6;
    select_actor_state_one_pattern_with_health_weighted_rejection(t);
    g->hitCountA = 0;
    g->hitCountB = 0;
    t->unk1A8 = D_0023ACCC[0];
    t->unk1D8 = D_0023ACD0[0];
    t->unkC70 = **D_006F4CF4[0];
    t->unk1AC = t->unkC70;
    t->unk1BC = t->unk1AC;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 0x36;
    t->unk552 = 0x36;
    g->swayA = 0;
    g->swayB = 0;
    memset(t->unkBE8, 0, 4);
    memset(t->unkC, 0, 8);
    memset(D_00710100, 0, 0x528);
    g->timerReload = D_0071A060[t->set].setDelay;
    g->timerReload *= 60;
    g->timerReload /= D_0023BF7C;
    g->timerCur = g->timerReload;
    g->cueTicks = 1;
    if (D_00386310[t->set] != 0xFF) {
        t->act[0] = 4;
        t->act[1] = 1;
        t->act[2] = 5;
        t->act[3] = 0;
    } else {
        t->act[0] = 1;
        t->act[1] = t->unkBA3 & 3;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}

/* Plays the heavy-hit motion sequence from D_006E0650 or D_006E065E (by hit side) until
   sentinel 0x7FFF, clearing accumulated stun on recovery. */
void GMutant_HeavyHitSequence(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    u16 mot;
    u16 blend;
    s32 next;

    switch (t->act[2]) {
    case 0xFF:
        *(s16 *)t->unk10 =
            sample_difficulty_selector_timer_scale_by_actor_parameter_and_global_factor_candidate(t, t->unkC2A);
        t->unkC36 = 0x11;
    case 0:
        if (t->act[2] == 0 && t->act[1] == 6) {
            func_005758E0(t);
        }
        D_0023BF24 = Thing_GetHeldObject(t);
        g->partner = D_0023BF24;
        func_00659BF0(t);
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
        }
        g->hitSide = t->unkB1F;
        if (t->unkB1F == 1) {
            g->motionSeq = D_006E0650;
        } else {
            g->motionSeq = D_006E065E;
        }
        mot = *g->motionSeq++;
        blend = *g->motionSeq++;
        func_00658760(t, mot, 0, 0.0f, (f32)(u32)blend);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(t->layers[0].unk0 <= 75.0f)) {
            t->act[2]++;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            mot = *g->motionSeq++;
            t->act[2]++;
            blend = *g->motionSeq++;
            func_00658760(t, mot, 0, 0.0f, (f32)(u32)blend);
        }
        break;
    case 3:
        D_0023BF2C = tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--*(s16 *)t->unk10 <= 0 && D_0023BF2C > 0) {
            t->act[2]++;
            t->unkC2E = 0;
            mot = *g->motionSeq++;
            blend = *g->motionSeq++;
            func_00658760(t, mot, 0, 0.0f, (f32)(u32)blend);
        }
        break;
    default:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            next = *g->motionSeq++;
            if (next == 0x7FFF) {
                func_00658520(t);
                return;
            }
            t->act[2]++;
            blend = *g->motionSeq++;
            func_00658760(t, next, 0, 0.0f, (f32)(u32)blend);
        }
        break;
    }
}

/* Records the kill, sets scenario 0x23 flag 28, zeroes hit points, and plays the two-part
   death motion sequence from D_006E0680 or D_006E0688. */
void GMutant_DeathSequence(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    u16 mot;
    u16 blend;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x46;
    case 0:
        func_00659BF0(t);
        Player_CountHit((DrawObjFull *)D_0023BF24);
        set_flag28_only_for_scenario23(1);
        t->act[2] = 1;
        t->unkC39 = 0;
        t->hp = -1;
        D_0071A030[t->set].hp = -1;
        for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
        }
        g->hitSide = t->unkB1F;
        if (t->unkB1F == 1) {
            g->motionSeq = D_006E0680;
        } else {
            g->motionSeq = D_006E0688;
        }
        mot = *g->motionSeq++;
        blend = *g->motionSeq++;
        func_00658760(t, mot, 0, 0.0f, (f32)(u32)blend);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            mot = *g->motionSeq++;
            t->act[2]++;
            blend = *g->motionSeq++;
            func_00658760(t, mot, 0, 0.0f, (f32)(u32)blend);
        }
        break;
    default:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Follows its target along route waypoints, pivoting in place with motion 4 or 5 when the
   waypoint lies outside its forward cone and switching to action 2 when in attack range. */
void GMutant_ChaseAlongRoute(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    u32 curYaw;
    u32 diff;
    u32 over;
    s8 done;

    if (Thing_PickTarget(t, 0xFA) != 0 &&
        gate_related_actor_admission_by_room_owner_authority_candidate(t, D_0023BF28, 0x6388, 0x35, 190.0f) != 0) {
        t->act[0] = 2;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_0023BF20);
        return;
    }
    if (t->unkBF8[0][t->unkC26] < 0xFA) {
        func_00658520(t);
        t->unkC30 = 0;
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x13;
    case 0:
        if (Thing_IsInView(t, (f32 *)t->unkC44, 0x3FFC) == 0) {
            t->act[2] = 2;
            t->unkE = 180 / D_0023BF7C;
            diff = (u16)func_00346C50(t->pos, (f32 *)t->unkC44);
            curYaw = (u16)t->rot[1];
            if (diff < curYaw) {
                diff += 0x10000;
            }
            diff -= curYaw;
            if (diff > 0x8000) {
                over = diff - 0x8000;
                if (over > 0x5550) {
                    g->rotVelY = -(((f32)over / (f32)0x5555 * 65536.0f / 360.0f) * (f32)(u32)D_0023BF7C);
                } else {
                    g->rotVelY = -(D_0023BF7C * 0xB6);
                }
                func_00658760(t, 4, 0, 0.0f, 10.0f);
            } else {
                if (diff > 0x5550) {
                    g->rotVelY = ((f32)diff / (f32)0x5555 * 65536.0f / 360.0f) * (f32)(u32)D_0023BF7C;
                } else {
                    g->rotVelY = D_0023BF7C * 0xB6;
                }
                func_00658760(t, 5, 0, 0.0f, 10.0f);
            }
            return;
        }
        t->act[2] = 1;
        if (t->act[1] == 0) {
            func_00658760(t, 2, 0, 0.0f, 10.0f);
        } else {
            func_00658760(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (t->act[1] == 0) {
            func_006567C0(t, 2);
        } else {
            func_006567C0(t, 3);
        }
        done = tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_0023BF20);
        if (--*(s16 *)t->unkC <= 0 && done > 0) {
            select_actor_state_five_pattern_and_random_route_hold(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, D_0023BF20);
        t->rot[1] += g->rotVelY;
        if (!(t->layers[0].unk0 < g->motionEnd) ||
            Thing_IsInView(t, (f32 *)t->unkC44, 0x71C) != 0 ||
            --t->unkE <= 0) {
            t->act[2] = 1;
            if (t->act[1] == 0) {
                func_00658760(t, 2, 0, 0.0f, 10.0f);
            } else {
                func_00658760(t, 3, 0, 0.0f, 10.0f);
            }
        }
        return;
    }
    if (g->narrowTurn != 0) {
        t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
            t, (SeePos *)t->unkC44, t->unkBDC, 0xE38, 0);
    } else {
        t->rot[1] = t->rot[1] + periodically_recompute_target_heading_and_return_limited_turn_step_candidate(
            t, (SeePos *)t->unkC44, t->unkBDA, 0x6AA4, g->turnSide);
    }
}

/* Applies an incoming hit: determines the hit side, doubles weak-point damage, updates enemy set health, and selects
   death (action 4), flinch/stagger (action 3), or upper-body sway. */
void GMutant_TakeHit(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    s8 res;
    u32 ang;

    g->hitPendingClear = 0;
    D_0023BF24 = Thing_GetHeldObject(t);
    g->partner = D_0023BF24;
    if (g->hitFromGeom == 0) {
        ang = return_cached_target_bearing_relative_to_source_yaw_minus4000_candidate(t, D_0023BF24);
    } else {
        ang = return_geometric_target_bearing_relative(t, D_0023BF24);
    }
    if (ang > 0x8000) {
        t->unkB1F = 2;
    } else {
        t->unkB1F = 1;
    }
    if (t->hitMotion == 2) {
        t->damage *= 2;
    }
    res = apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, D_0023BF24, 1000);
    D_006F74F0[t->parts2[1]](t, 0x1D);
    D_0071A030[t->set].hp = t->hp;
    effect_family_noop(t, 0, 6, 6, 0);
    clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)D_0023BF24);
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) != 0) {
        if (g->hitStopByte == 0x7F) {
            func_005758E0(t);
        }
    }
    if (res == 1) {
        t->unk32 = 0xFF;
        D_0023BF2C = test_reaction_substate_and_phase_for_alternate_death_route(t);
        t->act[0] = 4;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (D_0023BF2C != 0) {
            t->act[1] = 1;
        } else {
            t->act[1] = 0;
        }
        return;
    }
    if (g->hitStopByte == 0x7F) {
        t->contactFlags |= 1;
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        return;
    }
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) != 0) {
        if (g->hitFromGeom == 0 && t->hitMotion == 2) {
            t->unkC2E = 1000;
            res = 2;
            g->cueValue = 3;
            g->burstTicks = 2 / D_0023BF7C;
            t->target = D_0023BF24;
            t->unkC26 = ((Thing *)D_0023BF24)->kind;
            t->unkC30 = mark_actor_contact_flag(t);
            t->unkBF8[0][t->unkC26] = 0x1FFF;
        }
        if (t->hitMotion == 1 && (random_number(1) & 0xF) < 4) {
            t->act[0] = 3;
            t->act[1] = 5;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            g->cueMask |= 1;
            return;
        }
    }
    switch (t->act[0]) {
    case 2:
        break;
    case 3:
        if (test_reaction_substate_and_phase_for_alternate_death_route(t) != 0) {
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        if (t->act[1] != 0) {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023ACF8, (Knock *)t->unkCD8);
            return;
        }
        break;
    }
    switch (t->hitStrength) {
    case 1:
        t->contactFlags |= 1;
        t->act[0] = 3;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (res == 2) {
            t->act[1] = 3;
            t->unkC2E = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        t->contactFlags |= 1;
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        break;
    case 0:
    default:
        if (res == 2) {
            t->act[0] = 3;
            t->act[1] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            t->unkC2E = 0;
        }
        break;
    }
}

/* Services pending cue bits in cueMask: bit 0 spawns room-local pose work, bit 1 starts the next reaction motion from
   D_0023ACD8 or D_0023ACE0, and bit 2 triggers the appendage scale slot and player effect. */
void GMutant_RunPendingCues(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    u8 tmp[8];
    u8 idx;

    if (g->cueMask & 1) {
        construct_room_local_pose_work_from_preset_without_initial_descriptor_attachment(
            (DrawObjFull *)t, t->mtx, ((GMutantModelView *)t->model)->presetBase + 12, t->rot, 6, 0);
        g->cueValue = 2;
        g->burstTicks = 2 / D_0023BF7C;
        if ((g->cueMask ^= 1) == 0) {
            return;
        }
    }
    if (g->cueMask & 2) {
        g->motionCycle++;
        g->motionCycle &= 7;
        if (t->unkB1F == 1) {
            func_00658760(t, D_0023ACD8[g->motionCycle], 1, 0.0f, 0.0f);
        } else {
            func_00658760(t, D_0023ACE0[g->motionCycle], 1, 0.0f, 0.0f);
        }
        if ((g->cueMask ^= 2) == 0) {
            return;
        }
    }
    if (g->cueMask & 4) {
        idx = D_0023AD08[g->scaleGroup];
        D_00710100[idx].stopFlag = 1;
        D_00710100[idx].stepIdx = 0;
        func_00346CD0((s16 *)tmp, D_00476DD0[g->hitPlayerIdx].pos, t->pos, 1);
        g->hitCountA = 0x1C;
        g->hitCountB = 0x1C;
        g->cueTicks = 0x5A;
        if ((g->cueMask ^= 4) == 0) {
            return;
        }
    }
}
