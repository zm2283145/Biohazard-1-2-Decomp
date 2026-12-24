/* BOTH GAMES | game > player > player_29.c */
/* GAME.BIN: File 1's seven copies of one function: each runs Effect_ReleaseParts
   (effects.c)
   and then Effect_Free (pools.c) on the object given, the shape of a matched decomp.me scratch
   (decomp.me/scratch/27Fn0). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "vu0.h"

typedef struct Obj250L Obj250L;
#include "effect.h"
#include "effect.h"
s32 Effect_Free(Obj250L *p);

#include "game.h"
#include "item.h"
#include "message.h"

/* A motion variant table: a base index, a variant count, the entries, and a per-id start index. */
typedef struct {
    u8 base;                /* 0x00 */
    u8 count;               /* 0x01 */
    u8 pad2[2];
    u16 entry[0x7D0];       /* 0x04 */
    u16 start[0x8000];      /* 0xFA4 */
} MotionVariantTable;
/* Returns the first nonzero entry of an actor's motion variant list, or the entry read last.
   File 1 only. */
#ifdef NON_MATCHING   /* 3 words: one mult runs on the other pipeline and one add has its operands swapped */
#ifdef VERSION_F1
u16 lookup_first_nonzero_actor_motion_variant_descriptor_entry_candidate(u8 *actor, MotionVariantTable *t, u16 id) {
    u8 i;
    u8 n;
    s32 k;
    u16 v;
    u16 *start;

    switch (actor[2]) {
    case 0:
    case 1:
        n = t->count;
        if (n != 1 && t->base == 0) {
            start = &t->start[id & 0x7FFF];
            for (i = 0; i < n; i++) {
                v = t->entry[i + *start];
                if (v != 0) {
                    break;
                }
            }
        } else {
            v = t->entry[(id / 100) * 200 + (id % 100) * n - t->base];
        }
        break;
    default:
        n = t->count;
        k = id % 100;
        k = (id / 100) * 200 + k * n;
        for (i = 0; i < n; i++) {
            v = t->entry[(i - t->base) + k];
            if (v != 0) {
                break;
            }
        }
        break;
    }
    return v;
}
#endif
#endif

/* The scalar this update ramps, and the texture sheet it steps. */
typedef struct {
    u8 pad0[0x214];
    f32 ramp;           /* 0x214 */
} RampFx;

typedef struct {
    u8 pad0[0x10];
    s8 cols;            /* 0x10 */
    s8 rows;            /* 0x11 */
    s16 delay;          /* 0x12 */
    s16 interval;       /* 0x14 */
} SheetGrid;

extern u8 D_23A7FB[4];
void advance_uv_grid(void *owner, void *grid);
void initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(Obj250L *p, void *scratch);

#ifdef VERSION_F1
/* Update of a delayed effect: a scalar ramps from 0 to 1 over 60 frames after a variant-set delay, while a 2 by 4 texture sheet steps. Stage 2 ends the effect.
   File 1 only. */
void apply_variant_delayed_render_scalar_ramp_and_two_by_four_uv_sequence(Obj250L *p, SheetGrid *g) {
    s16 age;
    s16 life;

    switch (p->act[0]) {
    case 0:
        initialize_parentless_follow_work_render_fields_and_clear_twenty_two_byte_scratch(p, g);
        p->flags |= 0x240;
        p->timer1 = p->unk4 * 200;
        g->cols = 2;
        g->rows = 4;
        g->interval = 2;
        g->delay = D_23A7FB[p->unk4];
    case 1:
        life = p->timer1;
        age = p->timer0;
        if (age <= life - 1) {
            ((RampFx *)p)->ramp = 0.0f;
        } else if (age <= life + 0x3C) {
            ((RampFx *)p)->ramp = 256.0f * (f32)(age - life) / 60.0f / 256.0f;
        } else {
            ((RampFx *)p)->ramp = 1.0f;
        }
        if (p->timer0 < 0x4B1) {
            p->timer0++;
        }
        advance_uv_grid(p, g);
        break;
    case 2:
        p->act[0]++;
        p->visible = 0;
        break;
    case 3:
    default:
        Effect_Free(p);
        break;
    }
}
#endif
#include "item.h"
#include "model.h"
#include "motionm.h"

typedef struct {
    u8 pad0[5];
    u8 phase;           /* 0x005 */
    u8 pad6[0x18 - 6];
    s16 rot[3];         /* 0x018 */
    u8 pad1E[2];
    f32 pos[3];         /* 0x020 */
    u8 pad2C[4];
    f32 mtx[16];        /* 0x030 */
    s32 **model[1];     /* 0x070 */
    u8 pad74[CHR(0x1150) - CHR(0x74)];
    u8 track[0x2C];     /* 0x1150 */
    u32 motion;         /* 0x117C */
    u8 pad1180[0x118C - 0x1180];
    u32 flags;          /* 0x118C */
} TimelineObj;

extern u16 D_48C074[];
void initialize_scalar_frame_record_bind(f32 frame, s32 *model, void *track, u16 id, u32 sub);
s8 tick_track_frame(f32 step, s32 *model, void *track);
void Npc_EvalTimelinePose(TimelineObj *o);
void add_matrix_translation_xyz(f32 x, f32 y, f32 z, f32 *m);
void flCalcTransSI();

