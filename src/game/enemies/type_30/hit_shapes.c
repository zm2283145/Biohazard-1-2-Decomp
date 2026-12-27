/* BOTH GAMES | game > enemies > type 30 > hit_shapes.c */
/* The actor uses bone 3 for both its shadow and the sphere that takes hits.
   The three pointers start at D_0023AC38. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

#ifndef VERSION_F2
extern Vec4f D_006DBE20;
#endif

#ifndef VERSION_F2
extern ShadowDef D_006DBDB0;
#endif

#ifdef VERSION_F2
ShadowDef D_006DBDB0 = {
    HIT_SHAPE_SPHERE, 30, { 3, NO_BONE }, { NO_BONE, NO_BONE },
};
#endif

ActorHitSphere D_006DBDF0[] = {
    { { 0.0f, 0.0f, 0.0f }, 20.0f, 3 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

#ifdef VERSION_F2
Vec4f D_006DBE20 = { { 0.0f, 0.0f, 10.0f, 30.0f } };
#endif
