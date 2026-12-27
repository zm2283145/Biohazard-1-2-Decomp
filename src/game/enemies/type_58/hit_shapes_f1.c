/* FILE 1 ONLY | game > enemies > type 58 > hit_shapes_f1.c */
/* Enemy 58 selects its shadow and hit list independently in Enemy58_Init. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"

/* The second shadow pointer in MAIN, at 0x23B1A4. */
ShadowDef D_006FE3D0 = {
    HIT_SHAPE_SPHERE, 30, { 0, NO_BONE }, { NO_BONE, NO_BONE },
    { { 0.0f, 30.0f, 0.0f } },
};

ActorHitSphere D_006FE410[] = {
    { { 0.0f, -50.0f, 0.0f }, 50.0f, 0 },
    { { 0.0f,   0.0f, 0.0f }, -1.0f, 0 },
};

ActorHitSphere D_006FE440[] = {
    { { 0.0f, 0.0f, 0.0f }, 100.0f, 0 },
    { { 0.0f, 0.0f, 0.0f },  -1.0f, 0 },
};

ActorHitSphere D_006FE470[] = {
    { { 0.0f, 75.0f, 0.0f }, 50.0f, 0 },
    { { 0.0f,  0.0f, 0.0f }, -1.0f, 0 },
};
