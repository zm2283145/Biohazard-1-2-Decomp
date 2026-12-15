// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > weapons.c */
/* SINGLE.BIN, the computer-controlled partner: its weapons: how good each one it carries is, which one it should
   have in hand, and the parts of a fight that turn on what it holds: a plan picked at random, the reach, and pulling
   the trigger. They share classify_record_empty_state, which the compiler has to see as this file's own. */
#include "partner_ai.h"

typedef struct {
    u8 unk0[0x820];
    u8 *bone[16];       /* 0x820: its bones (position at 0x30) */
} PartnerModel;

static s32 classify_record_empty_state(DrawObjFull *obj);
extern u8 D_006E594B[][0x44];       /* (D_006E5940 + 0xB) a weapon's reach, in hundreds */
extern PartnerOdds D_00839530[];     /* (D_00839500 + 0x30) */

typedef struct {
    s32 v[4];
} RangeBits;

extern RangeBits D_0083A290;    /* per rounds left (0-3): bit character * 4 + range */

#ifdef VERSION_F2
s32 get_partner_advice_for_item(DrawObjFull *obj, u8 w);     /* (File 2) */
#endif

typedef struct {
    u16 id;             /* 0xFFFF ends */
    u8 min;             /* rounds in it, min-max */
    u8 max;
    u8 rank;            /* lower is better */
    u8 unk5;
} WeaponRank;

extern WeaponRank D_00839D50[];     /* by weapon class (ItemSlot_TestFlags 0xF000): 0x1000 */
extern WeaponRank D_00839DF0[];     /* 0x2000 */
extern WeaponRank D_00839ED0[];     /* 0x4000 */
extern WeaponRank D_00839FD0[];     /* 0x8000 */
extern WeaponRank D_0083A020[];     /* not a weapon: flag 4 */
extern WeaponRank D_0083A0A0[];     /* flag 0xC02 */
extern WeaponRank D_0083A180[];     /* others */
s16 sum_compatible_item_quantities(DrawObjFull *obj, u8 slot);

#ifdef VERSION_F2
u8 get_partner_reaction_to_item(DrawObjFull *obj, u8 item);     /* (defined taking an s32) */
#endif

/* Picks the next thinking step by the character's odds (the facing row when mode is 1 and the watched character
   looks our way): step 1 for 50 frames, or step 2 for 200 (1), or with D_00839530's odds and nothing usable in
   hand step 6 for 60. */
s32 select_policy_task_random(DrawObjFull *obj, s32 mode) {
    f32 *odds = D_00839500[obj->unk103E].unk0[0];
    DrawObjFull *t;
    s16 a;

    if (mode == 1) {
        t = obj->unk1068;
        if (t != NULL) {
            a = func_00346C50(obj->unk38, t->unk38);
            /* match: the byte cast keeps 0x8001 and the result in ordinary registers (a plain test uses $at) */
            if ((u8)((u16)(s16)(t->unk92 - a + 0x4000) < 0x8001)) {
                odds = D_00839500[obj->unk103E].unk0[1];
            }
        }
    }
    if ((f32)((random_number(1) & 0xFFFF) % 100) < odds[obj->unk104C[4]]) {
        if ((f32)((random_number(1) & 0xFFFF) % 100) < D_00839530[obj->unk103E].chance && !classify_record_empty_state(obj)) {
            obj->unk103B = 6;
            obj->unkFFC[1] = 0x3C;
            return 0;
        }
        obj->unk103B = 2;
        obj->unkFFC[1] = 0xC8;
        return 1;
    }
    obj->unk103B = 1;
    obj->unkFFC[1] = 0x32;
    return 0;
}

/* The attack step (sub-step unk1008[2]): holds button 0x400, presses 0x800 when ready, then by what is in hand
   (classify_record_empty_state) 0x20 or 0x10, and keeps 0x20 held for unk1042 frames with a loaded weapon. 1 when done. */
