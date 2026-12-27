/* FILE 2 ONLY | game > enemies > zombie > type_45_hit_shapes_f2.c */
#include "common.h"
/* Type 45 takes its shadow and hit list from 0x249AF8 and 0x249AFC,
   then its drawing values from gEnemyDrawValues[45]. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

ShadowDef D_0071C670 = {
    HIT_SHAPE_CAPSULE, 30, { 27, NO_BONE }, { 6, 9 },
};

ActorHitSphere D_0071C6B0[] = {
    { { 0.0f,  -5.0f,  0.0f }, 25.0f, 27 },
    { { 0.0f, -10.0f, 10.0f }, 32.0f,  2 },
    { { 0.0f, -70.0f,  5.0f }, 30.0f,  2 },
    { { 0.0f,   0.0f,  0.0f }, -1.0f,  0 },
};

Vec4f D_0071C700[2] = { { { 0.0f, 0.0f, 15.0f, 50.0f } } };
