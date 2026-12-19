/* FILE 2 ONLY | menus > inventory map and files > item_screen_control_f2.c */
/* The item screen's per-frame control (File 2), as drafts: update_item_screen runs the screen over a character's own
   items (a menu stack: the item list, then an action's sub-menu, with eight steps in unk3038) and
   update_item_box_screen runs it over a storage box (BOXSTEP_ steps). Both return 1 while the screen stays open and 0
   when it closes. They are readable C that does what the original does but is not byte-identical: build with
   -DNON_MATCHING to compile them. */
#include "common.h"
#include "inventory_screens_f2.h"
#include "ver.h"
#include "gamedecl.h"
#include "actorm.h"
#include "item.h"
#include "effect.h"
#include "game.h"
#include "sce.h"
#include "itemm.h"
#include "message.h"
#include "thing.h"
#include "motionm.h"
#ifdef NON_MATCHING   /* update_item_screen 687 against 907, update_item_box_screen 1116 against 1155 instructions */

extern u8 D_00720BE5;
extern u8 D_007671F2;
extern u8 D_00720BA3;
extern u8 D_00389748[]; /* the kind of command each slot action is */
extern u8 D_00723F94[];
extern InvChar gPlayers[]; /* the four characters */
extern void *D_00720B88;

/* The item screen's cursor, a block of bytes at 0x38AE30. */
typedef struct ItemCursor {
    u8 item; /* 0x0: the highlighted item */
    u8 action; /* 0x1: the highlighted action */
    u8 target; /* 0x2 */
    u8 unk3; /* 0x3 */
    u8 depth; /* 0x4: how many menus are open */
    u8 unk5; /* 0x5 */
} ItemCursor;
extern ItemCursor D_38AE30;

s32 run_item_confirm_screen_a(void *input, void *actor);
s32 run_item_confirm_screen_b(void *input, void *actor);
s32 run_room_item_take_request(void *input, void *actor);
void move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(InvChar *c,
                                                                                                   s32 mode);
void move_item_cursor(void *input, s32 count, u8 *cursor);
s32 move_bounded_byte_cursor(void *input, u8 *cur, s32 limit);
u8 dispatch_selected_inventory_command(InvChar *c);
u8 run_item_action_handler(s32 i, InvChar *c, u8 *slot);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(InvChar *c);
void place_inventory_cursor(s8 count, s8 *out, s32 who, s32 mode, s32 which);
void clear_item_message(void);
void request_bank_zero_sound_event_zero(void);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_two(void);
void request_bank_zero_sound_event_three(void);
char *get_inventory_action_help_text_unchecked(s32 n);
void Char_TidyItems(InvChar *c);
void mark_own_items_changed(InvChar *c);
s32 serialize_actor_state_message_candidate(void *a, s32 kind);
void set_font_square_size(s32 size);
void set_active_font_palette_index(s32 index);
void set_active_font_packed_rgba(u32 color);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *s);

/* Steps of the item screen (the byte at 0x3038 of its work block). */
#define ITEMSTEP_PICK 1
#define ITEMSTEP_PLACE 2

/* Moves a carried item into the first free slot of the group the item belongs to; fails (and plays the error sound)
   when the group is full. Shared by the two "store item" commands. Returns 1 when the item moved.
   File 2 only. */
static s32 store_item_in_free_slot(InvChar *c, s32 firstSlot, s32 endSlot, u8 item) {
    s32 i;
    s32 found = 0;

    for (i = firstSlot; i < endSlot; i++) {
        if (c->items[5 + i] == 0) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        D_24B22C->unk3038 = ITEMSTEP_PICK;
        clear_item_message();
        request_bank_zero_sound_event_three();
        return 0;
    }
    c->items[5 + i] = item;
    c->items[D_38AE30.item] = 0;
    Char_TidyItems(c);
    mark_own_items_changed(c);
    if (c->unkD96 != 0) {
        serialize_actor_state_message_candidate(c, 7);
        c->unkD96 = 0;
    }
    D_24B22C->unk3038 = ITEMSTEP_PICK;
    clear_item_message();
    request_bank_zero_sound_event_zero();
    return 1;
}

static s32 end_item_command(void);

