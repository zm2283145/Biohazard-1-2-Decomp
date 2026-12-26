// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > not sorted yet > contact_sweep_segment_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's sweep of a segment tied to an owner against the room and the characters: it ends the segment at the first
   hit and records the hit. */

#include "common.h"
#include "contact_basis.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "thing.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "vu0.h"
#include "game.h"
#include "job.h"
#include "actor_motion_step.h"
#include "collection_f2.h"
#include "crow_actions.h"
#include "game_not_sorted_yet_types.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "game_setup.h"
#include "room_model_turn.h"
#include "game_player_decls.h"
#include "game_rooms_collision_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "prompt_jobs_and_helpers_decls.h"
#include "enums/actor_type.h"
#include "contact_sweep_tracked_point_decls.h"
#ifdef VERSION_F2
#include "contact_sweep_tracked_point_f2_names.h"
#include "effect.h"
#include "sprite2d.h"
#include "model.h"
#include "effect_parts.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "game_items_inventory_decls.h"
#include "prompt_wait_step.h"
#include "contact_sweep_types.h"
#endif

s32 Grid_FirstTriangleHit(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 unused4, s32 unused5,
        u8 *kind);

/* Sweeps a segment tied to an owner against the room and the characters, ends it at the first hit and records the
   contact. Returns 1 for a hit on a door and 2 on something of the room that breaks, with its number in k.
   Runs when Attacks_UpdateInProgress calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Contact_SweepSegment(SegHit *h, SegOwner *o, SegHitDefHolder *d, s32 *k, s32 *done) {
    SegDef *s = d->seg;
    f32 *m;
    Vec3 from;
    Vec3 to;
    Vec3 point;
    Vec3 normal;
    Vec3 hitPoint;
    Vec3 stop;
    f32 mat[16];
    SegLine line;
    s32 kind;
    u8 kind2;
    s32 r = 0;

    if (s->bone == 0xFFFF) {
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)o->mat);
        from.x += o->pos[0];
        from.y += o->pos[1];
        from.z += o->pos[2];
        flvecApplyMat33(&to.x, s->dir, (f32 *)o->mat);
        to.x = from.x + to.x * s->len;
        to.y = from.y + to.y * s->len;
        to.z = from.z + to.z * s->len;
    } else {
        m = ((f32 **)o->bones)[0x208 + s->bone];
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)m);
        from.x += m[0xC];
        from.y += m[0xD];
        from.z += m[0xE];
        flvecApplyMat33(&to.x, s->dir, (f32 *)m);
        to.x = from.x + to.x * s->len;
        to.y = from.y + to.y * s->len;
        to.z = from.z + to.z * s->len;
    }
    func_3441C0(&from.x, &to.x);
    if (h->flags & 0x50) {
        u16 mask = h->flags & 0x40 ? 0x4000 : 0x4002;

        if (Grid_ShortenSegment(&from.x, &to.x, h->end, &point.x, 0x2FFFF, 0, &kind) == 1) {
            if (((u16)kind & mask) && !(h->def->blockMask & 8)) {
                *k = (((u32)(kind & 0xFFFF0000) >> 16) & 0xF00) >> 8;
                if (kind & 2) {
                    if (D_4747C1[*k * 0x60] == 0) {
                        r = 1;
                    }
                } else {
                    r = 2;
                    *k += 0x10;
                }
                to = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
                if (o != NULL && (kind & 0x4000) && ((s16 (*)[0x20])D_004776E0)[gOptionsRoom[0]][*k] != 0) {
                    ((u8 *)o)[0x11B] |= 1;
                }
            } else {
                to = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
            }
        }
    }
    if ((h->flags & 0x20) && Grid_FirstTriangleHit(&from.x, &to.x, &hitPoint.x, &normal.x, 0, 0, &kind2) == 1) {
        to = hitPoint;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o->kind == 9 && kind2 == 0x81) {
            o->unk188 = 1;
        }
    }
    if (Hit_SweepLine(0.0f, (HitSweep *)h, &from, &to, &stop) != 0) {
        h->result = 0;
        r = 0;
        *done = 1;
        to = stop;
    } else if (h->result != 0 && !(h->def->blockMask & (1 << h->result))) {
        Eff_SpawnPlayerHitByFloor((ContactBasisHit *)h, &hitPoint.x, &point.x, &normal.x, kind2);
    }
    if (disabled_feature_query_zero(0x3D) != 0) {
        flmatInit(mat);
        flSetRenderState(0x1A, (u32)mat);
        line.color[1] = 0xFFFF0000;
        line.color[0] = 0xFFFF0000;
        line.v0 = from;
        line.v1 = to;
        project_and_emit_gouraud_line((WorldLine *)&line);
    }
    if (*done != 0) {
        h->unk28++;
    }
    return r;
}
