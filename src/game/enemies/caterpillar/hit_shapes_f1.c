/* FILE 1 ONLY | game > enemies > caterpillar > hit_shapes_f1.c */
/* The two hit lists at D_0023A840 and the drawing values reached via D_006F4CA8. */
#include "actor_hit_sphere.h"
#include "thing.h"

ActorHitSphere D_006D63C0[] = {
    { { 0.0f, 20.0f, 0.0f }, 30.0f, 0 },
    { { 0.0f,  0.0f, 0.0f }, -1.0f, 0 },
};

ActorHitSphere D_006D63F0[] = {
    { { 0.0f, 0.0f, 0.0f },  0.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, -1.0f, 0 },
};

Vec4f D_006D6420 = { { 0.0f, 0.0f, 0.0f, 30.0f } };
