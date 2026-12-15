// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > game flow > game setup > game_setup_3.c */
/* The room script's instructions (the table at D_006E3870, by opcode). Each gets the words after
   the opcode and returns 0 to go on to the next instruction, 1 when it set the pc itself, or 2
   when it jumped (the interpreter re-reads the instruction at the new pc). An if-instruction
   counts a level in unk78 and, when false, skips to the matching else/endif (Script_SkipFalseIf). */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "script.h"
#include "object.h"
#include "item.h"
#include "message.h"
#include "job.h"
#include "zone.h"
#include "gamedecl.h"

/* (0x198 bytes each; the first also holds the globals) */
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
#ifdef VERSION_F2
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x30 - 0x26];
    s8 unk34;           /* 0x30 in File 2 */
    u8 unk35[0x198 - 0x31];
} Unk3AEF50;
#else
typedef struct {
    u8 unk0;
    s8 count;           /* 0x01 */
    u8 unk2;
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05 */
    s16 unk6;           /* 0x06 */
    u8 unk8[0x1C - 0x8];
    s32 unk1C;          /* 0x1C: (message actions) */
    s32 unk20;          /* 0x20 */
    u8 unk24;           /* 0x24: the character kind we play */
    u8 unk25;           /* 0x25 */
    u8 unk26[0x34 - 0x26];
    s8 unk34;           /* 0x34 */
    u8 unk35[0x198 - 0x35];
} Unk3AEF50;
#endif
#endif
#endif

/* A message file's tables, found by MsgFile_GetTables. */
typedef struct {
    s32 unk0;           /* the file's word 0x20 */
    s32 n1;             /* 0x04: entries in t1 (0x18 bytes each) */
    s32 n2;             /* 0x08: in t2 (0x28 bytes) */
    s32 n3;             /* 0x0C: in t3 (0x28 bytes) */
    u8 *t1;             /* 0x10 */
    u8 *t2;             /* 0x14 */
    u8 *t3;             /* 0x18 */
    s32 unk1C;
} MsgFile;

/* past a table: a count, then count entries of size bytes (rounded down to words) */
#define MSG_SKIP(p, size)                \
    {                                    \
        c = *(s32 *)(p);                 \
        (p) += 4;                        \
        (p) += (c * (size)) & ~3;        \
    }

/* The cue's effect, from the room's dm file. */
typedef struct {
    s32 unk0;
    s32 index;          /* 0x04 */
    s16 dur;            /* 0x08 */
    s16 unkA;
    s32 unkC;
    s32 *data;          /* 0x10: offsets in the dm file */
} MsgFx;
extern Unk3AEF50 D_003AEF50[];
extern DrawObjFull D_00476DD0[];
extern char D_0070A1E0[];       /* "data/edit/eve/r%03d/dm%02d%02d%c.bin" */
extern char D_0070A210[];       /* "dm%02d%02d%c.bin" */
extern s32 D_0023BD40;
extern u8 *D_0023BD50;          /* the loaded messages' data */
extern s32 D_0023BD54;
extern s32 D_0023BD58;
extern s32 D_0023BD5C;
extern s32 D_0023BD60;
extern s32 D_0023BD64;
extern s32 D_0023BD70;
extern MsgFx D_0070E530;
extern u8 *D_0023A950[2];
extern u8 *D_0023A948[2];
extern MsgWork *D_0023BE7C;
extern u8 D_00470090[];
void func_006ABBA0(void);
void func_006ABD70(u8 a, u8 b, s32 c, s32 d);
void Msg_ShowNext(s16 unused);
void *memset(void *p, s32 c, u32 n);
s32 Msg_LoadShown(s32 mode);
s32 sprintf(char *s, const char *fmt, ...);
void flMemcpy(void *dst, const void *src, s32 n);
s32 MsgFile_GetTables(u8 *file, MsgFile *out);
void func_005BF080(void);
void apply_alternate_cutscene_scene_bit_grid(void);
void dispatch_alternate_cutscene_word4(void);
void create_text_message_unless_suppressed(s32 a, s32 b, u8 *c, s16 d, s32 e, u8 *f);
void publish_cutscene_color_track_type2(MsgAction *e);

