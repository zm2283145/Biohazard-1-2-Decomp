/* FILE 2 ONLY | game > partner ai > helping_the_player_f2.c */
/* SINGLE.BIN, File 2 only, the computer-controlled partner: which of its items the lead player needs, and bringing
   it. */
#include "partner_ai_file2.h"

s32 select_position_node_query_mode(DrawObjFull *obj, f32 *pos, s32 mode);
void copy_single_room_node_xyz(f32 *out, s32 room, s32 place);
s32 test_single_actor_busy_state(DrawObjFull *o);
s32 test_other_single_actor_busy_state(DrawObjFull *o, DrawObjFull *other);
s32 func_005C5EC0(DrawObjFull *o, u8 item);
s32 ItemSlot_TestFlags(u8 item, s32 flag);

/* match: both games' files have these return u8; this file reads the whole register and masks it itself. */
s32 find_compatible_partner_id(DrawObjFull *o, u8 item);
extern s32 (*D_0083A1D0[])(DrawObjFull *o, u8 *slots, s32 n);

/* By the partner's character, the order to try the three item choices in. */
typedef struct {
    s8 v[8][3];
} ChoiceOrder;

extern ChoiceOrder D_007EFFE0;
extern f32 D_00728774[];
extern Vec3 D_008055E0[];       /* by character: the lead's place the partner walks to */

/* The item among slots the partner should pick for the lead: for characters 3 and 7 first by the lead's
   state (low health, status, the partner's status), then by what it can load, by the character's
   choices, and last by flag 0x10; 0 none. 

   match: the range 0x12F-0x132 as one unsigned compare; two compares add an instruction. */
u8 choose_partner_item_for_lead(DrawObjFull *o, u8 *slots, s32 n) {
    u8 best = 0xFF;
    s32 at;
    s32 i;
    DrawObjFull *lead = D_00476DD0;
    f32 low;
    u8 v;
    u8 r;
    u8 own[8];
    ChoiceOrder order;
    s32 m;

    if (o->unkB98 == 3 || o->unkB98 == 7) {
        low = (f32)lead->unk546 * D_00728774[0] / 100.0f;
        if (!(lead->unkBA0 & 8) && lead->unkB9B == 2 && lead->unk544 > 0 && (f32)lead->unk544 < low) {
            for (at = -1, i = 0; i < n; i++) {
                if (slots[i] != 0 && (D_003967D0[slots[i]].unk6 == 0x12C ||
                                      (u32)(D_003967D0[slots[i]].unk6 - 0x12F) <= 3 ||
                                      D_003967D0[slots[i]].unk6 == 0x134 || D_003967D0[slots[i]].unk6 == 0x136 ||
                                      D_003967D0[slots[i]].unk6 == 0x135)) {
                    v = get_single_inventory_priority_byte(lead, slots[i]);
                    if (v < best) {
                        best = v;
                        at = i;
                    }
                }
            }
            if (at >= 0) {
                return slots[at];
            }
        }
        if (lead->unkBA0 & 1) {
            for (at = -1, i = 0; i < n; i++) {
                if (slots[i] != 0 && (D_003967D0[slots[i]].unk6 == 0x12D || D_003967D0[slots[i]].unk6 == 0x134 ||
                                      D_003967D0[slots[i]].unk6 == 0x13A)) {
                    v = get_single_inventory_priority_byte(lead, slots[i]);
                    if (v < best) {
                        best = v;
                        at = i;
                    }
                }
            }
            if (at >= 0) {
                return slots[at];
            }
        }
        if (o->unkBA0 & 2) {
            for (at = -1, i = 0; i < n; i++) {
                if (slots[i] != 0 && (D_003967D0[slots[i]].unk6 == 0x137 || D_003967D0[slots[i]].unk6 == 0x135)) {
                    v = get_single_inventory_priority_byte(lead, slots[i]);
                    if (v < best) {
                        best = v;
                        at = i;
                    }
                }
            }
            if (at >= 0) {
                return slots[at];
            }
        }
    }
    m = flatten_single_actor_carried_item_ids(lead, own, 8);
    for (i = 0; i < m; i++) {
        if (own[i] > 0 && ItemSlot_TestFlags(own[i], 1) && !(u8)find_compatible_partner_id(lead, own[i]) &&
            (r = find_compatible_partner_id(o, own[i])) != 0) {
            return r;
        }
    }
    order = D_007EFFE0;
    for (i = 0; i < 3; i++) {
        r = D_0083A1D0[order.v[o->unkB98][i]](o, slots, n);
        if (r != 0) {
            return r;
        }
    }
    for (at = -1, i = 0; i < n; i++) {
        if (slots[i] != 0 && ItemSlot_TestFlags(slots[i], 0x10)) {
            v = get_single_inventory_priority_byte(lead, slots[i]);
            if (v < best) {
                best = v;
                at = i;
            }
        }
    }
    if (at >= 0) {
        return slots[at];
    }
    return 0;
}

