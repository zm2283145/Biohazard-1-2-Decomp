/* BOTH GAMES | game > items > item actions > item_actions.c */
/* Giving, taking and swapping items between characters and the room. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "effect.h"
#include "enemy.h"
#include "relation.h"
#include "room.h"
#include "thing.h"

extern char D_0070E550[];
extern u8 gRoomItemId[];
char *get_item_use_rejection_text_unchecked(s32 i);
extern u8 (*D_006D8B30[])(DrawObjFull *o, u8 *p);

s32 is_session_submode_1_or_2(void);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
s32 ItemSlot_TestFlags(u8 slot, s32 mask);
ItemInfo *ItemSlot_GetInfo(u8 i);
s32 ItemSlot_GetClass(s32 i);       /* items.c takes a u8; the caller here passes the slot as it is */
void remove_first_position_record_id(u8 slot);

extern u32 D_003064E8[][12]; /* the pads: the first word holds the direction bits */
extern u8 D_00389749[];      /* whether the action after each one exists */

#define PadDir(p) ((D_003064E8[(u8)(p)][0] | ((D_003064E8[(u8)(p)][0] & 0xF0000) >> 16)) & 0xF)
extern s32 D_0023BE94;
extern s16 D_0023BE90;
u8 *get_item_cell_text(void *s);
void set_item_message(void *src, s32 v);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
s32 handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate(DrawObjFull *o, s32 a);
void ItemSlot_Release(u8 item, u8 who);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 item);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, u8 b);
void show_local_player_obtained_item_text(s32 item, u8 slot);
s32 exchange_world_and_owned_resource_metadata_candidate(u8 item, u8 held);
void store_position_record(ItemPosition *rec);
void ItemSlot_RemoveObj(s32 i);
s32 regroup_active_auxiliary_resource_list_and_return_count_candidate(s8 index);
s8 remove_resource_id_and_regroup_auxiliary_list_candidate(s8 index, s8 id);
u8 Char_GetItemPlace(DrawObjFull *o, u8 slot);

u8 D_006D8AB0[16][8] = {
    { 0, 0, 0, 0, 0, 0, 0, 0 }, { 2, 4, 6, 0, 0, 0, 0, 0 }, { 1, 3, 4, 6, 0, 0, 0, 0 },
    { 1, 4, 6, 0, 0, 0, 0, 0 }, { 4, 6, 0, 0, 0, 0, 0, 0 }, { 2, 4, 6, 0, 0, 0, 0, 0 },
    { 1, 3, 0, 0, 0, 0, 0, 0 }, { 1, 0, 0, 0, 0, 0, 0, 0 }, { 2, 0, 0, 0, 0, 0, 0, 0 },
    { 4, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 2, 4, 0, 0, 0, 0, 0, 0 },
    { 2, 4, 1, 6, 0, 0, 0, 0 }, { 7, 4, 6, 0, 0, 0, 0, 0 }, { 4, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0 },
};

#ifndef VERSION_F2
s32 func_005C2370(void);

s32 guard_mode_seven(Character *o, s32 a);

s32 handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate(Character *o, u8 *m);

s32 sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate(Character *o, u8 *item);

s32 sequence_selected_resource_pre_action_then_actor_substate_three_e_candidate();
#endif
s32 func_005C35C0(void *unused, u8 *p);
s32 start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate();
#ifdef VERSION_F2
s32 func_005C6CD0();

s32 func_005C6DD0();

s32 func_005C8220();
void func_005C7120();
void func_005C79B0();
void sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate();
#endif

#ifdef VERSION_F2
u8 (*D_006D8B30[8])(Character *o, u8 *p) = {
    (u8 (*)(Character *o, u8 *p))func_005C6CD0,
    (u8 (*)(Character *o, u8 *p))start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate,
    (u8 (*)(Character *o, u8 *p))func_005C6DD0, (u8 (*)(Character *o, u8 *p))func_005C7120,
    (u8 (*)(Character *o, u8 *p))func_005C79B0, (u8 (*)(Character *o, u8 *p))func_005C35C0,
    (u8 (*)(Character *o, u8 *p))sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate,
    (u8 (*)(Character *o, u8 *p))func_005C8220,
};
#else
u8 (*D_006D8B30[8])(Character *o, u8 *p) = {
    (u8 (*)(Character *o, u8 *p))func_005C2370,
    (u8 (*)(Character *o, u8 *p))start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate,
    (u8 (*)(Character *o, u8 *p))handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate,
    (u8 (*)(Character *o, u8 *p))sequence_selected_resource_pre_action_then_actor_substate_three_e_candidate,
    (u8 (*)(Character *o, u8 *p))handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate,
    (u8 (*)(Character *o, u8 *p))func_005C35C0,
    (u8 (*)(Character *o, u8 *p))sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate,
    (u8 (*)(Character *o, u8 *p))guard_mode_seven,
};
#endif

