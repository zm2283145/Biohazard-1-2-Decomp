/* FILE 2 ONLY | menus > inventory map and files > map_screen_loading_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2's in-game menu gets its data for the map and file pages. load_screen_data_packs reads the packs
   pit_comn.dat and the scenario's pit_s*.dat (a pack is several pieces of data in one file); start_screen_data_load and
   reload_map_if_loaded load the item messages or the map; select_loading_message_pack picks what the loading message
   shows; load_door_records_f2 lists the doors; and the two setup functions lay out the drawing packets (lists of
   commands for the graphics chip) that send the map's and the files page's pictures. It also still holds two small item
   page helpers that have not been moved: cycle_ui_subpage and draw_item_icon_entry.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "inventory_screens_f2.h"
#include "options.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "game.h"
#include "ver.h"
#include "collection_f2.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_sound_decls.h"
#include "menus_decls.h"
#include "menus_inventory_map_and_files_types.h"
#include "map_state.h"
#include "src/engine/memory_cards/save_work.h"
#include "inventory_map_and_files_f2_decls.h"

/* The room's doors (the pack's door entry). */

extern DoorData gMapData;
extern u8 D_007209B0[0xE8];
extern s32 gMapFile[];

extern u8 *D_0023BFB4;
extern u8 *gMapDefinition;
extern u8 *D_0023BFC0;
s32 start_files_background(void);

extern u8 D_00723FA0[];    /* the page-turn request: 1 on, 2 back (cycle_ui_subpage) */
void append_consecutive_item_icon_uploads(s32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void reset_ui_state_for_previous_subpage(void);

/* load_screen_data_packs: loads what the in-game menu needs to show items, files and the map.

   What the player sees: nothing but a slightly longer wait when a scenario (a level) starts. Afterwards the menu
   can show each item's description, the documents found, the doors and the map.
   When the game runs it: once, as a scenario is loaded.
   How it works: the data is in two files on the disc. Each is a "pack": several pieces of data in one file, with
   a list at the front saying where each piece starts and how long it is. pit_comn.dat has the pieces every
   scenario shares; pit_s###.dat (### is the scenario's number) has this scenario's own. Both are read into one
   block of memory, one after the other. The places and lengths of all the pieces (15 at most) are listed in two
   tables: D_0076A6E0 (places) and D_0076A6A0 (lengths), the shared pieces first.
   In: nothing. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
void load_screen_data_packs(void) {
    char name[256];     /* the scenario file's name */
    u8 **ptr;           /* the next free row of the table of places */
    s32 *e;             /* walks a pack's list: place, length, place, length... */
    s32 *size;          /* the next free row of the table of lengths */
    u8 *buf;            /* where the shared pack is loaded */
    s32 count;          /* how many pieces a pack has */
    s32 n;              /* how many bytes were loaded; 0 if the file could not be read */
    u8 *scene;          /* where the scenario's pack is loaded */
    s32 i;

    /* Three one-byte notes are set while loading (2, 1, 1); the first two go back to 0 at the end. What reads them
       is not known yet, so they keep their address names. */
    D_0049134C[0] = 2;
    D_0049134D[0] = 1;
    D_0049134E[0] = 1;
    /* Empty the table of places (15 rows of 4 bytes). */
    memset(D_0076A6E0, 0, 0x3C);
    /* Load the shared pack (the name D_00755000) 0xA0000 bytes into the memory the options menu lends us. The loader
       is called "image" but loads any file. Then list its pieces: the count is the pack's second number, and the
       list starts 8 bytes in. */
    buf = (u8 *)(gOptionsWorkMemory[0] + 0xA0000);
    n = gfx_decode_image_dispatch(D_00755000, buf, 1, 0);
    if (n != 0) {
        ptr = D_0076A6E0;
        size = D_0076A6A0;
        e = (s32 *)(buf + 8);
        count = ((s32 *)buf)[1];
        for (i = 0; i < count; i++) {
            *ptr++ = buf + e[0];
            *size++ = e[1];
            e += 2;
        }
    }
    /* The scenario's pack goes right after it, at the next address that divides by 64 (adding 0x3F and clearing
       the low six bits rounds up to one). Its pieces are listed after the shared ones. */
    scene = (u8 *)(((s32)buf + n + 0x3F) & ~0x3F);
    sprintf(name, D_00755030, gOptionsScenario[0]);
    n = gfx_decode_image_dispatch(name, scene, 0x10001, 0);
    if (n != 0) {
        e = (s32 *)(scene + 8);
        count = ((s32 *)scene)[1];
        for (i = 0; i < count; i++) {
            *ptr++ = scene + e[0];
            *size++ = e[1];
            e += 2;
        }
    }
    /* The memory after both packs is shared out to three more loaders, one after the other: the files page's
       background, the item messages and the map. Each answers where its data ended, and that is where the next one
       starts; D_0076A718 carries that address along and D_0076A708 to D_0076A714 remember each start. */
    n = ((s32)scene + n + 0x3F) & ~0x3F;
    D_0076A708[0] = n;
    D_0076A718[0] = n;
    D_0076A70C[0] = D_0076A718[0];
    D_0076A718[0] = start_files_background();
    D_0076A710[0] = D_0076A718[0];
    D_0076A718[0] = Item_ReservePictureBuffers();
    D_0076A714[0] = D_0076A718[0];
    D_0076A718[0] = open_map_view(gMapDefinition);
    /* Point four readers at their pieces, where the piece is there (its length is not 0): piece 0 (also kept at the
       fixed address 0x313874), piece 4, piece 5 (the room's) and piece 6. Which reader is the item messages', the
       documents' and the special items' has not been pinned to each name yet. */
    D_0023BFC0 = NULL;
    D_0023BFC4 = NULL;
    D_0023BFD0 = NULL;
    D_0023BFB4 = NULL;
    if (D_0076A6B0[0] != 0) {
        D_0023BFC0 = D_0076A6F0[0];
    }
    if (D_0076A6B4[0] != 0) {
        D_0023BFC4 = D_0076A6F4[0];
    }
    if (D_0076A6A0[0] != 0) {
        D_0023BFD0 = D_0076A6E0[0];
    }
    if (D_0076A6B8[0] != 0) {
        D_0023BFB4 = D_0076A6F8[0];
    }
    {
        u8 *t = D_0023BFD0;
        D_0049134C[0] = 0;
        D_0049134D[0] = 0;
        *(u8 **)&D_00306654 = t;
    }
}
#endif

