/* BOTH GAMES | game > combat > hit shapes > hit_shape_building.c */
/* Building an actor's hit shape for the frame from its shadow definition, and the blob shadow that follows the shape.

   An actor's shadowDef (a ShadowDef) says where its shape is: one point, or two, each taken from the actor's model
   bones. get_shape_point finds one such point in the room, build_hit_shape makes the shape from them (moved by what the
   actor has been pushed this frame), set_shadow_from_hit_shape puts the actor's shadow under the shape, and
   set_shadow_from_shadow_def does the same for the shadow alone, without building the shape. The frame's update
   (actor_pushing.c) runs them. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"
#include "vu0.h"
#include "hit_shapes.h"

void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);        /* vector add: out = a + b (SUBMAIN.BIN) */
void Vec3_Sub();    /* vector subtract: out = to - from (SUBMAIN.BIN) */
s32 func_00346C50(const f32 *a, const f32 *b);          /* the heading from a to b in the floor plane (SUBMAIN.BIN) */

/* Clears n bytes (the game's inline loop). match: the NULL test and the do-while are the original's. */
#define CLEAR(p, n)                                                                         \
    {                                                                                       \
        u8 *q_ = (u8 *)(p);                                                                 \
        s32 n_ = (n);                                                                       \
        if (q_ != NULL) {                                                                   \
            do {                                                                            \
                *q_++ = 0;                                                                  \
            } while (--n_ != 0);                                                            \
        }                                                                                   \
    }

/* Gives a point of actor o's shape in the room: `offset1` taken from bone `bone1`, `offset2` from bone `bone2`, or
   halfway between the two when both bones are used (then also moved by how far o moved this frame). With only one bone
   it is that one's point; with neither (NO_BONE both) it is o's own position.
   match: the model's bone table (at 0x820) is read through integer casts and the points are copied as `*&point`, which
   gives the original's operand order; the clear is the game's inline loop, with its NULL test (CLEAR).
   Both games. */
void get_shape_point(DrawObjFull *o, f32 *out, u8 bone1, u8 bone2, f32 *offset1, f32 *offset2) {
    Vec3 point1;
    Vec3 point2;
    Vec3 moved;

    CLEAR(&point1, sizeof(Vec3));
    CLEAR(&point2, sizeof(Vec3));
    if (bone1 == NO_BONE && bone2 == NO_BONE) {
        *(Vec3 *)out = *(Vec3 *)o->pos;
        return;
    }
    if (bone1 != NO_BONE) {
        flvecApplyMat33(&point1, (Vec3 *)offset1, (Mat44 *)*(FlBone **)((s32)o->model + (bone1 << 2) + 0x820));
        func_003404F0(&point1, &point1, (Vec3 *)(*(FlBone **)((bone1 << 2) + (s32)o->model + 0x820))->world[3]);
        if (bone2 == NO_BONE) {
            *(Vec3 *)out = *&point1;
            return;
        }
    }
    if (bone2 != NO_BONE) {
        flvecApplyMat33(&point2, (Vec3 *)offset2, (Mat44 *)*(FlBone **)((s32)o->model + (bone2 << 2) + 0x820));
        func_003404F0(&point2, &point2, (Vec3 *)(*(FlBone **)((bone2 << 2) + (s32)o->model + 0x820))->world[3]);
        if (bone1 == NO_BONE) {
            *(Vec3 *)out = *&point2;
            return;
        }
    }
    out[0] = 0.5f * (point1.x + point2.x);
    out[1] = 0.5f * (point1.y + point2.y);
    out[2] = 0.5f * (point1.z + point2.z);
    Vec3_Sub(&moved, (Vec3 *)o->pos, (Vec3 *)o->prevPos);
    func_003404F0((Vec3 *)out, (Vec3 *)out, &moved);
}

/* Builds actor o's hit shape from its shadow definition (a sphere, or a capsule between two points), moved by how far
   registered actor i was pushed this frame. Does nothing for an actor without a shadow definition.
   match: the push is read as gHitPushes[(s16)i], the index cast the original has.
   Both games. */
