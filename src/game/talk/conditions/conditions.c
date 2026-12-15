/* BOTH GAMES | game > talk > conditions > conditions.c */
/* Conditions that decide which line or event is allowed. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "talkcond.h"
#include "item.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "relation.h"
#include "room.h"
#include "camera.h"
#include "savedtarget.h"

extern DrawObjFull *D_0023BE04;     /* the NPCs in use */

s32 test_actor_inventory_resource_predicate_by_selector_candidate(DrawObjFull *p, s32 sel);
s32 pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(DrawObjFull *p);
s32 pack_actor_health_d14_and_hundred(DrawObjFull *p);
s32 pack_actor_health_d14_hundred(DrawObjFull *p);
s32 pack_actor_health_hundred(DrawObjFull *p);
s32 test_byte_bank_flag_unbounded(u16 n);
extern u8 D_0023BE14;
extern DrawObjFull D_00476DD0[];
extern DrawObjFull *D_0023BDF4;
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
extern u32 D_0048AD90[];

/* Compares a halfword at 0xD14 of an actor with the condition's value, by the condition's operator. */
s32 condition_compare_actor_unsigned_d14(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return FIELD(p, u16, 0xD14) == c->val;
    case 1:
        return FIELD(p, u16, 0xD14) != c->val;
    case 2:
        return FIELD(p, u16, 0xD14) < c->val;
    case 3:
        return FIELD(p, u16, 0xD14) > c->val;
    case 4:
        return FIELD(p, u16, 0xD14) <= c->val;
    case 5:
        return FIELD(p, u16, 0xD14) >= c->val;
    default:
        return 0;
    }
}

/* Compares a halfword at 0xD16 of an actor with the condition's value, by the condition's operator. */
s32 condition_compare_actor_unsigned_d16(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return FIELD(p, u16, 0xD16) == c->val;
    case 1:
        return FIELD(p, u16, 0xD16) != c->val;
    case 2:
        return FIELD(p, u16, 0xD16) < c->val;
    case 3:
        return FIELD(p, u16, 0xD16) > c->val;
    case 4:
        return FIELD(p, u16, 0xD16) <= c->val;
    case 5:
        return FIELD(p, u16, 0xD16) >= c->val;
    default:
        return 0;
    }
}

/* Compares entry c->arg of the halfwords at 0xD18 of an actor with the condition's value, by the condition's operator.
   match: the field is read into a named local for == and !=, which gives the original's xor operand order. */
s32 condition_compare_indexed_actor_d18(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u16 f = ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg];

        return f == c->val;
    }
    case 1: {
        u16 f = ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] < c->val;
    case 3:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] > c->val;
    case 4:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] <= c->val;
    case 5:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* Talk condition: compares the number of other characters in our player's room with the condition's value. */
/* match: the local player index is the left operand of the kind test (`me != p->kind`). */
s32 condition_compare_enabled_other_actor_count_in_local_actor_room_candidate(TalkCond *c) {
    u8 n = 0;
    u8 i;
    u8 me = D_0048BF60.unk1D;
    u16 *room = &D_00476DD0[me].unk1E2;
    DrawObjFull *p;

    for (i = 0; i < 8; i++) {
        p = &D_00476DD0[i];
        if (p->active != 0 && p->visible != 0 && me != p->kind && p->unk1E2 == *room) {
            n++;
        }
    }
    switch (c->not) {
    case 0:
        return n == c->val;
    case 1:
        return n != c->val;
    case 2:
        return n < c->val;
    case 3:
        return n > c->val;
    case 4:
        return n <= c->val;
    case 5:
        return n >= c->val;
    default:
        return 0;
    }
}

/* Compares the number of other active characters with the condition's value, by the condition's operator. */
s32 condition_compare_active_other_actor(TalkCond *c) {
    u8 mine = D_0048BF60.unk1D;
    u8 n = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (D_00476DD0[i].active != 0 && D_00476DD0[i].kind != mine) {
            n++;
        }
    }
    switch (c->not) {
    case 0:
        return n == c->val;
    case 1:
        return n != c->val;
    case 2:
        return n < c->val;
    case 3:
        return n > c->val;
    case 4:
        return n <= c->val;
    case 5:
        return n >= c->val;
    default:
        return 0;
    }
}