/* Copies the message that tells why an item cannot be used into a shared buffer (a different one for item 0x3201)
   and returns it.
   File 1 only. */
char *copy_default_or_content_3201_item_use_rejection_text_to_shared_buffer_candidate(u8 slot) {
    strcpy(D_0070E550, get_item_use_rejection_text_unchecked(0));
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (*(u16 *)(gRoomItemId + slot * 60)) {
    case 0x3201:
        strcpy(D_0070E550, get_item_use_rejection_text_unchecked(1));
        break;
    }
    return D_0070E550;
}

/* The weapon kind of item slot i. */
/* likely: net_CheckScreenFade (low; automodellista exact match, but the code returns a weapon kind)
   Both games. */
s16 get_resource_action_class_as_signed_byte_adapter_candidate(u8 i) {
    return func_00584800(i);
}

/* The weapon kind of the item in o's hand (0 none).
   Both games. */
s16 Char_GetHeldWeaponKind(DrawObjFull *o) {
    s16 r = 0;

    if (o->handItem != 0) {
        r = func_00584800(o->handItem);
    }
    return r;
}

/* Takes item slot out of o's slots (Char_GetItemPlace: its place, bit 0x80 the extra ones); 1 if it
   wasn't there.
   Both games. */
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot) {
    u8 k = Char_GetItemPlace(o, slot);

    if (k == 0xFF) {
        return 1;
    }
    if (k & 0x80) {
        o->extraItems[k & 0x7F] = 0;
    } else {
        o->items[k] = 0;
    }
    return 0;
}

/* o lets go of item slot (out of its hand too); 1 if it didn't have it.
   Both games. */
