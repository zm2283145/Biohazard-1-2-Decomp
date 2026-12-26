// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > objects > room_object_push_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How a character of File 2 that stands inside a room object is pushed out of it. */

#include "common.h"
#include "room_object_push_f2.h"

/* Turns a direction round, or makes it longer.
   File 2 only. */
static inline void Turn(Vec3 *v, f32 k) {
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

/* match: the place and the side bits are static here, so that the push knows which registers they use. */
/* Works out where a room object stands: the grid's corner plus 50 game units a square and 25 a half square. It leaves
   out alone when the object is not in use.
   In: out, the place to fill; r, the object. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
static void GridRecord_GetPosition(Vec3 *out, RoomObjectPlace *r) {
    if (r == NULL || r->active == 0) {
        return;
    }
    if (out != NULL) {
        *out = *(Vec3 *)gRoomGrid;
        out->x += 50.0f * r->dx;
        out->z += 50.0f * r->dz;
        out->x += 0.5f * (50.0f * r->hx);
        out->z += 0.5f * (50.0f * r->hz);
    }
}

/* How far a room object's item (the thing it carries) must move to stand 51 game units from the object's place, on the
   ground only. nudge_actor_by_surface_offset uses it to push a character standing there.
   In: r, the object; out, the move to fill. Out: 0 with out filled, or 1 when they are less than a game unit apart.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0063E440(RoomObjectPlace *r, Vec3 *out) {
    Vec3 pos;
    Vec3 delta;
    Vec3 dir;

    GridRecord_GetPosition(&pos, r);
    delta.x = pos.x - r->obj->pos[0];
    delta.y = pos.y - r->obj->pos[1];
    delta.z = pos.z - r->obj->pos[2];
    /* on the ground only: no height (match: written as a store into the array, as the original has it) */
    ((f32 *)&delta)[1] = 0.0f;
    if (flvecCalcLength(&delta.x) < 1.0f) {
        return 1;
    }
    dir = delta;
    flvecNormalize(&dir.x);
    dir.x *= 51.0f;
    dir.y *= 51.0f;
    dir.z *= 51.0f;
    dir.x -= delta.x;
    dir.y -= delta.y;
    dir.z -= delta.z;
    *out = dir;
    return 0;
}

/* Returns a bit for the side a direction points to on each axis: 1 +z, 2 +x, 4 -z, 8 -x. Called by func_0063E600
   below, when a monster is nudged off a surface.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
static s32 Dir_ToBits(f32 *p) {
    s32 r = 0;

    if (p[0] > 0.0f) {
        r |= 2;
    } else if (p[0] < 0.0f) {
        r |= 8;
    }
    if (p[2] > 0.0f) {
        r |= 1;
    } else if (p[2] < 0.0f) {
        r |= 4;
    }
    return r;
}

/* Returns which of the sides a direction points to, of those the object allows (a set of side marks it keeps, sides,
   with the bits of Dir_ToBits). Called by nudge_actor_by_surface_offset. The player sees the monster slide off a
   surface only towards those sides.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0063E600(RoomObjectPlace *t, f32 *dir) {
    Vec3 v;

    v = *(Vec3 *)dir;
    flvecNormalize(&v.x);
    return t->sides & Dir_ToBits(&v.x);
}

/* How far a character must move to stand clear of a room object: off the nearest side that the object allows, 11 game
   units beyond its edge. nudge_actor_by_surface_offset uses it when the plain push goes to a side that is not allowed.
   In: r, the object; from, where the character stands; out, the move to fill. Out: 0 with out filled, or 1 when no side
   is left.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0063E650(RoomObjectPlace *r, Vec3 *from, Vec3 *out) {
    f32 reach;
    f32 w;
    f32 h;
    f32 k;
    Vec3 d;
    Vec3 at;
    Vec3 dir;

    GridRecord_GetPosition(&at, r);
    d.x = from->x - at.x;
    d.y = from->y - at.y;
    d.z = from->z - at.z;
    ((f32 *)&d)[1] = 0.0f;
    if (flAbs(((f32 *)&d)[0]) < D_00249320) {
        ((f32 *)&d)[0] = D_002492C0;
    }
    if (flAbs(((f32 *)&d)[2]) < D_00249320) {
        ((f32 *)&d)[2] = D_002492C0;
    }
    w = 50.0f * (f32)r->hx / 2.0f;
    h = 50.0f * (f32)r->hz / 2.0f;
    dir = d;
    if (w - flAbs(((f32 *)&dir)[0]) < h - flAbs(((f32 *)&dir)[2])) {
        ((f32 *)&dir)[2] = 0.0f;
        reach = w;
    } else {
        ((f32 *)&dir)[0] = 0.0f;
        reach = h;
    }
    if (r->sides & Dir_ToBits((f32 *)&dir)) {
        Turn(&dir, -1.0f);
        if (r->sides & Dir_ToBits((f32 *)&dir)) {
            if (!(flAbs(((f32 *)&dir)[0]) <= flAbs(((f32 *)&dir)[2]))) {
                ((f32 *)&dir)[0] = 0.0f;
                reach = h;
                ((f32 *)&dir)[2] = ((f32 *)&d)[2];
            } else {
                reach = w;
                ((f32 *)&dir)[0] = ((f32 *)&d)[0];
                ((f32 *)&dir)[2] = 0.0f;
            }
            if (r->sides & Dir_ToBits((f32 *)&dir)) {
                Turn(&dir, -1.0f);
                if (r->sides & Dir_ToBits((f32 *)&dir)) {
                    return 1;
                }
            }
        }
    }
    *out = dir;
    flvecNormalize(out);
    k = 10.0f + (1.0f + reach);
    out->x *= k;
    out->y *= k;
    out->z *= k;
    out->x -= ((f32 *)&dir)[0];
    out->y -= ((f32 *)&dir)[1];
    out->z -= ((Vec3 *)&dir)->z;
    return 0;
}