/* Per-frame control of the item screen over a character's own items. The menu depth (D_38AE30.depth: 0 closed, 1 the
   item list, 2 an open sub-menu) decides which cursor moves; then the step in unk3038 runs the command the player
   confirms. Returns 1 while the screen stays open and 0 when it closes.
   File 2 only. */
s32 update_item_screen(u8 *actor) {
    InvChar *c;
    ItemMenuInput *in = &D_00720BE0;
    s32 ranBlocking = 0;
    u8 oldTarget;
    u8 kind;
    u8 cur;
    u8 *slot;
    s32 lo;
    s32 hi;
    u16 id;
    u8 *player;

    set_font_square_size(0x12);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x9A, 0x14A);
    c = &gPlayers[D_24B22C->player];

    switch (D_38AE30.depth) {
    case 0:
        return 0;
    case 1:
        switch (D_00720BE5) {
        case 0xF:
        case 0x11:
            if ((in->pressed & 1) && D_007671F2 != 0) {
                request_bank_zero_sound_event_two();
                D_007671F2 = 0;
                return 1;
            }
            if ((in->pressed & 2) && D_007671F2 == 0) {
                request_bank_zero_sound_event_two();
                D_007671F2 = 1;
                return 1;
            }
            if (D_007671F2 == 0) {
                return run_item_confirm_screen_a(in, actor);
            }
            return run_item_confirm_screen_b(in, actor);
        case 0x10:
            return run_room_item_take_request(in, actor);
        default:
            move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(c, 1);
            D_007671F2 = D_38AE30.action;
            break;
        }
        break;
    case 2:
        kind = D_00389748[D_38AE30.action];
        if (kind == 4) {
            oldTarget = D_38AE30.target;
            if (oldTarget != 4) {
                move_item_cursor(
                    in, D_24B22C->unk3109[D_24B22C->player], &D_38AE30.target);
                if (in->pressed & 2) {
                    if (c->unkBB0 != 2 && c->unkBB0 != 4 && c->unkBB0 != 5) {
                        if (D_38AE30.target >= 2 && oldTarget == D_38AE30.target) {
                            D_38AE30.target = 4;
                            request_bank_zero_sound_event_two();
                        }
                    }
                }
            } else if (in->pressed & 1) {
                D_38AE30.target = oldTarget - 1;
                request_bank_zero_sound_event_two();
            }
        } else {
            move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(
                c, (kind + 2) & 0xFF);
        }
        if (D_00389748[D_38AE30.action] == 6) {
            ranBlocking = dispatch_selected_inventory_command(c) & 0xFF;
            if (ranBlocking == 1) {
                D_38AE30.depth--;
                request_bank_zero_sound_event_one();
            }
        } else if (in->pressed & 0x10) {
            D_38AE30.depth--;
            clear_item_message();
            request_bank_zero_sound_event_one();
        } else if (D_24B22C->unk3038 < 5) {
            ranBlocking = dispatch_selected_inventory_command(c) & 0xFF;
            if (ranBlocking == 1) {
                D_38AE30.depth--;
            }
        }
        D_007671F2 = D_38AE30.action;
        break;
    default:
        break;
    }

    D_00720BA3 = 0;
    switch (D_24B22C->unk3038) {
    case 0:
        clear_item_message();
        D_24B22C->unk3046 = 0;
        D_24B22C->unk3038++;
        return 1;
    case 1:
        D_24B22C->unk303C = D_38AE30.action;
        D_007671F2 = D_24B22C->unk303C;
        if (actor[0] != 0 && (in->pressed & 0x20)) {
            if (D_00389748[D_38AE30.action] == 6 &&
                test_actor_flags_and_mode_specific_resource_action_blocking_candidate(c) != 0) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            D_38AE30.unk5 = 0;
            D_38AE30.depth++;
            kind = D_00389748[D_38AE30.action];
            if (kind != 4 && !(kind == 2 && (((InvChar *)actor)->flags48 & 4))) {
                if ((dispatch_selected_inventory_command(c) & 0xFF) == 1) {
                    D_38AE30.depth--;
                }
            }
            request_bank_zero_sound_event_zero();
            D_24B22C->unk3044 = 2;
            switch (D_00389748[D_38AE30.action]) {
            case 0:
            case 1:
                clear_item_message();
                return 1;
            case 2:
                clear_item_message();
                if (((InvChar *)actor)->flags48 & 4) {
                    D_38AE30.target = 0;
                    D_24B22C->unk303D = 0;
                    D_38AE30.depth = 1;
                    run_item_action_handler(2, c, &c->items[D_38AE30.item]);
                    return end_item_command();
                }
                return 1;
            case 3:
                clear_item_message();
                D_24B22C->unk3038 = 4;
                return 1;
            case 4:
                clear_item_message();
                D_24B22C->unk3038 = 2;
                D_24B22C->unk303A = D_38AE30.depth;
                D_38AE30.target = 0;
                return 1;
            case 5:
                D_00723F94[0] = 1;
                D_24B22C->unk3046 = 0x78;
                return 1;
            case 6:
                clear_item_message();
                D_24B22C->unk3038 = 3;
                return 1;
            case 8:
                request_bank_zero_sound_event_zero();
                return 1;
            default:
                return 1;
            }
        }
        if (in->pressed & 0x10) {
            D_00720BA3 = 0;
            clear_item_message();
            D_24B22C->unk1 = 0;
            D_24B22C->unk3046 = 0;
            request_bank_zero_sound_event_one();
            return 0;
        }
        if (ranBlocking == 1) {
            return end_item_command();
        }
        return 1;
    case 2:
        oldTarget = D_38AE30.target;
        if (oldTarget != 4) {
            if (move_bounded_byte_cursor(in, &D_24B22C->slot, D_24B22C->unk3109[D_24B22C->player]) == 1) {
                request_bank_zero_sound_event_two();
                D_38AE30.target = D_24B22C->slot;
            } else if (in->pressed & 2) {
                if (c->unkBB0 != 2 && c->unkBB0 != 4 && c->unkBB0 != 5) {
                    cur = D_38AE30.target;
                    /* @bug: the original compares against a register this path never loads; the draft uses the target
                       before the move */
                    if (cur >= 2 && oldTarget == cur) {
                        D_38AE30.target = 4;
                        request_bank_zero_sound_event_two();
                    }
                }
            }
        } else if (in->pressed & 1) {
            D_38AE30.target = oldTarget - 1;
            request_bank_zero_sound_event_two();
        }
        place_inventory_cursor(D_38AE30.target, (s8 *)&D_24B22C->slot, D_24B22C->player, 0, 1);
        if (D_38AE30.target < 4) {
            D_00720B88 = (u8 *)D_24B22C + D_24B22C->player * 0x720 + D_24B22C->slot * 0x98 + 0x20;
        } else {
            D_00720B88 = (u8 *)D_24B22C + (D_24B22C->slot - 4) * 0x98 + 0x1D38;
        }
        if (D_38AE30.target >= 4 && c->unkBB0 >= 6) {
            if (in->pressed & 0x20) {
                if (c->unkBB0 == 6) {
                    if (c->items[D_38AE30.item] == c->unkC8C) {
                        D_24B22C->unk3038 = ITEMSTEP_PICK;
                        clear_item_message();
                        request_bank_zero_sound_event_three();
                        return 1;
                    }
                    if (store_item_in_free_slot(c, 0, 4, c->items[D_38AE30.item]) == 0) {
                        return 1;
                    }
                } else {
                    player = (u8 *)D_24B22C + D_24B22C->player * 0x720 + D_38AE30.item * 0x98;
                    id = *(u16 *)(player + 0x22);
                    if (id == 0x12E) {
                        lo = 0x12;
                        hi = 0x15;
                    } else if (id == 0x12D) {
                        lo = 9;
                        hi = 0xC;
                    } else {
                        lo = 0;
                        hi = 3;
                    }
                    if (id == 0x12C || id == 0x12D || id == 0x12E) {
                        store_item_in_free_slot(c, lo, hi, c->items[D_38AE30.item]);
                    } else {
                        D_24B22C->unk3038 = ITEMSTEP_PICK;
                        clear_item_message();
                        request_bank_zero_sound_event_three();
                    }
                }
                return end_item_command();
            }
            if (in->pressed & 0x10) {
                D_24B22C->unk3038 = ITEMSTEP_PICK;
            }
        } else if (in->pressed & 0x20) {
            D_24B22C->unk3038 = (c->unk54B == 0x1C) ? 4 : 8;
            return end_item_command();
        } else if (in->pressed & 0x10) {
            D_24B22C->unk3038 = ITEMSTEP_PICK;
        }
        if (D_24B22C->unk303A != D_38AE30.depth) {
            D_24B22C->unk3038 = ITEMSTEP_PICK;
        }
        return 1;
    case 3:
        if (ranBlocking == 1 || c->unk8 != 1 || c->unk9 != 0x24) {
            D_24B22C->unk3038 = ITEMSTEP_PICK;
            return end_item_command();
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(0xE));
        return 1;
    case 4:
        if (c->unk8 == 1 && D_38AE30.unk5 != 0xFF) {
            if (c->unk54B != 0x17 && c->unk54B != 0x1C) {
                D_24B22C->unk3038 = ITEMSTEP_PICK;
                return end_item_command();
            }
            draw_text_at_cursor(get_inventory_action_help_text_unchecked(0xF));
            return 1;
        }
        return end_item_command();
    case 5:
        if (in->pressed & 0x10) {
            D_24B22C->unk3038 = ITEMSTEP_PICK;
            request_bank_zero_sound_event_one();
        }
        return 1;
    case 6:
        if (in->pressed & 0x20) {
            run_item_action_handler(2, c, &c->items[D_38AE30.item]);
            request_bank_zero_sound_event_zero();
            D_24B22C->unk3048 = 1;
            if (D_24B22C->unk303D == 0) {
                D_24B22C->unk3038++;
            }
            D_38AE30.depth = 1;
        } else if (in->pressed & 0x10) {
            request_bank_zero_sound_event_one();
            D_24B22C->unk3038++;
            D_38AE30.depth = 1;
        }
        return 1;
    case 7:
        D_24B22C->unk3038 = ITEMSTEP_PICK;
        return 1;
    case 8:
        D_38AE30.depth--;
        clear_item_message();
        return 0;
    default:
        return 1;
    }
}