/* Queue an event message. */
void Msg_Queue(EventMsg *m) {
    D_003839B0[D_0023BD78].v[0] = m->v[0];
    D_003839B0[D_0023BD78].v[1] = m->v[1];
    D_003839B0[D_0023BD78].v[2] = m->v[2];
    D_003839B0[D_0023BD78].v[3] = m->v[3];
    D_003839B0[D_0023BD78].v[4] = m->v[4];
    D_003839B0[D_0023BD78].v[5] = m->v[5];
    D_003839B0[D_0023BD78].v[6] = m->v[6];
    D_003839B0[D_0023BD78].v[7] = m->v[7];
    D_0023BD78++;
    D_0023BD78 &= 0xF;
}

/* Who says a message of this kind: 2 our character, 3 the item's holder (or us), 1 and 5 whether
   the item's holder (unkB99) ...
   match: static (only Msg_ShowNext calls it), so that Msg_ShowNext keeps its loop counters in a1/a2 across the calls. */
static s32 Msg_GetSpeaker(s32 kind) {
    u32 n;
    s32 r = 0;

    switch (kind) {
    case 1:
    case 5:
        if (D_0035FFD0.item < 0) {
            return 0;
        }
        n = D_0048BBE0[D_0035FFD0.item];
        if (n == 0) {
            return 0;
        }
        if ((u8)(D_00476DD0 - 1)[(u8)n].unkB99 == 0) {
            return 0;
        }
        r = 1;
        break;
    case 2:
        r = D_00476DD0[D_0048BF60.unk1D].unkB98;
        break;
    case 3:
        n = D_0048BBE0[D_0035FFD0.item];
        if (n == 0) {
            r = D_00476DD0[D_0048BF60.unk1D].unkB98;
        } else {
            r = (D_00476DD0 - 1)[(u8)n].unkB98;
        }
        break;
    }
    return r;
}

/* Show the next queued message, with the ones of the same exchange after it. */
void Msg_ShowNext(s16 unused) {
    s16 r = D_0023BD7C;
    s32 i;
    s32 k;

    D_0035FFD0.kind = D_003839B0[r].v[0];
    D_0035FFD0.a = D_003839B0[r].v[1];
    D_0035FFD0.b = D_003839B0[r].v[2];
    D_0035FFD0.who = D_003839B0[r].v[3];
    D_0035FFD0.who2 = D_0035FFD0.who;
    D_0035FFD0.item = D_003839B0[r].v[4];
    D_0023BD7C = r + 1;
    D_0023BD7C &= 0xF;
    D_0035FFD0.who = Msg_GetSpeaker(D_0035FFD0.who);
    if (D_0035FFD0.kind == 3) {
        D_0035FFD0.kind = 1;
    }
    D_0048BF60.unk3B = 0;
    if (D_0035FFD0.kind != 0) {
        D_0048BF60.unk39 = 1;
        D_0048BF60.unk3B++;
        D_0048BF60.msgs[0][0] = D_0035FFD0.a;
        D_0048BF60.msgs[0][1] = D_0035FFD0.b;
        D_0048BF60.msgs[0][2] = D_0035FFD0.who;
        k = D_0023BD7C;
        for (i = 0; i < 16; i++) {
            if (k == D_0023BD78) {
                break;
            }
            if (D_003839B0[k].v[0] == 0) {
                break;
            }
            D_0048BF60.msgs[D_0048BF60.unk3B][0] = D_003839B0[k].v[1];
            D_0048BF60.msgs[D_0048BF60.unk3B][1] = D_003839B0[k].v[2];
            D_0048BF60.msgs[D_0048BF60.unk3B][2] = Msg_GetSpeaker(D_003839B0[k].v[3]);
            k++;                /* match: two statements give addiu then andi on one register */
            k &= 0xF;
            D_0048BF60.unk3B++;
        }
        D_0023BD7C = k;
    }
    if (D_0035FFD0.kind == 3 || D_0035FFD0.kind == 1) {
        func_00341B50();
        func_006ABBA0();
    } else {
        AdxDelete__Fv();
        func_006ABD70(D_0035FFD0.a, D_0035FFD0.b, 0, 0);
    }
}

/* After a message: its work cleared, Msg_LoadShown(1), the fade reset. */
void Msg_Finish(void) {
    D_0048BF60.unk3A = 0;
    D_0048BF60.unk1E[0] = 0;
    memset(&D_0035FFD0, 0, sizeof(D_0035FFD0));
    Msg_LoadShown(1);
    init_cutscene_fullscreen_color(0xFF000000);
    start_float_overlay_fall(1, 0xFF000000);
}

