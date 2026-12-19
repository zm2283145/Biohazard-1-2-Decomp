// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > items > items_4_f2.c */
/* GAME.BIN (File 2): small per-frame and setup helpers of the room's things, items and tables. */

#include "common.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
extern DrawObjFull gPlayers[];

/* Reserves item slot `slot` for the player (player + 1) when the slot is in use and the player's flags do not have
   0x2000000.
   File 2 only. */
void func_00585B80(u8 slot, u8 player) {
    ItemSlot *e = &gRoomItems[slot];

    if (e->active != 0 && !(gPlayers[player].flags & 0x02000000)) {
        e->reservedBy = player + 1;
    }
}
