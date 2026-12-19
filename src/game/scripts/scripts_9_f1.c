// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* FILE 1 ONLY | game > scripts > scripts_9_f1.c */
/* GAME.BIN: the room's four light sets (made lights by script ops), and the room objects' places
   on their grid: their things, areas, collision and pushing. */

#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"
#include "thing.h"
#include "roomslot.h"
extern RoomExtraSlot gRoomObjects[32];

/* script_op_set_resource_flag10: room script command, set resource flag 10.
   Script op: the room's extra thing args[0] (0-0x1F) gets flag 0x10.
   File 1 only. */
s32 script_op_set_resource_flag10(u8 *args) {
    u8 id = args[0];
    s16 i;
    RoomExtraSlot *s;

    if (id < 0 || id >= 0x20) {
        return 0;
    }
    for (i = 0, s = gRoomObjects; i < 32; i++, s++) {
        if (s->used != 0 && s->unk2[0] == id) {
            s->flags |= 0x10;
            break;
        }
    }
    return 0;
}
