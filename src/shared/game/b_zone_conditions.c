/* GAME.BIN: script ops that test the timed claim slots or an event mask, and one that sets a zone's packed parameter. */

#include "common.h"
#include "script.h"
#include "zonerec.h"

extern u16 D_0048BDE0[];

s32 classify_timed_claim_slot_against_local(s32 n);
void Script_SkipFalseIf(void);

/* Script condition: skips the following block unless a timed claim slot is held (or is not held, if negated);
   returns 2 when it skips. */
s32 script_op_condition_predicate_nonzero(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[(u8)D_0048BE70.cur]++;
    if (v != 0) {
        if (classify_timed_claim_slot_against_local(n) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (classify_timed_claim_slot_against_local(n) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block unless a timed claim slot is held by this player (or is not, if
   negated); returns 2 when it skips. */
s32 script_op_condition_predicate_equals_one(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[(u8)D_0048BE70.cur]++;
    if (v != 0) {
        if (classify_timed_claim_slot_against_local(n) != 1) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if (classify_timed_claim_slot_against_local(n) == 1) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script condition: skips the following block unless a bit of a halfword mask is set (or clear, if negated);
   returns 2 when it skips. */
s32 script_op_condition_halfword_mask(u32 *args) {
    u32 n = args[0];
    s32 v = args[1];

    D_0048BE70.unk78[(u8)D_0048BE70.cur]++;
    if (v != 0) {
        if ((D_0048BDE0[0] & (1 << n)) == 0) {
            Script_SkipFalseIf();
            return 2;
        }
    } else {
        if ((D_0048BDE0[0] & (1 << n)) != 0) {
            Script_SkipFalseIf();
            return 2;
        }
    }
    return 0;
}

/* Script command: sets a packed parameter on every kind 1 zone record with the given id; returns 0. */
s32 script_op_set_type_one_packed_parameter(u32 *args) {
    ZoneRec *a;
    u32 id = args[0];
    u32 hi = args[1];
    u32 lo = args[2];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL; a = a->prev) {
        if (a->kind == 1 && a->id == id) {
            a->unk88 = 1;
            a->unk84 = (hi << 12) | lo;
        }
    }
    return 0;
}
