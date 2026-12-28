/* FILE 2 ONLY | menus > inventory map and files > item_screen_f2.c */
/* Small pieces of the item and file screens (File 2): the text of a file's title and description, the name of an
   item, the file list's pad control (update_file_pages_menu), the item action buttons, the yes and no question and two
   drafts (the cursor place and the tab strip). The item screen's per-frame control is in item_screen_control_f2.c and
   its drawing in inventory_drawing_f2.c. */

#include "common.h"
#include "menu_ver.h"
#include "inventory_screens_f2.h"
#include "actord.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "ver.h"
#include "thing.h"
#include "effect.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "options.h"

extern char D_0070DDB0[];
extern u8 D_00720BE1[];             /* the answer picked: 0 the first */
extern char D_00766CF0[];
extern char D_00766DE0[];
void set_font_square_size(s32 size);
void set_active_font_cursor_xy(s32 x, s32 y);
void set_active_font_draw_order(s32 z);
void set_active_font_palette_index(s32 clut);
void set_active_font_packed_rgba(u32 color);
char *get_plain_yes_no_label_unchecked(s32 n);
char *get_message_table_entry_text(s32 id);
char *get_message_string_second(s32 id);
char **func_1C1DA0(void);
void func_1B5090(const char *text);


/* The item message window's work block (File 2 layout), named by offset. */
typedef struct ItemMsgWork {
    u8 pad000[0x30];
    s32 selected; /* 0x30: index into the table at 0x58 */
    u8 pad034[0x58 - 0x34];
    void *table[1]; /* 0x58 */
} ItemMsgWork;

/* One piece of the message window's frame handed to append_background_sprite (36 bytes). */
typedef struct ItemMsgPiece {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    u8 pad04[0x20 - 0x4];
    void *data; /* 0x20 */
} ItemMsgPiece;

extern ItemMsgWork *gFilesBackground;
extern ItemMsgPiece D_006FFAA4;
extern ItemMsgPiece D_006FFAC8;
extern s16 D_0023B208[];
extern u8 D_00723F9E;
void append_background_sprite(ItemMsgPiece *piece);
void write_background_scroll_uv(ItemMsgWork *work, void *slot);



/* A 12-byte draw record for the sprite and rectangle drawer; the popup sets only its position. */
typedef struct UiRect {
    s16 unk0; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 x; /* 0x04 */
    s16 y; /* 0x06 */
    f32 unk8; /* 0x08 */
} UiRect;

typedef struct UiPoint {
    s16 x;
    s16 y;
} UiPoint;

/* The highlight record seen as pairs of halfwords, the way the popup copies it. */
typedef struct UiRectRaw {
    UiPoint pt[3];
} UiRectRaw;
extern u8 D_007671F2[];
extern u8 D_00767210[];
extern u8 D_00767211[];
extern u8 *D_0073F330[];
extern UiRect D_0073FB80[2];
extern u8 D_00720BA4[];
void draw_ui_sprites(UiRect *rect, s32 n, u32 color);
char *get_inventory_menu_label(s32 n);
s32 measure_text_width(char *s);
void draw_text_at_cursor(char *s);

void request_bank_zero_sound_event_two(void);
void request_bank_zero_sound_event_one(void);
void request_bank_zero_sound_event_zero(void);
void close_status_menu(void);
s32 close_menu_if_not_usable(void);
s32 count_found_files(void);
void open_found_file(s32 n);
void play_bank_sound_default(s32 a, s32 b);
#ifdef NON_MATCHING
/* One 0x98-byte item cell of the item screen's work block (at 0x20); bit 7 of its first byte marks a full-width
   item. */
typedef struct InventoryCell {
    u8 flags; /* 0x00 */
    u8 pad01[0x98 - 0x1];
} InventoryCell;

/* A slot of the actor table (0x1100 bytes each). */
typedef struct ActorSlot {
    u8 pad000[0x1E2];
    u16 unk1E2; /* 0x1E2 */
    u8 pad1E4[0x1100 - 0x1E4];
} ActorSlot;

/* Where the item cursor sits for the two slots being chosen (File 2 layout), named by offset. */
typedef struct CursorPlacement {
    u8 pad00[0xC];
    s8 unkC; /* 0x0C */
    s8 unkD; /* 0x0D */
    s16 unkE; /* 0x0E */
    s16 unk10; /* 0x10 */
    s8 unk12; /* 0x12 */
    s8 unk13; /* 0x13 */
    s16 unk14; /* 0x14 */
    s16 unk16; /* 0x16 */
    u8 pad18[0x23 - 0x18];
    s8 unk23; /* 0x23 */
} CursorPlacement;

