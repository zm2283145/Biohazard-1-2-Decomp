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
#include "effect_pool.h"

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
extern Obj250L *gRenderWorkTail[2];  /* each list's last */
extern Obj250L *gRenderWorkHead[2];  /* each list's first */
extern u8 D_00363950[];
extern u8 Effect_DrawQueuedPart[];

void *memset(void *p, s32 c, u32 n);
s16 Effect_FindModelIndex();     /* match: s32, because callers extend their s16 id for the call */
#ifdef VERSION_F2   /* File 2 has its own, which also sets the matrix */
#define Effect_ResetScaleAndColour func_00627AC0
#else
#endif
EffectPart *Effect_TakePart(void);
void Effect_FreePart(EffectPart *e);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
void Effect_UpdateStandard(Obj250L *p);

/* A free effect in list (where: 0 first, 1 last, 2 after at, 3 before at).
   Both games. */
Obj250L *Effect_Alloc(Obj250L *at, u8 list, s8 where) {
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
            Effect_LinkAtHead(p, list);
            break;
        case 1:
            Effect_LinkAtTail(p, list);
            break;
        case 2:
            Effect_LinkAfter(at, p, list);
            break;
        case 3:
            Effect_LinkBefore(at, p, list);
            break;
        }
    }
    return p;
}

#pragma push
#pragma optimization_level 4

/* Puts p first in list.
   match: optimization level 4; at the file's -O3 this and the next function are 2 instructions longer.
   Both games. */
void Effect_LinkAtHead(Obj250L *p, u8 list) {
    if (gRenderWorkHead[list] == NULL && gRenderWorkTail[list] == NULL) {
        gRenderWorkTail[list] = p;
        gRenderWorkHead[list] = p;
        return;
    }
    p->prev = NULL;
    p->next = gRenderWorkHead[list];
    gRenderWorkHead[list]->prev = p;
    gRenderWorkHead[list] = p;
}

#pragma pop

#pragma push
#pragma optimization_level 4

/* Puts p last in list. match: level 4, as above.
   Both games. */
void Effect_LinkAtTail(Obj250L *p, u8 list) {
    if (gRenderWorkHead[list] == NULL && gRenderWorkTail[list] == NULL) {
        gRenderWorkTail[list] = p;
        gRenderWorkHead[list] = p;
        return;
    }
    p->next = NULL;
    p->prev = gRenderWorkTail[list];
    gRenderWorkTail[list]->next = p;
    gRenderWorkTail[list] = p;
}

#pragma pop

/* Puts p before at in list.
   Both games. */
void Effect_LinkBefore(Obj250L *at, Obj250L *p, u8 list) {
    if (at->prev == NULL) {
        p->prev = NULL;
        p->next = at;
        at->prev = p;
        gRenderWorkHead[list] = p;
    } else {
        p->prev = at->prev;
        p->next = at;
        at->prev->next = p;
        at->prev = p;
    }
}

/* Puts p after at in list.
   Both games. */
void Effect_LinkAfter(Obj250L *at, Obj250L *p, u8 list) {
    if (at->next == NULL) {
        p->next = NULL;
        p->prev = at;
        at->next = p;
        gRenderWorkTail[list] = p;
    } else {
        p->prev = at;
        p->next = at->next;
        at->next->prev = p;
        at->next = p;
    }
}

/* A new effect of model id (none when it isn't loaded).
   Both games. */
Obj250L *Effect_AllocForId(s16 id) {
    Obj250L *p;
    s16 k = Effect_FindModelIndex(id);

    if (k != -1) {
        if ((p = Effect_Alloc(NULL, 0, 1)) != NULL) {
            Effect_ResetScaleAndColour(p, k);
        }
        return p;
    }
    return NULL;
}

/* Starts effect p from its definition: makes a part for each one it lists, as long as parts are free; the parts
   its mask leaves out get flag 0x800.
   Both games. */
