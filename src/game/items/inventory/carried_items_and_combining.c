// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > items > inventory > carried_items_and_combining.c */
/* GAME.BIN: the items a character carries: taking one out of play, using it up, picking it up and showing it in hand,
   and combining two of them (mixing): topping up or merging stacks, turning one item into another, and the herb case's
   charges. Item_Combine is where a combination starts; Item_FindCombine says which way two items combine. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "item_bank_step.h"
#include "model.h"
#include "gamedecl.h"

typedef struct {
    s16 with;           /* the other item's id */
    s16 arg;
    s16 kind;           /* how they combine (Item_Combine) */
} ItemCombo;
extern u8 gItemCombos[0x300];
extern u32 D_0023BE14;

extern DrawObjFull gPlayers[];

void *memset(void *p, s32 c, u32 n);
s32 Zone_Free();

void ItemSlot_RemoveObj(u8 i);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 a);
s16 ItemSlot_GetFullCount(u8 i);
static ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
s8 merge_matching_owned_pair_unless_either_at_capacity_candidate(ItemSlot *a, ItemSlot *b);
s8 swap_pair_quantities(ItemSlot *a, ItemSlot *b);
s8 fill_first_quantity(ItemSlot *a, ItemSlot *b);
void ItemSlot_ChangeItem(u8 slot, s32 id);
s8 replace_first_content_and_redistribute_pair_quantities_candidate(ItemSlot *a, ItemSlot *b, s16 arg);
s8 replace_target_content(ItemSlot *a, ItemSlot *b, s16 arg);
s32 apply_owner_bank199_recipe_and_destroy_second_candidate(ItemSlot *a, ItemSlot *b, s32 arg);
s8 consume_type19a_quantity(ItemSlot *a, ItemSlot *b, s16 arg);
s8 replace_pair_content_with_reverse_type14_followup_candidate(ItemSlot *a, ItemSlot *b, s16 arg);
s16 classify_owner_inventory_199_special_resource_recipe_candidate(ItemSlot *a, ItemSlot *b, s16 *arg);
void record_local_actor_resource_recipe(s16 kind, s16 arg, s16 x, DrawObjFull *o);
s8 Item_Combine(u8 ia, u8 ib);
void queue_actor_weapon_sound_bank(DrawObjFull *o);
#ifdef VERSION_F2
void func_1DABC0(DrawObjFull *o);
#endif
void ItemSlot_Remove(u8 i);
void ItemSlot_SetItem(ItemSlot *e, s16 id);
s32 ItemObj_Free(ItemObj *o);
ItemObj *ItemObj_New(s32 id, s32 a);

/* Removes item slot i's thing and pick-up area.
   Both games. */
void ItemSlot_RemoveObj(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        if (e->obj != NULL) {
            ItemObj_Free(e->obj);
            e->obj = NULL;
        }
        if (e->proxy != 0) {
            Zone_Free(e->proxy);
            e->proxy = 0;
        }
    }
}

/* Takes item slot i out of play: ItemSlot_RemoveObj, and flag 0x20000 cleared.
   Both games. */
void ItemSlot_PutAway(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        ItemSlot_RemoveObj(i);
        e->flags &= ~0x20000;
    }
}
void ItemSlot_Free(u8 i);
s32 Item_CanTake(u16 who, u8 item);

/* Combine kind: b's count tops up a's stack; 1, or 3 when b is used up (0: a is full already).
   Both games. */
s8 Combine_TopUp(ItemSlot *a, ItemSlot *b) {
    s8 r = 0;
    s16 max;
    s16 n;

    if (b->count <= 0) {
        return 0;
    }
    max = ItemSlot_TypeInfo(a)->max;
    if (a->count < max) {
        n = a->count + b->count;
        if (max < n) {
            a->count = max;
            n -= max;
        } else {
            a->count = n;
            n = 0;
        }
        b->count = n;
        r = 1;
        if (b->count <= 0) {
            ItemSlot_UseUp(b->index);
            r = 3;
        }
    }
    return r;
}
#ifdef VERSION_F2
/* Combine kind (File 2 only): b adds 8 to a's stack, up to a full one, and is used up (3); 0 when a is full already.
   File 2 only. */
