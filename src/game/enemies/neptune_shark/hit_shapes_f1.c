/* FILE 1 ONLY | game > enemies > neptune shark > hit_shapes_f1.c */
/* Neptune takes its shadow from D_0023B0B8 and its hit list from D_0023B0C0. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

ShadowDef D_006FC4F0 = {
    HIT_SHAPE_CAPSULE, 80, { 0, NO_BONE }, { 19, NO_BONE },
};

ActorHitSphere D_006FC530[] = {
    { { 0.0f, -10.0f,   0.0f },  60.0f, 27 },
    { { 0.0f,   0.0f, -40.0f }, 100.0f,  4 },
    { { 0.0f,   0.0f,   0.0f },  60.0f, 17 },
    { { 0.0f,   0.0f,   0.0f },  -1.0f,  0 },
};

ActorHitSphere D_006FC580[] = {
    { { 0.0f, 0.0f, 0.0f },  0.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

/* D_006F4CE8 selects the drawing values by variant. */
Vec4f D_006FC5B0 = { { 0.0f, 0.0f, 200.0f,  50.0f } };
Vec4f D_006FC5C0 = { { 0.0f, 0.0f, 110.0f, 120.0f } };
