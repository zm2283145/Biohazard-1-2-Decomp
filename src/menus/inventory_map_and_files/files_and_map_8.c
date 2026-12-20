/* BOTH GAMES | menus > inventory map and files > files_and_map_8.c */
/* GAME.BIN: the file list page's update step and the extra item slot search. */

#include "common.h"
#include "uiscreen.h"
#include "object.h"

/* The menu page state at D_00720BE0: the step number, the button words and the page turn request. */
typedef struct {
    u8 step;            /* 0x000 */
    u8 pad1[MENU_US(0x32C0) - 1];
    u16 pressed;        /* 0x32C0: buttons pressed this frame */
    u16 held;           /* 0x32C2 */
    u16 repeat;         /* 0x32C4: buttons pressed or auto-repeating */
    u8 pad32C6[0x33C0 - 0x32C6];
    s8 turn;            /* 0x33C0: 1 or 2 after a shoulder button */
} MenuState;

/* The list the page scrolls through, reached through D_0023BFBC. */
typedef struct {
    u8 pad0[MENU_US(0x3074)];
    s8 unk3074;
    s8 unk3075;
    u8 row;             /* 0x3076: the selected row of the visible window (0 to 5) */
    u8 pad3077[3];
    s16 count;          /* 0x307A: the number of entries */
    s16 scroll;         /* 0x307C: the first entry of the visible window */
    u8 pad307E;
    s8 unk307F;
} ListView;

extern MenuState D_00720BE0;
extern s8 D_00720BA4[];
extern u8 D_0048AEA9[];

s32 close_menu_if_not_usable(void);
void close_status_menu(void);
void request_bank_zero_sound_event_zero(void);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_two(void);
s32 disabled_feature_query_zero(s32 id);

/* Returns the index of the first empty slot of one group in an actor's extra item bytes, or -1 when the group is
   full: groups 0 to 2 have three slots each (from 1, 10 and 19), group 3 is the single slot 28.
   Both games. */
/* match: the group number arrives in the second parameter, which then walks the slots, as in the original; the
   original's default path would read the number as an address. */
s32 find_free_extra_item_slot(DrawObjFull *o, u8 *group) {
    u8 *slots;
    s32 i;
    s32 first;

    first = 0;
    slots = o->extraItems;
    switch ((s32)group) {
    case 0:
        group = slots + 1;
        first = 1;
        break;
    case 1:
        group = slots + 10;
        first = 10;
        break;
    case 2:
        group = slots + 0x13;
        first = 0x13;
        break;
    case 3:
        return slots[0x1C] == 0 ? 0x1C : -1;
    }
    for (i = 0; i < 3; group++, i++) {
        if (*group == 0) {
            return i + first;
        }
    }
    return -1;
}

/* Runs one step of the file list page: sets the list up (step 0), waits for its entries (1), moves the selection
   and scrolls after row 5 (2), and goes back or on with the other buttons (3).
   Both games. */
void update_special_item_list_page(void) {
    u8 *rowUp;
    s16 *scrollUp;
    u32 repeat;
    s16 *scrollDown;
    ListView *listDown;
    u8 *rowDown;
    ListView *listUp;
    s32 step;
    MenuState *menu = &D_00720BE0;

    if (close_menu_if_not_usable() != 1) {
        step = menu->step;
        if (step == 1 || step == 2) {
            if (menu->pressed & 0x400) {
                menu->turn = 1;
                return;
            }
            if (menu->pressed & 0x800) {
                menu->turn = 2;
                return;
            }
        }
        switch (step) {
        default:
            return;
        case 0:
            D_00720BA4[0] = 1;
            ((ListView *)D_0023BFBC)->unk3074 = 0;
            ((ListView *)D_0023BFBC)->unk3075 = 0;
            ((ListView *)D_0023BFBC)->row = 0;
            if (disabled_feature_query_zero(0x5B) != 0) {
                ((ListView *)D_0023BFBC)->count = 0x104;
            } else {
                ((ListView *)D_0023BFBC)->count = D_0048AEA9[0];
            }
            ((ListView *)D_0023BFBC)->scroll = 0;
            menu->step++;
            return;
        case 1:
            if (((ListView *)D_0023BFBC)->count != 0) {
                menu->step++;
                break;
            }
            if (menu->pressed & 0x8010) {
                close_status_menu();
            }
            break;
        case 2:
            if (disabled_feature_query_zero(0x5B) != 0) {
                ((ListView *)D_0023BFBC)->count = 0x104;
            } else {
                ((ListView *)D_0023BFBC)->count = D_0048AEA9[0];
            }
            repeat = menu->repeat;
            /* match: the row and the scroll are written through pointers of their own; list->row-- keeps the list's
               address. */
            if (repeat & 1) {
                listUp = (ListView *)D_0023BFBC;
                rowUp = &listUp->row;
                if (listUp->row != 0) {
                    *rowUp = listUp->row - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
                scrollUp = &listUp->scroll;
                if (listUp->scroll != 0) {
                    *scrollUp = listUp->scroll - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
            }
            if (repeat & 2) {
                listDown = (ListView *)D_0023BFBC;
                rowDown = &listDown->row;
                if (listDown->row != 5) {
                    if (listDown->row != listDown->count - 1) {
                        *rowDown = listDown->row + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                } else {
                    scrollDown = &listDown->scroll;
                    if (listDown->scroll + 5 != listDown->count - 1) {
                        *scrollDown = listDown->scroll + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                }
            }
            if (menu->pressed & 0x8010) {
                close_status_menu();
                return;
            }
            if (menu->pressed & 0x20) {
                ((ListView *)D_0023BFBC)->unk307F = 0;
                menu->step++;
                request_bank_zero_sound_event_zero();
                return;
            }
            break;
        case 3:
            if (menu->pressed & 0x8000) {
                close_status_menu();
                return;
            }
            if (menu->pressed & 0x10) {
                menu->step--;
                request_bank_zero_sound_event_one();
            }
            break;
        }
    }
}