s32 func_00587F40(ItemSlot *a, ItemSlot *b) {
    s32 r = 0;
    s16 max = ItemSlot_TypeInfo(a)->max;

    if (a->count < max) {
        a->count += 8;
        if (max < a->count) {
            a->count = max;
        }
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}
extern u16 gRoomItemId[];

/* Takes the item in slot i out of the room when it is one of the three single-use ids (0x2CF7, 0x2B01, 0xA1).
   File 2 only. */
void func_0058A890(u16 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0 && (gRoomItemId[i * 0x1E] == 0x2CF7 || gRoomItemId[i * 0x1E] == 0x2B01 || gRoomItemId[i * 0x1E] == 0xA1)) {
        ItemSlot_RemoveObj((u8)i);
        ItemSlot_Free((u8)i);
    }
}
#endif

/* Combine kind: a becomes item arg, b is used up (3).
   Both games. */
s8 Combine_ChangeUseUp(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if ((s16)arg >= 0) {
        ItemSlot_ChangeItem(a->index, arg);
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}

/* Combine kind: a becomes item arg, b stays (1).
   File 1 only. */
s8 Combine_ChangeKeep(ItemSlot *a, ItemSlot *b, s32 arg) {
    s8 r = 0;

    if ((s16)arg >= 0) {
        ItemSlot_ChangeItem(a->index, arg);
        r = 1;
    }
    return r;
}

/* NOT USED BY FILE 2: its own is in game/items/inventory/inventory_13_f2.c. */
/* How items a and b combine (and its arg): character 4 carrying both has her own ways for some
   (classify_owner_inventory_199_special_resource_recipe_candidate); else a's entries in gItemCombos. 0: they don't.
   File 1 only. */
s16 Item_FindCombine(ItemSlot *a, ItemSlot *b, s16 *arg) {
    s16 kind = 0;
    s16 *info;
    s32 first;
    ItemCombo *c;
    s32 i;
    s32 n;

    if (a == NULL || b == NULL) {
        return 0;
    }
    if (a == b) {
        return 0;
    }
    if ((u16)a->owner < 5 && (u16)b->owner < 5 && gPlayers[(u16)a->owner - 1].character == 4 &&
        gPlayers[(u16)b->owner - 1].character == 4) {
        switch (a->itemId) {
        case 0x1C:
        case 0x66:
        case 0x67:
        case 0x6A:
        case 0x6F:
        case 0x76:
        case 0x1C2:
        case 0x1C7:
            kind = classify_owner_inventory_199_special_resource_recipe_candidate(a, b, arg);
            if (kind != 0) {
                return kind;
            }
            break;
        }
    }
    first = ItemSlot_TypeInfo(a)->combo;
    n = ItemSlot_TypeInfo(a)->combos;
    if (first < 0 || n <= 0) {
        return 0;
    }
    for (i = 0, c = (ItemCombo *)((s16 *)gItemCombos + first); i < n; i++, c++) {
        if (b->itemId == c->with) {
            *arg = c->arg;
            kind = c->kind;
            break;
        }
    }
    return kind;
}

/* Spends one of the herb case's charges (item 0x199) in the owner's inventory, turns a into item arg and uses b up;
   3 when it did. Item 0x1D keeps the count of whichever of the two was item 0x1C.
   File 1 only. */
s32 apply_owner_bank199_recipe_and_destroy_second_candidate(ItemSlot *a, ItemSlot *b, s32 arg) {
    s32 r = 0;
    s16 count = 1;
    s32 i;
    DrawObjFull *o;
    s16 k;

    if (a->owner > 4) {
        return r;
    }
    k = arg;
    if (k >= 0) {
        o = &gPlayers[a->owner - 1];
        for (i = 0; i < 32; i++) {
            u8 n = o->extraItems[i];

            if (n != 0) {
                ItemSlot *s = &gRoomItems[n];

                if (s->active != 0 && s->itemId == 0x199 && s->count > 0) {
                    s->count--;
                    if (s->count <= 0) {
                        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, o->extraItems[i]);
                        ItemSlot_UseUp(o->extraItems[i]);
                    }
                    break;
                }
            }
        }
        if (k == 0x1D) {
            if (a->itemId == 0x1C) {
                count = a->count;
            } else {
                count = b->count;
            }
        }
        ItemSlot_ChangeItem(a->index, arg);
        if (k == 0x1D) {
            a->count = count;
        }
        ItemSlot_UseUp(b->index);
        r = 3;
    }
    return r;
}

/* How item slots ia and ib combine (Item_FindCombine); 0 when either is empty.
   Both games. */
