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

extern u8 D_00476890[];
extern u16 D_0038968E[];
extern u16 D_00389690[];
void ItemSlot_PutAway(s32 slot);
s8 swap_owned_resource_contents_preserving_slot_ids_and_owners_candidate(s32 item, s32 other);
s32 is_session_up(void);
s32 is_session_offline(void);
void ItemSlot_Release(s32 item, u8 who);
void VER_LABEL(ItemSlot_Reserve, func_00585B80)(s32 item, u8 who);
s32 is_locally_controlled_actor(DrawObjFull *o);
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 mode, s32 item);

s32 swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate(DrawObjFull *o, u8 mode, s32 owner, s32 item, s32 other) {
    DrawObjFull *to;
    DrawObjFull *from;
    u8 given;
    u8 taken;
    s32 r;
    s32 *status;

    if (o->type != 0) {
        return -1;
    }
    switch (mode) {
    case 0:
        if (o->kind != gGame.playerNo) {
            return -1;
        }
        from = &gPlayers[(u8)owner - 1];
        to = o;
        given = item;
        taken = other;
        break;
    case 1:
        if (o->kind == gGame.playerNo) {
            return -1;
        }
        to = &gPlayers[(u8)owner - 1];
        from = o;
        taken = item;
        given = other;
        break;
    }
    if (o->handItem == (u8)other) {
        o->handItem = 0;
        o->weaponKind = 0;
    }
    ItemSlot_PutAway(other);
    r = swap_owned_resource_contents_preserving_slot_ids_and_owners_candidate(item, other);
    switch (r) {
    case 1:
        if (owner != 0) {
            if (is_session_up()) {
                if (*(s32 *)(D_00476890 + (u8)owner * VER(0x10E0, 0x1100)) & HELD_APART) {
                    ItemSlot_Release(item, VER((u8)owner - 1, 0xFF));
                } else {
                    VER_LABEL(ItemSlot_Reserve, func_00585B80)(item, (u8)owner - 1);
                }
                VER_LABEL(ItemSlot_Reserve, func_00585B80)(other, o->kind);
                if (is_session_offline() == 1) {
                    ItemSlot_Release(item, 0xFF);
                    ItemSlot_Release(other, 0xFF);
                }
            }
            status = (s32 *)(D_00476890 + (u8)owner * VER(0x10E0, 0x1100));
            if (*status & HELD_APART) {
                regroup_active_auxiliary_resource_list_and_return_count_candidate((u8)owner - 1);
            } else {
                o->motionKind = 0x3E;
                Char_TidyItems(&gPlayers[(u8)owner - 1]);
            }
            Char_TidyItems(o);
            show_local_player_obtained_item_text(gRoomItemId[(u8)other][0], o->kind);
            if (is_locally_controlled_actor(to) == 1 && !(*status & HELD_APART)) {
                D_0038968E[0]++;
#ifdef VERSION_F2
                Log_EventRecordWithValues(0xA, gRoomItemId[given][0],
                    (u16)(((from->character & 0xF) << 12) | (from->npcModel & 0xFFF)));
#else
                Log_EventRecordWithValues(0xA, gRoomItemId[given][0], from->character);
#endif
                D_00389690[0]++;
#ifdef VERSION_F2
                Log_EventRecordWithValues(0xB, gRoomItemId[taken][0],
                    (u16)(((from->character & 0xF) << 12) | (from->npcModel & 0xFFF)));
#else
                Log_EventRecordWithValues(0xB, gRoomItemId[taken][0], from->character);
#endif
            }
        }
        break;
    case 0:
    case 2:
        clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, item);
        return 0;
    }
    if (mode == 1) {
        return r;
    }
    o->itemEvents |= 4;
    o->itemA = item;
    o->itemB = other;
    o->itemHolder = owner;
    return r;
}
