/* File 2 game overlay: reload the items in a room. */
#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"

extern ItemSlot D_003967D0[];
void func_005657C0(void);
s32 func_00565B10(u16 room);
s32 func_00565CF0(u16 room);
void func_00566280(void);
s32 is_idle(void);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
void Item_LoadRoomFile(u16 room);

/* Reloads the room's item data: runs the two loaders for the current room, and, when bit 0 of the option byte is set, gives every
   owned item that can be picked up and has no count a count of one. */
void Item_ReloadRoom(void) {
    u16 room = D_00306590.unk1A;
    s32 i;

    func_005657C0();
    if (is_idle() == 1) {
        func_00565CF0(room);
    } else {
        func_00565B10(room);
    }
    Item_LoadRoomFile(room);
    if (D_0048BF60.unkC6 & 1) {
        ItemSlot *slot = D_003967D0;

        for (i = 0; i < 0x100; i++, slot++) {
            if (slot->active != 0 && slot->unk6 != 0x20 && ItemSlot_TestFlags(i, 1) != 0 && ItemSlot_TestFlags(i, 0x6000) != 0 && slot->unk24 <= 0) {
                slot->unk24 = 1;
            }
        }
    }
    func_00566280();
}
