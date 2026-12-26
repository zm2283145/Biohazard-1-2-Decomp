/* FILE 2 ONLY | menus > inventory map and files > files_and_map_3_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Part of the in-game menu: the OPTIONS page (its drawing and its buttons) and File 1's suspend question; the map's
   room marks (which rooms the player has seen); the subtitles of a message; the item box cells of the item screen; and
   the pool of place records. File 2 draws its OPTIONS page from here too.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "capcom/render_state.h"
#include "map_view.h"
#include "ver.h"
#include "sce.h"
#include "options.h"
#include "ctrl.h"
#include "object.h"
#include "game.h"
#include "gamedecl.h"
#include "collection_f2.h"
#include "game_setup.h"
#include "inventory_screens_f2.h"
#include "engine_sound_decls.h"
#include "engine_starting_up_decls.h"
#include "engine_text_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "shared_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "map_state.h"
#include "prompt_wait_step.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "menus_collection_decls.h"
#include "enums/scenario.h"
#include "files_and_map_3_decls.h"
#include "ctrl_bits.h"

extern MapState gMapScreen;


extern MarkerTable gMapData[];

void mark_room_seen(s32 room);

extern TextWindowState D_007209B0;

char *strchr(const char *s, s32 c);

/* The actor whose extra storage the panel shows. */
typedef struct {
    u8 pad0[3];
    u8 player;          /* 0x03 */
    u8 pad4[VER(0xC7C, 0xC8C) - 4];
    u8 selected;        /* the selected item id */
    u8 padNext[11];
    u8 items[32];       /* the item ids of the thirty-two cells */
} StorageOwner;

typedef struct {
    s32 word0;
    u8 pad4[0xC - 4];
    s8 unk0C;
    u8 pad0D[3];
    s8 unk10;
} ItemInfo;

/* One entry of an inventory list: used flag, content id and a flag word. */
typedef struct {
    u8 used;            /* 0x00 */
    u8 pad1;
    u16 id;             /* 0x02 */
    u8 pad4[0x48 - 4];
    u32 flags;          /* 0x48 */
} InvEntry;

/* A place record of the 64-record pool at gPositionRecords (PosRecord), seen as bytes: its type (bit 7 set while the
   record is in use) and id, then three coordinates. */
typedef struct {
    u8 type;
    u8 id;
    u8 pad[6];
} PosRecordBytes;

extern PosRecord gPositionRecords[];
extern u8 gRoomItems[];

ItemInfo *ItemSlot_GetInfo(u8 id);
void fill_item_cell_text(u8 *a, StorageCell *out);

extern Ctrl gMenuPad;

#ifndef VERSION_F2
void Player_BecomeZombie();
#endif
void draw_ui_sprites(UiSprite *list, s32 count, u32 color);

/* Turns a place in the world (x, z, in game units) into a place on the map screen: it measures from the corner of the
   floor the map shows, divides by 100 (the map's own units) and multiplies by the floor's scale and the zoom. Out: 1,
   or 0 when the map screen is not set up or that floor has no corner or height set (all -1). Runs each frame the map
   draws a mark (Map_DrawScreen).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 project_integer_world_xz(MapView *view, s32 x, s32 z, f32 *out) {
    MapState *screen = &gMapScreen;
    MapFloor *map;
    s16 originX;
    u8 i;

    if (gMapScreen.floors == NULL) {
        return 0;
    }
    i = view->floor;
    map = screen->floors;
    map += i;
    view->zoom = (f32)map->size;
    originX = map->left;
    if (originX == -1 && map->height == -1 && map->top == -1) {
        return 0;
    }
    out[0] = view->floorScale * (view->zoom * (((f32)x - (f32)originX) / 100.0f));
    out[1] = view->floorScale * (view->zoom * (((f32)z - (f32)map->top) / 100.0f));
    return 1;
}
#endif

#ifdef VERSION_F1
/* Writes the drawing commands for one picture of an item message (64 bytes of commands: which picture, then two
   corners, each with the place on the picture sheet it shows) and gives where the commands end. In: uv, when given,
   gets where the sheet places go. Runs when the menu's background picture is drawn (append_background_sprite).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
#if 0
void *append_sprite_geometry(u8 *p, s32 *s, void **uv) {
    ((u64 *)p)[0] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[1] = 0x535310;
    ((u64 *)p)[2] = 0x156;
    ((u64 *)p)[3] = (u32)s[9];
    if (uv != NULL) {
        *uv = p + 0x20;
    }
    ((u64 *)p)[4] = (s64)(s[4] + 8) | ((s64)(s[5] + 8) << 16);
    ((u64 *)p)[5] = ((u64)(u32)s[8] << 32) | (s[0] | ((s64)s[1] << 16));
    ((u64 *)p)[6] = (s64)(s[6] + 8) | ((s64)(s[7] + 8) << 16);
    ((u64 *)p)[7] = ((u64)(u32)s[8] << 32) | (s[2] | ((s64)s[3] << 16));
    return p + 0x40;
}
#endif
#endif

/* Finds the map's index-th group of door marks (the doors the map draws for a room). With countOut: gives the group's
   marks and how many there are. Without:
   marks every mark of the group as seen and gives NULL. NULL also when the map is not loaded or the group is not there.
   Runs when the map draws its doors (Map_DrawDoors) and when a room is marked seen.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void *get_or_mark_marker_group(s32 index, s32 *countOut) {
    s32 count;
    s32 i;
    MarkerTable *tab = gMapData;
    MarkerGroup *g;
    MarkerEntry *e;
    s32 j;

    if (countOut != NULL) {
        *countOut = 0;
    }
    if (tab->loaded == 0) {
        return NULL;
    }
    /* Step over the groups before it (each holds its count of marks). */
    g = tab->groups;
    for (i = 0; i < index; i++) {
        e = g->entries;
        g = (MarkerGroup *)(e + g->count);
    }
    if (g >= tab->end) {
        return NULL;
    }
    count = g->count;
    e = g->entries;
    if (e == NULL) {
        return NULL;
    }
    /* Asked for the marks: give them. */
    if (countOut != NULL) {
        *countOut = count;
        return e;
    }
    /* Else mark them all as seen. */
    for (j = 0; j < count; j++) {
        e->marked = 1;
        e++;
    }
    return NULL;
}
#endif

