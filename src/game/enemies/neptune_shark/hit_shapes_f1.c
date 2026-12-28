/* FILE 1 ONLY | game > enemies > neptune shark > hit_shapes_f1.c */
/* Neptune takes its shadow from D_0023B0B8 and its hit list from D_0023B0C0. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

ShadowDef D_006FC4F0 = {
    HIT_SHAPE_CAPSULE, 80, { 0, NO_BONE }, { 19, NO_BONE },
};
