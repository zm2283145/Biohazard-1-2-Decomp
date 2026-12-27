// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > combat > contact_sweep_cone_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 looks for a hit in a cone. */

#include "common.h"
#include "contact_sweep_cone_f2.h"

/* Looks for the first thing in a cone from a bone, or from the body: a wall or a door shortens it, then the room, then
   the characters in it. Returns 1 or 2 when a door or its like is hit, and tells which in `k`.
   File 2 only. */
s32 Contact_SweepCone(SegHit *h, SegOwner *o, ConeShapeRef *d, s32 *k, s32 *done) {
    ConeShape *s = d->seg;
    f32 *m;
    Vec3 from;
    Vec3 dir;
    Vec3 far;
    Vec3 to;
    Vec3 point;
    Vec3 normal;
    Vec3 hitPoint;
    f32 reach;
    f32 angle;
    s32 kind;
    u8 kind2;
    s32 r = 0;

    if (s->bone == 0xFFFF) {
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)o->mat);
        from.x += o->pos[0];
        from.y += o->pos[1];
        from.z += o->pos[2];
        flvecApplyMat33(&dir.x, s->dir, (f32 *)o->mat);
    } else {
        m = ((f32 **)o->bones)[0x208 + s->bone];
        flvecApplyMat33(&from.x, (f32 *)s, (f32 *)m);
        from.x += m[0xC];
        from.y += m[0xD];
        from.z += m[0xE];
        flvecApplyMat33(&dir.x, s->dir, (f32 *)m);
    }
    reach = (f32)(u32)s->reach;
    angle = (f32)(u32)s->angle;
    far.x = from.x + dir.x * reach;
    far.y = from.y + dir.y * reach;
    far.z = from.z + dir.z * reach;
    to = far;
    if (h->flags & 0x50) {
        u16 mask = h->flags & 0x40 ? 0x4000 : 0x4002;

        if (Grid_ShortenSegment(&from.x, &far.x, h->end, &point.x, 0x2FFFF, 0, &kind) == 1) {
            if (((u16)kind & mask) && !(h->def->blockMask & 8)) {
                *k = (((u32)(kind & 0xFFFF0000) >> 16) & 0xF00) >> 8;
                if (kind & 2) {
                    if (D_004747C1[*k * 0x60] == 0) {
                        r = 1;
                    }
                } else {
                    r = 2;
                    *k += 0x10;
                }
                to = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
                if (o != NULL && (kind & 0x4000) && ((s16 (*)[0x20])D_004776E0)[gOptionsRoom[0]][*k] != 0) {
                    ((u8 *)o)[0x11B] |= 1;
                }
            } else {
                to = *(Vec3 *)h->end;
                h->result = 1;
                *done = 1;
            }
        }
    }
    if ((h->flags & 0x20) && Grid_FirstTriangleHit(&from.x, &to.x, &hitPoint.x, &normal.x, 0, 0, &kind2) == 1) {
        far = hitPoint;
        h->result = 2;
        *done = 1;
        r = 0;
        if (o->kind == 9 && kind2 == 0x81) {
            o->unk188 = 1;
        }
        reach = flvecCalcDistance(&from.x, &far.x);
        angle *= reach / (f32)(u32)s->reach;
    }
    if (Hit_SweepAngle(angle, reach, (HitSweep *)h, &from, &dir) != 0) {
        h->result = 0;
        r = 0;
        *done = 1;
    } else if (h->result != 0 && !(h->def->blockMask & (1 << h->result))) {
        Eff_SpawnPlayerHitByFloor((ContactBasisHit *)h, &hitPoint.x, &point.x, &normal.x, kind2);
    }
    if (*done != 0) {
        h->unk28++;
    }
    return r;
}
