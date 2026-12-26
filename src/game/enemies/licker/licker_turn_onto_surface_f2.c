// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > licker > licker_turn_onto_surface_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's licker goes over to the surface before it. */

#include "common.h"
#include "licker_turn_onto_surface_f2.h"

/* Turns it to look from one place to another.
   File 2 only. */
static inline void face_along(Thing *t, f32 *from, f32 *to) {
    if (t->motion == 10) {
        t->rot[1] = Geom_HeadingTo(from, to) + 0x4000;
    } else if (t->motion == 11) {
        t->rot[1] = Geom_HeadingTo(from, to) - 0x4000;
    } else {
        t->rot[1] = Geom_HeadingTo(from, to);
    }
}

/* Goes over to the wall, floor or ceiling that is right before it.
   File 2 only. */
void Licker_TurnOntoSurface(Thing *t) {
    SurfaceLicker *s = (SurfaceLicker *)t;
    SpiderTail *v = (SpiderTail *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    f32 length;
    f32 radius;
    s32 back;

    if (t->pickup & 1) {
        return;
    }
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    if (t->motion == 10 || t->motion == 11) {
        Vec3_Scale(&step.x, t->vel, 60.0f / length);
    } else {
        Vec3_Scale(&step.x, t->vel, 100.0f / length);
    }
    Vec3_Add(&end.x, &step.x, t->pos);
    if (Grid_ShortenSegment(t->pos, &end.x, &hit.x, &normal.x, -1, 0, &kind) && (kind & 1) && (kind & 0x100000)) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        v->savedMotion = t->motion;
        t->act[3] = t->act[1];
        t->act[1] = VER(15, 12);
        back = 0;
        if (s->surface == 0) {
            t->act[2] = 2;
        } else {
            t->act[2] = 3;
        }
        if (s->surface == 2) {
            if (flvecInnerProduct(&v->refVec.x, &normal.x) == 0.0f) {
                face_along(t, &normal.x, &origin.x);
                back = 1;
            } else {
                face_along(t, &origin.x, &normal.x);
            }
        } else {
            face_along(t, &normal.x, &origin.x);
        }
        if (t->motion == 10 || t->motion == 11) {
            radius = 51.0f;
        } else {
            radius = 101.0f;
        }
        t->moveFlags |= 1;
        t->pos[0] = hit.x + normal.x * radius;
        t->pos[1] = hit.y + normal.y * radius;
        t->pos[2] = hit.z + normal.z * radius;
        Licker_BuildMatrixAndMove(t);
        if (back) {
            t->rot[1] += -0x8000;
        }
        t->tellOthers = 7;
        v->contact = hit;
        v->refVec = normal;
    }
}
