// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > place_inventory_cursor_f2.c */
#define UPSTREAM_F2_PORT_2 1
#define gItemSelection D_00720B80
#define gItemListCorner D_00740A90
#define gItemListTop D_00740A92
#include "common.h"
/* Where the item cursor sits on the item screen.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "place_inventory_cursor.h"

/* From one cell to the next, across and down, in dots. */
#define CELL_STEP 0x34

s16 D_00740A90[4][2] = {
    {500, 60},
    {268, 60},
    {150, 60},
    {32, 60},
};

/* Counts the players before a player in this room: the place of its list on the screen (0 for this machine's own).

   Games: Both games.
   Versions: Japanese. */
static inline s32 row_of(s32 player) {
    u32 i;
    s32 n;

    if (player == gGame.playerNo) {
        return 0;
    }
    n = 0;
    for (i = 0; i < gCharacterCount; i++) {
        if (i == gGame.playerNo) {
            continue;
        }
        if (test_any_room_owner_by_session_mode(i) == 1 && gOptions.room == gPlayers[i].room) {
            n++;
        }
        if (i == player) {
            break;
        }
    }
    return (s16)n;
}

/* Works out where the item cursor sits on the item screen, for an entry of a player's list, and stores it with the
   entry's double-width mark (an item that takes a whole row) in one of the two cursor records (second picks which).
   which picks the list: 0 the player's own items, 1 and 2 the two extra ones. The cells lie two to a row; from the
   fourth entry on the cursor sits by the item cursor's own row. The player's list sits lower the more other players
   in the same room come before them. Runs while the item menu is open, each time the cursor moves.
   Name: worked out from what it does.
   match: row is used again as the number of cells gone by, as the original's registers show; the cast keeps the
   answer of row_of in a step of its own.

   Games: Both games.
   Versions: Japanese. */
void place_inventory_cursor(u8 entry, u8 *outEntry, s32 player, s32 which, s32 second) {
    s16 list;
    InvCell *cell;
    CursorPlaces *places;
    s16 x;
    s16 y;
    s16 left;
    s32 i;
    s32 row;
    s32 count;

    row = (s32)row_of(player);
    places = &gItemSelection;
    if (which == 0) {
        list = row;
        left = LIST_LEFT(list) - 2;
        row = 0;
        x = left;
        y = LIST_TOP(list) + 0x30;
        cell = &gUiScreen->items[0][player * 12];
        count = (u8)entry;
        if (!(count < 4)) {
            x = LIST_LEFT(0) - 2;
            y = LIST_TOP(0) + 0x30;
            x += CELL_STEP;
            y += (s16)((gUiScreen->itemCursor[player] / 2) * CELL_STEP + 4);
        } else {
            for (i = 0; i < count; i++) {
                if (cell->present & 0x80) {
                    y += CELL_STEP;
                    x = left;
                    row += 2;
                } else {
                    if (row % 2 == 0) {
                        x += CELL_STEP;
                    } else {
                        y += CELL_STEP;
                        x = left;
                    }
                    row++;
                }
                cell++;
            }
        }
    } else if (which == 1) {
        /* extra list 1 (cell 49): beside the item cursor */
        cell = &gUiScreen->items[0][49];
        x = LIST_LEFT(0) - 2;
        y = LIST_TOP(0) + 0x30;
        x += CELL_STEP;
        y += (s16)((gUiScreen->itemCursor[player] / 2) * CELL_STEP + 4);
    } else {
        /* extra list 2 (cell 50 on): counted out from the first list's corner */
        row = 0;
        left = LIST_LEFT(0) - 2;
        y = LIST_TOP(0) + 0x30;
        cell = &gUiScreen->items[0][50];
        i = 0;
        x = left;
        for (; i < (u8)entry; i++) {
            if (cell->present & 0x80) {
                y += CELL_STEP;
                x = left;
                row += 2;
            } else {
                if (row % 2 == 0) {
                    x += CELL_STEP;
                } else {
                    y += CELL_STEP;
                    x = left;
                }
                row++;
            }
            cell++;
        }
    }
    if (second == 0) {
        places->first.entry = entry;
        if (cell->present & 0x80) {
            places->first.wide = 1;
        } else {
            places->first.wide = 0;
        }
        places->first.x = x;
        places->first.y = y;
    } else {
        places->second.entry = entry;
        if (cell->present & 0x80) {
            places->second.wide = 1;
        } else {
            places->second.wide = 0;
        }
        places->second.x = x;
        places->second.y = y;
        places->secondShown = 1;
    }
    *outEntry = entry;
}
