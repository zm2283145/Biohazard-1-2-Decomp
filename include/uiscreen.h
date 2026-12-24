#ifndef UISCREEN_H
#define UISCREEN_H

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
    u8 pad4C[0x98 - 0x4C + INVCELL_EXTRA];
} InvCell;

/* The in-game menu's state, reached through D_0023BFBC (the game's own code addresses it through $gp). Only the members
   the menu code reads are named; the others are padding by offset. */
typedef struct UiScreen {
    u8 unk0[4];
    u8 open;            /* 0x004 */
    u8 sel;             /* 0x005: the player whose items are shown */
    u16 unk6;           /* 0x006: grows by 0x100 each time the player list is rebuilt */
    u8 unk8[0x11 - 8];
    u8 cursor;          /* 0x011 */
    u8 unk12[2];
    u8 players[4];      /* 0x014: the players in the list (0xFF: none) */
    u8 unk18[0x20 - 0x18];
    InvCell items[4][12];   /* 0x020: each player's pockets (0x720 bytes a player) */
    InvCell unk1CA0;        /* 0x1CA0: the cell the screen picks for the local player */
    InvCell storage[32];    /* 0x1D38: the room's storage slots; the first is the one drawn for the local player */
    u8 unk3038[0x303B - 0x3038];
    u8 unk303B;             /* 0x303B: 3 or 2 while the screen mode changes (reset_item_screen_marks) */
    u8 unk303C[0x3040 - 0x303C];
    u8 *selectedRecord;     /* 0x3040: the selected cell's record (its text at +8) */
    u8 unk3044[0x3073 - 0x3044];
    u8 unk3073;
    u8 unk3074[0x3078 - 0x3074];
    s16 fileCount;          /* 0x3078: how many files the room has (count_found_files) */
    u8 unk307A[0x3109 - 0x307A];
    u8 unk3109[4];      /* 0x3109: per player, the item cursor */
    u8 unk310D;         /* 0x310D */
    u8 unk310E[0x32C0 - 0x310E];
    u16 pad;            /* 0x32C0: buttons pressed */
    u16 held;           /* 0x32C2 */
    u16 repeat;         /* 0x32C4 */
} UiScreen;

extern UiScreen *D_0023BFBC;

void Menu_LoadPlayerItems(UiScreen *scr, s32 player, s32 reset);

#endif