/* The draft below: the same 89 instructions; 52 words differ only in register choice: the loop counters and
   temporaries sit in other registers (a0/v0 instead of a1/v1) and the zero of the count starts in another slot. */
#ifdef NON_MATCHING

/* Marks a room as seen on the map (reloading the map first when it is loaded) and marks every door mark of the room's
   groups. Out: how many groups the room has. Runs when the player enters a room, once it has loaded
   (Room_FinishLoading); the room then shows on the map.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 mark_room_seen(s32 room) {
    s32 groups[16];
    s32 i;
    s32 used;
    s32 j;
    s32 idx;
    MarkerGroup *g;
    MarkerEntry *e;
    s32 k;
    MarkerTable *tab;

    /* Note the room as seen, then list its groups (up to 16, -1 for none). */
    reload_map_if_loaded();
    tab = gMapData;
    used = 0;
    if (gMapData[0].loaded != 0) {
        tab->admitted[room] = 1;
        for (i = 15; i >= 0; i--) {
            groups[i] = -1;
        }
        list_room_map_parts(room, groups);
        for (i = 0; i < 16; i++) {
            if (groups[i] != -1) {
                used++;
            }
        }
        /* For each group: step to it and mark its marks (a group starting with -1 has none). */
        for (k = 0; k < 16; k++) {
            idx = groups[k];
            if (idx != -1) {
                g = tab->groups;
                for (j = 0; j < idx; j++) {
                    g = (MarkerGroup *)(g->entries + g->count);
                }
                if (g < tab->end) {
                    e = g->entries;
                    if (e != NULL && *(s16 *)e != -1) {
                        for (j = 0; j < g->count; j++) {
                            e->marked = 1;
                            e++;
                        }
                    }
                }
            }
        }
    }
    return used;
}
#endif
#endif

/* Draws the current message as subtitles. When the game runs it: each frame while a message shows. The speaker's text
   goes in one or two centred lines at the bottom (a line break splits it); the second text is drawn upright at the
   right. It fades out over its last 20 frames; when its time runs out or the message is closed, it ends.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void draw_message_subtitle(void) {
    char line[256];
    TextWindowState *w;
    char *eol;
    s32 next;
    s32 width;
    s32 len;

    w = &D_007209B0;
    if (w->active != 0) {
        /* Time up: end the message. */
        if (w->timer == 0) {
            on_text_window_ended();
            gOptions.unk2A = 0;
            gOptions.unk3E = 0;
            return;
        }
        w->timer--;
        /* The message was closed: stop next frame. */
        if (gOptions.unk2A == 0) {
            w->timer = 0;
            return;
        }
        set_active_font_draw_order(-2);
        set_font_square_size(0x18);
        set_active_font_palette_index(0);
        /* Full brightness, then fading over the last 20 frames. */
        if (w->timer >= 0x15) {
            set_active_font_packed_rgba(0x80808080);
        } else {
            set_active_font_packed_rgba(((u8)(w->timer * 6) << 24) | 0x808080);
        }
        set_active_font_cursor_xy(0x40, 0x154);
        strcpy(line, w->speaker);
        /* Two lines: centre each, one under the other. */
        eol = strchr(line, 0xA);
        if (eol != NULL) {
            *eol = 0;
            len = strlen(line);
            width = 0x280 - len * 0xC;
            set_active_font_cursor_xy(width / 2, 0x150);
            next = draw_expanded_glyphs_with_shadow(
                    line, w->speakerGlyphs, 0);
            strcpy(line, strchr(w->speaker, 0xA) + 1);
            len = strlen(line);
            width = 0x280 - len * 0xC;
            set_active_font_cursor_xy(width / 2, 0x168);
            draw_expanded_glyphs_with_shadow(line, next, 0);
        } else {
            /* One line: centre it. */
            len = strlen(w->speaker);
            width = 0x280 - len * 0xC;
            set_active_font_cursor_xy(width / 2, 0x150);
            draw_expanded_glyphs_with_shadow(
                    w->speaker, w->speakerGlyphs, 0);
        }
        /* The second text at the right, top to bottom. */
        set_active_font_cursor_xy(0x228, 0x40);
        draw_expanded_glyphs_with_shadow(w->text, w->textGlyphs, 1);
    }
}
#endif

/* Fills the item box panel's 32 cells from the owner's stored items, for our own player only: each cell gets its item,
   text and details (an empty cell, or an item with no details, has its in-use mark cleared). The owner's chosen item
   becomes the panel's cursor. Runs when the item box opens (Menu_LoadPlayerItems).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void load_storage_cells(StorageOwner *owner) {
    StorageCell *cell;
    s32 i;
    ItemInfo *info;
    s32 mark;

    if (owner->player == gGamePlayerNo[0]) {
        cell = (StorageCell *)D_0023BFBC->storage;
        for (i = 0; i < 32; i++, cell++) {
            /* A cell is used when it holds an item. */
            cell->flags = owner->items[i] != 0;
            if (cell->flags != 0) {
                cell->itemId = owner->items[i];
                fill_item_cell_text(gRoomItems + cell->itemId * 0x3C, cell);
                info = ItemSlot_GetInfo(cell->itemId);
                /* No details: unused; else copy them, and mark (bit 7) an item whose mark says so. */
                if (info == NULL) {
                    cell->flags = 0;
                } else {
                    cell->info = info->word0;
                    cell->unk4F = info->unk0C;
                    cell->unk4E = info->unk10;
                    if (cell->mark != NULL) {
                        mark = cell->mark[2];
                    } else {
                        mark = 0;
                    }
                    cell->flags |= (u8)(((u8)mark & 1) << 7);
                    if (cell->itemId == owner->selected) {
                        D_0023BFBC->storageCursor[owner->player] = owner->selected;
                    }
                }
            }
        }
    }
}
#endif