/* Find the tables in a message file. */
s32 MsgFile_GetTables(u8 *file, MsgFile *f) {
    s32 n;
    s32 i;
    s32 j;
    s32 c;

    f->unk0 = *(s32 *)(file + 0x20);
    n = *(s32 *)(file + 0x24);
    file += 0x28;
    file += (n * 16) & ~3;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < 2; j++) {
            MSG_SKIP(file, 0x38);
        }
    }
    n = *(s32 *)file;
    f->n1 = n;
    file += 4;
    f->t1 = file;
    file += (n * 0x18) & ~3;
    MSG_SKIP(file, 0x24);
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++) {
            MSG_SKIP(file, 0x24);
        }
    }
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 7; j++) {
            MSG_SKIP(file, 0x24);
        }
    }
    n = *(s32 *)file;
    f->n2 = n;
    file += 4;
    f->t2 = file;
    file += (n * 0x28) & ~3;
    n = *(s32 *)file;
    file += 4;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            MSG_SKIP(file, 0x30);
        }
    }
    f->n3 = *(s32 *)file;
    f->t3 = file + 4;
    return 0;
}

/* Append a message file's tables (src) to the ones gathered so far (acc): a table's closing
   entry (0xFFFF) is dropped first, and the new entries' indices (field 2) are moved past acc's. */
