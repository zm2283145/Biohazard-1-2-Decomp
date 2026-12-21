/* BOTH GAMES | game > player > commands > commands_2.c */
/* GAME.BIN: the starts of single action steps, status and zone helpers, the button-mash control of action 5 and
   functions that only pass their arguments on. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "talkcond.h"
#include "thing.h"
#include "zone.h"

#define ENTER_ACTION_ONE(o, kind) \
    (o)->act[0] = 1; \
    (o)->act[1] = (kind); \
    (o)->act[2] = 0; \
    (o)->act[3] = 0
extern u8 D_0048AEA8[];
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
void clear_actor_transient_command_and_restore_saved_word_candidate(DrawObjFull *o);

/* Starts action 1, step 0x6C.
   File 1 only. */
void set_actor_action_one_secondary_6c_and_tail_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6C);
    Char_SaveStart(o);
}

/* Starts action 1, step 0x70.
   File 1 only. */
void set_actor_action_one_secondary_70_and_tail_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x70);
    Char_SaveStart(o);
}

/* Starts action 1, step 0x80.
   File 1 only. */
void set_actor_action_one_secondary_80_and_tail_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x80);
    Char_SaveStart(o);
}

/* Gives an NPC the command sel (0x114C, 0x114D).
   File 1 only. */
void queue_actor_command_secondary_selector_byte_candidate(void *o, u8 sel) {
    FIELD(o, u8, CHR(0x114C)) = 1;
    FIELD(o, u8, CHR(0x114D)) = sel;
}

/* Marks the character (0xBD0) and sets D_0048AEA8.
   Both games. */
void set_actor_command_pending_flag_and_global_notification_byte(DrawObjFull *o) {
    o->unkBD0 = 1;
    D_0048AEA8[0] = 1;
}

/* Sets status 0x200000.
   File 1 only. */
void set_actor_ba0_transient_command_bit200000(DrawObjFull *o) {
    o->status |= 0x200000;
}

/* Sets status 0x200000 and marks the character (0xBD0).
   File 1 only. */
void set_actor_ba0_command_bit200000_and_pending_byte(DrawObjFull *o) {
    o->status |= 0x200000;
    o->unkBD0 = 1;
}

/* Starts action 1, step 0x1D and tells the others (message 3).
   File 1 only. */
void set_actor_action_one_secondary_1d_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x1D);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0x1A and tells the others (message 3).
   File 1 only. */
void set_actor_action_one_secondary_1a_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x1A);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0x6B and tells the others (message 3).
   File 1 only. */
void set_actor_action_one_secondary_6b_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x6B);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0x61 and tells the others (message 3).
   File 1 only. */
void set_actor_action_one_secondary_61_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x61);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0, marks the character (0xBD0) and tells the others (message 1).
   Both games. */
void set_actor_action_one_secondary_0_snapshot_and_publish_selector_1_005F4C70(DrawObjFull *o) {
    o->unkBD0 = 1;
    ENTER_ACTION_ONE(o, 0);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

/* Starts action 1, step 0x2E, sub-step 0, and marks the character (0xBD0).
   Both games. */
void set_actor_action_one_secondary_2e_variant_0_and_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 0;
    o->unkBD0 = 1;
}

/* Starts action 1, step 0x2E, sub-step 1, and marks the character (0xBD0).
   Both games. */
void set_actor_action_one_secondary_2e_variant_1_and_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 1;
    o->unkBD0 = 1;
}

/* Starts action 1, step 0x2E, sub-step 2, and marks the character (0xBD0).
   File 1 only. */
void set_actor_action_one_secondary_2e_variant_2_and_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 2;
    o->unkBD0 = 1;
}

/* Starts action 1, step 0x2E, sub-step 3, and marks the character (0xBD0).
   File 1 only. */
void set_actor_action_one_secondary_2e_variant_3_and_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 3;
    o->unkBD0 = 1;
}

/* Starts action 1, step 0x2E, sub-step 4, and marks the character (0xBD0).
   File 1 only. */
void set_actor_action_one_secondary_2e_variant_4_and_snapshot(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x2E);
    Char_SaveStart(o);
    o->act[3] = 4;
    o->unkBD0 = 1;
}

/* Cancels what the character was doing and starts action 1, step 0x6F.
   Both games. */
void clear_actor_transient_command_then_set_secondary6f_and_snapshot_candidate(DrawObjFull *o) {
    clear_actor_transient_command_and_restore_saved_word_candidate(o);
    ENTER_ACTION_ONE(o, 0x6F);
    Char_SaveStart(o);
}

/* From step 0x6D with byte 0x54F at 0x2B, starts action 1, step 0xE0.
   Both games. */
void conditionally_set_actor_secondary_e0_from_type2b_and_state6d_candidate(DrawObjFull *o) {
    if (o->motionKind == 0x2B && o->act[1] == 0x6D) {
        ENTER_ACTION_ONE(o, 0xE0);
        Char_SaveStart(o);
    }
}

/* Starts action 1, step 0x39 and tells the others (message 3).
   File 1 only. */
void set_actor_action_one_secondary_39_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x39);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0x7F and tells the others (message 3).
   File 1 only. */
void set_actor_action_one_secondary_7f_snapshot_and_publish_selector_3(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0x7F);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 3);
}

/* Starts action 1, step 0xB6 and tells the others (message 1).
   File 1 only. */
void set_actor_action_one_secondary_b6_snapshot_and_publish_selector_1(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB6);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

/* Starts action 1, step 0xB8 and tells the others (message 1).
   File 1 only. */
void set_actor_action_one_secondary_b8_snapshot_and_publish_selector_1(DrawObjFull *o) {
    ENTER_ACTION_ONE(o, 0xB8);
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

/* Letting go of left starts action 1, step 0x81; returns 1 when it did.
   File 1 only. */
s32 select_actor_secondary81_from_f7c_bit8_candidate(DrawObjFull *o) {
    if (o->ctrl.released & 8) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Letting go of right starts action 1, step 0x81; returns 1 when it did.
   File 1 only. */
s32 select_actor_secondary81_from_f7c_bit4_candidate(DrawObjFull *o) {
    if (o->ctrl.released & 4) {
        ENTER_ACTION_ONE(o, 0x81);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Without up held, starts action 1, step 0x8A; returns 1 when it did.
   File 1 only. */
s32 select_actor_secondary8a_when_f80_bit1_clear_candidate(DrawObjFull *o) {
    if (!(o->ctrl.cur & 1)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Without up held, starts action 1, step 0x8A; returns 1 when it did.
   File 1 only. */
s32 select_actor_secondary8a_from_second_f80_bit1_clear_adapter_candidate(DrawObjFull *o) {
    if (!(o->ctrl.cur & 1)) {
        ENTER_ACTION_ONE(o, 0x8A);
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}
