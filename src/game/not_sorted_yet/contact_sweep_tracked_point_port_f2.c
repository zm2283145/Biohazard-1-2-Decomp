/* FILE 2 ONLY | game > not sorted yet > contact_sweep_tracked_point_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* How an attack's hit points and hit lines are tested each frame: each moves from where it was last frame to where
   it is now, against the characters and the room; the first hit is kept.
   Words: the "room grid" is the room's walls, doors and other solid parts kept in a grid of squares for quick tests;
   the room's "triangles" are its floor and wall surfaces, made of flat three-cornered pieces. A "normal" is the
   direction pointing straight out of a surface. Actor type 9 is a thrown or flying thing (ACTOR_TYPE_ITEM: shots and
   thrown items).
   Games: Both games.
   Versions: Japanese. */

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
#endif

/* Gives back v unchanged. It exists only so the compiler reads and adds the numbers in the original's order, to
   rebuild the original exactly: see query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate's note.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese.
   File 2 only. */
static inline s32 Identity_S32(s32 v) { return v; }

/* Gives back v unchanged, for the same reason as Identity_S32 above (see query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate's note).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese.
   File 2 only. */
static inline f32 Identity_F32(f32 v) { return v; }

s32 query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate(f32 r, f32 *prev, f32 *cur, f32 *hit,
        f32 *nrm, u32 mask, s32 b, u32 *flags);
s32 Grid_FirstTriangleHit(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d,
        u8 *kind);
extern u8 D_004747C1[];

/* Moves one hit point of an attack (a ball on the actor's body, or on one of its bones) from where it was last frame
   to where it is now, and tests that path: first against the characters (Hit_SweepBall), then, when the attack hits
   the room, against the room grid twice (doors and walls, then other room parts) and against the room's triangles.
   The first hit is kept in the record (its hit mark: 1 for the grid, 2 for a triangle), the caller's "hit" mark is
   set, and a hit effect starts unless the attack's record turns it off. Answers 1 for a door that is not open, 2 for
   another room part (the caller's out number gets the part's number), else 0. When the moving thing is itself a
   thrown or flying thing (actor type 9), a grid hit also writes the hit place and the surface's normal into it, and
   a triangle hit on a water floor (kind 0x81) marks it as in water. An enemy in action 3 tests nothing.
   Attacks_UpdateInProgress calls it every frame for each hit point of an attack in progress; the player sees a blow
   stop at a wall or a door, or land on someone.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 2's copy is in effects_npc_walk_and_room_cells_f2.c.
   Code note: kept this way to rebuild the original exactly: Identity_F32 and Identity_S32 (above) wrap two values so
   the compiler reads and adds them in the original's order; the "found" mark is tested as one byte; the groups of
   three numbers are copied whole.
   Games: File 1 only.
   Versions: Japanese. */