s32 remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, u8 slot) {
    if (Char_TakeOutItem(o, slot) != 0) {
        return 1;
    }
    if (o->otherHandItem == slot) {
        ItemSlot_PutAway(slot);
        o->otherHandItem = 0;
        o->weaponKind = 0;
    }
    if (o->handItem == slot) {
        ItemSlot_PutAway(slot);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    return 0;
}

/* The slot holding item id: the character's four (0xC84), then the 0x20 extra ones (0xC88).
   Both games. */
u8 Char_FindItemSlot(DrawObjFull *o, u16 id) {
    u32 i;
    u8 k;

    for (i = 0; i < 4; i++) {
        k = o->items[i];
#ifdef VERSION_F2
        if (k != 0 && gRoomItems[k].active != 0 && id == gRoomItems[k].itemId) {
#else
        if (k != 0 && id == gRoomItems[k].itemId) {
#endif
            return k;
        }
    }
    for (i = 0; i < 32; i++) {
        k = o->extraItems[i];
#ifdef VERSION_F2
        if (k != 0 && gRoomItems[k].active != 0 && id == gRoomItems[k].itemId) {
#else
        if (k != 0 && id == gRoomItems[k].itemId) {
#endif
            return k;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/items/item_actions/item_actions_f2.c. */
/* Where o keeps item slot: 0-3 its four, 0x80 + n the extra ones; 0xFF nowhere.
   File 1 only. */
u8 Char_GetItemPlace(DrawObjFull *o, u8 slot) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (o->items[i] == slot) {
            return i;
        }
    }
    for (i = 0; i < 32; i++) {
        if (o->extraItems[i] == slot) {
            return i | 0x80;
        }
    }
    return 0xFF;
}

/* Room left in the character's four slots (an item with flag 0x20000 takes two).
   Both games. */
s32 Char_GetItemRoom(DrawObjFull *o) {
    u32 i = 0;
    s32 n = 0;

    do {
        if (o->items[i] != 0) {
            n += ItemSlot_TestFlags(o->items[i], 0x20000) != 0 ? 2U : 1U;
        }
        i++;
    } while (i < 4);
    return 4 - n;
}

/* Room for item (slot) in character 6's extra four, or character 7's three for each of the
   items 0x12C-0x12E.
   Both games. */
s32 count_category_special_bank_capacity_for_active_resource_content_candidate(DrawObjFull *o, s32 item) {
    u8 c = o->character;
    s32 n = 0;
    u32 i;
    u16 id;

    if (c == 6) {
        for (i = 0; i < 4; i++) {
            if (o->extraItems[1 + i] == 0) {
                n++;
            }
        }
    }
    if (gRoomItems[item].active == 0) {
        return n;
    }
    id = gRoomItems[item].itemId;
    if (c == 7 && id >= 0x12C && id < 0x12F) {
        switch (id) {
        case 0x12C:
            for (i = 0; i < 3; i++) {
                if (o->extraItems[1 + i] == 0) {
                    n++;
                }
            }
            break;
        case 0x12D:
            for (i = 0; i < 3; i++) {
                if (o->extraItems[10 + i] == 0) {
                    n++;
                }
            }
            break;
        case 0x12E:
            for (i = 0; i < 3; i++) {
                if (o->extraItems[0x13 + i] == 0) {
                    n++;
                }
            }
            break;
        }
    }
    return n;
}

/* Copies the 8 bytes that o's current item slot's kind (its info's unk10) has in D_006D8AB0 to
   D_00389748; 0 when the item has none.
   Both games. */
s32 build_selected_resource_eight_byte(DrawObjFull *o) {
    s8 k = FIELD(ItemSlot_GetInfo(o->items[D_00389740[0]]), s8, 0x10);
    u32 i;

    if (k == -1) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        D_00389740[8 + i] = D_006D8AB0[k][i];
    }
    return 1;
}

/* Runs o's current effect (unkC84's entry D_00389740[0]) through its handler in D_006D8B30 and
   tells the others when o's unkD92 got set; 1 when there is no effect.
   Both games. */
u8 dispatch_selected_inventory_command(DrawObjFull *o) {
    u8 r;

    if (o->items[D_00389740[0]] == 0) {
        return 1;
    }
    r = D_006D8B30[D_00389740[8 + D_00389740[1]]](o, &o->items[D_00389740[0]]);
    if (o->itemEvents != 0) {
        serialize_actor_state_message_candidate(o, 7);
        o->itemEvents = 0;
    }
    return r;
}

/* Returns 1.
   File 1 only. */
s32 func_005C2370(void) {
    return 1;
}

/* Shows the text of the item in slot p[0] for 120 frames; 1.
   Both games. */
s32 func_005C35C0(void *unused, u8 *p) {
    D_0023BE94 = (s32)get_item_cell_text(&gRoomItems[p[0]]);
    D_0023BE90 = 0x78;
    set_item_message((void *)D_0023BE94, 0x78);
    return 1;
}

#ifdef VERSION_F1
extern u8 D_00389745[];         /* the step of the use in progress */
s32 remove_item_object_for_actor(DrawObjFull *o, u8 mode, s32 slot);
s32 turn_actor_yaw_to_stick_heading(DrawObjFull *o);

/* Uses *item at a spot with the server's say: puts the item in hand away, starts action 1 sub-action 0x24 and sends
   the use; then waits for button 0x10 (online, the answer to the request comes within 1200 frames: yes takes the
   item's object away) and ends with sub-action 0x25. Returns 1 when the sequence is over or was stopped.
   File 1 here.
   File 1 only. */
s32 sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate(DrawObjFull *o, u8 *item) {
    u8 h;

    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 6)) {
        return 1;
    }
    switch (D_00389745[0]) {
    case 0:
        D_00389745[0] = 2;
        if ((h = o->handItem) != 0 && h == *item) {
            o->itemEvents |= 0x40;
            o->useItem = o->handItem;
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        break;
    case 1:
        if (o->motionKind != 0x17) {
            D_00389745[0]++;
        }
        break;
    case 2:
        D_00389745[0]++;
        o->useItem = *item;
        o->act[0] = 1;
        o->act[1] = 0x24;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, *item);
        if (is_session_offline() == 1) {
            ItemSlot_Release(*item, 0xFF);
        }
        break;
    case 3:
        if (o->act[1] != 0x24) {
            return 1;
        }
        if (o->ctrl.pressed & 0x10) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 1, o->useItem);
            D_00389745[0]++;
            o->timer3 = 0x4B0;
        }
        if (!is_session_submode_1_or_2()) {
            D_00389745[0] = 5;
        }
        turn_actor_yaw_to_stick_heading(o);
        break;
    case 4:
        if (o->act[1] != 0x24) {
            return 1;
        }
        if (is_session_submode_1_or_2() == 1) {
            if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
                o->serverAnswer = 0;
            }
            switch (o->serverAnswer) {
            case 1:
                remove_item_object_for_actor(o, 0, o->useItem);
                D_00389745[0]++;
                break;
            case 2:
                D_00389745[0] = 3;
                break;
            default:
                if (o->timer3 != 0) {
                    o->timer3--;
                }
                if (o->timer3 == 0) {
                    D_00389745[0] = 3;
                }
                break;
            }
            o->serverAnswer = 0;
        }
        break;
    case 5:
        if (o->act[1] != 0x24) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x25;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        return 1;
    }
    return 0;
}
#endif

/* Returns 1 when the actor's flags block mode 7; otherwise lets the selected item's use command run.
   File 1 only. */
s32 guard_mode_seven(DrawObjFull *o, s32 a) {
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 7)) {
        return 1;
    }
    return handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate(o, a);
}

/* Does nothing.
   Both games. */
void func_005C3950(DrawObjFull *o, s32 a) {
}

/* Moves one of the item screen's cursors one step by the pad direction (1 less, 2 more): mode 0 the
   item (0 to 3), mode 1 the action (stopping at the last action that exists), mode 4 a two-way
   choice, mode 6 the target (0 to 3). Plays the cursor sound when the cursor moved.
   Both games. */