s32 run_control_400_trigger_repeat(DrawObjFull *obj) {
    s32 k;

    switch (obj->unk1008[2]) {
    case 0:
        obj->unk1008[2]++;
    case 1:
        obj->ctrl.cur |= 0x400;
        if (obj->unk54F == 0x80) {
            if (obj->act[1] == 1 || (obj->act[1] == 0 && !(D_006E5940[(u16)obj->unkCA8].flags & 2))) {
                obj->unk1008[2]++;
                obj->ctrl.pressed |= 0x800;
            }
        }
        break;
    case 2:
        obj->ctrl.cur |= 0x400;
        if (obj->unk54F == 0x80) {
            if (obj->act[1] == 1 || (obj->act[1] != 10 && !(D_006E5940[(u16)obj->unkCA8].flags & 2))) {
                obj->unk1008[2]++;
                k = classify_record_empty_state(obj);
                if (obj->unkCDC == 0xFF) {
                    k = 2;
                }
                switch (k) {
                case 0:
                    obj->ctrl.pressed |= 0x20;
                    obj->ctrl.prev[0] &= ~0x20;
                    break;
                case 1:
                    obj->ctrl.pressed |= 0x10;
                    obj->ctrl.prev[0] &= ~0x10;
                    break;
                case 2:
                default:
                    obj->unk1070 = 0;
                    obj->unk1042 = 0;
                    obj->unk1008[2] = 0xFF;
                    break;                }
            }
        }
        break;
    case 3:
        obj->ctrl.cur |= 0x400;
        if ((D_006E5940[(u16)obj->unkCA8].flags & 8) && D_003967D0[obj->unkC7C].unk24 != 0) {
            if (obj->unk1042 != 0) {
                obj->ctrl.cur |= 0x20;
            }
            if (obj->unkC == 0 && obj->unk1042 != 0) {
                obj->unk1042--;
            }
        }
        if (obj->unk54F != 0x80 || obj->act[1] != 1) {
            break;
        }
    default:
        obj->unk1008[2] = 0xFF;
        break;
    }
    if (obj->unk1008[2] == 0xFF) {
        obj->unk1008[2] = 0;
        return 1;
    }
    return 0;
}

/* Whether the watched character (unk1068) is within reach: 100 for classify_record_empty_state's 1, else the weapon's reach
   (at least 200 for character kind 0x13; 100 more in thinking step 6 with a weapon that needn't be loaded);
   1 at once when it is the target already (unkC53, unkC54). */
s32 single_target_within_descriptor_reach(DrawObjFull *obj) {
    DrawObjFull *t = obj->unk1068;
    s32 k = classify_record_empty_state(obj);
    f32 *b;
    f32 lim;
    PartnerModel *m;
    f32 step;
    u8 *a;
#ifdef VERSION_F2
    u8 **bones;
#endif

    if (obj->unkC53 != 0 && obj->unkC54 == (s32)obj->unk1068) {
        return 1;
    }
    step = 100.0f;
    if (k == 1) {
        lim = step;
    } else {
        lim = 100.0f * (f32)(u32)D_006E594B[(u16)obj->unkCA8][0];
    }
    if (t->kind == 0x13 && lim < 200.0f) {
        lim = 200.0f;
    }
    if (obj->unk103B == 6 && k == 0 && !(D_006E5940[(u16)obj->unkCA8].flags & 0x10)) {
        lim += step;
    }
#ifdef VERSION_F2
    /* File 2 also takes the position when the watched character has no model */
    m = (PartnerModel *)t->model;
    bones = m->bone;
    if (m == NULL) {
        b = t->unk38;
    } else if (m->bone[0] != NULL) {
        b = (f32 *)(bones[t->unk550[1]] + 0x30);
    } else {
        b = t->unk38;
    }
    if (lim > flvecCalcDistance((f32 *)(((PartnerModel *)obj->model)->bone[11] + 0x30), b)) {
        return 1;
    }
    return 0;
#else
    a = ((PartnerModel *)obj->model)->bone[11];
    m = (PartnerModel *)t->model;
    /* match: b holds the bone table first and the address is summed as integers; the original keeps both in one
       register and adds table + index (struct indexing and a separate local give other registers) */
    b = (f32 *)m->bone;
    if (m->bone[0] != NULL) {
        b = (f32 *)(*(u8 **)((s32)b + t->unk550[1] * 4) + 0x30);
    } else {
        b = t->unk38;
    }
    if (lim > flvecCalcDistance((f32 *)(a + 0x30), b)) {
        return 1;
    }
    return 0;
#endif
}

/* What the partner can do with the item in hand: 0 nothing in hand, or one with a count (unk24) left; else 1 for
   characters 0 and 3, 2 for the others. */
static s32 classify_record_empty_state(DrawObjFull *obj) {
    s32 item = obj->unkC7C;

    if (item == 0) {
        return 0;
    }
    if (D_003967D0[(u8)item].unk24 != 0) {
        return 0;
    }
    switch (obj->unkB98) {
    case 0:
        return 1;
    case 3:
        return 1;
#ifdef VERSION_F2
    case 4:
        return 1;
#endif
    }
    return 2;
}

