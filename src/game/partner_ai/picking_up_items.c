// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > partner ai > picking_up_items.c */
/* SINGLE.BIN, the computer-controlled partner: which of the room's items it wants, whether it has room for one, what it
   gives up for it, and picking it up. */
#include "partner_ai.h"

void select_nearby_unclaimed_room_record(DrawObjFull *obj);
s32 test_resource_contact_actor_selector_and_expected_boolean_candidate(Zone *z, DrawObjFull *obj);
s32 Item_CanTake(u8 who, u8 item);
s32 Char_GetItemRoom(DrawObjFull *obj);
s32 count_category_special_bank_capacity_for_active_resource_content_candidate(DrawObjFull *obj, s32 item);
s32 classify_item_capacity_or_combine(DrawObjFull *obj, u8 item, u8 *at);
extern u8 D_00839D20[][5];      /* per character: the order plan_single_inventory_keep_or_replace gives items up in */
extern s32 (*D_0083A1D0[])(DrawObjFull *obj, u8 *drop, s32 n);
s32 classify_single_item_combine_or_consume(DrawObjFull *obj, u8 item, u8 *at);

#ifdef VERSION_F2
s32 can_partner_use_item_entry(DrawObjFull *obj, ItemSlot *it);
#endif

void Char_AddItem(DrawObjFull *obj, u8 slot);
void Char_AddExtraItem(DrawObjFull *obj, u8 slot);
void ItemSlot_UseUp(u8 slot);
ItemSlot *ItemPlace_Take(s16 place);
s8 ItemSlot_PickUp(u8 item, u8 who);
s8 exchange_world_and_owned_resource_metadata_candidate(u8 item, u8 at);
s8 swap_owned_resource_contents_preserving_slot_ids_and_owners_candidate(u8 item, u8 at);
extern u16 D_00389690[];        /* items given */
s32 acquire_char6_extra_item(DrawObjFull *obj, u8 item, u8 at);
void ItemSlot_Release(u8 item, u8 who);

s8 select_mask4_index_by_priority();
s8 select_single_mask_218_index_by_priority();
s8 select_single_mask_one_index_by_priority();
s8 select_single_nonempty_mask_c02_index();
#ifdef VERSION_F2
s8 pick_lowest_priority_item();

s8 pick_lowest_priority_room_item();
#endif

#ifdef VERSION_F2
u8 D_00839D20[9][5] = {
    { 2, 3, 4, 2, 5 },
    { 2, 4, 3, 5, 2 },
    { 2, 3, 5, 4, 3 },
    { 7, 3, 2, 4, 5 },
    { 2, 2, 6, 4, 5 },
    { 2, 3, 4, 2, 5 },
    { 3, 4, 2, 4, 5 },
    { 5, 3, 2, 4, 3 },
    { 0, 0, 0, 0, 0 },
};

PartnerHeal D_0083A1B0[8] = {
    { 70, 35, 3 },
    { 60, 35, 1 },
    { 25, 75, 0 },
    { 50, 50, 1 },
    { 90, 25, 2 },
    { 25, 55, 2 },
    { 90, 50, 3 },
    { 60, 50, 0 },
};

s32 (*D_0083A1D0[8])(Character *obj, u8 *drop, s32 n) = {
    (s32 (*)(Character *obj, u8 *drop, s32 n))select_index_by_compat_priority,
    (s32 (*)(Character *obj, u8 *drop, s32 n))select_single_mask_one_index_by_priority,
    (s32 (*)(Character *obj, u8 *drop, s32 n))select_mask4_index_by_priority,
    (s32 (*)(Character *obj, u8 *drop, s32 n))select_single_nonempty_mask_c02_index,
    (s32 (*)(Character *obj, u8 *drop, s32 n))pick_lowest_priority_item,
    (s32 (*)(Character *obj, u8 *drop, s32 n))select_single_mask_218_index_by_priority,
    (s32 (*)(Character *obj, u8 *drop, s32 n))pick_lowest_priority_room_item, NULL,
};
#else
u8 D_00839D20[9][5] = {
    { 1, 3, 4, 0, 0 },
    { 1, 4, 3, 0, 0 },
    { 2, 3, 2, 3, 3 },
    { 3, 2, 3, 0, 0 },
    { 2, 2, 4, 0, 0 },
    { 2, 3, 4, 0, 0 },
    { 3, 2, 4, 3, 4 },
    { 3, 3, 0, 0, 0 },
    { 0, 0, 0, 0, 0 },
};

PartnerHeal D_0083A1B0[8] = {
    { 70, 35, 3 },
    { 60, 35, 1 },
    { 0, 75, 0 },
    { 50, 50, 5 },
    { 90, 25, 6 },
    { 25, 55, 2 },
    { 90, 50, 7 },
    { 60, 50, 4 },
};

s32 (*D_0083A1D0[8])(Character *obj, u8 *drop, s32 n) = {
    (s32 (*)(Character *obj, u8 *drop, s32 n))select_index_by_compat_priority,
    (s32 (*)(Character *obj, u8 *drop, s32 n))select_single_mask_one_index_by_priority,
    (s32 (*)(Character *obj, u8 *drop, s32 n))select_mask4_index_by_priority,
    (s32 (*)(Character *obj, u8 *drop, s32 n))select_single_nonempty_mask_c02_index,
    (s32 (*)(Character *obj, u8 *drop, s32 n))select_single_mask_218_index_by_priority, NULL, NULL, NULL,
};

s16 D_0083A1F0[8] = {
    200, 200, 500, 300, 200, 400, 400, 300,
};
#endif

ItemIds6 D_0083A200 = {
    { 308, 307, 306, 301, 313, 314 },
};

#ifdef VERSION_F2
s16 D_0083A1F0[8] = {
    200, 200, 500, 300, 200, 400, 400, 300,
};
#endif

/* Whether the partner can take item: 1 it has room (Char_GetItemRoom, two for 0x20000 items),
   3 character 6 in her extra slots, 4 it combines (3) with one it has (in *at), 2 by using up an
   item of its own; 0 not. */
/* Whether the partner can take item: 1 when it has room, 3 when character 6's extra slots have room, 4 when it
   combines with a carried item (stored in *at), 2 when dropping one of its items would make room, 0 when it cannot.
   Both games. */
