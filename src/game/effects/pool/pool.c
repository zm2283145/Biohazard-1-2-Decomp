// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > effects > pool > pool.c */
/* The pool of effects: its two lists, taking an effect from it and starting one from its definition. */

#include "common.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "vu0.h"

#ifdef VERSION_F2   /* File 2 names the things' draw function by its code address */
void func_00341EB0(DrawObjFull *obj);
#define D_00341EB0 func_00341EB0
#endif

typedef struct {
    u8 unk0[4];
    u8 unk4;            /* 0x4 */
    u8 unk5;            /* 0x5 */
    u8 unk6;            /* 0x6 */
    u8 unk7;
} EffectPartDef;        /* 0x8 */

typedef struct {
    u8 unk0[0xC];
    u16 nparts;         /* 0xC */
    u8 unkE[4];
    s16 unk12;          /* 0x12 */
} EffectDef;

typedef struct {
    u8 unk0;
    u8 unk1;            /* 0x1 */
    s16 unk2;           /* 0x2 */
    s32 unk4;           /* 0x4 */
    void *owner;        /* 0x8 */
    f32 colour[4];      /* 0x0C: its effect's */
    u8 unk1C[0x24 - 0x1C];
    f32 pos[3];         /* 0x24 */
} EffectPart;

/* partIds and parts as one table (the original walks both from one base register). */
typedef struct {
    s16 ids[16];
    EffectPart *parts[16];
} EffectPartTab;

/* An effect part as its pool holds it (EffectPart is its start). */
typedef struct {
    s8 used;
    u8 unk1[0x6F];
} EffectPartSlot;

extern Obj250L *D_0023BDC8;     /* the free list */
extern Obj250L *D_0023BDC4;
extern Obj250L *D_0023BDD0[2];  /* each list's last */
extern Obj250L *D_0023BDD8[2];  /* each list's first */
extern u8 D_00363950[];
extern u8 D_00343030[];

void *memset(void *p, s32 c, u32 n);
void append_render_work_to_bank_tail(Obj250L *p, u8 list);
void prepend_render_work_to_bank_head(Obj250L *p, u8 list);
void insert_render_work_before_anchor(Obj250L *at, Obj250L *p, u8 list);
void insert_render_work_after_anchor(Obj250L *at, Obj250L *p, u8 list);
s16 func_003426E0(s32 id);     /* match: s32, because callers extend their s16 id for the call */
#ifdef VERSION_F2   /* File 2 has its own, which also sets the matrix */
void func_00627AC0(Obj250L *p, s16 model);
#define initialize_render_work_resource_and_unit_parameters func_00627AC0
#else
void initialize_render_work_resource_and_unit_parameters(Obj250L *p, s16 model);
#endif
EffectPart *func_00620610(void);
void func_00620670(EffectPart *e);
void func_00340410(f32 *out, const f32 *a, const f32 *b);
void resolve_global_scene_track_header_and_relative_group_pointer(s32 unused, void **out, s32 n);
void select_render_work_resource_variant_candidate(Obj250L *p, u16 id, s16 variant);
void update_sampled_effect(Obj250L *p);

/* A free effect in list (where: 0 first, 1 last, 2 after at, 3 before at). */
Obj250L *func_00620280(Obj250L *at, u8 list, s8 where) {
    Obj250L *p = NULL;

    if (D_0023BDC0 != 0) {
        p = D_0023BDC8;
        D_0023BDC8 = p->prev;
        if (--D_0023BDC0 == 0) {
            D_0023BDC4 = NULL;
        }
        memset(p, 0, sizeof(Obj250L));
        p->unk6 = D_0023BDCC[list];
        p->unk2 = list + 6;
        p->list = list;
        D_0023BDCC[list]++;
        switch (where) {
        case 0:
            append_render_work_to_bank_tail(p, list);
            break;
        case 1:
            prepend_render_work_to_bank_head(p, list);
            break;
        case 2:
            insert_render_work_before_anchor(at, p, list);
            break;
        case 3:
            insert_render_work_after_anchor(at, p, list);
            break;
        }
    }
    return p;
}

#pragma push
#pragma optimization_level 4

/* Puts p first in list.
   match: optimization level 4; at the file's -O3 this and the next function are 2 instructions longer. */
void append_render_work_to_bank_tail(Obj250L *p, u8 list) {
    if (D_0023BDD8[list] == NULL && D_0023BDD0[list] == NULL) {
        D_0023BDD0[list] = p;
        D_0023BDD8[list] = p;
        return;
    }
    p->prev = NULL;
    p->next = D_0023BDD8[list];
    D_0023BDD8[list]->prev = p;
    D_0023BDD8[list] = p;
}

#pragma pop

#pragma push
#pragma optimization_level 4

/* Puts p last in list. match: level 4, as above. */
void prepend_render_work_to_bank_head(Obj250L *p, u8 list) {
    if (D_0023BDD8[list] == NULL && D_0023BDD0[list] == NULL) {
        D_0023BDD0[list] = p;
        D_0023BDD8[list] = p;
        return;
    }
    p->next = NULL;
    p->prev = D_0023BDD0[list];
    D_0023BDD0[list]->next = p;
    D_0023BDD0[list] = p;
}

#pragma pop

/* Puts p before at in list. */
void insert_render_work_after_anchor(Obj250L *at, Obj250L *p, u8 list) {
    if (at->prev == NULL) {
        p->prev = NULL;
        p->next = at;
        at->prev = p;
        D_0023BDD8[list] = p;
    } else {
        p->prev = at->prev;
        p->next = at;
        at->prev->next = p;
        at->prev = p;
    }
}

