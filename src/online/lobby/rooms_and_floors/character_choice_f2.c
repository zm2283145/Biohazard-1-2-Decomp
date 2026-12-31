/* FILE 2 ONLY | online > lobby > rooms and floors > character_choice_f2.c */
/* NETWK.BIN, File 2: the room's character choice. CharChoice_Build fills the list; CharChoice_IsTaken
   and CharChoice_AllTaken test it against the characters the room's four members already play. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "collection_f2.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "character_choice_f2_decls.h"

/* one entry of the list the cursor walks: 4 bytes from 0x1A of the front work */
typedef struct {
    s8 kind;                        /* 0x0 */
    s8 unk1;
    u8 id;                          /* 0x2 */
    s8 unk3;
} F2ListEntry;
typedef struct {
    u8 unk0[0x1A];
    F2ListEntry e[1];               /* 0x1A */
} F2ListView;

/* 1 when one of the room's four members already plays the character in entry idx: the same kind and number
   (entry 6 also counts as taken by a member of the other kind whose number is 91).
   File 2 only. */
static s32 CharChoice_IsTaken(NetFrontWork *w, s32 idx) {
    NetMiniData *m;
    s32 k;
#ifdef VERSION_F2_PAL
#define CC_KIND (((F2ListView *)w)->e[idx].kind)
#define CC_ID (((F2ListView *)w)->e[idx].id)
#else
    s8 *kind;
    u8 *id;

    kind = &((F2ListView *)w)->e[idx].kind;
    id = &((F2ListView *)w)->e[idx].id;
#define CC_KIND (*kind)
#define CC_ID (*id)
#endif
    for (k = 0; k < 4; k++) {
        m = (NetMiniData *)((NetListedView *)w)->rec[k].info;
        if (((NetListedView *)w)->rec[k].name[0] == 0) {
            continue;
        }
        if (CC_KIND == 0) {
            if (m->kind != 0) {
                if (!(CC_ID == 6 && m->id - 1 == 0x5A)) {
                    continue;
                }
            } else if (m->id != CC_ID) {
                continue;
            }
        } else if (m->kind == 0) {
            if (!(m->id == 6 && CC_ID - 1 == 0x5A)) {
                continue;
            }
        } else if (m->id != CC_ID) {
            continue;
        }
        return 1;
    }
    return 0;
}
#undef CC_KIND
#undef CC_ID

/* Moves the character cursor one step (left goes back, any other direction goes on), passing over the characters
   another member plays: File 2's CharChoice_MoveCursor, which asks CharChoice_IsTaken.
   File 2 only. */
void CharChoice_MoveCursorF2(NetFrontWork *w) {
    s32 cur;
    s32 step;

    if (input_pressed(0x40004) != 0) {
        step = -1;
    } else {
        input_pressed(0x80008);
        step = 1;
    }
    cur = wrap_index_mod((u8 *)w, w->unk4);
    for (;;) {
        if (!CharChoice_IsTaken(w, cur)) {
            break;
        }
        cur += step;
        cur = wrap_index_mod((u8 *)w, cur);
    }
    w->unk4 = cur;
}

/* 1 when every character of the list is taken by one of the room's four members (CharChoice_IsTaken for each).
   File 2 only. */
s32 CharChoice_AllTaken(NetFrontWork *w) {
    s32 k;
    s32 i;
    s32 found;
    NetMiniData *m;
#ifdef VERSION_F2_PAL
#define CC_KIND (((F2ListView *)w)->e[i].kind)
#define CC_ID (((F2ListView *)w)->e[i].id)
#else
    s8 *kind;
    u8 *id;
#define CC_KIND (*kind)
#define CC_ID (*id)
#endif

    i = 0;
    do {
#ifndef VERSION_F2_PAL
        kind = &((F2ListView *)w)->e[i].kind;
        id = &((F2ListView *)w)->e[i].id;
#endif
        found = 0;
        for (k = 0; k < 4; k++) {
            m = (NetMiniData *)((NetListedView *)w)->rec[k].info;
            if (((NetListedView *)w)->rec[k].name[0] == 0) {
                continue;
            }
            if (CC_KIND == 0) {
                if (m->kind != 0) {
                    if (!(CC_ID == 6 && m->id - 1 == 0x5A)) {
                        continue;
                    }
                } else if (m->id != CC_ID) {
                    continue;
                }
            } else if (m->kind == 0) {
                if (!(m->id == 6 && CC_ID - 1 == 0x5A)) {
                    continue;
                }
            } else if (m->id != CC_ID) {
                continue;
            }
            found = 1;
        }
        /* match: the jump to the shared `return 0` after the loop puts that block behind `return 1`, as the
           original has it; `return 0;` here, or break and `return found`, lays it out inline. */
        if (found == 0) {
            goto no;
        }
        i++;
    } while (i < ((NetListView *)w)->count);
    return 1;
no:
    return 0;
}
#undef CC_KIND
#undef CC_ID

typedef struct { u16 id; u8 val; u8 pad[9]; } IdEntry;
typedef struct { u8 unk0[8]; u8 unk8[8]; u32 unk10[4]; } F2Unlocks; /* gSystemSave as this list reads it */

extern IdEntry gNpcIdRecords[];
extern F2Unlocks gSystemSave;

/* Builds the list of characters the plaza lets a player choose: each main character its mask allows, followed by
   the versions of it (sub 1 to 4) the save has unlocked, then each unlocked extra character the plaza allows.
   File 2 only. */
void CharChoice_Build(u8 *w) {
    NetListView *v;
    NetListEntry *e;
    s32 n;
    s32 i;
    s32 j;
    u8 mask;
    u8 *bits;
    u8 versions;

    v = (NetListView *)w;
    memset(v->e, 0, 0x400);
    n = 0;
    mask = PlazaTable_GetCharacterMask((ClassInfo_by39[0] - 1) & 0xFFFF);
    for (i = 0; i < 8; i++) {
        if (mask & (1 << i)) {
            e = &v->e[n++];
            e->kind = 0;
            e->sub = 0;
            e->id = i;
            versions = gSystemSave.unk8[i];
            for (j = 0; j < 4; j++) {
                if (versions & (1 << j)) {
                    e = &v->e[n++];
                    e->kind = 0;
                    e->id = i;
                    e->sub = j + 1;
                }
            }
        }
    }
    bits = PlazaTable_GetNpcMask((ClassInfo_by39[0] - 1) & 0xFFFF);
    for (i = 0; i < 128; i++) {
        if (gSystemSave.unk10[i >> 5] & (1 << (i % 32))) {
            if (bits[i >> 3] & (1 << (i % 8))) {
                v->e[n].kind = 1;
                v->e[n].sub = 0;
                v->e[n].id = gNpcIdRecords[i].id + 1;
                n++;
            }
        }
    }
    v->count = n;
}
