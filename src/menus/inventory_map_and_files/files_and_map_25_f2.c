/* FILE 2 ONLY | menus > inventory map and files > files_and_map_25_f2.c */
/* File 2 behaviour drafts: readable C that does what the original does but is not byte-identical. Build with
   -DNON_MATCHING to compile them; the matching build ignores them. */
#include "common.h"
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
#ifdef NON_MATCHING

extern u8 D_00720BE5;
extern u8 D_007671F2;
extern u8 D_00720BA3;
extern u8 D_00389748[]; /* the kind of command each slot action is */
extern u8 D_00723F94[];
extern InvChar D_00476DD0[]; /* the four characters */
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

s32 func_006BEF50(void *input, void *actor);
s32 func_006BF0C0(void *input, void *actor);
s32 func_006BF200(void *input, void *actor);
void move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(InvChar *c, s32 mode);
void move_inventory_cursor_across_single_and_double_cell_items_candidate(void *input, s32 count, u8 *cursor);
s32 move_bounded_byte_cursor(void *input, u8 *cur, s32 limit);
u8 dispatch_selected_inventory_command(InvChar *c);
u8 dispatch_actor_context_callback(s32 i, InvChar *c, u8 *slot);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(InvChar *c);
void func_006BE460(s8 count, s8 *out, s32 who, s32 mode, s32 which);
void clear_scene_text_counter_and_first_byte_candidate(void);
void request_bank_zero_sound_event_zero(void);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_two(void);
void request_bank_zero_sound_event_three(void);
char *get_inventory_action_help_text_unchecked(s32 n);
void Char_TidyItems(InvChar *c);
void mark_selected_actor_context_notification(InvChar *c);
s32 serialize_actor_state_message_candidate(void *a, s32 kind);
void set_font_line_and_advance_size(s32 size);
void set_active_font_palette_index_word(s32 index);
void set_active_font_packed_rgba(u32 color);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *s);

/* Steps of the item screen (the byte at 0x3038 of its work block). */
#define ITEMSTEP_PICK 1
#define ITEMSTEP_PLACE 2

/* Moves a carried item into the first free slot of the group the item belongs to; fails (and plays the error sound) when
   the group is full. Shared by the two "store item" commands. Returns 1 when the item moved. */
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
        clear_scene_text_counter_and_first_byte_candidate();
        request_bank_zero_sound_event_three();
        return 0;
    }
    c->items[5 + i] = item;
    c->items[D_38AE30.item] = 0;
    Char_TidyItems(c);
    mark_selected_actor_context_notification(c);
    if (c->unkD96 != 0) {
        serialize_actor_state_message_candidate(c, 7);
        c->unkD96 = 0;
    }
    D_24B22C->unk3038 = ITEMSTEP_PICK;
    clear_scene_text_counter_and_first_byte_candidate();
    request_bank_zero_sound_event_zero();
    return 1;
}

/* REWRITE | 700 words off (687 vs 907) | confidence medium | next: the original inlines both store-item branches and the three group scans; the callee-saved register s1 is compared in the sub-menu branch without being set there (see the bug note), so a draft cannot match it exactly.
   Per-frame control of the item screen's menu stack (the depth byte at 0x38AE34: 0 closed, 1 the item list, 2 an open sub-menu). Moves the cursors,
   runs the command the player confirms, and walks the screen's step through its states. Returns 1 while the screen stays open, 0 when it closes. */
