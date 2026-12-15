// cc: mwcps2-3.0b52-030722 -O3 -str readonly -sdatathreshold 0
/* FILE 2 ONLY | menus > inventory map and files > files_and_map_27_f2.c */
/* The item window's page callback, in its own file: it addresses its bytes without gp. */
#include "common.h"

extern u8 D_00720BE4;
extern s32 D_00723EB4;
extern s32 D_00723EB8;
extern s32 D_00723EBC;
extern s32 D_00723EC0;
s32 rescache_lookup_current(s32 id);
void func_006B9390(void);
void func_006B9300(void);
void func_006B72D0(void);
void draw_options_screen(void);
void func_006B92B0(void);
void func_006B7020(void);

extern s8 D_0048BF88[];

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
        if (D_0048BF88[0] == 0 && *(s8 *)0x4912A0 == 2) {
            func_006B7020();
        }
        break;
    }
}