extern CursorPlacement D_00720B80;
extern s16 D_00740A90[];
extern s16 D_00740A92[];
extern ActorSlot gPlayers[];
extern u32 D_24AFCC;
s32 test_any_room_owner_by_session_mode(s32 player);
#endif

typedef struct {
    u16 base;
    u16 count;
} NameRange;

extern NameRange D_006FE4E0[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern s8 D_00723FA2[];
extern u8 *D_24B230;
u8 *find_room_message_block(u8 id);
void decode_ff_xor_message_string(u8 *src, s8 *dst);

UiPoint D_0073FB60[8] = {
    { 396, 96 },
    { 396, 120 },
    { 396, 144 },
    { 396, 168 },
    { 396, 192 },
    { 396, 216 },
    { 0, 0 },
    { 0, 0 },
};

/* Makes the actor visible. Identical to set_actor_visible_b; no C code calls either (they sit in a table).
   File 2 only. */
void set_actor_visible_a(ActorF2 *a) {
    a->visible = 1;
}

/* Makes the actor visible. Identical to set_actor_visible_a.
   File 2 only. */
void set_actor_visible_b(ActorF2 *a) {
    a->visible = 1;
}


#ifdef NON_MATCHING   /* draw_screen_tab_strip: 75 instructions against 66; the work pointer sits in one register */

/* Draws the strip of three tab pieces across the top of the item message window, then the piece of the current tab
   (D_00723F9E) with its background scrolling.
   File 2 only. */
void draw_screen_tab_strip(void) {
    ItemMsgWork *work = gFilesBackground;
    ItemMsgPiece piece;
    s32 i;

    piece = D_006FFAA4;
    for (i = 0; i < 3; i++) {
        piece.x = D_0023B208[i] + 7;
        piece.y = 0x1C;
        append_background_sprite(&piece);
    }
    piece = D_006FFAC8;
    piece.data = work->table;
    piece.x = D_0023B208[D_00723F9E] + 7;
    piece.y = 0x1C;
    append_background_sprite(&piece);
    write_background_scroll_uv(work, work->table[work->selected]);
}
#endif


/* Copies the first string of a message table entry into a buffer (an empty one when there is none) and returns the
   buffer.
   File 2 only. */
char *copy_file_title_text(s32 id) {
    const char *text = get_message_table_entry_text(id);

    if (text == NULL) {
        D_00766DE0[0] = 0;
    } else {
        strcpy(D_00766DE0, text);
    }
    return D_00766DE0;
}

/* Copies the second string of a message table entry into a buffer (an empty one when there is none) and returns the
   buffer.
   File 2 only. */
char *copy_file_description_text(s32 id) {
    const char *text = get_message_string_second(id);

    if (text == NULL) {
        D_00766CF0[0] = 0;
    } else {
        strcpy(D_00766CF0, text);
    }
    return D_00766CF0;
}

/* Returns the readable name of an item in a shared buffer (an empty string when it has none). Items numbered 10000
   and up belong to the room and take their name from the scenario's text record; the others are found by number range
   in the common item text. File 1's twin has the same name.
   File 2 only. */
s8 *get_item_name_text(s32 itemId) {
    s32 itemNo = itemId & 0xFFFF;
    s8 *name = D_00723FA2;
    u8 *srcText = NULL;
    u8 *sceneRec;
    u8 *table;
    u8 *entry;
    s32 row;
    s32 itemKey;
    u32 first;
    u32 rangeBase;

    D_00723FA2[0] = 0;
    if (itemNo >= 0x2710) {
        sceneRec = find_room_message_block((u8)gOptions.scenario);
        if (sceneRec != NULL) {
            itemKey = (u16)itemId - D_00723EC4[0];
            entry = sceneRec + 4;
            for (row = 0; row < 32; row++, entry += 4) {
                if (itemKey == entry[3]) {
                    break;
                }
            }
            if (row <= sceneRec[3]) {
                srcText = sceneRec + (row << 6) + 0x84;
            }
        }
    } else {
        table = D_24B230;
        if (table != NULL) {
            for (row = 0; row < 9; row++) {
                if (itemNo < D_006FE4E0[row].base + D_006FE4E0[row].count) {
                    break;
                }
            }
            if (row >= 9) {
                row = 8;
            }
            rangeBase = D_006FE4E0[row].base;
            first = D_006FE508[row];
            row = D_006FE509[row];
            entry = table + 4;
            itemKey = itemNo - rangeBase;
            entry += first * 4;
            while ((s32)first <= (s32)row) {
                if (itemKey == entry[3]) {
                    break;
                }
                first++;
                entry += 4;
            }
            if ((s32)first <= row) {
                srcText = table + (first << 6) + 0x204;
            }
        }
    }
    if (srcText == NULL) {
        return name;
    }
    decode_ff_xor_message_string(srcText, name);
    return D_00723FA2;
}
#ifdef NON_MATCHING   /* place_inventory_cursor: 259 against 266; slot flag pointer and coordinates stay in registers */

/* Works out where the item cursor of a player's slot sits on the item screen: the cell for the player's place among
   the other players in the room, then the cells laid two to a row (a full-width item takes a whole row). Stores the
   cell and the item count in the cursor record chosen by `which`, and returns the count through `out`.
   File 2 only. */
void place_inventory_cursor(s8 count, s8 *out, s32 who, s32 mode, s32 which) {
    InventoryCell *slots = (InventoryCell *)D_24B22C->slotArea;
    InventoryCell *slot;
    s16 rank = 0;
    s16 x;
    s16 y;
    s16 startX;
    s32 column;
    s32 i;
    u32 player;

    if (who != gGame.playerNo) {
        for (player = 0; player < D_24AFCC; player++) {
            if (player == gGame.playerNo) {
                continue;
            }
            if (test_any_room_owner_by_session_mode(player) == 1 && gOptions.room == gPlayers[player].unk1E2) {
                rank++;
            }
            if (player == who) {
                break;
            }
        }
    }
    if (mode == 0) {
        s32 col = 0;

        slot = &slots[who * 12];
        startX = D_00740A90[rank * 2] - 2;
        y = D_00740A92[rank * 2] + 0x30;
        x = startX;
        if ((count & 0xFF) >= 4) {
            x = (s16)(D_00740A90[0] - 2) + 0x34;
            y = (s16)(D_00740A92[0] + 0x30) + (s16)((D_24B22C->unk3109[who] >> 1) * 0x34 + 4);
        } else {
            for (i = 0; i < (count & 0xFF); i++) {
                column = col & 1;
                if (slot->flags & 0x80) {
                    x = startX;
                    y += 0x34;
                    col += 2;
                } else {
                    if (column == 0) {
                        x += 0x34;
                    } else {
                        x = startX;
                        y += 0x34;
                    }
                    col += 1;
                }
                slot++;
            }
        }
    } else if (mode == 1) {
        slot = &slots[49];
        x = (s16)(D_00740A90[0] - 2) + 0x34;
        y = (s16)(D_00740A92[0] + 0x30) + (s16)((D_24B22C->unk3109[who] >> 1) * 0x34 + 4);
    } else {
        s32 col = 0;

        slot = &slots[50];
        startX = D_00740A90[0] - 2;
        x = startX;
        y = D_00740A92[0] + 0x30;
        for (i = 0; i < (count & 0xFF); i++) {
            column = col & 1;
            if (slot->flags & 0x80) {
                x = startX;
                y += 0x34;
                col += 2;
            } else {
                if (column == 0) {
                    x += 0x34;
                } else {
                    x = startX;
                    y += 0x34;
                }
                col += 1;
            }
            slot++;
        }
    }
    if (which == 0) {
        D_00720B80.unkC = count;
        D_00720B80.unkD = (slot->flags & 0x80) ? 1 : 0;
        D_00720B80.unkE = x;
        D_00720B80.unk10 = y;
    } else {
        D_00720B80.unk12 = count;
        D_00720B80.unk13 = (slot->flags & 0x80) ? 1 : 0;
        D_00720B80.unk14 = x;
        D_00720B80.unk16 = y;
        D_00720B80.unk23 = 1;
    }
    *out = count;
}
#endif

/* match: copy propagation is off, which keeps the cursor step's values in the original's registers. */
#pragma push
#pragma opt_propagation off
/* Pad control of both file pages, the list (page 1) and the open file (page 2): step 0 sets the list up, step 1 waits
   for the entry count, step 2 moves the row
   (six rows show) and scrolls, confirm opens the entry, step 3 moves between the open file's pages or goes back. Cancel
   closes the menu with close_status_menu; the page buttons (pad bits 0x400 and 0x800) ask for the previous or next
   screen.
   File 2 only. */
void update_file_pages_menu(void) {
    u8 *row;
    s16 *scroll;
    u32 repeated;
    s16 *scroll2;
    ItemMenuState *list2;
    u8 *row2;
    ItemMenuState *list;
    ItemMenuInput *menu = &D_00720BE0;

    if (close_menu_if_not_usable() != 1) {
        if (menu->step == 1 || menu->step == 2) {
            if (menu->pressed & 0x400) {
                menu->unk33C0 = 1;
                return;
            }
            if (menu->pressed & 0x800) {
                menu->unk33C0 = 2;
                return;
            }
        }
        switch (menu->step) {
        default:
            return;
        case 0:
            D_00720BA4[0] = 1;
            D_24B22C->unk3074 = 0;
            D_24B22C->unk3075 = 0;
            D_24B22C->unk3076 = 0;
            D_24B22C->unk3077 = 0xFF;
            D_24B22C->unk307A = (u8)count_found_files();
            D_24B22C->unk307C = 0;
            menu->step++;
            return;
        case 1:
            if (D_24B22C->unk307A != 0) {
                menu->step++;
                break;
            }
            if (menu->pressed & 0x8010) {
                close_status_menu();
            }
            break;
        case 2:
            repeated = menu->repeated;
            if (repeated & 1) {
                list = D_24B22C;
                row = &list->unk3076;
                if (list->unk3076 != 0) {
                    *row = list->unk3076 - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
                scroll = &list->unk307C;
                if (list->unk307C != 0) {
                    *scroll = list->unk307C - 1;
                    request_bank_zero_sound_event_two();
                    return;
                }
            }
            if (repeated & 2) {
                list2 = D_24B22C;
                row2 = &list2->unk3076;
                if (list2->unk3076 != 5) {
                    if (list2->unk3076 != list2->unk307A - 1) {
                        *row2 = list2->unk3076 + 1;
                        request_bank_zero_sound_event_two();
                        return;
                    }
                } else {
                    scroll2 = &list2->unk307C;
                    if (list2->unk307C + 5 != list2->unk307A - 1) {
                        *scroll2 = list2->unk307C + 1;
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
                D_24B22C->unk307F = 0;
                menu->step++;
                open_found_file(D_24B22C->unk3076 + D_24B22C->unk307C);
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
                return;
            }
            if (menu->repeated & 8) {
                if (D_24B22C->unk307F != D_24B22C->unk307E - 1) {
                    D_24B22C->unk307F++;
                    play_bank_sound_default(0xA, 0);
                    return;
                }
            }
            if (menu->repeated & 4) {
                if (D_24B22C->unk307F != 0) {
                    D_24B22C->unk307F--;
                    play_bank_sound_default(0xA, 0);
                }
            }
            break;
        }
    }
}
#pragma pop

/* Draws the item screen's action buttons: a box for each action of the item (a list ended by 0xFF), a highlight on the
   chosen one and the action's label centred in the box.
   File 2 only. */
void draw_item_action_buttons(void) {
    s16 x;
    UiRect box;
    UiRect highlight;
    s32 i;
    u8 *action;
    char *name;
    s16 *rowX;
    s16 *rowY;
    s16 *highlightX;
    s32 offset;
    s16 y;
    s16 *highlightY;

    if (D_00767210[0] == 0) {
        return;
    }
    action = D_0073F330[D_00767211[0]];
    if (action == NULL) {
        return;
    }
    if (D_24B22C->unk3038 < 5) {
        set_font_square_size(0x10);
        set_active_font_packed_rgba(0x80808080);
        box = D_0073FB80[0];
        i = 0;
        /* match: the highlight record is copied as three pairs of halfwords. */
        *(UiRectRaw *)&highlight = *(UiRectRaw *)&D_0073FB80[1];
        rowX = &box.x;
        rowY = &box.y;
        highlightX = &highlight.x;
        highlightY = &highlight.y;
        for (; *action != 0xFF; action++, i++) {
            x = D_0073FB60[i].x;
            y = D_0073FB60[i].y;
            *rowX = x;
            *rowY = y;
            draw_ui_sprites(&box, 1, -1);
            if (D_007671F2[0] == i) {
                *highlightX = x;
                *highlightY = y;
                draw_ui_sprites(&highlight, 1, -1);
            }
            set_active_font_cursor_xy(x + 0x12, y + 4);
            if (D_00767211[0] == 9 && *action == 4) {
                name = get_inventory_menu_label(0xB);
            } else {
                name = get_inventory_menu_label(*action - 1);
            }
            offset = measure_text_width(name);
            offset = (0x70 - offset * 8) / 2;
            set_active_font_cursor_xy(x + offset, y + 4);
            draw_text_at_cursor(name);
        }
    }
}

/* Draws a two-line question with Yes and No, the picked answer (D_00720BE1) in red.
   File 2 only. */
void draw_yes_no_question(void) {
    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    set_active_font_cursor_xy(0x96, 0xB8);
    func_1B5090(func_1C1DA0()[0]);
    set_active_font_cursor_xy(0x96, 0xCC);
    func_1B5090(func_1C1DA0()[1]);
    if (D_00720BE1[0] == 0) {
        set_active_font_packed_rgba(0x80000080);
        func_1B5090(get_plain_yes_no_label_unchecked(0));
        set_active_font_packed_rgba(0x80808080);
        func_1B5090(D_0070DDB0);
        func_1B5090(get_plain_yes_no_label_unchecked(1));
    } else {
        set_active_font_packed_rgba(0x80808080);
        func_1B5090(get_plain_yes_no_label_unchecked(0));
        func_1B5090(D_0070DDB0);
        set_active_font_packed_rgba(0x80000080);
        func_1B5090(get_plain_yes_no_label_unchecked(1));
    }
}

s32 disabled_feature_query_zero(s32 id);
s32 FlagBank_Test(s32 i);
void decode_message_text_range(u8 *dst, u8 *base, s32 from, s32 to);
extern s32 *D_0023BFB4;
extern s32 D_0076A6B8[];

/* Opens the n-th file found so far (its byte-bank flag set; the feature 0x5B query always returns 0, so that is the
   branch that runs): keeps its number at 0x3077, its page text, its choice count and where its pages end. Nothing is
   opened while no file list is loaded (D_0076A6B8).
   File 2's copy of File 1's open_found_file. File 2 only.
   File 2 only. */
void open_found_file(s32 n) {
    s32 i;
    s32 *p;
    s32 k;
    s32 len;
    u8 *base;
    u32 flags;
    s32 from;

    D_24B22C->unk307E = 0;
    D_24B22C->unk307F = 0;
    FIELD(D_24B22C, u8 *, MENU_AT(0x3100)) = NULL;
    D_24B22C->unk3077 = 0xFF;
    if (D_0076A6B8[0] != 0 && (p = D_0023BFB4) != NULL) {
        base = (u8 *)p;
        p++;
        if (disabled_feature_query_zero(0x5B) == 0) {
            k = 0;
            for (i = 0; i < FIELD(D_24B22C, s16, MENU_AT(0x3078)); i++) {
                if (FlagBank_Test(i) == 1) {
                    if (k == n) {
                        D_24B22C->unk3077 = i;
                        break;
                    }
                    k++;
                }
                p = (s32 *)(base + *p);
            }
        } else {
            for (i = 0; i < n; i++) {
                p = (s32 *)(base + *p);
            }
            D_24B22C->unk3077 = n;
        }
        len = p[0];
        flags = p[1];
        from = p[2];
        FIELD(D_24B22C, u8 *, MENU_AT(0x3100)) = (u8 *)(p + 3);
        decode_message_text_range((u8 *)D_24B22C + MENU_AT(0x3080), base, from, p[3]);
        D_24B22C->unk307E = flags & 0xFFFF;
        FIELD(D_24B22C, u8, MENU_AT(0x3108)) = (flags & 0xFFFF0000) >> 16;
        FIELD(D_24B22C, u8 *, MENU_AT(0x3104)) = base + len;
    }
}

NameRange D_006FE4E0[16] = {
    { 0, 33 },
    { 100, 20 },
    { 150, 11 },
    { 200, 12 },
    { 250, 14 },
    { 300, 19 },
    { 400, 21 },
    { 450, 7 },
    { 0x2710, 0x1388 },
    { 0, 0 },
    { 0x1C00, 0x3630 },
    { 0x4D41, 0x715E },
    { 0x7F7F, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

u8 *D_006FE520[20] = {
    (u8 *)0x24a1b8, (u8 *)0x24a1b8, (u8 *)0x24a1c0, (u8 *)0x24a1c8, (u8 *)0x24a1cc, (u8 *)0x24a1b8, (u8 *)0x24a1d0,
    (u8 *)0x24a1d4, (u8 *)0x24a1d8, (u8 *)0x24a1dc, (u8 *)0x24a1e0, (u8 *)0x24a1e8, (u8 *)0x24a1f0, (u8 *)0x24a1f8,
    (u8 *)0x24a1fc, (u8 *)0x24a200, (u8 *)0x24a204, (u8 *)0x24a208, NULL, NULL,
};

UiRect D_0073FB80[2] = {
    { 10, 0, 396, 96, 2.204209e-39f },
    { 9, 0, 396, 96, 2.204209e-39f },
};
