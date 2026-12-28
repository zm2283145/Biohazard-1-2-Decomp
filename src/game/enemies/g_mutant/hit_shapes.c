/* BOTH GAMES | game > enemies > g mutant > hit_shapes.c */
/* GMutant_ChooseNext restores these through the small-data pointers at
   D_0023ACCC, D_0023ACD0 and the first entry of D_006F4CF4. */
#include "hit_shapes.h"
#include "actor_hit_sphere.h"
#include "thing.h"

#ifndef VERSION_F2
extern ActorHitSphere D_006DF540[];
extern Vec4f D_006DF5D0;
#endif

#ifndef VERSION_F2
extern ShadowDef D_006DF500;
#endif

#ifdef VERSION_F2
ShadowDef D_006DF500 = {
    HIT_SHAPE_CAPSULE, 80, { 0, NO_BONE }, { 19, NO_BONE },
};
#endif

#ifdef VERSION_F2
ActorHitSphere D_006DF540[] = {
    { { 0.0f,   0.0f,  20.0f },  40.0f, 53 },
    { { 0.0f, -50.0f, -40.0f }, 110.0f, 55 },
    { { 0.0f,   0.0f,   0.0f },  40.0f, 22 },
    { { 0.0f,   0.0f,   0.0f },  90.0f, 26 },
    { { 0.0f,   0.0f,   0.0f },  50.0f, 34 },
    { { 0.0f, -30.0f,   0.0f },  80.0f,  8 },
    { { 0.0f,   0.0f,   0.0f },  -1.0f,  0 },
};
#endif

#ifdef VERSION_F2
Vec4f D_006DF5D0 = { { 0.0f, 0.0f, 0.0f, 100.0f } };
#endif
