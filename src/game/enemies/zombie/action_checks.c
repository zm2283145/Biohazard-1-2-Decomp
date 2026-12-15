/* BOTH GAMES | game > enemies > zombie > action_checks.c */
/* GAME.BIN: enemy action selection and motion checks. */

#include "common.h"
#include "ver.h"
#include "enemy.h"

u16 random_number(s32 n);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Enemy *t);
s8 test_actor_and_related_flag176_bit_zero_candidate(Enemy *t);
s8 Thing_Notices(Enemy *t, void *target, s32 range, s32 mode, f32 distance);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
    Enemy *t, s32 act, s32 step);

/* Choose an action from the target's height relative to the enemy. The target still has to be in range. */
s32 select_actor_height_and_related_flag_action_transition_candidate(Enemy *t) {
    Enemy *target = t->target;
    s32 changed = 0;
    f32 height;
    f32 distance;
    s8 step;
    s8 roll;

    if (!test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        return 0;
    }
    if (target == NULL) {
        return 0;
    }
    height = target->pos[1] - t->pos[1];
    /* Keep the original comparisons. Reversing them changes how unordered heights are handled. */
    if (t->unk4 == 9) {
        if (test_actor_and_related_flag176_bit_zero_candidate(t) && !(t->unkBD4 <= 30.0f) &&
            height <= 25.0f && !(height < -25.0f) && Thing_Notices(t, target, 0x2AA8, t->unkD55, 100.0f)) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
                t, 2, 5);
            changed = 1;
        }
        return changed;
    }
    step = -1;
    if (t->unk174 == 1) {
        roll = random_number(1) % 100;
        if (roll >= 50) {
            distance = 150.0f;
            step = 12;
        } else {
            distance = 100.0f;
            step = 3;
        }
    } else if (height <= 150.0f) {
        if (!(height <= 25.0f)) {
            distance = 150.0f;
            step = 12;
        } else if (!(height < -25.0f)) {
            if (!test_actor_and_related_flag176_bit_zero_candidate(t)) {
                if (random_number(1) & 1) {
                    distance = 150.0f;
                    step = 12;
                } else {
                    distance = 150.0f;
                    step = 9;
                }
            } else {
                roll = random_number(1) % 100;
                if (roll < 20) {
                    distance = 150.0f;
                    step = 12;
                } else if (roll < 40) {
                    distance = 150.0f;
                    step = 9;
                } else {
                    distance = 150.0f;
                    step = 6;
                }
            }
        } else {
            step = 3;
            distance = 100.0f;
        }
    }
    if (step >= 0 && Thing_Notices(t, target, 0x10000, t->unkD55, distance)) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(
            t, 2, (u8)step);
        changed = 1;
    }
    return changed;
}

/* Only the motion belonging to the current step can pass the frame 90 check. */
s32 test_actor_primary_four_motion_frame_transition_windows_candidate(Enemy *t) {
    if (t->act[0] != 4) {
        return 0;
    }
    if (t->act[1] == 1 && t->unk520 == VER(0x37, 0x15) && !(t->layers[0].unk0 < 90.0f)) {
        return 1;
    }
    if ((t->act[1] == 3 || t->act[1] == 12) && t->unk520 == VER(0x36, 0x14) && !(t->layers[0].unk0 < 90.0f)) {
        return 1;
    }
    if (t->act[1] == 4 && t->unk520 == VER(0x52, 0x2E) && !(t->layers[0].unk0 < 90.0f)) {
        return 1;
    }
    if (t->act[1] == 5 && t->unk520 == VER(0x38, 0x16) && !(t->layers[0].unk0 < 90.0f)) {
        return 1;
    }
    if (t->act[1] == 6 && (t->unk520 == VER(0x3A, 0x17) || t->unk520 == VER(0x3B, 0x18)) &&
        !(t->layers[0].unk0 < 90.0f)) {
        return 1;
    }
    return 0;
}
