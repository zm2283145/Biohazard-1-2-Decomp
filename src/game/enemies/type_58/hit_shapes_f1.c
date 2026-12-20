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

void *D_006FE498[] = { D_006FE410, D_006FE440, D_006FE470 };

/* Effect positions relative to the actor at destruction and on hits. */
Vec3 D_006FE4A8 = { 0.0f, -35.0f, 0.0f };
Vec3 D_006FE4B8 = { 200.0f, 50.0f, -50.0f };
Vec3 D_006FE4C8 = { 0.0f, 100.0f, -150.0f };
