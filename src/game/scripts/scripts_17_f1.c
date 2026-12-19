/* FILE 1 ONLY | game > scripts > scripts_17_f1.c */
/* GAME.BIN (File 1 only): script ops and small helpers of the 0x6C000 to 0x6D000 range. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"

/* The arguments of the item script ops: each value sits in the low half of a four byte slot. */
typedef struct {
    s16 player; /* 0x00: the player's slot */
    u8 pad2[2];
    s16 item;   /* 0x04 */
    u8 pad6[2];
    s16 param;  /* 0x08: handed to the item slot as it is made */
    u8 padA[2];
    s16 count;  /* 0x0C */
} GiveItemArgs;
extern DrawObjFull gPlayers[];
extern s8 D_0023BE14;
ItemSlot *ItemSlot_NewOwned(u16 who, u16 id, s16 count);
void func_00836C40(DrawObjFull *obj, u8 item, s16 count);

/* script_op_give_slot_partner_item: room script command, give slot partner item.
   Script op: gives the item args->item to the computer-controlled partner in player slot args->player.
   File 1 only. */
s32 script_op_give_slot_partner_item(GiveItemArgs *args) {
    s16 who = args->player;
    s16 id = args->item;
    s16 param = args->param;
    s16 count = args->count;
    DrawObjFull *obj;
    ItemSlot *item;

    if (id < 0) {
        return 0;
    }
    if (who < 0 || who >= D_0023BE14) {
        return 0;
    }
    obj = &gPlayers[who];
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(who, id, param);
    if (item == NULL) {
        return 0;
    }
    func_00836C40(obj, item->index, count);
    return 0;
}

/* script_op_give_partner_item: room script command, give partner item.
   Script op: gives the item args[2] (count args[6]) to the computer-controlled partner whose character is args[0].
   File 1 only. */
s32 script_op_give_partner_item(s16 *args) {
    s8 who = args[0];
    s16 arg = args[4];
    s16 count = args[6];
    DrawObjFull *obj = NULL;
    ItemSlot *item;
    s32 i;
    s16 id = args[2];

    if (id < 0) {
        return 0;
    }
    if (who < 0 || who > 7) {
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++) {
        DrawObjFull *p = &gPlayers[i];

        if (p->active != 0 && who == p->character) {
            obj = p;
            break;
        }
    }
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(i, id, arg);
    if (item == NULL) {
        return 0;
    }
    func_00836C40(obj, item->index, count);
    return 0;
}
