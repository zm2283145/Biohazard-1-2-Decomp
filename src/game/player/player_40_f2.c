/* FILE 2 ONLY | game > player > player_40_f2.c */
/* GAME.BIN, File 2: grab and follow steps that keep an enemy beside its target, and state dispatchers, between 0x658000
   and 0x6AF100. */
#include "common.h"
#include "actor_f2.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"

extern EnemySet D_0071A030[];
extern u8 D_00386310[];
extern s32 D_00720940[];
extern ActorF2 *D_24AFAC;
extern f32 D_007267C8[];
extern f32 D_2492E0;
extern Vec3 D_00726A48;
extern void (*D_007201D0[])(ActorF2 *a);
extern Vec3 D_00726A80;
s32 tick_actor_animation_tracks_candidate(ActorF2 *a, f32 speed);
void activate_actor_animation_track_banks(ActorF2 *a);
void func_006590A0(ActorF2 *a, s32 x, s32 y);
f32 read_category_resource_float_at_bba_index(ActorF2 *a);
u8 ItemObj_FindNearestPickup(f32 *pos, f32 *out);
s8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(ActorF2 *a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(ActorF2 *a);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(ActorF2 *a, s16 turn, s16 step);
void func_00678E60(ActorF2 *a, s32 motion, s32 mode);
void move_actor_by_rotated_offset(ActorF2 *a, f32 range, f32 *target, f32 *offset);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
void select_actor_action_one_variant_from_session_mode_zero_candidate(ActorF2 *a);
s32 test_and_apply_related_actor_interaction_admission_candidate(ActorF2 *a, void *p, u32 range, s32 n, f32 far);
/* match: no prototype, the callers pass two to four of its arguments. */
s32 conditionally_encode_actor_action_and_flush_changed_record_candidate();

/* Sends a variant 0 enemy (byte 5) after the nearest item pickup: state 1 step 7 when it is over 200 away, 8 over 50
   and 9 closer. Returns 1 when there is one; enemies whose byte 4 is 1 do not look. */
s32 func_0065A590(ActorF2 *a) {
    f32 dist;

    if (a->unk5 != 0) {
        return 0;
    }
    if (a->unk4 == 1) {
        return 0;
    }
    if (ItemObj_FindNearestPickup(a->pos, a->unkC60) != 0) {
        dist = flvecCalcDistance(a->pos, a->unkC60);
        if (dist > 200.0f) {
            func_006590A0(a, 1, 7);
        } else if (dist > 50.0f) {
            func_006590A0(a, 1, 8);
        } else {
            func_006590A0(a, 1, 9);
        }
        return 1;
    }
    return 0;
}

/* State dispatcher: on the first step it shows the enemy at its type's size and sets its collision mask and its value
   from D_00720940; every frame it runs the handler for its step from D_007201D0. */
void func_00658000(ActorF2 *a) {
    f32 size;

    a->unk32 = 0xFF;
    a->unkBBD = 1;
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unk54F = 1;
        a->unk520 = -1;
        a->unkCE7 = 0xFF;
        size = read_category_resource_float_at_bba_index(a);
        a->unkB4 = a->unkB8 = a->unkBC = size;
        if (is_idle() == 1 && a->unk5 != 2) {
            a->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(a);
        }
        if (a->unk5 == 0) {
            a->unk1A8 = D_00720940[a->unk5];
        }
    }
    D_007201D0[a->act[1]](a);
}

/* Picks the enemy's next state: 2 when the player passes the interaction test within the distance at 0xBD4. Otherwise
   state 1 with step 4 when its target is more than a quarter turn to either side, 3 when the target is closer than
   0xBD4, and 6 one time in three or 4 for the rest. */
void func_00658CF0(ActorF2 *a, void *p) {
    if (test_and_apply_related_actor_interaction_admission_candidate(a, p, 0x8000, 0x11, a->unkBD4) != 0) {
        a->act[0] = 2;
        a->act[1] = 0;
        return;
    }
    if (a->unkBF4 < -0x4000 || a->unkBF4 > 0x4000) {
        a->act[0] = 1;
        a->act[1] = 4;
    } else if (a->unkBEC < a->unkBD4) {
        a->act[0] = 1;
        a->act[1] = 3;
    } else if (random_number(1) % 3 == 0) {
        a->act[0] = 1;
        a->act[1] = 6;
    } else {
        a->act[0] = 1;
        a->act[1] = 4;
    }
}

/* For the enemy whose variant byte at 5 is 2: finds the first enemy of kind 0x12 and type 1 (0xBD2) that waits in set
   state 4 with its set's timer off, sets its set's byte 0x2A to 5 and sends it to state 5 step 4. */
void func_0065AA20(ActorF2 *a) {
    ActorF2 *n;
    u8 slot;

    n = D_24AFAC;
    if (a->unk5 != 2) {
        return;
    }
    for (; n != NULL; n = n->next) {
        if (n->active != 0 && n->kind == 0x12 && n->unkBD2 == 1 && n->unkC48 == 4 && D_00386310[n->unkBB0] == 0xFF) {
            n->unkC48 = 5;
            slot = n->unkBB0;
            D_0071A030[slot].unk2A = 5;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(n, 0x32, slot, 5);
            func_006590A0(n, 5, 4);
            return;
        }
    }
}

