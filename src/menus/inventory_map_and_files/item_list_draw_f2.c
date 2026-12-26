// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > item_list_draw_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's item screen: the column of one player's items. */

#include "item_list_draw_f2.h"


/* Draws a player's items in a column of the item screen, under that player's name: the icons two by two, and the item
   carried apart. While the local player chooses an item for a container, that one's cells are drawn instead. Notes the
   cells the cursor is on and was on.
   Runs when draw_player_item_panel calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void ItemScreen_DrawPlayerItems(s32 who, s32 column) {
    PickedCell *slot = &D_0076A544;
    s32 rows;
    DrawObjFull *p;
    s32 row;
    s32 col;
    s32 n;
    InvCell *cell;
    PickedCell *cursor = &D_0076A538;
    s32 chosen;

    p = &gPlayers[who];
    cell = D_0023BFBC->items[who];
    set_font_square_size(15);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    if (strlen(D_0023BFBC->names[who]) != 0) {
        set_active_font_cursor_xy(D_0024A228[column], 0x3A);
        draw_text_at_cursor(D_0023BFBC->names[who]);
    }
    if (D_00720B81[0] != 1 || who != gGamePlayerNo[0]) {
        rows = D_0023BFBC->itemCursor[who] / 2;
        if (D_0023BFBC->itemCursor[who] % 2 != 0) {
            rows++;
        }
        flSetRenderState(4, D_00723EB4[0]);
        set_font_square_size(18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80508080);
        if (who == D_0023BFBC->sel) {
            cursor->on = 0;
            slot->on = 0;
        }
        for (row = 0, n = 0; row < rows; row++) {
            for (col = 0;; col++, cell++) {
                chosen = 0;
                if (who == D_0023BFBC->sel) {
                    if (who == D_0023BFBC->sel && n == D_0023BFBC->cursor) {
                        chosen = 1;
                        cursor->on = 1;
                        cursor->who = who;
                        cursor->cell = cell;
                    }
                    if (D_0023BFBC->step == 2 && D_0023BFBC->slot == n) {
                        chosen = 1;
                        slot->on = 1;
                        slot->who = who;
                        slot->cell = cell;
                    }
                }
                draw_item_icon_entry(col, D_0073FF60[n % 2 + column * 2], D_0024A218[n / 2], (IconEntry *)cell, chosen,
                                     who == D_0023BFBC->sel);
                n++;
                if (col == 0 && (((IconEntry *)cell)->used & 0x80)) {
                    break;
                }
                if (col == 1) {
                    break;
                }
            }
            cell++;
        }
        draw_local_extra_storage_icon(p);
    } else {
        rows = (D_00740A31[p->character][0] - 1) / 2;
        flSetRenderState(4, D_00723EB4[0]);
        set_font_square_size(18);
        set_active_font_palette_index(0);
        set_active_font_packed_rgba(0x80508080);
        cell = D_0023BFBC->storage;
        cell++;
        if (p->character != CHARACTER_CINDY) {
            for (row = 0, n = 0; row < rows; row++) {
                for (col = 0;; col++, cell++) {
                    chosen = 0;
                    if (n == D_0023BFBC->cursor) {
                        chosen = 1;
                        cursor->on = 1;
                        cursor->who = who;
                        cursor->cell = cell;
                    }
                    draw_item_icon_entry(col, D_0073FF60[n % 2 + column * 2], D_0024A218[n / 2], (IconEntry *)cell,
                                         chosen, 1);
                    n++;
                    if (col == 1) {
                        break;
                    }
                }
                cell++;
            }
        } else {
            for (row = 0, n = 0; row < rows; row++) {
                for (col = 0;; col++) {
                    chosen = 0;
                    if (n == D_0023BFBC->cursor) {
                        chosen = 1;
                        cursor->on = 1;
                        cursor->who = who;
                        cursor->cell = cell;
                    }
                    draw_item_icon_entry(col, D_0073FF60[n % 2 + column * 2], D_0024A218[n / 2], (IconEntry *)cell,
                                         chosen, 1);
                    cell += 9;
                    n++;
                    if (col == 1) {
                        break;
                    }
                }
            }
        }
    }
}
