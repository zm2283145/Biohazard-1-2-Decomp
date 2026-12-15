/* FILE 2 ONLY | menus > inventory map and files > files_and_map_16_f2.c */
/* The file, map, message and inventory screens. */

#include "common.h"
#include "options.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "ver.h"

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

extern DoorData D_00720990;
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
void load_scene_text_packs(void);
void *memcpy(void *dst, const void *src, u32 n);

extern u8 D_0049134C[];
extern u8 D_0049134D[];
extern u8 D_0049134E[];
extern s32 D_003137FC[];
extern u16 D_003137BA[];
s32 sprintf(char *dst, const char *fmt, ...);
extern char D_00755000[];
extern char D_00755030[];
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
extern u8 *D_0023BFB8;
extern u8 *D_0023BFC0;
extern u8 *D_0023BFD0;
s32 func_006B53D0(void);
s32 f2_func_006B5440(void);
s32 func_006B5E40(u8 *map);

/* An entry of the item list: its in-use byte, the flag at 0x4D and the pointer at 0x94 to the icon record. */
typedef struct {
    u8 used; /* 0x00 */
    u8 pad01[0x4C];
    u8 alternate; /* 0x4D */
    u8 pad4E[0x94 - 0x4E];
    u8 *icon; /* 0x94 */
} IconEntry;

/* The item screen's current and previous sub-page. */
typedef struct {
    u8 pad[0x33BE];
    u8 cur;
    u8 prev;
    s8 unk33C0;
} SubpageView;

extern SubpageView D_00720BE0;
extern u8 D_00723FA0[];
void append_consecutive_item_icon_uploads(s32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void func_006B42E0(s32 id, s32 b, s32 n, s32 x, s32 y, s32 mode);
void reset_ui_state_for_previous_subpage(void);
void request_bank_zero_sound_event_two(void);

/* Reads pit_comn.dat and the scenario's pit_s%03d.dat (packs of the item messages, documents, doors, map and load
   messages) into one buffer, indexes their ten entries in D_0076A6E0 (pointers) and D_0076A6A0 (sizes), and points the
   item message, document and special item readers at their entries. */
void load_scene_text_packs(void) {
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
    buf = (u8 *)(D_003137FC[0] + 0xA0000);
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
    sprintf(name, D_00755030, D_003137BA[0]);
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
    D_0076A718[0] = func_006B53D0();
    D_0076A710[0] = D_0076A718[0];
    D_0076A718[0] = f2_func_006B5440();
    D_0076A714[0] = D_0076A718[0];
    D_0076A718[0] = func_006B5E40(D_0023BFB8);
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
        *(u8 **)0x313874 = t;
    }
}

/* Copies the pack's door entry into the door buffer and indexes its records, as File 1's door reader does for the
   door%03d.dat file. */
void load_door_recordsF2(void) {
    DoorData *d;
    u8 *buf;

    if (D_0076A6FC[0] == NULL) {
        return;
    }
    if (D_00306590.door == NULL) {
        return;
    }
    memset(D_00306590.door, 0, 0x4000);
    memset(&D_00720990, 0, sizeof(D_00720990));
    D_00720990.buf = D_00306590.door;
    /* match: the volatile reads keep the entry's address and size loading before the buffer is stored */
    memcpy(D_00720990.buf, *(u8 *volatile *)D_0076A6FC, *(volatile s32 *)D_0076A6BC);
    d = &D_00720990;
    d->size = D_0076A6BC[0];
    buf = d->buf;
    d->unk4 = ((u8 **)buf)[0];
    d->unkC = ((s32 *)buf)[1];
    d->unk8 = buf + 0x10;
    d->unk4 = (u8 *)((u32)d->unk4 + (u32)d->unk8);
    d->end = d->buf + d->size;
    memset(d->end, 0, 0x80);
}

/* Points the load message area at its pack entry (mode 0), or at the map entry (mode 1, unless the scenario is the one
   func_0034E530 refuses), once the pack is read. */
void load_loading_messageF2(s32 mode) {
    if (D_0023BB98 != 1) {
        memset(D_007209B0, 0, sizeof(D_007209B0));
        D_0023BFCC = *(s32 *)0x31388C + 0x16000;
        if (mode == 0) {
            if (D_0076A6C4[0] == 0) {
                D_0023BFC8 = 0;
            } else {
                load_scene_text_packs();
                D_0023BFC8 = D_0076A704[0];
            }
        } else if (func_0034E530(*(u16 *)0x3137BA) != 0) {
            D_0023BFC8 = 0;
        } else if (D_0076A6C0[0] == 0) {
            D_0023BFC8 = 0;
        } else {
            D_0023BFC8 = D_0076A700[0];
        }
    }
}

/* Steps the current sub-page forward (input 1) or back (input 2) with wrap-around over 0..2. */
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
   append_consecutive_item_icon_uploads, or with func_006B42E0 when the entry's byte 0x4D is set. */
void func_006B4400(s32 unused, s32 x, s32 y, IconEntry *e, s32 unused2, s32 mode) {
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
                    func_006B42E0(id, b, n + 1, x, y, mode);
                }
            }
        }
    }
}
