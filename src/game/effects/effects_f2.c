/* FILE 2 ONLY | game > effects > effects_f2.c */
/* Effects: the effect on a joint, a drifting spark or fragment, and setting up and fading their parts. */

#include "effect.h"
#include "thing.h"
#include "common.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "talkcond.h"
#include "job.h"
#include "gamem.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "gamecond.h"
#include "rwork.h"
#include "effect_pool.h"

/* match: declared with more arguments, as collision_and_npc_movement.c needs; this file keeps its own declaration. */
void flmatInit(void *lpmat);

s32 Eff_SampleChildTrack(Obj250L *e, void *part, s32 id, s32 flags);

/* An effect's partIds and parts as one table. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} EffectPartTab;

/* The floats at 0x208 of an effect. */
#define EFFECT_FLOATS(e) ((f32 *)(e)->unk208)
s32 Effect_Free(Obj250L *p);
s32 Grid_FirstTriangleHit(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 unused4, s32 unused5, f32 *kind);

/* Updates an effect on a joint of its character for one frame: takes the joint's matrix (for kind 3 only its
   position), samples every part's transform and ages it by 2; returns 1 when its time runs out and it starts
   again, 0 otherwise, and -1 while it is hidden.
   File 2 only. */
s32 Effect_UpdateOnJoint(Obj250L *e) {
    f32 **nodes;
    f32 *node;
    EffectPartTab *tab;
    s32 i;

    if (e->visible == 0) {
        return -1;
    }
    nodes = (f32 **)((u8 *)((DrawObjFull *)e->target)->model + 0x820);
    if (e->unk4 != 3) {
        flmatCopy((f32 *)&e->mtxCopy, nodes[e->unk5]);
    } else {
        flmatInit((f32 *)&e->mtxCopy);
        node = nodes[e->unk5];
        *(Vec3 *)e->ofs = *(Vec3 *)&node[0xC];
    }
    tab = (EffectPartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        e->unkF4[i] = Eff_SampleChildTrack(e, tab->parts[i], tab->ids[i],
            e->unk23E);
    }
    e->timer2 += 2;
    e->timer1 -= 2;
    if (e->timer1 < 0) {
        e->timer1 = 0x3B;
        e->timer2 = 0x1E;
        return 1;
    }
    return 0;
}

/* Counts down an effect's timer; below zero, shows the effect and runs its last step (2).
   File 2 only. */
void Effect_WaitThenFall(Obj250L *e) {
    if (--e->timer0 < 0) {
        e->act[0] = 2;
        e->visible = 1;
        Effect_UpdateFalling(e);
    }
}

/* Returns an effect to the pool.
   File 2 only. */
void Effect_ReturnToPool(Obj250L *e) {
    Effect_Free(e);
}

/* Moves a drifting spark or fragment one frame (turning, moving and speeding up); after its life it fades out, and it
   ends when it has faded or hits the scene.
   File 2 only. */
void Effect_UpdateDriftingFragment(ActorM *a) {
    f32 normal[4];
    f32 hit[3];
    f32 kind[1];

    a->rot[0] += a->rotVel[0];
    a->rot[1] += a->rotVel[1];
    a->rot[2] += a->rotVel[2];
    *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
    a->pos[0] += a->vel[0];
    a->pos[1] += a->vel[1];
    a->pos[2] += a->vel[2];
    a->vel[0] += a->accel[0];
    a->vel[1] += a->accel[1];
    a->vel[2] += a->accel[2];
    if (--a->unkC < 0) {
        a->unk214 -= a->unkF0;
        if (a->unk214 < 0.0f) {
            a->unk214 = 0.0f;
            a->act[0] = 2;
            a->visible = 0;
        }
    }
    if (Grid_FirstTriangleHit(a->prevPos, a->pos, hit, normal, 0, 0, kind) != 0) {
        a->act[0] = 2;
        a->visible = 0;
    }
}

/* Sets a new effect's model and resets its three scale values, its colour, its two float parameters and the
   diagonal of its matrix to 1.
   File 2 only. */
void func_00627AC0(Obj250L *e, s16 model) {
    e->unk23A = model;
    e->velocity[2] = 1.0f;
    e->velocity[1] = 1.0f;
    e->velocity[0] = 1.0f;
    EFFECT_FLOATS(e)[3] = 1.0f;
    EFFECT_FLOATS(e)[2] = 1.0f;
    EFFECT_FLOATS(e)[1] = 1.0f;
    EFFECT_FLOATS(e)[0] = 1.0f;
    EFFECT_FLOATS(e)[7] = 1.0f;
    EFFECT_FLOATS(e)[6] = 1.0f;
    e->mtxCopy.m[3][3] = 1.0f;
    e->mtxCopy.m[2][2] = 1.0f;
    e->mtxCopy.m[1][1] = 1.0f;
    e->mtxCopy.m[0][0] = 1.0f;
}

/* match: optimization level 4, for the registers. */
#pragma push
#pragma optimization_level 4
/* Adds delta to every channel of an effect's parts and keeps each channel between 0 and 1.
   File 2 only. */
