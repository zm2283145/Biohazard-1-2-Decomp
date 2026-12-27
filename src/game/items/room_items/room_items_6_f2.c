/* FILE 2 ONLY | game > items > room items > room_items_6_f2.c */
/* Items lying in the room: setting them up, placing and drawing them. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
extern u8 gOptionsWorkMemory[];
extern u8 D_003065A7[];

s32 sprintf(char *buf, const char *fmt, ...);
ItemSlot *ItemSlot_New(s8 a, u16 place, u16 id);

void func_0058A830(u8 index);

char D_007514B0[32] = "%s/item%03d%02d.tbl";

char D_007514D0[32] = "data/rom/scene/item_set";

char D_007514F0[32] = "item%03d%02d.tbl";

/* Loads the room's random placement file for a random variant and, for each group of three {id, count, weight}, rolls
   once and creates the one entry its weight range covers.
   File 2 only. */
s32 func_00565B10(u16 room) {
    s32 table;
    s32 left;
    s32 i;
    s32 n;
    u8 *pick;
    u8 *spot;
    s32 *buf;
    s32 k;
    s32 r;
    ItemSlot *e;
    char name[0x40];

    table = *(u8 *)&gGameDifficulty * 4 + (random_number(2) & 3);
    r = random_number(0) % 100;
    buf = *(s32 **)gOptionsWorkMemory;

    if (*(s8 *)D_003065A7 == 0) {
        sprintf(name, D_007514B0, D_007514D0, room, table);
        if (gfx_decode_image_dispatch(name, buf, 1, 0) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_007514F0, room, table);
        if (read_room_file(name, buf) == 0) {
            return 0;
        }
    }
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 0xC) {
        pick = spot;
        left = r;
        for (k = 0; k < 3; k++, pick += 4) {
            left -= pick[3];
            if (left < 0) {
                if (*(u16 *)pick != 0xFFFF) {
                    e = ItemSlot_New(0, i + 1, 0);
                    if (e != NULL) {
                        e->itemId = *(u16 *)pick;
                        e->count = pick[2];
                        e->flags = 0x800;
                        if (e->itemId == 0xA0) {
                            *(s16 *)e->unk26 = *(u8 *)&gOptionsHalfRate != 0 ? 0x12C : 0x258;
                        }
                    }
                }
                break;
            }
        }
    }
    return 1;
}

/* Loads the room's fixed placement file and creates an item slot for every entry that names an item; stops when the
   slots run out.
   File 2 only. */
s32 func_00565CF0(u16 room) {
    char name[0x40];
    ItemSlot *e;
    s32 lang = *(u8 *)&gGameDifficulty + 0x10;
    s32 i;
    s32 n;
    u8 *spot;
    s32 *buf = *(s32 **)gOptionsWorkMemory;

    if (*(s8 *)D_003065A7 == 0) {
        sprintf(name, D_007514B0, D_007514D0, room, lang);
        if (gfx_decode_image_dispatch(name, buf, 1, 0) == 0) {
            return 0;
        }
    } else {
        sprintf(name, D_007514F0, room, lang);
        if (read_room_file(name, buf) == 0) {
            return 0;
        }
    }
    n = buf[1];
    if (buf[0] != 4 || n == 0) {
        return 0;
    }
    spot = (u8 *)(buf + 2);
    for (i = 0; i < n; i++, spot += 4) {
        if (*(u16 *)spot != 0xFFFF) {
            e = ItemSlot_New(0, i + 1, 0);
            if (e == NULL) {
                break;
            }
            e->itemId = *(u16 *)spot;
            e->count = spot[2];
            e->flags = 0x800;
            if (e->itemId == 0xA0) {
                *(s16 *)e->unk26 = *(u8 *)&gOptionsHalfRate != 0 ? 0x12C : 0x258;
            }
        }
    }
    return 1;
}

/* In scene 0xF, counts down each item 0x2CF7 that lies in a room and runs func_0058A830 on it at 0 while the session is
   up.
   File 2 only. */
void func_00566DA0(void) {
    s32 i;
    ItemSlot *a;

    if (gOptions.scenario == 0xF) {
        a = gRoomItems;
        for (i = 0; i < 256; i++, a++) {
            if (a->active != 0 && (a->flags & 1) && a->itemId == 0x2CF7) {
                if (a->count > 0) {
                    a->count--;
                }
                if (is_session_up() != 0 && a->count == 0) {
                    func_0058A830(i);
                }
            }
        }
    }
}
