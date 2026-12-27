// cc: mwcps2-3.0b52-030722 -O3 -str readonly -sdatathreshold 0
/* FILE 2 ONLY | menus > inventory map and files > files_and_map_27_f2.c */
/* The item window's page callback, in its own file: it addresses its bytes without gp. */
#include "common.h"
extern u8 gGame[];

extern u8 gOpenMenuPage;
extern s32 D_00723EB4;
extern s32 D_00723EB8;
extern s32 D_00723EBC;
extern s32 D_00723EC0;
s32 rescache_lookup_current(s32 id);
void draw_menu_backdrop(void);
void draw_item_file_pages(void);
void Map_DrawScreen(void);
void draw_options_screen(void);
void draw_menu_page_five(void);
void Inventory_DrawVirusPercent(void);

extern s8 D_0048BF88[];

/* Every frame while the menu is open: draws the backdrop (not on page 5), loads the four textures (resources 0x2600 to
   0x2603) and, once all are there, draws the page gOpenMenuPage names: 1 the item or file page, 2 page 2, 4 the options
   screen, 5 page 5; with no page it draws the virus meter instead.
   File 2 only. */
void draw_menu_page(void) {
    if (gOpenMenuPage != 5) {
        draw_menu_backdrop();
    }
    D_00723EB4 = rescache_lookup_current(0x2600);
    D_00723EB8 = rescache_lookup_current(0x2601);
    D_00723EBC = rescache_lookup_current(0x2602);
    D_00723EC0 = rescache_lookup_current(0x2603);
    if (D_00723EB4 == 0 || D_00723EB8 == 0 || D_00723EBC == 0 || D_00723EC0 == 0) {
        return;
    }
    switch (gOpenMenuPage) {
    case 1:
        draw_item_file_pages();
        break;
    case 2:
        Map_DrawScreen();
        break;
    case 4:
        draw_options_screen();
        break;
    case 5:
        draw_menu_page_five();
        break;
    default:
        if (D_0048BF88[0] == 0 && *(s8 *)gGame == 2) {
            Inventory_DrawVirusPercent();
        }
        break;
    }
}