void Effect_AdjustPartFade(RenderWork *job, f32 delta) {
    s16 idx;
    RenderChild **list = job->list;
    RenderChild *child;
    BankData *bank;
    s32 i;
    u32 j;
    f32 v;

    for (i = 0; i < job->count; i++) {
        child = list[i + 8];
        bank = job->unk1F4->data;
        idx = bank->map[child->unk2][child->unk1];
        for (j = 0; j < bank->entries[idx].count; j++) {
            v = child->scalar[j] + delta;
            child->scalar[j] = v;
            if (v < 0.0f) {
                child->scalar[j] = 0.0f;
            } else if (!(v <= 1.0f)) {
                child->scalar[j] = 1.0f;
            }
        }
    }
}
#pragma pop

typedef struct {
    u8 pad0[1];
    s8 visible;         /* 0x01 */
    u8 pad2[6];
    s8 act[2];          /* 0x08 */
    u8 padA[2];
    s16 timer0;         /* 0x0C */
    u8 padE[0x28 - 0xE];
    u8 *owner;          /* 0x28: the actor whose turn it takes (its matrix at 0x50), or none */
    u8 pad2C[0x38 - 0x2C];
    Vec3 pos;           /* 0x38 */
    Vec3 prev;          /* 0x44 */
    u8 pad50[0x98 - 0x50];
    s16 spin1;          /* 0x98 */
    s16 spin0;          /* 0x9A */
    u8 pad9C[0xC0 - 0x9C];
    Vec3 vel;           /* 0xC0 */
    f32 unkCC;          /* 0xCC */
    f32 unkD0;          /* 0xD0 */
    f32 unkD4;          /* 0xD4 */
    Vec3 start;         /* 0xD8 */
    u8 padE4[0xF0 - 0xE4];
    f32 unkF0;          /* 0xF0 */
} SparkFxF2;
extern f32 D_00239D7C;
extern f32 D_002491C0;
extern void (*jtbl_007179C8[])(Obj250L *);
extern void (*jtbl_00717CE8[])(Obj250L *);

extern f32 D_00239D20;
void flmatCopy33(void *lpdst, const void *lpsrc);
void flvecApplyMat33(void *out, void *v, void *m);

/* Runs the effect's step from jtbl_007179C8: func_0055FC60, Effect_WaitThenFall, Effect_UpdateFalling.
   File 2 only. */
void func_0055FC40(Obj250L *e) {
    jtbl_007179C8[e->act[0]](e);
}

/* Step 0: goes to step 1 hidden; with a count in byte 5, shrinks its scale by a fifth for each and sets bit 0x100 of
   0x23E.
   File 2 only. */
void func_0055FC60(Obj250L *e) {
    e->act[0] = 1;
    e->act[1] = 0;
    e->act[2] = 0;
    e->visible = 0;
    if (e->unk5 != 0) {
        e->scale = 1.0f - D_00239D7C * (f32)(u32)e->unk5;
        e->unk23E |= 0x100;
    }
}

/* Runs the spark's step from jtbl_00717CE8: func_00563740, Effect_UpdateDriftingFragment, Effect_Release.
   File 2 only. */
void func_00563720(Obj250L *e) {
    jtbl_00717CE8[e->act[0]](e);
}

/* Starts a drifting spark, as File 1's Effect_InitSpark: shown at its start with two random spins, for 5 frames
   before it fades. With an owner, its drift (backwards and up, a little at random) is turned by the owner's matrix;
   without one it drifts sideways at random and up.
   File 2 only. */
void func_00563740(SparkFxF2 *p) {
    f32 m[16];
    Vec3 v;
    u8 *owner;

    p->visible = 1;
    p->act[0] = 1;
    p->act[1] = 0;
    p->pos = p->start;
    p->prev = p->pos;
    p->spin0 = random_number(1) & 0x7FFF;
    p->spin1 = random_number(1) & 0x7FFF;
    owner = p->owner;
    if (owner != NULL) {
        flmatInit(m);
        flmatCopy33(m, owner + 0x50);
        v.x = -((f32)(random_number(1) & 0xF) / 10.0f) - 4.5f;
        v.y = 5.0f;
        v.z = -((f32)(random_number(1) & 0xF) / 10.0f) - 4.5f;
        flvecApplyMat33(&p->vel, &v, m);
    } else {
        p->vel.x = (f32)(random_number(1) & 7) - 3.5f;
        p->vel.y = 5.0f;
        p->vel.z = 0.0f;
    }
    p->unkCC = 0.0f;
    p->unkD0 = D_00239D20;
    p->unkD4 = 0.0f;
    p->timer0 = 5;
    p->unkF0 = D_002491C0;
}

void Effect_Release();

void (*jtbl_00717CE8[3])(Obj250L *) = {
    (void (*)(Obj250L *))func_00563740, (void (*)(Obj250L *))Effect_UpdateDriftingFragment,
    (void (*)(Obj250L *))Effect_Release,
};