/* Copies the pack's door piece into the door area (16 KB, cleared first) when a scenario starts
   (Scenario_LoadAllResources), and turns its first number (a place counted from byte 16) into a place in memory, as
   File 1's load_door_records does for its door%03d.dat file. Nothing happens
   when the pack has no door piece or no door area was set up. Name: worked out from what it does (File 2's twin of
   load_door_records).
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void load_door_records_f2(void) {
    DoorData *d;
    u8 *buf;

    if (D_0076A6FC[0] == NULL) {
        return;
    }
    if (gOptions.door == NULL) {
        return;
    }
    memset(gOptions.door, 0, 0x4000);
    memset(&gMapData, 0, sizeof(gMapData));
    gMapData.buf = gOptions.door;
    memcpy(gMapData.buf, D_0076A6FC[0], D_0076A6BC[0]);
    d = &gMapData;
    d->size = D_0076A6BC[0];
    buf = d->buf;
    d->unk4 = ((u8 **)buf)[0];
    d->unkC = ((s32 *)buf)[1];
    d->body = buf + 0x10;
    d->unk4 = (u8 *)((u32)d->unk4 + (u32)d->body);
    d->end = d->buf + d->size;
    memset(d->end, 0, 0x80);
}
#endif

/* Picks the data the loading message reads (what reads it is not known yet), clears the text window's notes (232
   bytes) and sets the window's work area (88 KB past the start of a work area the game keeps). Mode 0: when the
   pack's piece 9 (the loading texts, as a guess) is there, reads the packs (load_screen_data_packs) and takes piece
   9, else none. Mode 1: the map's piece, unless the scenario is a special one (Scenario_IsSpecial) or the pack's
   piece 8 is missing. Does nothing while the menu is in its mode 1 (D_0023BB98, not named yet). File 2's twin of
   load_loading_message. Name: worked
   out from what it does.
   Runs from LoadingText_Show, which the game calls when it changes room and when it shows a message.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void select_loading_message_pack(s32 mode) {
    if (D_0023BB98 != 1) {
        memset(D_007209B0, 0, sizeof(D_007209B0));
#if defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
        { extern s32 D_0031388C[]; D_0023BFCC = D_0031388C[0] + 0x16000; }
#else
        D_0023BFCC = *(s32 *)0x31388C + 0x16000;
#endif
        if (mode == 0) {
            if (D_0076A6C4[0] == 0) {
                D_0023BFC8 = 0;
            } else {
                load_screen_data_packs();
                D_0023BFC8 = D_0076A704[0];
            }
        } else if (func_0034E530(gOptions.scenario) != 0) {
            D_0023BFC8 = 0;
        } else if (D_0076A6C0[0] == 0) {
            D_0023BFC8 = 0;
        } else {
            D_0023BFC8 = gMapFile[0];
        }
    }
}
#endif

/* Turns the menu page when you press the page buttons: one way (D_00723FA0 1) steps on, the other (2) steps back, going
   round the three pages (items, special items, files). It remembers the page left, resets that page's state and plays
   the page sound. Every call clears the page-turn request. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void cycle_ui_subpage(void) {
    Menu *v = &D_00720BE0;

    switch (D_00723FA0[0]) {
    case 0:
        break;
    case 1:
        v->lastPage = v->page;
        if (v->page == 2) {
            v->page = 0;
        } else {
            v->page++;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    case 2:
        v->lastPage = v->page;
        if (v->page == 0) {
            v->page = 2;
        } else {
            v->page--;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    }
    v->changePage = 0;
}
#endif

/* Draws an item's icon at x, y (dots) for an item cell in use whose icon record names a picture (an empty record
   holds 255): from the item icon pictures (append_consecutive_item_icon_uploads), or from the second icon sheet
   (draw_item_atlas_icon) when the cell's sheet mark is on. mode is passed on to the drawing. The item pages call it for
   each icon.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void draw_item_icon_entry(s32 unused, s32 x, s32 y, IconEntry *e, s32 unused2, s32 mode) {
    u8 *d;
    s32 id;
    s32 b;
    s32 n;

    if (e->used != 0) {
        d = e->icon;
        if (d != NULL) {
            id = d[1];
            if (id != 0xFF) {
                b = d[0];
                n = d[2];
                if (e->alternate == 0) {
                    append_consecutive_item_icon_uploads(id, b, n + 1, x, y, mode);
                } else {
                    draw_item_atlas_icon(id, b, n + 1, x, y, mode);
                }
            }
        }
    }
}
#endif

extern MapState gMapScreen;
s32 append_item_icon_clut_upload_reference(MapState *g, s32 a, void *b);

/* Lays out the map page's picture in memory and builds its two drawing packets, one for each of the two screen images
   the game draws in turn. The picture is 129 rows of 2,304 bytes (48 units across) with two colour lists
   (palettes); the colour lists go to clutBase in the graphics chip's memory. When D_0048C00C is 2, each colour's
   see-through part is halved first. Answers the first free address after the packets, rounded up to 64 bytes. The game
   calls it when it loads the map. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 setup_image_packet_buffers(s32 unused0, u8 *base, s32 unused2, s32 clutBase) {
    s32 i;
    s32 step;
    MapState *g = &gMapScreen;
    u8 c;
    u8 *p;
    s32 *slot;
    u8 mode;
    u8 *q;

    /* The picture's size and where its dots and palettes are (the palettes on the next 64-byte boundary after the
       dots). */
    gMapScreen.width = 0x30;
    gMapScreen.rows = 0x81;
    gMapScreen.stride = 0x900;
    gMapScreen.nclut = 2;
    gMapScreen.unk44 = 0x28;
    mode = D_0048C00C[0];
    gMapScreen.pixels = (u8 *)D_0076A6EC[0];
    gMapScreen.clut = (u8 *)((D_0076A6EC[0] + gMapScreen.stride * gMapScreen.rows + 0x3F) & ~0x3F);
    /* D_0048C00C is 2: halve each colour's see-through part (the chip's 0x80 is solid, so 0xFF becomes 0x80), keeping 0
       at 0 and anything else at least 1. */
    if (mode == 2) {
        p = g->clut;
        p += 3;
        for (i = 0; i < (s32)(g->nclut << 8); i++, p += 4) {
            c = *p;
            if (c != 0) {
                if (c == 0xFF) {
                    *p = 0x80;
                } else {
                    *p = c >> 1;
                    if (*p == 0) {
                        *p = 1;
                    }
                }
            }
        }
    }
    /* The size of one packet, rounded to 64 bytes. */
    step = (g->nclut * 0x90 + 0x9F + g->unk44 * 0x120) & ~0x3F;
    q = base;
    g->tbp = clutBase;
    g->tbp2 = clutBase + 0x20;
    /* Two packets: each starts with a copy tag and the chip's settings (TEXFLUSH and the rest), then the palette sends.
       */
    for (i = 0; i < 2; i++) {
        u8 *e = q;

        slot = (s32 *)g + i;
        slot[8] = (s32)q;
        q += step;
        *(s32 *)(e + 0) = 0x10000004;
        *(s32 *)(e + 4) = 0;
        *(s32 *)(e + 8) = 0;
        *(s32 *)(e + 12) = 0x51000004;
        *(s64 *)(e + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(e + 0x18) = 0xE;
        *(s64 *)(e + 0x20) = 0x3000F;
        *(s64 *)(e + 0x28) = 0x47;
        *(s64 *)(e + 0x30) = 0x44;
        *(s64 *)(e + 0x38) = 0x42;
        *(s64 *)(e + 0x40) = 5;
        *(s64 *)(e + 0x48) = 8;
        slot[10] = append_item_icon_clut_upload_reference(g, (s32)(e + 0x50), e);
    }
    /* Start on the first packet, with the sprite's place, depth and colour (0x80808080 is normal brightness). */
    g->side = 0;
    g->cursor = g->pktEnd[0];
    g->used = (s32)q - (s32)g->pixels;
    g->spriteW = g->width;
    g->spriteX = 0;
    g->spriteY = 0;
    g->spriteZ = -2;
    g->palette = 0;
    g->rgba = 0x80808080;
    return ((s32)q + 0x3F) & ~0x3F;
}
#endif