/* Says whether two item cells hold the same item in a way that lets them go together: two items marked stackable (the
   cell's mark 2) with the same id, or the same item twice among recovery medicine, hemostat, antidote, large recovery
   medicine, antivirus and large antivirus (0x136, 0x137, 0x13A to 0x13D), the coloured bottles (0x9C to 0x9F; File 2
   also the empty bottle, 0x9B) and the firebomb (0x72). Out: 1 yes, 0 no (also when b is empty). The item screen's
   code asks when the player puts one item on another (func_006B4C70, not named yet).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
s32 test_same_content_inventory_pair(InvEntry *a, InvEntry *b) {
    s32 id;

    if (b->used == 0) {
        return 0;
    }
    if ((a->flags & 2) && b->used != 0 && (b->flags & 2) && a->id == b->id) {
        return 1;
    }
    id = a->id;
    if (id == 0x136 || id == 0x137 || (id >= 0x13A && id < 0x13E)) {
        if (id == b->id) {
            return 1;
        }
    }
    if (id >= VER(0x9C, 0x9B) && id < 0xA0) {
        if (id == b->id) {
            return 1;
        }
    }
    if (id == 0x72) {
        if (id == b->id) {
            return 1;
        }
    }
    return 0;
}
#endif

/* Counts the pictures in a list (it ends with a negative id). The menu pages count their frame pieces with it each
   frame they draw. match: kept private to this file and written before its callers, as in the original; the
   callers then build the original's code.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 count_sprites(UiSprite *s);

#ifdef VERSION_F2
/* Draws File 2's OPTIONS page. When the game runs it: each frame while the page is open. It draws the frame, the seven
   row names (the one under the cursor lit green) and each setting: button layout (A to F) with its three buttons,
   vibration, music and effect volume, brightness and the screen's place. While the quit question is up (or the page is
   closing) it draws the question's lines instead.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void draw_options_screen(void) {
    char text[136];
    char letter[8]; /* match: this text holder's size sets where it sits in the function's memory, as the original.
                       */
    u8 *buttons;
    s32 line;
    s32 label;
    s32 x;
    s32 y;
    s32 lit;
    s16 *labelPos;
    s16 *layoutPos;
    s16 *valuePos;
    s32 row;
    UiSprite *frame;
    s32 value;

    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    /* The quit question: the frame (online and offline frames differ) and its lines. */
    if ((D_00720BE0.row == 9 && D_00720BE0.phase != 0) || D_00720BE0.row == 0xB) {
        if (get_session_mode_byte() == 1) {
            frame = D_00740160;
        } else {
            frame = D_00740000;
        }
        draw_ui_sprites(frame, count_sprites(frame) - 3, -1);
        draw_menu_border();
        set_active_font_packed_rgba(0x80808080);
        y = 0xB4;
        /* match: the loop counter is set before the loop, not in its head, as the original. */
        line = 0;
        for (; line < 5; line++) {
            /* Line 0 offline only, line 1 online only; in the training ground only lines 0 to 2. */
            if (line == 0 && get_session_mode_byte() == 1) {
                continue;
            }
            if (line == 1 && get_session_mode_byte() == 0) {
                continue;
            }
            if (line >= 3 && gOptions.scenario == SCENARIO_TRAINING_GROUND) {
                y += 0x14;
                continue;
            }
            /* Line 2: "yes / no", the choice in red. */
            if (line == 2) {
                set_active_font_cursor_xy(0x136, y);
                if (D_00720BE0.choice != 0) {
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(0));
                    draw_text_at_cursor(D_0070DDB0);
                    set_active_font_packed_rgba(0x80000080);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(1));
                } else {
                    /* Choice 0: the first answer in red. */
                    set_active_font_packed_rgba(0x80000080);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(0));
                    set_active_font_packed_rgba(0x80808080);
                    draw_text_at_cursor(D_0070DDB0);
                    draw_text_at_cursor(get_plain_yes_no_label_unchecked(1));
                }
            } else {
                /* The other lines; 3 and up in blue. */
                if (line >= 3) {
                    set_active_font_packed_rgba(0x80008080);
                }
                set_active_font_cursor_xy(0x96, y);
                draw_text_at_cursor(QuitConfirm_GetText()[line]);
                set_active_font_packed_rgba(0x80808080);
            }
            y += 0x14;
        }
        return;
    }
    if (get_session_mode_byte() == 1) {
        frame = D_00740160;
    } else {
        frame = D_00740000;
    }
    /* The page: frame and border. */
    draw_ui_sprites(frame, count_sprites(frame), -1);
    draw_menu_border();
    labelPos = D_007402C0[0];
    /* match: the row counter is set before the label number, outside the loop head, and the place goes through x
       and y, as the original. */
    row = 0;
    label = 0;
    /* The seven row names; a name is lit while the cursor is on one of its rows. */
    for (; row < 7; row++) {
        x = labelPos[0];
        y = labelPos[1];
        labelPos += 2;
        set_active_font_cursor_xy(x, y);
        lit = 0;
        switch (row) {
        case 0:
            if (D_00720BE0.row < 2) {
                lit = 1;
            }
            break;
        case 1:
            if (D_00720BE0.row >= 2 && D_00720BE0.row < 5) {
                lit = 1;
            }
            break;
        case 2:
            if (D_00720BE0.row == 5) {
                lit = 1;
            }
            break;
        case 3:
            if (D_00720BE0.row >= 6 && D_00720BE0.row < 8) {
                lit = 1;
            }
            break;
        case 4:
            if (D_00720BE0.row == 8) {
                lit = 1;
            }
            break;
        case 5:
            if (D_00720BE0.row == 9) {
                lit = 1;
            }
            if (get_session_mode_byte() == 1) {
                label++;
            }
            break;
        case 6:
            label = 7;
            if (D_00720BE0.row == 0xA) {
                lit = 1;
            }
            break;
        }
        if (lit == 1) {
            set_active_font_packed_rgba(0x80008000);
        } else {
            set_active_font_packed_rgba(0x80404040);
        }
        draw_text_at_cursor(get_in_game_options_text()[label]);
        label++;
    }
    /* Button layout: its letter and the three buttons it uses. */
    layoutPos = D_007402E0;
    set_active_font_cursor_xy(D_007402E0[0], D_007402E2[0]);
    if (D_00720BE0.row == 0) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    strcpy(text, get_in_game_options_text()[8]);
    letter[0] = ' ';
    letter[2] = 0;
    letter[1] = (s8)gOptions.buttonType + 'A';
    draw_text_at_cursor(text);
    draw_text_at_cursor(letter);
    buttons = D_00740320[gOptions.buttonType];
    set_active_font_cursor_xy(layoutPos[2], layoutPos[3]);
    draw_text_at_cursor(get_button_hint_text()[buttons[0]]);
    set_active_font_cursor_xy(layoutPos[4], layoutPos[5]);
    draw_text_at_cursor(get_button_hint_text()[buttons[1]]);
    set_active_font_cursor_xy(layoutPos[6], layoutPos[7]);
    draw_text_at_cursor(get_button_hint_text()[buttons[2]]);
    set_active_font_cursor_xy(layoutPos[8], layoutPos[9]);
    if (D_00720BE0.row == 1) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    /* Vibration on or off. */
    draw_text_at_cursor(get_in_game_options_text()[15]);
    set_active_font_cursor_xy(layoutPos[10], layoutPos[11]);
    if (gOptions.vibration != 0) {
        draw_text_at_cursor(get_in_game_options_text()[9]);
    } else {
        draw_text_at_cursor(get_in_game_options_text()[10]);
    }
    /* Music volume, then effect volume. */
    valuePos = D_00740300;
    set_active_font_cursor_xy(D_00740300[0], D_00740302[0]);
    if (D_00720BE0.row == 3) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(get_in_game_options_text()[13]);
    set_active_font_cursor_xy(valuePos[2], valuePos[3]);
    sprintf(text, D_00755260, gOptions.bgmVol);
    draw_text_at_cursor(text);
    set_active_font_cursor_xy(valuePos[4], valuePos[5]);
    if (D_00720BE0.row == 4) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(get_in_game_options_text()[14]);
    set_active_font_cursor_xy(valuePos[6], valuePos[7]);
    sprintf(text, D_00755260, gOptions.seVol);
    draw_text_at_cursor(text);
    if (D_00720BE0.row == 5) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[8], valuePos[9]);
    /* Brightness, shown as a difference from the default (0x80). */
    value = gOptions.brightness - 0x80;
    if (value == 0) {
        sprintf(text, D_00755268, value);
    } else if (value > 0) {
        sprintf(text, D_00755270, value);
    } else {
        sprintf(text, D_00755260, value / 2);
    }
    draw_text_at_cursor(text);
    if (D_00720BE0.row == 6) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[10], valuePos[11]);
    /* The screen's place: left-right, then up-down (in steps of 2). */
    if (gOptions.adjustX == 0) {
        sprintf(text, D_00755278, gOptions.adjustX);
    } else if (gOptions.adjustX > 0) {
        sprintf(text, D_00755280, gOptions.adjustX);
    } else {
        sprintf(text, D_00755288, gOptions.adjustX);
    }
    draw_text_at_cursor(text);
    if (D_00720BE0.row == 7) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[12], valuePos[13]);
    value = gOptions.adjustY / 2;
    if (value == 0) {
        sprintf(text, D_00755290, value);
    } else if (value > 0) {
        sprintf(text, D_00755298, value);
    } else {
        sprintf(text, D_007552A0, value);
    }
    draw_text_at_cursor(text);
    flSetRenderState(RS_ZWRITE, 1);
    set_blend_mode(4, 5);
}
#endif
#else
/* Draws File 1's OPTIONS page. When the game runs it: each frame while the page is open. It draws the frame, the seven
   row names (the one under the cursor lit green) and each setting: button layout (A to F) with its three buttons,
   vibration, stereo or mono, music and effect volume, brightness and the screen's place. While the quit question is up
   (or the page is closing) it draws the question's lines instead.
   Name: worked out from what it does.

   How the games differ: File 1 has the stereo or mono row (row 2); File 2 skips it.

   Games: File 1 only.
   Versions: Japanese. */
