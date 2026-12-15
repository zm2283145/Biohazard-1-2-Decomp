// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > not sorted yet > not_sorted_yet_7.c */
/* Not sorted yet. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "ver.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"

typedef struct {
    u8 unk0[0x1F0];
} Obj1F0;
typedef struct {
    u8 unk0[0x40];
} Obj40;

/* A sound definition (0x20 bytes): which entry of its bank table, and more. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[0xC - 0x2];
    u8 unkC;
    u8 unkD;
    u8 bank;            /* 0x0E: its entry in the bank table (8 bytes each) */
    u8 unkF[0x13 - 0xF];
    u8 unk13;           /* 0x13: (table 0) the id it plays as */
    u8 unk14[0x20 - 0x14];
} SndDef;

typedef struct {
    u8 unk0[8];
} SndBank;

/* A playing sound (0x40 bytes, pool D_003B8490). */
typedef struct {
    void *prev;
    void *next;
    void *owner;        /* 0x08 */
    u8 on;              /* 0x0C */
    u8 id;              /* 0x0D */
    u8 unkE;
    u8 unkF;
    SndBank *bank;      /* 0x10 */
    SndDef *def;        /* 0x14 */
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B[0x28 - 0x1B];
    u8 unk28;
    u8 unk29;
    u8 table;           /* 0x2A */
    u8 unk2B;
    void *unk2C;        /* 0x2C: the owner's unk28 */
    u8 unk30[0x40 - 0x30];
} SndSlot;

typedef struct {
    u8 unk0[0x28];
    void *unk28;
} SndOwner;

typedef struct {
    u8 unk0[0xC4];
} ObjC4;

/* A pooled object (D_003B2290) as find_linked_interaction_proxy_kind_one_by_id_candidate sees it. */
typedef struct ObjC4View {
    u8 unk0[0x28];
    struct ObjC4View *next;     /* 0x28 */
    u8 unk2C[4];
    u8 kind;                    /* 0x30 */
    u8 unk31[0x40 - 0x31];
    s32 id;                     /* 0x40 */
} ObjC4View;

typedef struct {
    s32 w[16];
} Blk40;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3[0x1C - 3];
    u8 unk1C;
    u8 unk1D[0x880 - 0x1D];
    s32 unk880;
    s32 unk884;
    s32 unk888;
    u8 unk88C[0x894 - 0x88C];
    s32 unk894;
    u8 unk898[0x920 - 0x898];
    s32 unk920[0x80];
    Blk40 unkB20[0x80];
    u8 unk2B20[0x2C70 - 0x2B20];
    s32 unk2C70[4];
    s32 unk2C80[0x80];
    u8 unk2E80[0x4730 - 0x2E80];
    u8 unk4730[0x10][0x60];
    Blk40 unk4D30[0x80];
    u8 unk6D30[5];
    u8 unk6D35[8];
    u8 unk6D3D[3];
} Work470090;

typedef struct Obj110 {
    u8 active;
    u8 unk1[2];
    u8 unk3;
    s8 unk4;
    u8 unk5[0x1C - 5];
    void (*fn)(struct Obj110 *p);
    u8 unk20[0x110 - 0x20];
} Obj110;

typedef struct {
    s32 unk0;
    Obj110 *unk4;
    s32 unk8;
} Unk387650;

/* The tasks: 0x20 objects of 0xC0 bytes (D_003E6A30) with a free stack, in a list from
   D_0023BDE8 (run by func_005437C0) to D_0023BDE4. */
typedef struct Task {
    s8 active;          /* 0x00 */
    u8 unk1;
    u8 kind;            /* 0x02 */
    u8 unk3[3];
    u8 index;           /* 0x06: in D_003E6A30 */
    u8 unk7[0x14 - 7];
    void (*update)(struct Task *t); /* 0x14 */
    s32 unk18;          /* 0x18 */
    struct Task *next;  /* 0x1C */
    struct Task *prev;  /* 0x20 */
    u8 unk24[4];
    void *owner;        /* 0x28 */
    u8 unk2C[0xC0 - 0x2C];
} Task;

typedef Task ObjC0;

/* The room's sound sources and ambient sounds (from the room data) and its reverb. */
typedef struct {
    u8 unk0;            /* 0x00 */
    u8 used;            /* 0x01 */
    s16 unk2;           /* 0x02 */
    u8 data[0x60];      /* 0x04 */
    u8 unk64[4];
} SoundSrc;             /* 0x68 */

