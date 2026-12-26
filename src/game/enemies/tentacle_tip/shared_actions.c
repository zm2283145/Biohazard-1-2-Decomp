/* BOTH GAMES | game > enemies > tentacle tip > shared_actions.c */
/* Shared leap, cling-and-bite, and fatal-recoil actions for the Tentacle Tip (type 55). */
// cc: mwcps2-3.0b52-030722 -O4,s -str readonly

#include "tentacle_tip.h"
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
extern f32 D_00239E10;
extern f32 D_00239E14;
#define TT_MIN_FALL D_00239E14
#define TT_FLOOR_LIFT D_00239E10
#else
#define TT_MIN_FALL 0.001f
#define TT_FLOOR_LIFT 14.8f
#endif

/* Plays windup motion 5, launches in motion 6, claims an attachment node on contact, and lands.
   Both games. */
// src: BEHAVIOUR (action 2, step 0 leap attack)
void TentacleTip_LeapAtTarget(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;

    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        TentacleTip_SelectMotion(t, 5, 0.0f);
        t->unkC40 = (f32)t->timer1 / 120.0f;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
        }
        break;
    case 2:
        t->act[2]++;
        t->timer3 = 0;
        TentacleTip_SelectMotion(t, 6, 0.0f);
        t->collMask2 = VER(0x848, 0x48);
        break;
    case 3:
        t->noFloor = 1;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1;
            set_variant_f_action_state_and_initialize_counters_candidate(t, 1, 3);
            t->collMask2 = 0;
        } else {
            if (t->timer3 == 0 && t->motionTracks[0].frame >= 20.0f) {
                t->timer3 = 1;
                t->contactFlags &= ~1;
                attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x40, 1);
            } else if (t->motionTracks[0].frame >= 20.0f &&
                       (s8)Enemy_HasTouchedCharacter(t) != 0) {
                if (TentacleTip_PickAttachNode(t) != 0) {
                    t->contactFlags |= 1;
                    set_variant_f_action_state_and_initialize_counters_candidate(t, 2, 1);
                    t->collMask2 = 0;
                }
            } else if (t->motionTracks[0].frame == 50.0f) {
                tt->fallVel[1] = t->rootMove[1];
                t->accel[1] = (u32)gFrameStep;
            } else if (t->motionTracks[0].frame > 50.0f && t->pos[1] - t->floorY > 5.0f) {
                tt->fallVel[1] -= t->accel[1];
                t->pos[1] += tt->fallVel[1];
            }
        }
        if (t->inWater == 0 && t->pos[1] + t->rootMove[1] < t->floorY) {
            t->contactFlags |= 1;
            t->noFloor = 0;
        }
        break;
    }
}

/* Clings to the target node across 6 sub-steps, dealing periodic bite hits until released.
   Both games. */
// src: BEHAVIOUR (action 2, step 1 cling and bite)
void TentacleTip_ClingAndBite(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    Thing *target = t->target;
    f32 h;

    if (target == NULL) {
        return;
    }
    if (t->act[2] < 2) {
        t->moveFlags |= 1;
        t->noHitTimer = 0xFF;
    }
    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        TentacleTip_SelectMotion(t, 7, 0.0f);
        activate_actor_animation_track_banks((DrawObjFull *)t);
        t->timer1 = 10;
        t->timer0 = 60;
        tt->attachPlayer = (t->act[3] >> 4) & 0xF;
        tt->attachNode = t->act[3] & 0xF;
        if (TentacleTip_FollowAttachNode(t) == 0) {
            t->act[2] = 2;
        }
        break;
    case 1:
        if ((u8)test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(
                (DrawObjFull *)target) != 0 ||
            test_actor_and_related_flag176_bit_zero_candidate(t) == 0) {
            t->act[2]++;
        } else if (target->motionKind == 0xA0 || target->motionKind == 0xB0) {
            t->act[2]++;
        } else if (t->timer0 < 0) {
            t->act[2]++;
        } else if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) == 2) {
            if (--t->timer1 < 0) {
                t->act[2]++;
            } else if (t->timer1 % 5 == 0) {
                t->contactFlags &= ~1;
                attach_contact_descriptor_from_three_banks_to_owner_packet((SndOwner *)t, 0x41, 1);
            }
        }
        t->timer0 -=
            calculate_actor_cdd_reduction_from_input_edges_or_owned_actor_gate_candidate((DrawObjFull *)target);
        TentacleTip_FollowAttachNode(t);
        break;
    case 2:
        t->act[2]++;
        t->rot[0] = 0;
        TentacleTip_SelectMotion(t, 8, 0.0f);
        t->contactFlags |= 1;
        tt->fallVel[2] = 0.0f;
        tt->fallVel[0] = 0.0f;
        h = t->pos[1] - t->floorY;
        if (h <= TT_MIN_FALL) {
            h = TT_MIN_FALL;
        }
        initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0(t, h, 0.0f);
        if (t->timer1 > 0) {
            f32 r = 20.0f;

            r /= (u32)gFrameStep;
            t->unkC40 = r / t->timer1;
        } else {
            t->unkC40 = 1.0f;
        }
        tt->attachPlayer = 0;
        tt->attachNode = 0;
        break;
    case 3:
        tt->fallVel[1] -= t->accel[1];
        func_003404F0(t->pos, t->pos, tt->fallVel);
        if (--t->timer1 < 0) {
            t->pos[1] = t->floorY;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, t->unkC40) > 0) {
            if (t->hp > 0) {
                t->act[2]++;
            } else {
                set_variant_f_action_state_and_initialize_counters_candidate(t, 4, 3);
            }
        }
        break;
    case 4:
        t->act[2]++;
        t->rot[1] += -0x8000;
        TentacleTip_SelectMotion(t, 9, 0.0f);
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            set_variant_f_action_state_and_initialize_counters_candidate(t, 1, 3);
        }
        break;
    }
}

