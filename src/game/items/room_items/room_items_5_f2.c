/* FILE 2 ONLY | game > items > room items > room_items_5_f2.c */
/* Items lying in the room: setting them up, placing and drawing them. */

#include "common.h"
#include "actorm.h"
#include "item.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "motionm.h"
#include "object.h"
#include "effect.h"

extern ItemSlot gRoomItems[];

void func_005657C0(void);
s32 func_00565B10(u16 room);
s32 func_00565CF0(u16 room);
void func_00566280(void);
s32 ItemSlot_TestFlags(u8 item, s32 flag);
void Item_LoadRoomFile(u16 room);

extern char D_007514D0[];

s32 sprintf(char *out, const char *format, ...);
void Item_LoadTypes(s32 *table);
void Item_LoadSpots(s32 *table);
void copy_counted_resource_property_rows(s32 *table);
void func_00567520(void);

char D_00751510[16] = "%s/item%03d.dat";

char D_00751520[16] = "item%03d.dat";

/* Reloads the room's item data: runs the loader func_00565CF0 or func_00565B10 for the current room
   (by is_session_offline), then the item file's, and, when bit 0 of the option byte is set, gives every owned item
   that can be picked up and has no count a count of one.
   File 2 only. */
void Item_ReloadRoom(void) {
    u16 room = gOptions.scenario;
    s32 i;

    func_005657C0();
    if (is_session_offline() == 1) {
        func_00565CF0(room);
    } else {
        func_00565B10(room);
    }
    Item_LoadRoomFile(room);
    if (gGame.unkC6 & 1) {
        ItemSlot *slot = gRoomItems;

        for (i = 0; i < 256; i++, slot++) {
            if (slot->active != 0 && slot->itemId != 0x20 && ItemSlot_TestFlags(i, 1) != 0 &&
                ItemSlot_TestFlags(i, 0x6000) != 0 && slot->count <= 0) {
                slot->count = 1;
            }
        }
    }
    func_00566280();
}

/* Loads the room's item data file (by the image decoder in mode 0, from the scenario archive otherwise) and hands
   its three tables (item types, item spots, property rows) to their loaders when present.
   File 2 only. */
void Item_LoadRoomFile(u16 room) {
    char name[0x40];
    void *buffer = (void *)gOptions.workMemory;
    s32 *header;

    if (gOptions.useArchives == 0) {
        sprintf(name, D_00751510, D_007514D0, room);
        if (gfx_decode_image_dispatch(name, buffer, 1, 0) == 0) {
            return;
        }
    } else {
        sprintf(name, D_00751520, room);
        if (read_room_file(name, buffer) == 0) {
            return;
        }
    }
    header = (s32 *)gOptions.unk60;
    if (header[0] != 0 && header[1] != 0) {
        Item_LoadTypes((s32 *)((u8 *)header + header[0]));
    }
    if (header[2] != 0 && header[3] != 0) {
        Item_LoadSpots((s32 *)(gOptions.unk60 + header[2]));
    }
    if (header[4] != 0 && header[5] != 0) {
        copy_counted_resource_property_rows((s32 *)(gOptions.unk60 + header[4]));
    }
}

/* Counts a timer down and, when it reaches zero, switches the entry to its next update routine.
   File 2 only. */
void func_005677F0(Obj250L *p) {
    s16 t;

    p->visible = 0;
    t = p->timer2 - 1;
    p->timer2 = t;
    if (t == 0) {
        p->visible = 1;
        p->update = func_00567520;
    }
}