void build_hit_shape(DrawObjFull *o, HitShape *shape, s16 i) {
    ShadowDef *def = (ShadowDef *)o->shadowDef;

    if (def == NULL) {
        return;
    }
    if (def->kind == HIT_SHAPE_SPHERE) {
        get_shape_point(o, shape->start, def->bones1[0], def->bones1[1], def->offsets1[0], def->offsets1[1]);
        shape->start[0] += gHitPushes[i].x;
        shape->start[2] += gHitPushes[i].z;
        *(Vec3 *)shape->end = *(Vec3 *)shape->start;
        shape->axis[2] = 0.0f;
        shape->axis[1] = 0.0f;
        shape->axis[0] = 0.0f;
        *(Vec3 *)shape->middle = *(Vec3 *)shape->start;
        shape->boundRadius = shape->radius = def->size;
    } else if (def->kind == HIT_SHAPE_CAPSULE) {
        get_shape_point(o, shape->start, def->bones1[0], def->bones1[1], def->offsets1[0], def->offsets1[1]);
        get_shape_point(o, shape->end, def->bones2[0], def->bones2[1], def->offsets2[0], def->offsets2[1]);
        shape->start[0] += gHitPushes[i].x;
        shape->start[2] += gHitPushes[i].z;
        shape->end[0] += gHitPushes[(s16)i].x;
        shape->end[2] += gHitPushes[(s16)i].z;
        Vec3_Sub((Vec3 *)shape->axis, (Vec3 *)shape->end, (Vec3 *)shape->start);
        shape->middle[0] = 0.5f * (shape->start[0] + shape->end[0]);
        shape->middle[1] = 0.5f * (shape->start[1] + shape->end[1]);
        shape->middle[2] = 0.5f * (shape->start[2] + shape->end[2]);
        shape->radius = def->size;
        shape->boundRadius = shape->radius + flvecCalcDistance(shape->start, shape->middle);
    }
}

/* Puts actor o's blob shadow under its hit shape: centred on the shape's middle, as long as the shape and turned the
   way it points (in the floor plane).
   Both games. */
void set_shadow_from_hit_shape(DrawObjFull *o, HitShape *shape) {
    f32 dx;
    f32 dz;

    o->shadowX = shape->middle[0];
    o->shadowZ = shape->middle[2];
    dx = shape->start[0] - shape->middle[0];
    dz = shape->start[2] - shape->middle[2];
    o->shadowLength = Math_SafeSqrt(dx * dx + dz * dz);
    o->shadowHeading = func_00346C50(shape->start, shape->end);
}

/* Puts actor o's blob shadow where its shadow definition says, without building the hit shape: under the point for a
   sphere (no length, no turn), or as set_shadow_from_hit_shape does for a capsule. Does nothing for a NULL actor or an
   actor without a shadow definition. match: the NULL test and the `else return` shape are the original's.
   Both games. */
void set_shadow_from_shadow_def(DrawObjFull *o) {
    f32 point[4];
    f32 end1[4];
    f32 end2[4];
    ShadowDef *def;
    f32 dx;
    f32 dz;

    if (o != NULL) {
        def = (ShadowDef *)o->shadowDef;
        if (def == NULL) {
            return;
        }
    } else {
        return;
    }
    if (def->kind == HIT_SHAPE_SPHERE) {
        get_shape_point(o, point, def->bones1[0], def->bones1[1], def->offsets1[0], def->offsets1[1]);
        o->shadowX = point[0];
        o->shadowZ = point[2];
        o->shadowLength = 0;
        o->shadowHeading = 0;
    } else if (def->kind == HIT_SHAPE_CAPSULE) {
        get_shape_point(o, end1, def->bones1[0], def->bones1[1], def->offsets1[0], def->offsets1[1]);
        get_shape_point(o, end2, def->bones2[0], def->bones2[1], def->offsets2[0], def->offsets2[1]);
        o->shadowX = 0.5f * (end1[0] + end2[0]);
        o->shadowZ = 0.5f * (end1[2] + end2[2]);
        dx = end1[0] - o->shadowX;
        dz = end1[2] - o->shadowZ;
        o->shadowLength = Math_SafeSqrt(dx * dx + dz * dz);
        o->shadowHeading = func_00346C50(end1, end2);
    }
}