s32 MsgFile_Append(MsgFile *src, MsgFile *acc) {
    s32 base = acc->unk0;
    u8 *q;
    s32 i;
    s32 j;
    u8 *p;

    acc->unk0 = base + src->unk0;
    p = acc->t1 + acc->n1 * 0x18;
    if (acc->n1 != 0 && *(u16 *)(p - 0x16) == 0xFFFF) {
        p -= 0x18;
        acc->n1--;
    }
    for (i = 0; i < src->n1; i++, p += 0x18) {
        flMemcpy(p, src->t1 + i * 0x18, 0x18);
        if (*(u16 *)(p + 2) != 0xFFFF) {
            *(u16 *)(p + 2) += base;
        }
    }
    acc->n1 += src->n1;
    q = acc->t2 + acc->n2 * 0x28;
    if (acc->n2 != 0 && *(u16 *)(q - 0x26) == 0xFFFF) {
        q -= 0x28;
        acc->n2--;
    }
    for (j = 0; j < src->n2; j++, q += 0x28) {
        flMemcpy(q, src->t2 + j * 0x28, 0x28);
        if (*(u16 *)(q + 2) != 0xFFFF) {
            *(u16 *)(q + 2) += base;
        }
    }
    acc->n2 += src->n2;
    q = acc->t3 + acc->n3 * 0x28;
    if (acc->n3 != 0 && *(u16 *)(q - 0x26) == 0xFFFF) {
        q -= 0x28;
        acc->n3--;
    }
    for (j = 0; j < src->n3; j++, q += 0x28) {
        flMemcpy(q, src->t3 + j * 0x28, 0x28);
        if (*(u16 *)(q + 2) != 0xFFFF) {
            *(u16 *)(q + 2) += base;
        }
    }
    acc->n3 += src->n3;
    return 0;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Load the messages being shown (D_0048BF60.msgs: file dm<text><text><speaker>.bin each) and
   merge their tables in work memory. mode 0 uses unk4C/unk68's memory, 1 unk6C's. */
s32 Msg_LoadShown(s32 mode) {
    s32 i;
    char name[0x80];
    u8 *p;
    MsgFile f;
    MsgFile acc;
    u8 *buf;
    u8 *q;

    acc.unk0 = 0;
    acc.n1 = 0;
    acc.n2 = 0;
    acc.n3 = 0;
    if (mode == 0) {
        p = (u8 *)D_00306590.unk4C;
        acc.t1 = p;
        acc.t2 = p + 0x4000;
        acc.t3 = p + 0x8000;
        memset(p, 0, 0x3000);
    } else {
        q = D_00306590.unk6C;
        acc.t1 = p = q + 0x18000;
        acc.t2 = q + 0x19000;
        acc.t3 = q + 0x1A000;
        memset(p, 0, 0x3000);
    }
    for (i = 0; i < D_0048BF60.unk3B; i++) {
        if (mode != 0) {
            buf = D_00306590.unk6C;
        } else {
            buf = (u8 *)D_00306590.unk4C + 0x40000;
        }
        memset(name, 0, sizeof(name));
        if (D_00306590.unk17 == 0) {
            sprintf(name, D_0070A1E0, D_00306590.scenario, D_0048BF60.msgs[i][0], D_0048BF60.msgs[i][1],
                    D_0048BF60.msgs[i][2] + 'a');
            if (gfx_decode_image_dispatch(name, buf, 1, flFileLength(name)) == 0) {
                continue;
            }
        } else {
            sprintf(name, D_0070A210, D_0048BF60.msgs[i][0], D_0048BF60.msgs[i][1], D_0048BF60.msgs[i][2] + 'a');
            if (read_room_file(name, buf) == 0) {
                continue;
            }
        }
        if (MsgFile_GetTables(buf, &f) == 0) {
            MsgFile_Append(&f, &acc);
        }
    }
    D_0023BD70 = 0;
    D_0035FFD0.unk14 = 0;
    D_0023BD64 = 0;
    D_0035FFD0.unk16 = 0;
    D_0023BD60 = 0;
    D_0035FFD0.unk18 = 0;
    D_0023BD5C = 0;
    D_0035FFD0.unk1C = 0;
    D_0023BD58 = 0;
    D_0035FFD0.unk20 = 0;
    D_0023BD54 = 0;
    D_0035FFD0.unk22 = 0;
    D_0023BD40 = 0;
    D_0035FFD0.unk2E = 0;
    D_0035FFD0.n2 = acc.n2;
    D_0035FFD0.n3 = acc.n3;
    D_0035FFD0.count = acc.unk0;
    if (mode == 0) {
        D_0023BD50 = p = D_00306590.unk68 + 0x40000;
        memset(p, 0, 0x18000);
    } else {
        D_0023BD50 = p = D_00306590.unk6C;
        memset(p, 0, 0x18000);
    }
    flMemcpy(p, acc.t1, acc.n1 * 0x18);
    if (acc.n1 != 0) {
        D_0023BD74 = (MsgCue *)p;
    } else {
        D_0023BD74 = NULL;
    }
    D_0023BD6C = (MsgAction *)(q = (u8 *)(((u32)p + acc.n1 * 0x60 + 3) & ~3));
    flMemcpy(q, acc.t2, acc.n2 * 0x28);
    p = (u8 *)(((u32)q + acc.n2 * 0xA0 + 3) & ~3);
    flMemcpy(p, acc.t3, acc.n3 * 0x28);
    if (acc.n3 != 0) {
        D_0023BD68 = (MsgCall *)p;
    } else {
        D_0023BD68 = NULL;
    }
    load_scenario_dm_event_file(mode);
    return 0;
}

/* Once a frame while a message is up. */
void func_005BDC80(void) {
    func_005BF080();
    apply_alternate_cutscene_scene_bit_grid();
    dispatch_alternate_cutscene_word4();
    func_001BA180();
    tick_scene_countdown_and_clear_completion_word();
    if (D_00306590.unkC != 0) {
        D_0035FFD0.frames += 2;
    } else {
        D_0035FFD0.frames += 1;
    }
}

/* Start the current cue's effect when its time comes. */
/* Read through a call so the argument is loaded first. */
static inline s32 S32Val(s32 v) {
    return v;
}

/* NOT USED BY FILE 2: its own is not finished yet. */
void func_005BF080(void) {
    MsgCue *e = D_0023BD74;
    u16 now;
    u16 t;
    s32 n;
    s32 i;
    u8 **pp;
    u8 *base;
    s32 *tab;

    if (e == NULL) {
        return;
    }
    now = D_0035FFD0.frames;
    t = e->time;
    if (D_00306590.unkC != 0) {
        t >>= 1;
        now >>= 1;
    }
    if (t == now) {
        base = (u8 *)((s32)D_00306590.unk6C + 0x10000);
        tab = (s32 *)(base + 4);
        memset(&D_0070E530, 0, sizeof(D_0070E530));
        if (*tab != 0) {
            D_0070E530.dur = e->dur / 2;
            D_0070E530.index = e->fx;
            D_0070E530.data = (s32 *)(base + tab[D_0070E530.index * 2]);
            n = tab[D_0070E530.index * 2 + 1];
            pp = D_0023A950 + n - 1;
            for (i = 0; i < n; i++) {
                create_text_message_unless_suppressed(0, 0, *pp + i * 0x16, S32Val(D_0070E530.dur), 0x18, base + D_0070E530.data[i]);
            }
        }
        e++;
        if (e->time == 0xFFFF) {
            e = NULL;
        }
    }
    D_0023BD74 = e;
}

/* The same from the room's speech data. */
void func_005BEC50(void) {
    MsgCue *e = D_0023BD74;
    u16 t;
    u16 now;
    s32 n;
    s32 i;
    u8 **pp;
    u8 *base;
    s32 *tab;

    if (e == NULL) {
        return;
    }
    now = D_0023BE7C->frames;
    t = e->time;
    if (D_00306590.unkC != 0) {
        t >>= 1;
        now >>= 1;
    }
    if (t == now) {
        base = D_00306590.speech;
        tab = (s32 *)(base + 4);
        memset(&D_0070E530, 0, sizeof(D_0070E530));
        if (*tab != 0) {
            D_0070E530.dur = e->dur / 2;
            D_0070E530.index = e->fx;
            D_0070E530.data = (s32 *)(base + tab[D_0070E530.index * 2]);
            n = tab[D_0070E530.index * 2 + 1];
            pp = D_0023A948 + n - 1;
            for (i = 0; i < n; i++) {
                create_text_message_unless_suppressed(0, 0, *pp + i * 0x16, S32Val(D_0070E530.dur), 0x18, base + D_0070E530.data[i]);
            }
        }
        e++;
        if (e->time == 0xFFFF) {
            e = NULL;
        }
    }
    D_0023BD74 = e;
}

/* Do the actions whose time has come. */
void apply_alternate_cutscene_scene_bit_grid(void) {
    MsgAction *e = D_0023BD6C;
    u16 t;
    u16 now;
    s32 i;
    s32 j;
    s32 k;
    u16 bits;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.n2; i++, e++) {
        now = D_0035FFD0.frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            if (e->kind == 0) {
                e->time = 0xFFFF;
            } else if (e->kind == 1) {
                for (j = 0; j < 8; j++) {
                    bits = e->bits[j];
                    for (k = 0; k < 16; k++) {
                        D_00470090[0x8A0 + j * 0x10 + k] = (bits & (1 << k)) != 0;
                    }
                }
                D_003AEF50[0].unk1C = e->a[0];
                D_003AEF50[0].unk1C |= e->a[1] << 16;
                D_003AEF50[0].unk20 = e->b[0];
                D_003AEF50[0].unk20 |= e->b[1] << 16;
                e->time = 0xFFFF;
            } else if (e->kind == 2) {
                publish_cutscene_color_track_type2(e);
            }
        }
    }
}