s32 classify_item_capacity_or_combine(DrawObjFull *obj, u8 item, u8 *at) {
    s32 need;
    s32 i;      /* match: declared before room; any later and the saved registers come out in another order */
    s32 room;
    s32 extra;
    u8 k;
    u8 *p;

    need = ItemSlot_TestFlags(item, 0x20000) != 0 ? 2 : 1;
    room = Char_GetItemRoom(obj);
    if (room >= need) {
        return 1;
    }
    if (obj->character == 6) {
        extra = count_category_special_bank_capacity_for_active_resource_content_candidate(obj, item);
        if (extra >= need) {
            return 3;
        }
    }
    k = find_single_carried_item_id_by_type(obj, gRoomItems[item].itemId);
    if ((s32)k > 0 && (s16)Item_GetCombineKind(item, k) == 3) {
        *at = k;
        return 4;
    }
    for (i = 0; i < 4; i++) {
        p = &obj->items[i];
        if (*p != 0 && ItemSlot_GetInfo(*p)[0x15] <= 0) {
            s32 n;

            n = ItemSlot_TestFlags(*p, 0x20000) != 0 ? 2 : 1;
            if (n + room >= need) {
                return 2;
            }
        }
    }
    if (obj->character == 6) {
        for (i = 0; i < 4; i++) {
            if (obj->items[i] != 0 && ItemSlot_GetInfo(obj->extraItems[i + 1])[0x15] <= 0) {
                s32 n;

                n = ItemSlot_TestFlags(obj->extraItems[i + 1], 0x20000) != 0 ? 2 : 1;
                if (n + extra >= need) {
                    return 2;
                }
            }
        }
    }
    return 0;
}

/* @bug: r is read by the rules loop even when classify_single_item_combine_or_consume (File 2: find_weapon_taking_ammo) never set it. */
/* match: only -O4 keeps this function's local array addresses as the original does. */
#pragma push
#pragma optimization_level 4
/* How many carried items the plan looks at. */
#ifdef NETFRONT_REGIONAL
#define CARRIED_ITEMS 8
#else
#define CARRIED_ITEMS 9
#endif

/* With no room for item: which of the partner's items to give up for it. Items it must keep
   (ItemSlot_GetInfo's byte 0x15) go into keep first; the rest fill the room left in the order its
   character's rules (D_00839D20, rule 0 the weakest weapon) pick. 1 nothing to give up, 2 give up
   *at, 0 leave item.
   Both games. */
s32 plan_single_inventory_keep_or_replace(DrawObjFull *obj, u8 item, u8 *at) {
    s32 ndrop = 0;
#ifdef VERSION_F2
    s32 done = 0;
#endif
    s32 n;
    s32 k;
    u8 drop[9];
    u8 keep[9];
    u8 best;
    s32 cost;
    s32 room;
    s32 count;
    s32 r;
    s32 j;
    s32 need = 0;
    s32 i;
    u8 rule;
    u8 v;
    u8 items[8];
    u8 worst;
    s32 want = item;
    u8 x;
#ifdef VERSION_F2
    u8 y;
    s32 next;
#endif
    s32 nkeep = 0;

    if (want == 0) {
        return 0;
    }
#ifdef VERSION_F2
    room = obj->character == 6 ? 8 : 4;
    count = flatten_single_actor_carried_item_ids(obj, items, CARRIED_ITEMS);
    memset(keep, 0, 9);
#else
    memset(drop, 0, 9);
    memset(keep, 0, 9);
    room = obj->character == 6 ? 8 : 4;
    count = flatten_single_actor_carried_item_ids(obj, items);
#endif
    for (i = 0; i < count; i++) {
        u8 *p = &items[i];

        if (*p != 0) {
            if (ItemSlot_GetInfo(*p)[0x15] > 0) {
                need += ItemSlot_TestFlags(keep[nkeep++] = *p, 0x20000) ? 2 : 1;
            } else {
                drop[ndrop++] = *p;
            }
        }
    }
#ifdef VERSION_F2
    x = 0;
    y = 0;
    if ((u16)gRoomItems[item].owner != 0 &&
        (gRoomItems[item].itemId >= 10000 || ItemSlot_GetInfo(item)[0x15] > 0)) {
        need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
    } else if ((s8)does_cure_help_partner(obj, item)) {
        need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
    } else {
        r = (s8)find_weapon_taking_ammo(obj, item, &x, &y);
        if (r == 2) {
            if (x != 0 && y != 0) {
                need += ItemSlot_TestFlags(keep[nkeep] = x, 0x20000) ? 2 : 1;
                next = nkeep + 1;
                nkeep += 2;
                need += ItemSlot_TestFlags(keep[next] = y, 0x20000) ? 2 : 1;
                if (want != y) {
                    drop[ndrop++] = item;
                }
                for (i = 0; i < ndrop; i++) {
                    if (drop[i] == x) {
                        for (j = i; j < ndrop; j++) {
                            drop[j] = drop[j + 1];
                        }
                        ndrop--;
                    } else if (drop[i] == y) {
                        for (j = i; j < ndrop; j++) {
                            drop[j] = drop[j + 1];
                        }
                        ndrop--;
                    }
                }
            }
        } else {
            drop[ndrop++] = item;
        }
    }
#else
    if ((u16)gRoomItems[item].owner != 0) {
        x = 0;
        if (ItemSlot_GetInfo(item)[0x15] > 0) {
            need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
        } else {
            r = (s8)classify_single_item_combine_or_consume(obj, item, &x);
            if (r != 0) {
                if (r == 2 && x != 0) {
                    for (i = 0; i < ndrop; i++) {
                        if (drop[i] == x) {
                            /* match: x read again through its address; a plain x reuses the copy
                               the compare keeps in a register (two instructions short). */
                            need += ItemSlot_TestFlags(keep[nkeep++] = *(u8 *)&x, 0x20000) ? 2 : 1;
                            for (; i < ndrop; i++) {
                                drop[i] = drop[i + 1];
                            }
                            ndrop--;
                            break;
                        }
                    }
                }
                need += ItemSlot_TestFlags(keep[nkeep++] = item, 0x20000) ? 2 : 1;
            } else {
                drop[ndrop++] = item;
            }
        }
    } else {
        drop[ndrop++] = item;
    }
#endif
    if (need > room && ndrop == 0) {
        best = 0;
        k = -1;
        for (j = 0; j < nkeep; j++) {
            if (keep[j] != 0) {
                v = get_single_inventory_priority_byte(obj, keep[j]);
                if (v >= best) {
                    best = v;
                    k = j;
                }
            }
        }
        if (k >= 0) {
            if (want == keep[k]) {
                return 0;
            }
            *at = keep[k];
            return 2;
        }
        return 0;
    }
    n = ndrop;
    for (j = 0; ndrop > 0; j++) {
        rule = j < 5 ? D_00839D20[obj->character][j] : 0;
        if (rule != 0) {
#ifdef VERSION_F2
            if (r == 2) {
                if (!(done & 1) && (rule == 1 || rule == 2)) {
                    done |= 1;
                    continue;
                }
                if (!(done & 2) && rule == 4) {
                    done |= 2;
                    continue;
                }
            }
#else
            if (r == 2 && (rule == 1 || rule == 2)) {
                r = 0;
                continue;
            }
#endif
            k = (s8)D_0083A1D0[rule - 1](obj, drop, n);
        } else {
            worst = 0xFF;
            k = -1;
            for (i = 0; i < n; i++) {
                if (drop[i] != 0) {
                    v = get_single_inventory_priority_byte(obj, drop[i]);
                    if (v < worst) {
                        worst = v;
                        k = i;
                    } else if (v == 0xFF && worst == 0xFF) {
                        worst = v;
                        k = i;
                    }
                }
            }
            if (k < 0) {
                break;
            }
        }
        if (k >= 0) {
            cost = ItemSlot_TestFlags(drop[k], 0x20000) ? 2 : 1;
#ifdef VERSION_F2
            if (nkeep < room && need + cost <= room) {
                need += cost;
                keep[nkeep++] = drop[k];
                ndrop--;
                drop[k] = 0;
            }
#else
            if (nkeep >= room || need + cost > room) {
                break;
            }
            need += cost;
            keep[nkeep++] = drop[k];
            ndrop--;
            drop[k] = 0;
#endif
        }
#ifdef VERSION_F2
        if (nkeep >= room && need >= room) {
            break;
        }
#endif
    }
    if (ndrop > 1) {
        return 0;
    }
    if (ndrop == 0) {
        return 1;
    }
    for (i = 0; i < n; i++) {
        if (drop[i] != 0) {
            if (want == drop[i]) {
                return 0;
            }
            *at = drop[i];
            return 2;
        }
    }
    return 0;
}