void move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(DrawObjFull *o, s32 mode) {
    s32 old;
    s32 v;
    s32 sel = (is_session_submode_1_or_2() == 1) ? 0 : o->kind;
    u32 pad = sel & 0xFF;

    switch (mode & 0xFF) {
    case 0:
        switch (PadDir(pad)) {
        case 1:
            if (D_00389740[0] > 0) {
                D_00389740[0]--;
                request_bank_zero_sound_event_two();
            }
            break;
        case 2:
            if (D_00389740[0] < 3) {
                D_00389740[0]++;
                request_bank_zero_sound_event_two();
            }
            break;
        }
        break;
    case 1:
        old = D_00389740[1];
        switch (PadDir(pad)) {
        case 1:
            D_00389740[1] = old - (old > 0);
            break;
        case 2:
            D_00389740[1] += (old >= 7) ? 0 : (D_00389749[old] != 0);
            break;
        }
        if (old != D_00389740[1]) {
            request_bank_zero_sound_event_two();
        }
        break;
    case 4:
        v = D_00389740[2];
        switch (PadDir(pad)) {
        case 1:
            D_00389740[2] = v - (v > 0);
            break;
        case 2:
            D_00389740[2] = v + (v < 1);
            break;
        }
        if (v != D_00389740[2]) {
            request_bank_zero_sound_event_two();
        }
        break;
    case 6:
        switch (PadDir(pad)) {
        case 1:
            if (D_00389740[2] > 0) {
                D_00389740[2]--;
                request_bank_zero_sound_event_two();
            }
            break;
        case 2:
            if (D_00389740[2] < 3) {
                D_00389740[2]++;
                request_bank_zero_sound_event_two();
            }
            break;
        }
        break;
    case 2:
    case 3:
    case 5:
    case 7:
    case 8:
        break;
    }
}

/* Swaps the room item `item` for the carried item `held` of player o and tells the others: kind 0 runs only on o's own
   machine, kind 1 only on the other machines. Returns the swap's result, or -1 when this machine skips it.
   Both games. */
s8 exchange_world_resource_with_actor_owned_resource_and_journal_candidate(DrawObjFull *o, u8 kind, u8 item, u8 held) {
    s8 result;

    if (o->type != 0) {
        return -1;
    }
    switch (kind) {
    case 0:
        if (o->kind != gGamePlayerNo[0]) {
            return -1;
        }
        break;
    case 1:
        if (o->kind == gGamePlayerNo[0]) {
            return -1;
        }
        break;
    }
    if (o->handItem == held) {
        o->handItem = 0;
        o->weaponKind = 0;
    }
    ItemSlot_PutAway(held);
    result = exchange_world_and_owned_resource_metadata_candidate(item, held);
    switch (result) {
    case 1:
        remove_actor_inventory_reference_and_detach_selected_instances_candidate(o, held);
        if (is_session_up()) {
            ItemSlot_Release(held, o->kind);
        }
        show_local_player_obtained_item_text(gRoomItems[item].itemId, o->kind);
        if (is_locally_controlled_actor(o) == 1) {
            Log_EventRecordWithValues(0x20, gRoomItems[item].itemId, 0);
        }
        break;
    case 0:
    case 2:
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, item);
        return 0;
    }
    if (kind == 1) {
        return result;
    }
    o->itemEvents |= 2;
    o->itemA = item;
    o->itemB = held;
    return result;
}

/* NOT USED BY FILE 2: its own is in game/items/item_actions/item_actions_f2.c. */
/* Removes the room object of an item slot on behalf of an actor: mode 0 only when the actor is the local player,
   mode 1 only when it is not (any other mode always); then, unless the mode is 1, notes the slot and the 0x800 flag
   in the actor's item action. Returns 1, or -1 when the mode refused.
   File 1 only. */
s32 remove_item_object_for_actor(DrawObjFull *o, u8 mode, s32 slot) {
    if (o->type != 1) {
        switch (mode) {
        case 0:
            if (o->kind != gGamePlayerNo[0]) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == gGamePlayerNo[0]) {
                return -1;
            }
            break;
        }
    }
    ItemSlot_RemoveObj(slot);
    if (mode == 1) {
        return 1;
    }
    o->itemEvents |= 0x800;
    o->itemA = slot;
    return 1;
}

/* NOT USED BY FILE 2: its own is in game/items/item_actions/item_actions_f2.c. */
/* Removes an id from the auxiliary list of a group (from 1) and regroups that list. Mode 0 acts only for our own player
   and mode 1 only for the others; notes the change in the player's item word, except in mode 1.
   File 1 only. */
s32 remove_bank_item(DrawObjFull *o, s32 mode, s8 group, s8 id) {
    s32 result;
    s32 index;

    if (o->type != 0) {
        return -1;
    }
    switch ((u8)mode) {
    case 0:
        if (o->kind != gGame.playerNo) {
            return -1;
        }
        break;
    case 1:
        if (o->kind == gGame.playerNo) {
            return -1;
        }
        break;
    }
    index = (s8)group - 1;
    result = remove_resource_id_and_regroup_auxiliary_list_candidate(index, id);
    regroup_active_auxiliary_resource_list_and_return_count_candidate(index);
    if ((u8)mode == 1) {
        return result;
    }
    o->itemEvents |= 0x4000;
    o->itemA = id;
    o->itemB = group;
    return result;
}

