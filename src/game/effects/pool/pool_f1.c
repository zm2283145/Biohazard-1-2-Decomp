// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY | game > effects > pool > pool_f1.c */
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
s32 sample_child_transform_into_matrix_work_candidate(Obj250L *e, void *part, s32 id);

/* The members of an effect's child part that effect.h does not name yet: its flags, the transform it is given and its
   two cleared words. */
typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0xC - 8];
    f32 origin[3];
    u8 pad18[0x1C - 0x18];
    s32 unk1C;
    s32 unk20;
    f32 pos[3];
    PieceAngles rot;
    Vec3 scale;
} ChildXform;

/* The scale, translation and angles the scene track gives a piece. */
typedef struct {
    Vec3 trans;
    Vec3 scale;
    PieceAngles rot;
} SampledXform;

/* The child origin of a sampled effect at 0x208, which effect.h does not name yet. */
typedef struct {
    u8 pad0[0x208];
    f32 origin[3];
} ChildOriginView;

void sample_scene_track_group_into_piece_scale_translation_and_angle_channels(Obj250L *e, SampledXform *x, u16 group, s32 id);

/* Samples one child part's scale, translation and angles from the effect's scene track and places them in the part's
   transform; returns 1, or 0 when there is no part or no track id. */
s32 sample_child_transform_into_matrix_work_candidate(Obj250L *e, void *part, s32 id) {
    ChildXform *p = part;
    SampledXform x;
    Vec3 out;
    f32 inv[16];

    if (id != 0) {
        if (p != 0) {
            x.trans.x = x.trans.y = x.trans.z = 0.0f;
            x.scale.x = x.scale.y = x.scale.z = 1.0f;
            x.rot.x = x.rot.y = x.rot.z = 0;
            sample_scene_track_group_into_piece_scale_translation_and_angle_channels(e, &x, e->unk206, id - 1);
            Eff_SamplePieceChannels(e, (PieceScalePart *)p);
            if (e->mtx != 0) {
                flvecApplyMat33((f32 *)&out, (f32 *)&x.trans, (f32 *)e->mtx);
            } else {
                out = x.trans;
            }
            if (p->flags & 0x80000) {
                flmatInvert(inv, &D_003062E0);
                flvecApplyMat33_2((f32 *)&out, inv);
            }
            p->pos[0] = e->ofs[0] + out.x;
            p->pos[1] = e->ofs[1] + out.y;
            p->pos[2] = e->ofs[2] + out.z;
            p->rot = x.rot;
            p->scale = x.scale;
            p->origin[0] = ((ChildOriginView *)e)->origin[0];
            p->origin[1] = ((ChildOriginView *)e)->origin[1];
            p->origin[2] = ((ChildOriginView *)e)->origin[2];
            p->unk20 = 0;
            p->unk1C = 0;
            return 1;
        }
    }
    return 0;
}

/* The members of an effect's child part used to place it: position at 0x24, angles at 0x30, scale at 0x38. */
typedef struct {
    u8 pad0[0x24];
    f32 pos[3];
    s16 rot[3];
    u8 pad36[0x38 - 0x36];
    f32 scale[3];
} ChildPlace;

void add_matrix_translation_xyz(f32 *m, f32 x, f32 y, f32 z);
void flmatScaleVector33(f32 *m, f32 *s);
void func_340210(s32 x, s32 y, s32 z, f32 *m);
void func_340290(s32 x, s32 y, s32 z, f32 *m);

/* Builds the matrix of an effect's child part from its scale, angles and position, turned by its parent's matrix or
   the camera's, and moved by the parent's position. */
void compose_child_matrix_from_parent_camera_flags_and_pose_candidate(Obj250L *e, ChildPlace *part, s32 flags, f32 *out) {
    f32 m[16];
    f32 t[3];

    t[2] = 0.0f;
    t[1] = 0.0f;
    t[0] = 0.0f;
    if (flags & 0x800) {
        flmatInvert(m, &D_003062E0);
        if (e->mtx != NULL) {
            flmatGetTrans(t, (f32 *)e->mtx);
        }
    } else if (e->mtx == NULL) {
        flmatInit(m);
    } else {
        flmatCopy(m, (f32 *)e->mtx);
        flmatGetTrans(t, m);
    }
    flmatInit(out);
    flmatScaleVector33(out, part->scale);
    if (e->kind == 0x12) {
        func_340290(part->rot[0], part->rot[1], part->rot[2], out);
    } else {
        func_340210(part->rot[0], part->rot[1], part->rot[2], out);
    }
    flmatMul33_2(out, m);
    add_matrix_translation_xyz(out, part->pos[0], part->pos[1], part->pos[2]);
    add_matrix_translation_xyz(out, t[0], t[1], t[2]);
}

/* Queues each active child part of a multi-part effect for camera-sorted drawing. */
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
            enqueue_callback_work_by_camera_distance(o->draw, part, v);
        }
    }
}

/* Samples a child part's tracks and applies the parent effect's offset, angle, scale, and camera-offset flags. */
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
            sample_scene_track_group_into_piece_scale_translation_and_angle_channels(e, &x, e->unk206, id - 1);
            if (flags & 8) {
                a = ((PieceTrackSets *)e->unk1F4)->a;
                off = a->table[p->block][p->row] * 0x98;
                for (i = 0; i < ((PieceChanList *)(off + (s32)a->lists))->count; i++) {
                    p->chan[i] = 1.0f;
                }
            } else if (flags & 0x100) {
                sample_and_scale_piece_type_eleven_channels_by_supplied_float(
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
                x.scale.x *= e->unkB4[0];
                x.scale.y *= e->unkB4[1];
                x.scale.z *= e->unkB4[2];
            }
            p->scale = x.scale;
            if (!(p->flags & 0x40)) {
                p->origin[0] = p->origin[1] = p->origin[2] = 1.0f;
            }
            p->clearB = 0;
            p->clearA = 0;
            if (flags & 0x20) {
                adjust_child_position_relative_to_camera_candidate(e, (EffectPart *)p, e->unkEC);
            }
            return 1;
        }
    }
    return 0;
}
