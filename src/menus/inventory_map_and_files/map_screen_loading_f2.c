/* FILE 2 ONLY | menus > inventory map and files > map_screen_loading_f2.c */
/* How the map and file screens get their data (File 2): load_screen_data_packs reads pit_comn.dat and the scenario's
   pit_s*.dat packs, start_screen_data_load and reload_map_if_loaded start the loads, select_loading_message_pack
   picks the load message, load_door_records_f2 indexes the doors, and the two setup functions lay out the image
   packets the screens upload. It also still holds two small item screen helpers that have not been moved:
   cycle_ui_subpage and draw_item_icon_entry. */
#include "menu_ver.h"
#include "common.h"
#include "inventory_screens_f2.h"
#include "options.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "game.h"
#include "ver.h"
extern u8 D_00306654[];

/* The room's doors (the pack's door entry). */
typedef struct {
    u8 *buf;            /* 0x00 */
    u8 *unk4;           /* 0x04 */
    u8 *unk8;           /* 0x08: the file's body (after a 0x10 header) */
    s32 unkC;           /* 0x0C */
    s32 unk10;
    s32 size;           /* 0x14 */
    u8 *end;            /* 0x18: 0x80 bytes cleared after the file */
} DoorData;

extern DoorData gMapData;
extern u8 *D_0076A6FC[];
extern s32 D_0076A6BC[];
extern u8 D_007209B0[0xE8];
extern s32 D_0023BFC8;
extern s32 D_0023BFCC;
extern s32 D_0076A6C0[];
extern s32 D_0076A6C4[];
extern s32 D_0076A700[];
extern s32 D_0076A704[];
s32 func_0034E530(u16 room);
void *memcpy(void *dst, const void *src, u32 n);

extern u8 D_0049134C[];
extern u8 D_0049134D[];
extern u8 D_0049134E[];
extern s32 gOptionsWorkMemory[];
extern u16 gOptionsScenario[];
s32 sprintf(char *dst, const char *fmt, ...);
extern u8 *D_0076A6E0[];
extern u8 *D_0076A6F0[];
extern u8 *D_0076A6F4[];
extern u8 *D_0076A6F8[];
extern s32 D_0076A6A0[];
extern s32 D_0076A6B0[];
extern s32 D_0076A6B4[];
extern s32 D_0076A6B8[];
extern s32 D_0076A708[];
extern s32 D_0076A70C[];
extern s32 D_0076A710[];
extern s32 D_0076A714[];
extern s32 D_0076A718[];
extern u8 *D_0023BFB4;
extern u8 *gMapDefinition;
extern u8 *D_0023BFC0;
extern u8 *D_0023BFD0;
s32 start_files_background(void);
s32 Item_ReservePictureBuffers(void);
s32 func_006B5E40(u8 *map);

/* An entry of the item list: its in-use byte, the flag at 0x4D and the pointer at 0x94 to the icon record. */
typedef struct {
    u8 used; /* 0x00 */
    u8 pad01[0x4C];
    u8 alternate; /* 0x4D */
    u8 pad4E[0x94 + INVCELL_EXTRA - 0x4E];
    u8 *icon; /* 0x94 */
} IconEntry;

/* The item screen's current and previous sub-page. */
typedef struct {
    u8 pad[MENU_AT(0x33BE)];
    u8 cur;
    u8 prev;
    s8 unk33C0;
} SubpageView;

extern SubpageView D_00720BE0;
extern u8 D_00723FA0[];
void append_consecutive_item_icon_uploads(s32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void reset_ui_state_for_previous_subpage(void);
void request_bank_zero_sound_event_two(void);

char D_00755000[48] = "data/rom/scene/item_msg/pit_comn.dat";

char D_00755030[40] = "data/rom/scene/item_msg/pit_s%03d.dat";

/* Reads pit_comn.dat and the scenario's pit_s%03d.dat (packs of the item messages, documents, doors, map and load
   messages) into one buffer, indexes their entries (at most 15; the scenario's follow the common ones) in D_0076A6E0
   (pointers) and D_0076A6A0 (sizes), and points the item message, document and special item readers at their
   entries.
   File 2 only. */
void load_screen_data_packs(void) {
    char name[0x100];
    u8 **ptr;
    s32 *e;
    s32 *size;
    u8 *buf;
    s32 count;
    s32 n;
    u8 *scene;
    s32 i;

    D_0049134C[0] = 2;
    D_0049134D[0] = 1;
    D_0049134E[0] = 1;
    memset(D_0076A6E0, 0, 0x3C);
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
    n = ((s32)scene + n + 0x3F) & ~0x3F;
    D_0076A708[0] = n;
    D_0076A718[0] = n;
    D_0076A70C[0] = D_0076A718[0];
    D_0076A718[0] = start_files_background();
    D_0076A710[0] = D_0076A718[0];
    D_0076A718[0] = Item_ReservePictureBuffers();
    D_0076A714[0] = D_0076A718[0];
    D_0076A718[0] = func_006B5E40(gMapDefinition);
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
        *(u8 **)D_00306654 = t;
    }
}

