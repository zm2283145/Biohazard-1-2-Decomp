/* FILE 1 ONLY | menus > inventory map and files > files_and_map_21_f1.c */
/* GAME.BIN (File 1 only): the in-game UI page render callback and the three file-local page drawers above it. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"

#ifdef NON_MATCHING /* draw_menu_page: 43 words differ
                       (the original leaves the delay slots after its four resource tests empty); 9 attempts. The three
                       drawers are static copies: they are linked from the shared page code, and this draft inlines
                       them. */
extern u8 gOpenMenuPage[];
extern s32 D_00723EB4[];
extern s32 D_00723EB8[];
extern s32 D_00723EBC[];
extern s32 D_00723EC0[];
extern u8 D_00723F9E[];
extern u8 D_006FF560[];
extern s8 D_0048BF88[];
extern s8 gGame[];

s32 count_sprites(UiSprite *s);
void draw_ui_sprites(u8 *d, s32 n, s32 x);
void flSetRenderState(s32 cmd, u32 arg);
void set_blend_mode(s32 a, s32 b);
void draw_inventory_screen(void);
void draw_special_item_list_page(void);
void draw_file_reader_page(void);
void Inventory_DrawVirusPercent(void);
void Map_DrawScreen(s32 a, u8 b);
void draw_options_screen(void);
void draw_menu_border(void);
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
void queue_menu_background(u8 *w);
void Loading_Request(void);

/* Draws the interface's sprites and solid rectangles from a table and sets the render mode for what follows.
   File 1 only. */
static void draw_menu_page_five(void) {
    s32 n = count_sprites(D_006FF560);

    draw_ui_sprites(D_006FF560, n, -1);
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}

/* Draws the interface page picked by a page number, then its border rectangles, and sets the render mode.
   File 1 only. */
static void draw_item_file_pages(void) {
    switch (D_00723F9E[0]) {
    case 0:
        draw_inventory_screen();
        break;
    case 1:
        draw_special_item_list_page();
        break;
    case 2:
        draw_file_reader_page();
        break;
    }
    draw_menu_border();
    flSetRenderState(0x6C, 1);
    set_blend_mode(4, 5);
}

/* Sets the render state, draws the full-viewport background and the item message background packet.
   File 1 only. */
static void draw_menu_backdrop(void) {
    flSetRenderState(0x6C, 1);
    Sprite2D_FillScreenRect(0, 0);
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x6C, 0);
    queue_menu_background((u8 *)D_0023BFBC);
    flSetRenderState(0x6C, 1);
    Loading_Request();
    flSetRenderState(0x5F, 5);
    flSetRenderState(0x60, 0);
}


#endif