/* Publishes the position of an item that nobody holds (class not 0, no owner) so the map can show it.
   Both games. */
void publish_unowned_item_position(void *unused, s32 slot) {
    ItemPosition rec;
    s32 kind = (s8)ItemSlot_GetClass(slot);

    if (kind != 0) {
        if (gRoomItems[(u8)slot].owner == 0) {
            rec.slot = slot;
            rec.kind = (s8)kind - 1;
            rec.room = (u8)gRoomItems[(u8)slot].room;
            rec.x = gRoomItems[(u8)slot].pos[0];
            rec.z = gRoomItems[(u8)slot].pos[2];
            store_position_record(&rec);
        }
    }
}

/* remove_first_position_record_id for item slot when it has no owner or o is its owner (a player's number + 1,
   an NPC's model + 5).
   Both games. */
void remove_resource_position_marker(DrawObjFull *o, s32 slot) {
    s32 owner;

    ItemSlot_GetClass(slot);
    owner = (u16)gRoomItems[(u8)slot].owner;
    if (owner != 0) {
        if ((u16)owner != (o->type == 0 ? o->kind + 1 : o->npcModel + 5)) {
            return;
        }
    }
    remove_first_position_record_id(slot);
}

/* Whether value is one of the eight entries in a row of the table D_006D8AB0.
   Both games. */
u8 test_byte_membership_in_eight_entry_inventory_menu_row_candidate(u8 row, u8 value) {
    u8 found = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (value == D_006D8AB0[row][i]) {
            found = 1;
        }
    }
    return found;
}

#ifdef VERSION_F1
extern u8 D_0048BF7D[];
extern u8 D_0048BF7E[];
extern u8 D_0048C014[];
extern u8 D_0048C015[];
extern u8 D_00389740[];
extern u8 D_003967F8[];
extern DrawObjFull gPlayers[];
s32 func_006AE410(void);
void close_status_menu(void);
DrawObjFull *Npc_FindByModel(s32 i);
void play_bank_sound_default(s32 id, s32 bank);
s32 Item_TakeConfirmed(DrawObjFull *o, u8 held);

/* Runs the item pick-up confirmation prompt, partner/NPC handoff checks, and pack-slot placement.
   File 1 only. */
s32 pickup_confirmation_ui_service(DrawObjFull *o, s32 blocked) {
    s32 i;
    u8 owner;
    DrawObjFull *npc;
    u16 itemId;
    u8 slot;

    is_session_submode_1_or_2();
    func_006AE420(0, o->kind);
    if (func_006AC490() == 0) {
        return 0;
    }
    if (func_006AE410() == 1) {
        if (o->ctrl.pressed & 0x10) {
            close_status_menu();
            return 1;
        }
        return 0;
    }
    if (D_0048BF7E[0] == D_0048BF7D[0] + 1 && o->motionKind != 9 && (o->ctrl.pressed & 0xF30) == 0x200) {
        close_status_menu();
        func_006AE420(1, o->kind);
        return 0;
    }
    switch (blocked) {
    case 0:
    publish_unowned_item_position(o, o->pickUpItem);
    func_005C3950(o, 0);
    if (D_0048C014[0] < 2) {
        if (!(o->ctrl.pressed & 0x20)) {
            if (o->ctrl.pressed & 0x10) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
                close_status_menu();
                return 1;
            }
            return 0;
        }
    }
    if (D_0048C014[0] != 0) {
        if (D_0048C014[0] < 2) {
            D_0048C014[0]++;
            return 0;
        }
        {
            s32 rawOwner = D_003967F8[o->pickUpItem * 60];
            if (rawOwner != 0) {
                owner = rawOwner;
            if (owner < 5) {
                if ((&gPlayers[-1])[owner].act[0] != 1 || (&gPlayers[-1])[owner].act[1] != 0x24) {
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
                    close_status_menu();
                    return 1;
                }
            } else {
                npc = Npc_FindByModel(owner - 5);
                if (npc == NULL) {
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
                    close_status_menu();
                    return 1;
                }
                if (npc->act[0] != 1 || npc->act[1] != 0x24) {
                    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
                    close_status_menu();
                    return 1;
                }
            }
            }
        }
        if (o->ctrl.pressed & 0x10) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
            close_status_menu();
            return 1;
        }
        if (!(o->ctrl.pressed & 0x20)) {
            return 0;
        }
        if (D_0048C015[0] == 1) {
            play_bank_sound_default(5, 0);
        } else {
            play_bank_sound_default(8, 0);
        }
    }
    if (D_00389740[0] < 4) {
        Item_TakeConfirmed(o, o->items[D_00389740[0]]);
    } else {
        if (o->character == 6) {
            for (i = 0; i < 4; i++) {
                slot = o->extraItems[1 + i];
                if (slot == 0) {
                    Item_TakeConfirmed(o, slot);
                    break;
                }
            }
            if (i == 4) {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
            }
        }
        if (o->character == 7) {
            itemId = gRoomItems[o->pickUpItem].itemId;
            if (itemId >= 0x12C && itemId <= 0x12E) {
                switch (itemId) {
                case 0x12C:
                    for (i = 0; i < 3; i++) {
                        slot = o->extraItems[1 + i];
                        if (slot == 0) {
                            Item_TakeConfirmed(o, slot);
                            break;
                        }
                    }
                    if (i == 3) {
                        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
                    }
                    break;
                case 0x12D:
                    for (i = 0; i < 3; i++) {
                        slot = o->extraItems[10 + i];
                        if (slot == 0) {
                            Item_TakeConfirmed(o, slot);
                            break;
                        }
                    }
                    if (i == 3) {
                        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
                    }
                    break;
                case 0x12E:
                    for (i = 0; i < 3; i++) {
                        slot = o->extraItems[19 + i];
                        if (slot == 0) {
                            Item_TakeConfirmed(o, slot);
                            break;
                        }
                    }
                    if (i == 3) {
                        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
                    }
                    break;
                }
            } else {
                clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, o->pickUpItem);
            }
        }
    }
    D_0048C014[0] = 0;
    close_status_menu();
    return 1;
    }
    return 0;
}
#endif

