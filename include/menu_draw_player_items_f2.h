#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > menu_draw_player_items_f2.h */
#ifndef MENU_DRAW_PLAYER_ITEMS_F2_H
#define MENU_DRAW_PLAYER_ITEMS_F2_H

#include "common.h"
#include "inventory_ui_screen.h"

/* A sprite of the item page. */
typedef struct {
    s16 id;             /* 0x00 */
    s8 kind;            /* 0x02 */
    s8 flip;            /* 0x03 */
    s16 x;              /* 0x04 */
    s16 y;              /* 0x06 */
    s16 w;              /* 0x08 */
    s16 h;              /* 0x0A */
} ItemPageSprite;

/* A place on the screen. */
typedef struct {
    s16 x;
    s16 y;
} ItemPagePlace;

/* The picture of an item, as far as its size. */
typedef struct {
    u8 unk0[6];
    u8 w;               /* 0x06 */
    u8 h;               /* 0x07 */
} ItemPicture;

/* A player, as far as who it is. */
typedef struct {
    u8 unk0[0xBB0];
    u8 character;       /* 0xBB0 */
    u8 unkBB1[0xBC8 - 0xBB1];
    u16 npcModel;       /* 0xBC8 */
    u8 unkBCA[0x1100 - 0xBCA];
} ItemPageOwner;

/* What is shown of the players' health. */
typedef struct {
    u8 unk0[0x49];
    u8 state[8];        /* 0x49 */
    u8 health[8];       /* 0x51 */
} PlayersHealthShown;

extern UiScreen *gUiScreen;
extern ItemPageOwner gPlayers[];
extern PlayersHealthShown D_00720B80;
extern ItemPicture gMenuIcons[];
extern u8 D_4912BD[];
extern ItemPageSprite D_0073F970[];
extern ItemPagePlace D_0073F940[];
extern ItemPagePlace D_0073F9C0[];
extern u32 D_0073F950[];
extern ItemPageSprite D_0073F9D0[];
extern ItemPageSprite D_0073FA10[];
extern ItemPageSprite D_0073FAB0[];
extern ItemPageSprite D_0073FAF0[];
extern ItemPageSprite D_0073FA8C[];
extern ItemPageSprite D_0073FA80[];
extern u8 gPlayerItemsHidden[];
extern u8 gItemPagePart[];
extern u8 gBoxPickEnded[];
extern u8 gItemRequestRow[];
extern u8 gItemMessageShown[];
extern u8 gBoxTargetRow[];
extern u8 gItemSelecting[];

void draw_ui_sprites();
void ItemScreen_DrawPlayerItems(s32, s32);

void Menu_DrawPlayerItems(s32 player, s32 slot);

#endif
#endif