/* Talk condition: player arg is still in the game, or, negated, out of it. */
s32 condition_match_fixed_actor_excluded_status_to_operation_byte_candidate(TalkCond *c) {
    if (Char_IsOutOfGame(&D_00476DD0[c->arg], 0)) {
        return c->not == 1;
    }
    return c->not == 0;
}

/* Compares the character p talks to (unkDC2) with the condition's value (operator 0: equal, 1: different); 0 for an NPC
   that belongs to a player and while p talks to nobody. */
s32 condition_compare_nonnegative_fixed(TalkCond *c, DrawObjFull *p) {
    s32 id;

    if (p->unkDC7 >= 0) {
        return 0;
    }
    id = p->unkDC2;
    if (id < 0) {
        return 0;
    }
    if (c->not == 0) {
        return c->val == id;
    }
    if (c->not == 1) {
        return c->val != id;
    }
    return 0;
}

/* Same code as TalkCond_TalksToNpc: the NPC in use that p talks to (unkDC2), compared with val.
   @bug: an inactive NPC in the list is never stepped over, so the search does not end. */
s32 condition_find_nonnegative_linked_target(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s16 m;

    if (p->unkDC7 < 0) {
        return 0;
    }
    m = p->unkDC2;
    if (m < 0) {
        return 0;
    }
    q = D_0023BE04;
    while (q != NULL) {
        if (q->active != 0) {
            if (q->unkBB4 == m) {
                break;
            }
            q = q->next;
        }
    }
    if (q == NULL) {
        return 0;
    }
    if (c->not == 0) {
        return c->val == q->unkBB4;
    }
    if (c->not == 1) {
        return c->val != q->unkBB4;
    }
    return 0;
}

/* Talk condition: whether event flag arg is set. */
s32 condition_test_selected_bit_in_scene_bank_four_b_nine_c_zero_zero_candidate(TalkCond *c) {
    s32 n = c->arg;
    u32 word = D_0048AD90[(u32)n >> 5];

    return (word & (1 << (n % 32))) != 0;
}

/* Talk condition: whether character o's unk54F is the condition's value. */
s32 condition_compare_actor_motion_action(TalkCond *c, DrawObjFull *o) {
    return c->val == o->unk54F;
}

/* Compares the number of players with the condition's value, by the condition's operator. */
s32 condition_compare_global_byte_four_b_ae(TalkCond *c, DrawObjFull *p) {
    u8 v = D_0023BE14;

    switch (c->not) {
    case 0:
        return v == c->val;
    case 1:
        return v != c->val;
    case 2:
        return v < c->val;
    case 3:
        return v > c->val;
    case 4:
        return v <= c->val;
    case 5:
        return v >= c->val;
    default:
        return 0;
    }
}

/* Script condition: tests whether a byte of the actor equals the condition's argument (or differs, when the
   condition is negated). */
s32 condition_compare_actor_d32_to_selector(TalkCond *c, DrawObjFull *p) {
    if (p->unkD32 == c->arg) {
        return c->not == 0;
    }
    return c->not == 1;
}

/* Compares a halfword at 0xD30 of an actor with the condition's value, by the condition's operator. */
s32 condition_compare_actor_unsigned_d30(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return FIELD(p, u16, 0xD30) == c->val;
    case 1:
        return FIELD(p, u16, 0xD30) != c->val;
    case 2:
        return FIELD(p, u16, 0xD30) < c->val;
    case 3:
        return FIELD(p, u16, 0xD30) > c->val;
    case 4:
        return FIELD(p, u16, 0xD30) <= c->val;
    case 5:
        return FIELD(p, u16, 0xD30) >= c->val;
    default:
        return 0;
    }
}

/* Talk condition: whether a character other than me in the same room is within 800 of me by the condition's
   comparison; the condition's value 0 asks for the opposite. */