#include "vu0.h"

typedef struct { s16 v[4]; } ThrowAngles;
typedef struct { f32 speed; f32 height[3]; ThrowAngles ang; } ThrowShotDef;
typedef struct { u8 pad0[0x200]; f32 pos[3]; } HeldThrowObj;
typedef struct { HeldThrowObj *obj; u8 pad4[0x3C - 4]; } HeldThrowSlot;

extern DrawObjFull gPlayers[];
extern u8 VER_LABEL(D_006E5948, D_00726F98)[][0x44];
extern ThrowShotDef VER_LABEL(D_006E6A90, D_007282B0)[];
extern HeldThrowSlot D_003967EC[];
extern f32 VER_LABEL(D_00239D30, D_002491B4);
extern u8 D_00389695[];
extern s32 D_00389664[];

s8 VER_LABEL(func_00581A00, apply_owned_resource_quantity_policy)(u8 slot, void *user);
void *recreate_resource_instance(u8 slot);
void Char_PlaceHandItem(DrawObjFull *o, u8 item, s32 bone);
void func_00636CB0(DrawObjFull *o, u8 item, s32 bone);
s8 VER_LABEL(use_resource_instance, use_up_item_charge)(u8 slot, void *pos, void *ang);
void Shot_Fire(DrawObjFull *o, void *m, f32 *pos, u8 item);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 se);
void request_class0_actor_sound(DrawObjFull *o, s32 se);
void Char_TidyItems(DrawObjFull *o);

#ifdef VERSION_F1
#define THROW_AIM_PITCH(o) ((o)->aimPitchAdd + (o)->aimPitch)
#else
#define THROW_AIM_PITCH(o) ((o)->aimPitch)
#endif
#define THROW_DEF_BY_KIND(k) (VER_LABEL(D_006E6A90, D_007282B0)[VER_LABEL(D_006E5948, D_00726F98)[k][1]])

/* Both games. */
static inline f32 IdF32(f32 v) {
    return v;
}

