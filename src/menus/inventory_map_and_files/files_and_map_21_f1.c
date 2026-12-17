// cc: mwcps2-3.0b52-030722 -O3 -str readonly -sdatathreshold 0
/* FILE 1 ONLY | menus > inventory map and files > files_and_map_21_f1.c */
/* The item window's per-frame page callback for File 1, built with -sdatathreshold 0 so its resource pointers are
   addressed without gp. */

#include "ui_page_cb.h"

/* Draws the current item-window page once its four resources are loaded. */
void registered_ui_render_callback_acquire(void) {
    if (D_00720BE4 != 5) {
        func_006B9390();
    }
    D_00723EB4 = rescache_lookup_current(0x2600);
    D_00723EB8 = rescache_lookup_current(0x2601);
    D_00723EBC = rescache_lookup_current(0x2602);
    D_00723EC0 = rescache_lookup_current(0x2603);
    if (D_00723EB4 == 0 || D_00723EB8 == 0 || D_00723EBC == 0 || D_00723EC0 == 0) {
        return;
    }
    switch (D_00720BE4) {
    case 1:
        func_006B9300();
        break;
    case 2:
        func_006B72D0();
        break;
    case 4:
        draw_options_screen();
        break;
    case 5:
        func_006B92B0();
        break;
    default:
        if (D_0048BF88[0] == 0 && D_0048BF60[0] == 2) {
            func_006B7020();
        }
        break;
    }
}
