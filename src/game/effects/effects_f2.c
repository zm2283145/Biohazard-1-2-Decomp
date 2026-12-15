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

/* match: declared with more arguments, as not_sorted_yet_5.c needs; this file keeps its own declaration. */
void flmatInit(f32 *m, ...);

s32 sample_child_transform_with_flags_and_actor_offsets_candidate(Obj250L *e, void *part, s32 id, s32 flags);

/* An effect's partIds and parts as one table. */
typedef struct {
    s16 ids[16];
    void *parts[16];
} EffectPartTab;

/* The floats at 0x208 of an effect. */
#define EFFECT_FLOATS(e) ((f32 *)(e)->unk208)
void func_0055FD20(Obj250L *e);
void func_00620530(Obj250L *e);
s32 query_grid_b_first_list_with_triangle_segment_hit_candidate(
    const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 unused4, s32 unused5, f32 *kind);

/* Runs an effect on a joint of its character for a frame: takes the joint's matrix (kind 3 only its place), samples
   every part's transform (unkF4 keeps the results) and moves unk10 up and unkE down by 2. Returns 1 when unkE runs out
   and starts again from 0x3B, 0 otherwise, and -1 while the effect is hidden. */
s32 sample_joint_effect_children_and_advance_two_step_render_counters(Obj250L *e) {
    f32 **nodes;
    f32 *node;
    EffectPartTab *tab;
    s32 i;

    if (e->unk1 == 0) {
        return -1;
    }
    nodes = (f32 **)((u8 *)((DrawObjFull *)e->target)->model + 0x820);
    if (e->unk4 != 3) {
        flmatCopy((f32 *)&e->unk50, nodes[e->unk5]);
    } else {
        flmatInit((f32 *)&e->unk50);
        node = nodes[e->unk5];
        *(Vec3 *)e->ofs = *(Vec3 *)&node[0xC];
    }
    tab = (EffectPartTab *)e->partIds;
    for (i = 0; i < e->nparts; i++) {
        e->unkF4[i] = sample_child_transform_with_flags_and_actor_offsets_candidate(e, tab->parts[i], tab->ids[i],
            e->unk23E);
    }
    e->unk10 += 2;
    e->unkE -= 2;
    if (e->unkE < 0) {
        e->unkE = 0x3B;
        e->unk10 = 0x1E;
        return 1;
    }
    return 0;
}

/* Counts down an effect's timer; below zero, shows the effect and runs its last step (2). */
void func_0055FCE0(Obj250L *e) {
    if (--e->unkC < 0) {
        e->unk8[0] = 2;
        e->unk1 = 1;
        func_0055FD20(e);
    }
}

/* Returns an effect to the pool. */
void func_00563710(Obj250L *e) {
    func_00620530(e);
}

/* Moves a drifting spark or fragment one frame (turning, moving and speeding up); after its life it fades out, and it
   ends when it has faded or hits the scene. */
void integrate_saved_origin_effect_and_delayed_fade_without_matrix_rebuild_candidate(ActorM *a) {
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
    if (query_grid_b_first_list_with_triangle_segment_hit_candidate(a->prevPos, a->pos, hit, normal, 0, 0, kind) != 0) {
        a->act[0] = 2;
        a->visible = 0;
    }
}

/* Sets a new effect's model (0x23A) and resets to 1 its three values at 0xB4, its colour, the floats at 0x220 and 0x224
   and the diagonal of its matrix. */
void func_00627AC0(Obj250L *e, s16 model) {
    e->unk23A = model;
    e->unkB4[2] = 1.0f;
    e->unkB4[1] = 1.0f;
    e->unkB4[0] = 1.0f;
    EFFECT_FLOATS(e)[3] = 1.0f;
    EFFECT_FLOATS(e)[2] = 1.0f;
    EFFECT_FLOATS(e)[1] = 1.0f;
    EFFECT_FLOATS(e)[0] = 1.0f;
    EFFECT_FLOATS(e)[7] = 1.0f;
    EFFECT_FLOATS(e)[6] = 1.0f;
    e->unk50.m[3][3] = 1.0f;
    e->unk50.m[2][2] = 1.0f;
    e->unk50.m[1][1] = 1.0f;
    e->unk50.m[0][0] = 1.0f;
}

/* match: optimization level 4, for the registers. */
#pragma push
#pragma optimization_level 4
/* Adds delta to every channel of an effect's parts and keeps each channel between 0 and 1. */
void add_delta_clamped_to_channels(RenderWork *job, f32 delta) {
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
