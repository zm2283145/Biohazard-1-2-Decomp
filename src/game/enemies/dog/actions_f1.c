/* FILE 1 ONLY | game > enemies > dog > actions_f1.c */
/* Pinned bite, ballistic recoil, downed twitching, target action choice, and hit reaction for Cerberus (type 2). */

#include "dog_f1.h"

/* Action 2, step 2. Pins its target at a character-scaled offset in motion 0x18, takes 500 damage if shaken off with
   grabAnswer 5, or releases after 4 bite cycles into motion 0x19 before exiting by slope pitch. */
void Dog_BiteHeldTarget(Thing *t) {
    Thing *target = t->target;
    Vec3 ofs;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->moveFlags |= 1;
        if (target->motionKind != 0xB0) {
            choose_actor_6055e0_next_action_with_policy_cached_target_and_turn_interposition_candidate(t);
        } else {
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x18, 0.0f);
            activate_actor_animation_track_banks((DrawObjFull *)t);
            t->timer1 = 4;
            ofs = D_006DA988;
            if (target->set == 1) {
                ofs.z = -166.0f;
            } else if (target->set == 6) {
                ofs.z = -178.0f;
            }
            func_003405D0(&ofs.x, &ofs.x, target->scale[2]);
            flvecRotY(&ofs.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
            t->pos[0] = target->pos[0] + ofs.x;
            t->pos[2] = target->pos[2] + ofs.z;
        }
        break;
    case 1:
        t->moveFlags |= 1;
        if (t->grabAnswer == 5) {
            t->act[2] = 3;
            t->hp -= 500;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x1B, 0.0f);
        } else if (t->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 3;
            t->unkC82 = 1;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x19, 0.0f);
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2 && --t->timer1 <= 0) {
            t->act[2]++;
            target->grabAnswer = 0x63;
        }
        break;
    case 2:
        t->act[2]++;
        t->unkC82 = 1;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x19, 0.0f);
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (t->rot[0] != 0) {
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 3, 5);
            } else {
                select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
            }
        }
        break;
    }
}

/* Action 3, step 4. Launches backward away from its attacker in motion 0x22 along a ballistic arc, lands in motion
   0x23, and transitions to step 5 on slopes or its health-dependent downed state on level ground. */
void Dog_StepBallisticRecoil(Thing *t) {
    DogRecoilView *dog = (DogRecoilView *)t;
    Thing *hit = t->partner;
    f32 dir[3];
    f32 len;
    f32 dy;

    if (hit == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->noFloor = 1;
        t->rot[1] = Thing_GetPlayerBackAngle(t, (s8)hit->kind);
        t->pos[1] = ((DogModelBones *)t->model)->jointMtx->m[3][1];
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x22, 0.0f);
        func_00340410(dir, t->pos, hit->pos);
        dir[1] = 0.0f;
        len = flvecCalcLength(dir);
        if (len != 0.0f) {
            func_003405D0(dir, dir, 10.0f / len);
        } else {
            dir[0] = dir[2] = 0.0f;
        }
        *(Vec3 *)dog->recoilVel = *(Vec3 *)dir;
        dy = t->pos[1] - t->floorY;
        if (dy == 0.0f) {
            dy = D_00239E14;
        }
        set_ballistic_timer_scaled(t, dy, 0.0f);
        if (t->timer1 <= 0) {
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x23, 0.0f);
        }
        break;
    case 1:
        t->noFloor = 1;
        dog->recoilVel[1] -= t->accel[1];
        func_003404F0(t->pos, t->pos, dog->recoilVel);
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 18.0f / (f32)t->timer1) > 0) {
            t->act[2]++;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x23, 0.0f);
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->pos[1] = t->floorY;
            if (t->rot[0] != 0) {
                save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 3, 5);
            } else {
                select_health_and_runtime_slot_flag_terminal_transition_candidate(t);
            }
        }
        break;
    }
}

/* Action 4, step 1. Lies downed in motion 0x2B with periodic motion-0x27 twitches until timer1 expires (living) or the
   enemy-set respawn timer clears (dead), then enters action 4, step 2. */
