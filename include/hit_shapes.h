#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > hit_shapes.h */
#ifndef HIT_SHAPES_H
#define HIT_SHAPES_H

/* Hit shapes: the spheres and capsules that actors push each other apart with, and the wall that keeps players behind
   the Queen Leech. The code is in src/game/combat/hit_shapes; start with actor_pushing.c. */

#include "common.h"
#include "object.h"
#include "enums/hit_kind.h"
#include "enums/hit_shape_kind.h"

/* A byte that names a bone of the actor's model: 0xFF is no bone. */
#define NO_BONE 0xFF

/* The definition of an actor's hit shape and blob shadow, as the actor's shadowDef points at it. Each end point of the
   shape is taken from two bones of the actor's model (an offset from each; 0xFF for a bone not used). The shape's
   radius is `size`. */
typedef struct {
    s16 kind;               /* 0x00: HIT_SHAPE_SPHERE (the first point only) or HIT_SHAPE_CAPSULE (first to second) */
    s16 size;               /* 0x02: the radius */
    u8 bones1[2];           /* 0x04: the two bones the first point is taken from */
    u8 bones2[2];           /* 0x06: the two bones the second point is taken from */
    f32 offsets1[2][3];     /* 0x08: the offset from each of the first point's bones */
    f32 offsets2[2][3];     /* 0x20: the offset from each of the second point's bones */
} ShadowDef;

/* An actor's hit shape for the frame, in the room's coordinates: a capsule from start to end (a sphere when they
   coincide). */
typedef struct {
    f32 start[3];           /* 0x00 */
    f32 end[3];             /* 0x0C */
    f32 radius;             /* 0x18 */
    f32 axis[3];            /* 0x1C: end - start */
    f32 middle[3];          /* 0x28 */
    f32 boundRadius;        /* 0x34: the radius of a sphere that holds the whole shape, round its middle */
} HitShape;

/* How far an actor was pushed sideways this frame (y is never used). */
typedef struct {
    f32 x, y, z;
} HitPush;

/* One actor registered for this frame's pushing. */
typedef struct {
    u16 mask;               /* 0x0: the HIT_KIND bits of the actors it is pushed by or pushes (0: none) */
    u16 kind;               /* 0x2: what it is registered as (HIT_KIND_*) */
    DrawObjFull *obj;       /* 0x4 */
} HitEntry;

extern HitEntry D_00386650[];      /* the actors registered this frame (D_0023BD94 of them, 32 at most) */
extern HitPush gHitPushes[];        /* per entry: how far it was pushed this frame */

/* actor_pushing.c */
void update_all_hit_shapes(void);
u8 resolve_body_overlap(DrawObjFull *o, HitShape *shape, u16 mask, s8 i);
void push_actor_pair_apart(s8 ki, s8 kj, f32 *push);
u8 get_actor_weight(void *actor);

/* hit_shape_building.c */
void get_shape_point(DrawObjFull *o, f32 *out, u8 bone1, u8 bone2, f32 *offset1, f32 *offset2);
void build_hit_shape(DrawObjFull *o, HitShape *shape, s16 i);
void set_shadow_from_hit_shape(DrawObjFull *o, HitShape *shape);
void set_shadow_from_shadow_def(DrawObjFull *o);

/* overlap_tests.c: each test returns 1 when the shapes overlap, and then writes the push that moves the first
   shape out of the second (test_capsule_capsule_overlap, a draft, moves the second out of the first). File 2's first
   two take their arguments in another order, as its own code does. */
#ifdef VERSION_F2
s32 test_sphere_overlap(const f32 *centerA, const f32 *centerB, f32 radiusA, f32 radiusB, f32 *push);
s32 test_capsule_sphere_overlap(HitShape *capsule, const f32 *center, f32 *push, f32 radius);
#else
u8 test_sphere_overlap(f32 radiusA, f32 radiusB, f32 *centerA, f32 *centerB, f32 *push);
u8 test_capsule_sphere_overlap(f32 radius, HitShape *capsule, const f32 *center, f32 *push);
#endif
u8 test_capsule_capsule_overlap(HitShape *a, HitShape *b, f32 *push);
void scale_push_to_depth(f32 reach, f32 distance, f32 *direction, f32 *push);
void find_closest_point_on_segment(f32 length, f32 *start, f32 *end, f32 *dir, f32 *point, f32 *out);
s32 get_push_past_sphere(f32 *p, f32 *center, f32 *dir, f32 *out, f32 radius);

/* push_walls.c (enemy_ai.h still declares set_push_wall and clear_push_wall under their old names) */
void set_push_wall(s8 kind, DrawObjFull **actor);
void clear_push_wall(s8 kind);
void run_push_wall(void);

#endif

#else
#ifndef HIT_SHAPES_H
#define HIT_SHAPES_H

/* Hit shapes: the spheres and capsules that actors push each other apart with, and the wall that keeps players behind
   the Queen Leech. The code is in src/game/combat/hit_shapes; start with actor_pushing.c. */