#if 0
void draw_options_screen(void) {
    /* match: the locals are declared in this order, as the original's code needs. */
    char text[128];
    u8 *buttons;
    s32 line;
    s32 label;
    s32 x;
    s32 y;
    char *split5;
    char *split4;
    s32 lit;
    s16 *labelPos;
    s16 *layoutPos;
    s16 *valuePos;
    s32 row;
    UiSprite *frame;
    s32 value;

    set_active_font_draw_order(-2);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    /* The quit question: the frame (online and offline frames differ) and its lines. */
    if ((D_00720BE0.row == 9 && D_00720BE0.phase != 0) || D_00720BE0.row == 0xB) {
        if (get_session_mode_byte() == 1) {
            frame = D_006FF350;
        } else {
            frame = D_006FF1F0;
        }
        draw_ui_sprites(frame, count_sprites(frame) - 3, -1);
        draw_menu_border();
        set_active_font_packed_rgba(0x80808080);
        x = 0x96;
        y = 0xB4;
        /* match: the two cut points are set up after the loop counter and kept across the loop, as the original. */
        line = 0;
        split5 = &text[5];
        split4 = &text[4];
        for (; line < 5; line++) {
            /* Line 1 offline only, line 2 online only. */
            if (line == 1 && get_session_mode_byte() == 1) {
                continue;
            }
            if (line == 2 && get_session_mode_byte() == 0) {
                continue;
            }
            /* Line 4: "yes / no", the choice in red (the text is cut after the first word). */
            if (line == 4) {
                x += 0xA0;
                set_active_font_cursor_xy(x, y);
                if (D_00720BE0.choice != 0) {
                    set_active_font_packed_rgba(0x80808080);
                    strcpy(text, D_006FFE90[line]);
                    *split5 = 0;
                    draw_text_at_cursor(text);
                    set_active_font_packed_rgba(0x80000080);
                    strcpy(text, D_006FFE90[line] + 5);
                    draw_text_at_cursor(text);
                } else {
                    set_active_font_packed_rgba(0x80000080);
                    strcpy(text, D_006FFE90[line]);
                    *split4 = 0;
                    draw_text_at_cursor(text);
                    set_active_font_packed_rgba(0x80808080);
                    strcpy(text, D_006FFE90[line] + 4);
                    draw_text_at_cursor(text);
                }
            } else {
                set_active_font_cursor_xy(x, y);
                draw_text_at_cursor(D_006FFE90[line]);
            }
            y += 0x14;
        }
        return;
    }
    if (get_session_mode_byte() == 1) {
        frame = D_006FF350;
    } else {
        frame = D_006FF1F0;
    }
    /* The page: frame and border. */
    draw_ui_sprites(frame, count_sprites(frame), -1);
    draw_menu_border();
    labelPos = D_006FF4B0[0];
    /* match: the row counter is set before the label number, outside the loop head, and the place goes through x
       and y, as the original. */
    row = 0;
    label = 0;
    /* The seven row names; a name is lit while the cursor is on one of its rows. */
    for (; row < 7; row++) {
        x = labelPos[0];
        y = labelPos[1];
        labelPos += 2;
        set_active_font_cursor_xy(x, y);
        lit = 0;
        switch (row) {
        case 0:
            if (D_00720BE0.row < 2) {
                lit = 1;
            }
            break;
        case 1:
            if (D_00720BE0.row >= 2 && D_00720BE0.row < 5) {
                lit = 1;
            }
            break;
        case 2:
            if (D_00720BE0.row == 5) {
                lit = 1;
            }
            break;
        case 3:
            if (D_00720BE0.row >= 6 && D_00720BE0.row < 8) {
                lit = 1;
            }
            break;
        case 4:
            if (D_00720BE0.row == 8) {
                lit = 1;
            }
            break;
        case 5:
            if (D_00720BE0.row == 9) {
                lit = 1;
            }
            if (get_session_mode_byte() == 1) {
                label++;
            }
            break;
        case 6:
            label = 7;
            if (D_00720BE0.row == 0xA) {
                lit = 1;
            }
            break;
        }
        if (lit == 1) {
            set_active_font_packed_rgba(0x80008000);
        } else {
            set_active_font_packed_rgba(0x80404040);
        }
        draw_text_at_cursor(D_006FF4D0[label]);
        label++;
    }
    /* Button layout: its letter and the three buttons it uses. */
    layoutPos = D_006FF4F0;
    set_active_font_cursor_xy(D_006FF4F0[0], D_006FF4F2[0]);
    if (D_00720BE0.row == 0) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    strcpy(text, D_0070DEA0);
    text[6] = 0;
    text[5] = (s8)gOptions.buttonType + 'A';
    draw_text_at_cursor(text);
    buttons = D_006FF540[gOptions.buttonType];
    set_active_font_cursor_xy(layoutPos[2], layoutPos[3]);
    draw_text_at_cursor(D_006FF530[buttons[0]]);
    set_active_font_cursor_xy(layoutPos[4], layoutPos[5]);
    draw_text_at_cursor(D_006FF530[buttons[1]]);
    set_active_font_cursor_xy(layoutPos[6], layoutPos[7]);
    draw_text_at_cursor(D_006FF530[buttons[2]]);
    set_active_font_cursor_xy(layoutPos[8], layoutPos[9]);
    if (D_00720BE0.row == 1) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    /* Vibration on or off. */
    draw_text_at_cursor(D_0070DEA8);
    set_active_font_cursor_xy(layoutPos[10], layoutPos[11]);
    if (gOptions.vibration != 0) {
        draw_text_at_cursor(D_0070DEB8);
    } else {
        draw_text_at_cursor(D_0070DEC0);
    }
    /* Stereo or mono, then music volume and effect volume. */
    valuePos = D_006FF510;
    set_active_font_cursor_xy(D_006FF510[0], D_006FF512[0]);
    if (D_00720BE0.row == 2) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    if (gOptions.sound == 0) {
        draw_text_at_cursor(D_0070DEC8);
    } else {
        draw_text_at_cursor(D_0070DED0);
    }
    set_active_font_cursor_xy(valuePos[2], valuePos[3]);
    if (D_00720BE0.row == 3) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(D_0070DEE0);
    set_active_font_cursor_xy(valuePos[4], valuePos[5]);
    sprintf(text, D_0070DEF0, gOptions.bgmVol);
    draw_text_at_cursor(text);
    set_active_font_cursor_xy(valuePos[6], valuePos[7]);
    if (D_00720BE0.row == 4) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    draw_text_at_cursor(D_0070DEF8);
    set_active_font_cursor_xy(valuePos[8], valuePos[9]);
    sprintf(text, D_0070DEF0, gOptions.seVol);
    draw_text_at_cursor(text);
    if (D_00720BE0.row == 5) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[10], valuePos[11]);
    /* Brightness, shown as a difference from the default (0x80). */
    value = gOptions.brightness - 0x80;
    if (value == 0) {
        sprintf(text, D_0070DF08, value);
    } else if (value > 0) {
        sprintf(text, D_0070DF10, value);
    } else {
        sprintf(text, D_0070DEF0, value / 2);
    }
    draw_text_at_cursor(text);
    if (D_00720BE0.row == 6) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[12], valuePos[13]);
    /* The screen's place: left-right, then up-down (in steps of 2). */
    if (gOptions.adjustX == 0) {
        sprintf(text, D_0070DF18, gOptions.adjustX);
    } else if (gOptions.adjustX > 0) {
        sprintf(text, D_0070DF20, gOptions.adjustX);
    } else {
        sprintf(text, D_0070DF28, gOptions.adjustX);
    }
    draw_text_at_cursor(text);
    if (D_00720BE0.row == 7) {
        set_active_font_packed_rgba(0x80808080);
    } else {
        set_active_font_packed_rgba(0x80404040);
    }
    set_active_font_cursor_xy(valuePos[14], valuePos[15]);
    value = gOptions.adjustY / 2;
    if (value == 0) {
        sprintf(text, D_0070DF30, value);
    } else if (value > 0) {
        sprintf(text, D_0070DF38, value);
    } else {
        sprintf(text, D_0070DF40, value);
    }
    draw_text_at_cursor(text);
    flSetRenderState(RS_ZWRITE, 1);
    set_blend_mode(4, 5);
}
#endif
#endif