/* Both games. */
s32 VER_LABEL(consume_current_actor_resource_with_cross_room_and_parameterized_instance_paths_candidate, func_005C9740)(DrawObjFull *o, u8 mode) {
    ThrowAngles ang;
    union { Vec3 v; f32 a[3]; struct { f32 x0, y1, z0; }; } pos;
    u8 *hand;

    pos.v = *(Vec3 *)((u8 *)o + 0xA8);
    hand = &o->handItem;
    if (o->type != 1) {
        switch (mode) {
        case 0:
            if (o->kind != gGame.playerNo) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == gGame.playerNo) {
                return -1;
            }
            break;
        }
    }
    if (gRoomItems[*hand].active == 0 || gRoomItems[*hand].count <= 0) {
        Char_TakeOutItem(o, *hand);
        *hand = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        Char_TidyItems(o);
        return 0;
    }
    if (mode == 1 && o->room != gPlayers[gGame.playerNo].room) {
        switch (VER_LABEL(func_00581A00, apply_owned_resource_quantity_policy)(*hand, o)) {
        case 0:
            goto done1;
        case 1:
        case 3:
            *hand = 0;
            o->weaponKind = Char_GetHeldWeaponKind(o);
            break;
        case 2:
            Char_TakeOutItem(o, *hand);
            *hand = 0;
            o->weaponKind = Char_GetHeldWeaponKind(o);
            Char_TidyItems(o);
            break;
        }
    done1:
        return 1;
    }
    if (flAbs(THROW_AIM_PITCH(o)) <= 0xAAB) {
        o->unkBCA[3] = 1;
    } else if (THROW_AIM_PITCH(o) > 0) {
        o->unkBCA[3] = 0;
    } else {
        o->unkBCA[3] = 2;
    }
    ang = THROW_DEF_BY_KIND((u16)o->weaponKind).ang;
    pos.a[0] *= THROW_DEF_BY_KIND((u16)o->weaponKind).speed;
    pos.a[1] *= THROW_DEF_BY_KIND((u16)o->weaponKind).speed;
    pos.a[2] *= THROW_DEF_BY_KIND((u16)o->weaponKind).speed;
    pos.y1 = THROW_DEF_BY_KIND((u16)o->weaponKind).height[o->unkBCA[3]];
    if (D_003967EC[o->handItem].obj != NULL) {
        f32 off[3] = {0.0f, 0.0f, 0.0f};
        if ((u8)o->motionGroup == 0) {
            off[0] = 20.0f;
        } else {
            off[0] = 10.0f;
        }
        flvecRotY(off, VER_LABEL(D_00239D30, D_002491B4) * (s32)(u16)o->rot[1] / 65536.0f);
        D_003967EC[o->handItem].obj->pos[0] += off[0];
        D_003967EC[o->handItem].obj->pos[1] = IdF32(off[1]) + D_003967EC[o->handItem].obj->pos[1];
        D_003967EC[o->handItem].obj->pos[2] = IdF32(off[2]) + D_003967EC[o->handItem].obj->pos[2];
    }
    switch (VER_LABEL(use_resource_instance, use_up_item_charge)(*hand, &pos, &ang)) {
    case 0:
        break;
    case 1:
        Shot_Fire(o, (u8 *)o + 0x50, pos.a, *hand);
        request_actor_sound_or_class1_remap(o, 0);
        Char_TakeOutItem(o, *hand);
        *hand = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        Char_TidyItems(o);
        break;
    case 2:
        Shot_Fire(o, (u8 *)o + 0x50, pos.a, *hand);
        request_actor_sound_or_class1_remap(o, 0);
#ifdef VERSION_F2
        o->useItem = *hand;
#endif
        *hand = 0;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        break;
    }
    if (mode == 1) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        D_00389695[0] = 1;
        D_00389664[0]++;
    }
    o->itemEvents |= 0x200;
    return 0;
}

/* Both games. */
s32 consume_actor_content_one_nine_eight_with_parameterized_instance_paths_candidate(DrawObjFull *o, u8 mode) {
    ThrowAngles ang;
    union { Vec3 v; f32 a[3]; struct { f32 x0, y1, z0; }; } pos;
    u8 slot;

    pos.v = *(Vec3 *)((u8 *)o + 0xA8);
    slot = Char_FindItemSlot(o, 0x198);
    if (slot == 0) {
        return 0;
    }
    if (o->type != 1) {
        switch (mode) {
        case 0:
            if (o->kind != gGame.playerNo) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == gGame.playerNo) {
                return -1;
            }
            break;
        }
    }
    if (gRoomItems[slot].active == 0 || gRoomItems[slot].count <= 0) {
        Char_TakeOutItem(o, slot);
        Char_TidyItems(o);
        return 0;
    }
    if (mode == 1 && o->room != gPlayers[gGame.playerNo].room) {
        switch (VER_LABEL(func_00581A00, apply_owned_resource_quantity_policy)(slot, o)) {
        case 0:
        case 1:
            break;
        case 3:
            goto done1;
        case 2:
            Char_TakeOutItem(o, slot);
            Char_TidyItems(o);
            break;
        }
    done1:
        return 1;
    }
    recreate_resource_instance(slot);
    if (o->visible != 0) {
        VER_LABEL(Char_PlaceHandItem, func_00636CB0)(o, slot, 0xF);
    }
    if (D_003967EC[slot].obj != NULL) {
        D_003967EC[slot].obj->pos[1] += 10.0f;
    }
    if (flAbs(THROW_AIM_PITCH(o)) <= 0xAAB) {
        o->unkBCA[3] = 1;
    } else if (THROW_AIM_PITCH(o) > 0) {
        o->unkBCA[3] = 0;
    } else {
        o->unkBCA[3] = 2;
    }
    ang = THROW_DEF_BY_KIND((s8)func_00584800(slot)).ang;
    pos.a[0] *= THROW_DEF_BY_KIND((s8)func_00584800(slot)).speed;
    pos.a[1] *= THROW_DEF_BY_KIND((s8)func_00584800(slot)).speed;
    pos.a[2] *= THROW_DEF_BY_KIND((s8)func_00584800(slot)).speed;
    pos.y1 = THROW_DEF_BY_KIND((s8)func_00584800(slot)).height[o->unkBCA[3]];
    switch (VER_LABEL(use_resource_instance, use_up_item_charge)(slot, &pos, &ang)) {
    case 0:
        break;
    case 1:
        Shot_Fire(o, (u8 *)o + 0x50, pos.a, slot);
        request_class0_actor_sound(o, 0x10);
        Char_TakeOutItem(o, slot);
        Char_TidyItems(o);
        break;
    case 2:
        Shot_Fire(o, (u8 *)o + 0x50, pos.a, slot);
        request_class0_actor_sound(o, 0x10);
        break;
    }
    if (mode == 1) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        D_00389695[0] = 1;
        D_00389664[0]++;
    }
    o->itemEvents |= 0x400;
    return 0;
}

