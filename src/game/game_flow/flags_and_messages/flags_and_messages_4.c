/* BOTH GAMES | game > game flow > flags and messages > flags_and_messages_4.c */
/* GAME.BIN: item type lookups, item slots and their objects, item operations from the other players, talk-condition
   counts, door interactions, and enemy and effect helpers. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
extern u8 D_004747C0[][0x60];
extern u8 D_00476DC5[];
extern u16 D_003065AC[];
void clear_room_flag_slot_three_and_notify(u8 row, u8 bit);
void *Zone_FindDoor(u8 id);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
extern u16 D_0048AFB0[][6];

/* Ends an interaction at a door: clears the room flag slots, and publishes interaction code 0x12. */
void finish_actor_interaction_and_clear_room_flags_candidate(DrawObjFull *o) {
    u8 *d;

    if (D_004747C0[(u8)o->unkAD0][1] != 0) {
        if (o->kind == D_0048BF60.unk1D) {
            clear_room_flag_slot_three_and_notify(D_003065AC[0], o->unkAD0);
        }
        D_00476DC5[D_0048BF60.unk1D] = 0;
        d = Zone_FindDoor(o->unkAD0);
        if (d != NULL) {
            if (d[0x30] == 0 && o->kind == D_0048BF60.unk1D) {
                clear_room_flag_slot_three_and_notify(d[0x44], d[0x48]);
            }
        }
        publish_actor_pending_interaction_code_candidate(o, 0x12);
    }
}

/* Publishes interaction code 0x12 or 0x27 for the actor, depending on its door's state, unless the actor is in one
   of three special states. */
void actor_interaction_completion_dispatch(DrawObjFull *o) {
    if (o->unkAB9 != 0x2B && o->unkAB9 != 0x2C && o->unkAB9 != 0x2A) {
        if (D_004747C0[(u8)o->unkAD0][1] != 0) {
            publish_actor_pending_interaction_code_candidate(o, 0x12);
        } else {
            u16 t = D_0048AFB0[D_003065AC[0]][0];

            if ((t & (1 << (u8)o->unkAD0)) == 0) {
                publish_actor_pending_interaction_code_candidate(o, 0x27);
            }
        }
    }
}
