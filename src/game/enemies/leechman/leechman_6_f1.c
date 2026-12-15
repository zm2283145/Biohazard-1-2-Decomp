/* FILE 1 ONLY | game > enemies > leechman > leechman_6_f1.c */
/* Leechman (type 27). */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "gamedecl.h"
#include "leechman.h"
#include "vu0.h"

s32 is_idle(void);
s32 test_actor_and_related_flag176_bit_zero_candidate(Thing *t);
s32 test_and_apply_related_actor_interaction_admission_candidate(Thing *t, DrawObjFull *p, u32 range, s32 a,
                                                                         f32 far);

/* Whether the leechman may not come out in a room. Only with session mode 0: not in room 0x1B, and in room 0x20 only
   the one whose scene flag (unkBA9) is 2. */
s32 reject_room_1b_or_nonvariant_two_room20(u8 flag, u16 room) {
    if (!is_idle()) {
        return 0;
    }
    if (room == 0x1B) {
        return 1;
    }
    if (flag != 2) {
        if (room == 0x20) {
            return 1;
        }
    }
    return 0;
}

/* Whether its target is within 100, can be attacked, and both stand on ordinary floors (bit 0 of their ids clear). */
/* match: three early returns give the original's branch over the second one. */
s32 test_related_actor_flag_admission_then_apply_request_8000_value_hundred(Thing *t) {
    DrawObjFull *target = t->target;

    if (target == NULL) {
        return 0;
    }
    if (!(s8)test_actor_and_related_flag176_bit_zero_candidate(t)) {
        return 0;
    }
    if ((s8)test_and_apply_related_actor_interaction_admission_candidate(t, target, 0x8000, 0x15, 100.0f)) {
        return 1;
    }
    return 0;
}

/* It moves into place over five frames, alternates two motions four times, then lets go.
   The two grabs have separate offsets and consecutive sets of four motions. */
static inline void Leechman_Grab(Thing *t, const Vec3 *offset, s32 motion) {
    Thing *target = t->target;
    LeechmanGrab *grab = (LeechmanGrab *)t;
    LeechmanGrab *held = (LeechmanGrab *)target;

    if (target == NULL) {
        return;
    }
    t->moveFlags |= 0x2C;
    switch (t->act[2]) {
    case 0: {
        Vec3 p;

        t->act[2]++;
        p = *offset;
        flvecRotY(&p.x, D_00239E18 * (s32)(u16)t->rot[1] / 65536.0f);
        grab->delta.x = (target->pos[0] + p.x - t->pos[0]) / 5.0f;
        grab->delta.z = (target->pos[2] + p.z - t->pos[2]) / 5.0f;
        t->timer1 = 5;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, motion, 0.0f);
        held->grabAnswer = 0x62;
        break;
    }
    case 1:
        if (--t->timer1 >= 0) {
            t->pos[0] += grab->delta.x;
            t->pos[2] += grab->delta.z;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++;
            t->timer1 = 4;
            t->timer3 = 0;
        }
        break;
    case 2:
        t->act[2]++;
        if (!(t->timer3 & 1)) {
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, motion + 1, 0.0f);
        } else {
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, motion + 2, 0.0f);
        }
        t->timer3++;
        break;
    case 3:
        if (!(s8)test_actor_and_related_flag176_bit_zero_candidate(t)) {
            t->act[2] = 5;
            held->grabAnswer = 0x63;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, motion + 3, 0.0f);
            break;
        }
        if (grab->grabAnswer == 4 || target->motionKind != 0xB0) {
            t->act[2] = 5;
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, motion + 3, 0.0f);
            break;
        }
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            if (--t->timer1 <= 0) {
                t->act[2]++;
                held->grabAnswer = 0x63;
            } else {
                t->act[2] = 2;
            }
        }
        break;
    case 4:
        t->act[2]++;
        switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, motion + 3, 0.0f);
        break;
    case 5:
        t->moveFlags &= ~0x20;
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            choose_secondary_actor_attack_approach_or_wait_policy_from_current_target_candidate(t);
        }
        break;
    }
}

/* The grab that starts at motion 15. */
void Leechman_GrabMotion15(Thing *t) {
    Leechman_Grab(t, &D_006D6FE8, 15);
}

/* The grab that starts at motion 19. */
void Leechman_GrabMotion19(Thing *t) {
    Leechman_Grab(t, &D_006D6FF8, 19);
}

/* Leechman plays a hit reaction, then takes the recovery step for that same hit. */
void Leechman_ReactToHit(Thing *t) {
    LeechmanGrab *hit = (LeechmanGrab *)t;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (hit->hitWhere & 3) {
        case 0:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 25, 0.0f);
            break;
        case 1:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 27, 0.0f);
            break;
        case 2:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 26, 0.0f);
            break;
        case 3:
            switch_secondary_actor_motion_with_blend_policy_or_tick_existing_motion_candidate(t, 28, 0.0f);
            break;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate((DrawObjFull *)t, 1.0f) > 0) {
            switch (hit->hitWhere & 3) {
            case 0:
                save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 4, 0);
                break;
            case 1:
                save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 4, 4);
                break;
            case 2:
                save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 4, 2);
                break;
            case 3:
                save_actor_primary_state_replace_it_and_initialize_new_state_timer(t, 4, 6);
                break;
            }
        }
        break;
    }
}