s32 func_006BF640(u8 *actor) {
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

    set_font_line_and_advance_size(0x12);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x9A, 0x14A);
    c = &D_00476DD0[D_24B22C->player];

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
                return func_006BEF50(in, actor);
            }
            return func_006BF0C0(in, actor);
        case 0x10:
            return func_006BF200(in, actor);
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
                move_inventory_cursor_across_single_and_double_cell_items_candidate(in, D_24B22C->unk3109[D_24B22C->player], &D_38AE30.target);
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
            move_inventory_slot_action_or_binary_target_cursor_from_prioritized_direction_input_candidate(c, (kind + 2) & 0xFF);
        }
        if (D_00389748[D_38AE30.action] == 6) {
            ranBlocking = dispatch_selected_inventory_command(c) & 0xFF;
            if (ranBlocking == 1) {
                D_38AE30.depth--;
                request_bank_zero_sound_event_one();
            }
        } else if (in->pressed & 0x10) {
            D_38AE30.depth--;
            clear_scene_text_counter_and_first_byte_candidate();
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
        clear_scene_text_counter_and_first_byte_candidate();
        D_24B22C->unk3046 = 0;
        D_24B22C->unk3038++;
        return 1;
    case 1:
        D_24B22C->unk303C = D_38AE30.action;
        D_007671F2 = D_24B22C->unk303C;
        if (actor[0] != 0 && (in->pressed & 0x20)) {
            if (D_00389748[D_38AE30.action] == 6 && test_actor_flags_and_mode_specific_resource_action_blocking_candidate(c) != 0) {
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
                clear_scene_text_counter_and_first_byte_candidate();
                return 1;
            case 2:
                clear_scene_text_counter_and_first_byte_candidate();
                if (((InvChar *)actor)->flags48 & 4) {
                    D_38AE30.target = 0;
                    D_24B22C->unk303D = 0;
                    D_38AE30.depth = 1;
                    dispatch_actor_context_callback(2, c, &c->items[D_38AE30.item]);
                    goto closeScreen;
                }
                return 1;
            case 3:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = 4;
                return 1;
            case 4:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = 2;
                D_24B22C->unk303A = D_38AE30.depth;
                D_38AE30.target = 0;
                return 1;
            case 5:
                D_00723F94[0] = 1;
                D_24B22C->unk3046 = 0x78;
                return 1;
            case 6:
                clear_scene_text_counter_and_first_byte_candidate();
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
            clear_scene_text_counter_and_first_byte_candidate();
            D_24B22C->unk1 = 0;
            D_24B22C->unk3046 = 0;
            request_bank_zero_sound_event_one();
            return 0;
        }
        if (ranBlocking == 1) {
            goto closeScreen;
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
                    /* @bug: the original compares against a register this path never loads; the draft uses the target before the move */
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
        func_006BE460(D_38AE30.target, (s8 *)&D_24B22C->slot, D_24B22C->player, 0, 1);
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
                        clear_scene_text_counter_and_first_byte_candidate();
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
                        clear_scene_text_counter_and_first_byte_candidate();
                        request_bank_zero_sound_event_three();
                    }
                }
                goto closeScreen;
            }
            if (in->pressed & 0x10) {
                D_24B22C->unk3038 = ITEMSTEP_PICK;
            }
        } else if (in->pressed & 0x20) {
            D_24B22C->unk3038 = (c->unk54B == 0x1C) ? 4 : 8;
            goto closeScreen;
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
            goto closeScreen;
        }
        draw_text_at_cursor(get_inventory_action_help_text_unchecked(0xE));
        return 1;
    case 4:
        if (c->unk8 == 1 && D_38AE30.unk5 != 0xFF) {
            if (c->unk54B != 0x17 && c->unk54B != 0x1C) {
                D_24B22C->unk3038 = ITEMSTEP_PICK;
                goto closeScreen;
            }
            draw_text_at_cursor(get_inventory_action_help_text_unchecked(0xF));
            return 1;
        }
        goto closeScreen;
    case 5:
        if (in->pressed & 0x10) {
            D_24B22C->unk3038 = ITEMSTEP_PICK;
            request_bank_zero_sound_event_one();
        }
        return 1;
    case 6:
        if (in->pressed & 0x20) {
            dispatch_actor_context_callback(2, c, &c->items[D_38AE30.item]);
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
        clear_scene_text_counter_and_first_byte_candidate();
        return 0;
    default:
        return 1;
    }

closeScreen:
    D_00720BA3 = 0;
    clear_scene_text_counter_and_first_byte_candidate();
    D_24B22C->unk1 = 0;
    D_24B22C->unk3046 = 0;
    return 0;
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

void enable_inventory_ui_selection_flag(void);
void clear_inventory_ui_selection_flag_candidate(void);
s32 find_free_extra_item_slot(InvChar *c, s32 group);
void func_006B3000(InvChar *c, u8 *slot);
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

/* Leaves the screen by reporting that it closed: clears the cursor and the message timer. */
static s32 close_item_screen(void) {
    D_00720BA3 = 0;
    clear_scene_text_counter_and_first_byte_candidate();
    D_24B22C->unk1 = 0;
    D_24B22C->unk3046 = 0;
    return 0;
}

/* REWRITE | 728 words off (1116 vs 1155) | confidence medium | next: the original spreads the item-box exits over many separate stores (the pair 3044/3038 is stored twice in four exits) and keeps sign-extended halfword copies of byte items; write those out. The register a2 that the original reads after find_free_extra_item_slot holds the carried item.
   Per-frame control of the item box screen (an item screen opened over a storage box or a partner's items): its steps choose an action, move items between the carried slots and the box, ask for confirmation and report whether the screen is still open (1) or closed (0). */
