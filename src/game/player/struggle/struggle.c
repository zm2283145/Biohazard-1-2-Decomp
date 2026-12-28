/* BOTH GAMES | game > player > struggle > struggle.c */
/* Breaking free of a grab (button mashing). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "savedtarget.h"
#include "options.h"
#include "job.h"
#include "camera.h"
#include "zone.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
s32 is_locally_controlled_actor(DrawObjFull *o);
void toggle_camera_override_mode_one_to_zero_other_modes_to_three_candidate(void);
void choose_actor_gauge_flag(DrawObjFull *o);
s32 actor_action_three_default_zero_stub(DrawObjFull *o);
s32 service_action_five_metric_variant_71b990_and_recovery_state_seven(DrawObjFull *o);
s32 service_action_five_high_bit_branch_five_seven_and_six_eight_recovery(DrawObjFull *o);
s32 service_action_five_metric_71b9c0_and_recovery_state_seven(DrawObjFull *o);
s32 service_action_five_metric_71ba18_and_recovery_state_six(DrawObjFull *o);
s32 service_action_five_metric_71b9b8_and_recovery_state_eight(DrawObjFull *o);
s32 service_action_five_flagged_metric_branch_and_recovery_states_six_ten(DrawObjFull *o);
s32 service_action_five_metric_high_bit_to_state_seven_and_six_recovery(DrawObjFull *o);
s32 dispatch_action_five_metric_to_state_four_six_and_five_seven_recovery(DrawObjFull *o);
s32 service_action_five_metric_to_state_three_five_and_four_six_recovery(DrawObjFull *o);
s32 service_action_five_metric_102_and_state_three_publish_ten(DrawObjFull *o);
s32 service_action_five_metric_to_state_ten_and_eleven_recovery(DrawObjFull *o);
s32 initialize_action_five_metric_from_71b9c8_and_latch_544_one_flag(DrawObjFull *o);
s32 initialize_action_five_metric_from_71b9d0_and_latch_544_one_flag(DrawObjFull *o);
s32 service_action_five_metric_71b9f0_until_state_five_publication(DrawObjFull *o);
s32 dispatch_action_five_twelve_states_with_ten_counter_clear_and_eleven_recovery(DrawObjFull *o);
s32 service_action_five_metric_71ba28_until_state_five_publication(DrawObjFull *o);
s32 initialize_action_five_metric_from_71b9f8_and_latch_544_one_flag(DrawObjFull *o);
s32 service_action_five_metric_71ba00_until_state_five_publication(DrawObjFull *o);
s32 service_action_five_metric_71ba08_until_state_five_publication(DrawObjFull *o);
s32 func_00564DC0(DrawObjFull *o);

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern s8 D_006E7878[];
extern s8 D_006E7880[];
extern s8 D_006E78A8[];
extern s8 D_006E7840[];
extern s8 D_006E78C8[];
extern s8 D_006E7870[];
extern s8 D_006E7868[];
extern u8 gOptionsHalfRate[];
extern s8 D_006E78D8[];
extern s8 D_006E78B8[];
extern s8 D_006E78B0[];
extern s8 D_006E78A0[];
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void remap_item_content(DrawObjFull *o, s32 a, s32 b);
void Char_RunAction(DrawObjFull *o);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(DrawObjFull *o);

#ifdef VERSION_F2
void func_00631CE0(DrawObjFull *o);
s32 func_00567830(DrawObjFull *o);
s32 func_00568080(DrawObjFull *o);
s32 func_005689B0(DrawObjFull *o);
s32 func_00569130(DrawObjFull *o);
s32 func_00568830(DrawObjFull *o);
s32 func_00568B30(DrawObjFull *o);
s32 func_00568C40(DrawObjFull *o);
s32 func_00568D50(DrawObjFull *o);
s32 func_00569530(DrawObjFull *o);
s32 func_00568E70(DrawObjFull *o);
s32 func_00568EF0(DrawObjFull *o);
s32 func_00569010(DrawObjFull *o);
s32 func_00569450(DrawObjFull *o);
#endif

#ifndef VERSION_F2
s8 D_006E7840[32] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30,  30,  30,  30,  30,  30,  30,  30,
    30, 30, 30, 30, 30, 30, 30, 30, 102, 102, 102, 102, 102, 102, 102, 102,
};

s8 D_006E7870[16] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
};

s8 D_006E7880[16] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
};

s8 D_006E78A0[16] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
};

s8 D_006E78B0[16] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
};
#endif

#ifdef VERSION_F2
s8 D_006E7840[32] = {
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 102, 102, 102,
    102, 102, 102, 102, 102,
};
#endif

/* Runs grab steps 1 and 2 of action 5: loads the character's struggle count from D_006E7840 row 1 or 2, answers hits
   and button-mash exhaustion across sub-steps 2..6 and 0x1E..0x22, clears health in sub-step 0x34, and returns to
   action 1 idle from the recovery sub-steps once motion flags 0x80 and 0x40 are both set.
   Both games. */
