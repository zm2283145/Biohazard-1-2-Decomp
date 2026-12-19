/* FILE 2 ONLY | online > lobby > rooms and floors > character_choice_f2.c */
/* NETWK.BIN, File 2: the room's character choice. CharChoice_Build fills the list; CharChoice_IsTaken
   and CharChoice_AllTaken test it against the characters the room's four members already play. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"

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
    s8 *kind;
    u8 *id;

    kind = &((F2ListView *)w)->e[idx].kind;
    id = &((F2ListView *)w)->e[idx].id;
    for (k = 0; k < 4; k++) {
        m = (NetMiniData *)((NetListedView *)w)->rec[k].info;
        if (((NetListedView *)w)->rec[k].name[0] == 0) {
            continue;
        }
        if (*kind == 0) {
            if (m->kind != 0) {
                if (!(*id == 6 && m->id - 1 == 0x5A)) {
                    continue;
                }
            } else if (m->id != *id) {
                continue;
            }
        } else if (m->kind == 0) {
            if (!(m->id == 6 && *id - 1 == 0x5A)) {
                continue;
            }
        } else if (m->id != *id) {
            continue;
        }
        return 1;
    }
    return 0;
}

/* 1 when every character of the list is taken by one of the room's four members (CharChoice_IsTaken for each).
   File 2 only. */
s32 CharChoice_AllTaken(NetFrontWork *w) {
    s32 k;
    s32 i;
    s32 found;
    NetMiniData *m;
    s8 *kind;
    u8 *id;

    i = 0;
    do {
        kind = &((F2ListView *)w)->e[i].kind;
        id = &((F2ListView *)w)->e[i].id;
        found = 0;
        for (k = 0; k < 4; k++) {
            m = (NetMiniData *)((NetListedView *)w)->rec[k].info;
            if (((NetListedView *)w)->rec[k].name[0] == 0) {
                continue;
            }
            if (*kind == 0) {
                if (m->kind != 0) {
                    if (!(*id == 6 && m->id - 1 == 0x5A)) {
                        continue;
                    }
                } else if (m->id != *id) {
                    continue;
                }
            } else if (m->kind == 0) {
                if (!(m->id == 6 && *id - 1 == 0x5A)) {
                    continue;
                }
            } else if (m->id != *id) {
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

typedef struct { u16 id; u8 val; u8 pad[9]; } IdEntry;
typedef struct { u8 unk0[8]; u8 unk8[8]; u32 unk10[4]; } F2Unlocks; /* gSystemSave as this list reads it */

extern IdEntry D_00358F00[];
extern F2Unlocks gSystemSave;
extern u8 ClassInfo_by39[];
void *memset(void *, int, unsigned int);
u8 PlazaTable_GetCharacterMask();
u8 *PlazaTable_GetNpcMask();

#ifdef NON_MATCHING   /* about 24 instructions differ: one pointer into gSystemSave is formed early in the original */
/* File 2 only. */
void CharChoice_Build(u8 *w) {
    NetListView *v;
    s32 n;
    s32 i;
    s32 j;
    u8 mask;
    u8 *bits;

    v = (NetListView *)w;
    n = 0;
    memset(v->e, 0, 0x400);
    mask = PlazaTable_GetCharacterMask((ClassInfo_by39[0] - 1) & 0xFFFF);
    for (i = 0; i < 8; i++) {
        if (mask & (1 << i)) {
            v->e[n].kind = 0;
            v->e[n].sub = 0;
            v->e[n].id = i;
            n++;
            for (j = 0; j < 4; j++) {
                if (gSystemSave.unk8[i] & (1 << j)) {
                    v->e[n].kind = 0;
                    v->e[n].id = i;
                    v->e[n].sub = j + 1;
                    n++;
                }
            }
        }
    }
    bits = PlazaTable_GetNpcMask((ClassInfo_by39[0] - 1) & 0xFFFF, 1);
    for (i = 0; i < 128; i++) {
        if (gSystemSave.unk10[i >> 5] & (1 << (i % 32))) {
            if (bits[i >> 3] & (1 << (i % 8))) {
                v->e[n].kind = 1;
                v->e[n].sub = 0;
                v->e[n].id = D_00358F00[i].id + 1;
                n++;
            }
        }
    }
    v->count = n;
}
#endif
