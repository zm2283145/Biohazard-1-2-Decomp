/* FILE 1 ONLY | game > enemies > crow > actions_f1.c */
/* Perching, landing, recoil, and delayed release actions for the File 1 crow (type 5). */

#include "crow.h"

/* match: testing the event flag through an inline helper keeps the word load and bit mask in the original order. */
static inline u32 CrowFlagBit(u32 word, u32 mask) {
    return word & mask;
}

/* Plays motion 5 or 0x1B once at random before picking the next idle step, or waits out its reaction timer when it
   notices a target. */
void Crow_IdlePeckOrLook(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if ((random_number(1) & 1) != 0) {
            func_005B4600(t, 5, 0.0f);
        } else {
            func_005B4600(t, 0x1B, 0.0f);
        }
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        if (t->timer3 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
            break;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2) {
            rotate_variant_e_followup_state_using_category_cycle_candidate(t);
            break;
        }
        if (Thing_PickTarget(t, 0xFA)) {
            t->act[2]++;
            t->timer0 = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            choose_variant_e_state7_or_rotate_followup_candidate(t);
        } else if (--t->timer0 < 0) {
            if (Thing_PickTarget(t, 0xFA)) {
                choose_variant_e_state7_or_rotate_followup_candidate(t);
            } else {
                t->act[2] = 1;
            }
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Levels the crow's roll and pitch while descending at 4.5 units a frame, switches to landing motion 8 near the floor,
   and enters action 1, step 0 once landed. */
void Crow_DescendAndLand(Thing *t) {
    u8 kind;
    f32 floorY;

    if (t->rot[2] > 0) {
        if ((t->rot[2] -= 0x400) <= 0) {
            t->rot[2] = 0;
        }
    } else {
        if ((t->rot[2] += 0x400) >= 0) {
            t->rot[2] = 0;
        }
    }
    t->rot[0] = 0;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        SetVector((Vec3 *)t->accel, 0.0f, -4.5f, 0.0f);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        func_003404F0(t->pos, t->pos, t->accel);
        if (22.5f + Coll_GetFloorHeight(t->pos, &kind, 0xFF) >= t->pos[1]) {
            t->act[2]++;
            func_005B4600(t, 8, 0.0f);
            clear_active_byte_zero_for_both_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        func_003404F0(t->pos, t->pos, t->accel);
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (floorY >= t->pos[1]) {
            t->pos[1] = floorY;
            t->noFloor = 0;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 0);
        }
        break;
    }
}

/* Drops to its recorded floor height during motion 0x1A while accelerating upward, then switches to motion 7 and climbs
   into action 1, step 8 once its upward speed reaches 1. */
void Crow_DropAndTakeOff(Thing *t) {
    CrowWork *crow = (CrowWork *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->accel[1] = D_00239D4C;
        t->accel[0] = 0.0f;
        t->accel[2] = 0.0f;
        func_005B4600(t, 0x1A, 20.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        t->pos[1] += crow->speedY;
        crow->speedY += t->accel[1];
        if (t->pos[1] <= crow->groundY) {
            t->pos[1] = crow->groundY;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++;
            func_005B4600(t, 7, 20.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 2:
        t->pos[1] += crow->speedY;
        crow->speedY += t->accel[1];
        if (t->pos[1] <= crow->groundY) {
            t->pos[1] = crow->groundY;
        }
        if (crow->speedY >= 1.0f) {
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        break;
    }
}

/* Slides along glideYaw during the first half of hurt motion 0x12 and reverses direction for the second half, then
   starts motion 7 from frame 20 and enters action 1, step 8. */
void Crow_RecoilAndFlyOff(Thing *t) {
    CrowWork *crow = (CrowWork *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        crow->speedX = 1.5f * D_0023BF7C;
        func_005B4600(t, 0x12, 0.0f);
        break;
    case 1:
        t->pos[0] += crow->speedX * func_003400C0(crow->glideYaw);
        t->pos[2] += crow->speedX * func_00340100(crow->glideYaw);
        if (t->motionTracks[0].frame >= t->motionTracks[0].endFrame / 2.0f) {
            crow->speedX = -1.5f * D_0023BF7C;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            func_005B4600(t, 7, 20.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
        }
        break;
    }
}

/* Keeps the crow hidden until its enemy set is released and its start delay runs out, then sets its event flag, starts
   motion 7 from frame 20, picks a route node, and enters action 1, step 8. */
void Crow_WaitReleaseTakeOff(Thing *t) {
    u8 flag;

    t->moveFlags = 5;
    t->noFloor = 1;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 0x201;
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        func_005B4600(t, 0, 0.0f);
        break;
    case 1:
        t->unkC82 = 1;
        if (D_0071A030[t->set].released != 0) {
            t->act[2]++;
            t->timer1 = (s16)D_0071A030[t->set].startDelay * 60 / D_0023BF7C;
            t->visible = 1;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 2:
        t->unkC82 = 1;
        if (--t->timer1 <= 0) {
            t->act[2]++;
            t->visible = 1;
            t->timer1 = 10;
            flag = t->params[5];
            if (!CrowFlagBit(D_0048AD90[flag >> 5], 1 << (flag & 0x1F))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            func_005B4600(t, 7, 20.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            t->unkC2B = 0;
            Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
            conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x1E);
        }
        break;
    case 3:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
        }
        break;
    }
}

/* Dives from motion 0x19, lands on groundY in motions 0x14 and 0x16, and resumes step 8. */
// src: BEHAVIOUR (action 1 dive and land)
void Crow_DiveAndLand(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    f32 groundY;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_005B4600(t, 0x19, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(t->motionTracks[0].frame < 16.0f)) {
            t->act[2]++;
            SetVector((Vec3 *)&cw->speedX, 0.0f, -8.0f, 0.0f);
            SetVector((Vec3 *)t->accel, 0.0f, D_00239E48, 0.0f);
            t->timer1 = 30 / D_0023BF7C;
        }
        break;
    case 2:
        func_003404F0(t->pos, t->pos, &cw->speedX);
        func_003404F0(&cw->speedX, &cw->speedX, t->accel);
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(cw->groundY + 17.0f < t->pos[1])) {
            t->act[2]++;
            func_005B4600(t, 0x14, 0.0f);
        } else if (--t->timer1 <= 0) {
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 0xB);
        }
        break;
    case 3:
        func_003404F0(t->pos, t->pos, &cw->speedX);
        func_003404F0(&cw->speedX, &cw->speedX, t->accel);
        groundY = cw->groundY;
        if (groundY > t->pos[1]) {
            t->pos[1] = groundY;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            t->noFloor = 0;
            t->pos[1] = groundY;
            func_005B4600(t, 0x16, 0.0f);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            func_005B4600(t, 7, 20.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
        }
        break;
    }
}

/* Applies incoming hit damage, spawns feathers, and routes the crow to hurt, knockdown, or death. */
// src: BEHAVIOUR (damage intake and reaction routing)
s32 Crow_TakeHit(Thing *t) {
    CrowWork *cw = (CrowWork *)t;
    Thing *src;
    s32 resp;
    u8 killed;

    src = Thing_GetHeldObject(t);
    t->partner = src;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (src != NULL && (src->type == 0 || src->type == 1)) {
            src->grabAnswer = 6;
        }
    }
    *(s32 *)&cw->glideYaw = flip_cached_target_bearing_half_turn_and_return_signed16_candidate(t, src);
    D_006F74F0[t->hitKind](t, 5);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)src);
    }
    resp = (u8)apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, src, 100);
    if (resp == 2) {
        resp = 0;
    }
    killed = resp;
    if (killed == 1) {
        request_spatial_actor_sound_bank12((DrawObjFull *)t, 7, 0);
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->shadowDef = D_0023AC68[0];
    t->rot[2] = 0;
    t->rot[0] = 0;
    spawn_actor_effect_c6_with_random_mode_count_candidate(t, 0);
    if (t->act[0] == 2) {
        if (t->found != NULL) {
            ((Thing *)t->found)->grabAnswer = 6;
        }
        Net_ReportHit((DrawObjFull *)t);
        t->contactFlags |= 1;
        if (resp != 0) {
            func_005B45C0(t);
        } else {
            func_005B4530(t, t->hitStrength);
        }
    } else if (t->act[0] == 3) {
        if (resp != 0) {
            if (t->act[1] == 6 || t->act[1] == 7) {
                initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023A928, (Knock *)t->unkCD8);
            } else {
                func_005B45C0(t);
            }
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023A928, (Knock *)t->unkCD8);
        }
    } else if (t->act[0] == 4) {
        initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023A928, (Knock *)t->unkCD8);
    } else if (resp != 0) {
        func_005B45C0(t);
    } else {
        func_005B4530(t, t->hitStrength);
    }
    if (killed == 1) {
        refresh_actor_control_and_store_explicit_substate_candidate(t, D_0071A030[t->set].staysDead == 1);
        D_0071A030[t->set].dead = 1;
    }
    return 1;
}