s32 condition_compare_any_other_enabled_same_room_actor_distance_against_eight_hundred_candidate(
    TalkCond *c, DrawObjFull *me) {
    DrawObjFull *p;
    s32 i;
    s32 found;
    f32 dx;
    f32 dz;
    f32 d;

    p = D_00476DD0;
    found = 0;
    for (i = 0; i < 8; i++, p++) {
        if ((p->active & p->visible) && p != me && me->unk1E2 == p->unk1E2) {
            dx = p->unk38[0] - me->unk38[0];
            dz = p->unk38[2] - me->unk38[2];
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 800.0f) {
                    found = 1;
                }
                break;
            case 1:
                if (!(d <= 800.0f)) {
                    found = 1;
                }
                break;
            case 2:
                if (d < 800.0f) {
                    found = 1;
                }
                break;
            case 3:
                if (!(d <= 800.0f)) {
                    found = 1;
                }
                break;
            case 4:
                if (d <= 800.0f) {
                    found = 1;
                }
                break;
            case 5:
                if (!(d < 800.0f)) {
                    found = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !found;
    }
    return found != 0;
}

/* Talk condition: whether a character other than me in the same room is within 200 of me by the condition's
   comparison; the condition's value 0 asks for the opposite. */
s32 condition_compare_any_other_enabled_same_room_actor_distance_against_two_hundred_candidate(
    TalkCond *c, DrawObjFull *me) {
    DrawObjFull *p;
    s32 i;
    s32 found;
    f32 dx;
    f32 dz;
    f32 d;

    p = D_00476DD0;
    found = 0;
    for (i = 0; i < 8; i++, p++) {
        if ((p->active & p->visible) && p != me && me->unk1E2 == p->unk1E2) {
            dx = p->unk38[0] - me->unk38[0];
            dz = p->unk38[2] - me->unk38[2];
            d = func_00341860(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 200.0f) {
                    found = 1;
                }
                break;
            case 1:
                if (!(d <= 200.0f)) {
                    found = 1;
                }
                break;
            case 2:
                if (d < 200.0f) {
                    found = 1;
                }
                break;
            case 3:
                if (!(d <= 200.0f)) {
                    found = 1;
                }
                break;
            case 4:
                if (d <= 200.0f) {
                    found = 1;
                }
                break;
            case 5:
                if (!(d < 200.0f)) {
                    found = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !found;
    }
    return found != 0;
}

/* Counts the visible actors in the list D_0023BDF4 that are not flagged 1 (unk548) and compares the count with the
   condition's value, by the condition's operator.
   @bug: operator 1 tests for more, as operator 3 does, not for a different count. */
s32 condition_compare_active_enabled_linked(TalkCond *c) {
    DrawObjFull *p;
    s32 n = 0;

    for (p = D_0023BDF4; p != NULL; p = p->next) {
        if (p->active != 0 && p->visible != 0 && (p->unk548 & 1) == 0) {
            n++;
        }
    }
    switch (c->not) {
    case 0:
        if (n == c->val) {
            return 1;
        }
        break;
    case 1:
        if (n > c->val) {
            return 1;
        }
        break;
    case 2:
        if (n < c->val) {
            return 1;
        }
        break;
    case 3:
        if (n > c->val) {
            return 1;
        }
        break;
    case 4:
        if (n <= c->val) {
            return 1;
        }
        break;
    case 5:
        if (n >= c->val) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Compares byte c->arg of those at 0xFB0 of an actor with the condition's value, by the condition's operator.
   match: the index is added first (integer address arithmetic), and the field is read into a named local for == and
   != */
s32 condition_compare_indexed_actor_fb0_byte(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u8 f = *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC));

        return f == c->val;
    }
    case 1: {
        u8 f = *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC));

        return f != c->val;
    }
    case 2:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) < c->val;
    case 3:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) > c->val;
    case 4:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) <= c->val;
    case 5:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) >= c->val;
    default:
        return 0;
    }
}

/* Compares entry c->arg of the words at 0xD34 of an actor with the condition's value, by the condition's operator.
   match: the field is read into a named local for == and !=, which gives the original's xor operand order. */