#pragma pop

/* match: the owner read as u16
   Both games. */
s8 select_single_inventory_from_region_list(DrawObjFull *obj, Zone **zones, s32 n, Zone **found, u8 *at) {
    s8 r = 0;
    u8 k;
    s32 i;
    Zone *z;
    ItemSlot *it;

#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 or its unk10BA 1, and asks can_partner_use_item_entry instead of the item's
                       info byte 0x16 */
    if (obj->flags & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 1) {
        return 0;
    }
#endif
    if (gOptionsRoom[0] != obj->room) {
        return 0;
    }
    *at = 0;
    for (i = 0; i < n; i++) {
        z = zones[i];
        if (z == NULL || z->kind != 0x80) {
            continue;
        }
        k = *(u8 *)&z->u;
        it = &gRoomItems[k];
        if (k == 0 || *(s8 *)it == 0 || *(u16 *)&it->owner != 0) {
            continue;
        }
        if (!test_resource_contact_actor_selector_and_expected_boolean_candidate(z, obj)) {
            continue;
        }
#ifdef VERSION_F2
        if (!(s8)can_partner_use_item_entry(obj, it)) {
            continue;
        }
#else
        if (*(u16 *)&it->owner == 0 && ItemSlot_GetInfo(k)[0x16] != 0) {
            continue;
        }
#endif
        if (!Item_CanTake(obj->kind, k)) {
            continue;
        }
        r = classify_item_capacity_or_combine(obj, k, at);
        if (r == 0) {
            continue;
        }
        *found = z;
        if (r == 2) {
            r = plan_single_inventory_keep_or_replace(obj, k, at);
        }
        break;
    }
    return r;
}

#ifndef VERSION_F2   /* File 2 has its own (Partner_TakeItem) */
/* Takes item into a free slot (Char_AddItem), or character 6's extra slots; with none free first
   gives up one of its own it need not keep (the last usable one). floor above 0 goes to
   ItemPlace_Take. 1 when taken.
   File 1 only. */
s32 Partner_TakeItem(DrawObjFull *obj, u8 item, s16 floor) {
    /* match: room and extra are kept as s32 and sign-extended again at each use. */
    s8 how = 0;
    s8 got;
    s32 room = (s16)Char_GetItemRoom(obj);
    u8 *q;
    u8 drop;
    s32 i;
    u8 *p;
    s32 extra = obj->character == 6 ? (s16)count_category_special_bank_capacity_for_active_resource_content_candidate(
            obj, item) : 0;
    s32 j;

    if ((s16)room + (s16)extra <= 0) {
        got = 0;
        drop = 0;
        for (i = 0; i < 4; i++) {
            p = &obj->items[i];
            if (*p != 0 && ItemSlot_GetInfo(*p)[0x15] <= 0 && get_single_inventory_priority_byte(obj, *p) > 0) {
                drop = *p;
                got = 1;
            }
        }
        if (obj->character == 6) {
            for (j = 0; j < 4; j++) {
                q = &(obj->extraItems + 1)[j];
                if (*q != 0 && ItemSlot_GetInfo(*q)[0x15] <= 0 && get_single_inventory_priority_byte(obj, *q) > 0) {
                    drop = *q;
                    got = 2;
                }
            }
        }
        if (got != 0 && !remove_actor_inventory_reference_and_detach_selected_instances_candidate(obj, drop)) {
            ItemSlot_UseUp(drop);
            how = got;
        }
    } else if ((s16)room > 0) {
        how = 1;
    } else if ((s16)extra > 0) {
        how = 2;
    }
    switch (how) {
    case 1:
        Char_AddItem(obj, item);
        break;
    case 2:
        Char_AddExtraItem(obj, item);
        break;
    default:
        return 0;
    }
    if (floor > 0) {
        ItemPlace_Take(floor);
    }
    return 1;
}
#endif

