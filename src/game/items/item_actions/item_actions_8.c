/* BOTH GAMES | game > items > item actions > item_actions_8.c */
/* Giving, taking and swapping items between characters and the room. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

void ItemSlot_PutAway(u8 slot);
s8 remap_active_resource_content_zero_one_b(s8 slot);
extern u8 D_00476890[];
extern u8 D_00476888[];
extern u8 gPlayers[];
extern u16 gRoomItemId[];
extern u16 D_0038968E[];
extern u16 D_00389690[];
void Log_EventRecordWithValues(u16 id, u16 a, u16 b);
s32 is_locally_controlled_actor(DrawObjFull *o);

#ifdef VERSION_F1
/* Remaps a special item's content and puts it away if it is the item in hand. Mode 0 acts only for the player's own actor and mode 1 only for others; logs the change in the actor's item-action word.
   File 1 only. */
s32 remap_item_content(DrawObjFull *o, s32 mode, s8 slot) {
    s32 result;

    if (o->type != 1) {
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
    }
    result = remap_active_resource_content_zero_one_b(slot);
    switch (result) {
    case 1:
        if (o->handItem == (u8)slot) {
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        break;
    }
    if ((u8)mode == 1) {
        return result;
    }
    o->itemEvents |= 0x8000;
    o->itemA = slot;
    return result;
}
#endif

#ifdef VERSION_F2
extern u8 D_0047B7F8[]; /* File 2: a player's npcModel, by player record */
#endif

/* Counts an acquisition for statistics: when the owner is not in the excluded states, the local machine reports the item taken from it and the item given to the actor.
   File 2 player records are 0x1100 bytes, it tests other status bits, and logs full character codes.
   Both games. */
void report_item_transfer(DrawObjFull *o, s32 owner, s32 item) {
    s32 index;

    if (owner != 0) {
        index = (u8)owner;
        if (!(*(s32 *)(D_00476890 + index * VER(0x10E0, 0x1100)) & VER(0x5E4, 0x3F0))) {
            if (is_locally_controlled_actor(o) == 1) {
                D_00389690[0]++;
#ifdef VERSION_F2
                /* File 2 logs the owner's full character code */
                Log_EventRecordWithValues(0xB, gRoomItemId[(u8)item * 30],
                    (u16)(((D_00476888[index * 0x1100] & 0xF) << 12) | (*(u16 *)(D_0047B7F8 + index * 0x1100) & 0xFFF)));
#else
                Log_EventRecordWithValues(0xB, gRoomItemId[(u8)item * 30], D_00476888[index * 0x10E0]);
#endif
            }
            if (is_locally_controlled_actor((DrawObjFull *)(gPlayers + (index - 1) * VER(0x10E0, 0x1100))) == 1) {
                D_0038968E[0]++;
#ifdef VERSION_F2
                Log_EventRecordWithValues(0xA, gRoomItemId[(u8)item * 30],
                    (u16)(((o->character & 0xF) << 12) | (o->npcModel & 0xFFF)));
#else
                Log_EventRecordWithValues(0xA, gRoomItemId[(u8)item * 30], o->character);
#endif
            }
        }
    } else if (is_locally_controlled_actor(o) == 1) {
        Log_EventRecordWithValues(0x20, gRoomItemId[(u8)item * 30], 0);
    }
}
