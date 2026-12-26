// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > menu_load_player_items_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 fills the item page of a player. */

#include "common.h"
#include "menu_load_player_items_f2.h"

/* Fills a cell from its item: its words, what it can do, and whether it is marked; then `rest`. */
#define FILL_CELL(c, rest) \
    fill_item_cell_text(&gRoomItems[c->itemId], c); \
    info = ItemSlot_GetInfo(c->itemId); \
    if (info == NULL) { \
        c->present = 0; \
    } else { \
        c->flags = info->flags; \
        c->unk4F = info->unkC; \
        c->loadKind = info->loadKind; \
        c->present |= (u8)(((u8)(c->icon != NULL ? c->icon[2] : 0) & 1) << 7); \
        rest \
    }

/* Fills the cells of a player's page with the items carried: the name of the character, each item with its picture,
   and where the cursor starts. Someone who has left shows what was kept of them.
   File 2 only. */
void Menu_LoadPlayerItems(UiScreen *s, s32 player, s32 a) {
    s32 n;
    ItemInfo *info;
    u16 *cursor;
    u16 *cursor2;
    ItemCarrier *p;
    InvCell *c;

    if (a == 1) {
        memset(s, 0, sizeof(UiScreen));
        s->sel = player;
        player = s->sel;
    }
    p = &gPlayers[player];
    gUiScreen->names[player][0] = 0;
    n = find_npc_model_name_index(D_47C8F8[player].v - 1);
    if (n >= 0) {
        strcpy(gUiScreen->names[player], get_alternate_character_name(n));
    }
    c = s->items[player];
    ((s16 *)s->storageCursor)[player] = -1;
    if (player != D_4912BD[0] && (p->flags & 0x70)) {
        gPlayerItemsHidden[player] = 1;
        gUiScreen->itemCursor[player] = 8;
        for (n = 0; n < gUiScreen->itemCursor[player]; n++, c++) {
            c->present = gWorldState.kept[player][n] != 0;
            if (c->present == 0) {
                memset(c, 0, sizeof(InvCell));
            } else {
                c->itemId = gWorldState.kept[player][n];
                FILL_CELL(c, ;)
            }
        }
    } else {
        gPlayerItemsHidden[player] = 0;
        if (player != D_4912BD[0] && p->character == 6) {
            gUiScreen->itemCursor[player] = 8;
            cursor = &s->storageCursor[player];
            for (n = 0; n < gUiScreen->itemCursor[player]; n++, c++) {
                if (n < 4) {
                    c->present = p->slots[n] != 0;
                } else {
                    c->present = p->slots[n + 1] != 0;
                }
                if (c->present == 0) {
                    memset(c, 0, sizeof(InvCell));
                } else {
                    if (n < 4) {
                        c->itemId = p->slots[n];
                    } else {
                        c->itemId = p->slots[n + 1];
                    }
                    FILL_CELL(c, if (c->itemId == p->inHand) { *cursor = p->inHand; })
                }
            }
        } else {
            gUiScreen->itemCursor[player] = 4;
            cursor2 = &s->storageCursor[player];
            for (n = 0; n < gUiScreen->itemCursor[player]; n++, c++) {
                c->present = p->slots[n] != 0;
                if (c->present == 0) {
                    memset(c, 0, sizeof(InvCell));
                } else {
                    c->itemId = p->slots[n];
                    FILL_CELL(c, if (c->itemId == p->inHand) { *cursor2 = p->inHand; })
                }
            }
        }
    }
    load_storage_cells(p);
}
