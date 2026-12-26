#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > item_menu_control.h */
#ifndef ITEM_MENU_CONTROL_H
#define ITEM_MENU_CONTROL_H

#include "common.h"
#include "object.h"
#include "item.h"
#include "inventory_ui_screen.h"

extern u8 gGamePlayerNo[];
extern u8 gItemSelection[];
extern u8 gItemListKind[];
extern u8 D_00720B98[], D_00720B9F[], D_00720BD5[];
extern u8 D_00723F96[], D_00723F97[];
extern s8 D_00723F98[];
extern u8 D_0048C014[], D_0048C015[];
extern u32 D_0048C020[];
extern s8 D_0023B228[8];

s32 ItemMenu_RunScreen(InvCell *cell);
s32 ItemMenu_RunBox(InvCell *cell);
void func_006AE0F0(u8 player);
s32 ItemMenu_GetCellListKind(s32 idx, u8 *base);
void fill_item_cell_text();
ItemInfo *ItemSlot_GetInfo(u8 slot);
u8 test_byte_membership_in_eight_entry_inventory_menu_row_candidate(u8 row, u8 value);
s32 build_selected_resource_eight_byte(DrawObjFull *o);
s16 Item_GetCombineKind(u8 first, u8 second);
s32 count_row_entries_in_use(s32 n);
s32 selected_cell_differs(s32 a, s32 b, s32 c);
s32 find_next_listed_player(u16 buttons);
s32 get_session_mode_byte(void);
void reset_item_screen_state(void);
void register_menu_draw(void);
void close_status_menu(void);
void empty_context_callback();
void Char_SaveStart(DrawObjFull *o);
void play_bank_sound_default(s32 id, s32 bank);

#endif

#else
/* BOTH GAMES | include > item_menu_control.h */
#ifndef ITEM_MENU_CONTROL_H
#define ITEM_MENU_CONTROL_H

#include "common.h"
#include "object.h"
#include "item.h"
#include "inventory_ui_screen.h"

extern u8 gGamePlayerNo[];
extern u8 D_00720B80[];
extern u8 D_00720BE5[];
extern u8 D_00720B98[], D_00720B9F[], D_00720BD5[];
extern u8 D_00723F96[], D_00723F97[];
extern s8 D_00723F98[];
extern u8 D_0048C014[], D_0048C015[];
extern u32 D_0048C020[];
extern s8 D_0023B228[8];

s32 ItemMenu_RunScreen(InvCell *cell);
s32 ItemMenu_RunBox(InvCell *cell);
void func_006AE0F0(u8 player);
s32 func_006AEE70(s32 idx, u8 *base);
void fill_item_cell_text();
ItemInfo *ItemSlot_GetInfo(u8 slot);
u8 test_byte_membership_in_eight_entry_inventory_menu_row_candidate(u8 row, u8 value);
s32 build_selected_resource_eight_byte(DrawObjFull *o);
s16 Item_GetCombineKind(u8 first, u8 second);
s32 count_row_entries_in_use(s32 n);
s32 selected_cell_differs(s32 a, s32 b, s32 c);
s32 find_next_listed_player(u16 buttons);
s32 get_session_mode_byte(void);
void reset_item_screen_state(void);
void register_menu_draw(void);
void close_status_menu(void);
void empty_context_callback();
void Char_SaveStart(DrawObjFull *o);
void play_bank_sound_default(s32 id, s32 bank);

#endif

#endif