s32 func_006C0520(u8 *actor) {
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

    set_font_line_and_advance_size(0x12);
    set_active_font_palette_index_word(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x9A, 0x14A);
    c = &D_00476DD0[D_24B22C->player];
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
                    result = dispatch_actor_context_callback(kind, c, (u8 *)c + D_24B22C->unk306B + 0xC98) & 0xFF;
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
                clear_scene_text_counter_and_first_byte_candidate();
                break;
            case 2:
                clear_scene_text_counter_and_first_byte_candidate();
                if (((InvChar *)actor)->flags48 & 4) {
                    D_38AE30.target = 0;
                    D_38AE30.unk5 = 0;
                }
                if (c->unkBB0 == 5) {
                    result = dispatch_actor_context_callback(kind, c, (u8 *)c + D_24B22C->unk306B + 0xC98) & 0xFF;
                } else if (c->unkBB0 != 7) {
                    result = dispatch_actor_context_callback(2, c, (u8 *)c + in->boxRow + 1 + 0xC98) & 0xFF;
                } else {
                    result = dispatch_actor_context_callback(2, c, (u8 *)c + in->boxRow * 9 + 1 + 0xC98) & 0xFF;
                }
                break;
            case 3:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = BOXSTEP_ASK_USE;
                break;
            case 4:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = BOXSTEP_PICK_ITEM;
                D_24B22C->unk303A = 0;
                D_24B22C->slot = 0;
                break;
            case 5:
                D_24B22C->unk3046 = 0x78;
                D_00723F94[0] = 1;
                break;
            case 6:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = BOXSTEP_HELP;
                break;
            case 8:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = BOXSTEP_SWAP;
                D_24B22C->unk3071 = D_0076A60C;
                in->boxItem = 0;
                break;
            case 9:
                clear_scene_text_counter_and_first_byte_candidate();
                D_38AE30.unk5 = 0;
                D_38AE30.target = 1;
                dispatch_actor_context_callback(2, c, (u8 *)c + in->boxRow * 9 + 1 + 0xC98);
                request_bank_zero_sound_event_zero();
                D_24B22C->unk3044 = 0;
                D_24B22C->unk3038 = BOXSTEP_START;
                return close_item_screen();
            case 10:
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3038 = BOXSTEP_STORE;
                D_24B22C->unk3071 = D_0076A60C;
                in->boxItem = 0;
                break;
            default:
                break;
            }
        }
        if (in->pressed & 0x10) {
            clear_scene_text_counter_and_first_byte_candidate();
            D_24B22C->unk3046 = 0;
            if (D_00720BE5 == 0xE) {
                D_00720BA2 = 1;
            }
            in->level--;
            request_bank_zero_sound_event_one();
            return 0;
        }
        if (result == 1) {
            return close_item_screen();
        }
        return 1;
    case BOXSTEP_PICK_ITEM:
        if (move_bounded_byte_cursor(in, &D_24B22C->slot, D_24B22C->unk3109[D_24B22C->player]) == 1) {
            request_bank_zero_sound_event_two();
        }
        func_006BE460(D_24B22C->slot, (s8 *)&D_24B22C->slot, D_24B22C->player, 0, 0);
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
                        func_006B3000(c, (u8 *)c + n + 2 + 0xC98);
                    }
                } else if (D_38AE30.target != 0x1C && n + 1 != 0x1C && c->unkCB4 != 0) {
                    request_bank_zero_sound_event_three();
                } else {
                    func_006B3000(c, (u8 *)c + n + 1 + 0xC98);
                }
                D_00720BA3 = 0;
                *(u8 *)0x491340 = 1;
                D_24B22C->unk3044 = 0;
                D_24B22C->unk3038 = BOXSTEP_START;
                return close_item_screen();
            }
            D_38AE30.target = D_24B22C->slot;
            D_00720BA3 = 0;
            *(u8 *)0x491340 = 1;
            D_24B22C->unk3044 = 2;
            D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
        }
        if (c->unkBB0 != 7 && c->unkBB0 != 4 && (dispatch_actor_context_callback(4, c, (u8 *)c + 0xC98) & 0xFF) == 1) {
            D_24B22C->unk3044 = 0;
            D_24B22C->unk3038 = BOXSTEP_START;
            return close_item_screen();
        }
        return 1;
    case BOXSTEP_HELP:
        if (c->unk8 == 1 && c->unk9 != 0x25) {
            draw_text_at_cursor(get_inventory_action_help_text_unchecked(0xE));
            return 1;
        }
        D_24B22C->unk3044 = 0;
        D_24B22C->unk3038 = BOXSTEP_START;
        return close_item_screen();
    case BOXSTEP_ASK_USE:
        if (dispatch_actor_context_callback(3, c, (u8 *)c + D_24B22C->unk306B + 0xC98) != 0) {
            D_24B22C->unk3038 = BOXSTEP_PICK_ACTION;
            return close_item_screen();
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
                dispatch_actor_context_callback(2, c, (u8 *)c + D_24B22C->unk3071 + 1 + 0xC98);
            } else {
                dispatch_actor_context_callback(2, c, &c->items[D_38AE30.item]);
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
        clear_inventory_ui_selection_flag_candidate();
        move_inventory_cursor_across_single_and_double_cell_items_candidate(in, D_24B22C->unk3109[D_24B22C->player], &in->boxItem);
        func_006BE460(in->boxItem, (s8 *)&in->boxItem, D_24B22C->player, 0, 0);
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
                enable_inventory_ui_selection_flag();
                request_bank_zero_sound_event_one();
            } else {
                *pickup = boxItem;
                ((u8 *)c)[in->boxRow + 0xC99] = item;
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
            }
            clear_scene_text_counter_and_first_byte_candidate();
            D_24B22C->unk3046 = 0;
            in->level = 0;
            in->boxRow = 0;
            clear_inventory_ui_selection_flag_candidate();
            D_24B22C->unk306E = 0;
            return 1;
        }
        if (in->pressed & 0x10) {
            request_bank_zero_sound_event_one();
            enable_inventory_ui_selection_flag();
            clear_scene_text_counter_and_first_byte_candidate();
            D_24B22C->unk3046 = 0;
            in->level--;
            D_00720B88 = NULL;
            D_00720B84 = (u8 *)D_24B22C + (in->boxRow + 1) * 0x98 + 0x1D38;
            return 0;
        }
        return 1;
    case BOXSTEP_STORE:
        clear_inventory_ui_selection_flag_candidate();
        move_inventory_cursor_across_single_and_double_cell_items_candidate(in, D_24B22C->unk3109[D_24B22C->player], &in->boxItem);
        func_006BE460(in->boxItem, (s8 *)&in->boxItem, D_24B22C->player, 0, 0);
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
                clear_scene_text_counter_and_first_byte_candidate();
                D_24B22C->unk3046 = 0;
                in->level = 0;
                in->boxRow = 0;
                clear_inventory_ui_selection_flag_candidate();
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
                enable_inventory_ui_selection_flag();
                D_24B22C->unk3038 = BOXSTEP_WAIT;
                func_006BE460(in->boxRow, (s8 *)&in->boxRow, D_24B22C->player, 0, 0);
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
                return 1;
            }
            if (*(u16 *)((u8 *)D_24B22C + (in->boxRow * 9 + 1) * 0x98 + 0x1D3A) == id) {
                c->items[in->boxItem] = 0;
                ((u8 *)c)[slot + 0xC98] = item;
                enable_inventory_ui_selection_flag();
                D_24B22C->unk3038 = BOXSTEP_WAIT;
                func_006BE460(in->boxRow, (s8 *)&in->boxRow, D_24B22C->player, 0, 0);
                Char_TidyItems(c);
                request_bank_zero_sound_event_zero();
            } else {
                request_bank_zero_sound_event_three();
                return 1;
            }
        }
        if (in->pressed & 0x10) {
            enable_inventory_ui_selection_flag();
            D_24B22C->unk3038 = BOXSTEP_WAIT;
            func_006BE460(in->boxRow, (s8 *)&in->boxRow, D_24B22C->player, 0, 0);
            request_bank_zero_sound_event_one();
        }
        return 1;
    case BOXSTEP_MOVE:
        clear_inventory_ui_selection_flag_candidate();
        D_00720BA2 = 0;
        if (move_bounded_byte_cursor(in, &D_24B22C->slot, D_24B22C->unk3109[D_24B22C->player]) == 1) {
            request_bank_zero_sound_event_two();
        }
        func_006BE460(D_24B22C->slot, (s8 *)&D_24B22C->slot, D_24B22C->player, 0, 0);
        D_00720B84 = (u8 *)D_24B22C + D_24B22C->player * 0x720 + D_24B22C->slot * 0x98 + 0x20;
        D_00720B88 = (u8 *)D_24B22C + (in->boxRow + 1) * 0x98 + 0x1D38;
        if (in->pressed & 0x20) {
            D_38AE30.target = D_24B22C->slot;
            dispatch_actor_context_callback(4, c, (u8 *)c + in->boxRow + 1 + 0xC98);
            D_00720BA3 = 0;
            D_00720B92 = 0;
            D_00720B88 = NULL;
            D_00720B84 = (u8 *)D_24B22C + 0x1D38;
            clear_scene_text_counter_and_first_byte_candidate();
            D_24B22C->unk3046 = 0;
            in->level = 0;
            in->boxRow = 0;
            clear_inventory_ui_selection_flag_candidate();
            D_24B22C->unk306E = 0;
            return 1;
        }
        if (in->pressed & 0x10) {
            request_bank_zero_sound_event_one();
            D_00720BA3 = 0;
            D_00720B92 = 0;
            D_00720B88 = NULL;
            D_00720B84 = (u8 *)D_24B22C + 0x1D38;
            enable_inventory_ui_selection_flag();
            clear_scene_text_counter_and_first_byte_candidate();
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
