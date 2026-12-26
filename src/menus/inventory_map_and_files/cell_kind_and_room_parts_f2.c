// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > cell_kind_and_room_parts_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's item menu and map: what list a cell opens, and which parts of the map a room has. */

#include "common.h"
#include "cell_kind_and_room_parts_f2.h"

/* Which list of choices a cell of the menu opens: 0 when it is empty, or when its item cannot be used while the
   character is held.
   Runs when ItemMenu_Run calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 ItemMenu_GetCellListKind(s32 idx, s32 storage) {
    DrawObjFull *me = &gPlayers[gGamePlayerNo[0]];
    MenuCell *c;
    s32 v;

    if (storage == 0) {
        c = &((MenuScreenCells *)D_0024B22C)->cell[D_0024B22C[5]][idx];
    } else {
        c = &((MenuScreenStorage *)D_0024B22C)->storage[idx];
    }
    if (c->present == 0) {
        v = 0;
    } else if (((c->flags & 2) || (c->flags & 0x400) || (c->flags & 0x800)) &&
               (me->motionKind == 0x17 || me->motionKind == 0x1C)) {
        v = 0;
    } else {
        v = ItemSlot_GetInfo(c->id)->loadKind;
    }
    D_00723F98[0] = v;
    return v;
}

/* Lists the parts of the map that belong to the room we are in.
   Runs when mark_room_seen calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void list_room_map_parts(s32 room, s32 *parts) {
    MapScreenRooms *st = &gMapScreen;
    MapFloorParts *f;
    DrawObjFull *p;
    u8 *q;
    s32 n;
    s32 k;
    s32 cnt;
    u8 id;

    if (D_00720AB8[0] == 0) {
        return;
    }
    if (scenario_silences_map_close() == 0) {
        if (get_session_mode_byte() == 1) {
            p = &gPlayers[gGamePlayerNo[0]];
        } else {
            p = &gPlayers[0];
        }
        f = st->floors;
        /* match: find_floor_of_room has no prototype here: File 2's takes the height as a full int. */
        n = find_floor_of_room((u8)room, (s32)p->pos[1]);
        if (n == -1) {
            return;
        }
        f += n;
        q = (u8 *)(f->parts + gMapFile[0]);
        cnt = f->nparts;
        for (k = 0; k < cnt; k++, q += 6) {
            id = st->rooms[q[0]].id;
            if (id != 0 && gOptions.room == id) {
                *parts++ = q[1];
            }
        }
    }
}
#endif