extern u8 *D_00720B84; /* the slot record the item screen shows on its left */
extern void *D_00720B88; /* and the one on its right */
extern u8 D_00720B8C;
extern s8 D_00720B92;
extern u8 D_00720BA0;
extern u8 D_00720BA1;
extern u8 D_00720BA2;
extern u8 D_00720BE5;
extern u8 D_0076A60C;
extern u8 *D_0073F330[]; /* the list of actions of each item kind, ended by 0xFF */
extern u8 D_00723F94[];

void start_item_selection(void);
void end_item_selection(void);
s32 find_free_extra_item_slot(InvChar *c, s32 group);
void combine_selected_items(InvChar *c, u8 *slot);
void func_1B7FF0(void);

/* Steps of the item box screen (the byte at 0x3038 of the item screen's work block). */
enum {
    BOXSTEP_START,
    BOXSTEP_PICK_ACTION,
    BOXSTEP_PICK_ITEM,
    BOXSTEP_HELP,
    BOXSTEP_ASK_USE,
    BOXSTEP_MESSAGE,
    BOXSTEP_CONFIRM,
    BOXSTEP_WAIT,
    BOXSTEP_SWAP,
    BOXSTEP_STORE,
    BOXSTEP_MOVE
};

/* Ends the current item command (not necessarily the whole screen: several callers then go on with the next step):
   clears the cursor and the message timer, then returns 0 for the caller to pass on.
   File 2 only. */