/* match: reading the bank's model through this accessor gives the original's registers
   File 1 only. */
static inline s32 *Model(s32 **bank) {
    return *bank;
}

/* Starts the requested motion on its timeline, updates the pose and rebuilds the model's node matrices.
   File 2 builds on a copy of the matrix rather than in place.
   Both games. */
void bind_requested_timeline_motion_update_pose_and_rebuild_model_node_tree(TimelineObj *o) {
    s32 ***mp = o->model;
#ifdef VERSION_F2
    f32 mtx[16]; /* File 2 builds on a copy of the matrix */
#else
#define mtx o->mtx /* File 1 builds in place */
#endif

    if (o->flags & 1) {
        u32 m = o->motion;

        initialize_scalar_frame_record_bind(0.0f, Model(*mp), o->track, D_48C074[(m / 100) * 200 + m % 100], m % 100);
        o->phase = 0;
    }
    o->flags ^= 2;
    Npc_EvalTimelinePose(o);
#ifdef VERSION_F2
    flmatCopy(mtx, o->mtx);
#else
    flmatInit(mtx);
#endif
    Mtx_RotAngles(o->rot[0], o->rot[1], o->rot[2], mtx);
    add_matrix_translation_xyz(o->pos[0], o->pos[1], o->pos[2], mtx);
    if (o->flags & 4) {
        o->flags ^= 4;
    }
    switch (o->phase) {
    case 0:
        if (o->flags & 1) {
            o->flags ^= 1;
            o->phase = 1;
        }
        break;
    case 1:
        if (tick_track_frame(0.5f, Model(*mp), o->track) == 1) {
            o->phase = 0;
        }
        break;
    }
    flCalcTransSI(Model(*mp), mtx);
}
#undef mtx

typedef struct {
    u16 unk0;
    u16 startFrame;     /* 0x02 */
    Vec3 p0;            /* 0x04 */
    s16 deg0[3];        /* 0x10 */
    s16 pad16;
    Vec3 p1;            /* 0x18 */
    u16 pad24;
    u16 endFrame;       /* 0x26 */
    Vec3 p2;            /* 0x28 */
    s16 deg1[3];        /* 0x34 */
} TimelinePoseKey;

typedef struct {
    u8 pad0[0x18];
    u16 rot[3];             /* 0x18 */
    u16 pad1E;
    Vec3 pos;               /* 0x20 */
    u8 pad2C[0x1178 - 0x2C];
    TimelinePoseKey *key;   /* 0x1178 */
} TimelineActor;

void bezier_point_xyz(f32 *p0, f32 *p1, f32 *p2, f32 *out, f32 t);

/* Evaluates an actor's timeline pose from its keyframe (single key when endFrame is 0xFFFF, else quadratic Bezier
   position and linear degree-to-angle interpolation).
   Both games. */
void Npc_EvalTimelinePose(TimelineObj *o0) {
    TimelineActor *o = (TimelineActor *)o0;
    TimelinePoseKey *k;
    u16 end;
    f32 t;

    k = o->key;
    if (k == NULL) {
        return;
    }
    end = k->endFrame;
    if (end == 0xFFFF) {
        o->pos = k->p0;
        o->rot[0] = (u32)(0.5f + (65536.0f * (f32)k->deg0[0]) / 360.0f);
        o->rot[1] = (u32)(0.5f + (65536.0f * (f32)k->deg0[1]) / 360.0f);
        o->rot[2] = (u32)(0.5f + (65536.0f * (f32)k->deg0[2]) / 360.0f);
        return;
    }
    if (end - k->startFrame == 0) {
        t = 1.0f;
    } else {
        t = (f32)(gMsgWork.frames - k->startFrame) / (f32)(end - k->startFrame);
    }
    bezier_point_xyz((f32 *)&k->p0, (f32 *)&k->p1, (f32 *)&k->p2, (f32 *)&o->pos, t);
    if (k->deg0[0] != k->deg1[0]) {
        o->rot[0] = (u32)(0.5f + (65536.0f * ((f32)k->deg0[0] + t * (f32)(k->deg1[0] - k->deg0[0]))) / 360.0f) & 0xFFFF;
    } else {
        o->rot[0] = (u32)(0.5f + (65536.0f * (f32)k->deg0[0]) / 360.0f) & 0xFFFF;
    }
    if (k->deg0[1] != k->deg1[1]) {
        o->rot[1] = (u32)(0.5f + (65536.0f * ((f32)k->deg0[1] + t * (f32)(k->deg1[1] - k->deg0[1]))) / 360.0f) & 0xFFFF;
    } else {
        o->rot[1] = (u32)(0.5f + (65536.0f * (f32)k->deg0[1]) / 360.0f) & 0xFFFF;
    }
    if (k->deg0[2] != k->deg1[2]) {
        o->rot[2] = (u32)(0.5f + (65536.0f * ((f32)k->deg0[2] + t * (f32)(k->deg1[2] - k->deg0[2]))) / 360.0f) & 0xFFFF;
    } else {
        o->rot[2] = (u32)(0.5f + (65536.0f * (f32)k->deg0[2]) / 360.0f) & 0xFFFF;
    }
}
