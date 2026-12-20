/* BOTH GAMES | game > enemies > giant spider > hit_shapes.c */
/* The giant spider's shadow and hit spheres come from the pointer pair at
   0x23B0E8 in File 1 and 0x24A088 in File 2. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

ShadowDef D_006FD230 = {
    HIT_SHAPE_SPHERE, 70, { 34, NO_BONE }, { NO_BONE, NO_BONE },
};

ActorHitSphere D_006FD270[] = {
    { { 0.0f, 0.0f,   0.0f }, 36.0f,  3 },
    { { 0.0f, 0.0f, -36.0f }, 42.0f, 34 },
    { { 0.0f, 0.0f,   0.0f }, -1.0f,  0 },
};

#ifndef VERSION_F2
/* In File 2 these are reached through a separate table at D_0073E250. */
Vec4f D_006FD2B0 = { { 0.0f,   0.0f, 0.0f, 120.0f } };
Vec4f D_006FD2C0 = { { 0.0f, 120.0f, 0.0f, 120.0f } };
#endif