/* Frees every map place record of type 4 (one kind of map mark; which is not known yet), then closes the gaps in the
   pool of 64 records: for each free record it moves the later records up one place. Two free records side by side
   are closed up only by one place, because the loop moves on after the shift. Runs when the player's own character
   starts in a room (Player_RoomStartOwn).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
#if 0
void deactivate_type_four_position_records(void) {
    PosRecord *src;
    PosRecord *dst;
    PosRecordBytes *entry;
    s32 j;
    s32 i;
    PosRecord *slot;

    entry = (PosRecordBytes *)gPositionRecords;
    /* Free each record in use (its top mark, 0x80) of type 4. */
    for (i = 0; i < 64; i++, entry++) {
        if ((entry->type & 0x80) && (entry->type & 0x7F) == 4) {
            deactivate_first_position_record(entry->id);
        }
    }
    /* Close each gap: move the later records up one and clear the last. */
    slot = gPositionRecords;
    for (i = 0; i < 64; i++, slot++) {
        dst = slot;
        if (!(((PosRecordBytes *)slot)->type & 0x80)) {
            src = slot + 1;
            for (j = i; j < 63; j++) {
                *dst++ = *src++;
            }
            ((PosRecordBytes *)dst)->type = 0;
        }
    }
}
#endif

/* Runs one frame of the in-game OPTIONS page. When the game runs it: each frame while the page is open. Up and down
   move between the rows; left and right change the row's setting at once (with a click sound). Rows: 0 button layout (A
   to F), 1 vibration (turning it on gives a short buzz), 2 stereo or mono (File 1 only), 3 music volume (0 to 7), 4
   effect volume (0 to 7), 5 brightness, 6 the screen's place left-right, 7 up-down, 8 back to the defaults, 9 quit the
   game (a yes/no question), 10 close the page, 11 the quit's countdown.
   Name: worked out from what it does.

   How the games differ: File 2 skips row 2 and has a row 12 (it runs func_1B3820, not named yet); on quitting it calls
   Player_BecomeZombie where File 1 turns the player into a zombie, and also sets a game mark (gGame.unk2A,
   not named yet). Runs every frame while the page is open (gameplay_ui_update_dispatch).

   Games: Both games.
   Versions: Japanese. */
