// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > zombie_tilt_body_to_floor_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How a lying zombie of File 2 fits the floor. */

#include "common.h"
#include "zombie_tilt_body_to_floor_f2.h"

/* The place of a bone, on the floor under it.
   File 2 only. */
static inline void part_floor(ActorF2 *o, s32 n, Vec3 *at) {
    *at = ((TiltedModel *)o->model)->parts[n]->pos;
    at->y += 200.0f;
    Char_FindFloor(o, at, 1);
    if (o->floorKind != 1) {
        Char_FindFloor(o, at, 0xFF);
    }
    at->y = o->floorY;
}

/* Tilts the upper and the lower half of a lying zombie to the floor under them, at once or a step at a time.
   File 2 only. */
void Zombie_TiltBodyToFloor(ActorF2 *o, s8 front, s32 now) {
    Vec3 a;
    Vec3 b;
    s16 upper[4];
    s16 lower[4];
    FloorState kept;
    TiltedZombie *s = (TiltedZombie *)o;

    kept = *((FloorState *)&o->floorY);
    if (Zombie_HasAltBody(o)) {
        part_floor(o, 7, &a);
        part_floor(o, 14, &b);
    } else {
        part_floor(o, 9, &a);
        part_floor(o, 20, &b);
    }
    *((FloorState *)&o->floorY) = kept;
    if (front == 0) {
        Geom_PitchAndHeadingTo(upper, &a, (Vec3 *)o->pos);
        Geom_PitchAndHeadingTo(lower, (Vec3 *)o->pos, &b);
    } else {
        Geom_PitchAndHeadingTo(upper, (Vec3 *)o->pos, &a);
        Geom_PitchAndHeadingTo(lower, &b, (Vec3 *)o->pos);
    }
    if (now != 0) {
        s->upper = upper[0];
    } else if (upper[0] < 0) {
        s->upper -= 200;
        if (s->upper < upper[0]) {
            s->upper = upper[0];
        }
    } else if (upper[0] > 0) {
        s->upper += 200;
        if (s->upper > upper[0]) {
            s->upper = upper[0];
        }
    } else {
        s->upper = 0;
    }
    if (now != 0) {
        s->lower = lower[0];
    } else if (lower[0] < 0) {
        s->lower -= 200;
        if (s->lower < lower[0]) {
            s->lower = lower[0];
        }
    } else if (lower[0] > 0) {
        s->lower += 200;
        if (s->lower > lower[0]) {
            s->lower = lower[0];
        }
    } else {
        s->lower = 0;
    }
}
