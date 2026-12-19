/* FILE 1 ONLY | menus > inventory map and files > files_and_map_9_f1.c */
/* File 1's drafts for the menu: the item cursor placement (place_inventory_cursor) and the tab strip
   (draw_screen_tab_strip).
   Each sits under NON_MATCHING with a line on what differs; the original assembly still builds. */

#include "common.h"
#include "object.h"
#include "clearbytes.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "thing.h"
extern u16 gOptionsScenario[];

/* One row of the in-game item menu's lists (0x98 bytes); bit 7 of its first byte makes it a double-width entry. */
typedef struct {
    u8 flags;
    u8 pad1[0x97];
} ItemMenuRow;

/* The item menu's state as the cursor placement reads it: twelve rows for each of four players, then two more rows. */
typedef struct {
    u8 pad0[0x20];
    ItemMenuRow rows[51];   /* 0x20 */
    u8 pad1E68[0x3109 - 0x1E68];
    u8 itemCursor[4];       /* 0x3109: per player, the item cursor */
} ItemMenu;

extern u32 D_0023BE14;          /* how many players */
extern s16 D_006FFC80[][2];     /* where each player's item list starts (x, y) */
extern u8 D_00720B80[];
extern u16 gOptionsScenario[];
extern DrawObjFull gPlayers[];
s32 test_any_room_owner_by_session_mode(s32 player);

#define LIST_X(n) ((s16)(D_006FFC80[n][0] - 2))
#define LIST_Y(n) ((s16)(D_006FFC80[n][1] + 0x30))
#define ROW_STEP 0x34
/* Works out where the item menu's cursor sits on screen for list entry `entry` of player `player` and stores it, with
   the entry's double-width flag, in one of the menu's two cursor records (`second` picks which); `which` picks the
   list the entry belongs to. The player's list starts lower the more other players in the room come before it.
   File 1 only. */
#ifdef NON_MATCHING /* REG-ONLY, 221 words off, confidence high: asm read in full; the three list cases repeat the same counting loop, which the original writes out each time with its own s16 truncations; next: write the loops out and keep x and y as s16 locals */
void place_inventory_cursor(s32 entry, u8 *outEntry, u8 player, s32 which, s32 second) {
    ItemMenu *menu;
    ItemMenuRow *row;
    s16 before = 0;
    s16 x;
    s16 y;
    s32 firstX;
    s32 count;
    s32 col;
    s32 i;
    u32 p;

    if (player != gGame.playerNo) {
        for (p = 0; p < D_0023BE14; p++) {
            if (p == gGame.playerNo) {
                continue;
            }
            if (test_any_room_owner_by_session_mode(p) == 1 && gOptionsScenario[1] == gPlayers[p].room) {
                before++;
            }
            if (p == player) {
                break;
            }
        }
    }

    menu = (ItemMenu *)D_0023BFBC;
    count = (u8)entry;
    if (which == 0) {
        row = &menu->rows[player * 12];
        x = LIST_X(before);
        y = LIST_Y(before);
        firstX = x;
        if (count >= 4) {
            row = &menu->rows[player * 12];
            x = LIST_X(0) + ROW_STEP;
            y = LIST_Y(0) + (s16)((menu->itemCursor[player] >> 1) * ROW_STEP + 4);
        } else {
            col = 0;
            for (i = 0; i < count; i++) {
                if (row->flags & 0x80) {
                    x = firstX;
                    y += ROW_STEP;
                    col += 2;
                } else {
                    if ((col & 1) == 0) {
                        x += ROW_STEP;
                    } else {
                        x = firstX;
                        y += ROW_STEP;
                    }
                    col++;
                }
                row++;
            }
        }
    } else if (which == 1) {
        row = &menu->rows[49];
        x = LIST_X(0) + ROW_STEP;
        y = LIST_Y(0) + (s16)((menu->itemCursor[player] >> 1) * ROW_STEP + 4);
    } else {
        row = &menu->rows[50];
        x = LIST_X(0);
        y = LIST_Y(0);
        firstX = x;
        col = 0;
        for (i = 0; i < count; i++) {
            if (row->flags & 0x80) {
                x = firstX;
                y += ROW_STEP;
                col += 2;
            } else {
                if ((col & 1) == 0) {
                    x += ROW_STEP;
                } else {
                    x = firstX;
                    y += ROW_STEP;
                }
                col++;
            }
            row++;
        }
    }

    if (second == 0) {
        D_00720B80[0xC] = entry;
        D_00720B80[0xD] = (row->flags & 0x80) ? 1 : 0;
        *(s16 *)&D_00720B80[0xE] = x;
        *(s16 *)&D_00720B80[0x10] = y;
    } else {
        D_00720B80[0x12] = entry;
        D_00720B80[0x13] = (row->flags & 0x80) ? 1 : 0;
        *(s16 *)&D_00720B80[0x14] = x;
        *(s16 *)&D_00720B80[0x16] = y;
        D_00720B80[0x23] = 1;
    }
    *outEntry = entry;
}
#endif

/* A sprite of the item message window's background (0x24 bytes). */
typedef struct {
    s16 x;                  /* 0x00 */
    s16 y;                  /* 0x02 */
    u8 pad4[0x1C];
    void **uvSlots;         /* 0x20 */
} BgSprite;

/* The item message window's background block (gFilesBackground). */
typedef struct {
    u8 pad0[0x30];
    s32 uvSlot;             /* 0x30: which of the slots is in use */
    u8 pad34[0x58 - 0x34];
    s32 slots[8];           /* 0x58 */
} BgBlock;

extern BgBlock *gFilesBackground;
extern s32 D_006FFAA4[9];
extern s32 D_006FFAC8[9];
extern s16 D_0023B208[];        /* the x of each of the three columns */
extern u8 D_00723F9E;           /* the chosen column */
void append_background_sprite(BgSprite *spr);
void write_background_scroll_uv(BgBlock *bg, s32 slot);
/* Draws the item message window's three column backgrounds, then the chosen column's highlight, and updates the
   background's scrolling picture.
   File 1 only. */
#ifdef NON_MATCHING /* REG-ONLY, 61 words off, confidence high: asm read in full; the original copies the two sprite templates word by word through registers; next: copy as nine words in a loop */
void draw_screen_tab_strip(void) {
    BgBlock *bg = gFilesBackground;
    BgSprite spr;
    s32 i;

    spr = *(BgSprite *)D_006FFAA4;
    for (i = 0; i < 3; i++) {
        spr.x = D_0023B208[i] + 7;
        spr.y = 0x1C;
        append_background_sprite(&spr);
    }
    spr = *(BgSprite *)D_006FFAC8;
    spr.uvSlots = (void **)&bg->slots[0];
    spr.x = D_0023B208[D_00723F9E] + 7;
    spr.y = 0x1C;
    append_background_sprite(&spr);
    write_background_scroll_uv(bg, bg->slots[bg->uvSlot]);
}
#endif
extern u16 gOptionsScenario[];
#undef MATS_SLOT
