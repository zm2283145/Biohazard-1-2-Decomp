/* FILE 1 ONLY | game > enemies > giant moth > hit_shapes_f1.c */
/* The moth selects one of two hit lists and the corresponding drawing values.
   The shadow and hit list pointers start at D_0023AB50 and D_0023AB58. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

ShadowDef D_006DAF40 = {
    HIT_SHAPE_SPHERE, 60, { 25, NO_BONE }, { NO_BONE, NO_BONE },
    { { 0.0f, 0.0f, -20.0f } },
};

ActorHitSphere D_006DAF80[] = {
    { { 0.0f, 0.0f, 0.0f }, 100.0f, 26 },
    { { 0.0f, 0.0f, 0.0f },  -1.0f,  0 },
};

ActorHitSphere D_006DAFB0[] = {
    { {   0.0f,  15.0f, -10.0f }, 50.0f, 25 },
    { { -15.0f, -10.0f, -15.0f }, 50.0f, 32 },
    { { -15.0f, -10.0f, -15.0f }, 50.0f, 36 },
    { {   0.0f,  15.0f, -10.0f }, 40.0f, 27 },
    { {   0.0f,   0.0f,   0.0f }, -1.0f,  0 },
};

/* D_006F4CA4 points at these through 0x23AB60 and 0x23AB64. */
Vec4f D_006DB020 = { { 0.0f, 0.0f, -25.0f, 70.0f } };
Vec4f D_006DB030 = { { 0.0f, 0.0f, -25.0f, 45.0f } };
