/* BOTH GAMES | game > enemies > giant bee > hit_shapes.c */
/* The bee's shadow, hit spheres and drawing values. The small-data pointers
   start at D_0023B090 in File 1 and 0x24A068 in File 2. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

ShadowDef D_006FC2A0 = {
    HIT_SHAPE_SPHERE, 20, { 11, NO_BONE }, { NO_BONE, NO_BONE },
};

ActorHitSphere D_006FC2E0[] = {
    { { 0.0f, -15.0f,  0.0f }, 25.0f, 24 },
    { { 0.0f,   0.0f, 18.0f }, 25.0f, 29 },
    { { 0.0f,   0.0f,  0.0f }, 40.0f, 30 },
    { { 0.0f,   0.0f,  0.0f }, -1.0f,  0 },
};

Vec4f D_006FC330 = { { 0.0f, 45.0f,   0.0f, 48.0f } };
Vec4f D_006FC340 = { { 0.0f,  0.0f, -48.0f, 48.0f } };
