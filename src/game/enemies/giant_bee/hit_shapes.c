/* BOTH GAMES | game > enemies > giant bee > hit_shapes.c */
/* The bee's shadow, hit spheres and drawing values. The small-data pointers
   start at D_0023B090 in File 1 and 0x24A068 in File 2. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

ShadowDef D_006FC2A0 = {
    HIT_SHAPE_SPHERE, 20, { 11, NO_BONE }, { NO_BONE, NO_BONE },
};