void Effect_InitParts(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask) {
    EffectPartTab *tab = (EffectPartTab *)p->partIds;
    EffectPart *e;
    s32 i;

    p->active = 1;
    p->timer0 = 0;
    p->unk240 = p->timer1 = def->unk12;
    p->timer2 = 0;
    p->timer3 = 0;
    p->nparts = 0;
    p->unk1FF = 1;
    p->unk1F4 = D_00363950;
    p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
    for (i = 0; i < def->nparts; i++, parts++) {
        if ((e = Effect_TakePart()) != NULL) {
            e->owner = p;
            e->unk2 = Effect_FindModelIndex(parts->unk4);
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

/* Frees effect p's parts.
   Both games. */
void Effect_ReleaseParts(Obj250L *p) {
    EffectPartTab *tab = (EffectPartTab *)p->partIds;
    s32 i;

    for (i = 0; i < p->nparts; i++) {
        Effect_FreePart(tab->parts[i]);
    }
}

#pragma push
#pragma opt_common_subs off

/* NOT USED BY FILE 2: its own is in game/effects/pool/pool_f2.c. */
/* Moves part e of effect o by s toward the camera, and keeps the result as where the effect is drawn. match:
   common-subexpression removal off, so field addresses are not kept in saved registers.
   File 1 only. */
void Effect_PushPartTowardCamera(Obj250L *o, EffectPart *e, f32 s) {
    f32 dir[4];

    PointToPoint(dir, gCameraPos, e->pos);
    Vec3_AddScaledDirection(s, dir, e->pos, o->unk1E4);
    e->pos[0] = o->unk1E4[0];
    e->pos[1] = o->unk1E4[1];
    e->pos[2] = o->unk1E4[2];
}

#pragma pop

/* NOT USED BY FILE 2: its own is in game/effects/pool/pool_create_child_f2.c. */
/* A new effect id (variant) with flags and update, at ofs (from m when given: the effect keeps
   a copy of it); mask says which of its parts show.
   File 1 only. */
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id,
    s32 variant, s32 flags, void *update) {
    void *def[2];
    EffectDef *d;
    EffectPartDef *parts;
    Obj250L *p;

    if ((p = Effect_AllocForId(id)) != NULL) {
        Effect_SelectVariant(p, id, variant);
        Effect_FindDefinition((s32)p, def, (u16)p->unk206);
        d = def[0];
        parts = def[1];
        p->update = update;
        p->unk4 = 0;
        p->draw = Effect_DrawQueuedPart;
        p->ofs[0] = ofs[0];
        p->ofs[1] = ofs[1];
        p->ofs[2] = ofs[2];
        p->mtx = NULL;
        if (m != NULL) {
            flmatCopy(&p->mtxCopy, m);
            p->mtx = &p->mtxCopy;
        }
        p->flags = flags | 0xA000;
        Effect_InitParts(p, d, parts, mask);
    }
    return p;
}

/* Spawns an effect with the standard sampled update as its update function.
   Both games. */
Obj250L *Effect_SpawnStandard(Mat44 *m, f32 *ofs, s32 mask, s16 id,
    s32 variant, s32 flags) {
    return Effect_Spawn(m, ofs, mask, id, variant, flags,
        Effect_UpdateStandard);
}

/* Runs the update of every effect in list.
   Both games. */
void Effect_UpdateList(u8 list) {
    Obj250L *p;

    for (p = gRenderWorkHead[list]; p != NULL; p = p->next) {
        ((void (*)(Obj250L *))p->update)(p);
    }
}

/* Takes a free effect part from the pool of 256; NULL when none is free.
   Both games. */
EffectPart *Effect_TakePart(void) {
    EffectPartSlot *p;
    s32 i;

    if (D_0023BDBC == 0) {
        return NULL;
    }
#ifdef VERSION_F2
    p = FIELD(&gOptions, EffectPartSlot *, 0x90);
#else
    p = (EffectPartSlot *)gOptions.unk84;
#endif
    for (i = 0; i < 256; i++, p++) {
        if (p->used == 0) {
            p->used = 1;
            D_0023BDBC--;
            return (EffectPart *)p;
        }
    }
    return NULL;
}

/* A new effect in list `list`, drawn by the standard effect drawer, with update, b and owner.
   Both games. */
void Effect_SpawnWithOwner(void *owner, void *update, s32 b, u8 list) {
    Obj250L *e = Effect_Alloc(NULL, list, 1);

    if (e != NULL) {
        e->active = 1;
        e->update = update;
        e->unk4 = b;
        e->draw = D_00341EB0;
        FIELD(e, void *, 0x28) = owner;
    }
}