typedef struct {
    u8 used;            /* 0x00 */
    u8 unk1;            /* 0x01 */
    s16 unk2;           /* 0x02 */
    s16 unk4;           /* 0x04 */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u8 unk14[8];
} RoomAmbient;          /* 0x1C */

typedef struct {
    SoundSrc src[32];       /* 0x000 */
    RoomAmbient amb[4];     /* 0xD00 */
    s16 unkD70;             /* 0xD70 */
    s8 unkD72;              /* 0xD72 */
    u8 reverbDelay;         /* 0xD73 */
    s32 unkD74;             /* 0xD74: reverb depth (or-ed in) */
    u8 reverbFeedback;      /* 0xD78 */
    u8 unkD79[0xD80 - 0xD79];
} Work3941A0;

typedef struct {
    f32 v[3];
} AreaVec;

/* One face (corners a, b, c of area z's box) of test_point_plus_y10_against_six_authored's test. */
#define AREA_FACE(k, a, b, c)                                                               \
    t[0][0] = box[a][0];                                                                    \
    t[0][1] = box[a][1];                                                                    \
    t[0][2] = box[a][2];                                                                    \
    t[1][0] = box[b][0];                                                                    \
    t[1][1] = box[b][1];                                                                    \
    t[1][2] = box[b][2];                                                                    \
    t[2][0] = box[c][0];                                                                    \
    t[2][1] = box[c][1];                                                                    \
    t[2][2] = box[c][2];                                                                    \
    if (func_00340630(t[0], t[1], t[2], n[k]) == 0) {                                       \
        return 0;                                                                           \
    }                                                                                       \
    q[k] = *(AreaVec *)t[0];                                                                \
    pt = *(AreaVec *)p;                                                                     \
    pt.v[1] += 10.0f

typedef struct {
    s32 unk0;
    u8 data[0x60];      /* 0x04 */
    s32 unk64;          /* 0x64 */
} SoundSrcDef;

typedef struct {
    s32 used;           /* 0x00 */
    s32 unk4;           /* 0x04 */
    f32 pos[3];         /* 0x08 */
    s32 unk14;          /* 0x14 */
    s32 unk18;          /* 0x18 */
} RoomAmbientDef;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 reverbDepth;    /* 0x08 */
    s32 reverbDelay;    /* 0x0C */
    s32 reverbFeedback; /* 0x10 */
} RoomReverbDef;

/* A record of 0x198 bytes in D_003AEF84 (its first byte: in use). */
typedef struct {
    u8 used;
    u8 unk1[0x198 - 0x1];
} Rec198;
extern Obj1F0 D_003BD5B0[0x40];
extern Obj1F0 *D_00386850[0x40];
extern s32 D_0023BDA8;
extern s32 D_0023BDAC;
extern Obj40 D_003B8490[0x40];
extern Obj40 *D_00386750[0x40];
extern s16 D_0023BD98;
extern s32 D_0023BD9C;
extern s32 D_0023BDA0;
extern SndDef D_006E7C90[];
extern SndBank D_006EBFA0[];
extern SndDef D_006E0750[];
extern SndBank D_006E2090[];
extern SndDef D_006D6010[];
extern SndBank D_006D6120[];
extern ObjC4 D_003B2290[0x80];
extern ObjC4 *D_00386410[0x80];
extern s32 D_0023BD8C;
extern s32 D_0023BD90;
extern Work470090 D_00470090;
extern s32 D_0048BE14[4];
extern s16 D_0048AEAA[];
extern Unk387650 D_00387650[2];
extern Obj110 D_00387670[3][10];
extern ObjC0 D_003E6A30[0x20];
extern ObjC0 *D_00386A50[0x20];
extern s16 D_0023BDE0;          /* how many are free */
extern Task *D_0023BDE4;        /* the list's last */
extern Task *D_0023BDE8;        /* its first */
extern u8 D_003939E0[0x7C0];
extern Work3941A0 D_003941A0;
extern s8 D_0023BE4C;
extern s8 D_0023BE48;
extern s16 D_003AEF56[];
extern s8 D_003AEF75[];
extern u8 D_003AEF55[];
extern Rec198 D_003AEF84[];
extern u8 D_003AEF52[];

