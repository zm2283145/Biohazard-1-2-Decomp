/* BOTH GAMES | game > enemies > thanatos > hit_shapes.c */
/* The first two capsules are identical but selected independently.
   The last has zero radius. */
#include "actor_hit_sphere.h"
#include "hit_shapes.h"

ShadowDef D_00707C70 = {
    HIT_SHAPE_CAPSULE, 40, { 0, NO_BONE }, { 18, NO_BONE },
};

ShadowDef D_00707CB0 = {
    HIT_SHAPE_CAPSULE, 40, { 0, NO_BONE }, { 18, NO_BONE },
};

ShadowDef D_00707CF0 = {
    HIT_SHAPE_CAPSULE, 50, { 0, NO_BONE }, { 50, NO_BONE },
};

ShadowDef D_00707D30 = { HIT_SHAPE_CAPSULE, 0 };

ShadowDef *D_00707D70[] = {
    &D_00707C70, &D_00707CB0, &D_00707CF0, &D_00707D30,
};

/* MAIN holds the two hit list pointers at 0x23B318 in File 1 and
   0x24A320 in File 2. The first list has three spheres, the second five. */
ActorHitSphere D_00707D80[] = {
    { { 0.0f, 50.0f, 0.0f }, 50.0f,  1 },
    { { 0.0f,  0.0f, 0.0f }, 50.0f,  2 },
    { { 0.0f,  0.0f, 0.0f }, 40.0f, 18 },
    { { 0.0f,  0.0f, 0.0f }, -1.0f,  0 },
};

ActorHitSphere D_00707DD0[] = {
    { { 0.0f,  50.0f, 0.0f }, 50.0f,  1 },
    { { 0.0f,   0.0f, 0.0f }, 50.0f, 14 },
    { { 0.0f, -20.0f, 0.0f }, 50.0f,  2 },
    { { 0.0f,   0.0f, 0.0f }, 30.0f, 20 },
    { { 0.0f,   0.0f, 0.0f }, 45.0f, 17 },
    { { 0.0f,   0.0f, 0.0f }, -1.0f,  0 },
};