#ifdef VERSION_F1
void request_bank_zero_sound_event_three(void);
void request_bank_zero_sound_event_zero(void);
s16 Item_GetCombineKind(u8 a, u8 b);
s8 Item_Combine(u8 a, u8 b);
u8 classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate(DrawObjFull *o, u8 *first, u8 *second);
void mark_own_items_changed(DrawObjFull *o);

/* File 1 only. */
s32 handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate(DrawObjFull *o, u8 *m) {
    s32 defer;
    s32 kind;

    switch (D_00389740[5]) {
    case 0:
        if (o->ctrl.pressed & 0x20) {
            if (o->status & 0x80) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            if (D_00389740[2] < 4) {
                kind = Item_GetCombineKind(m[0], o->items[D_00389740[2]]);
                if (kind == 0) {
                    request_bank_zero_sound_event_three();
                    return 1;
                }
            } else {
                if (o->character >= 6) {
                    return 1;
                }
                kind = (s16)(Item_GetCombineKind(m[0], o->extraItems[0]) & 0xFF);
                if (kind == 0) {
                    request_bank_zero_sound_event_three();
                    return 1;
                }
            }
            o->loadItem = m[0];
            if (D_00389740[2] < 4) {
                o->loadWith = o->items[D_00389740[2]];
            } else {
                o->loadWith = o->extraItems[0];
            }
            defer = classify_ordered_resource_pair_deferred_action_and_reorder_id_bytes_candidate(o, &o->loadItem, &o->loadWith);
            switch ((s16)kind) {
            case 7:
            case 8:
            case 0x16:
            case 0x17:
                defer = 0;
                break;
            }
            if ((u8)defer == 0xFF) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            if (defer != 0) {
                o->useItem = o->loadItem;
                o->motionKind = 0x1C;
                o->act[0] = 1;
                o->act[1] = 0x40;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                o->act[3] = defer;
                serialize_actor_state_message_candidate(o, 1);
                D_00389740[5] = 1;
                o->ctrl.pressed &= ~0x20;
                request_bank_zero_sound_event_zero();
                return 0;
            }
            if ((s16)kind != 0x17 && (s16)kind != 0x16) {
                if (o->loadItem == o->handItem || o->loadWith == o->handItem) {
                    ItemSlot_PutAway(o->handItem);
                    o->handItem = 0;
                    o->weaponKind = 0;
                }
            }
            o->itemA = m[0];
            if (D_00389740[2] < 4) {
                o->itemB = o->items[D_00389740[2]];
            } else {
                o->itemB = o->extraItems[0];
            }
            switch (Item_Combine(m[0], (D_00389740[2] < 4) ? o->items[D_00389740[2]] : o->extraItems[0])) {
            case 0:
                request_bank_zero_sound_event_three();
                break;
            case 1:
                play_bank_sound_default(5, 0);
                mark_own_items_changed(o);
                request_bank_zero_sound_event_zero();
                break;
            case 2:
                play_bank_sound_default(5, 0);
                if (m[0] == o->handItem) {
                    ItemSlot_PutAway(m[0]);
                    o->handItem = 0;
                    o->weaponKind = 0;
                }
                m[0] = 0;
                Char_TidyItems(o);
                mark_own_items_changed(o);
                request_bank_zero_sound_event_zero();
                break;
            case 3:
                play_bank_sound_default(5, 0);
                if (D_00389740[2] < 4) {
                    if (o->items[D_00389740[2]] == o->handItem) {
                        ItemSlot_PutAway(o->handItem);
                        o->handItem = 0;
                        o->weaponKind = 0;
                    }
                    o->items[D_00389740[2]] = 0;
                } else {
                    if (o->extraItems[0] == o->handItem) {
                        ItemSlot_PutAway(o->handItem);
                        o->handItem = 0;
                        o->weaponKind = 0;
                    }
                    o->extraItems[0] = 0;
                }
                Char_TidyItems(o);
                mark_own_items_changed(o);
                request_bank_zero_sound_event_zero();
                break;
            }
        }
        break;
    case 1:
        switch (o->motionKind) {
        case 0x17:
        case 0x1C:
            break;
        default:
            return 1;
        }
        break;
    }
    return 0;
}
#endif
