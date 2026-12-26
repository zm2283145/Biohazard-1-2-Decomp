// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > item_menu_fill_cells_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* What File 2 puts into the cells of the item menu. */

#include "common.h"
#include "item_menu_fill_cells_f2.h"

/* Fills the cells of a player's side of the menu with what the player carries, and our own box with what is in it.
   File 2 only. */
void ItemMenu_FillCells(s32 who) {
    DrawObjFull *p = &gPlayers[who];
    u8 *items;
    InvCell *cell;
    s32 i;
    InvCell *boxCell;
    u8 *box;
    u8 *box9;

    cell = gUiScreen->items[who];
    if (gPlayerItemsHidden[who] == 1) {
        items = gWorldState.bankIds[who];
    } else {
        items = p->items;
    }
    if (who != gGamePlayerNo[0] && p->character == CHARACTER_YOKO && gPlayerItemsHidden[who] != 1) {
        for (i = 0; i < 4; i++) {
            if (*items != 0) {
                fill_item_cell_text(&gRoomItems[*items], cell);
            } else {
                memset(cell, 0, sizeof(InvCell));
            }
            items++;
            cell++;
        }
        items = &p->extraItems[1];
        for (; i < gUiScreen->itemCursor[who]; i++) {
            if (*items != 0) {
                fill_item_cell_text(&gRoomItems[*items], cell);
            } else {
                memset(cell, 0, sizeof(InvCell));
            }
            items++;
            cell++;
        }
    } else {
        for (i = 0; i < gUiScreen->itemCursor[who]; i++) {
            if (*items != 0) {
                fill_item_cell_text(&gRoomItems[*items], cell);
            } else {
                memset(cell, 0, sizeof(InvCell));
            }
            items++;
            cell++;
        }
        if (who == gGamePlayerNo[0]) {
            boxCell = gUiScreen->storage;
            box9 = p->extraItems;
            for (i = 0; i < 32; i++) {
                if (*box9 != 0) {
                    fill_item_cell_text(&gRoomItems[*box9], boxCell);
                } else {
                    memset(boxCell, 0, sizeof(InvCell));
                }
                box9++;
                boxCell++;
            }
        }
    }
}
