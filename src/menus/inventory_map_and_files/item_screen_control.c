// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | menus > inventory map and files > item_screen_control.c */
/* GAME.BIN: the item screen's controls. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "item_screen_control.h"
#include "enums/character.h"
#include "enums/item_id.h"

/* From the last of a character's own items goes on to its bag; three characters have none that can be chosen from.
   Both games. */
#define GO_TO_BAG(from)                                                     \
    switch (c->character) {                                                 \
    case CHARACTER_ALYSSA:                                                  \
    case CHARACTER_DAVID:                                                   \
    case CHARACTER_JIM:                                                     \
        break;                                                              \
    default:                                                                \
        if (D_00389740.target >= 2 && (from) == D_00389740.target) {      \
            D_00389740.target = 4;                                         \
            request_bank_zero_sound_event_two();                            \
        }                                                                   \
        break;                                                              \
    }

/* Moves between the two answers of a question, or runs the one chosen; leaves the function.
   Both games. */
#define ASK_WHICH_ANSWER()                                              \
    if ((menu->pad & 1) && D_00720B82[0] != 0) {                          \
        request_bank_zero_sound_event_two();                            \
        D_00720B82[0] = 0;                                                \
        return 1;                                                       \
    }                                                                   \
    if ((menu->pad & 2) && D_00720B82[0] == 0) {                          \
        request_bank_zero_sound_event_two();                            \
        D_00720B82[0] = 1;                                                \
        return 1;                                                       \
    }                                                                   \
    if (D_00720B82[0] == 0) {                                             \
        return run_item_confirm_screen_a(menu, (Choice *)cell);         \
    }                                                                   \
    return run_item_confirm_screen_b(menu, (Choice *)cell)

/* Runs the item screen over a character's items, a frame: the cursor, and the step the screen is at (D_0023BFBC->step).
   `cell` is the cell the cursor is on. Returns 1 while the screen stays, 0 when it is to close.
   Both games. */