/* Second step of following a target that has status flag 0x800: walks to within 10 of the point at 0xC60 while turning
   to the heading at 0x9A, and starts motion 0x32 once it faces it. It picks another action when the target is gone or
   no longer has the flag. */
void func_00678580(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    tick_actor_animation_tracks_candidate(a, 1.0f);
    if (target == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    move_actor_by_rotated_offset(a, 10.0f, a->unkC60, D_007267C8);
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(a, a->unk9A - a->rot[1], 0x400) != 0) {
        a->act[2]++;
        func_00678E60(a, 0x32, 0);
    }
}

/* Third step of following a target that has status flag 0x800: plays motion 0x32 out and starts motion 0x33, keeping
   within 10 of the point at 0xC60. It picks another action when the target is gone or no longer has the flag. */
void func_00678650(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        a->act[2]++;
        a->unk115 &= 1;
        func_00678E60(a, 0x33, 0);
        activate_actor_animation_track_banks(a);
    }
    if (target == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(a);
        return;
    }
    move_actor_by_rotated_offset(a, 10.0f, a->unkC60, D_007267C8);
}

/* Grab step: waits for the target to reach state 0xB0 (byte 0x54B), then starts motion 0x1D, works out the move to its
   place beside the target, spread over five frames, and answers the target with 0x62. When the timer at 0x10 runs out
   first, it picks the next action. */
void func_00679520(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;

    target = a->target;
    a->unkC9E = 1;
    if (target->unk54B == 0xB0) {
        a->act[2]++;
        func_00678E60(a, 0x1D, 0);
        off = D_00726A48;
        flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
        func_003404F0(&off, (Vec3 *)target->pos, &off);
        func_00340560((Vec3 *)((ActorAltF2 *)a)->unkCC, &off, (Vec3 *)a->pos);
        a->unkC = 5;
        target->unkB36 = 0x62;
        a->unkD05 = 0;
        return;
    }
    if (--a->unk10 <= 0) {
        select_actor_action_one_variant_from_session_mode_zero_candidate(a);
        a->unkCB0 &= ~0x2000;
    }
}

/* Grab step: makes the move func_00679520 worked out, a fifth a frame, and starts motion 0x1F when motion 0x1D ends.
   Answer 6 from the target (byte 0xB36) sends it to step 6 with motion 0x20. */
void func_00679640(ActorF2 *a) {
    s16 left;

    left = a->unkC;
    if (left > 0) {
        a->unkC = left - 1;
        a->pos[0] += ((ActorAltF2 *)a)->unkCC[0] / 5.0f;
        a->pos[2] += ((ActorAltF2 *)a)->unkCC[2] / 5.0f;
    }
    a->unkC9E = 1;
    if (a->unkB36 == 6) {
        a->act[2] = 6;
        func_00678E60(a, 0x20, 0);
        return;
    }
    if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
        a->act[2]++;
        a->unkE = 4;
        a->unk10 = 0;
        func_00678E60(a, 0x1F, 0);
        activate_actor_animation_track_banks(a);
    }
}

/* Holding step: keeps the enemy at its place beside the target. Answer 5 from the target (byte 0xB36) enters state 3
   step 5, and 4 and 6 go to step 6 with motion 0x2B or 0x2E. Otherwise motions 0x29 and 0x2A take turns until the count
   at 0xE runs out; then it answers the target with 2 and goes to step 7 with motion 0x2D. */
void func_00679990(ActorF2 *a) {
    ActorF2 *target;
    Vec3 off;
    s16 left;

    target = a->target;
    off = D_00726A80;
    flvecRotY(&off.x, D_2492E0 * (f32)(s32)(u16)a->rot[1] / 65536.0f);
    a->pos[0] = target->pos[0] + off.x;
    a->pos[2] = target->pos[2] + off.z;
    if (a->unkB36 == 5) {
        a->act[0] = 3;
        a->act[1] = 5;
        a->act[2] = 0;
        a->act[3] = 0;
        a->unk10 = 0x64;
        a->unkE = 1;
    } else if (a->unkB36 == 4) {
        a->act[2] = 6;
        func_00678E60(a, 0x2B, 0);
        return;
    } else if (a->unkB36 == 6) {
        a->act[2] = 6;
        func_00678E60(a, 0x2E, 0);
    } else if ((s8)tick_actor_animation_tracks_candidate(a, 1.0f) == 2) {
        left = a->unkE - 1;
        a->unkE = left;
        if (left < 0) {
            a->act[2] = 7;
            target->unkB36 = 2;
            func_00678E60(a, 0x2D, 0);
            return;
        }
        if (a->unkE & 1) {
            func_00678E60(a, 0x29, 0);
        } else {
            func_00678E60(a, 0x2A, 0);
        }
        activate_actor_animation_track_banks(a);
    }
}
