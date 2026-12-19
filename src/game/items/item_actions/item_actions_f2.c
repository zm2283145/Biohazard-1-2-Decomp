/* FILE 2 ONLY | game > items > item actions > item_actions_f2.c */
/* Giving, taking and swapping items between characters and the room. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "effect.h"
#include "options.h"
#include "message.h"
#include "actor_f2.h"
#include "job.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "rwork.h"
#include "sce.h"

extern char D_00755C40[];
char *get_language_text(s32 a);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(ActorD *a, u8 what);
s32 func_005C6DD0(ActorD *a, u8 *p);
void ItemSlot_RemoveObj(s32 i);
void regroup_active_auxiliary_resource_list_and_return_count_candidate(s8 bank);
s8 remove_resource_id_and_regroup_auxiliary_list_candidate(s8 bank, s8 id);
extern u8 gGamePlayerNo[];
extern u8 gGamePlayerNo[];

s32 Char_FindItemSlot(ActorD *a, u16 id);
s8 remap_active_resource_content_zero_one_b(s32 id);

/* Copies one of two language texts (by the item in the slot) into a shared buffer and returns it.
   File 2 only. */
char *func_005C5A20(u32 slot) {
    strcpy(D_00755C40, get_language_text(0));
    switch (gRoomItems[(u8)slot].itemId) {
    case 0x3201:
    case 0x2B02:
    case 0x2CF4:
        strcpy(D_00755C40, get_language_text(1));
        break;
    }
    return D_00755C40;
}

/* Finds an item slot in the character's hand slots (0 to 3) or its pouch (0x80 and up); returns 0xFF when it is
   not there.
   File 2 only. */
u8 Char_GetItemPlace(DrawObjFull *o, u8 slot) {
    u32 i;

    if (slot == 0) {
        return 0xFF;
    }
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

/* Returns 1.
   File 2 only. */
s32 func_005C6CD0(void) {
    return 1;
}

/* 1 when blocking test 7 applies to the actor, or when the item slot holds item 0x2CF4 and the bit of the actor's room
   (room + 0x40) is clear in D_0048AC10; otherwise whatever func_005C6DD0 says.
   File 2 only. */
s32 func_005C8220(ActorD *a, u8 *p) {
    s32 bit;

    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(a, 7)) {
        return 1;
    }
    if (gRoomItems[p[0]].itemId == 0x2CF4) {
        bit = a->room + 0x40;
        if (!((1 << (bit & 0x1F)) & ((u32 *)&D_0048AC10)[bit >> 5])) {
            return 1;
        }
    }
    return func_005C6DD0(a, p);
}

/* Does nothing for this kind of actor.
   File 2 only. */
void func_005C8A00(ActorD *a) {
    /* match: the one-case switch is what leaves the original's unused read of the kind byte. */
    switch (a->type) {
    case 0:
        return;
    }
}

/* Removes the object held in an item slot for an actor. Mode 0 only works for the local player's actor and mode 1 only
   for the others (returns -1 otherwise); any other mode, or an actor of type 1, always works. Except for mode 1 the
   slot is then recorded in the actor.
   File 2 only. */
s32 remove_item_object_for_actor(ActorD *a, u8 mode, s32 slot) {
    if (a->type != 1) {
        switch (mode) {
        case 0:
            if (a->kind != gGamePlayerNo[0]) {
                return -1;
            }
            break;
        case 1:
            if (a->kind == gGamePlayerNo[0]) {
                return -1;
            }
            break;
        }
    }
    ItemSlot_RemoveObj(slot);
    if (mode == 1) {
        return 1;
    }
    a->unkD96 |= 0x800;
    a->unkDA6 = slot;
    return 1;
}

/* Takes an item out of one of a player's auxiliary banks: mode 0 only works for our own player and mode 1 only for the
   others (returns -1 otherwise). The bank is regrouped and, except for mode 1, the removal is recorded in the actor.
   Returns the removed entry.
   File 2 only. */
s8 remove_bank_item(ActorD *a, u8 mode, s8 bank, s8 id) {
    s8 result;
    s32 index;

    if (a->type != 0) {
        return -1;
    }
    switch (mode) {
    case 0:
        if (a->kind != gGamePlayerNo[0]) {
            return -1;
        }
        break;
    case 1:
        if (a->kind == gGamePlayerNo[0]) {
            return -1;
        }
        break;
    }
    index = bank - 1;
    result = remove_resource_id_and_regroup_auxiliary_list_candidate(index, id);
    regroup_active_auxiliary_resource_list_and_return_count_candidate(index);
    if (mode == 1) {
        return result;
    }
    a->unkD96 |= 0x4000;
    a->unkDA6 = id;
    a->unkDA7 = bank;
    return result;
}

/* Like remove_item_object_for_actor, but remaps the active item and puts the held one away when it is the same: mode 0 only works for the local player's actor, mode 1 only for the others
   (returns -1 otherwise); returns the remap result, or 0 when it was not 1.
   File 2 only. */
s32 remap_item_content(ActorD *a, s32 mode, s32 id) {
    s32 result = 0;

    if (a->type != 1) {
        switch ((u8)mode) {
        case 0:
            if (a->kind != gGamePlayerNo[0]) {
                return -1;
            }
            break;
        case 1:
            if (a->kind == gGamePlayerNo[0]) {
                return -1;
            }
            break;
        }
    }
    if (!(Char_FindItemSlot(a, 0x1A3) & 0xFF)) {
        result = remap_active_resource_content_zero_one_b(id);
    }
    /* match: the default case comes first, as in the original's block order. */
    switch ((s8)result) {
    default:
        return 0;
    case 1:
        if (a->unkC8C == (u8)id) {
            ItemSlot_PutAway(a->unkC8C);
            a->unkC8C = 0;
            a->unkCB8 = 0;
        }
    }
    if ((u8)mode == 1) {
        return result;
    }
    a->unkD96 |= 0x8000;
    a->unkDA6 = id;
    return result;
}