/* match: the gotos join the ends of the steps where the game joins them. */
s32 ItemMenu_RunScreen(InvCell *cell) {
    UiScreen *menu;
    DrawObjFull *c;
    s32 before;
    s32 i;
    s32 found;
    u8 kind;
    u8 item;
    s32 ran;
    s32 was;

    set_font_square_size(18);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(154, 330);
    menu = &D_00720BE0;
    c = &gPlayers[D_0023BFBC->sel];
    ran = 0;
    switch (D_00389740.depth) {
    case 0:
        return 0;
    case 1:
        if (D_00720BE0.sel == 15) {
            ASK_WHICH_ANSWER();
        }
        if (D_00720BE0.sel == 17) {
#ifdef VERSION_F2
            ASK_WHICH_ANSWER();
#else
            return run_item_confirm_screen_a(menu, (Choice *)cell);
#endif
        }
        if (D_00720BE0.sel == 16) {
            return run_room_item_take_request(menu, (Choice *)cell);
        }
        move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(c, 1);
        D_00720B82[0] = D_00389740.action;
        break;
    case 2:
        if (D_00389740.kinds[D_00389740.action] == 4) {
            was = D_00389740.target;
            if (was != 4) {
                before = was;
                move_item_cursor(menu, D_0023BFBC->itemCursor[D_0023BFBC->sel], &D_00389740.target);
                if (menu->pad & 2) {
                    GO_TO_BAG(was);
                }
            } else if (menu->pad & 1) {
                D_00389740.target = was - 1;
                request_bank_zero_sound_event_two();
            }
        } else {
            move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(c, (u8)(D_00389740.kinds[D_00389740.action] + 2));
        }
        if (D_00389740.kinds[D_00389740.action] == 6) {
            ran = dispatch_selected_inventory_command(c);
            if (ran == 1) {
                D_00389740.depth--;
                request_bank_zero_sound_event_one();
            }
        } else if (menu->pad & 0x10) {
            D_00389740.depth--;
            clear_item_message();
            request_bank_zero_sound_event_one();
        } else if (D_0023BFBC->step < 5) {
            ran = dispatch_selected_inventory_command(c);
            if (ran == 1) {
                D_00389740.depth--;
            }
        }
        D_00720B82[0] = D_00389740.action;
        break;
    }
    D_00720BA3[0] = 0;
    switch (D_0023BFBC->step) {
    case 0:
        clear_item_message();
        D_0023BFBC->unk3046 = 0;
        D_0023BFBC->step++;
        break;
    case 1:
        D_0023BFBC->unk303C = D_00389740.action;
        D_00720B82[0] = D_0023BFBC->unk303C;
        if (cell->present != 0 && (menu->pad & 0x20)) {
            if (D_00389740.kinds[D_00389740.action] == 6 && test_actor_flags_and_mode_specific_resource_action_blocking_candidate(c, 6) != 0) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            D_00389740.unk5 = 0;
            D_00389740.depth++;
            kind = D_00389740.kinds[D_00389740.action];
            if (kind != 4 && (kind != 2 || !(cell->flags & 4))) {
                if (dispatch_selected_inventory_command(c) == 1) {
                    D_00389740.depth--;
                }
            }
            request_bank_zero_sound_event_zero();
            D_0023BFBC->unk3044 = 2;
            switch (D_00389740.kinds[D_00389740.action]) {
            case 0:
            case 1:
                clear_item_message();
                break;
            case 3:
                clear_item_message();
                D_0023BFBC->step = 4;
                break;
            case 4:
                clear_item_message();
                D_0023BFBC->step = 2;
                D_0023BFBC->unk303A = D_00389740.depth;
                D_00389740.target = 0;
                break;
            case 2:
                clear_item_message();
                if (cell->flags & 4) {
                    D_00389740.target = 0;
                    D_0023BFBC->unk303D = 0;
                    D_00389740.depth = 1;
                    run_item_action_handler(2, c, &c->items[D_00389740.item]);
                    goto close;
                }
                break;
            case 5:
                D_00723F94[0] = 1;
                D_0023BFBC->unk3046 = 120;
                break;
            case 6:
                clear_item_message();
                D_0023BFBC->step = 3;
                break;
            case 8:
                request_bank_zero_sound_event_zero();
                break;
            }
            return 1;
        }
        if (menu->pad & 0x10) {
            D_00720BA3[0] = 0;
            clear_item_message();
            D_0023BFBC->part = 0;
            D_0023BFBC->unk3046 = 0;
            request_bank_zero_sound_event_one();
            return 0;
        }
        if (ran == 1) {
            goto close;
        }
        break;
    case 2:
        if (D_00389740.target != 4) {
            if (move_bounded_byte_cursor(menu, &D_0023BFBC->slot, D_0023BFBC->itemCursor[D_0023BFBC->sel]) == 1) {
                request_bank_zero_sound_event_two();
                D_00389740.target = D_0023BFBC->slot;
            } else if (menu->pad & 2) {
                /* @bug: `before` was only set when the cursor of the list below ran in this frame */
                GO_TO_BAG(before);
            }
        } else if (menu->pad & 1) {
            D_00389740.target--;
            request_bank_zero_sound_event_two();
        }
        place_inventory_cursor(D_00389740.target, &D_0023BFBC->slot, D_0023BFBC->sel, 0, 1);
        if (D_00389740.target < 4) {
            D_00720B88[0] = &D_0023BFBC->items[D_0023BFBC->sel][D_0023BFBC->slot];
        } else {
            D_00720B88[0] = &D_0023BFBC->storage[D_0023BFBC->slot - 4];
        }
        if (D_00389740.target >= 4 && c->character >= CHARACTER_YOKO) {
            if (menu->pad & 0x20) {
                if (c->character == CHARACTER_YOKO) {
                    item = c->items[D_00389740.item];
                    if (item == c->handItem) {
                        D_0023BFBC->step = 1;
                        clear_item_message();
                        request_bank_zero_sound_event_three();
                        return 1;
                    }
                    i = 0;
                    found = 0;
                    for (; i < 4; i++) {
                        if (c->extraItems[i + 1] == 0) {
                            found++;
                            break;
                        }
                    }
                    if (found == 0) {
                        D_0023BFBC->step = 1;
                        clear_item_message();
                        request_bank_zero_sound_event_three();
                        return 1;
                    }
                    c->extraItems[i + 1] = item;
                    c->items[D_00389740.item] = 0;
                    Char_TidyItems(c);
                    mark_own_items_changed(c);
                    if (c->itemEvents != 0) {
                        serialize_actor_state_message_candidate(c, 7);
                        c->itemEvents = 0;
                    }
                    D_0023BFBC->step = 1;
                    clear_item_message();
                    request_bank_zero_sound_event_zero();
#if defined(VERSION_F2) || defined(VERSION_F1_PAL)
                    goto close;
#else
                    return 1;
#endif
                }
                switch (D_0023BFBC->items[D_0023BFBC->sel][D_00389740.item].content) {
                case 300:
                    i = 0;
                    found = 0;
                    for (; i < 3; i++) {
                        if (c->extraItems[i + 1] == 0) {
                            found++;
                            break;
                        }
                    }
                    if (found == 0) {
                        goto full;
                    }
                put:
                    c->extraItems[i + 1] = c->items[D_00389740.item];
                    c->items[D_00389740.item] = 0;
                    Char_TidyItems(c);
                    mark_own_items_changed(c);
                    if (c->itemEvents != 0) {
                        serialize_actor_state_message_candidate(c, 7);
                        c->itemEvents = 0;
                    }
                    D_0023BFBC->step = 1;
                    clear_item_message();
                    request_bank_zero_sound_event_zero();
                    goto close;
                case 301:
                    i = 9;
                    found = 0;
                    for (; i < 12; i++) {
                        if (c->extraItems[i + 1] == 0) {
                            found++;
                            break;
                        }
                    }
                    if (found == 0) {
                        goto full;
                    }
                    goto put;
                case 302:
                    i = 18;
                    found = 0;
                    for (; i < 21; i++) {
                        if (c->extraItems[i + 1] == 0) {
                            found++;
                            break;
                        }
                    }
                    if (found == 0) {
                        goto full;
                    }
                    goto put;
                default:
                full:
                    D_0023BFBC->step = 1;
                    clear_item_message();
                    request_bank_zero_sound_event_three();
                    break;
                }
                goto close;
            }
        } else if (menu->pad & 0x20) {
            if (c->motionKind == 0x1C) {
                D_0023BFBC->step = 4;
            } else {
                D_0023BFBC->step = 8;
            }
            goto close;
        }
        if (menu->pad & 0x10) {
            D_0023BFBC->step = 1;
        }
        if (D_0023BFBC->unk303A != D_00389740.depth) {
            D_0023BFBC->step = 1;
        }
        break;
    case 3:
        if (ran == 1 || c->act[0] != 1 || c->act[1] != 0x24) {
            D_0023BFBC->step = 1;
            goto close;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(14));
        break;
    case 4:
        if (c->act[0] != 1 || D_00389740.unk5 == 0xFF) {
            goto close;
        }
        if (c->motionKind != 0x17 && c->motionKind != 0x1C) {
            D_0023BFBC->step = 1;
            goto close;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(15));
        break;
    case 5:
        if (menu->pad & 0x10) {
            D_0023BFBC->step = 1;
            request_bank_zero_sound_event_one();
        }
        break;
    case 6:
        if (menu->pad & 0x20) {
            run_item_action_handler(2, c, &c->items[D_00389740.item]);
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
    case 7:
        D_0023BFBC->step = 1;
        break;
    case 8:
        if (D_0023BFBC->step < 5) {
            if (dispatch_selected_inventory_command(c) == 1) {
                D_00389740.depth--;
            } else {
                return 1;
            }
        }
        D_00389740.depth--;
        clear_item_message();
        return 0;
    }
    return 1;
close:
    D_00720BA3[0] = 0;
    clear_item_message();
    D_0023BFBC->part = 0;
    D_0023BFBC->unk3046 = 0;
    return 0;
}
