#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > capsule_info.h */
#ifndef CAPSULE_INFO_H
#define CAPSULE_INFO_H

#include "common.h"

/* A capsule (a segment and its radius), as hit_cap_pk builds a matrix for. */
typedef struct {
    f32 p0[3];
    f32 p1[3];
    f32 r;
} Capsule;

/* A capsule ready for tests: the segment, its radius, direction and middle, and a sphere about
   the middle that holds it all. */
typedef struct {
    f32 p0[3];          /* 0x00 */
    f32 p1[3];          /* 0x0C */
    f32 r;              /* 0x18 */
    f32 dir[3];         /* 0x1C: p1 - p0 */
    f32 mid[3];         /* 0x28 */
    f32 bound;          /* 0x34: the sphere's radius */
} CapsuleInfo;

#endif
#endif