s32 condition_compare_indexed_actor_d34(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = ((u32 *)((u8 *)p + 0xD34))[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = ((u32 *)((u8 *)p + 0xD34))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u32 *)((u8 *)p + 0xD34))[c->arg] < c->val;
    case 3:
        return ((u32 *)((u8 *)p + 0xD34))[c->arg] > c->val;
    case 4:
        return ((u32 *)((u8 *)p + 0xD34))[c->arg] <= c->val;
    case 5:
        return ((u32 *)((u8 *)p + 0xD34))[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* Compares entry c->arg of the words at 0xD54 of an actor with the condition's value, by the condition's operator.
   match: the field is read into a named local for == and !=, which gives the original's xor operand order. */
s32 condition_compare_indexed_actor_d54(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = ((u32 *)((u8 *)p + 0xD54))[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = ((u32 *)((u8 *)p + 0xD54))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u32 *)((u8 *)p + 0xD54))[c->arg] < c->val;
    case 3:
        return ((u32 *)((u8 *)p + 0xD54))[c->arg] > c->val;
    case 4:
        return ((u32 *)((u8 *)p + 0xD54))[c->arg] <= c->val;
    case 5:
        return ((u32 *)((u8 *)p + 0xD54))[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* Tests whether the actor holds an item of kind c->arg: val 0 asks for none, any other value for one; operator 1
   negates it.
   match: one exit through a result variable (the original has no copy of the epilogue in the branches) */
s32 condition_compare_inventory_selector(TalkCond *c, DrawObjFull *p) {
    s32 r;

    if (c->val == 0) {
        if (test_actor_inventory_resource_predicate_by_selector_candidate(p, (s8)c->arg) == 0) {
            r = c->not == 0;
        } else {
            r = c->not == 1;
        }
    } else {
        if (test_actor_inventory_resource_predicate_by_selector_candidate(p, (s8)c->arg) != 0) {
            r = c->not == 0;
        } else {
            r = c->not == 1;
        }
    }
    return r;
}

/* Script condition: tests whether a byte of the actor equals the condition's value (or differs, when the condition
   is negated). */
s32 condition_compare_actor_d33_to_word(TalkCond *c, DrawObjFull *p) {
    if (FIELD(p, u8, VER(0xD33, 0xD37)) == c->val) {
        return c->not == 0;
    }
    return c->not == 1;
}

/* 1 when the actor's health band and flags packed into one code, with 0x40 for holding an item of kinds 2 to 4, are the
   condition's value.
   match: each predicate result is extended to s8 before it is or-ed into an s32 (the original's dsll32/dsra32 per
   call) */
s32 condition_compare_actor_packed_status(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    r = pack_actor_health_d14_and_ba0_status_with_thresholds_three_hundred_seven_hundred_candidate(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* As condition_compare_actor_packed_status, with the second packing. */
s32 condition_compare_actor_packed_bit(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    r = pack_actor_health_d14_and_hundred(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* As condition_compare_actor_packed_status, with the third packing. */
s32 condition_compare_actor_bit(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    r = pack_actor_health_d14_hundred(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* As condition_compare_actor_packed_status, with the fourth packing. */
s32 condition_compare_actor_packed_status_variant_three_with_inventory_bit_candidate(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 2);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 3);
    held |= (s8)test_actor_inventory_resource_predicate_by_selector_candidate(p, 4);
    r = pack_actor_health_hundred(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* Compares a word at 0xDCC of an actor with the condition's value, by the condition's operator. */
s32 condition_compare_actor_signed_dcc_word(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return p->unkDCC == c->val;
    case 1:
        return p->unkDCC != c->val;
    case 2:
        return p->unkDCC < c->val;
    case 3:
        return p->unkDCC > c->val;
    case 4:
        return p->unkDCC <= c->val;
    case 5:
        return p->unkDCC >= c->val;
    default:
        return 0;
    }
}

/* Tests a flag in the byte bank and compares it with the condition's value. */
s32 condition_compare_unbounded_byte_bank(TalkCond *c, DrawObjFull *p) {
    s32 on = 0;

    if (test_byte_bank_flag_unbounded(c->arg) == 1) {
        on = 1;
    }
    if (c->not == 0) {
        return on == c->val;
    }
    return on != c->val;
}