s16 Item_GetCombineKind(u8 ia, u8 ib) {
    ItemSlot *a = &gRoomItems[ia];
    ItemSlot *b = &gRoomItems[ib];
    s16 arg;

    if (a->active == 0 || b->active == 0) {
        return 0;
    }
    return Item_FindCombine(a, b, &arg);
}
/* Combines item slots ia and ib (both carried): Item_FindCombine says how, each way its function;
   0 nothing, 2 ia used up, 3 ib used up (as the combining functions say it).
   File 1 only. */
#ifndef VERSION_F2   /* File 2 still lacks names for three of the functions it calls */
s8 Item_Combine(u8 ia, u8 ib) {
    s8 r = 0;
    s16 kind;
    s16 x = 0;
    s16 arg;
    ItemSlot *a = &gRoomItems[ia];
    ItemSlot *b = &gRoomItems[ib];

    if (*(s8 *)a == 0 || *(s8 *)b == 0) {
        return 0;
    }
    if (a->owner != 0 && b->owner != 0) {
        kind = Item_FindCombine(a, b, &arg);
        switch ((u8)kind) {
        case 1:
            r = Combine_TopUp(a, b);
            break;
        case 2:
            r = Combine_TopUp(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 3:
            r = merge_matching_owned_pair_unless_either_at_capacity_candidate(a, b);
            break;
        case 4:
            r = Combine_ChangeUseUp(a, b, arg);
            break;
        case 5:
            r = Combine_ChangeUseUp(a, b, arg);
            break;
        case 6:
            r = Combine_ChangeUseUp(b, a, arg);
            if (r == 3) {
                r = 2;
            }
            break;
        case 7:
            r = replace_first_content_and_redistribute_pair_quantities_candidate(a, b, arg);
            break;
        case 8:
            r = replace_first_content_and_redistribute_pair_quantities_candidate(b, a, arg);
            if (r == 3) {
                r = 2;
            }
            break;
        case 9:
            r = Combine_ChangeKeep(a, b, arg);
            break;
        case 10:
            r = Combine_ChangeKeep(b, a, arg);
            break;
        case 11:
            r = swap_pair_quantities(a, b);
            break;
        case 12:
            r = swap_pair_quantities(b, a);
            break;
        case 13:
            r = fill_first_quantity(a, b);
            break;
        case 14:
            r = fill_first_quantity(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        case 15:
            x = b->itemId;
            r = replace_target_content(a, b, arg);
            break;
        case 16:
            x = a->itemId;
            r = replace_target_content(b, a, arg);
            break;
        case 17:
            r = apply_owner_bank199_recipe_and_destroy_second_candidate(a, b, arg);
            break;
        case 18:
            r = consume_type19a_quantity(a, b, arg);
            break;
        case 19:
            r = consume_type19a_quantity(b, a, arg);
            if (r == 2) {
                r = 3;
            }
            break;
        case 20:
            r = replace_pair_content_with_reverse_type14_followup_candidate(a, b, arg);
            break;
        case 22:
            r = Combine_TopUp(a, b);
            break;
        case 23:
            r = Combine_TopUp(b, a);
            if (r == 3) {
                r = 2;
            }
            break;
        }
        if (r != 0) {
            DrawObjFull *o;

            if (*(s8 *)a != 0) {
                o = &gPlayers[a->owner - 1];
            } else {
                o = &gPlayers[b->owner - 1];
            }
            record_local_actor_resource_recipe(kind, arg, x, o);
        }
    }
    return r;
}
#endif

/* Uses up the carried item in slot i (ItemSlot_RemoveObj, and its thing).
   Both games. */
void ItemSlot_UseUp(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0 && (u16)e->owner != 0) {
        ItemSlot_RemoveObj(i);
        ItemSlot_Free(e->index);
    }
}

/* Shows the carried item in slot i in its holder's hand (its thing, flag 0x20000); the thing.
   Both games. */
ItemObj *ItemSlot_ShowInHand(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return NULL;
    }
    if (!((u16)e->owner > 0)) {
        return NULL;
    }
    ItemSlot_RemoveObj(i);
    e->flags |= 0x20000;
    e->obj = ItemObj_New(e->itemId, 0);
    if (e->obj != NULL) {
        ((ItemObj *)e->obj)->flags = e->flags;
        ((ItemObj *)e->obj)->index = i;
    }
    if (ItemSlot_TypeInfo(e)->flags & 1) {
        if ((u16)e->owner <= D_0023BE14) {
#ifdef VERSION_F2
            func_1DABC0(&gPlayers[(u16)e->owner - 1]);
#else
            queue_actor_weapon_sound_bank(&gPlayers[(u16)e->owner - 1]);
#endif
        }
    }
    return e->obj;
}