/* Puts p after at in list. */
void insert_render_work_before_anchor(Obj250L *at, Obj250L *p, u8 list) {
    if (at->next == NULL) {
        p->next = NULL;
        p->prev = at;
        at->next = p;
        D_0023BDD0[list] = p;
    } else {
        p->prev = at;
        p->next = at->next;
        at->next->prev = p;
        at->next = p;
    }
}

/* A new effect of model id (none when it isn't loaded). */
Obj250L *create_render_work_for_resolved_resource_candidate(s16 id) {
    Obj250L *p;
    s16 k = func_003426E0(id);

    if (k != -1) {
        if ((p = func_00620280(NULL, 0, 1)) != NULL) {
            initialize_render_work_resource_and_unit_parameters(p, k);
        }
        return p;
    }
    return NULL;
}

/* Starts effect p from its definition: makes a part for each one it lists, as long as parts are free; the ones mask
   leaves out get flag 0x800. */
void initialize_render_work_child_matrix_records_candidate(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask) {
    EffectPartTab *tab = (EffectPartTab *)p->partIds;
    EffectPart *e;
    s32 i;

    p->unk0 = 1;
    p->unkC = 0;
    p->unk240 = p->unkE = def->unk12;
    p->unk10 = 0;
    p->unk12 = 0;
    p->nparts = 0;
    p->unk1FF = 1;
    p->unk1F4 = D_00363950;
    p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
    for (i = 0; i < def->nparts; i++, parts++) {
        if ((e = func_00620610()) != NULL) {
            e->owner = p;
            e->unk2 = func_003426E0(parts->unk4);
            e->unk1 = parts->unk5;
            e->unk4 = p->flags;
            if (!(mask & (1 << i))) {
                e->unk4 |= 0x800;
            }
            tab->ids[i] = parts->unk6;
            p->nparts++;
        } else {
            tab->ids[i] = -1;
        }
        tab->parts[i] = e;
    }
}

/* Frees effect p's parts. */
void release_render_work_child_matrix_records_candidate(Obj250L *p) {
    EffectPartTab *tab = (EffectPartTab *)p->partIds;
    s32 i;

    for (i = 0; i < p->nparts; i++) {
        func_00620670(tab->parts[i]);
    }
}

#pragma push
#pragma opt_common_subs off

/* NOT USED BY FILE 2: its own is in game/effects/pool/pool_f2.c. */
/* Moves part e of effect o by s toward the camera, and keeps the result as where the effect is drawn (unk1E4).
   match: common-subexpression removal off, so field addresses are not kept in saved registers. */
void adjust_child_position_relative_to_camera_candidate(Obj250L *o, EffectPart *e, f32 s) {
    f32 dir[4];

    func_00340410(dir, D_00306338, e->pos);
    func_00340FC0(s, dir, e->pos, o->unk1E4);
    e->pos[0] = o->unk1E4[0];
    e->pos[1] = o->unk1E4[1];
    e->pos[2] = o->unk1E4[2];
}

#pragma pop

/* NOT USED BY FILE 2: its own is in game/effects/pool/pool_4_f2.c. */
/* A new effect id (variant) with flags and update, at ofs (from m when given: the effect keeps
   a copy of it); mask says which of its parts show. */
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id,
    s32 variant, s32 flags, void *update) {
    void *def[2];
    EffectDef *d;
    EffectPartDef *parts;
    Obj250L *p;

    if ((p = create_render_work_for_resolved_resource_candidate(id)) != NULL) {
        select_render_work_resource_variant_candidate(p, id, variant);
        resolve_global_scene_track_header_and_relative_group_pointer((s32)p, def, (u16)p->unk206);
        d = def[0];
        parts = def[1];
        p->update = update;
        p->unk4 = 0;
        p->draw = D_00343030;
        p->ofs[0] = ofs[0];
        p->ofs[1] = ofs[1];
        p->ofs[2] = ofs[2];
        p->mtx = NULL;
        if (m != NULL) {
            flmatCopy(&p->unk50, m);
            p->mtx = &p->unk50;
        }
        p->flags = flags | 0xA000;
        initialize_render_work_child_matrix_records_candidate(p, d, parts, mask);
    }
    return p;
}

/* create_child_render_work_and_optional_parent_matrix_candidate with update_sampled_effect as the update. */
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s16 id,
    s32 variant, s32 flags) {
    return create_child_render_work_and_optional_parent_matrix_candidate(m, ofs, mask, id, variant, flags,
        update_sampled_effect);
}

/* Runs the update of every effect in list. */
void func_006206F0(u8 list) {
    Obj250L *p;

    for (p = D_0023BDD8[list]; p != NULL; p = p->next) {
        ((void (*)(Obj250L *))p->update)(p);
    }
}

/* Takes a free effect part (of the 0x100 at D_00306590.unk84); NULL when none is free. */
EffectPart *func_00620610(void) {
    EffectPartSlot *p;
    s32 i;

    if (D_0023BDBC == 0) {
        return NULL;
    }
#ifdef VERSION_F2
    for (p = FIELD(&D_00306590, EffectPartSlot *, 0x90), i = 0; i < 256; i++, p++) {
#else
    for (p = (EffectPartSlot *)D_00306590.unk84, i = 0; i < 256; i++, p++) {
#endif
        if (p->used == 0) {
            p->used = 1;
            D_0023BDBC--;
            return (EffectPart *)p;
        }
    }
    return NULL;
}

/* A new effect in list `list` drawn by D_00341EB0, with update, b and owner. */
void create_render_work_with_callback_and_owner_candidate(void *owner, void *update, s32 b, u8 list) {
    Obj250L *e = func_00620280(NULL, list, 1);

    if (e != NULL) {
        e->unk0 = 1;
        e->update = update;
        e->unk4 = b;
        e->draw = D_00341EB0;
        FIELD(e, void *, 0x28) = owner;
    }
}
