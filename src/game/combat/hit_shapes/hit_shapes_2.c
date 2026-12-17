/* BOTH GAMES | game > combat > hit shapes > hit_shapes_2.c */
/* Hit shapes: the once-a-frame pass over the characters that can be hit, and the sphere against sphere test. */

#include "common.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "ver.h"
#include "actor_step.h"

/* The things held to be hit this frame. */
typedef struct {
    u16 mask;           /* 0x0: the kinds it collides with */
    u16 kind;           /* 0x2 */
    DrawObjFull *obj;   /* 0x4 */
} HitEntry;

/* A wall the players can't pass while it is on (clamp_admitted_actor_z_behind_registered in hit_shapes.c). */
typedef struct {
    u8 on;              /* 0x0 */
    u8 kind;            /* 0x1: 0 is the only one */
    u8 unk2[2];
    DrawObjFull *obj;   /* 0x4 */
} PushWall;

extern u8 D_00386610[];         /* match: as bytes; as PushWall the store of `on` takes one instruction more */
extern HitEntry D_00386650[];
extern u8 D_00724230[][0xC];    /* per hit entry: how far it was pushed this frame */

void *memset(void *p, s32 c, u32 n);
void build_world_sphere_or_capsule_work_with_accumulated_horizontal_push_candidate(DrawObjFull *o, u8 *work, s16 i);
void cache_actor_horizontal_collision_midpoint_half_length_and_heading_candidate(DrawObjFull *o, u8 *work);
u8 select_deepest_admitted_actor_overlap_resolve_shape_pair_and_apply_candidate(DrawObjFull *o, u8 *work, u16 mask,
    s8 i);
void tick_active_numeric_kind_zero_auxiliary_collision_boundary_candidate(void);
void clear_actor_contact_registration_count_and_sixty_four_pointer_slots_candidate(void);
void func_00340560(f32 *out, const f32 *a, const f32 *b);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* The hit shapes' work for a frame: gives every held character with a shadow def of some size its hit shape and
   shadow, pushes the ones that overlap apart, keeps the players behind the registered wall and empties the list. */
void tick_registered_actor_collision_shapes_and_auxiliary_boundary_candidate(void) {
    u8 work[0x40];          /* a hit shape (HitShape in hit_shapes.c) */
    HitEntry *h;
    s32 i;
    DrawObjFull *o;

    memset(D_00724230, 0, D_0023BD94 * 0xC);
    for (i = 0; i < D_0023BD94; i++) {
        o = D_00386650[i].obj;
        if (o->type == 0) {
            o->unkC53 = 0;
        }
    }
    for (i = 0; i < D_0023BD94; i++) {
        h = &D_00386650[i];
        o = h->obj;
        if (o->unk1A8 != 0 && ((s16 *)o->unk1A8)[1] > 0) {
            build_world_sphere_or_capsule_work_with_accumulated_horizontal_push_candidate(o, work, i);
            cache_actor_horizontal_collision_midpoint_half_length_and_heading_candidate(o, work);
            if (h->mask != 0) {
                select_deepest_admitted_actor_overlap_resolve_shape_pair_and_apply_candidate(o, work, h->mask, i);
            }
        }
    }
    tick_active_numeric_kind_zero_auxiliary_collision_boundary_candidate();
    clear_actor_contact_registration_count_and_sixty_four_pointer_slots_candidate();
}

#ifndef VERSION_F2   /* File 2 has its own copy of this function */
/* Tests two spheres (radii `ra` and `rb`, centres `ca` and `cb`) for overlap; when they overlap, `push` gets the
   vector that moves the first out of the second (zero when the centres coincide). Returns 1 on overlap. */
u8 resolve_sphere_overlap(f32 ra, f32 rb, f32 *ca, f32 *cb, f32 *push) {
    f32 away[3];
    f32 dist = flvecCalcDistance(ca, cb);
    f32 reach = ra + rb;

    if (dist <= reach) {
        if (dist > D_00239E88) {
            func_00340560(away, ca, cb);
            func_003405D0(push, away, (reach - dist) / dist);
        } else {
            push[2] = 0.0f;
            push[1] = 0.0f;
            push[0] = 0.0f;
        }
        return 1;
    }
    return 0;
}
#endif

/* Turns on a wall of the given kind where *obj stands. */
void register_auxiliary_collision_boundary(s8 kind, DrawObjFull **obj) {
    PushWall *w;

    switch (kind) {
    case 0:
        w = (PushWall *)D_00386610;
        w->on = 1;
        w->kind = kind;
        w->obj = *obj;
        break;
    }
}

/* Finds the entry contact point of segment (a, b) against the sphere at center of given radius; returns 1 on hit. */
s32 Hit_TestSegmentSphere(f32 radius, const f32 *a, const f32 *b, const f32 *center, f32 *out) {
    f32 dirA[4];
    f32 dirB[4];
    f32 proj[4];
    f32 d;

    if (flvecCalcDistance((f32 *)center, (f32 *)a) < radius) {
        out[0] = a[0];
        out[1] = a[1];
        out[2] = a[2];
        return 1;
    }
    func_00340410(dirA, center, a);
    func_00340410(dirB, center, b);
    func_00341140(a, b, center, proj);
    if (flvecInnerProduct(dirA, dirB) < 0.0f) {
        d = flvecCalcDistance((f32 *)center, proj);
        if (d > radius) {
            return 0;
        }
        radius = func_00341860(radius * radius - d * d);
        func_00340410(dirA, a, proj);
        func_00340FC0(radius, dirA, proj, out);
        return 1;
    } else {
        if (flvecCalcDistance((f32 *)center, (f32 *)b) > radius) {
            return 0;
        }
        d = flvecCalcDistance((f32 *)center, proj);
        radius = func_00341860(radius * radius - d * d);
        func_00340410(dirA, a, b);
        func_00340FC0(radius, dirA, proj, out);
        return 1;
    }
}