SndSlot *func_005A97C0(s32 last);
void reset_camera_notification_duration(void);
void unregister_render_callback(void (*fn)(void));   /* font.c: drops a per-frame callback */
void func_00575030(void);
void render_registered_timer_digits_or_pulsing_status_glyph_candidate(void);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
s32 func_00340630(const f32 *a, const f32 *b, const f32 *p, f32 *out);
s32 test_point_plus_y10_against_six_authored(f32 *p, SoundSrc *z);
void *memcpy(void *d, const void *s, u32 n);
void clear_entity_control_and_assign_category_reset_code_candidate(Thing *t);
void unregister_two_callback_render_functions(void);

/* Clears a pool of 32 records and lists each one in its free table. */
void func_00543580(void) {
    u8 i;

    memset(D_003E6A30, 0, sizeof(D_003E6A30));
    D_0023BDE4 = 0;
    D_0023BDE0 = 0x20;
    D_0023BDE8 = 0;
    for (i = 0; i < 32; i++) {
        D_00386A50[i] = &D_003E6A30[i];
    }
}

/* A cleared task, put first in the list (last when last != 0); NULL when none is free. */
Task *func_00543600(s32 last) {
    Task *t;

    if (D_0023BDE0 == 0) {
        return NULL;
    }
    D_0023BDE0--;
    t = D_00386A50[D_0023BDE0];
    memset(t, 0, sizeof(Task));
    t->index = (u32)((u8 *)t - (u8 *)D_003E6A30) / sizeof(Task);
    if (D_0023BDE8 == NULL) {
        D_0023BDE4 = t;
        D_0023BDE8 = t;
        t->prev = NULL;
        t->next = NULL;
    } else if (last == 0) {
        t->next = D_0023BDE8;
        t->prev = NULL;
        D_0023BDE8->prev = t;
        D_0023BDE8 = t;
    } else {
        t->next = NULL;
        t->prev = D_0023BDE4;
        D_0023BDE4->next = t;
        D_0023BDE4 = t;
    }
    return t;
}

/* Frees task t (takes it out of the list). */
s32 func_005436F0(void *p) {
    Task *t = p;

    if (D_0023BDE0 == 0x20) {
        return 0;
    }
    t->active = 0;
    D_00386A50[D_0023BDE0] = t;
    D_0023BDE0++;
    if (D_0023BDE8 == t) {
        if (t->next == NULL) {
            D_0023BDE4 = NULL;
            D_0023BDE8 = NULL;
        } else {
            t->next->prev = NULL;
            D_0023BDE8 = t->next;
        }
        return 1;
    }
    if (D_0023BDE4 == t) {
        if (t->prev == NULL) {
            D_0023BDE4 = NULL;
            D_0023BDE8 = NULL;
        } else {
            t->prev->next = NULL;
            D_0023BDE4 = t->prev;
        }
        return 1;
    }
    t->prev->next = t->next;
    t->next->prev = t->prev;
    return 1;
}

/* A task of kind 5 running fn for owner. */
void *create_callback_task(void *owner, void *fn) {
    Task *t = func_00543600(1);

    if (t == NULL) {
        return NULL;
    }
    t->active = 1;
    t->kind = 5;
    t->update = fn;
    t->unk18 = 0;
    t->owner = owner;
    return t;
}

/* Clears the four large callback records. */
void clear_four_large_callback_records(void) {
    memset(D_003939E0, 0, sizeof(D_003939E0));
}

/* Clears a work record and resets its counters and its limit value. */
void func_00543D00(void) {
    memset(&D_003941A0, 0, sizeof(D_003941A0));
    D_0023BE4C = 0;
    D_003941A0.unkD74 = 0x80000000;
    D_0023BE48 = 0;
}

