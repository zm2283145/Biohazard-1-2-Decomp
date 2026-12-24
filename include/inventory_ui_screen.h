/* BOTH GAMES | include > inventory_ui_screen.h */
#ifndef INVENTORY_UI_SCREEN_H
#define INVENTORY_UI_SCREEN_H

#include "common.h"
#include "menu_ver.h"

/* One cell of an item list on the inventory screen (stride 0x98): a player's pocket or a room storage slot. */
typedef struct InvCell {
    u8 present;         /* 0x00: 0 for an empty cell */
    u8 id;              /* 0x01: the item */
    u16 content;        /* 0x02: what the item holds (its ammo or a file's number) */
    s16 count;          /* 0x04: the quantity */
    u8 pad6[0x48 - 6];
    s32 flags;          /* 0x48: item_shows_count reads them */
    u8 itemId;          /* 0x4C: the item's type */
    u8 unk4D[2];
    s8 unk4F;           /* 0x4F */
    u8 unk50[0x98 - 0x50 + INVCELL_EXTRA];
} InvCell;

/* The in-game menu's state, reached through D_0023BFBC (File 2's own files call it D_0023BFBC; the game's code addresses
   it through $gp). The item screen, the file list, the file reader and the storage box each use their own part of it.
   One layout for both games: every member below is read or written at the same offset by code built for both games,
   or by code of one game whose members do not overlap another's. Unknown members are named by offset. */
typedef struct UiScreen {
    union {
        u8 unk0[4];
        struct {
            u8 unk0_b;
            u8 part;
            u8 partStep;
            u8 unk3;
        };
    };
    u8 open;                /* 0x0004 */
    u8 sel;                 /* 0x0005: the player whose items are shown */
    u16 unk6;               /* 0x0006: grows by 0x100 each time the player list is rebuilt */
    u8 unk8[0x11 - 8];
    u8 cursor;              /* 0x0011 */
    u8 slot;                /* 0x0012: the highlighted slot */
    u8 unk13;
    u8 players[4];          /* 0x0014: the players in the list (0xFF: none) */
    u8 unk18[0x20 - 0x18];
    InvCell items[4][12];   /* 0x0020: each player's pockets (0x720 bytes a player) */
    InvCell unk1CA0;        /* 0x1CA0: the cell the screen picks for the local player */
    InvCell storage[32];    /* 0x1D38: the room's storage slots; the first is the one drawn for the local player */
    u8 step;                /* 0x3038: the screen's step */
    u8 unk3039;
    u8 unk303A;             /* 0x303A */
    u8 unk303B;             /* 0x303B: 3 or 2 while the screen mode changes (reset_item_screen_marks) */
    u8 unk303C;             /* 0x303C */
    u8 unk303D;             /* 0x303D */
    u8 unk303E;
    u8 unk303F;             /* 0x303F */
    u8 *selectedRecord;     /* 0x3040: the selected cell's record (its text at +8) */
    s16 unk3044;            /* 0x3044 */
    s16 unk3046;            /* 0x3046 */
    s16 unk3048;            /* 0x3048 */
    u8 unk304A[2];
    u16 storageCursor[4];   /* 0x304C: (storage box) the selected item per player */
    u8 unk3054[0x306A - 0x3054];
    u8 canTake;             /* 0x306A: whether the item to be picked up fits where the cursor is */
    u8 unk306B;             /* 0x306B */
    u8 unk306C[2];
    s8 unk306E;             /* 0x306E */
    u8 unk306F[2];
    u8 unk3071;             /* 0x3071 */
    u8 unk3072;
    u8 unk3073;             /* 0x3073 */
    union {
        u8 unk3074[4];
        struct {
            s8 unk3074_b;
            s8 unk3075;
            u8 row;
            u8 unk3077;
        };
    };             /* 0x3077 */
    s16 fileCount;          /* 0x3078: how many files the room has (count_found_files) */
    s16 entryCount;         /* 0x307A: (lists) the number of entries */
    s16 scroll;             /* 0x307C: (lists) the first entry of the visible window */
    u8 pageCount;           /* 0x307E: (file reader) the pages of the open file */
    u8 page;                /* 0x307F: (file reader) the page being read */
    u8 title[0x3100 - 0x3080];  /* 0x3080: (file reader) the open file's title */
    s32 *pages;             /* 0x3100: (file reader) start offsets of the file's pages in the text bank */
    u8 *bankEnd;            /* 0x3104: (file reader) end of the text bank */
    u8 unk3108;             /* 0x3108 */
    union { u8 itemCursor[4]; u8 unk3109[4]; }; /* 0x3109: per player, the item cursor */
    u8 unk310D;             /* 0x310D */
    u8 unk310E[0x32C0 - 0x310E];
    u16 pad;                /* 0x32C0: buttons pressed */
    u16 held;               /* 0x32C2 */
    u16 repeat;             /* 0x32C4 */
    u8 unk32C6[0x33B6 - 0x32C6];
    u8 canCombine;          /* 0x33B6: whether the item to be picked up combines with the one the cursor is on */
    u8 answer;              /* 0x33B7: the answer chosen: 0 or 1 */
    u8 unk33B8[2];
    u8 itemRow;             /* 0x33BA: the row of the carried items the cursor is on */
    u8 unk33BB;
    u8 boxRow;              /* 0x33BC: (item box) the row the cursor is on */
    u8 boxItem;             /* 0x33BD: (item box) the carried item it is on */
    u8 unk33BE[2];
    u8 changePage;          /* 0x33C0: 1 to go to the page before, 2 to the one after */
} UiScreen;

extern UiScreen *D_0023BFBC;

#endif
