/* BOTH GAMES | game > scripts > script_op_select_resource.c */
/* The room script command that selects a player's attached resource by item id. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "ver.h"

extern DrawObjFull gPlayers[];
extern ItemSlot gRoomItems[];
extern s8 D_0023BE14;
void select_actor_attached_resource_candidate(DrawObjFull *o, u8 v);

/* script_op_select_actor_resource_by_id_candidate: room script command, select actor resource by ID.
   Script op: selects the attached resource of player args[0] when the item id args[1] is in one of that player's item
   slots; ids 400 to 420 (400 to 417 in File 2) are looked up in the extra item list at 0xC88, the others in the
   four-slot list.
   Both games. */
s32 script_op_select_actor_resource_by_id_candidate(s8 *args) {
    s8 who = args[0];
    s16 id = *(s16 *)(args + 4);
    DrawObjFull *obj;
    u8 slot;
    s32 i;

    if (who < 0 || id < 0) {
        return 0;
    }
    if (who < D_0023BE14) {
        obj = &gPlayers[who];
        if (obj->active == 0) {
            return 0;
        }
        if (id >= 400 && id < VER(421, 418)) {
        for (i = 0; i < 32; i++) {
            slot = obj->extraItems[i];
            if (slot != 0 && id == gRoomItems[slot].itemId) {
                select_actor_attached_resource_candidate(obj, slot);
                break;
            }
        }
        } else {
        for (i = 0; i < 4; i++) {
            slot = obj->items[i];
            if (slot != 0 && id == gRoomItems[slot].itemId) {
                select_actor_attached_resource_candidate(obj, slot);
                break;
            }
        }
        }
    }
    return 0;
}

/* script_op_select_actor_type_resource_candidate: room script command, select actor type resource.
   Script command: for the player of character args[0], selects the attached resource of the first slot whose record id
   equals args[2]; ids 400 to 420 (400 to 417 in File 2) are looked up in the extra item list, the others in the
   four-slot list. File 1 stops at the first extra-list hit, File 2 goes on to the next player. Returns 0.
   Both games. */
s32 script_op_select_actor_type_resource_candidate(s8 *args) {
    s8 who = args[0];
    s16 id = *(s16 *)(args + 4);
    s32 n;
    DrawObjFull *obj;
    u8 slot;
    s32 i;

    if (who < 0 || id < 0) {
        return 0;
    }
    obj = gPlayers;
    for (n = 0; n < D_0023BE14; n++, obj++) {
        if (obj->active == 0 || obj->character != who) {
            continue;
        }
        if (id >= 400 && id < VER(421, 418)) {
            for (i = 0; i < 32; i++) {
                slot = obj->extraItems[i];
                if (slot != 0 && id == gRoomItems[slot].itemId) {
                    select_actor_attached_resource_candidate(obj, slot);
#ifdef VERSION_F2
                    break;   /* File 2 goes on to the next player */
#else
                    return 0;
#endif
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                slot = obj->items[i];
                if (slot != 0 && id == gRoomItems[slot].itemId) {
                    select_actor_attached_resource_candidate(obj, slot);
                    break;
                }
            }
        }
    }
    return 0;
}
