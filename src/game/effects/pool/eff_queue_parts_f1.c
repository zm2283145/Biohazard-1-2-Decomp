// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > effects > pool > eff_queue_parts_f1.c */
/* GAME.BIN (File 1): delayed and sampled effect routines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "effect_parts.h"
#include "item.h"
#include "options.h"
#include "vu0.h"

/* The scale, translation and angles the scene track gives a piece. */
typedef struct {
    Vec3 trans;
    Vec3 scale;
    PieceAngles rot;
} SampledXform;

void Effect_SampleTrackPose(Obj250L *e, SampledXform *x, u16 group, s32 id);

/* The members of an effect's child part used to place it: position at 0x24, angles at 0x30, scale at 0x38. */
typedef struct {
    u8 pad0[0x24];
    f32 pos[3];
    s16 rot[3];
    u8 pad36[0x38 - 0x36];
    f32 scale[3];
} ChildPlace;

void add_matrix_translation_xyz(f32 *m, f32 x, f32 y, f32 z);

/* Queues each active child part of a multi-part effect for camera-sorted drawing.
   File 1 only. */
void Eff_QueueParts(Obj250L *o) {
    ChildPlace *part;
    s32 i;
    Vec3 pos;
    Mat44 m;
    f32 v[4];

    for (i = 0; i < o->nparts; i++) {
        if (o->unkF4[i] != 0) {
            s32 off = i * 4;

            part = ((Obj250L *)(off + (s32)o))->parts[0];
            pos = *(Vec3 *)part->pos;
            if (o->mtx != NULL) {
                flmatCopy(&m, o->mtx);
                add_matrix_translation_xyz((f32 *)&m, pos.x, pos.y, pos.z);
                v[0] = m.m[3][0];
                v[1] = m.m[3][1];
                v[2] = m.m[3][2];
            } else {
                v[0] = pos.x;
                v[1] = pos.y;
                v[2] = pos.z;
            }
            v[3] = 1.0f;
            DrawCb_AddByCameraDistance(o->draw, part, v);
        }
    }
}

/* Samples a child part's tracks and applies the parent effect's offset, angle, scale, and camera-offset flags.
   File 1 only. */
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags) {
    SampledXform x;
    Vec3 out;
    PieceTrackSetA *a;
    s32 off;
    u32 i;

    if (id != 0) {
        if (p != NULL) {
            x.trans.x = x.trans.y = x.trans.z = 0.0f;
            x.scale.x = x.scale.y = x.scale.z = 1.0f;
            x.rot.x = x.rot.y = x.rot.z = 0;
            Effect_SampleTrackPose(e, &x, e->unk206, id - 1);
            if (flags & 8) {
                a = ((PieceTrackSets *)e->unk1F4)->a;
                off = a->table[p->block][p->row] * 0x98;
                for (i = 0; i < ((PieceChanList *)(off + (s32)a->lists))->count; i++) {
                    p->chan[i] = 1.0f;
                }
            } else if (flags & 0x100) {
                Effect_SamplePartChannel11(
                    (PieceOwner *)e, (PieceState *)p, e->scale);
            } else {
                Eff_SamplePieceChannels(e, (PieceScalePart *)p);
            }
            if (flags & 1) {
                x.trans.x += *(f32 *)&e->unkC0[0x18];
                x.trans.y += *(f32 *)&e->unkC0[0x1C];
                x.trans.z += *(f32 *)&e->unkC0[0x20];
            }
            if (e->mtx != NULL) {
                flvecApplyMat33((f32 *)&out, (f32 *)&x.trans, (f32 *)e->mtx);
            } else {
                out = x.trans;
            }
            p->pos[0] = e->ofs[0] + out.x;
            p->pos[1] = e->ofs[1] + out.y;
            p->pos[2] = e->ofs[2] + out.z;
            if (flags & 2) {
                x.rot.x += *(s16 *)&e->unk90[0];
                x.rot.y += e->unk92;
                x.rot.z += *(s16 *)&e->unk94[0];
            }
            p->rot = x.rot;
            if (flags & 4) {
                x.scale.x *= e->velocity[0];
                x.scale.y *= e->velocity[1];
                x.scale.z *= e->velocity[2];
            }
            p->scale = x.scale;
            if (!(p->flags & 0x40)) {
                p->origin[0] = p->origin[1] = p->origin[2] = 1.0f;
            }
            p->clearB = 0;
            p->clearA = 0;
            if (flags & 0x20) {
                Effect_PushPartTowardCamera(e, (EffectPart *)p, e->unkEC);
            }
            return 1;
        }
    }
    return 0;
}