/* Player who picks up the item in slot i: 2 if Item_CanTake says no; else it's carried (its
   thing and collision go), 1.
   Both games. */
s8 ItemSlot_PickUp(u8 i, u16 who) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active == 0) {
        return 0;
    }
    e->flags |= 1;
    if (Item_CanTake(who, i) == 0) {
        return 2;
    }
    e->owner = who + 1;
    e->inRoom = 0;
    e->flags |= 0x800;
    e->flags &= ~0x400;
    e->unk2C = ItemSlot_TypeInfo(e)->unkC + 2;
    if (e->obj != NULL) {
        ItemObj_Free(e->obj);
        e->obj = NULL;
    }
    if (e->proxy != 0) {
        Zone_Free(e->proxy);
        e->proxy = 0;
    }
    return 1;
}

/* Removes item slot i: an owned one through ItemSlot_UseUp; else frees its room object and
   unk20 and clears the slot.
   Both games. */
void ItemSlot_Remove(u8 i) {
    ItemSlot *e = &gRoomItems[i];

    if (e->active != 0) {
        if ((u16)e->owner != 0) {
            ItemSlot_UseUp(i);
        } else {
            if (e->obj != NULL) {
                ItemObj_Free(e->obj);
                e->obj = NULL;
            }
            if (e->proxy != 0) {
                Zone_Free(e->proxy);
                e->proxy = 0;
            }
            ItemSlot_Free(e->index);
        }
    }
}

/* Combine kind: two stacks of one item become one (a filled first, the rest left in b); 1, or
   2 when b is emptied and removed. 0 for different items.
   Both games. */
s8 Combine_MergeStacks(ItemSlot *a, ItemSlot *b) {
    s8 r = 0;
    s16 n;
    s16 max;

    if (a->itemId == b->itemId) {
        n = a->count + b->count;
        max = ItemSlot_TypeInfo(a)->max;
        if (max < n) {
            a->count = max;
            b->count = n - max;
        } else {
            a->count = n;
            b->count = 0;
        }
        r = 1;
        if (b->count <= 0) {
            ItemSlot_Remove(b->index);
            r = 2;
        }
    }
    return r;
}

/* Combine kind: a becomes item arg and b is removed (2).
   Both games. */
s8 Combine_ChangeRemove(ItemSlot *a, ItemSlot *b, s16 arg) {
    s8 r = 0;

    if (arg >= 0) {
        ItemSlot_SetItem(a, arg);
        ItemSlot_Remove(b->index);
        r = 2;
    }
    return r;
}
void func_005AE8E0(ItemObj *o);

s32 is_locally_controlled_actor(DrawObjFull *o);
void trigger_scenario_event(s32 op);
void route_resource_operation_state_message_candidate(u16 a, u8 b, u8 c);
void ItemSlot_UseOne(DrawObjFull *o, s32 slot);
s32 remove_compact_and_destroy_actor_resource_candidate(DrawObjFull *o, s32 slot);

/* Slot e's item type (the empty one, gItemInfo[0x80], for none). It is static and defined here, after every
   function of the file that sits below it in the original, so the compiler knows which registers it leaves alone
   in the functions below (the original keeps arguments in a2/a3 across calls to it).
   Both games. */
static ItemInfo *ItemSlot_TypeInfo(ItemSlot *e) {
    if (e == NULL || e->active == 0) {
        return &gItemInfo[0x80];
    }
    if (e->type == 0xFF) {
        return &gItemInfo[0x80];
    }
    return &gItemInfo[e->type];
}

/* Uses one of the item the actor holds in its four hand slots when the item can be used up, and tells the others.
   Both games. */
