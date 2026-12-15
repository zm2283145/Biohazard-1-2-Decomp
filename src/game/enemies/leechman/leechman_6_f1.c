/* FILE 1 ONLY | game > enemies > leechman > leechman_6_f1.c */
/* Leechman (type 27). */

#include "common.h"
#include "object.h"
#include "thing.h"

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
