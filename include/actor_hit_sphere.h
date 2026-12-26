#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > actor_hit_sphere.h */
#ifndef ACTOR_HIT_SPHERE_H
#define ACTOR_HIT_SPHERE_H

#include "common.h"

/* An actor's hitShape points to a list of spheres placed relative to bones.
   A radius of -1 ends the list. */
typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;

#endif

#else
#ifndef ACTOR_HIT_SPHERE_H
#define ACTOR_HIT_SPHERE_H

#include "common.h"

/* An actor's hitShape points to a list of spheres placed relative to bones.
   A radius of -1 ends the list. */
typedef struct {
    f32 off[3];
    f32 radius;
    s32 bone;
} ActorHitSphere;

#endif

#endif