/* The same while a message plays in a room change (through D_0023BE7C). */
void apply_cutscene_scene_bit_grid(void) {
    MsgAction *e = D_0023BD6C;
    u16 t;
    u16 now;
    s32 i;
    s32 j;
    s32 k;
    u16 bits;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.n2; i++, e++) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            if (e->kind == 0) {
                e->time = 0xFFFF;
            } else if (e->kind == 1) {
                for (j = 0; j < 8; j++) {
                    bits = e->bits[j];
                    for (k = 0; k < 16; k++) {
                        D_00470090[0x8A0 + j * 0x10 + k] = (bits & (1 << k)) != 0;
                    }
                }
                D_003AEF50[0].unk1C = e->a[0];
                D_003AEF50[0].unk1C |= e->a[1] << 16;
                D_003AEF50[0].unk20 = e->b[0];
                D_003AEF50[0].unk20 |= e->b[1] << 16;
                e->time = 0xFFFF;
            } else if (e->kind == 2) {
                publish_cutscene_color_track_type2(e);
            }
        }
    }
}

/* Start the vibrations whose time has come. */
void dispatch_alternate_cutscene_word4(void) {
    MsgCall *e = D_0023BD68;
    u16 t;
    u16 now;
    s32 i;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.n3; i++, e++) {
        now = D_0035FFD0.frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            request_port0_vibration_gated(e->arg);
            e->time = 0xFFFF;
        }
    }
}

/* The same while a message plays in a room change. */
void func_005BEDD0(void) {
    MsgCall *e = D_0023BD68;
    u16 t;
    u16 now;
    s32 i;

    if (e == NULL) {
        return;
    }
    for (i = 0; i < D_0035FFD0.n3; i++, e++) {
        now = D_0023BE7C->frames;
        t = e->time;
        if (D_00306590.unkC != 0) {
            t >>= 1;
            now >>= 1;
        }
        if (t == now) {
            request_port0_vibration_gated(e->arg);
            e->time = 0xFFFF;
        }
    }
}

/* Count the cue effect down. */
void tick_scene_countdown_and_clear_completion_word(void) {
    MsgFx *fx = &D_0070E530;
    s16 d;

    if (D_0070E530.dur != 0) {
        d = fx->dur - 1;
        fx->dur = d;
        if (d <= 0) {
            fx->dur = 0;
            fx->data = NULL;
        }
    }
}
