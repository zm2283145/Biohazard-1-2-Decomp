// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > gameplay_ui_update_dispatch_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* Which screen File 2 runs over the game. */

#include "common.h"
#include "gameplay_ui_update_dispatch_f2.h"

/* Runs the page that is open: items, files, map, options or the suspend screen. With none open it looks whether a
   button opens one.
   File 2 only. */
void gameplay_ui_update_dispatch(void) {
    Menu *m = &gMenu;
    MenuOpener *o;
    s32 can;

    if (D_49135D[0] != 0) {
        close_status_menu();
        return;
    }
    if (D_491303[0] == 0) {
        return;
    }
    copy_controller_to_menu_input_f2();
    if (is_session_submode_1_or_2() == 1) {
        o = &gPlayers[D_4912BD[0]];
    } else {
        o = gPlayers;
    }
    if (m->open != 1 && m->open < 4) {
        update_virus_meter();
    }
    switch (m->open) {
    case 0:
        if (D_4912BE[0] != 0) {
            break;
        }
        can = (u8)Player_CanOpenMap(o);
        if (disabled_feature_query_zero(0x54) == 0 && get_session_mode_byte() == 1 && (m->pressed & 0x4000)) {
            if (can != 0) {
                Menu_Open(4, D_4912BD[0]);
            }
            break;
        }
        if (can != 1) {
            break;
        }
        if ((m->pressed & 0x200) && scenario_silences_map_close() == 0) {
            D_4912BE[0] = o->kind + 1;
            D_4912D8[0] = 0;
            memset(gItemCursor, 0, 16);
            Menu_Open(1, o->kind);
            break;
        }
        if (m->pressed & 0x8000) {
            m->pressed &= 0x7FFF;
            D_4912BE[0] = o->kind + 1;
            D_4912D8[0] = 0;
            memset(gItemCursor, 0, 16);
            Char_TidyItems(o);
            Menu_Open(0, o->kind);
            D_38AE30[0] = 0;
        }
        break;
    case 1:
        cycle_ui_subpage();
        update_files_background_tint();
        switch (D_00723F9E[0]) {
        case 0:
            update_item_page();
            break;
        case 1:
            update_special_item_list_page();
            break;
        case 2:
            update_file_pages_menu();
            break;
        default:
            if (m->pressed & 0x10) {
                close_status_menu();
                break;
            }
            if (D_00723EA0[0] & 0x400) {
                m->changePage = 1;
                break;
            }
            if (m->pressed & 0x800) {
                m->changePage = 2;
            }
            break;
        }
        break;
    case 2:
        Map_RunScreen();
        break;
    case 3:
        break;
    case 4:
        update_options_screen();
        break;
    case 5:
        SuspendScreen_Run();
        break;
    }
}
