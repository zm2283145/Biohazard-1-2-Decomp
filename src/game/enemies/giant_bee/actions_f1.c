/* FILE 1 ONLY | game > enemies > giant bee > actions_f1.c */
/* Giant bee (type 6): File 1 air wander, airborne death and hit handling. */

#include "vu0.h"
#include "giant_bee.h"

/* Action 1, step 9. Flies and turns at random until it spots a target or finds a wall to cling to. */
void GiantBee_WanderInAir(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    f32 zero[3] = { 0.0f, 0.0f, 0.0f };
    Vec3 off;
    u8 pick;

    t->noFloor = 1;
    t->posture = 3;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->posture = 3;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 2, 48.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        off = D_006FC1F8;
        flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        break;
    case 1:
        t->act[2]++;
        pick = D_23B060[random_number(1) & 7];
        switch (pick) {
        case 0:
            t->spin[1] = 0;
            break;
        case 1:
            t->spin[1] = 0x200;
            break;
        case 2:
            t->spin[1] = -0x200;
            break;
        }
        t->timer1 = 20;
        /* fallthrough */
    case 2:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        t->rot[1] += t->spin[1];
        if (t->floorKind != 0xFF) {
            if (!(200.0f + bee->floorY < t->pos[1])) {
                t->pos[1] += 10.0f;
            } else if (300.0f + bee->floorY <= t->pos[1]) {
                t->pos[1] -= 10.0f;
            }
        }
        if (Thing_PickTarget(t, 250) != 0) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
            return;
        }
        if (trace_actor_6c_pitch_yaw_offset_ray_for_surface_normal_and_point_candidate(
                t, (Vec3 *)bee->normal, (Vec3 *)bee->point, 0, D_00239E60) != 0) {
            t->rot[1] = func_00346C50(bee->normal, zero);
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 6);
        } else if (--t->timer1 <= 0) {
            t->act[2] = 1;
        }
        off = D_006FC1F8;
        flvecRotY(&off.x, D_00239E18 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += off.x;
        t->pos[2] += off.z;
        break;
    }
}

/* Action 3, step 10. Falls from the air to the floor, plays death motions, and enters action 4. */
void GiantBee_DieInAir(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;

    t->moveFlags |= 4;
    t->noHitTimer = 0xFF;
    t->enemyFlags |= 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->noFloor = 1;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x10, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        break;
    case 1:
        t->noFloor = 1;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(t->motionTracks[0].frame < 18.0f)) {
            if (t->floorKind == 0xFF) {
                t->act[2] = 5;
                t->timer1 = 40;
            } else {
                t->act[2]++;
            }
        }
        break;
    case 2:
        t->noFloor = 1;
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (!(D_00239E5C + bee->floorY < t->pos[1])) {
            t->act[2]++;
            t->pos[1] = D_00239E5C + bee->floorY;
            t->posture = 0;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        if (!(bee->floorY < t->pos[1])) {
            t->pos[1] = bee->floorY;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x16, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    case 4:
        t->noFloor = 0;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 1) {
            if (D_0071A030[t->set].staysDead == 1) {
                save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 2);
                break;
            }
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 4, 0);
        }
        break;
    case 5:
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f);
        if (--t->timer1 <= 0) {
            t->act[2] = 3;
            select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x13, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
        }
        break;
    }
}

/* Answers a hit, starts the hurt or death reaction, and marks its enemy set dead when killed. */
s32 GiantBee_TakeHit(Thing *t) {
    GiantBeeWork *bee = (GiantBeeWork *)t;
    Thing *attacker;
    s32 res;
    s32 sub;

    attacker = Thing_GetHeldObject(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        attacker->grabAnswer = 6;
    }
    D_006F74F0[t->hitKind](t, 6);
    if (t->damage > 0) {
        clear_class_zero_actor_d2c_word_candidate((DrawObjFull *)attacker);
    }
    res = (s8)apply_actor_damage_and_classify_authorized_death_or_accumulated_response_candidate(t, attacker, 100);
    if (res == 2) {
        res = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->shadowDef = D_0023B090[0];
    if (t->act[0] == 2) {
        if (t->found != NULL) {
            ((Thing *)t->found)->grabAnswer = 6;
        }
        Net_ReportHit((DrawObjFull *)t);
        t->contactFlags |= 1;
        if (res != 0) {
            select_actor_6c_primary_three_special_alignment_reaction_candidate(t);
        } else {
            select_hit_reaction(t, t->hitStrength);
        }
    } else if (t->act[0] == 3) {
        if (res != 0) {
            select_actor_6c_primary_three_special_alignment_reaction_candidate(t);
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_23B058, (Knock *)bee->slots);
        }
        return 1;
    } else if (t->act[0] == 4) {
        t->act[0] = 3;
        t->act[1] = 0;
    } else {
        if (res != 0) {
            select_actor_6c_primary_three_special_alignment_reaction_candidate(t);
        } else {
            select_hit_reaction(t, t->hitStrength);
        }
    }
    if ((s8)res == 1) {
        if (D_0071A030[t->set].staysDead == 1) {
            sub = 2;
        } else {
            sub = 0;
        }
        refresh_actor_control_and_store_explicit_substate_candidate((DrawObjFull *)t, sub);
        D_0071A030[t->set].dead = 1;
    }
    return 1;
}
