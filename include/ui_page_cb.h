#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > ui_page_cb.h */
#ifndef UI_PAGE_CB_H
#define UI_PAGE_CB_H

/* Shared declarations for the item-window page render callback. */

#include "common.h"

extern u8 gOpenMenuPage;
extern s32 D_00723EB4;
extern s32 D_00723EB8;
extern s32 D_00723EBC;
extern s32 D_00723EC0;
extern s8 D_0048BF88[];
extern s8 gGame[];

s32 rescache_lookup_current(s32 id);
void draw_menu_backdrop(void);
void draw_item_file_pages(void);
void Map_DrawScreen(void);
void draw_options_screen(void);
void func_006B92B0(void);
void Inventory_DrawVirusPercent(void);
void draw_menu_page(void);

void draw_menu_page_five(void);
#endif

#else
#ifndef UI_PAGE_CB_H
#define UI_PAGE_CB_H

/* Shared declarations for the item-window page render callback. */

#include "common.h"

extern u8 gOpenMenuPage;
extern s32 D_00723EB4;
extern s32 D_00723EB8;
extern s32 D_00723EBC;
extern s32 D_00723EC0;
extern s8 D_0048BF88[];
extern s8 gGame[];

s32 rescache_lookup_current(s32 id);
void draw_menu_backdrop(void);
void draw_item_file_pages(void);
void Map_DrawScreen(void);
void draw_options_screen(void);
void draw_menu_page_five(void);
void Inventory_DrawVirusPercent(void);
void draw_menu_page(void);

#endif

#endif