/* The display environment of the GS list (File 2 layout), named by offset. */
typedef struct GsPacketList {
    u8 pad00[0xA0];
    s32 unkA0; /* 0xA0 */
    u8 *unkA4; /* 0xA4 */
    u8 *unkA8; /* 0xA8 */
    u8 *unkAC[2]; /* 0xAC */
    u32 *unkB4[2]; /* 0xB4 */
    s32 unkBC; /* 0xBC */
    u32 *unkC0; /* 0xC0 */
    s32 unkC4; /* 0xC4 */
    s32 unkC8; /* 0xC8 */
    s32 unkCC; /* 0xCC */
    s32 unkD0; /* 0xD0 */
} GsPacketList;

extern s32 D_0076A6E8[];
u32 *append_file_clut_upload_reference();

/* The same for the files page's picture: 128 high, 7 rows of 16 KB, seven colour lists (to clutBase), their
   see-through part halved while the packs load, and the two lists of copy orders. Answers the first free address after
   the packets, rounded up to 64 bytes. Name: worked out from what it does (File 2's twin of File 1's function of the
   same name).
   Runs when the menu's pictures load (load_menu_icon_images).
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
u32 setup_file_image_packet_buffers(s32 unused0, s32 base, s32 unused2, s32 clutBase) {
    s32 n;
    u8 *alpha;
    u8 a;
    s32 aligned;
    s32 listSize;
    MapState *buf = &gMapScreen;
    u8 *slot;
    u8 *end;
    s32 i;

    /* The picture's size and where its dots and palettes are. */
    gMapScreen.fileHeight = 0x80;
    gMapScreen.fileRows = 7;
    gMapScreen.fileStride = 0x4000;
    gMapScreen.fileNclut = 7;
    aligned = D_0076A6E8[0];
    gMapScreen.filePixels = (u8 *)aligned;
    aligned = (aligned + gMapScreen.fileStride * gMapScreen.fileRows + 0x3F) & ~0x3F;
    gMapScreen.fileClut = (u8 *)aligned;
    /* While the packs load (load_screen_data_packs sets this byte, D_0049134C, to 2): halve each colour's see-through
       part, as setup_image_packet_buffers does. */
    if (gGame.itemMessagesLoaded == 2) {
        for (alpha = buf->fileClut, alpha += 3, n = 0; n < (s32)(buf->fileNclut << 8); n++, alpha += 4) {
            a = *alpha;
            if (a != 0) {
                if (a == 0xFF) {
                    *alpha = 0x80;
                } else {
                    *alpha = a >> 1;
                    if (*alpha == 0) {
                        *alpha = 1;
                    }
                }
            }
        }
    }
    end = (u8 *)base;
    listSize = (buf->fileNclut * 0x90 + 0x1BF) & ~0x3F;
    buf->fileTbp = clutBase;
    buf->fileTbp2 = clutBase + 0x40;
    /* The two packets, as setup_image_packet_buffers builds them. */
    for (i = 0; i < 2; i++) {
        u8 *list = end;

        slot = (u8 *)buf + i * 4;
        *(s32 *)(slot + 0xAC) = (s32)end;
        end += listSize;
        *(s32 *)(list + 0) = 0x10000004;
        *(s32 *)(list + 4) = 0;
        *(s32 *)(list + 8) = 0;
        *(s32 *)(list + 12) = 0x51000004;
        *(s64 *)(list + 0x10) = 3 | ((s64)0x10000000 << 32);
        *(s64 *)(list + 0x18) = 0xE;
        *(s64 *)(list + 0x20) = 0x3000F;
        *(s64 *)(list + 0x28) = 0x47;
        *(s64 *)(list + 0x30) = 0x44;
        *(s64 *)(list + 0x38) = 0x42;
        *(s64 *)(list + 0x40) = 5;
        *(s64 *)(list + 0x48) = 8;
        *(s32 *)(slot + 0xB4) = (s32)append_file_clut_upload_reference((u8 *)buf, (u32 *)(list + 0x50), list);
    }
    buf->fileReady = 0;
    buf->fileSide = 0;
    buf->fileCursor = (u32 *)buf->filePktEnd[0];
    buf->fileUsed = end - buf->filePixels;
    return ((u32)end + 0x3F) & ~0x3F;
}

