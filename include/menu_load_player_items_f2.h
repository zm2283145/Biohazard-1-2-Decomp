#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > menu_load_player_items_f2.h */
#ifndef MENU_LOAD_PLAYER_ITEMS_F2_H
#define MENU_LOAD_PLAYER_ITEMS_F2_H

#include "item.h"
#include "common.h"
#include "inventory_ui_screen.h"

/* A player, as far as the items carried. */
typedef struct {
    u8 unk0[0xBB0];
    u8 character;       /* 0xBB0 */
    u8 unkBB1[7];
    s32 flags;          /* 0xBB8 */
    u8 unkBBC[0xC8C - 0xBBC];
    u8 inHand;          /* 0xC8C */
    u8 unkC8D[7];
    u8 slots[0x1100 - 0xC94];/* 0xC94 */
} ItemCarrier;

/* The model of each player. */
typedef struct {
    u16 v;
    u8 unk2[0x10FE];
} PlayerNameRow;

/* The world's state, as far as the items kept of players who left. */
typedef struct {
    u8 unk0[0x12D6];
    u8 kept[4][8];
} KeptItems;

extern UiScreen *gUiScreen;
extern ItemCarrier gPlayers[];
extern PlayerNameRow D_47C8F8[];
extern u8 D_4912BD[];
extern u8 gPlayerItemsHidden[];
extern KeptItems gWorldState;

s32 find_npc_model_name_index(s32);
char *get_alternate_character_name(s32);
char *strcpy(char *, const char *);
void *memset(void *, s32, u32);
void fill_item_cell_text();
ItemInfo *ItemSlot_GetInfo();
void load_storage_cells();

void Menu_LoadPlayerItems(UiScreen *s, s32 player, s32 a);

#endif
#endif
