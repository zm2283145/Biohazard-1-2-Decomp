/* FILE 2 ONLY | game > enemies > caterpillar > hit_shapes_f2.c */
#include "common.h"
/* The selector at 0xBD2 indexes the lists at 0x249FA0 and 0x249FA8. The two variants
   use identical shadows but different hit spheres. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"

ShadowDef D_0073C390 = {
    HIT_SHAPE_CAPSULE, 40, { 4, NO_BONE }, { 19, NO_BONE },
    { { 0.0f, 0.0f, -10.0f } },
};

ShadowDef D_0073C3D0 = {
    HIT_SHAPE_CAPSULE, 40, { 4, NO_BONE }, { 19, NO_BONE },
    { { 0.0f, 0.0f, -10.0f } },
};

ActorHitSphere D_0073C410[] = {
    { { 0.0f, -10.0f,   0.0f }, 40.0f, 19 },
    { { 0.0f, -20.0f,  20.0f }, 65.0f,  5 },
    { { 0.0f, -30.0f, -10.0f }, 60.0f,  3 },
    { { 0.0f,   0.0f,   0.0f }, -1.0f,  0 },
};

ActorHitSphere D_0073C460[] = {
    { { 0.0f, -10.0f,  10.0f }, 35.0f, 19 },
    { { 0.0f, -20.0f,  20.0f }, 45.0f,  5 },
    { { 0.0f, -30.0f, -10.0f }, 55.0f,  3 },
    { { 0.0f,   0.0f,   0.0f }, -1.0f,  0 },
};