void consume_matching_primary_inventory(DrawObjFull *o, u16 item) {
    s32 i;
    ItemSlot *it;
    u8 id;

    if (o == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        id = ((u8 *)o)[CHR_VER(0xC84, 0xC94) + i];
        if (id != 0) {
            it = &gRoomItems[id];
            if (it->itemId == item && (ItemSlot_TypeInfo(it)->flags & 0x200) != 0) {
                if (is_locally_controlled_actor(o) == 1) {
                    trigger_scenario_event(it->itemId);
                }
                if ((ItemSlot_TypeInfo(it)->flags & 0x40000) == 0) {
                    return;
                }
                route_resource_operation_state_message_candidate(it->index, ((u8 *)o)[3], 0);
                ItemSlot_UseOne(o, it->index);
                break;
            }
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/items/inventory/inventory_2_f2.c. */
/* Takes the first copy of an item out of an actor's inventory, tells the others and frees its slot.
   File 1 only. */
void destroy_first_matching_inventory_content(DrawObjFull *o, u16 item) {
    s32 i;
    ItemSlot *it;
    u8 id;

    if (o == NULL) {
        return;
    }
    for (i = 0; i < 4; i++) {
        id = ((u8 *)o)[CHR(0xC84) + i];
        if (id != 0) {
            it = &gRoomItems[id];
            if (it->itemId == item) {
                route_resource_operation_state_message_candidate(it->index, ((u8 *)o)[3], 2);
                remove_compact_and_destroy_actor_resource_candidate(o, it->index);
                return;
            }
        }
    }
    if (((u8 *)o)[CHR(0xB98)] == 6) {
        for (i = 1; i < 32; i++) {
            id = ((u8 *)o)[CHR(0xC88) + i];
            if (id != 0) {
                it = &gRoomItems[id];
                if (it->itemId == item) {
                    route_resource_operation_state_message_candidate(it->index, ((u8 *)o)[3], 2);
                    remove_compact_and_destroy_actor_resource_candidate(o, it->index);
                    return;
                }
            }
        }
    }
}

/* Turns an item slot into the item named in its type when its type allows it; returns 1 if it did.
   Both games. */
s32 transform_resource_to_template_half(DrawObjFull *o, s32 slot) {
    ItemSlot *it;
    s32 r = 0;

    if (o == NULL) {
        return 0;
    }
    it = &gRoomItems[(u16)slot];
    if (it->active == 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        trigger_scenario_event(it->itemId);
    }
    if ((ItemSlot_TypeInfo(it)->flags & 0x80000) != 0) {
        ItemSlot_SetItem(it, ItemSlot_TypeInfo(it)->becomes);
        r = 1;
    }
    return r;
}

#ifdef VERSION_F2
#define replace_depleted_owned_resource func_00589360
#endif

/* Turns a used-up item into its replacement item with a full count, plays a sound and returns 1.
   Both games. */
s32 replace_depleted_owned_resource(u8 slot, DrawObjFull *o) {
    s16 alt;
    u32 fl;
    s32 r = 0;
    ItemSlot *it = &gRoomItems[slot];

    if (it->active == 0) {
        return 0;
    }
    if ((u16)it->owner != 0) {
        fl = ItemSlot_TypeInfo(it)->flags;
        if ((fl & 1) != 0 && (fl & 0x80000) != 0) {
            alt = ItemSlot_TypeInfo(it)->becomes;
            if (it->count <= 0 && alt >= 0) {
                if (it->obj != NULL) {
                    if ((s8)((ItemObj *)it->obj)->modelLoaded == 1) {
#ifdef VERSION_F2
                        if (ItemSlot_TypeInfo(it)->flags & 0x02000000) {
                            func_005AE8E0(it->obj);
                            request_actor_sound_or_class1_remap(o, 5);
                        }
#else
                        func_005AE8E0(it->obj);
                        request_actor_sound_or_class1_remap(o, 5);
#endif
                    }
                }
                ItemSlot_SetItem(it, alt);
#ifdef VERSION_F2
                if (alt == 0x1C2 && it->obj != NULL) {
                    ItemSlot_RemoveObj(slot);
                }
                it->count = ItemSlot_GetFullCount(slot);
                func_1DABC0(o);
#else
                it->count = ItemSlot_GetFullCount(slot);
                queue_actor_weapon_sound_bank(o);
#endif
                r = 1;
            }
        }
    }
    return r;
}

/* Here rather than in items.c so that the static ItemSlot_TypeInfo above is known to the compiler. */
extern u8 D_0048AC10[];

/* match: the zero-fill is a helper of the file's own, inlined with its null test.
   Both games. */
static inline void ClearBytes(u8 *p, s32 size) {
    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--size != 0);
    }
}

/* A bank's eight resource ids are at 0x11D2 (File 2: 0x12D6) + bank * 8 of D_0048AC10. */
typedef struct {
    u8 unk0[VER(0x11D2, 0x12D6)];
    u8 id[8];
} BankIds;

/* Takes id out of bank's list of 8 resource ids and regroups the rest by kind (4 kinds, at most 12 kept). 1 when
   id was in the list.
   Both games. */
s8 remove_resource_id_and_regroup_auxiliary_list_candidate(s8 bank, u8 id) {
    u8 ids[4][8];
    s32 n[4];
    s8 found = 0;
    s32 i, j, k;
    BankIds *list;
    u8 s;
    u8 kind;

    ClearBytes((u8 *)n, sizeof(n));
    list = (BankIds *)(D_0048AC10 + bank * 8);
    for (i = 0; i < 8; i++) {
        s = list->id[i];
        if (s != 0) {
            if (s == id) {
                found = 1;
            } else if (gRoomItems[s].active != 0) {
                kind = ItemSlot_TypeInfo(&gRoomItems[s])->unk15[0];
                ids[kind][n[kind]] = s;
                n[kind]++;
            }
        }
    }
    if (found == 0) {
        return 0;
    }
    memset(list->id, 0, 8);
    for (i = 3, k = 0; i >= 0; i--) {
        for (j = 0; j < n[i]; j++) {
            if (k >= 0xC) {
                break;
            }
            list->id[k++] = ids[i][j];
        }
    }
    return found;
}

/* Regroups bank's 8 resource ids by kind (kinds 3 down to 0, at most 12) and returns how many there are. File 2 keeps
   only the ids of items the bank's character owns.
   Both games. */
s32 regroup_active_auxiliary_resource_list_and_return_count_candidate(s8 bank) {
    u8 ids[4][8];
    s32 n[4];
    s32 i, j, k;
    ItemSlot *e;
    BankIds *list;
    u8 s;
    u8 kind;

    ClearBytes((u8 *)n, sizeof(n));
    i = 0;
    list = (BankIds *)(D_0048AC10 + bank * 8);
    for (; i < 8; i++) {
        s = list->id[i];
        if (s != 0) {
            e = &gRoomItems[s];
#ifdef VERSION_F2
            if (e->active != 0 && e->owner == bank + 1) {
#else
            if (e->active != 0) {
#endif
                kind = ItemSlot_TypeInfo(e)->unk15[0];
                ids[kind][n[kind]] = s;
                n[kind]++;
            }
        }
    }
    memset(list->id, 0, 8);
    for (i = 3, k = 0; i >= 0; i--) {
        for (j = 0; j < n[i]; j++) {
            if (k >= 0xC) {
                break;
            }
            list->id[k++] = ids[i][j];
        }
    }
    return (s8)k;
}

#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* Both games. */
s32 Item_AppendOwnedToBank(s8 bank, u8 *extra, s32 extraCount) {
    u8 ids[4][8];
    s32 n[4];
    u8 s;
    u8 kind;
    s32 added = 0;
    s32 i, j, k;
    ItemSlot *e;
    BankIds *list;

    ClearBytes((u8 *)n, sizeof(n));
    list = (BankIds *)(D_0048AC10 + bank * 8);
    for (i = 0; i < 8; i++) {
        s = list->id[i];
        if (s != 0) {
            e = &gRoomItems[s];
            if (e->active != 0) {
                kind = ItemSlot_TypeInfo(e)->unk15[0];
                ids[kind][n[kind]] = s;
                n[kind]++;
            }
        }
    }
    for (i = 0; i < extraCount; i++) {
        if (extra[i] != 0) {
            e = &gRoomItems[extra[i]];
            if (e->active != 0 && ItemSlot_TestFlags(extra[i], 0x40) == 0 && e->owner == bank + 1) {
                kind = ItemSlot_TypeInfo(e)->unk15[0];
                if (n[kind] < 8) {
                    e->reservedBy = 0;
                    ids[kind][n[kind]] = extra[i];
                    added = (s8)(added + 1);
                    n[kind]++;
                }
            }
        }
    }
    if ((s8)added <= 0) {
        return 0;
    }
    memset(list->id, 0, 8);
    for (i = 3, k = 0; i >= 0; i--) {
        for (j = 0; j < n[i]; j++) {
            if (k >= 8) {
                break;
            }
            list->id[k++] = ids[i][j];
        }
    }
    return added;
}
#pragma pop