/* Takes the room's sound sources, ambient sounds and reverb from f. */
void func_00543D40(s32 *f) {
    s8 i;
    SoundSrc *e;
    s32 *off;
    s32 n1;
    s32 n2;
    RoomAmbient *a;
    u8 *d;
    RoomReverbDef *r;

    func_00543D00();
    n1 = f[0];
    n2 = f[1];
    off = f + 2;
    if (n1 != 0 || n2 != 0) {
        D_0023BE4C = n1;
        D_0023BE48 = n2;
        for (e = D_003941A0.src, i = 0; i < D_0023BE4C; i++, off++, e++) {
            d = (u8 *)f + *off;
            e->unk0 = ((SoundSrcDef *)d)->unk0;
            e->used = 1;
            e->unk2 = ((SoundSrcDef *)d)->unk64;
            memcpy(e->data, ((SoundSrcDef *)d)->data, sizeof(e->data));
        }
        for (i = 0, a = D_003941A0.amb; i < D_0023BE48; i++, a++) {
            d = (u8 *)f + *off++;
            a->used = ((RoomAmbientDef *)d)->used;
            a->unk1 = ((RoomAmbientDef *)d)->unk14;
            a->unk2 = ((RoomAmbientDef *)d)->unk4;
            a->unk4 = ((RoomAmbientDef *)d)->unk18;
            *(Vec3 *)a->pos = *(Vec3 *)((RoomAmbientDef *)d)->pos;
        }
        r = (RoomReverbDef *)((u8 *)off + n1 * sizeof(SoundSrc) + n2 * sizeof(RoomAmbient));
        D_003941A0.unkD70 = r->unk0;
        D_003941A0.unkD72 = r->unk4;
        D_003941A0.unkD74 |= r->reverbDepth;
        D_003941A0.reverbDelay = r->reverbDelay;
        D_003941A0.reverbFeedback = r->reverbFeedback;
    }
}

/* Whether p is in front of the plane through q with normal n. */
s32 positive_dot_after_transform_predicate(f32 *p, f32 *q, f32 *n) {
    f32 w[4];

    func_00340410(w, p, q);
    return flvecInnerProduct(w, n) > 0.0f;
}

/* Whether p (10 up) is inside area z's box (eight corners, s32 x y z). */
#ifdef NON_MATCHING   /* registers (the original indexes the box from z itself) */
s32 test_point_plus_y10_against_six_authored(f32 *p, SoundSrc *z) {
    AreaVec pt;
    f32 n[6][3];
    AreaVec q[6];
    f32 t[3][3];
    s32 (*box)[3];

    if (p == NULL || z == NULL) {
        return 0;
    }
    box = (s32 (*)[3])z->data;
    AREA_FACE(0, 0, 3, 1);
    if (positive_dot_after_transform_predicate(pt.v, q[0].v, n[0])) {
        return 0;
    }
    AREA_FACE(1, 0, 1, 4);
    if (positive_dot_after_transform_predicate(pt.v, q[1].v, n[1])) {
        return 0;
    }
    AREA_FACE(2, 0, 4, 3);
    if (positive_dot_after_transform_predicate(pt.v, q[2].v, n[2])) {
        return 0;
    }
    AREA_FACE(3, 6, 7, 5);
    if (positive_dot_after_transform_predicate(pt.v, q[3].v, n[3])) {
        return 0;
    }
    AREA_FACE(4, 6, 2, 7);
    if (positive_dot_after_transform_predicate(pt.v, q[4].v, n[4])) {
        return 0;
    }
    AREA_FACE(5, 6, 5, 2);
    return positive_dot_after_transform_predicate(pt.v, q[5].v, n[5]) == 0;
}
#endif

/* The id of the sound area at p: the one of highest unk0 of the areas (flag 1) it is in, else
   the room's (0xD70). */
u16 func_005445D0(f32 *p) {
    s8 i;
    s8 sel = -1;
    s32 best = 0;
    SoundSrc *z;

    if (p == NULL) {
        return D_003941A0.unkD70;
    }
    for (i = 0, z = D_003941A0.src; i < 32; i++, z++) {
        if (z->unk0 != 0 && (z->used & 1) && test_point_plus_y10_against_six_authored(p, z) == 1 && best < z->unk0) {
            best = z->unk0;
            sel = i;
        }
    }
    if (sel < 0) {
        return D_003941A0.unkD70;
    }
    return D_003941A0.src[sel].unk2;
}

/* The object in use (list D_0023BD90) of kind 1 with id; NULL when none. */
ObjC4View *find_linked_interaction_proxy_kind_one_by_id_candidate(u8 id) {
    ObjC4View *p;

    if (D_0023BD88 == 0x80) {
        return NULL;
    }
    p = (ObjC4View *)D_0023BD90;
    while (p != NULL) {
        if (p->kind == 1) {
            if (p->id == id) {
                return p;
            }
            p = p->next;
        } else {
            p = p->next;
        }
    }
    return NULL;
}