void Dog_LieDownAndTwitch(Thing *t) {
    t->enemyFlags |= 0x201;
    t->moveFlags |= 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (t->motion == 0x1F) {
            t->rot[1] -= 0x4000;
        } else if (t->motion == 0x23) {
            t->rot[1] += 0x16C1;
        } else if (t->motion == 0x25) {
            t->rot[1] -= 0x24F9;
        } else if (t->motion == 0x19 || t->motion == 0x1B) {
            t->rot[0] = -t->rot[0];
            t->rot[1] += -0x8000;
        }
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x2B, 102.0f);
        func_006050D0(t);
        if (t->timer1 < 0) {
            refresh_actor_control_and_snapshot_current_substate_candidate(t);
            t->act[2] = 2;
            t->hp = 0;
        }
        t->timer3 = ((random_number(1) % 30) + 30) / D_0023BF7C;
        break;
    case 1:
        if (--t->timer1 < 0) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 4, 2);
        } else if (--t->timer3 < 0) {
            t->act[2] = 3;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x27, 0.0f);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 2:
        if (--t->timer3 < 0) {
            t->act[2] = 4;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x27, 0.0f);
        }
        if (D_00386310[t->set] == 0xFF) {
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(t, 4, 2);
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)t, 0.0f);
        break;
    case 3:
    case 4:
        t->timer1--;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] -= 2;
            t->timer3 = ((random_number(1) % 120) + 60) / D_0023BF7C;
            switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x2B, 102.0f);
        }
        break;
    case 5:
        t->act[2] = 2;
        switch_actor_motion_with_state_dependent_blend_or_tick_existing_candidate(t, 0x2B, 102.0f);
        t->timer3 = ((random_number(1) % 120) + 60) / D_0023BF7C;
        break;
    }
}

/* Chooses the dog's next chase, circle, or leap-attack step from target status, distance, relative facing, and RNG. */
void Dog_ChooseTargetAction(Thing *t) {
    s16 diff;
    s32 r;
    Thing *target = t->target;

    if (target == NULL) {
        return;
    }
    if (((DogTargetFlags *)target)->targetFlags & 0x02000000) {
        t->act[0] = 1;
        if (random_number(1) & 1) {
            t->act[1] = 10;
        } else {
            t->act[1] = 11;
        }
        return;
    }
    diff = Thing_GetPlayerDirection(t, (s8)target->kind) - target->rot[1];
    if (!(t->targetDist < 300.0f) &&
        test_and_apply_related_actor_interaction_admission_candidate(
            t, (DrawObjFull *)target, 0x1554, 0x11, 500.0f) != 0) {
        t->act[0] = 2;
        t->act[1] = 0;
    } else if (test_and_apply_related_actor_interaction_admission_candidate(
                   t, (DrawObjFull *)target, 0x2AA8, 0x11, 200.0f) != 0) {
        t->act[0] = 2;
        if (test_actor_and_related_flag176_bit_zero_candidate(t) == 0) {
            t->act[1] = 0;
        } else if (t->rot[0] == 0 && diff < 0x4000 && diff > -0x4000) {
            t->act[1] = 1;
        } else {
            t->act[1] = 0;
        }
    } else {
        t->act[0] = 1;
        if (target->motionKind == 3) {
            t->act[1] = 5;
        } else if (!(t->targetDist <= 800.0f)) {
            if ((random_number(1) & 0xF) < 6) {
                t->act[1] = 4;
            } else {
                t->act[1] = 5;
            }
        } else if (!(t->targetDist <= 500.0f)) {
            t->act[1] = 4;
        } else {
            r = random_number(1) & 7;
            if (r < 2) {
                t->act[1] = 12;
                t->timer3 = 1;
                if (test_actor_and_related_flag176_bit_zero_candidate(t) == 0) {
                    t->act[1] = 0;
                } else if (t->targetDist < 300.0f && diff < 0x4000 && diff > -0x4000) {
                    t->act[3] = 1;
                } else {
                    t->act[3] = 0;
                }
            } else if (r < 5) {
                t->act[1] = 10;
            } else {
                t->act[1] = 11;
            }
        }
    }
}

/* Applies incoming hit damage, sound, and enemy-set death state to the dog and selects its recoil, knockdown, or
   knockback slot response. */
s32 Dog_TakeHit(Thing *t) {
    Thing *hit;
    s8 res;
    u8 act0;

    hit = Thing_GetHeldObject(t);
    t->partner = hit;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        hit->grabAnswer = 6;
    }
    D_006F74F0[t->hitKind](t, 2);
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
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    act0 = t->act[0];
    if (act0 == 2) {
        t->contactFlags |= 1;
        if (t->act[1] == 2) {
            if (t->act[2] < 2) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                return 0;
            }
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023AB10, (Knock *)t->unkCD8);
            return 2;
        }
        if (t->act[1] == 0) {
            t->act[0] = 3;
            t->act[1] = 4;
        } else {
            t->act[0] = 3;
            t->act[1] = 1;
        }
    } else if (act0 == 3) {
        if (res != 0) {
            t->act[0] = 3;
            t->act[1] = 1;
        } else {
            initialize_two_twenty_byte_slots_from_one_of_four_byte_pairs_candidate(D_0023AB10, (Knock *)t->unkCD8);
            return 2;
        }
    } else if (act0 == 4) {
        if (res == 1 && (t->act[1] == 2 || t->act[1] == 3)) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else if (t->act[1] == 1 && res == 1) {
            t->act[0] = 4;
            t->act[1] = 0;
        } else {
            t->act[0] = 4;
            t->act[1] = 4;
        }
    } else if (act0 == 1 && t->act[1] == 5) {
        t->act[0] = 3;
        t->act[1] = 3;
    } else {
        t->act[0] = 3;
        if (t->hitStrength == 0) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