static s32 end_item_command(void) {
    D_00720BA3 = 0;
    clear_item_message();
    D_24B22C->unk1 = 0;
    D_24B22C->unk3046 = 0;
    return 0;
}

/* Per-frame control of the item box screen (the item screen opened over a storage box or a partner's items): its
   steps choose an action, move items between the carried slots and the box, ask for confirmation and report whether
   the screen is still open (1) or closed (0).
   File 2 only. */
s32 update_item_box_screen(u8 *actor) {
    InvChar *c;
    ItemMenuInput *in = &D_00720BE0;
    u8 *table;
    s32 n;
    s32 sel;
    u8 act;
    u8 kind;
    u8 b;
    s32 result = 0;
    s32 item;
    s32 boxItem;
    s32 slot;
    s32 group;
    u16 id;
    u8 *rec;
    u8 *pickup;

    set_font_square_size(0x12);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x9A, 0x14A);
    c = &gPlayers[D_24B22C->player];
    if (D_24B22C->unk3038 > BOXSTEP_MOVE) {
        return 1;
    }

    switch (D_24B22C->unk3038) {
    case BOXSTEP_START:
        D_24B22C->unk3038++;
        D_24B22C->unk303C = 0;
        if (c->unkBB0 == 7 && in->level == 3 && *D_00720B84 == 0) {
            D_24B22C->unk303C = 3;
        }
        D_007671F2 = D_24B22C->unk303C;
        return 1;
    case BOXSTEP_PICK_ACTION:
        table = D_0073F330[D_00720BA1];
        n = 0;
        while (table[n] != 0xFF) {
            n++;
        }
        sel = D_24B22C->unk303C;
        act = table[sel];
        if (c->unkBB0 == 7 && in->level == 3 && *D_00720B84 == 0) {
            D_24B22C->unk303C = 3;
        } else {
            if ((in->repeated & 2) && sel < n - 1) {
                D_24B22C->unk303C++;
                request_bank_zero_sound_event_two();
                return 1;
            }
            if ((in->repeated & 1) && sel > 0) {
                D_24B22C->unk303C--;
                request_bank_zero_sound_event_two();
                return 1;
            }
        }
        D_007671F2 = D_24B22C->unk303C;
        result = 0;
        if (in->pressed & 0x20) {
            D_38AE30.unk5 = 0;
            kind = act;
            if (actor[0] == 0 && kind != 8 && kind != 0xA) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            b = c->unkBB0;
            if (b == 4 && kind == 4) {
                request_bank_zero_sound_event_zero();
                D_24B22C->unk3038 = BOXSTEP_MOVE;
                D_24B22C->unk3071 = D_0076A60C;
                in->boxItem = 0;
                D_24B22C->slot = 0;
                D_00720B92 = 0;
                D_00720BA0 = 0;
                D_00720BA2 = 0;
                D_00720B84 = (u8 *)D_24B22C + (D_00720B8C + 1) * 0x98 + 0x1D38;
                return 1;
            }
            if (!(b == 7 && kind == 2)) {
                if (b == 7 && kind == 4) {
                    D_38AE30.target = 0;
                    D_24B22C->slot = 0;
                }
                if (kind != 4 && kind != 8 && kind != 0xA && kind != 9) {
                    result = run_item_action_handler(kind, c, (u8 *)c + D_24B22C->unk306B + 0xC98) & 0xFF;
                }
            }
            if (kind != 8 && kind != 0xA) {
                request_bank_zero_sound_event_zero();
            } else {
                D_00720BA0 = 0;
                func_1B7FF0();
            }
            D_24B22C->unk3044 = 2;
            switch (kind) {
            case 0:
            case 1:
                clear_item_message();
                break;
            case 2:
                clear_item_message();
                if (((InvChar *)actor)->flags48 & 4) {
                    D_38AE30.target = 0;
                    D_38AE30.unk5 = 0;
                }
                if (c->unkBB0 == 5) {
                    result = run_item_action_handler(kind, c, (u8 *)c + D_24B22C->unk306B + 0xC98) & 0xFF;
                } else if (c->unkBB0 != 7) {
                    result = run_item_action_handler(2, c, (u8 *)c + in->boxRow + 1 + 0xC98) & 0xFF;
                } else {
                    result = run_item_action_handler(2, c, (u8 *)c + in->boxRow * 9 + 1 + 0xC98) & 0xFF;
                }
                break;
            case 3:
                clear_item_message();
                D_24B22C->unk3038 = BOXSTEP_ASK_USE;
                break;
            case 4:
                clear_item_message();
                D_24B22C->unk3038 = BOXSTEP_PICK_ITEM;
                D_24B22C->unk303A = 0;
                D_24B22C->slot = 0;
                break;
            case 5:
                D_24B22C->unk3046 = 0x78;
                D_00723F94[0] = 1;
                break;
            case 6:
                clear_item_message();
                D_24B22C->unk3038 = BOXSTEP_HELP;
                break;
            case 8:
                clear_item_message();
                D_24B22C->unk3038 = BOXSTEP_SWAP;
                D_24B22C->unk3071 = D_0076A60C;
                in->boxItem = 0;
                break;
            case 9:
                clear_item_message();
                D_38AE30.unk5 = 0;
                D_38AE30.target = 1;
                run_item_action_handler(2, c, (u8 *)c + in->boxRow * 9 + 1 + 0xC98);
                request_bank_zero_sound_event_zero();
                D_24B22C->unk3044 = 0;
                D_24B22C->unk3038 = BOXSTEP_START;
                return end_item_command();
            case 10:
                clear_item_message();
                D_24B22C->unk3038 = BOXSTEP_STORE;
                D_24B22C->unk3071 = D_0076A60C;
                in->boxItem = 0;
                break;
            default:
                break;
            }
        }
        if (in->pressed & 0x10) {
            clear_item_message();
            D_24B22C->unk3046 = 0;
            if (D_00720BE5 == 0xE) {
                D_00720BA2 = 1;
            }
            in->level--;
            request_bank_zero_sound_event_one();
            return 0;
        }
        if (result == 1) {
            return end_item_command();
        }
        return 1;
    case BOXSTEP_PICK_ITEM:
        if (move_bounded_byte_cursor(in, &D_24B22C->slot, D_24B22C->unk3109[D_24B22C->player]) == 1) {
            request_bank_zero_sound_event_two();
        }
        place_inventory_cursor(D_24B22C->slot, (s8 *)&D_24B22C->slot, D_24B22C->player, 0, 0);
        if (c->unkBB0 == 7) {
            D_00720B88 = (u8 *)D_24B22C + (D_24B22C->slot * 9 + 1) * 0x98 + 0x1D38;
        } else {
            D_00720B88 = (u8 *)D_24B22C + D_24B22C->player * 0x720 + D_24B22C->slot * 0x98 + 0x20;
        }
        if (in->pressed & 0x10) {
            D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
            D_00720BA3 = 0;
            request_bank_zero_sound_event_one();
            return 1;
        }
        if (actor[0] != 0 && (in->pressed & 0x20)) {
            D_38AE30.unk5 = 0;
            if (c->unkBB0 == 7) {
                D_38AE30.target = D_24B22C->slot * 9 + 1;
                n = in->boxRow * 9;
                if (D_38AE30.target == n + 1) {
                    if (D_38AE30.target != 0x1C && n + 2 != 0x1C && c->unkCB4 != 0) {
                        request_bank_zero_sound_event_three();
                    } else {
                        combine_selected_items(c, (u8 *)c + n + 2 + 0xC98);
                    }
                } else if (D_38AE30.target != 0x1C && n + 1 != 0x1C && c->unkCB4 != 0) {
                    request_bank_zero_sound_event_three();
                } else {
                    combine_selected_items(c, (u8 *)c + n + 1 + 0xC98);
                }
                D_00720BA3 = 0;
                *(u8 *)0x491340 = 1;
                D_24B22C->unk3044 = 0;
                D_24B22C->unk3038 = BOXSTEP_START;
                return end_item_command();
            }
            D_38AE30.target = D_24B22C->slot;
            D_00720BA3 = 0;
            *(u8 *)0x491340 = 1;
            D_24B22C->unk3044 = 2;
            D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
        }
        if (c->unkBB0 != 7 && c->unkBB0 != 4 && (run_item_action_handler(4, c, (u8 *)c + 0xC98) & 0xFF) == 1) {
            D_24B22C->unk3044 = 0;
            D_24B22C->unk3038 = BOXSTEP_START;
            return end_item_command();
        }
        return 1;
    case BOXSTEP_HELP:
        if (c->unk8 == 1 && c->unk9 != 0x25) {
            draw_text_at_cursor(get_inventory_action_help_text_unchecked(0xE));
            return 1;
        }
        D_24B22C->unk3044 = 0;
        D_24B22C->unk3038 = BOXSTEP_START;
        return end_item_command();
    case BOXSTEP_ASK_USE:
        if (run_item_action_handler(3, c, (u8 *)c + D_24B22C->unk306B + 0xC98) != 0) {
            D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
            return end_item_command();
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(0xF));
        return 1;
    case BOXSTEP_MESSAGE:
        if (in->pressed & 0x10) {
            D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
            request_bank_zero_sound_event_one();
        }
        return 1;
    case BOXSTEP_CONFIRM:
        kind = D_24B22C->unk303F;
        if (kind == 0xB) {
            if ((in->repeated & 1) && D_24B22C->unk303D == 1) {
                D_24B22C->unk303D = 0;
                request_bank_zero_sound_event_two();
                return 1;
            }
            if ((in->repeated & 2) && D_24B22C->unk303D == 0) {
                D_24B22C->unk303D = 1;
                request_bank_zero_sound_event_two();
                return 1;
            }
        }
        if (in->pressed & 0x20) {
            if (kind == 0xB) {
                D_38AE30.unk5 = 0;
                D_38AE30.target = D_24B22C->unk303D;
                run_item_action_handler(2, c, (u8 *)c + D_24B22C->unk3071 + 1 + 0xC98);
            } else {
                run_item_action_handler(2, c, &c->items[D_38AE30.item]);
            }
            request_bank_zero_sound_event_zero();
            D_24B22C->unk3048 = 1;
            if (D_24B22C->unk303D == 0) {
                D_24B22C->unk3038++;
            }
            D_38AE30.depth = 1;
        } else if (in->pressed & 0x10) {
            request_bank_zero_sound_event_one();
            D_24B22C->unk3038++;
            D_38AE30.depth = 1;
        }
        return 1;
    case BOXSTEP_WAIT:
        D_00720BA0 = 1;
        D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
        return 1;
    case BOXSTEP_SWAP:
        end_item_selection();
        move_item_cursor(
            in, D_24B22C->unk3109[D_24B22C->player], &in->boxItem);
        place_inventory_cursor(in->boxItem, (s8 *)&in->boxItem, D_24B22C->player, 0, 0);
        D_00720B84 = (u8 *)D_24B22C + D_24B22C->player * 0x720 + in->boxItem * 0x98 + 0x20;
        D_00720B88 = (u8 *)D_24B22C + (in->boxRow + 1) * 0x98 + 0x1D38;
        if (in->pressed & 0x20) {
            pickup = &c->items[in->boxItem];
            item = (s16)*pickup;
            boxItem = (s16)((u8 *)c)[in->boxRow + 0xC99];
            if (item != 0 && item == c->unkC8C) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            if (item == 0 && boxItem == 0) {
                start_item_selection();
                request_bank_zero_sound_event_one();
            } else {
                *pickup = boxItem;
                ((u8 *)c)[in->boxRow + 0xC99] = item;
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
            }
            clear_item_message();
            D_24B22C->unk3046 = 0;
            in->level = 0;
            in->boxRow = 0;
            end_item_selection();
            D_24B22C->unk306E = 0;
            return 1;
        }
        if (in->pressed & 0x10) {
            request_bank_zero_sound_event_one();
            start_item_selection();
            clear_item_message();
            D_24B22C->unk3046 = 0;
            in->level--;
            D_00720B88 = NULL;
            D_00720B84 = (u8 *)D_24B22C + (in->boxRow + 1) * 0x98 + 0x1D38;
            return 0;
        }
        return 1;
    case BOXSTEP_STORE:
        end_item_selection();
        move_item_cursor(
            in, D_24B22C->unk3109[D_24B22C->player], &in->boxItem);
        place_inventory_cursor(in->boxItem, (s8 *)&in->boxItem, D_24B22C->player, 0, 0);
        if (in->pressed & 0x20) {
            item = (s16)c->items[in->boxItem];
            if (item == 0) {
                boxItem = (s16)((u8 *)c)[in->boxRow * 9 + 0xC99];
                if (boxItem == 0) {
                    request_bank_zero_sound_event_three();
                } else {
                    c->items[in->boxItem] = boxItem;
                    ((u8 *)c)[in->boxRow * 9 + 0xC99] = 0;
                    Char_TidyItems(c);
                    request_bank_zero_sound_event_zero();
                }
                clear_item_message();
                D_24B22C->unk3046 = 0;
                in->level = 0;
                in->boxRow = 0;
                end_item_selection();
                D_24B22C->unk306E = 0;
                return 1;
            }
            rec = (u8 *)D_24B22C + D_24B22C->player * 0x720 + in->boxItem * 0x98;
            id = *(u16 *)(rec + 0x22);
            if (id < 0x12C || id >= 0x12F) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            group = (id == 0x12E) ? 2 : (id == 0x12D) ? 1 : 0;
            slot = find_free_extra_item_slot(c, group);
            if (slot == -1) {
                request_bank_zero_sound_event_three();
                return 1;
            }
            boxItem = (s16)((u8 *)c)[in->boxRow * 9 + 0xC99];
            if (boxItem == 0) {
                c->items[in->boxItem] = boxItem;
                ((u8 *)c)[slot + 0xC98] = item;
                start_item_selection();
                D_24B22C->unk3038 = BOXSTEP_WAIT;
                place_inventory_cursor(in->boxRow, (s8 *)&in->boxRow, D_24B22C->player, 0, 0);
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
                return 1;
            }
            if (*(u16 *)((u8 *)D_24B22C + (in->boxRow * 9 + 1) * 0x98 + 0x1D3A) == id) {
                c->items[in->boxItem] = 0;
                ((u8 *)c)[slot + 0xC98] = item;
                start_item_selection();
                D_24B22C->unk3038 = BOXSTEP_WAIT;
                place_inventory_cursor(in->boxRow, (s8 *)&in->boxRow, D_24B22C->player, 0, 0);
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
            } else {
                request_bank_zero_sound_event_three();
                return 1;
            }
        }
        if (in->pressed & 0x10) {
            start_item_selection();
            D_24B22C->unk3038 = BOXSTEP_WAIT;
            place_inventory_cursor(in->boxRow, (s8 *)&in->boxRow, D_24B22C->player, 0, 0);
            request_bank_zero_sound_event_one();
        }
        return 1;
    case BOXSTEP_MOVE:
        end_item_selection();
        D_00720BA2 = 0;
        if (move_bounded_byte_cursor(in, &D_24B22C->slot, D_24B22C->unk3109[D_24B22C->player]) == 1) {
            request_bank_zero_sound_event_two();
        }
        place_inventory_cursor(D_24B22C->slot, (s8 *)&D_24B22C->slot, D_24B22C->player, 0, 0);
        D_00720B84 = (u8 *)D_24B22C + D_24B22C->player * 0x720 + D_24B22C->slot * 0x98 + 0x20;
        D_00720B88 = (u8 *)D_24B22C + (in->boxRow + 1) * 0x98 + 0x1D38;
        if (in->pressed & 0x20) {
            D_38AE30.target = D_24B22C->slot;
            run_item_action_handler(4, c, (u8 *)c + in->boxRow + 1 + 0xC98);
            D_00720BA3 = 0;
            D_00720B92 = 0;
            D_00720B88 = NULL;
            D_00720B84 = (u8 *)D_24B22C + 0x1D38;
            clear_item_message();
            D_24B22C->unk3046 = 0;
            in->level = 0;
            in->boxRow = 0;
            end_item_selection();
            D_24B22C->unk306E = 0;
            return 1;
        }
        if (in->pressed & 0x10) {
            request_bank_zero_sound_event_one();
            D_00720BA3 = 0;
            D_00720B92 = 0;
            D_00720B88 = NULL;
            D_00720B84 = (u8 *)D_24B22C + 0x1D38;
            start_item_selection();
            clear_item_message();
            D_24B22C->unk3046 = 0;
            in->level--;
            D_00720B88 = NULL;
            D_00720B84 = (u8 *)D_24B22C + (in->boxRow + 1) * 0x98 + 0x1D38;
            return 0;
        }
        return 1;
    }
    return 1;
}
#endif
#ifdef NON_MATCHING
#include "message.h"
#endif