/* Clears a pool of 64 records and lists each one in its free table. */
void func_00551DB0(void) {
    u8 i;

    memset(D_003BD5B0, 0, sizeof(D_003BD5B0));
    D_0023BDA8 = 0;
    D_0023BDA4 = 0x40;
    D_0023BDAC = 0;
    for (i = 0; i < 64; i++) {
        D_00386850[i] = &D_003BD5B0[i];
    }
}

/* Some types' things outside their room start differently. */
void clear_entity_control_and_assign_category_reset_code_candidate(Thing *t) {
    if (t == NULL) {
        return;
    }
    t->visible = 0;
    switch (t->kind) {
    case 1:
        t->unkC2B = 0x11;
        break;
    case 0x16:
        t->unkC2B = 1;
        break;
    case 0x1B:
        t->unkC2B = 1;
        break;
    case 0x20:
        t->unkC2B = 6;
        break;
    case 0x21:
        t->unkC2B = 2;
        break;
    case 0x29:
        t->unkC2B = 2;
        break;
    case 0x2B:
        t->unkC2B = 4;
        break;
    case 0x2D:
        t->unkC2B = 1;
        break;
    }
}

/* Runs every live callback record's saved phase once and frees the finished ones (in session state 4; otherwise the
   later banks run and the whole pool is cleared). File 2 also records which player's bank it is running. */
void cleanup_callback_banks_by_session_state_and_run_saved_phase_callbacks_candidate(void) {
    Obj110 *p;
    Unk387650 *q;
    s32 i;
    s32 j;
    u8 t;
#ifdef VERSION_F2
    u8 savedPlayer = D_0048BF60.unk1D;
#endif

    p = D_00387670[0];
    if (D_0048BF60.state == 4) {
        q = D_00387650;
        for (i = 0; i < 2; i++) {
            if (q->unk4 != NULL && q->unk8 != 0) {
                if (q->unk4->active == 0 || q->unk4->unk3 == 0) {
                    Job_Unhook(i);
                }
            } else {
                Job_Unhook(i);
            }
        }
        for (i = 0; i < 3; i++) {
#ifdef VERSION_F2
            if (is_idle() == 1) {
                D_0048BF60.unk1D = i;
            }
#endif
            for (j = 0; j < 10; j++, p++) {
                if (p->active == 0 || p->unk3 == 0) {
                    memset(p, 0, sizeof(Obj110));
                } else {
                    t = p->unk3;
                    p->unk3 = p->unk4;
                    p->unk4 = t;
                    p->fn(p);
                }
            }
        }
    } else {
        p = D_00387670[1];
        for (i = 1; i < 3; i++) {
#ifdef VERSION_F2
            if (is_idle() == 1) {
                D_0048BF60.unk1D = i;
            }
#endif
            for (j = 0; j < 10; j++, p++) {
                if (p->active != 0 && p->fn != NULL && p->unk3 != 0) {
                    t = p->unk3;
                    p->unk3 = p->unk4;
                    p->unk4 = t;
                    p->fn(p);
                }
            }
        }
        unregister_two_callback_render_functions();
        memset(D_00387670, 0, sizeof(D_00387670));
    }
#ifdef VERSION_F2
    D_0048BF60.unk1D = savedPlayer;
#endif
}

