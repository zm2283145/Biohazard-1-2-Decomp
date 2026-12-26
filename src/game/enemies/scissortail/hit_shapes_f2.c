/* FILE 2 ONLY | game > enemies > scissortail > hit_shapes_f2.c */
#include "common.h"
/* The Scissortail selects a shadow through 0x249CE0 or 0x249CE4.
   Both hit list pointers at 0x249CE8 and 0x249CEC lead to the same spheres. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"

ShadowDef D_0071F830 = {
    HIT_SHAPE_SPHERE, 50, { 2, NO_BONE }, { NO_BONE, NO_BONE },
    { { 0.0f, 10.0f, 0.0f } },
};

ShadowDef D_0071F870 = {
    HIT_SHAPE_SPHERE, 40, { 2, NO_BONE }, { NO_BONE, NO_BONE },
    { { 0.0f, 10.0f, 0.0f } },
};

ActorHitSphere D_0071F8B0[] = {
    { { 0.0f, 0.0f,   0.0f }, 30.0f, 25 },
    { { 0.0f, 0.0f,   0.0f }, 40.0f,  3 },
    { { 0.0f, 0.0f, -10.0f }, 40.0f, 36 },
    { { 0.0f, 0.0f,   0.0f }, -1.0f,  0 },
};