#ifndef VERSION_F2   /* File 2 asks this elsewhere (does_cure_help_partner, find_weapon_taking_ammo) */
typedef struct {
    s16 v[3];
} ItemIds3;
typedef struct {
    s16 v[10];
} ItemIds10s;
extern ItemIds6 D_0083A200;     /* by condition, in the order classify_single_item_combine_or_consume asks for */
extern ItemIds10s D_0083A210;
extern ItemIds3 D_0023B988;

/* Whether the partner wants item: for an item with flag 2, 2 (and *at) when it has a stack of it
   that isn't full; for flag 4 (a cure), 1 when it helps what ails it (bleeding, status 1, the
   virus level, or health under its character's share).
   File 1 only. */
s32 classify_single_item_combine_or_consume(DrawObjFull *obj, u8 item, u8 *at) {
    u8 slots[8];
    s32 i;
    u8 best;
    s16 count;
    s32 n;
    PartnerHeal *h;

    if (ItemSlot_TestFlags(item, 2)) {
        best = 0;
        count = -1;
        n = flatten_single_actor_carried_item_ids(obj, slots);
        for (i = 0; i < n; i++) {
            u8 *p = &slots[i];

            if (*p != 0 && (s16)Item_GetCombineKind(item, *p) == 2 && count < gRoomItems[*p].count) {
                count = gRoomItems[*p].count;
                best = *p;
            }
        }
        if (best == 0) {
            return 0;
        }
        if (count < (s16)ItemSlot_GetFullCount(best)) {
            *at = best;
            return 2;
        }
    } else if (ItemSlot_TestFlags(item, 4)) {
        if ((obj->status & 2) && gRoomItems[item].itemId == 0x137) {
            return 1;
        }
        if (obj->status & 1) {
            ItemIds6 cure = D_0083A200;

            for (i = 0; i < 6; i++) {
                if (gRoomItems[item].itemId == cure.v[D_0083A1B0[obj->character].flags & 1 ? 5 - i : i]) {
                    return 1;
                }
            }
        }
        if (!(obj->flags & 0x1000) && obj->virusHold1 == 0 && obj->virusHold2 == 0 && obj->virusHold3 == 0) {
            h = &D_0083A1B0[obj->character];
            if (!(Player_GetVirusPercent() < h->hp)) {
                ItemIds3 heal = D_0023B988;

                for (i = 0; i < 3; i++) {
                    if (gRoomItems[item].itemId == heal.v[h->flags & 2 ? 2 - i : i]) {
                        return 1;
                    }
                }
            }
        }
        if (100.0f * ((f32)obj->hp / (f32)obj->maxHp) <= D_0083A1B0[obj->character].pct) {
            ItemIds10s rest = D_0083A210;

            for (i = 0; i < 10; i++) {
                if (gRoomItems[item].itemId == rest.v[D_0083A1B0[obj->character].flags & 4 ? 9 - i : i]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
#else
/* File 2 splits classify_single_item_combine_or_consume in two: does_cure_help_partner the cures, find_weapon_taking_ammo the ammunition. */
typedef struct {
    s16 v[2];
} ItemIds2;
typedef struct {
    s16 v[10];
} ItemIds10s;
extern ItemIds6 D_0083A200;     /* by condition, in the order asked for */
extern ItemIds10s D_007EFF50;
extern ItemIds2 D_0024AB58;
s8 func_00584800(u8 slot);

/* 1 when a cure (item flag 4) helps what ails the partner (bleeding, status 1, the virus level, or health
   under its character's share).
   File 2 only. */
s32 does_cure_help_partner(DrawObjFull *obj, u8 item) {
    s32 i;
    PartnerHeal *h;

    if (ItemSlot_TestFlags(item, 4)) {
        if ((obj->status & 2) && gRoomItems[item].itemId == 0x137) {
            return 1;
        }
        if (obj->status & 1) {
            ItemIds6 cure = D_0083A200;

            for (i = 0; i < 6; i++) {
                if (gRoomItems[item].itemId == cure.v[D_0083A1B0[obj->character].flags & 1 ? 5 - i : i]) {
                    return 1;
                }
            }
        }
        if (!(obj->flags & 0x1000) && obj->virusHold1 == 0 && obj->virusHold2 == 0 && obj->virusHold3 == 0) {
            h = &D_0083A1B0[obj->character];
            if (!(Player_GetVirusPercent() < h->hp)) {
                ItemIds2 heal = D_0024AB58;

                for (i = 0; i < 2; i++) {
                    if (gRoomItems[item].itemId == heal.v[h->flags & 2 ? 1 - i : i]) {
                        return 1;
                    }
                }
            }
        }
        if (100.0f * ((f32)obj->hp / (f32)obj->maxHp) <= D_0083A1B0[obj->character].pct) {
            ItemIds10s rest = D_007EFF50;

            for (i = 0; i < 10; i++) {
                if (gRoomItems[item].itemId == rest.v[D_0083A1B0[obj->character].flags & 4 ? 9 - i : i]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* For ammunition (item flags 0xC02): when the weapon picked from what the partner holds takes it
   (Item_GetCombineKind 1, 7, 0xC or 0x16), 2 with the weapon in *ammo and the fullest such stack in *at.
   File 2 only. */
s32 find_weapon_taking_ammo(DrawObjFull *obj, u8 item, u8 *ammo, u8 *at) {
    u8 slots[8];
    s32 t;
    u8 best;
    u8 weapon;
    s32 i;
    s32 n;
    s16 count;

    if (ItemSlot_TestFlags(item, 0xC02)) {
        best = 0;
        n = flatten_single_actor_carried_item_ids(obj, slots, 8);
        weapon = slots[(s8)select_index_by_compat_priority(obj, slots, n)];
        if (weapon > 0) {
            t = func_00584800(weapon);
            count = -1;
            if (t > 0 && (gWeapons[t].flags & 0x10)) {
                slots[n] = item;
                for (i = 0; i < n + 1; i++) {
                    u8 *p = &slots[i];

                    switch ((s16)Item_GetCombineKind(weapon, *p)) {
                    case 1:
                    case 7:
                    case 0xC:
                    case 0x16:
                        if (count < gRoomItems[*p].count) {
                            count = gRoomItems[*p].count;
                            best = *p;
                        }
                        break;
                    }
                }
                if (best > 0) {
                    *ammo = weapon;
                    *at = best;
                    return 2;
                }
            }
        }
    }
    return 0;
}
#endif

/* File 1 only. */
static inline u16 U16Val(u16 v) { return v; }

/* The partner takes item (at 0) or combines it with at: from the floor or from the player who
   holds it (unkD92 says which, for the others online).
   File 1 only. */
/* match: the result is an s8 (callers cast it anyway), the owner is read through U16Val (a load before the item's other
   reads), and Log_EventRecordWithValues takes its second argument as u16. */
#ifdef VERSION_F2
#define LOG_WHO(o) ((u16)((((o)->character & 0xF) << 12) | ((o)->npcModel & 0xFFF)))
#else
#define LOG_WHO(o) ((o)->character)
#endif

s8 acquire_or_replace_single_inventory_item(DrawObjFull *obj, u8 item, u8 at) {
    s8 r = 0;
    u16 own = U16Val(gRoomItems[item].owner);
    DrawObjFull *p;
    u8 k;

    if (at == 0) {
        if ((s8)ItemSlot_PickUp(item, obj->kind) == 1) {
            Char_AddItem(obj, item);
            if (own != 0) {
                p = &gPlayers[own - 1];
                remove_actor_inventory_reference_and_detach_selected_instances_candidate(p, item);
                Char_TidyItems(p);
                if (is_locally_controlled_actor(p) == 1) {
                    D_0038968E[0]++;
                    Log_EventRecordWithValues(10, gRoomItems[item].itemId, LOG_WHO(obj));
                }
            }
            r = 1;
            obj->itemEvents |= 1;
            obj->itemA = item;
            obj->itemB = own;
        }
    } else {
        if (obj->handItem == at) {
            obj->handItem = 0;
            obj->weaponKind = 0;
        }
        ItemSlot_PutAway(at);
        if (own == 0) {
            if ((s8)exchange_world_and_owned_resource_metadata_candidate(item, at) == 1) {
                if (obj->character == 6) {
                    k = Char_GetItemPlace(obj, at);
                    remove_actor_inventory_reference_and_detach_selected_instances_candidate(obj, at);
                    if (k & 0x80) {
                        Char_AddExtraItem(obj, item);
                    } else {
                        Char_AddItem(obj, item);
                    }
                } else {
                    remove_actor_inventory_reference_and_detach_selected_instances_candidate(obj, at);
                    Char_AddItem(obj, item);
                }
                r = 1;
            }
        } else if ((s8)swap_owned_resource_contents_preserving_slot_ids_and_owners_candidate(item, at) == 1) {
            r = 1;
            obj->itemEvents |= 4;
            obj->itemA = item;
            obj->itemB = at;
            obj->itemHolder = own;
            if (is_locally_controlled_actor(&gPlayers[own - 1]) == 1) {
                D_0038968E[0]++;
                Log_EventRecordWithValues(10, gRoomItems[at].itemId, LOG_WHO(obj));
                D_00389690[0]++;
                Log_EventRecordWithValues(11, gRoomItems[item].itemId, LOG_WHO(obj));
            }
        }
    }
    return r;
}

/* The partner does what it picked up item for (how: 1 take it, 2 with at, 3, 4 ...), then the
   reservations go; single_inventory_refresh_main_thunk if it did.
   Both games. */
s32 execute_single_inventory_admission_result_candidate(DrawObjFull *obj, u8 item, u8 at, s8 how) {
    s32 r = 0;

#ifdef VERSION_F2   /* File 2: not with flag 0x2000000 */
    if (obj->flags & 0x2000000) {
        return 0;
    }
#endif
    if (item == 0) {
        return 0;
    }
    switch (how) {
    case 1:
        r = (s8)acquire_or_replace_single_inventory_item(obj, item, 0);
        break;
    case 2:
        r = (s8)acquire_or_replace_single_inventory_item(obj, item, at);
        break;
    case 3:
        r = (s8)acquire_char6_extra_item(obj, item, at);
        break;
    case 4:
        r = (s8)combine_item_with_partner(obj, item, at);
        break;
    }
    if (item != 0) {
        ItemSlot_Release(item, 0xFF);
    }
    if (at != 0) {
        ItemSlot_Release(at, 0xFF);
    }
    if ((s8)r != 0) {
#ifdef VERSION_F2
        Char_TidyItems(obj);
#else
        single_inventory_refresh_main_thunk(obj);
#endif
    }
    return r;
}

/* Whether the partner should load the weapon in hand (the ammunition find_compatible_partner_id finds into
   *at): with no enemy, or with few rounds left and its enemy out of D_0083A1F0's range.
 * Both games. */
s32 select_item_partner_action(DrawObjFull *obj, u8 *item, u8 *at) {
    s32 r = 0;
    u8 a;

#ifdef VERSION_F2
    if (obj->flags & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 8) {
        return 0;
    }
    if (*at != 0 && Item_GetCombineKind(obj->handItem, *at)) {
        *item = obj->handItem;
        return 1;
    }
#endif
    if ((u8)obj->dangerEnemy == 0xFF) {
        if (obj->handItem != 0) {
            a = find_compatible_partner_id(obj, obj->handItem);
            if (a != 0) {
                r = 1;
                *item = obj->handItem;
                *at = a;
            }
        }
    } else {
        if (obj->handItem == 0) {
            return 0;
        }
        a = find_compatible_partner_id(obj, obj->handItem);
        if (a != 0 && gRoomItems[obj->handItem].count <= D_0023B980[obj->character]) {
            if (!(gPlayerRelations[obj->kind][(u8)obj->dangerEnemy].dist <= D_0083A1F0[obj->character])) {
                *item = obj->handItem;
                r = 1;
                *at = a;
            }
        }
    }
    return r;
}

#ifdef VERSION_F2
s8 func_007E74C0(DrawObjFull *o, u8 item, u8 *out);
u8 pick_partner_item_for_request(DrawObjFull *o, u8 item, u8 *out);
s8 apply_owned_resource_effect_by_exact_template_mask_candidate(u8 slot, DrawObjFull *o);
void Char_TakeOutItem(DrawObjFull *obj, u8 slot);
s32 combine_inventory_pair(DrawObjFull *obj, u8 a, u8 b);

/* The partner's requests (inventoryEvents: 1..0x20), each taken once: 1 when one starts its thinking step
   (7, 8, 9 or 0x10); none while test_single_actor_busy_state.
   File 2 only. */
s32 service_inventory_event_mask(DrawObjFull *obj) {
    s32 busy = 0;
    u8 with = 0;
    u32 say = 0;
    Zone *found;

    if (test_single_actor_busy_state(obj)) {
        busy = 1;
    }
    if (busy) {
        obj->inventoryEvents = 0;
        return 0;
    }
    if (obj->inventoryEvents & 0x40) {
        obj->inventoryEvents &= ~0x40;
    } else {
        obj->itemPlace = 0;
    }
    if (obj->inventoryEvents & 0x20) {
        if (Char_GetItemPlace(obj, obj->f2_unk10B6) != 0xFF) {
            switch ((s8)func_007E74C0(obj, obj->f2_unk10B6, &with)) {
            case 0:
            default:
                obj->inventoryEvents &= ~0x20;
                say = 0xF;
                break;
            case 1:
                obj->inventoryEvents &= ~0x20;
                say = 0x89;
                break;
            case 2:
                obj->inventoryEvents |= 4;
                say = 0x89;
                obj->wantItem = obj->f2_unk10B6;
                break;
            case 3:
                obj->inventoryEvents = 8;
                say = 0x89;
                obj->wantItem = with;
                obj->itemPlace = obj->f2_unk10B6;
                break;
            case 4:
                obj->inventoryEvents &= ~0x20;
                say = 0x89;
                break;
            case 5:
                obj->inventoryEvents = 0x10;
                say = 0x89;
                obj->wantItem = obj->f2_unk10B6;
                break;
            case 6:
                obj->inventoryEvents = 0x6C;
                say = 0x89;
                obj->wantItem = with;
                obj->itemPlace = obj->f2_unk10B6;
                break;
            }
        }
        Partner_QueueAdLib(obj, say);
    }
    if (obj->inventoryEvents & 4) {
        obj->inventoryEvents &= ~4;
        if (!(obj->status & 8) && obj->act[0] == 1) {
            if (obj->inventoryEvents & 0x20) {
                obj->inventoryEvents &= ~0x20;
                obj->f2_unk10B8 = gOptions.halfRate ? (s32)((u16)random_number(1) % 0x708 + 0x1770) / 2
                                                    : (u16)random_number(1) % 0x708 + 0x1770;
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 8);
                return 1;
            }
            if (obj->f2_unk10B8 == 0 && (s8)select_single_current_inventory_item(obj, &obj->wantItem)) {
                obj->inventoryEvents &= ~0x20;
                set_single_actor_goal_and_clear_nested_state_candidate(obj, 8);
                return 1;
            }
        }
    }
    if (obj->inventoryEvents & 8) {
        obj->inventoryEvents &= ~8;
        if (!(obj->status & 8) && obj->act[0] == 1 && (s8)select_item_partner_action(obj, &obj->wantItem,
                &obj->itemPlace)) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 9);
            return 1;
        }
    }
    if (obj->inventoryEvents & 1) {
        obj->inventoryEvents &= ~1;
        if (!(obj->status & 8) && obj->act[0] == 1) {
            if (obj->unk105B == 0) {
                obj->itemFound = select_single_inventory_from_region_list(obj, D_0084E0A0, D_0023C264, &found,
                        &obj->itemPlace);
                if (obj->itemFound) {
                    obj->wantItem = found->u.id;
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 7);
                    return 1;
                }
            } else {
                select_nearby_unclaimed_room_record(obj);
                if (obj->itemFound) {
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 7);
                    return 1;
                }
            }
        }
    }
    if (obj->inventoryEvents & 2) {
        obj->inventoryEvents &= ~2;
        if (obj->act[0] == 1) {
            service_inventory_auto_actions(obj);
        }
    }
    if (obj->inventoryEvents & 0x10) {
        obj->inventoryEvents &= ~0x10;
        if (!(obj->status & 8) && obj->act[0] == 1) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 0x10);
            return 1;
        }
    }
    return 0;
}
#else
/* The partner's requests (0x1096: 1 pick up an item, 2 ..., 4, 8 items), each taken once: 1 when
   one starts its thinking step (7, 8, 9); none while test_single_actor_busy_state.
   File 1 only. */
s32 service_inventory_event_mask(DrawObjFull *obj) {
    s32 busy = 0;
    Zone *found;

    if (test_single_actor_busy_state(obj)) {
        busy = 1;
    }
    if (busy) {
        obj->inventoryEvents = 0;
        return 0;
    }
    if (obj->inventoryEvents & 1) {
        obj->inventoryEvents &= ~1;
        if (!(obj->status & 8) && obj->act[0] == 1) {
            if (obj->unk105B == 0) {
                obj->itemFound = select_single_inventory_from_region_list(obj, D_0084E0A0, D_0023C264, &found,
                        &obj->itemPlace);
                if (obj->itemFound) {
                    obj->wantItem = found->u.id;
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 7);
                    return 1;
                }
            } else {
                select_nearby_unclaimed_room_record(obj);
                if (obj->itemFound) {
                    set_single_actor_goal_and_clear_nested_state_candidate(obj, 7);
                    return 1;
                }
            }
        }
    }
    if (obj->inventoryEvents & 2) {
        obj->inventoryEvents &= ~2;
        if (obj->act[0] == 1) {
            service_inventory_auto_actions(obj);
        }
    }
    if (obj->inventoryEvents & 4) {
        obj->inventoryEvents &= ~4;
        if (!(obj->status & 8) && obj->act[0] == 1 && (s8)select_single_current_inventory_item(obj,
                (u8 *)&obj->wantItem)) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 8);
            return 1;
        }
    }
    if (obj->inventoryEvents & 8) {
        obj->inventoryEvents &= ~8;
        if (!(obj->status & 8) && obj->act[0] == 1 && (s8)select_item_partner_action(obj, (u8 *)&obj->wantItem,
                &obj->itemPlace)) {
            set_single_actor_goal_and_clear_nested_state_candidate(obj, 9);
            return 1;
        }
    }
    return 0;
}
#endif