/* Removes two drawing callbacks from the render list and clears their data. */
void unregister_two_callback_render_functions(void) {
    unregister_render_callback(func_00575030);
    unregister_render_callback(render_registered_timer_digits_or_pulsing_status_glyph_candidate);
    memset(D_00387650, 0, sizeof(D_00387650));
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Clears two bytes of the camera notification state. */
void reset_camera_notification_duration(void) {
    D_003AEF56[0] = 0;
    D_003AEF75[0] = 0;
}

/* Flips D_003AEF75 between 1 and 0; any other value becomes 3. */
void toggle_camera_override_mode_one_to_zero_other_modes_to_three_candidate(void) {
    if ((u8)D_003AEF75[0] == 1) {
        D_003AEF75[0] = 0;
    } else {
        D_003AEF75[0] = 3;
    }
}

/* Starts entry n with value v: marks it used and sets the state to 4. */
void publish_selected_notification_ID_duration_and_active_record_candidate(u8 n, u16 v) {
    D_003AEF56[0] = v;
    D_003AEF55[0] = n;
    D_003AEF75[0] = 4;
    D_003AEF84[n].used = 1;
}

/* Ends the current entry (D_003AEF55, 0xFF none): its state, its in-use mark and value cleared,
   then RoomCam_Choose. */
void clear_current_notification_and_refresh_camera_view_dispatch_candidate(void) {
    u8 n = D_003AEF55[0];

    if (n != 0xFF) {
        D_003AEF75[0] = 0;
        D_003AEF84[n].used = 0;
        D_003AEF55[0] = 0xFF;
        D_003AEF56[0] = 0;
        RoomCam_Choose();
    }
}

/* Sets the state (D_003AEF75) to s and clears D_003AEF52. */
void func_00590B40(s8 s) {
    D_003AEF75[0] = s;
    D_003AEF52[0] = 0;
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Clears a pool of 128 records and lists each one in its free table. */
void func_00590B60(void) {
    u8 i;

    memset(D_003B2290, 0, sizeof(D_003B2290));
    D_0023BD8C = 0;
    D_0023BD88 = 0x80;
    D_0023BD90 = 0;
    for (i = 0; i < 128; i++) {
        D_00386410[i] = &D_003B2290[i];
    }
}

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_48_f2.c. */
/* Resets the model slot table, its styles and the sixteen interaction records. */
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void) {
    Work470090 *w;
    s32 i;

    D_00470090.unk1C = 0;
    D_00470090.unk0 = 1;
    D_00470090.unk1 = 1;
    w = &D_00470090;
    D_00470090.unk2 = 4;
    for (i = 0; i < 8; i++) {
        w->unk6D35[i] = 0;
    }
    w->unk894 = -1;
    w->unk888 = 0;
    w->unk884 = 0;
    w->unk880 = 0;
    for (i = 0; i < 4; i++) {
        w->unk2C70[i] = 0;
    }
    for (i = 0; i < 128; i++) {
        w->unk2C80[i] = 0;
        w->unkB20[i] = w->unk4D30[i];
        w->unk920[i] = -1;
    }
    for (i = 0; i < 16; i++) {
        memset(D_00470090.unk4730[i], 0, 0x60);
    }
    D_0048BE14[0] = 0;
    D_0048BE14[1] = 0;
    D_0048BE14[2] = 0;
    D_0048BE14[3] = 0;
    D_0048AEAA[0] = 0;
    D_0048BF60.unk3A = 0;
    reset_camera_notification_duration();
}

/* Clears another pool of 64 records, lists each one in its free table and resets a counter. */
void func_005A9740(void) {
    u8 i;

    memset(D_003B8490, 0, sizeof(D_003B8490));
    D_0023BD9C = 0;
    D_0023BD98 = 0x40;
    D_0023BDA0 = 0;
    for (i = 0; i < 64; i++) {
        D_00386750[i] = &D_003B8490[i];
    }
    D_0023BE08 = 0;
}

/* Starts sound id of table (0, 1 or 2) for owner. */
void attach_contact_descriptor_from_three_banks_to_owner_packet(SndOwner *owner, s32 id, u8 table) {
    SndSlot *s;
    SndDef *d;

    if ((s = func_005A97C0(1)) != NULL) {
        if (owner->unk28 != NULL) {
            s->unk2C = owner->unk28;
        } else {
            s->unk2C = NULL;
        }
        s->owner = owner;
        switch (table) {
        case 0:
            d = &D_006E7C90[id];
            s->bank = &D_006EBFA0[d->bank];
            s->id = d->unk13;
            break;
        case 1:
            d = &D_006E0750[id];
            s->bank = &D_006E2090[d->bank];
            s->id = id;
            break;
        case 2:
            d = &D_006D6010[id];
            s->bank = &D_006D6120[d->bank];
            s->id = id;
            break;
        }
        s->on = 1;
        s->def = d;
        s->unkE = d->unk0;
        s->unkF = d->unk1;
        s->unk19 = d->unkC;
        s->unk1A = d->unkD;
        s->table = table;
        s->unk2B = 0;
        s->unk28 = 0;
        s->unk29 = 0;
    }
}
