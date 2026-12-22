/* BOTH GAMES | game > items > item actions > item_actions_7.c */
/* GAME.BIN: giving an item to a player and taking it from the player who had it. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"

/* the player states in which the holder is not asked to give the item up */
#ifdef VERSION_F2
#define HELD_APART 0x3F0
#define report_item_transfer report_item_transfer     /* File 2's twin, unnamed there */
#else
#define HELD_APART 0x5E4
#endif

extern u8 gGamePlayerNo[];         /* our player number */
extern DrawObjFull gPlayers[];    /* the players */
extern u16 gRoomItemId[][30];    /* a room item's id first */

s8 ItemSlot_PickUp(s32 i, u16 who);
void remove_resource_id_and_regroup_auxiliary_list_candidate(s8, s32);
void regroup_active_auxiliary_resource_list_and_return_count_candidate(s8);
void remove_actor_inventory_reference_and_detach_selected_instances_candidate(DrawObjFull *o, s32 slot);
void Char_TidyItems(DrawObjFull *o);
void show_local_player_obtained_item_text(s32 item, u8 slot);
void report_item_transfer(DrawObjFull *o, s32 owner, s32 item);

/* Player `o` picks up room item `item`, which player number `owner` (1-based, 0 nobody) was holding: the holder
   loses it. `mode` 0 acts only for our own player, 1 only for the others. Returns 1 once taken, 0 when the slot
   refuses, -1 when it isn't for us.
   Both games. */
s32 assign_resource_owner_then_remove_previous_owner_references_candidate(DrawObjFull *o, u8 mode, s32 owner, s32 item) {
    if (o->type != 0) {
        return -1;
    }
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
    switch (ItemSlot_PickUp(item, o->kind)) {
    case 0:
        return 0;
    case 1:
        if (owner != 0) {
            if (gPlayers[(u8)owner - 1].status & HELD_APART) {
                remove_resource_id_and_regroup_auxiliary_list_candidate((u8)owner - 1, item);
                regroup_active_auxiliary_resource_list_and_return_count_candidate((u8)owner - 1);
            } else {
                DrawObjFull *p;

                o->motionKind = 0x3E;
                p = &gPlayers[(u8)owner - 1];
                remove_actor_inventory_reference_and_detach_selected_instances_candidate(p, item);
                Char_TidyItems(p);
            }
        }
        show_local_player_obtained_item_text(gRoomItemId[(u8)item][0], o->kind);
        break;
    case 2:
        return 0;
    }
    report_item_transfer(o, owner, item);
    if (mode == 1) {
        return 1;
    }
    o->itemEvents |= 1;
    o->itemA = item;
    o->itemB = owner;
    return 1;
}
