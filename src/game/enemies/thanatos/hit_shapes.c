/* BOTH GAMES | game > enemies > thanatos > hit_shapes.c */
/* The first two capsules are identical but selected independently.
   The last has zero radius. */
#include "actor_hit_sphere.h"
#include "hit_shapes.h"

#ifndef VERSION_F2
extern ActorHitSphere D_00707D80[];
extern ActorHitSphere D_00707DD0[];
#endif

/* MAIN holds the two hit list pointers at 0x23B318 in File 1 and
   0x24A320 in File 2. The first list has three spheres, the second five. */
#ifdef VERSION_F2
ActorHitSphere D_00707D80[] = {
    { { 0.0f, 50.0f, 0.0f }, 50.0f,  1 },
    { { 0.0f,  0.0f, 0.0f }, 50.0f,  2 },
    { { 0.0f,  0.0f, 0.0f }, 40.0f, 18 },
    { { 0.0f,  0.0f, 0.0f }, -1.0f,  0 },
};
#endif

#ifdef VERSION_F2
ActorHitSphere D_00707DD0[] = {
    { { 0.0f,  50.0f, 0.0f }, 50.0f,  1 },
    { { 0.0f,   0.0f, 0.0f }, 50.0f, 14 },
    { { 0.0f, -20.0f, 0.0f }, 50.0f,  2 },
    { { 0.0f,   0.0f, 0.0f }, 30.0f, 20 },
    { { 0.0f,   0.0f, 0.0f }, 45.0f, 17 },
    { { 0.0f,   0.0f, 0.0f }, -1.0f,  0 },
};
#endif
