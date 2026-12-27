// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > item_menu_control.c */
/* GAME.BIN: the controls of the item page of the in-game menu: the carried items and the bag of a character, and the
   item box. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "item.h"
#include "item_screen_control.h"
#include "item_box_control.h"
#include "item_menu_control.h"
#include "enums/character.h"

/* The steps of the box screen (D_0023BFBC->step). */
enum {
    BOXSTEP_START,
    BOXSTEP_ACTION,     /* an action is chosen from the list */
    BOXSTEP_COMBINE,    /* the item to combine with is chosen */
    BOXSTEP_HAND_OVER,
    BOXSTEP_USE,
    BOXSTEP_MESSAGE,
    BOXSTEP_CONFIRM,    /* a question */
    BOXSTEP_AGAIN,
    BOXSTEP_SWAP,       /* the item to swap with is chosen */
    BOXSTEP_STORE,      /* the item to put into Alyssa's bag is chosen */
    BOXSTEP_MOVE
};

/* The first slot of row n of a bag that has three rows of nine. */
#define BAG_ROW(n) ((n) * 9 + 1)

/* Whether the box's cursor is on nothing, in a bag that has rows. */
#define IS_ON_EMPTY_ROW(c, menu) \
    ((c)->character == CHARACTER_CINDY && (menu)->partStep == 3 && D_00720B84[0]->present == 0)

/* Leaves the choice of a carried item. */
#define BACK_TO_ROWS(menu)                                                      \
    start_item_selection();                                                     \
    D_0023BFBC->step = BOXSTEP_AGAIN;                                            \
    place_inventory_cursor((menu)->boxRow, &(menu)->boxRow, D_0023BFBC->sel, 0, 0)

/* Ends the inventory screen's selection mode.
   Both games. */
static void end_item_selection(void) {
    D_00720B81[0] = 0;
}

/* Returns the index of the first empty slot of one group in an actor's extra item bytes, or -1 when the group is
   full: groups 0 to 2 have three slots each (from 1, 10 and 19), group 3 is the single slot 28.
   Both games. */
/* match: the group number arrives in the second parameter, which then walks the slots, as in the original; the
   original's default path would read the number as an address. */