#include "common.h"
#include "object.h"

/* What an actor is registered as for the frame's pushing (HitEntry.kind). Characters and NPCs register as 1, enemies as
   2 (the actors' own update code does it: Actor_QueueTagged for
   characters and NPCs, enqueue_work_pointer_with_tags2_7 for enemies). */
enum HitKind {
    HIT_KIND_CHARACTER = 1,
    HIT_KIND_ENEMY = 2
};

/* A byte that names a bone of the actor's model: this value means no bone. */
#define NO_BONE 0xFF

/* What a hit shape is (ShadowDef.kind): one sphere, or a capsule between two points. */
enum HitShapeKind {
    HIT_SHAPE_SPHERE = 0,
    HIT_SHAPE_CAPSULE = 1
};

/* The definition of an actor's hit shape and blob shadow, as the actor's shadowDef points at it. Each end point of the
   shape is taken from two bones of the actor's model (an offset from each; 0xFF for a bone not used). The shape's
   radius is `size`. */
typedef struct {
    s16 kind;               /* 0x00: HIT_SHAPE_SPHERE (the first point only) or HIT_SHAPE_CAPSULE (first to second) */
    s16 size;               /* 0x02: the radius */
    u8 bones1[2];           /* 0x04: the two bones the first point is taken from */
    u8 bones2[2];           /* 0x06: the two bones the second point is taken from */
    f32 offsets1[2][3];     /* 0x08: the offset from each of the first point's bones */
    f32 offsets2[2][3];     /* 0x20: the offset from each of the second point's bones */
} ShadowDef;

/* An actor's hit shape for the frame, in the room's coordinates: a capsule from start to end (a sphere when they
   coincide). */
typedef struct {
    f32 start[3];           /* 0x00 */
    f32 end[3];             /* 0x0C */
    f32 radius;             /* 0x18 */
    f32 axis[3];            /* 0x1C: end - start */
    f32 middle[3];          /* 0x28 */
    f32 boundRadius;        /* 0x34: the radius of a sphere that holds the whole shape, round its middle */
} HitShape;

/* How far an actor was pushed sideways this frame (y is never used). */
typedef struct {
    f32 x, y, z;
} HitPush;

/* One actor registered for this frame's pushing. */
typedef struct {
    u16 mask;               /* 0x0: the HIT_KIND bits of the actors it is pushed by or pushes (0: none) */
    u16 kind;               /* 0x2: what it is registered as (HIT_KIND_*) */
    DrawObjFull *obj;       /* 0x4 */
} HitEntry;

extern HitEntry D_00386650[];      /* the actors registered this frame (D_0023BD94 of them, 32 at most) */
extern HitPush gHitPushes[];        /* per entry: how far it was pushed this frame */

/* actor_pushing.c */
void update_all_hit_shapes(void);
u8 resolve_body_overlap(DrawObjFull *o, HitShape *shape, u16 mask, s8 i);
void push_actor_pair_apart(s8 ki, s8 kj, f32 *push);
u8 get_actor_weight(void *actor);

/* hit_shape_building.c */
void get_shape_point(DrawObjFull *o, f32 *out, u8 bone1, u8 bone2, f32 *offset1, f32 *offset2);
void build_hit_shape(DrawObjFull *o, HitShape *shape, s16 i);
void set_shadow_from_hit_shape(DrawObjFull *o, HitShape *shape);
void set_shadow_from_shadow_def(DrawObjFull *o);

/* overlap_tests.c: each test returns 1 when the shapes overlap, and then writes the push that moves the first
   shape out of the second (test_capsule_capsule_overlap, a draft, moves the second out of the first). File 2's first
   two take their arguments in another order, as its own code does. */
#ifdef VERSION_F2
s32 test_sphere_overlap(const f32 *centerA, const f32 *centerB, f32 radiusA, f32 radiusB, f32 *push);
s32 test_capsule_sphere_overlap(HitShape *capsule, const f32 *center, f32 *push, f32 radius);
#else
u8 test_sphere_overlap(f32 radiusA, f32 radiusB, f32 *centerA, f32 *centerB, f32 *push);
u8 test_capsule_sphere_overlap(HitShape *capsule, const f32 *center, f32 *push, f32 radius);
#endif
u8 test_capsule_capsule_overlap(HitShape *a, HitShape *b, f32 *push);
void scale_push_to_depth(f32 reach, f32 distance, f32 *direction, f32 *push);
void find_closest_point_on_segment(f32 length, f32 *start, f32 *end, f32 *dir, f32 *point, f32 *out);
s32 get_push_past_sphere(f32 *p, f32 *center, f32 *dir, f32 *out, f32 radius);

/* push_walls.c (enemy_ai.h still declares set_push_wall and clear_push_wall under their old names) */
void set_push_wall(s8 kind, DrawObjFull **actor);
void clear_push_wall(s8 kind);
void run_push_wall(void);

#endif

#endif
