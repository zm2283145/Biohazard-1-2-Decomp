/* FILE 1 ONLY | menus > inventory map and files > files_and_map_9_f1.c */
/* File 1's drafts for the menu: the item cursor placement (place_inventory_cursor) and the tab strip
   (draw_screen_tab_strip).
   Each sits under NON_MATCHING with a line on what differs; the original assembly still builds. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "menu_ver.h"

/* One row of the in-game item menu's lists (0x98 bytes, 0xB8 in the US and PAL builds); bit 7 of its first byte makes it a double-width entry. */
typedef struct {
    u8 flags;
    u8 pad1[0x97 + INVCELL_EXTRA];
} ItemMenuRow;

/* The item menu's state as the cursor placement reads it: twelve rows for each of four players, then two more rows. */
typedef struct {
    u8 pad0[0x20];
    ItemMenuRow rows[51];   /* 0x20 */
    u8 pad1E68[MENU_AT(0x3109) - 0x20 - 51 * sizeof(ItemMenuRow)];
    u8 itemCursor[4];       /* 0x3109 (MENU_AT): per player, the item cursor */
} ItemMenu;

extern u32 D_0023BE14;          /* how many players */
extern ItemMenu *D_0023BFBC;
extern s16 D_006FFC80[];        /* where each player's item list starts (x, y) */
extern s16 D_006FFC82[];
extern u8 D_00720B80[];
extern u16 gOptionsScenario[];
extern DrawObjFull gPlayers[];
s32 test_any_room_owner_by_session_mode(s32 player);

s16 D_006FFC80[8] = {
    500, 60, 268, 60, 150, 60, 32, 60,
};

/* Works out where the item menu's cursor sits on screen for list entry `entry` of player `player` and stores it, with
   the entry's double-width flag, in one of the menu's two cursor records (`second` picks which); `which` picks the
   list the entry belongs to. The player's list starts lower the more other players in the room come before it.
   File 1 only. */
void place_inventory_cursor(s32 entry, u8 *outEntry, s32 player, s32 which, s32 second) {
    u32 p;
    ItemMenuRow *row;
    s32 cnt;
    s16 before;
    s32 i;
    u8 *ui;
    s16 x;
    s16 y;
    s16 firstX;
    s32 count;
    s32 col;

    if (player == gGame.playerNo) {
        before = 0;
    } else {
        cnt = 0;
        for (p = 0; p < D_0023BE14; p++) {
            if (p == gGame.playerNo) {
                continue;
            }
            if (test_any_room_owner_by_session_mode(p) == 1 && gOptionsScenario[1] == (u16)gPlayers[p].room) {
                cnt++;
            }
            if (p == player) {
                break;
            }
        }
        before = cnt;
    }

    ui = D_00720B80;
    if (which == 0) {
        firstX = D_006FFC80[before * 2] - 2;
        col = 0;
        y = D_006FFC82[before * 2] + 0x30;
        row = &D_0023BFBC->rows[player * 12];
        x = firstX;
        count = (u8)entry;
        if (count >= 4) {
            x = D_006FFC80[0] - 2;
            y = D_006FFC82[0] + 0x30;
            x += 0x34;
            y += (s16)((D_0023BFBC->itemCursor[player] / 2) * 0x34 + 4);
        } else {
            for (i = 0; i < count; i++) {
                if (row->flags & 0x80) {
                    y += 0x34;
                    x = firstX;
                    col += 2;
                } else {
                    if (col % 2 == 0) {
                        x += 0x34;
                    } else {
                        y += 0x34;
                        x = firstX;
                    }
                    col++;
                }
                row++;
            }
        }
    } else if (which == 1) {
        row = &D_0023BFBC->rows[49];
        x = D_006FFC80[0] - 2;
        y = D_006FFC82[0] + 0x30;
        x += 0x34;
        y += (s16)((D_0023BFBC->itemCursor[player] / 2) * 0x34 + 4);
    } else {
        firstX = D_006FFC80[0] - 2;
        col = 0;
        x = firstX;
        y = D_006FFC82[0] + 0x30;
        row = &D_0023BFBC->rows[50];
        for (i = 0; i < (u8)entry; i++) {
            if (row->flags & 0x80) {
                y += 0x34;
                x = firstX;
                col += 2;
            } else {
                if (col % 2 == 0) {
                    x += 0x34;
                } else {
                    y += 0x34;
                    x = firstX;
                }
                col++;
            }
            row++;
        }
    }

    if (second == 0) {
        ui[0xC] = entry;
        if (row->flags & 0x80) {
            ui[0xD] = 1;
        } else {
            ui[0xD] = 0;
        }
        *(s16 *)&ui[0xE] = x;
        *(s16 *)&ui[0x10] = y;
    } else {
        ui[0x12] = entry;
        if (row->flags & 0x80) {
            ui[0x13] = 1;
        } else {
            ui[0x13] = 0;
        }
        *(s16 *)&ui[0x14] = x;
        *(s16 *)&ui[0x16] = y;
        ui[0x23] = 1;
    }
    *outEntry = entry;
}

extern u16 gOptionsScenario[];
#undef MATS_SLOT