#if 0
s32 query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate(ContactRec *rec, DrawObjFull *a,
        SweepRef *ref, u32 *out, s32 *hit) {
    u8 kind;
    u32 flags;
    Vec3 prev;
    Vec3 cur;
    f32 nrm[3];
    f32 pa[3];
    f32 pb[3];
    u8 found;
    SweepPoint *p;
    f32 *m;
    s32 ret = 0;

    p = ref->pt;
    if (a->type == ACTOR_TYPE_ENEMY && a->act[0] == 3) {
        return 0;
    }
    if (p->bone == 0xFFFF) {
        flvecApplyMat33(&cur.x, p->v, a->mtx);
        cur.x += Identity_F32(a->pos[0]);
        cur.y += a->pos[1];
        cur.z += a->pos[2];
    } else {
        m = *(f32 **)((s32)a->model + Identity_S32(p->bone << 2) + 0x820);
        flvecApplyMat33(&cur.x, p->v, m);
        cur.x += Identity_F32(m[12]);
        cur.y += m[13];
        cur.z += m[14];
    }
    if (rec->hasLast == 0) {
        prev = cur;
        rec->hasLast = 1;
    } else {
        prev = *(Vec3 *)rec->last;
    }
    *(Vec3 *)rec->last = cur;
    if (Hit_SweepBall((f32)(u32)p->radius, (HitSweep *)rec, &prev, &cur) == 0) {
        if (rec->flags & 0x10) {
            found = 0;
            if (!(rec->info[22] & 8)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius,
                        &prev.x, &cur.x, rec->hitPos, nrm, 0x24002, 0, &flags) == 1) {
                    *out = ((flags & 0xFFFF0000) >> 16 & 0xF00) >> 8;
                    if (flags & 2) {
                        if (D_004747C1[*out * 0x60] == 0) {
                            ret = 1;
                        }
                    } else {
                        ret = 2;
                        *out += 0x10;
                    }
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                    found = 1;
                }
            }
            if (!(found & 0xFF)) {
                if (query_grid_a_radius_contact_with_fixed_two_by_two_neighborhood_candidate((f32)(u32)p->radius,
                        &prev.x, &cur.x, rec->hitPos, nrm, 0x2FFFF, 0x4002, &flags) == 1) {
                    rec->hit = 1;
                    *hit = 1;
                    if (a != NULL) {
                        if (a->type == 9) {
                            FIELD(a, Vec3, 0x154) = *(Vec3 *)rec->hitPos;
                            FIELD(a, Vec3, 0x160) = *(Vec3 *)nrm;
                        }
                    }
                }
            }
        }
        if (rec->hit == 0) {
            if (Grid_FirstTriangleHit(&prev.x, &cur.x, pa, pb, 0, 0,
                    &kind) == 1) {
                rec->hit = 2;
                *hit = 1;
                if (a->type == 9) {
                    if (kind == 0x81) {
                        a->inWater = 1;
                    }
                }
            }
        }
        if (rec->hit != 0) {
            if (!(rec->info[22] & (1 << rec->hit))) {
                Eff_SpawnPlayerHitByFloor((ContactBasisHit *)rec, pa,
                        nrm, pb, kind);
            }
        }
    } else {
        *hit = 1;
    }
    if (*hit != 0) {
        rec->unk28++;
    }
    return ret;
}
#endif

/* Tests one hit line of an attack (a line of len game units from a point on the actor's body or a bone) against the
   room grid, the room's triangles and then the characters; for the characters the line counts as a thick bar, its
   margin (in game units) added all round. It answers 1 or 2 as query_cached_owner_point_sweep_with_radius_against_actors_and_scene_candidate does, and counts the hit.
   Attacks_UpdateInProgress calls it every frame for each hit line of an attack in progress; the player sees a swing
   stop at a wall or catch someone near the line.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
s32 Contact_SweepSegmentWithMargin(SegHit *h, SegOwner *o, SegMarginHolder *d, s32 *k, s32 *done) {
    SegMarginDef *s = d->seg;
    f32 *m;
    Vec3 from;
    Vec3 to;
    Vec3 point;
    Vec3 normal;
    Vec3 hitPoint;
    Vec3 stop;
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
    VER_LABEL(pull_point_into_positive_xz, func_3441C0)(&from.x, &to.x);
    if (h->flags & VER(0x10, 0x50)) {
#ifdef VERSION_F2
        u16 mask = h->flags & 0x40 ? 0x4000 : 0x4002;

#endif
        if (Grid_ShortenSegment(&from.x, &to.x, h->end, &point.x, 0x2FFFF, 0, &kind) == 1) {
            if (VER_LABEL((kind & 0x4002) && !(h->def->blockMask & 8), ((u16)kind & mask) && !(h->def->blockMask & 8))) {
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
#ifdef VERSION_F2
                if (o != NULL && (kind & 0x4000) && ((s16 (*)[0x20])D_004776E0)[gOptionsRoom[0]][*k] != 0) {
                    ((u8 *)o)[0x11B] |= 1;
                }
#endif
            } else {
                to = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
            }
        }
    }
    if (VER_LABEL(Grid_FirstTriangleHit(&from.x, &to.x, &hitPoint.x, &normal.x, 0, 0, &kind2) == 1,
            (h->flags & 0x20) && Grid_FirstTriangleHit(&from.x, &to.x, &hitPoint.x, &normal.x, 0, 0, &kind2) == 1)) {
        to = hitPoint;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o->kind == 9 && kind2 == 0x81) {
            o->unk188 = 1;
        }
    }
    if (Hit_SweepLine((f32)(u32)s->margin, (HitSweep *)h, &from, &to, &stop) != 0) {
        h->result = 0;
        r = 0;
        *done = 1;
        to = stop;
    } else if (h->result != 0 && !(h->def->blockMask & (1 << h->result))) {
        Eff_SpawnPlayerHitByFloor((ContactBasisHit *)h, &hitPoint.x, &point.x, &normal.x, kind2);
    }
    if (*done != 0) {
        h->unk28++;
    }
    return r;
}