/* start_screen_data_load: makes sure the right data is in memory for the menu page about to open.

   Why: the item messages and the map share one piece of memory, so only one of them can be loaded at a time.
   Opening the item pages needs the first; opening the map needs the second.
   When the game runs it: as the in-game menu opens on one or the other.
   In: mode, 0 for the item messages, 1 for the map.
   Out: 1 when it had to load (the other is now gone); 0 when what was asked for was already loaded, or mode was
   neither 0 nor 1.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
#if 0
s32 start_screen_data_load(s32 mode) {
    gGame.filesScreenLoaded = 1;
    /* The two loaders have no names yet: Item_ReservePictureBuffers loads the item messages, open_map_view the map. */
    if (mode == 0) {
        gGame.mapLoaded = 0;
        if (gGame.itemMessagesLoaded == 1) {
            return 0;
        }
        Item_ReservePictureBuffers();
        return 1;
    }
    if (mode == 1) {
        gGame.itemMessagesLoaded = 0;
        if (gGame.mapLoaded == 1) {
            return 0;
        }
        open_map_view(gMapDefinition);
        return 1;
    }
    return 0;
}
#endif

/* Loads the map again when the scenario has one: points the loader back at the map's place in memory (D_0076A708) and
   runs it. The menu calls it when it needs the map back. Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void reload_map_if_loaded(void) {
    if (gMapDefinition != NULL) {
        D_0076A718[0] = D_0076A708[0];
        open_map_view(gMapDefinition);
    }
}
#endif