/* Copies the pack's door entry into the door buffer and indexes its records, as File 1's door reader does for the
   door%03d.dat file.
   File 2 only. */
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
    /* match: the volatile reads keep the entry's address and size loading before the buffer is stored */
    memcpy(gMapData.buf, *(u8 *volatile *)D_0076A6FC, *(volatile s32 *)D_0076A6BC);
    d = &gMapData;
    d->size = D_0076A6BC[0];
    buf = d->buf;
    d->unk4 = ((u8 **)buf)[0];
    d->unkC = ((s32 *)buf)[1];
    d->unk8 = buf + 0x10;
    d->unk4 = (u8 *)((u32)d->unk4 + (u32)d->unk8);
    d->end = d->buf + d->size;
    memset(d->end, 0, 0x80);
}

/* Chooses the pack entry stored in D_0023BFC8 (what reads it is not known) and clears a 0xE8-byte block and sets
   D_0023BFCC. Mode 0 reads the packs with load_screen_data_packs when the first pack has an entry and uses that entry;
   mode 1 uses the map's entry unless func_0034E530 refuses the room or the map has none. Does nothing while D_0023BB98
   is 1.
   File 2 only. */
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
            D_0023BFC8 = D_0076A700[0];
        }
    }
}

/* Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2: remembers the old page,
   resets the state of the page it leaves, plays sound 2 of bank 0 and clears the view's unk33C0. Input 0 only clears
   unk33C0.
   File 2 only. */
void cycle_ui_subpage(void) {
    SubpageView *v = &D_00720BE0;

    switch (D_00723FA0[0]) {
    case 0:
        break;
    case 1:
        v->prev = v->cur;
        if (v->cur == 2) {
            v->cur = 0;
        } else {
            v->cur++;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    case 2:
        v->prev = v->cur;
        if (v->cur == 0) {
            v->cur = 2;
        } else {
            v->cur--;
        }
        reset_ui_state_for_previous_subpage();
        request_bank_zero_sound_event_two();
        break;
    }
    v->unk33C0 = 0;
}

/* For an entry in use whose record names an icon (its byte 1 is not 0xFF): draws that icon with
   append_consecutive_item_icon_uploads, or with draw_item_atlas_icon when the entry's byte 0x4D is set.
   File 2 only. */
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

/* The map screen's image packet buffers (File 2 layout), named by offset. */
typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x14 - 8];
    s32 unk14;
    s32 unk18;
    u8 *unk1C;
    s32 unk20[2];
    s32 unk28[2];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 pad48[0x50 - 0x48];
    s32 unk50;
    u8 pad54[4];
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
} GsBuf;

extern GsBuf gMapScreen;
extern s32 D_00767128[];
extern s32 D_00767114[];
extern s32 D_0076711C[];
extern s32 D_00767120[];
extern s32 D_00767124[];
extern s32 D_0076712C[];
extern s32 D_00767154[];
extern s32 D_0076A6EC[];
extern u8 D_0048C00C[];
s32 append_item_icon_clut_upload_reference(GsBuf *g, s32 a, void *b);

/* Lays out the map screen's picture upload buffer from `base`: two GS packet lists (one per display buffer) that upload
   the picture's colour tables, whose alpha is halved first in video mode 2; returns the first free address, aligned to
   64 bytes. `clutBase` is the GS address the colour tables go to.
   File 2 only. */
