// cc: mwcps2-3.0b52-030722 -O3 -str readonly -sdatathreshold 0
/* FILE 1 ONLY | menus > inventory map and files > registered_ui_render_callback_acquire_f1.c */
/* The item window's per-frame page callback for File 1, built with -sdatathreshold 0 so its resource pointers are
   addressed without gp. */

#include "ui_page_cb.h"

/* Draws the current item-window page once its four resources are loaded.
   File 1 only. */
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
        if (D_0048BF88[0] == 0 && gGame[0] == 2) {
            Inventory_DrawVirusPercent();
        }
        break;
    }
}