s32 Struggle_StepGrab1And2(DrawObjFull *o) {
    u8 row;

    switch (o->act[2]) {
    case 0:
        row = (o->act[1] == 1) ? 1 : 2;
        o->struggle = ((s8 (*)[8])D_006E7840)[row][o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 3:
        if (o->hitFlags & 1) {
            o->act[2] = 0xA;
            serialize_actor_state_message_candidate(o, 1);
            break;
        }
        /* fallthrough */
    case 4:
    case 5:
    case 6:
        if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
            switch (o->act[1]) {
            case 1:
                if (o->struggle & 0x80) {
                    o->act[2] = 0x14;
                    serialize_actor_state_message_candidate(o, 1);
                } else {
                    switch (o->act[2]) {
                    case 5:
                    case 6:
                        if (o->hp > 1) {
                            o->act[2] = 0xA;
                            serialize_actor_state_message_candidate(o, 1);
                        }
                        break;
                    }
                }
                break;
            case 2:
                if (o->act[2] == 5) {
                    o->act[2] = 0xA;
                    serialize_actor_state_message_candidate(o, 1);
                }
                break;
            }
        }
        break;
    case 0x1E:
        row = (o->act[1] == 1) ? 1 : 2;
        o->struggle = ((s8 (*)[8])D_006E7840)[row][o->character];
        break;
    case 0x1F:
    case 0x20:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 0x21:
    case 0x22:
        if (!(o->flags & 0x200) && reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0 &&
            o->act[2] >= 0x20) {
            if (o->struggle & 0x80) {
                o->act[2] = 0x25;
                serialize_actor_state_message_candidate(o, 1);
            } else if (o->hp > 0) {
                o->act[2] = 0x23;
                serialize_actor_state_message_candidate(o, 1);
            }
        }
        break;
    case 0x34:
        o->hp = 0;
        break;
    case 0xB:
    case 0x15:
    case 0x24:
    case 0x26:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = gOptions.halfRate ? 0x1E : 0x3C;
            o->unkCE2 |= 0x20;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Runs a character's action 5 by its step, unless a motion change is pending.
   File 2 also runs func_00631CE0 first and has its own steps, with nothing in 3, 9, 10, 12, 16 or 21.
   Both games. */
s32 actor_action_five_primary_dispatch(DrawObjFull *o) {
    s32 r;

    if ((r = Char_TakeMotionChange(o)) != 0) {
        o->flags |= 4;
        return r;
    }
    if (is_locally_controlled_actor(o) == 1) {
        toggle_camera_override_mode_one_to_zero_other_modes_to_three_candidate();
    }
#ifdef VERSION_F2
    func_00631CE0(o);
    if (o->act[2] == 0) {
        choose_actor_gauge_flag(o);
    }
    /* File 2's own steps; the ones File 1 has in 3, 9, 10 and 12 do nothing here. */
    switch (o->act[1]) {
    case 0:
        return func_00568080(o);
    case 1:
        return Struggle_StepGrab1And2(o);
    case 2:
        return Struggle_StepGrab1And2(o);
    case 3:
        return func_00567830(o);
    case 4:
        return func_005689B0(o);
    case 5:
        return func_00569130(o);
    case 6:
        return func_00568830(o);
    case 7:
        return service_action_five_flagged_metric_branch_and_recovery_states_six_ten(o);
    case 8:
        return service_action_five_metric_high_bit_to_state_seven_and_six_recovery(o);
    case 9:
        return func_00567830(o);
    case 10:
        return func_00567830(o);
    case 11:
        return service_action_five_metric_102_and_state_three_publish_ten(o);
    case 12:
        return func_00567830(o);
    case 13:
        return func_00568B30(o);
    case 14:
        return func_00568C40(o);
    case 15:
        return func_00568D50(o);
    case 17:
        return func_00569530(o);
    case 18:
        return func_00568E70(o);
    case 19:
        return func_00568EF0(o);
    case 20:
        return func_00569010(o);
    case 22:
        return func_00569450(o);
    default:
        return func_00567830(o);
    }
#else
    if (o->act[2] == 0) {
        choose_actor_gauge_flag(o);
    }
    switch (o->act[1]) {
    case 0:
        return service_action_five_metric_variant_71b990_and_recovery_state_seven(o);
    case 1:
        return Struggle_StepGrab1And2(o);
    case 2:
        return Struggle_StepGrab1And2(o);
    case 3:
        return service_action_five_high_bit_branch_five_seven_and_six_eight_recovery(o);
    case 4:
        return service_action_five_metric_71b9c0_and_recovery_state_seven(o);
    case 5:
        return service_action_five_metric_71ba18_and_recovery_state_six(o);
    case 6:
        return service_action_five_metric_71b9b8_and_recovery_state_eight(o);
    case 7:
        return service_action_five_flagged_metric_branch_and_recovery_states_six_ten(o);
    case 8:
        return service_action_five_metric_high_bit_to_state_seven_and_six_recovery(o);
    case 9:
        return dispatch_action_five_metric_to_state_four_six_and_five_seven_recovery(o);
    case 10:
        return service_action_five_metric_to_state_three_five_and_four_six_recovery(o);
    case 11:
        return service_action_five_metric_102_and_state_three_publish_ten(o);
    case 12:
        return service_action_five_metric_to_state_ten_and_eleven_recovery(o);
    case 13:
        return initialize_action_five_metric_from_71b9c8_and_latch_544_one_flag(o);
    case 14:
        return initialize_action_five_metric_from_71b9d0_and_latch_544_one_flag(o);
    case 15:
        return service_action_five_metric_71b9f0_until_state_five_publication(o);
    case 16:
        return dispatch_action_five_twelve_states_with_ten_counter_clear_and_eleven_recovery(o);
    case 17:
        return service_action_five_metric_71ba28_until_state_five_publication(o);
    case 18:
        return initialize_action_five_metric_from_71b9f8_and_latch_544_one_flag(o);
    case 19:
        return service_action_five_metric_71ba00_until_state_five_publication(o);
    case 20:
        return service_action_five_metric_71ba08_until_state_five_publication(o);
    case 21:
        return func_00564DC0(o);
    default:
        return actor_action_three_default_zero_stub(o);
    }
#endif
}

/* In sub-step 0, turns the special item in hand into what it becomes; returns 0.
   Both games. */
s32 actor_action_three_state64_resource_adapter(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        remap_item_content(o, 0, o->handItem);
        break;
    }
    return 0;
}

/* Action 5 control: step 0 loads the button-mash count (0xCDD) from D_006E7840 and marks whether only 1 health was
   left; steps 2 to 4 lower it. Unless marked, once it is used up in step 4, step 5 follows. In step 7 a held button
   past the motion's cancel frame ends the action. Returns 1 on either change.
   File 1 only. */
s32 service_action_five_metric_variant_71b990_and_recovery_state_seven(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E7840[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 7:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* The same with the counts in D_006E7868, ending from step 8.
   File 1 only. */
s32 service_action_five_metric_71b9b8_and_recovery_state_eight(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E7868[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 8:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* The same with the counts in D_006E7870, ending from step 7.
   File 1 only. */
s32 service_action_five_metric_71b9c0_and_recovery_state_seven(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E7870[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 7:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Action 5 control: step 0 loads the button-mash count (0xCDD) from D_006E7878 and marks (0xBA4 & 0x200) whether
   only 1 health was left; returns 0.
   File 1 only. */
s32 initialize_action_five_metric_from_71b9c8_and_latch_544_one_flag(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E7878[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    }
    return 0;
}

/* The same with the counts in D_006E7880.
   File 1 only. */
s32 initialize_action_five_metric_from_71b9d0_and_latch_544_one_flag(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E7880[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    }
    return 0;
}

/* The same with the counts in D_006E78A0, without a step that ends the action here.
   File 1 only. */
s32 service_action_five_metric_71b9f0_until_state_five_publication(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E78A0[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

/* The same with the counts in D_006E78A8.
   File 1 only. */
s32 initialize_action_five_metric_from_71b9f8_and_latch_544_one_flag(DrawObjFull *o) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E78A8[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    }
    return 0;
}

/* The same with the counts in D_006E78B0.
   File 1 only. */
s32 service_action_five_metric_71ba00_until_state_five_publication(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E78B0[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

/* The same with the counts in D_006E78B8.
   File 1 only. */
s32 service_action_five_metric_71ba08_until_state_five_publication(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E78B8[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

/* The same with the counts in D_006E78C8, ending from step 6.
   File 1 only. */
s32 service_action_five_metric_71ba18_and_recovery_state_six(DrawObjFull *o) {
    u8 flags;

    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E78C8[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    case 6:
        flags = o->motionPassed;
        if ((flags & 0x80) && (flags & 0x40)) {
            o->unk31[1] = gOptionsHalfRate[0] ? 0x1E : 0x3C;
            o->motionPassed |= 0x20;
            ENTER_ACTION_ONE(o, 0);
            Char_SaveStart(o);
            Char_RunAction(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* The same with the counts in D_006E78D8.
   File 1 only. */
s32 service_action_five_metric_71ba28_until_state_five_publication(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->flags &= ~0x800000;
        o->unkCDD = D_006E78D8[o->character];
        if (o->hp == 1) {
            o->flags |= 0x200;
        } else {
            o->flags &= ~0x200;
        }
        break;
    case 2:
    case 3:
        reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o);
        break;
    case 4:
        if (!(o->flags & 0x200)) {
            if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(o) <= 0) {
                if (o->hp > 1) {
                    o->act[2] = 5;
                    serialize_actor_state_message_candidate(o, 1);
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}
