/* BOTH GAMES | game > items > item actions > item_actions_6.c */
/* GAME.BIN: taking an item into the hand before using it. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"

#ifdef VERSION_F2
/* File 2's twin, unnamed there */
#define sequence_selected_resource_pre_action_then_actor_substate_three_e_candidate func_005C7120
#endif

extern u8 D_00389745[];         /* the step of the use in progress, 0xFF: stopped */

s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, u8 what);
s32 test_resource_below_capacity_and_available_compatible_inventory_quantity(DrawObjFull *o, u8 item);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

/* Starts action 1 sub-action `sub` for the player.
   Both games. */
static inline void StartAction(DrawObjFull *o, s8 sub) {
    o->act[0] = 1;
    o->act[1] = sub;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    serialize_actor_state_message_candidate(o, 1);
}

/* Draws *item (or keeps it, if already in hand) and waits for that animation. Returns 1 when the sequence is over:
   there is no use for the item, or something stopped it.
   Both games. */
s32 sequence_selected_resource_pre_action_then_actor_substate_three_e_candidate(DrawObjFull *o, u8 *item) {
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 3)) {
        D_00389745[0] = 0xFF;
    }
    switch (D_00389745[0]) {
    case 0:
        if (!test_resource_below_capacity_and_available_compatible_inventory_quantity(o, *item)) {
            return 1;
        }
        if (o->handItem != *item) {
            o->useItem = *item;
            D_00389745[0]++;
            o->itemEvents |= 0x40;
#ifdef VERSION_F2
            /* File 2 names the animation that follows in the fourth state byte, after the save began */
            o->act[0] = 1;
            o->act[1] = 0x2F;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            o->act[3] = 0x3E;
            serialize_actor_state_message_candidate(o, 1);
#else
            StartAction(o, 0x2F);
#endif
            o->motionKind = 0x17;
        } else {
            D_00389745[0] = 2;
            o->motionKind = 0x1C;
            StartAction(o, 0x3E);
        }
        break;
    case 1:
        if (o->motionKind != 0x17) {
            D_00389745[0]++;
#ifndef VERSION_F2
            StartAction(o, 0x3E);
#endif
        }
        break;
    case 2:
        if (o->motionKind != 0x1C) {
            D_00389745[0] = 0xFF;
        }
        break;
    case 0xFF:
        return 1;
    }
    return 0;
}