/* For a lead's request item (0x136, 0x137, 0x13A, 0x13C), picks the partner's item among its 0xF-0x12
   (the one asked for first, an empty one at once) into *out; 1 when the item picked isn't needed. */
#ifdef NON_MATCHING   /* registers: the element pointer and the id take each other's (a2/t0); the .lit4 constants are fine now */
u8 pick_partner_item_for_request(DrawObjFull *o, u8 item, u8 *out) {
    u8 r = 0;
    u8 state = 3;
    u8 need = 0;
    u16 kind;
    u8 slots[8];
    s32 n;
    s32 i;
    DrawObjFull *lead;
    ItemSlot *e;
    u8 slot;
    u16 id;

    switch (*(u16 *)D_003967D6[item]) {
    case 0x136:
        kind = 0xF;
        lead = D_00476DD0;
        if ((f32)lead->unk544 / (f32)lead->unk546 <= 0.6f) {
            need |= 1;
        }
        if ((f32)o->unk544 / (f32)o->unk546 <= 0.6f) {
            need |= 2;
        }
        break;
    case 0x137:
        kind = 0x10;
        if (D_00476DD0[0].unkBA0 & 2) {
            need |= 1;
        }
        if (o->unkBA0 & 2) {
            need |= 2;
        }
        break;
    case 0x13A:
        kind = 0x11;
        if (D_00476DD0[0].unkBA0 & 1) {
            need |= 1;
        }
        if (o->unkBA0 & 1) {
            need |= 2;
        }
        break;
    case 0x13C:
        kind = 0x12;
        if (!((f32)(u32)D_00476DD0[0].unkBAC / (f32)(u32)D_00728500[D_00476DD0[0].unkB98] <= 0.3f)) {
            need |= 1;
        }
        if (!((f32)(u32)o->unkBAC / (f32)(u32)D_00728500[o->unkB98] <= 0.5f)) {
            need |= 2;
        }
        break;
    }
    n = flatten_single_actor_carried_item_ids(o, slots, 8);
    for (i = 0; i < n; i++) {
        /* @bug: tests the first slot instead of slot i. */
        if (slots[0] != 0) {
            slot = slots[i];
            e = &D_003967D0[slot];
            id = e->unk6;
            if (id >= 0xF && id <= 0x12) {
                if (e->unk24 == 0) {
                    *out = slot;
                    state = 0;
                    break;
                } else if (state > 1 && kind == id) {
                    *out = slot;
                    state = 1;
                } else if (state > 2 && kind != id) {
                    *out = slot;
                    state = 2;
                }
            }
        }
    }
    switch (state) {
    case 0:
        if (need == 2) {
            r = 0;
        } else {
            r = 1;
        }
        break;
    case 1:
        switch (*(u16 *)D_003967D6[*out]) {
        case 0xF:
            if (need == 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x10:
            if (need & 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x11:
            if (need & 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x12:
            if (need == 2) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        }
        break;
    case 2:
        if (need == 2) {
            r = 0;
        } else {
            r = 1;
        }
        break;
    }
    return r;
}
#endif

/* The partner's step bringing the lead his item (unk10AC): walks to him (and back to where he was), waits
   within 200, and hands over; gives up when the lead is busy or gone or the item is. */
s32 run_partner_bring_item_step(DrawObjFull *o) {
    s32 wait = 0;
    DrawObjFull *lead = D_00476DD0;
    f32 dist = D_00386110[o->kind][lead->kind].dist;
    Vec3 pos;
    s32 place;

    o->unk108A = 0;
    FIELD(o, u16, 0x10B2) = WAIT_FRAMES(0x1C20, 0x1C20);
    if (test_single_actor_goal_interruption_mask(o, 0x986)) {
        wait = 1;
    }
    switch (o->unk54F) {
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        wait = 1;
        break;
    }
    if (test_other_single_actor_busy_state(o, lead)) {
        wait = 1;
    }
    if (lead->unk1E2 != o->unk1E2) {
        wait = 1;
    }
    if ((u8)func_005C5EC0(o, o->unk108C[0]) == 0xFF) {
        wait = 1;
    }
    if (wait) {
        if (o->unk54F == 0x15) {
            o->unkFFC[0] = 5;
            if (o->unkFF8 == 9) {
                o->unk1008[0] = 2;
            }
        } else {
            set_single_actor_action_and_clear_substates(o, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            return 0;
        }
    }
    switch (o->unkFFC[0]) {
    case 0:
        o->unk1000[0] = 1;
        queue_single_actor_reaction_from_policy(o, 0xE);
    case 1:
        if (dist <= 200.0f) {
            o->unkFFC[0] = 4;
            set_single_actor_action_and_clear_substates(o, 9);
        } else {
            o->unkFFC[0]++;
            pos = *(Vec3 *)lead->unk38;
            D_008055E0[o->kind] = pos;
            place = (s8)select_position_node_query_mode(lead, &pos.x, 1);
            if (place == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
                return 0;
            }
            copy_single_room_node_xyz(&pos.x, lead->unk1E2, place);
            if (set_single_actor_navigation_destination(o, &pos.x, lead->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(o, 2);
        }
        break;
    case 2:
        o->unk105A = advance_single_actor_navigation(o);
        if (o->unk105A < 0) {
            set_single_actor_action_and_clear_substates(o, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            return 0;
        }
        if (dist <= 200.0f) {
            if (!test_single_actor_busy_state(o)) {
                o->unkFFC[0] = 4;
                set_single_actor_action_and_clear_substates(o, 9);
            }
        } else if (o->unk105A == 1 && o->unkFF8 == 0) {
            o->unkFFC[0]++;
            pos = D_008055E0[o->kind];
            if (set_single_actor_navigation_destination(o, &pos.x, lead->unk1E2) == -1) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
                return 0;
            }
            set_single_actor_action_and_clear_substates(o, 2);
        }
        break;
    case 3:
        o->unk105A = advance_single_actor_navigation(o);
        if (o->unk105A < 0) {
            set_single_actor_action_and_clear_substates(o, 0);
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            return 0;
        }
        if (dist <= 200.0f) {
            if (!test_single_actor_busy_state(o)) {
                o->unkFFC[0] = 4;
                set_single_actor_action_and_clear_substates(o, 9);
            }
        } else if (o->unk105A == 1 && o->unkFF8 == 0) {
            if (o->unk1000[0] == 0) {
                set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
            } else {
                o->unk1000[0]--;
                o->unkFFC[0] = 1;
            }
        }
        break;
    case 4:
        if (o->unk54F != 0x15) {
            break;
        }
        o->unk1000[0] = 0x96;
        o->unkFFC[0]++;
    case 5:
        if (o->unk1000[0] == 0) {
            o->unkFFC[0]++;
            o->unk1008[0] = 2;
        } else {
            o->unk1000[0]--;
        }
    case 6:
        if (o->unk54F != 0x15 && o->unkFF8 == 0) {
            o->unk1096 = 0xF;
            if (service_inventory_event_mask(o)) {
                return 1;
            }
            set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
        }
        break;
    }
    return 0;
}
