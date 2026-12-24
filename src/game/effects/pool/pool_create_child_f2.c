// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > effects > pool > pool_create_child_f2.c */
/* The pool of effects (File 2): File 2's own function that starts an effect; it drops an effect whose id has no
   definition. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "vu0.h"
#include "effect_pool.h"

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
Obj250L *Effect_AllocForId(s16 id);
void Effect_FindDefinition(s32 unused, void **out, s32 n);
void Effect_InitParts(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
s32 Effect_Free(Obj250L *p);
extern u8 Effect_DrawQueuedPart[];

/* Creates a effect for a child effect with its own offset and an optional parent matrix; a resource without a
   track header is dropped again.
   File 2 only. */
Obj250L *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update) {
    void *def[2];
    Obj250L *p;

    if ((p = Effect_AllocForId(id)) != NULL) {
        Effect_SelectVariant(p, id, variant);
        if ((u16)p->unk206 < 0xFF) {
            Effect_FindDefinition((s32)p, def, (u16)p->unk206);
            p->update = update;
            p->unk4 = 0;
            p->draw = Effect_DrawQueuedPart;
            *(Vec3 *)p->ofs = *(Vec3 *)ofs;
            p->mtx = NULL;
            if (m != NULL) {
                flmatCopy(&p->mtxCopy, m);
                p->mtx = &p->mtxCopy;
            }
            p->flags = flags | 0xA000;
            Effect_InitParts(p, def[0], def[1], mask);
            return p;
        }
        Effect_Free(p);
        p = NULL;
    }
    return p;
}

#include "effect_parts.h"
#include "effect_child_pose.h"

/* Samples one child part's scale, translation and angles from the effect's scene track and places them in the part's
   transform (File 2 turns the translation in place); returns 1, or 0 when there is no part or no track id.
   File 2 only. */
s32 Effect_SamplePartPose(Obj250L *e, void *part, s32 id) {
    ChildXform *p = part;
    SampledXform x;
    f32 inv[16];

    if (id != 0) {
        if (p != 0) {
            x.trans.x = x.trans.y = x.trans.z = 0.0f;
            x.scale.x = x.scale.y = x.scale.z = 1.0f;
            x.rot.x = x.rot.y = x.rot.z = 0;
            Effect_SampleTrackPose(e, &x, e->unk206, id - 1);
            Eff_SamplePieceChannels(e, (PieceScalePart *)p);
            if (e->mtx != 0) {
                flvecApplyMat33_2((f32 *)&x.trans, (f32 *)e->mtx);
            }
            if (p->flags & 0x80000) {
                flmatInvert(inv, &gViewMatrix);
                flvecApplyMat33_2((f32 *)&x.trans, inv);
            }
            p->pos[0] = e->ofs[0] + x.trans.x;
            p->pos[1] = e->ofs[1] + x.trans.y;
            p->pos[2] = e->ofs[2] + x.trans.z;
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

/* Samples a child part's tracks and applies the parent effect's offset, scale, angle and camera-offset flags (File 2
   scales the translation too, before turning it in place).
   File 2 only. */
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags) {
    SampledXform x;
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
            if (flags & 4) {
                x.trans.x *= e->velocity[0];
                x.trans.y *= e->velocity[1];
                x.trans.z *= e->velocity[2];
                x.scale.x *= e->velocity[0];
                x.scale.y *= e->velocity[1];
                x.scale.z *= e->velocity[2];
            }
            p->scale = x.scale;
            if (e->mtx != NULL) {
                flvecApplyMat33_2((f32 *)&x.trans, (f32 *)e->mtx);
            }
            p->pos[0] = e->ofs[0] + x.trans.x;
            p->pos[1] = e->ofs[1] + x.trans.y;
            p->pos[2] = e->ofs[2] + x.trans.z;
            if (flags & 2) {
                x.rot.x += *(s16 *)&e->unk90[0];
                x.rot.y += e->unk92;
                x.rot.z += *(s16 *)&e->unk94[0];
            }
            p->rot = x.rot;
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
