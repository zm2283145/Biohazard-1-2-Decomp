/* BOTH GAMES | game > enemies > type 30 > hit_shapes.c */
/* The actor uses bone 3 for both its shadow and the sphere that takes hits.
   The three pointers start at D_0023AC38. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

#ifndef VERSION_F2
extern ShadowDef D_006DBDB0;
#endif

#ifdef VERSION_F2
ShadowDef D_006DBDB0 = {
    HIT_SHAPE_SPHERE, 30, { 3, NO_BONE }, { NO_BONE, NO_BONE },
};
#endif