#if 0
void update_options_screen(void) {
    Menu *menu;
    u16 pressed;
    u16 buttons;
    u16 action;
    s32 fromDefault;
    s32 value;
    s32 phase;
    s32 before;

    menu = &D_00720BE0;
    /* match: buttons is worked out before pressed is read into its own variable, as the original. */
    buttons = (u16)gMenuPad.repeat | (u16)gMenuPad.pressed;
    pressed = gMenuPad.pressed;
    action = D_0048C020[0];
    switch (D_00720BE0.step) {
    case 0:
        /* Step 0: open the page with the cursor on row 10. */
        hide_virus_meter();
        menu->step++;
        menu->row = 10;
        menu->phase = 0;
        register_menu_draw();
        break;
    case 1:
        /* Step 1: the page. */
        /* Online, button 0x4000 closes the menu at once. */
        if (get_session_mode_byte() == 1 && (pressed & 0x4000)) {
            close_status_menu();
            gGame.mapOpen = 0;
            load_item_message_files(0);
            return;
        }
        phase = menu->phase;
        /* No question up: up and down move the cursor, round from the top to the bottom. */
        if (phase == 0) {
            if (buttons & CTRL_MENU_UP) {
                if (menu->row == 0) {
                    menu->row = 10;
                } else {
                    menu->row--;
                }
#ifdef VERSION_F2
                if (menu->row == 2) {
                    menu->row = 1;
                }
#endif
                request_bank_zero_sound_event_two();
                return;
            }
            if (buttons & CTRL_MENU_DOWN) {
                if (menu->row == 10) {
                    menu->row = 0;
                } else {
                    menu->row++;
                }
#ifdef VERSION_F2
                if (menu->row == 2) {
                    menu->row = 3;
                }
#endif
                request_bank_zero_sound_event_two();
                return;
            }
        }
        switch (menu->row) {
        case 0:
            /* Button layout, A to F, round. */
            if (buttons & CTRL_MENU_RIGHT) {
                if (gOptions.buttonType == 5) {
                    gOptions.buttonType = 0;
                } else {
                    gOptions.buttonType++;
                }
                request_bank_zero_sound_event_two();
            } else if (buttons & CTRL_MENU_LEFT) {
                if (gOptions.buttonType == 0) {
                    gOptions.buttonType = 5;
                } else {
                    gOptions.buttonType--;
                }
                request_bank_zero_sound_event_two();
            }
            break;
        case 1:
            /* Vibration on or off. */
            before = gOptions.vibration;
            if (buttons & CTRL_MENU_RIGHT) {
                gOptions.vibration = (before + 1) & 1;
                request_bank_zero_sound_event_two();
            } else if (buttons & CTRL_MENU_LEFT) {
                gOptions.vibration = (before - 1) & 1;
                request_bank_zero_sound_event_two();
            }
            if (before != gOptions.vibration && gOptions.vibration == 1) {
                start_pad0_vibration(2);
            }
            break;
        case 2:
            /* Stereo or mono. */
            if (buttons & CTRL_MENU_RIGHT) {
                gOptions.sound = (gOptions.sound + 1) & 1;
                apply_stereo_mono_option(gOptions.sound);
                request_bank_zero_sound_event_two();
            } else if (buttons & CTRL_MENU_LEFT) {
                gOptions.sound = (gOptions.sound - 1) & 1;
                apply_stereo_mono_option(gOptions.sound);
                request_bank_zero_sound_event_two();
            }
            break;
        case 3:
            /* Music volume. */
            if ((buttons & CTRL_MENU_RIGHT) && gOptions.bgmVol != 7) {
                gOptions.bgmVol++;
                apply_bgm_volume(gOptions.bgmVol);
                request_bank_zero_sound_event_two();
            } else if ((buttons & CTRL_MENU_LEFT) && gOptions.bgmVol != 0) {
                gOptions.bgmVol--;
                apply_bgm_volume(gOptions.bgmVol);
                request_bank_zero_sound_event_two();
            }
            break;
        case 4:
            /* Effect volume. */
            if ((buttons & CTRL_MENU_RIGHT) && gOptions.seVol != 7) {
                gOptions.seVol++;
                apply_se_volume(gOptions.seVol);
                request_bank_zero_sound_event_two();
            } else if ((buttons & CTRL_MENU_LEFT) && gOptions.seVol != 0) {
                gOptions.seVol--;
                apply_se_volume(gOptions.seVol);
                request_bank_zero_sound_event_two();
            }
            break;
        case 5:
            /* Brightness: from the default it moves in steps of 1 above and 2 below, within 0x38 to 0xA4. */
            if (buttons & CTRL_MENU_RIGHT) {
                value = gOptions.brightness;
                fromDefault = value - 0x80;
                if (fromDefault == 0) {
                    value++;
                    gOptions.brightness = value;
                } else if (fromDefault > 0) {
                    value++;
                    if (value < 0xA4) {
                        gOptions.brightness = value;
                    }
                } else {
                    value += 2;
                    if (value < 0xA4) {
                        gOptions.brightness = value;
                    }
                }
                if (fromDefault != gOptions.brightness - 0x80) {
                    request_bank_zero_sound_event_two();
                }
            } else if (buttons & CTRL_MENU_LEFT) {
                value = gOptions.brightness;
                fromDefault = value - 0x80;
                if (fromDefault == 0) {
                    value -= 2;
                    gOptions.brightness = value;
                } else if (fromDefault > 0) {
                    value--;
                    if (value > 0x38) {
                        gOptions.brightness = value;
                    }
                } else {
                    value -= 2;
                    if (value > 0x38) {
                        gOptions.brightness = value;
                    }
                }
                if (fromDefault != gOptions.brightness - 0x80) {
                    request_bank_zero_sound_event_two();
                }
            }
            break;
        case 6:
            /* The screen's place left-right (-10 to 10). */
            if ((buttons & CTRL_MENU_RIGHT) && gOptions.adjustX < 10) {
                gOptions.adjustX++;
                set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
                request_bank_zero_sound_event_two();
            } else if ((buttons & CTRL_MENU_LEFT) && gOptions.adjustX > -10) {
                gOptions.adjustX--;
                set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
                request_bank_zero_sound_event_two();
            }
            break;
        case 7:
            /* Up-down (-10 to 10, in steps of 2). */
            if ((buttons & CTRL_MENU_RIGHT) && gOptions.adjustY < 10) {
                gOptions.adjustY += 2;
                set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
                request_bank_zero_sound_event_two();
            } else if ((buttons & CTRL_MENU_LEFT) && gOptions.adjustY > -10) {
                gOptions.adjustY -= 2;
                set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
                request_bank_zero_sound_event_two();
            }
            break;
        case 8:
            /* Confirm: every setting back to its default. */
            if (action & CTRL_CONFIRM) {
                gOptions.buttonType = 0;
                gOptions.vibration = 1;
                gOptions.sound = 0;
                gOptions.bgmVol = 7;
                gOptions.brightness = 0x80;
                gOptions.seVol = 7;
                gOptions.adjustX = 0;
                gOptions.adjustY = 0;
                apply_stereo_mono_option(gOptions.sound);
                apply_bgm_volume(gOptions.bgmVol);
                apply_se_volume(gOptions.seVol);
                set_screen_adjust(gOptions.adjustX, gOptions.adjustY);
                request_bank_zero_sound_event_zero();
            }
            break;
        case 9:
            /* Quit: confirm opens the question (cursor on no). */
            switch ((u8)phase) {
            case 0:
                if (action & CTRL_CONFIRM) {
                    D_0048C020[0] &= ~CTRL_CONFIRM;
                    request_bank_zero_sound_event_zero();
                    menu->phase++;
                    menu->choice = 1;
                }
                break;
            case 1:
                /* The question: left and right pick, confirm on yes starts the countdown (row 11), cancel closes it. */
                if (buttons & CTRL_MENU_RIGHT) {
                    if (menu->choice == 0) {
                        menu->choice = 1;
                        request_bank_zero_sound_event_two();
                    }
                } else if (buttons & CTRL_MENU_LEFT) {
                    if (menu->choice == 1) {
                        menu->choice = 0;
                        request_bank_zero_sound_event_two();
                    }
                } else if (action & CTRL_CONFIRM) {
                    D_0048C020[0] &= ~CTRL_CONFIRM;
                    request_bank_zero_sound_event_zero();
                    if (menu->choice == 0) {
                        menu->phase = 10;
                        menu->row = 11;
                    } else {
                        menu->phase = 0;
                    }
                } else if (buttons & CTRL_MENU_CANCEL) {
                    request_bank_zero_sound_event_one();
                    menu->phase = 0;
                }
                break;
            }
            break;
        case 10:
            /* Close the page. */
            if (action & CTRL_CONFIRM) {
                D_0048C020[0] &= ~CTRL_CONFIRM;
                request_bank_zero_sound_event_zero();
                close_status_menu();
                gGame.mapOpen = 0;
                load_item_message_files(0);
            }
            break;
        case 11:
            /* The countdown: when it ends our character is out of the game. */
            if (--menu->phase == 0) {
#ifdef VERSION_F2
                Player_BecomeZombie(&gPlayers[gGame.playerNo]);
#else
                Player_BecomeZombie(&gPlayers[gGame.playerNo]);
#endif
                gGame.ownCharOut = 1;
                gGame.unkA6 = 1;
#ifdef VERSION_F2
                gGame.unk2A = 1;
#endif
                close_status_menu();
                if (get_session_mode_byte() == 0) {
                    D_00306659[0] = 1;
                }
            }
            break;
#ifdef VERSION_F2
        case 12:
            if ((u8)phase == 0) {
                if (action & CTRL_CONFIRM) {
                    menu->phase = 1;
                }
            } else if (func_1B3820(menu->phase) != 0) {
                menu->phase = 0;
            }
            break;
#endif
        }
        /* Keep the settings for the save. */
        copy_saved_settings();
        break;
    }
}
#endif