/* Thinking step 0 (idle): on first entry set_single_actor_action_and_clear_substates 4; when it isn't moving, service_inventory_event_mask
   on unk1096 (1 if that acted), else back to step 0.
   Both games. */
s32 run_single_actor_goal_seven_action_four(DrawObjFull *obj) {
    if (obj->thinkStep[0] == 0) {
        obj->thinkStep[0]++;
        set_single_actor_action_and_clear_substates(obj, 4);
    }
    if (obj->aiStep == 0) {
#ifdef VERSION_F2
        Partner_QueueAdLib(obj, 0x10);
#endif
        if (obj->inventoryEvents != 0 && service_inventory_event_mask(obj) != 0) {
            return 1;
        }
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* The same with set_single_actor_action_and_clear_substates 5.
   Both games. */
s32 run_single_actor_goal_eight_action_five(DrawObjFull *obj) {
    if (obj->thinkStep[0] == 0) {
        obj->thinkStep[0]++;
        set_single_actor_action_and_clear_substates(obj, 5);
    }
    if (obj->aiStep == 0) {
        if (obj->inventoryEvents != 0 && service_inventory_event_mask(obj) != 0) {
            return 1;
        }
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* The same with set_single_actor_action_and_clear_substates 6.
   Both games. */
s32 run_single_actor_goal_nine_action_six(DrawObjFull *obj) {
    if (obj->thinkStep[0] == 0) {
        obj->thinkStep[0]++;
        set_single_actor_action_and_clear_substates(obj, 6);
    }
    if (obj->aiStep == 0) {
#ifdef VERSION_F2
        Partner_QueueAdLib(obj, 0x11);
#endif
        if (obj->inventoryEvents != 0 && service_inventory_event_mask(obj) != 0) {
            return 1;
        }
        set_single_actor_goal_and_clear_nested_state_candidate(obj, 0);
    }
    return 0;
}

/* Thinking step: (0) until Char_StartPickUp says no for item unk1090 (then step 0), and on to 1 at
   motion 9; (1) step 0 once out of motion 9; each frame apply_actor_steering_flags.
   Both games. */
void run_single_actor_request_669340(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        if (Char_StartPickUp(obj, obj->wantItem) != 0) {
            set_single_actor_action_and_clear_substates(obj, 0);
            return;
        }
        if (obj->motionKind == 9) {
            obj->moveSubStep[0]++;
        }
        break;
    case 1:
        if (obj->motionKind != 9) {
            set_single_actor_action_and_clear_substates(obj, 0);
        }
        break;
    }
    apply_actor_steering_flags(obj, -1);
}

/* Moving step: execute_single_inventory_admission_result_candidate with the found item, then step 0.
   Both games. */
void run_single_off_room_request_824120(DrawObjFull *obj) {
    switch (obj->moveSubStep[0]) {
    case 0:
        obj->moveSubStep[0]++;
        execute_single_inventory_admission_result_candidate(obj, obj->wantItem, obj->itemPlace, obj->itemFound);
        break;
    case 1:
        set_single_actor_action_and_clear_substates(obj, 0);
        break;
    }
}

/* Looks for a free item of the room lying where the partner stands (within 50 across, from 20 above
   the item's height to 180 below it) and notes it with where it is.
   Both games. */
void select_nearby_unclaimed_room_record(DrawObjFull *obj) {
    Vec3 pos;
    Vec3 stand;
    Vec3 at;
    f32 dy;
    s32 i;
    ItemSlot *s = gRoomItems;

    copy_single_room_node_xyz(&pos.x, obj->room, obj->waitPlace);
    stand = pos;
    stand.y = 0;
    obj->itemFound = 0;
    for (i = 0; i < 256; i++, s++) {
        if (s->active != 0 && (u8)s->room == obj->room && (s->flags & 1) && (u16)s->owner == 0) {
            at = *(Vec3 *)s->pos;
            at.y = 0;
            if (flvecCalcDistance(&stand.x, &at.x) <= 50.0f) {
                dy = 20.0f + (pos.y - s->pos[1]);
                if (dy <= 200.0f && dy >= 0.0f) {
                    obj->wantItem = s->index;
                    obj->itemFound = admit_single_inventory_item(obj, (u8)obj->wantItem, &obj->itemPlace);
                    break;
                }
            }
        }
    }
}

/* Whether the partner can take room item `item` (ours or free, in reach of Item_CanTake): classify_item_capacity_or_combine's
   result (2: then plan_single_inventory_keep_or_replace's); at gets where it goes.
   Both games. */
s32 admit_single_inventory_item(DrawObjFull *obj, u8 item, u8 *at) {
    ItemSlot *it;
    s32 r;

    *at = 0;
#ifdef VERSION_F2
    if (obj->flags & 0x2000000) {
        return 0;
    }
    if (obj->f2_unk10BA & 1) {
        return 0;
    }
#endif
    if (item == 0) {
        return 0;
    }
    it = &gRoomItems[item];
    if (!it->active || !(it->flags & 1)) {
        return 0;
    }
    if ((u16)it->owner == 0) {
        if ((u8)it->room != (u8)obj->room) {
            return 0;
        }
        if (((u8 *)ItemSlot_GetInfo(item))[0x16] != 0) {
            return 0;
        }
    } else if (obj->room != gOptions.room) {
        return 0;
    }
    if (!Item_CanTake(obj->kind, item)) {
        return 0;
    }
    r = (s8)classify_item_capacity_or_combine(obj, item, at);
    if (r != 0 && r == 2) {
        r = (s8)plan_single_inventory_keep_or_replace(obj, item, at);
    }
    return r;
}

/* The one with two hands for items (unkB98 6) takes item into its second set; its owner (if any) gives it up.
   Both games. */
s32 acquire_char6_extra_item(DrawObjFull *obj, u8 item, u8 at) {
    s32 r = 0;
    u16 own;
    DrawObjFull *p;
    s32 kind;

    if (obj->character != 6) {
        return 0;
    }
    own = gRoomItems[item].owner;
    /* match: the character kind is read into a local before the call, and `own` is reused for unkB98 in the last
       call; without them the two argument loads of that call are scheduled the other way round. */
    kind = obj->kind;
    if ((s8)ItemSlot_PickUp(item, kind) == 1) {
        Char_AddExtraItem(obj, item);
        if (own != 0) {
            p = &gPlayers[own - 1];
            remove_actor_inventory_reference_and_detach_selected_instances_candidate(p, item);
            Char_TidyItems(p);
            obj->itemEvents |= 1;
            obj->itemA = item;
            obj->itemB = own;
            if (is_locally_controlled_actor(p) == 1) {
                D_0038968E[0]++;
#ifdef VERSION_F2   /* File 2 notes the character and model */
                Log_EventRecordWithValues(10, gRoomItems[item].itemId,
                        (u16)((obj->character & 0xF) << 12 | (obj->npcModel
                        & 0xFFF)));
#else
                own = obj->character;
                Log_EventRecordWithValues(10, gRoomItems[item].itemId, own);
#endif
            }
        }
        r = 1;
    }
    return r;
}

#ifdef VERSION_F2
/* What the partner does with its item when the player asks about it: 0 nothing, 1 it used or combined it itself, 2 it
   takes it in hand, 3 or 6 it combines it with *out (3 when that one is in hand), 4 for an item with flag 0x10, 5 it
   used one of the scenario's own items (ids 0xA0, 0x2B02, 0x2CF4).
   File 2 only. */
s8 func_007E74C0(DrawObjFull *o, u8 item, u8 *out) {
    s8 r = 0;
    s8 found = 0;
    u8 pick = 0;
    u8 slots[8];
    s16 count;
    u16 id;
    s32 n;
    s32 i;
    s16 kind;
    s16 best;
    s16 best2;
    s16 low;
    s16 low2;

    if (o->flags & 0x2000000) {
        return 0;
    }
    if (o->unk10BA & 0x80) {
        return 0;
    }
    if (item == 0) {
        return 0;
    }
    count = gRoomItems[item].count;
    id = gRoomItems[item].itemId;
    if (ItemSlot_TestFlags(item, 2)) {
        ItemSlot *e;
        u8 *p;

        best = -1;
        best2 = -1;
        n = flatten_single_actor_carried_item_ids(o, slots, 8);
        for (i = 0; i < n; i++) {
            if (slots[i] != 0 && slots[i] != item) {
                p = &slots[i];      /* match: set once the slot is known to hold another item */
                e = &gRoomItems[*p];
                if (e != NULL && e->active != 0 && ItemSlot_TestFlags(*p, 0xC01)) {
                    if (e->count < (s16)ItemSlot_GetFullCount(*p)) {
                        kind = Item_GetCombineKind(item, *p);
                        if ((kind == 2 || kind == 0x17) && e->count > best) {
                            *out = *p;
                            best = e->count;
                            if (o->handItem != *p) {
                                r = 6;
                            } else {
                                r = 3;
                            }
                            found = 1;
                        } else if (found == 0 && kind == 0xE && best2 < e->count) {
                            best2 = e->count;
                            r = 1;
                            pick = *p;
                        }
                    }
                }
            }
        }
        if (r == 1) {
            combine_inventory_pair(o, item, pick);
        }
    } else if (ItemSlot_TestFlags(item, 0xC00)) {
        u8 *p;
        ItemSlot *e;

        low = 0x100;
        low2 = 0x100;
        n = flatten_single_actor_carried_item_ids(o, slots, 8);
        for (i = 0; i < n; i++) {
            p = &slots[i];
            if (*p != 0 && *p != item) {
                e = &gRoomItems[*p];
                if (e != NULL && e->active != 0 && ItemSlot_TestFlags(*p, 3)) {
                    kind = Item_GetCombineKind(item, *p);
                    if (kind == 0xD && count < (s16)ItemSlot_GetFullCount(item) && e->count < low) {
                        r = 1;
                        low = e->count;
                        found = 1;
                        pick = *p;
                    } else if (found == 0 && kind == 0xB && e->count < low2) {
                        *out = *p;
                        low2 = e->count;
                        if (o->handItem != *p) {
                            r = 6;
                        } else {
                            r = 3;
                        }
                    }
                }
            }
        }
        if (r == 1) {
            combine_inventory_pair(o, item, pick);
        }
    } else if (id == 0x2CF4 || id == 0x2B02 || id == 0xA0) {
        if (id == 0x2CF4 && !(((u32 *)D_0048AC10.unk0)[(o->room + 0x40) >> 5] & (1 << ((o->room + 0x40) & 0x1F)))) {
            return 0;
        }
        if (apply_owned_resource_effect_by_exact_template_mask_candidate(item, o) == 2) {
            r = 5;
            Char_TakeOutItem(o, item);
        }
    } else if ((u32)(id - 0x136) <= 1 || id == 0x13A || id == 0x13C) {
        if ((u8)pick_partner_item_for_request(o, item, &pick) == 0) {
            switch (apply_owned_resource_effect_by_exact_template_mask_candidate(item, o)) {
            case 1:
            case 3:
                r = 1;
                break;
            case 2:
                r = 1;
                Char_TakeOutItem(o, item);
                break;
            }
        } else {
            *out = pick;
            if (o->handItem != pick) {
                r = 6;
            } else {
                r = 3;
            }
        }
    } else if ((s8)func_00584800(item) == 0 || id == 0x135 || id == 0x1C2) {
        switch (apply_owned_resource_effect_by_exact_template_mask_candidate(item, o)) {
        case 1:
        case 3:
            r = 1;
            break;
        case 2:
            r = 1;
            Char_TakeOutItem(o, item);
            break;
        }
    } else if (ItemSlot_TestFlags(item, 1) && count > 0) {
        if (id == 0x13) {
            return 0;
        }
        if (id == 0x6C) {
            return 0;
        }
        if (o->handItem != item) {
            r = 2;
        }
    } else if (ItemSlot_TestFlags(item, 0x10)) {
        r = 4;
    }
    Char_TidyItems(o);
    return r;
}
#endif

#ifndef VERSION_F2
ItemIds10s D_0083A210 = {
    { 308, 309, 305, 315, 304, 307, 303, 306, 300, 310 },
};
#endif
