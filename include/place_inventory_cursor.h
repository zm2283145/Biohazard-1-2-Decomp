#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > place_inventory_cursor.h */
#ifndef PLACE_INVENTORY_CURSOR_H
#define PLACE_INVENTORY_CURSOR_H

#include "common.h"
#include "object.h"
#include "uiscreen.h"

/* A cursor on the item screen. */
typedef struct {
    u8 entry;           /* 0x00: which entry of the list it is on */
    u8 wide;            /* 0x01: 1 when that item takes a whole row */
    s16 x;              /* 0x02: its place in dots */
    s16 y;              /* 0x04 */
} CursorPlace;

/* The item screen's two cursors. */
typedef struct {
    u8 unk0[0xC];
    CursorPlace first;  /* 0x0C */
    CursorPlace second; /* 0x12: the item chosen to go with the first */
    u8 unk18[0x23 - 0x18];
    u8 secondShown;     /* 0x23 */
} CursorPlaces;

extern CursorPlaces gItemSelection;
extern s16 gItemListCorner[][2];     /* where each player's item list starts (x, y) */
extern s16 gItemListTop[][2];     /* the same, from the first y on */
extern DrawObjFull gPlayers[8];
extern u32 gCharacterCount;

/* Where a player's item list starts, across and down. match: each from its own address, as the original has it. */
#define LIST_LEFT(n) gItemListCorner[n][0]
#define LIST_TOP(n) gItemListTop[n][0]

s32 test_any_room_owner_by_session_mode(s32 player);
void place_inventory_cursor(u8 entry, u8 *outEntry, s32 player, s32 which, s32 second);

#endif
#endif