/* Latches onto a player in motionKind 0xB0 near bone 0x15, pecks up to three cycles with feather effects (motions 14
   and 9), releases with grabAnswer 0x63 in motion 15, and flies back to action 1, step 8. */
void Crow_PeckGrabbedPlayer(Thing *t) {
    Thing *target = t->target;
    f32 bonePos[4];
    f32 ofs[4];

    if (target == NULL) {
        return;
    }
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 4) {
        set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->timer2 = 60 / D_0023BF7C;
        break;
    case 1:
        if (target->motionKind == 0xB0) {
            t->act[2]++;
            t->timer0 = 3;
            Char_GetBonePos((DrawObjFull *)target, 0x15, bonePos);
            ofs[0] = 32.0f * func_003400C0(t->rot[1]);
            ofs[2] = 32.0f * func_00340100(t->rot[1]);
            ofs[1] = -12.0f;
            func_00340560(t->pos, bonePos, ofs);
            t->rot[0] = 0;
            t->timer1 = 2;
            func_005B4600(t, 14, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            spawn_actor_effect_c6_with_random_mode_count_candidate(t, 1);
        } else if (--t->timer2 <= 0) {
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1 && --t->timer1 <= 0) {
            t->timer0--;
            if (t->timer0 <= 0 || (t->timer0 < 2 && t->grabAnswer == 4)) {
                t->act[2] += 2;
                target->grabAnswer = 0x63;
                func_005B4600(t, 15, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
            } else {
                t->act[2]++;
                func_005B4600(t, 9, 0.0f);
                activate_actor_animation_track_banks((DrawObjFull *)t);
                spawn_actor_effect_c6_with_random_mode_count_candidate(t, 1);
            }
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2] = 2;
            t->timer1 = 2;
            func_005B4600(t, 14, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            func_005B4600(t, 7, 20.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            set_variant_e_action_and_initialize_transition_candidate(t, 1, 8);
        }
        break;
    }
}