/* When classify_record_empty_state gives 2: step 2 for 200 frames */
s32 select_single_empty_record_fallback_task(DrawObjFull *obj) {
    if (classify_record_empty_state(obj) == 2) {
        obj->unk103B = 2;
        obj->unkFFC[1] = 0xC8;
        return 1;
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* File 2: 23 instructions differ (saved registers), so File 2 still links its assembly. */
u8 find_compatible_partner_id(DrawObjFull *obj, u8 w) {
    u8 slots[8];
    s16 have;
    s32 i;
    u8 gun = 0;
    u8 box = 0;
    s8 k;
    s16 most = 0;
    s32 n;
    s16 boxes = 0;

    k = func_00584800(w);
    if (k == 0 || !(D_006E5940[k].flags & 0x10)) {
        return 0;
    }
    have = D_003967D0[w].unk24;
    if (!(have < (s16)ItemSlot_GetFullCount(w))) {
        return 0;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
#ifdef VERSION_F2   /* File 2 handles items 0xF to 0x12 apart */
    if (D_003967D0[w].unk6 >= 0xF && D_003967D0[w].unk6 < 0x13) {
        return get_partner_advice_for_item(obj, w);
    }
#endif
    for (i = 0; i < n; i++) {
        ItemSlot *e;
        u8 *p = &slots[i];
        if (*p != 0 && *p != w) {
            e = &D_003967D0[*p];
            if (e != NULL && e->active != 0) {
                s16 c = Item_GetCombineKind(w, *p);
                if (c == 12 && have < e->unk24 && most < e->unk24) {
                    gun = *p;
                    most = e->unk24;
                } else if (c == 1 || c == 0x16) {
                    if (boxes < e->unk24) {
                        box = *p;
                        boxes = e->unk24;
                    }
                }
            }
        }
    }
    if (gun == 0) {
        if (box != 0) {
            gun = box;
        }
    }
    return gun;
}

/* How good the item in slot is to the partner in hand (lower better, 0xFF never): breakable
   ones by what's left of them, others by D_00839D50's tables of id and rounds. */
u8 get_single_inventory_priority_byte(DrawObjFull *obj, u8 slot) {
    u8 rank;
    ItemSlot *e;
    s32 i;
    WeaponRank *t;

    rank = 0xFF;
    e = &D_003967D0[slot];
    if (e == NULL || e->active == 0) {
        return 0xFF;
    }
    if (e->unk6 >= 10000 || ItemSlot_GetInfo(slot)[0x15] > 0) {
        if ((u16)e->owner > 0) {
            return 3 - ItemSlot_GetInfo(slot)[0x15];
        }
        return 0xFF;
    }
#ifdef VERSION_F2   /* File 2: one more such item, and other ranks for the two special ones */
    if (func_00584800(slot) == 0 || e->unk6 == 0x135 || e->unk6 == 0x1C2) {
        if (obj != NULL && obj->unkB98 == 0) {
            if (e->unk6 == 0x106) {
                return 0x35;
            }
            if (e->unk6 == 0xD2) {
                return 0x36;
            }
        }
#else
    if (func_00584800(slot) == 0 || e->unk6 == 0x135) {
        if (obj != NULL && obj->unkB98 == 0 && e->unk6 == 0x106) {
            return 0x6B;
        }
#endif
        if (ItemSlot_TestFlags(slot, 4) != 0) {
            t = D_0083A020;
        } else if (ItemSlot_TestFlags(slot, 0xC02) != 0) {
            t = D_0083A0A0;
        } else {
            t = D_0083A180;
        }
    } else {
        switch (ItemSlot_TestFlags(slot, 0xF000)) {
        case 0x1000:
            t = D_00839D50;
            break;
        case 0x2000:
            t = D_00839DF0;
            break;
        case 0x4000:
            t = D_00839ED0;
            break;
        case 0x8000:
            t = D_00839FD0;
            break;
        default:
            return 0xFF;
        }
    }
#ifdef VERSION_F2
    if (t == NULL) {
        return 0xFF;
    }
#endif
    for (i = 0; t[i].id != 0xFFFF; i++) {
        if (e->unk6 == t[i].id && !(e->unk24 < (s16)t[i].min) && !(e->unk24 > (s16)t[i].max)) {
            rank = t[i].rank;
            break;
        }
    }
    return rank;
}

/* With its enemy out of D_0083A1F0's range: the best (get_single_inventory_priority_byte) of the partner's other
   weapons that can be loaded (find_compatible_partner_id) into *item, 1; else 0. */
s32 func_008356E0(DrawObjFull *obj, u8 *item) {
    u8 rank = 0xFF;
    u8 slots[8];
    s32 i;
    s32 n;
    u8 best = 0;
    f32 dist = 10000;
    u8 c;

    if ((u8)obj->unk106E != 0xFF) {
        dist = D_00385490[obj->kind][(u8)obj->unk106E].dist;
    }
    if (dist <= D_0083A1F0[obj->unkB98]) {
        return 0;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
    c = obj->unkB98;
    if (c == 0 || c == 1) {
        if (obj->unkC88[0] != 0 && obj->unkC88[0] != obj->unkC7C) {
            slots[n] = obj->unkC88[0];
            n++;
        }
    }
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p != 0 && *p != obj->unkC7C) {
            u8 w = find_compatible_partner_id(obj, *p);
            if (w != 0) {
                if ((u8)obj->unk106E != 0xFF && D_003967D0[*p].unk24 > D_0023B980[obj->unkB98]) {
                    continue;
                }
                {
                    u8 v = get_single_inventory_priority_byte(obj, w);
                    if (v < rank) {
                        best = *p;
                        rank = v;
                    }
                }
            }
        }
    }
    if (best > 0) {
        *item = best;
        return 1;
    }
    return 0;
}

/* The weapon the partner should hold (the best get_single_inventory_priority_byte ranks of the weapons it has, not
   0x135 or 0x20) into *item: 1 to change to it, 2 an empty one it keeps in hand at the range of its
   enemy (D_0083A290), 0 none. */
s32 select_single_current_inventory_item(DrawObjFull *obj, u8 *item) {
    u8 slots[8];
    RangeBits bits;
    f32 dist;
    s32 i;
    s32 n;
    u8 rank = 0xFF;
    s32 r;
    u8 best;
    u8 c;
    s8 k;
    s8 bit;

    r = 0;
    best = 0;
#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 or its unk10BA 4; it leaves out items 0x13 and 0x6C instead
                       of 0x20, and ranks items 0xF-0x12 by get_partner_reaction_to_item */
    if (obj->unkBA4 & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 4) {
        return 0;
    }
#endif
    *item = obj->unkC7C;
    if ((s8)func_008356E0(obj, item) != 0) {
        return 1;
    }
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif
    c = obj->unkB98;
    if (c == 0 || c == 1) {
        if (obj->unkC88[0] != 0) {
            slots[n] = obj->unkC88[0];
            n++;
        }
    } else if (c == 4) {
        for (i = 0; i < 4; i++) {
            u8 x = obj->unkC88[1 + i];
            if (x != 0 && D_003967D0[x].unk6 == 0x197) {
                slots[n] = x;
                n++;
            }
        }
    }
    for (i = 0; i < n; i++) {
        u8 *p = &slots[i];
        if (*p != 0 && ItemSlot_TestFlags(*p, 1) != 0) {
            u16 id = D_003967D0[*p].unk6;
#ifdef VERSION_F2
            if (id != 0x135 && id != 0x13 && id != 0x6C) {
                u8 v;

                if (id >= 0xF && id < 0x13) {
                    v = get_partner_reaction_to_item(obj, *p);
                } else {
                    v = get_single_inventory_priority_byte(obj, *p);
                }
#else
            if (id != 0x135 && id != 0x20) {
                u8 v = get_single_inventory_priority_byte(obj, *p);
#endif
                if (v < rank) {
                    best = *p;
                    rank = v;
                }
            }
        }
    }
    if (best == 0) {
        return 0;
    }
    if (D_003967D0[best].unk24 <= 0) {
        k = func_00584800(best);
        if (k != 0 && (D_006E5940[k].flags & 0x10)) {
            dist = 10000;
            bits = D_0083A290;
            if ((u8)obj->unk106E != 0xFF) {
                dist = D_00385490[obj->kind][(u8)obj->unk106E].dist;
            }
            {
                s16 q = sum_compatible_item_quantities(obj, best);

                k = q < 3 ? q : 3;
            }
            if (dist == 10000) {
                bit = obj->unkB98 * 4 + 3;
            } else if (!(dist <= 500.0f)) {
                bit = obj->unkB98 * 4 + 2;
            } else if (!(dist <= 200.0f)) {
                bit = obj->unkB98 * 4 + 1;
            } else {
                bit = obj->unkB98 * 4;
            }
            if ((1 << bit) & bits.v[k]) {
                r = 2;
            }
            if ((s8)r == 2) {     /* match: r held as a word and read as its low byte */
                return obj->unkC7C != 0 ? 2 : 0;
            }
            if (obj->unkC7C == 0) {
                return 0;
            }
        }
    }
    if (obj->unkC7C != best) {
        *item = best;
        return 1;
    }
    return r;
}

/* The bonus for the item in hand: by its class (ItemSlot_TestFlags 0xF000) and count; 5 with nothing. */
s8 get_single_item_signed_policy_score(u8 item) {
    s8 r = 0;
    ItemSlot *it;
    s32 i;
    WeaponRank *t;

    if (item == 0) {
        return 5;
    }
    it = &D_003967D0[item];
    if (it == NULL || !it->active) {
        return 0;
    }
    switch (ItemSlot_TestFlags(item, 0xF000)) {
    case 0x1000:
        t = D_00839D50;
        break;
    case 0x2000:
        t = D_00839DF0;
        break;
    case 0x4000:
        t = D_00839ED0;
        break;
    case 0x8000:
        t = D_00839FD0;
        break;
    default:
        return 0;
    }
    for (i = 0; t[i].id != 0xFFFF; i++) {
        if (it->unk6 == t[i].id && it->unk24 >= (s16)t[i].min && it->unk24 <= (s16)t[i].max) {
            r = t[i].unk5;
            break;
        }
    }
    return r;
}

/* get_single_inventory_priority_byte's score of weapon item (0xFF: none or no weapon). */
u8 get_item_priority_no_actor(u8 item) {
    u8 score = 0xFF;

    if (item == 0) {
        return 0xFF;
    }
    if (ItemSlot_TestFlags(item, 1)) {
        score = get_single_inventory_priority_byte(NULL, item);
    }
    return score;
}

/* The rounds the partner carries that go with item (Item_GetCombineKind 1 or 12). */
s16 sum_compatible_item_quantities(DrawObjFull *obj, u8 item) {
    u8 slots[8];
    s32 i;
    s32 n;
    s16 sum;
    s16 k;

    sum = 0;
#ifdef VERSION_F2
    n = flatten_single_actor_carried_item_ids(obj, slots, 8);
#else
    n = flatten_single_actor_carried_item_ids(obj, slots);
#endif

    for (i = 0; i < n; i++) {
        if (slots[i] != 0 && slots[i] != item) {
            k = Item_GetCombineKind(item, slots[i]);
            if (k == 1 || k == 0xC) {
                sum += D_003967D0[slots[i]].unk24;
            }
        }
    }
    return sum;
}

/* The best weapon among items (not 0x135, 0x20): those with weapon flag 0x10 first; -1 when none. */
s8 select_index_by_compat_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 k;
    s8 shot = -1;
    s8 other = -1;
    u8 bestOther = 0xFF;
    u8 bestShot = 0xFF;
    u8 score;
    u16 id;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 1)) {
            id = D_003967D0[items[i]].unk6;
#ifdef VERSION_F2
            if (id != 0x135) {
#else
            if (id != 0x135 && id != 0x20) {
#endif
                k = func_00584800(items[i]);
                if (k != 0) {
                    score = get_single_inventory_priority_byte(obj, items[i]);
                    if (D_006E5940[k].flags & 0x10) {
                        if (score < bestShot) {
                            bestShot = score;
                            shot = i;
                        }
                    } else if (score < bestOther) {
                        bestOther = score;
                        other = i;
                    }
                }
            }
        }
    }
    if (shot < 0) {
        if (other >= 0) {
            shot = other;
        }
    }
    return shot;
}

/* The best weapon among items (not 0x135, 0x20) by get_single_inventory_priority_byte; -1 when none. */
s8 select_single_mask_one_index_by_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;
    u16 id;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 1)) {
            id = D_003967D0[items[i]].unk6;
#ifdef VERSION_F2
            if (id != 0x135) {
#else
            if (id != 0x135 && id != 0x20) {
#endif
                score = get_single_inventory_priority_byte(obj, items[i]);
                if (score < best) {
                    best = score;
                    found = i;
                }
            }
        }
    }
    return found;
}

/* The best of items with flag 4 by get_single_inventory_priority_byte; -1 when none. */
s8 select_mask4_index_by_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 4)) {
            score = get_single_inventory_priority_byte(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}

/* The best loaded one of items with flags 0xC02. */
s8 select_single_nonempty_mask_c02_index(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && D_003967D0[items[i]].unk24 != 0 && ItemSlot_TestFlags(items[i], 0xC02)) {
            score = get_single_inventory_priority_byte(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}

/* The best of items with flags 0x218. */
s8 select_single_mask_218_index_by_priority(DrawObjFull *obj, u8 *items, s32 n) {
    s32 i;
    s8 found = -1;
    u8 best = 0xFF;
    u8 score;

    for (i = 0; i < n; i++) {
        if (items[i] != 0 && ItemSlot_TestFlags(items[i], 0x218)) {
            score = get_single_inventory_priority_byte(obj, items[i]);
            if (score < best) {
                best = score;
                found = i;
            }
        }
    }
    return found;
}