/* Launches away from t->partner in motion 0xC, falls to the floor, and finishes dying in motion 0xD.
   Both games. */
// src: BEHAVIOUR (action 3 recoil and death)
void TentacleTip_RecoilAndDie(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    Vec3 dir = {0.0f, 0.0f, 0.0f};
    Thing *src = t->partner;
    f32 len;
    f32 h;

    if (src == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->noFloor = 1;
        t->rot[1] = Enemy_GetBearingToPlayer(t, (s8)src->kind);
        TentacleTip_SelectMotion(t, 0xC, 0.0f);
        PointToPoint(&dir.x, t->pos, src->pos);
        len = flvecCalcLength(&dir.x);
        if (len > 0.0f) {
            Vec3_Scale(&dir.x, &dir.x, 10.0f / len);
        }
        *(Vec3 *)tt->fallVel = dir;
        h = t->pos[1] - t->floorY;
        if (h <= TT_MIN_FALL) {
            h = TT_MIN_FALL;
        }
        initialize_variant_f_vertical_flight_count_from_height_candidate_005B85F0(t, h, 0.0f);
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
        TentacleTip_SelectMotion(t, 0xD, 0.0f);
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

extern DrawObjFull gPlayers[];        /* the players */
extern s8 D_0023BE14;                   /* how many players */

/* Makes the nearest visible player in its room with status 2 its target and returns 1, or 0 when there is
   none.
   Both games. */
u8 TentacleTip_PickNearestPlayer(Thing *t) {
    u8 found = 0;
    s8 i;
    s8 best = -1;
    f32 bestDist = 10000;
    DrawObjFull *p = gPlayers;

    for (i = 0; i < D_0023BE14; i++, p++) {
        if (p->active != 0 && p->visible != 0 && Char_IsOutOfGame(p, 0) == 0 && p->room == t->scenario &&
            (p->status & 2)) {
            f32 d = flvecCalcDistance(t->pos, p->pos);

            if (d < bestDist) {
                bestDist = d;
                best = i;
            }
        }
    }
    if (best >= 0) {
        t->target = &gPlayers[best];
        t->unkC25 = 0;
        t->targetIndex = best;
        t->interest[0][best] = 0x1FFF;
        found = 1;
    }
    return found;
}

/* Restores full health, drops into the room in motion 0xF, lands in motion 0x10, clears its set's respawn byte, and
   enters a random idle step of action 1.
   Both games. */
void TentacleTip_DropAndEnterRoom(Thing *t) {
    TentacleTipActor *tt = (TentacleTipActor *)t;
    f32 h;

    t->noFloor = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 1;
        t->hp = t->maxHp;
#ifdef VERSION_F2
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 8);
        t->knockDown = 0;
#endif
        gEnemySets[t->set].unk45 = 0;
        TentacleTip_SelectMotion(t, 0xF, 0.0f);
        tt->fallVel[2] = 0.0f;
        tt->fallVel[0] = 0.0f;
        h = t->pos[1] - (TT_FLOOR_LIFT + t->floorY);
        if (h <= TT_MIN_FALL) {
            h = TT_MIN_FALL;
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
            TentacleTip_SelectMotion(t, 0x10, 0.0f);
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
