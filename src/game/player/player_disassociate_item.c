// cc: mwcps2-3.0.3-020716 -O4 -str readonly
/* BOTH GAMES | game > player > player_disassociate_item.c */
/* Starts a character's item-drop/give action (motion 0x15, action 1 step 0x24) when the item is active and the
   character is free to act, putting the item away first if it is currently in hand. */

#include "common.h"
#include "script.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#define ItemSlot_PutAway ItemSlot_PutAway_u8
#include "gamedecl.h"
#undef ItemSlot_PutAway

void ItemSlot_PutAway(s32 slot);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
void Char_SaveStart(DrawObjFull *o);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(DrawObjFull *o, s32 a, s32 b);

/* Starts dropping or giving item `slot` (motion 0x15, action 1 step 0x24) and sends event 2, returning 1 when the
   room item is inactive or the character cannot take an item action right now.
   Both games. */
s32 admit_resource_disassociation_action_and_clear_matching_current_equipment_candidate(DrawObjFull *o, s32 slot) {
    if (gRoomItems[(u8)slot].active == 0) {
        return 1;
    }
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 6)) {
        return 1;
    }
    o->useItem = slot;
    if (o->handItem == (u8)slot) {
        ItemSlot_PutAway(slot);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    o->motionKind = 0x15;
    o->act[0] = 1;
    o->act[1] = 0x24;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 2, slot);
    return 0;
}