s32 setup_image_packet_buffers(s32 unused0, u8 *base, s32 unused2, s32 clutBase) {
    s32 i;
    s32 step;
    GsBuf *g = &gMapScreen;
    u8 c;
    u8 *p;
    s32 *slot;
    u8 mode;
    u8 *q;

    D_00767114[0] = 0x30;
    D_0076711C[0] = 0x81;
    D_00767120[0] = 0x900;
    D_00767124[0] = 2;
    D_00767154[0] = 0x28;
    mode = D_0048C00C[0];
    D_00767128[0] = D_0076A6EC[0];
    D_0076712C[0] = (D_0076A6EC[0] + D_00767120[0] * D_0076711C[0] + 0x3F) & ~0x3F;
    if (mode == 2) {
        p = g->unk1C;
        p += 3;
        for (i = 0; i < (g->unk14 << 8); i++, p += 4) {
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
    step = (g->unk14 * 0x90 + 0x9F + g->unk44 * 0x120) & ~0x3F;
    q = base;
    g->unk38 = clutBase;
    g->unk3C = clutBase + 0x20;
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
    g->unk30 = 0;
    g->unk34 = g->unk28[0];
    g->unk40 = (s32)q - g->unk18;
    g->unk50 = g->unk4;
    g->unk58 = 0;
    g->unk5C = 0;
    g->unk60 = -2;
    g->unk64 = 0;
    g->unk68 = 0x80808080;
    return ((s32)q + 0x3F) & ~0x3F;
}

#ifdef NON_MATCHING   /* setup_file_image_packet_buffers: constants and video mode byte load in another order */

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

extern s32 D_00720B44[];
extern s32 D_007671A4[];
extern s32 D_007671A8[];
extern s32 D_007671AC[];
extern s32 D_007671B0[];
extern s32 D_007671B8[];
extern s32 D_0076A6E8[];
u32 *append_file_clut_upload_reference(GsPacketList *list, u32 *cursor, u8 *start);

/* The same for the file screen's picture: its sizes, the halved palette alpha and the two packet lists; returns the
   first free address after the buffer, aligned to 64 bytes.
   File 2 only. */
u32 setup_file_image_packet_buffers(s32 unused0, s32 base, s32 unused2, s32 clutBase) {
    s32 n;
    u8 *alpha;
    u8 a;
    s32 aligned;
    s32 listSize;
    GsPacketList *buf = (GsPacketList *)&gMapScreen;
    u8 *slot;
    u8 *end;
    s32 i;

    D_007671A4[0] = 0x80;
    D_007671A8[0] = 7;
    D_007671AC[0] = 0x4000;
    D_007671B0[0] = 7;
    D_007671B8[0] = ((D_00720B44[0] = D_0076A6E8[0]) + D_007671AC[0] * D_007671A8[0] + 0x3F) & ~0x3F;
    if (*(u8 *)&D_0048C00C == 2) {
        for (alpha = buf->unkA8, alpha += 3, n = 0; n < (s32)(buf->unkA0 << 8); n++, alpha += 4) {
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
    listSize = (buf->unkA0 * 0x90 + 0x1BF) & ~0x3F;
    buf->unkC4 = clutBase;
    buf->unkC8 = clutBase + 0x40;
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
        *(s32 *)(slot + 0xB4) = (s32)append_file_clut_upload_reference(buf, (u32 *)(list + 0x50), list);
    }
    buf->unkD0 = 0;
    buf->unkBC = 0;
    buf->unkC0 = buf->unkB4[0];
    buf->unkCC = end - buf->unkA4;
    return ((u32)end + 0x3F) & ~0x3F;
}
#endif

/* Starts loading the common item messages (mode 0) or the room's map (mode 1), marking the other as gone, unless it is
   loaded already; returns 1 if it started.
   File 2 only. */
s32 start_screen_data_load(s32 mode) {
    gGame.filesScreenLoaded = 1;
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
        func_006B5E40(gMapDefinition);
        return 1;
    }
    return 0;
}

/* Reloads the map when a map definition is set: points the loader at the file buffer and runs it.
   File 2 only. */
void reload_map_if_loaded(void) {
    if (gMapDefinition != NULL) {
        D_0076A718[0] = D_0076A708[0];
        func_006B5E40(gMapDefinition);
    }
}