static s32 find_free_extra_item_slot(DrawObjFull *o, u8 *group) {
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

/* Runs the item box, a frame: a bag's items with the actions for each (D_006FE520), and the carried items one is
   combined with, swapped with, stored from or moved to. `cell` is the cell the cursor is on. Returns 1 while the box
   stays, 0 when it is to close.
   Both games. */
/* match: the gotos join the ends of the steps where the game joins them. */
s32 ItemMenu_RunBox(InvCell *cell) {
    u8 what;
    UiScreen *menu;
    DrawObjFull *c;
    u8 *list;
    InvCell *mineCell;
    s32 n;
    InvCell *bagCell;
    s32 row;
    s32 first;
    u8 *p;
    s32 ran;
    s32 free;
    s32 kind;
    s16 mine;
    s16 other;

    set_font_square_size(18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(154, 330);
    menu = &D_00720BE0;
    c = &gPlayers[D_0023BFBC->sel];
    switch (D_0023BFBC->step) {
    case BOXSTEP_START:
        D_0023BFBC->step++;
        D_0023BFBC->unk303C = 0;
        if (IS_ON_EMPTY_ROW(c, menu)) {
            D_0023BFBC->unk303C = 3;
        }
        D_00720B82[0] = D_0023BFBC->unk303C;
        break;
    case BOXSTEP_ACTION:
        n = 0;
        list = D_006FE520[D_00720BA1[0]];
        for (p = list; *p != 0xFF; p++) {
            n++;
        }
        what = list[(s32)D_0023BFBC->unk303C];
        if (IS_ON_EMPTY_ROW(c, menu)) {
            D_0023BFBC->unk303C = 3;
        } else {
            if ((menu->repeat & 2) && (s32)D_0023BFBC->unk303C < n - 1) {
                D_0023BFBC->unk303C++;
                request_bank_zero_sound_event_two();
                return 1;
            }
            if ((menu->repeat & 1) && (s32)D_0023BFBC->unk303C > 0) {
                D_0023BFBC->unk303C--;
                request_bank_zero_sound_event_two();
                return 1;
            }
        }
        D_00720B82[0] = D_0023BFBC->unk303C;
        ran = 0;
        if (menu->pad & 0x20) {
            D_00389740.unk5 = 0;
            if (cell->present == 0 && what != 8 && what != 10) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            if (c->character == CHARACTER_DAVID && what == 4) {
                request_bank_zero_sound_event_zero();
                D_0023BFBC->step = BOXSTEP_MOVE;
                D_0023BFBC->unk3071 = D_00723F9C[0];
                menu->boxItem = 0;
                D_0023BFBC->slot = 0;
                D_00720B92[0] = 0;
                D_00720BA0[0] = 0;
                D_00720BA2[0] = 0;
                D_00720B84[0] = &D_0023BFBC->storage[D_00720B8C[0] + 1];
                return 1;
            }
            if (c->character != CHARACTER_CINDY || what != 2) {
                if (c->character == CHARACTER_CINDY && what == 4) {
                    D_00389740.target = 0;
                    D_0023BFBC->slot = 0;
                }
                if (what != 4 && what != 8 && what != 10 && what != 9) {
                    ran = run_item_action_handler(what, c, &c->extraItems[D_0023BFBC->unk306B]);
                }
            }
            if (what != 8 && what != 10) {
                request_bank_zero_sound_event_zero();
            } else {
                D_00720BA0[0] = 0;
                request_bank_zero_sound_event_four();
            }
            D_0023BFBC->unk3044 = 2;
            switch (what) {
            case 0:
            case 1:
                clear_item_message();
                break;
            case 3:
                clear_item_message();
                D_0023BFBC->step = BOXSTEP_USE;
                break;
            case 4:
                clear_item_message();
                D_0023BFBC->step = BOXSTEP_COMBINE;
                D_0023BFBC->unk303A = 0;
                D_0023BFBC->slot = 0;
                break;
            case 2:
                clear_item_message();
                if (cell->flags & 4) {
                    D_00389740.target = 0;
                    D_00389740.unk5 = 0;
                }
                if (c->character == CHARACTER_ALYSSA) {
                    ran = run_item_action_handler(what, c, &c->extraItems[D_0023BFBC->unk306B]);
                } else if (c->character != CHARACTER_CINDY) {
                    ran = run_item_action_handler(2, c, &c->extraItems[menu->boxRow + 1]);
                } else {
                    ran = run_item_action_handler(2, c, &c->extraItems[BAG_ROW(menu->boxRow)]);
                }
                break;
            case 5:
                D_0023BFBC->unk3046 = 120;
                D_00723F94[0] = 1;
                break;
            case 6:
                clear_item_message();
                D_0023BFBC->step = BOXSTEP_HAND_OVER;
                break;
            case 8:
                clear_item_message();
                D_0023BFBC->step = BOXSTEP_SWAP;
                D_0023BFBC->unk3071 = D_00723F9C[0];
                menu->boxItem = 0;
                break;
            case 9:
                clear_item_message();
                D_00389740.unk5 = 0;
                D_00389740.target = 1;
                run_item_action_handler(2, c, &c->extraItems[BAG_ROW(menu->boxRow)]);
                request_bank_zero_sound_event_zero();
                D_0023BFBC->unk3044 = 0;
                D_0023BFBC->step = BOXSTEP_START;
                goto close;
            case 10:
                clear_item_message();
                D_0023BFBC->step = BOXSTEP_STORE;
                D_0023BFBC->unk3071 = D_00723F9C[0];
                menu->boxItem = 0;
                break;
            }
        }
        if (menu->pad & 0x10) {
            clear_item_message();
            D_0023BFBC->unk3046 = 0;
            if (D_00720BE0.sel == 14) {
                D_00720BA2[0] = 1;
            }
            menu->partStep--;
            request_bank_zero_sound_event_one();
            return 0;
        }
        if (ran == 1) {
            goto close;
        }
        break;
    case BOXSTEP_COMBINE:
        if (move_bounded_byte_cursor(menu, &D_0023BFBC->slot, D_0023BFBC->itemCursor[D_0023BFBC->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        place_inventory_cursor(D_0023BFBC->slot, &D_0023BFBC->slot, D_0023BFBC->sel, 0, 1);
        if (c->character == CHARACTER_CINDY) {
            D_00720B88[0] = &D_0023BFBC->storage[BAG_ROW(D_0023BFBC->slot)];
        } else {
            D_00720B88[0] = &D_0023BFBC->items[D_0023BFBC->sel][D_0023BFBC->slot];
        }
        if (menu->pad & 0x10) {
            D_0023BFBC->step = BOXSTEP_ACTION;
            D_00720BA3[0] = 0;
            request_bank_zero_sound_event_one();
            break;
        }
        if (cell->present != 0 && (menu->pad & 0x20)) {
            D_00389740.unk5 = 0;
            if (c->character == CHARACTER_CINDY) {
                D_00389740.target = BAG_ROW(D_0023BFBC->slot);
                row = menu->boxRow * 9;
                first = row + 1;
                if (D_00389740.target == first) {
                    if (D_00389740.target != 28 && row + 2 != 28 && c->extraItems[28] != 0) {
                        request_bank_zero_sound_event_three();
                    } else {
                        combine_selected_items(c, &c->extraItems[row + 2]);
                    }
                } else {
                    if (D_00389740.target != 28 && first != 28 && c->extraItems[28] != 0) {
                        request_bank_zero_sound_event_three();
                    } else {
                        combine_selected_items(c, &c->extraItems[first]);
                    }
                }
                D_00720BA3[0] = 0;
                D_0048C000[0] = 1;
                D_0023BFBC->unk3044 = 2;
                D_0023BFBC->step = BOXSTEP_ACTION;
                D_0023BFBC->unk3044 = 0;
                D_0023BFBC->step = BOXSTEP_START;
                goto close;
            }
            D_00389740.target = D_0023BFBC->slot;
            D_00720BA3[0] = 0;
            D_0048C000[0] = 1;
            D_0023BFBC->unk3044 = 2;
            D_0023BFBC->step = BOXSTEP_ACTION;
        }
        if (c->character != CHARACTER_CINDY && c->character != CHARACTER_DAVID) {
            if (run_item_action_handler(4, c, &c->extraItems[0]) == 1) {
                D_0023BFBC->unk3044 = 0;
                D_0023BFBC->step = BOXSTEP_START;
                goto close;
            }
        }
        break;
    case BOXSTEP_HAND_OVER:
        if (c->act[0] != 1 || c->act[1] == 0x25) {
            D_0023BFBC->step = BOXSTEP_ACTION;
            D_0023BFBC->unk3044 = 0;
            D_0023BFBC->step = BOXSTEP_START;
            goto close;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(14));
        break;
    case BOXSTEP_USE:
        if (run_item_action_handler(3, c, &c->extraItems[D_0023BFBC->unk306B])) {
            D_0023BFBC->step = BOXSTEP_ACTION;
            goto close;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(15));
        break;
    case BOXSTEP_MESSAGE:
        if (menu->pad & 0x10) {
            D_0023BFBC->step = BOXSTEP_ACTION;
            request_bank_zero_sound_event_one();
        }
        break;
    case BOXSTEP_CONFIRM:
        if (D_0023BFBC->unk303F == 11) {
            if ((menu->repeat & 1) && D_0023BFBC->unk303D == 1) {
                D_0023BFBC->unk303D = 0;
                request_bank_zero_sound_event_two();
                return 1;
            }
            if ((menu->repeat & 2) && D_0023BFBC->unk303D == 0) {
                D_0023BFBC->unk303D = 1;
                request_bank_zero_sound_event_two();
                return 1;
            }
        }
        if (menu->pad & 0x20) {
            if (D_0023BFBC->unk303F == 11) {
                D_00389740.unk5 = 0;
                D_00389740.target = D_0023BFBC->unk303D;
                run_item_action_handler(2, c, &c->extraItems[D_0023BFBC->unk3071 + 1]);
            } else {
                run_item_action_handler(2, c, &c->items[D_00389740.item]);
            }
            request_bank_zero_sound_event_zero();
            D_0023BFBC->unk3048 = 1;
            if (D_0023BFBC->unk303D == 0) {
                D_0023BFBC->step++;
            }
            D_00389740.depth = 1;
        } else if (menu->pad & 0x10) {
            request_bank_zero_sound_event_one();
            D_0023BFBC->step++;
            D_00389740.depth = 1;
        }
        break;
    case BOXSTEP_AGAIN:
        D_00720BA0[0] = 1;
        D_0023BFBC->step = BOXSTEP_ACTION;
        break;
    case BOXSTEP_SWAP:
        end_item_selection();
        move_item_cursor(menu, D_0023BFBC->itemCursor[D_0023BFBC->sel], &menu->boxItem);
        place_inventory_cursor(menu->boxItem, &menu->boxItem, D_0023BFBC->sel, 0, 0);
        D_00720B84[0] = &D_0023BFBC->items[D_0023BFBC->sel][menu->boxItem];
        D_00720B88[0] = &D_0023BFBC->storage[menu->boxRow + 1];
        if (menu->pad & 0x20) {
            mine = c->items[menu->boxItem];
            other = c->extraItems[menu->boxRow + 1];
            if (mine != 0 && mine == c->handItem) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            if (mine == 0 && other == 0) {
                start_item_selection();
                request_bank_zero_sound_event_one();
            } else {
                c->items[menu->boxItem] = other;
                c->extraItems[menu->boxRow + 1] = mine;
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
            }
        done:
            clear_item_message();
            D_0023BFBC->unk3046 = 0;
            menu->partStep = 0;
            menu->boxRow = 0;
            end_item_selection();
            D_0023BFBC->unk306E = 0;
            return 1;
        }
        if (menu->pad & 0x10) {
            request_bank_zero_sound_event_one();
        back:
            start_item_selection();
            clear_item_message();
            D_0023BFBC->unk3046 = 0;
            menu->partStep--;
            D_00720B84[0] = &D_0023BFBC->storage[menu->boxRow + 1];
            D_00720B88[0] = NULL;
            return 0;
        }
        break;
    case BOXSTEP_STORE:
        end_item_selection();
        move_item_cursor(menu, D_0023BFBC->itemCursor[D_0023BFBC->sel], &menu->boxItem);
        place_inventory_cursor(menu->boxItem, &menu->boxItem, D_0023BFBC->sel, 0, 0);
        if (menu->pad & 0x20) {
            mine = c->items[menu->boxItem];
            if (mine == 0) {
                other = c->extraItems[BAG_ROW(menu->boxRow)];
                if (other == 0) {
                    request_bank_zero_sound_event_three();
                } else {
                    c->items[menu->boxItem] = other;
                    c->extraItems[BAG_ROW(menu->boxRow)] = 0;
                    Char_TidyItems(c);
                    request_bank_zero_sound_event_zero();
                }
                goto done;
            }
            mineCell = &D_0023BFBC->items[D_0023BFBC->sel][menu->boxItem];
            if (mineCell->content < 300 || mineCell->content > 302) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            switch (mineCell->content) {
            case 300:
                kind = 0;
                break;
            case 301:
                kind = 1;
                break;
            case 302:
                kind = 2;
                break;
            default:
                request_bank_zero_sound_event_three();
                return 1;
            }
            free = find_free_extra_item_slot(c, (u8 *)kind);
            if (free == -1) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            row = menu->boxRow * 9;
            other = c->extraItems[row + 1];
            if (mine == 0 && other == 0) {
                BACK_TO_ROWS(menu);
                request_bank_zero_sound_event_one();
                return 1;
            }
            if (other == 0) {
                c->items[menu->boxItem] = other;
                c->extraItems[free] = mine;
                BACK_TO_ROWS(menu);
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
                return 1;
            }
            bagCell = &D_0023BFBC->storage[row + 1];
            if (bagCell->content == mineCell->content) {
                c->items[menu->boxItem] = 0;
                c->extraItems[free] = mine;
                BACK_TO_ROWS(menu);
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
            } else {
                request_bank_zero_sound_event_three();
                return 1;
            }
        }
        if (menu->pad & 0x10) {
            BACK_TO_ROWS(menu);
            request_bank_zero_sound_event_one();
        }
        break;
    case BOXSTEP_MOVE:
        end_item_selection();
        D_00720BA2[0] = 0;
        if (move_bounded_byte_cursor(menu, &D_0023BFBC->slot, D_0023BFBC->itemCursor[D_0023BFBC->sel]) == 1) {
            request_bank_zero_sound_event_two();
        }
        place_inventory_cursor(D_0023BFBC->slot, &D_0023BFBC->slot, D_0023BFBC->sel, 0, 1);
        D_00720B84[0] = &D_0023BFBC->items[D_0023BFBC->sel][D_0023BFBC->slot];
        D_00720B88[0] = &D_0023BFBC->storage[menu->boxRow + 1];
        if (menu->pad & 0x20) {
            D_00389740.target = D_0023BFBC->slot;
            run_item_action_handler(4, c, &c->extraItems[menu->boxRow + 1]);
            D_00720BA3[0] = 0;
            D_00720B92[0] = 0;
            D_00720B88[0] = NULL;
            D_00720B84[0] = &D_0023BFBC->storage[0];
            goto done;
        }
        if (menu->pad & 0x10) {
            request_bank_zero_sound_event_one();
            D_00720BA3[0] = 0;
            D_00720B92[0] = 0;
            D_00720B88[0] = NULL;
            D_00720B84[0] = &D_0023BFBC->storage[0];
            goto back;
        }
        break;
    }
    return 1;
close:
    D_00720BA3[0] = 0;
    clear_item_message();
    D_0023BFBC->part = 0;
    D_0023BFBC->unk3046 = 0;
    return 0;
}

/* The parts of the item page (D_00720BE0.part). */
enum {
    PART_START,
    PART_ITEMS,         /* the carried items */
    PART_BAG            /* what a character has besides */
};

/* The steps of a part (D_00720BE0.partStep). */
enum {
    PARTSTEP_CURSOR,
    PARTSTEP_ITEM,      /* an item's actions are open */
    PARTSTEP_ROWS,      /* the bag: the cursor is on its cells; the items: one is picked up */
    PARTSTEP_ROW_ITEM   /* the actions of a cell of the bag are open */
};

/* Makes the cell of the shown player's carried item the cursor is on the chosen one.
   Both games. */
#define CHOOSE_CARRIED() D_00720B84[0] = &D_0023BFBC->items[D_0023BFBC->sel][D_00720B8C[0]]

/* Shows the model of the chosen item, if there is one.
   Both games. */
#define SHOW_CHOSEN_MODEL()        \
    cell = D_00720B84[0];          \
    if (cell != NULL) {            \
        D_00723F94[0] = 1;    \
    } else {                       \
        D_00723F94[0] = 0;    \
    }

/* Goes to the page before or after when one of the shoulder buttons asks for it; leaves the function.
   Both games. */
#define CHANGE_PAGE()          \
    if (menu->pad & 0x400) {   \
        menu->changePage = 1;  \
        return;                \
    }                          \
    if (menu->pad & 0x800) {   \
        menu->changePage = 2;  \
        return;                \
    }

/* Opens the list of actions of the chosen item.
   Both games. */
#define OPEN_ACTIONS(who, kind, next)   \
    D_00720BE5[0] = kind;       \
    D_00389740.action = 0;        \
    D_00389740.depth = 1;         \
    build_selected_resource_eight_byte(who);      \
    clear_item_message();          \
    D_0023BFBC->step = 0;           \
    D_00720BA1[0] = kind;      \
    D_00720B82[0] = 0;            \
    D_00720BA0[0] = 1;         \
    menu->partStep = next

/* Puts the cursor on the cells of the bag.
   Both games. */
#define PLACE_ON_ROWS()                                                     \
    place_inventory_cursor(menu->boxRow, &menu->boxRow, D_0023BFBC->sel, 2, 0); \
    D_00720B84[0] = &D_0023BFBC->storage[D_00720B8C[0] + 1];            \
    start_item_selection()

/* Keeps the inventory screen's owner on the selected player, unless the current owner is still one of its four
   listed players.
   Both games. */
static void reset_selected_player_if_unlisted(void) {
    u8 sel;
    s32 i;
    u8 *owner;
    UiScreen *p;

#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    sel = gGamePlayerNo[0];    /* SLES_515.89 reads these the other way round */
    p = D_0023BFBC;
#else
    p = D_0023BFBC;
    sel = gGamePlayerNo[0];
#endif
    if (p->sel != sel) {
        owner = &p->sel;
        for (i = 0; i < 4; i++) {
            if (p->players[i] == *owner) {
                return;
            }
        }
        *owner = sel;
    }
}

/* Whether what is in a cell takes the next one as well.
   Both games. */
static inline s32 takes_two_cells(u8 present) {
    return present & 0x80;
}

#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
extern u8 gItemModelShownFlag[];    /* the menu's itemModelShown, by its own label (D_00723F94 on the Japanese disc) */
#endif
/* Runs the item page of the in-game menu, a frame: the cursor over the carried items and over the bag, and the actions
   of the item chosen.
   match: the count goes up before the cell is found, and most ends of a step leave the function at once.
   Both games. */
void ItemMenu_Run(void) {
    s32 last;
    UiScreen *menu;
    s32 before;
    DrawObjFull *owner;
    InvCell *cell;
    ItemInfo *info;
    s32 i;
    s32 content;
    s32 flags;
    s32 shown;
    DrawObjFull *c;
    s32 next;
    s32 kind;
    s32 list;
    s32 present;
    s32 id;
    s32 n;

    menu = &D_00720BE0;
    switch (D_00720BE0.part) {
    case PART_START:
        memset(D_00720B80, 0, 0x5C);
        memset(D_0023BFBC, 0, MENU_AT(0x3138));    /* the whole menu state */
        D_0023BFBC->sel = gGamePlayerNo[0];
        D_0023BFBC->itemCursor[0] = 4;
        D_0023BFBC->itemCursor[1] = 4;
        D_0023BFBC->itemCursor[2] = 4;
        D_0023BFBC->itemCursor[3] = 4;
        c = &gPlayers[D_0023BFBC->sel];
        D_00389740.item = 0;
        menu->itemRow = 0;
        if (c->motionKind == 9) {
            menu->part = PART_ITEMS;
            menu->partStep = PARTSTEP_ROWS;
            D_0048C014[0] = 0;
            D_0048C015[0] = 0;
            D_00723F96[0] = 0;
            D_00723F97[0] = 0;
            cell = &D_0023BFBC->unk1CA0;
            cell->present = 0;
            cell->content = c->pickUpItem;
            info = ItemSlot_GetInfo(cell->content);
            cell->flags = info->flags;
            cell->unk4F = info->unkC;
            fill_item_cell_text(&gRoomItems[cell->content], cell);
            for (i = 0; i < D_0023BFBC->itemCursor[D_0023BFBC->sel]; i++) {
                if (c->items[i] == 0) {
                    break;
                }
            }
            if (i == D_0023BFBC->itemCursor[D_0023BFBC->sel]) {
                D_00389740.item = 0;
            } else {
                D_00389740.item = i;
            }
            menu->itemRow = D_00389740.item;
        } else {
            menu->part = PART_ITEMS;
            menu->partStep = PARTSTEP_CURSOR;
        }
        D_00720B80[0] = 1;
        for (i = 0; i < 4; i++) {
            D_0023BFBC->players[i] = 0xFF;
        }
        end_item_selection();
        return;
    case PART_ITEMS:
        D_00720B98[0] = 0;
        register_menu_draw();
        shown = D_0023BFBC->sel;
        reset_selected_player_if_unlisted();
        if (D_0023BFBC->sel != shown) {
            reset_item_screen_state();
            return;
        }
        c = &gPlayers[D_0023BFBC->sel];
        D_00720BA2[0] = 1;
        func_006AE0F0(D_0023BFBC->sel);
        if (menu->partStep != PARTSTEP_ROWS) {
            CHOOSE_CARRIED();
        } else {
            D_0023BFBC->unk1CA0.present = 1;
        }
        switch (menu->partStep) {
        case PARTSTEP_CURSOR:
            if (menu->pad & 0x8010) {
                close_status_menu();
                return;
            }
            CHANGE_PAGE();
            before = D_00389740.item;
            move_item_cursor(menu, D_0023BFBC->itemCursor[D_0023BFBC->sel], &D_00389740.item);
            if ((menu->pad & 2) && before == D_00389740.item && D_0023BFBC->sel == gGamePlayerNo[0]) {
                menu->part = PART_BAG;
                menu->partStep = PARTSTEP_CURSOR;
                menu->boxRow = 0;
                D_0023BFBC->unk306E = 0;
                request_bank_zero_sound_event_two();
                return;
            }
            if ((menu->pad & 0xC) && before == D_00389740.item) {
                next = find_next_listed_player(menu->pad);
                if (next != -1 && next != D_0023BFBC->sel) {
                    D_0023BFBC->sel = next;
                    reset_item_screen_state();
                    return;
                }
            }
            place_inventory_cursor(D_00389740.item, &menu->itemRow, D_0023BFBC->sel, 0, 0);
            CHOOSE_CARRIED();
            SHOW_CHOSEN_MODEL();
            if (menu->pad & 0x20) {
                if (D_0023BFBC->sel != gGamePlayerNo[0]) {
                    if (D_00720B84[0]->present != 0) {
                        if (get_session_mode_byte() == 0) {
                            D_00720BE5[0] = 0x11;
                        } else {
                            D_00720BE5[0] = 0xF;
                        }
                        D_00389740.action = 0;
                        D_00389740.depth = 1;
                        clear_item_message();
                        D_0023BFBC->step = 0;
                        D_00720B82[0] = 0;
                        D_00720BA0[0] = 1;
                        D_00720BA1[0] = D_00723F98[0] = D_00720BE5[0];
                        menu->partStep = PARTSTEP_ITEM;
                        if (D_00720BD5[D_0023BFBC->sel] == 1) {
                            D_00389740.unk5 = 0;
                            D_00720BA1[0] = D_00723F98[0] = D_00720BE5[0] = 0x10;
                        }
                        request_bank_zero_sound_event_four();
                        return;
                    } else {
                        request_bank_zero_sound_event_three();
                        return;
                    }
                } else {
                    if ((kind = func_006AEE70(menu->itemRow, NULL)) != 0) {
                        OPEN_ACTIONS(c, kind, PARTSTEP_ITEM);
                        request_bank_zero_sound_event_four();
                        return;
                    } else {
                        request_bank_zero_sound_event_three();
                        return;
                    }
                }
            } else if ((menu->pad & 0x100) && D_0023BFBC->sel == gGamePlayerNo[0]) {
                if ((kind = func_006AEE70(menu->itemRow, NULL)) != 0) {
                    if (test_byte_membership_in_eight_entry_inventory_menu_row_candidate(kind, 6) && test_actor_flags_and_mode_specific_resource_action_blocking_candidate(c, 6) == 0) {
                        c->useItem = D_00720B84[0]->id;
                        c->act[0] = 1;
                        c->act[1] = 0x24;
                        c->act[2] = 0;
                        c->act[3] = 0;
                        Char_SaveStart(c);
                        serialize_actor_state_message_candidate(c, 1);
                        close_status_menu();
#ifndef VERSION_F2
                        if (gOptions.buttonType != 1)
#endif
                        {
                            D_0048C020[0] &= ~0x100;
                        }
                        return;
                    } else {
                        request_bank_zero_sound_event_three();
                    }
                }
            }
            return;
        case PARTSTEP_ITEM:
            CHOOSE_CARRIED();
            SHOW_CHOSEN_MODEL();
            present = cell->present;
            content = cell->content;
            id = cell->id;
            if (ItemMenu_RunScreen(cell) == 0) {
                menu->partStep = PARTSTEP_CURSOR;
                D_00720BA0[0] = 0;
            } else if ((D_00720B84[0]->present != 0 || D_00720BE5[0] != 0x10) &&
                       selected_cell_differs(present, id, content)) {
                D_00720BA3[0] = 0;
                clear_item_message();
                D_0023BFBC->part = 0;
                D_0023BFBC->unk3046 = 0;
                menu->partStep = PARTSTEP_CURSOR;
                D_00720BA0[0] = 0;
            }
            break;
        case PARTSTEP_ROWS:
            if (D_0048C014[0] < 2) {
                last = D_00389740.item;
                if (last != 4) {
                    move_item_cursor(menu, D_0023BFBC->itemCursor[D_0023BFBC->sel], &D_00389740.item);
                    if ((menu->pad & 2) && c->character >= CHARACTER_YOKO && D_00389740.item >= 2 &&
                        last == D_00389740.item) {
                        D_00389740.item = 4;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                } else if (menu->pad & 1) {
                    D_00389740.item = last - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
                place_inventory_cursor(D_00389740.item, &menu->itemRow, D_0023BFBC->sel, 0, 0);
                if (D_00389740.item < 4) {
                    CHOOSE_CARRIED();
                    SHOW_CHOSEN_MODEL();
                }
                if (D_00389740.item == 4) {
#ifdef VERSION_F2
                    menu->canCombine = 0;
                    if (D_0048C014[0] != menu->canCombine) {
                        D_0048C014[0] = menu->canCombine;
                    }
#endif
                    D_0023BFBC->canTake = 1;
                    D_00720B84[0] = &D_0023BFBC->storage[D_00389740.item - 4];
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
                    /* The US and PAL discs show the turning model only while the offered cell holds an item. */
                    if (D_0023BFBC->unk1CA0.present == 1) {
                        gItemModelShownFlag[0] = 1;
                        return;
                    }
                    gItemModelShownFlag[0] = 0;
#endif
                    return;
                } else if (D_00389740.item < 4) {
                    cell = D_00720B84[0];
                    for (i = 0, n = 0; i < D_0023BFBC->itemCursor[D_0023BFBC->sel]; cell++, i++) {
                        flags = cell->present;
                        if (flags != 0) {
                            if (takes_two_cells(flags)) {
                                n += 2;
                            } else {
                                n++;
                            }
                        }
                    }
                    n++;
                    cell = &D_0023BFBC->items[D_0023BFBC->sel][D_00389740.item];
                    flags = cell->present;
                    if (flags != 0) {
                        n--;
                    }
                    if (takes_two_cells(flags)) {
                        n--;
                    }
                    if (n > D_0023BFBC->itemCursor[D_0023BFBC->sel]) {
                        D_0023BFBC->canTake = 0;
                    } else {
                        D_0023BFBC->canTake = 1;
                    }
                    menu->canCombine = 0;
                    if (Item_GetCombineKind(cell->itemId, c->pickUpItem) == 4) {
                        menu->canCombine = 1;
                    }
                    if (D_0048C014[0] != menu->canCombine) {
                        D_0048C014[0] = menu->canCombine;
                        return;
                    }
                } else {
                    menu->canCombine = 0;
                    if (D_0048C014[0] != menu->canCombine) {
                        D_0048C014[0] = menu->canCombine;
                        return;
                    }
                }
            } else if (D_0023BFBC->canTake != 0 && D_00723F96[0] != 0) {
                if ((menu->pad & 4) && menu->answer == 0) {
                    menu->answer = 1;
                    play_bank_sound_default(11, 0);
                } else if ((menu->pad & 8) && menu->answer == 1) {
                    menu->answer = 0;
                    play_bank_sound_default(11, 0);
                }
                D_0048C015[0] = menu->answer;
            }
            return;
        }
        break;
    case PART_BAG:
        D_00723F94[0] = 0;
        D_00720BA2[0] = 1;
        func_006AE0F0(D_0023BFBC->sel);
        owner = &gPlayers[D_0023BFBC->sel];
        switch (menu->partStep) {
        case PARTSTEP_CURSOR:
            CHANGE_PAGE();
            D_00720B98[0] = 1;
            place_inventory_cursor(menu->boxRow, &menu->boxRow, D_0023BFBC->sel, 1, 0);
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    /* match: the US and PAL discs read the row once */
            D_00720B84[0] = &D_0023BFBC->storage[i = D_00720B8C[0]];
            D_0023BFBC->unk306B = i;
#else
            D_00720B84[0] = &D_0023BFBC->storage[D_00720B8C[0]];
            D_0023BFBC->unk306B = D_00720B8C[0];
#endif
            if (menu->pad & 0x8010) {
                close_status_menu();
                return;
            }
            if (menu->pad & 0x20) {
                if ((list = func_006AEE70(menu->boxRow, (u8 *)1)) != 0) {
                    if (owner->character >= CHARACTER_DAVID) {
                        menu->partStep = PARTSTEP_ROWS;
                        menu->boxRow = 0;
                        PLACE_ON_ROWS();
                        D_00720B9F[0] = count_row_entries_in_use(owner->character);
                    } else {
                        OPEN_ACTIONS(owner, list, PARTSTEP_ITEM);
                    }
                    request_bank_zero_sound_event_four();
                } else if (D_0023BFBC->storage[0].present != 0 && owner->character >= CHARACTER_DAVID) {
                    D_0023BFBC->unk306E = 1;
                    menu->partStep = PARTSTEP_ROWS;
                    menu->boxRow = 0;
                    PLACE_ON_ROWS();
                    D_00720B9F[0] = count_row_entries_in_use(owner->character);
                    request_bank_zero_sound_event_four();
                } else {
                    request_bank_zero_sound_event_three();
                }
                return;
            } else if (menu->pad & 1) {
                menu->part = PART_ITEMS;
                menu->partStep = PARTSTEP_CURSOR;
                request_bank_zero_sound_event_two();
                return;
            } else {
                empty_context_callback(owner, menu->pad, menu->repeat);
            }
            return;
        case PARTSTEP_ITEM:
            D_00720B98[0] = 1;
            if (ItemMenu_RunBox(D_00720B84[0]) == 0) {
                menu->partStep = PARTSTEP_CURSOR;
                D_00720BA0[0] = 0;
            }
            break;
        case PARTSTEP_ROWS:
            CHANGE_PAGE();
            D_00720B98[0] = 2;
            D_00720B9F[0] = D_0023B228[owner->character];
            move_item_cursor(menu, D_00720B9F[0], &menu->boxRow);
            place_inventory_cursor(menu->boxRow, &menu->boxRow, D_0023BFBC->sel, 2, 0);
            D_0023BFBC->unk306B = D_00720B8C[0] + 1;
            if (owner->character == CHARACTER_CINDY) {
                D_00720B84[0] = &D_0023BFBC->storage[D_00720B80[0xC] * 9 + 1];
            } else {
                D_00720B84[0] = &D_0023BFBC->storage[D_00720B80[0xC] + 1];
            }
            D_00723F94[0] = 0;
            if (owner->character >= CHARACTER_YOKO && D_00720B84[0] != NULL) {
                D_00723F94[0] = 1;
            }
            if (menu->pad & 0x10) {
                menu->partStep = PARTSTEP_CURSOR;
                menu->boxRow = 0;
                D_00723F94[0] = 0;
                end_item_selection();
                D_0023BFBC->unk306E = 0;
                request_bank_zero_sound_event_one();
                return;
            } else if (menu->pad & 0x20) {
                switch (owner->character) {
                case CHARACTER_YOKO:
                    list = 10;
                    break;
                case CHARACTER_CINDY:
                    if (D_00720B84[0]->present != 0) {
                        list = 11;
                    } else {
                        list = 0;
                        request_bank_zero_sound_event_three();
                    }
                    break;
                default:
                    list = func_006AEE70(menu->boxRow + 1, (u8 *)1);
                    break;
                }
                if (list != 0) {
                    D_00720BE5[0] = list;
                    D_00389740.action = 0;
                    D_00389740.depth = 1;
                    build_selected_resource_eight_byte(owner);
                    clear_item_message();
                    D_0023BFBC->step = 0;
                    D_00720BA0[0] = 1;
                    D_00720BA1[0] = list;
                    D_00720B82[0] = 0;
                    menu->partStep = PARTSTEP_ROW_ITEM;
                    request_bank_zero_sound_event_four();
                }
            }
            return;
        case PARTSTEP_ROW_ITEM:
            D_00723F94[0] = 0;
            if (owner->character >= CHARACTER_YOKO && D_00720B84[0] != NULL) {
                D_00723F94[0] = 1;
            }
            D_00720B98[0] = 2;
            cell = D_00720B84[0];
            present = cell->present;
            content = cell->content;
            id = cell->id;
            if (ItemMenu_RunBox(cell) == 0) {
                menu->partStep = PARTSTEP_ROWS;
                D_00720BA0[0] = 0;
            } else if (D_00720BE5[0] != 10 && D_00720BE5[0] != 14 &&
                       selected_cell_differs(present, id, content)) {
                menu->partStep = PARTSTEP_ROWS;
                PLACE_ON_ROWS();
                D_00720B88[0] = NULL;
                D_00720BA3[0] = 0;
                clear_item_message();
                D_0023BFBC->part = 0;
                D_0023BFBC->unk3046 = 0;
                D_00720BA0[0] = 0;
            }
            break;
        }
        break;
    }
}