/* Runs one frame of the suspend question (menu screen 5): asks whether to suspend the game; on yes, saves it to the
   memory card, clears it and closes the menu, on no, only closes the menu.
   File 2 only. */
void SuspendScreen_Run(void) {
    Menu *menu;
    Ctrl *pad;
    u16 action;
    u32 buttons;

    pad = &gMenuPad;
    menu = &gMenu;
    action = gGame.unk_C0;
    switch (gMenu.step) {
    case 0:
        pause_ADXT_channel(0);
        pause_ADXT_channel(0);
        hide_virus_meter();
        register_menu_draw();
        capture_game_state();
        build_save_summary_text();
        menu->suspendChoice = 1;
        menu->step++;
        register_unique_render_callback_up(draw_yes_no_question);
    case 1:
        buttons = pad->pressed | pad->repeat;
        if ((buttons & 8) && menu->suspendChoice == 0) {
            request_bank_zero_sound_event_two();
            menu->suspendChoice = 1;
        } else if ((buttons & 4) && menu->suspendChoice == 1) {
            request_bank_zero_sound_event_two();
            menu->suspendChoice = 0;
        } else if (action & 0x20) {
            if (menu->suspendChoice == 1) {
                SuspendedGame_Clear();
                clear_extra_save_block();
                EnemySet_StepCounter(1);
                restore_channel_level_and_unpause(0);
                restore_channel_level_and_unpause(0);
                request_bank_zero_sound_event_one();
                unregister_render_callback(draw_yes_no_question);
                gGame.unk_C7 = 0;
                gGame.mapOpen = 0;
                close_status_menu();
                load_item_message_files(0);
            } else {
                request_bank_zero_sound_event_zero();
                menu->autosave = gAutosaveOn[0];
                Card_SetUpScreenF2(3, 1);
                unregister_render_callback(draw_yes_no_question);
                menu->step++;
            }
        }
        break;
    case 2:
        if (SaveScreen_RunF2() != 0) {
            break;
        }
        if (McActResult() >= 0) {
            SuspendedGame_Clear();
            clear_extra_save_block();
            restore_channel_level_and_unpause(0);
            restore_channel_level_and_unpause(0);
            gGame.unk_C7 = 0;
            gGame.mapOpen = 0;
            close_status_menu();
            load_item_message_files(0);
            break;
        }
        menu->step = 0;
        break;
    case 3:
        break;
    }
}
