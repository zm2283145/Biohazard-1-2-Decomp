// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* BOTH GAMES | game > combat > hit shapes > overlap_tests.c */
/* Tests of whether two hit shapes overlap, and the push that separates them: sphere against sphere, capsule against
   sphere
   and capsule against capsule, plus the small vector helpers they share.

   Every test returns 1 when the shapes overlap and then writes in `push` the move that takes the first shape out of the
   second (test_capsule_capsule_overlap moves the second out of the first, as its draft computes it). The caller,
   resolve_body_overlap in actor_pushing.c, picks the test by what the two actors' shapes are. File 2's versions of the
   first two tests take their arguments in another order, which is why hit_shapes.h declares them twice. */

#include "common.h"
#include "gamedecl.h"
#include "vu0.h"
#include "hit_shapes.h"

void func_003404F0(f32 *out, const f32 *a, const f32 *b);        /* vector add: out = a + b (SUBMAIN.BIN) */
void Vec3_Sub(f32 *out, const f32 *to, const f32 *from);    /* vector subtract: out = to - from (SUBMAIN.BIN) */

#ifdef VERSION_F2
/* Tests two spheres; when they overlap, writes in `push` the move that takes sphere A out of sphere B (nothing when the
   centres coincide) and returns 1.
   File 2 only. */
s32 test_sphere_overlap(const f32 *centerA, const f32 *centerB, f32 radiusA, f32 radiusB, f32 *push) {
    f32 away[3];
    f32 distance = flvecCalcDistance(centerA, centerB);
    f32 reach = radiusA + radiusB;
    s32 result = 0;

    if (distance <= reach) {
        if (distance > D_00239E88) {
            Vec3_Sub(away, centerA, centerB);
            Vec3_Scale(push, away, (reach - distance) / distance);
        } else {
            push[2] = 0.0f;
            push[1] = 0.0f;
            push[0] = 0.0f;
        }
        result = 1;
    }
    return result;
}
#else
/* Tests two spheres; when they overlap, writes in `push` the move that takes sphere A out of sphere B (nothing when the
   centres coincide) and returns 1.
   File 1 only. */
u8 test_sphere_overlap(f32 radiusA, f32 radiusB, f32 *centerA, f32 *centerB, f32 *push) {
    f32 away[3];
    f32 distance = flvecCalcDistance(centerA, centerB);
    f32 reach = radiusA + radiusB;

    if (distance <= reach) {
        if (distance > D_00239E88) {
            Vec3_Sub(away, centerA, centerB);
            Vec3_Scale(push, away, (reach - distance) / distance);
        } else {
            push[2] = 0.0f;
            push[1] = 0.0f;
            push[0] = 0.0f;
        }
        return 1;
    }
    return 0;
}
#endif

/* Tests a capsule against a sphere (given by its radius and centre); when they overlap, writes in `push` the move that
   takes the capsule out of the sphere: sideways along the capsule's perpendicular, or away from the nearer end.
   Returns 1 on overlap. File 1's takes the radius first and returns a byte.
   match: the axis is copied as one struct, and the sum of the radii is negated in place when the push goes the other
   way.
   Both games. */
#ifdef VERSION_F2
s32 test_capsule_sphere_overlap(HitShape *capsule, const f32 *center, f32 *push, f32 radius) {
#else
u8 test_capsule_sphere_overlap(HitShape *capsule, const f32 *center, f32 *push, f32 radius) {
#endif
    f32 axis[3];
    f32 toCenter[3];
    f32 side[3];
    f32 normal[3];
    f32 foot[3];
    f32 reach;
    f32 distance;

    *(Vec3 *)axis = *(Vec3 *)capsule->axis;
    Vec3_Sub(toCenter, capsule->start, center);
    flvecOuterProduct(side, axis, toCenter);
    flvecOuterProduct(normal, axis, side);
    flvecNormalize(normal);
    reach = capsule->radius + radius;
    distance = flvecInnerProduct(normal, toCenter);
    if (!(flAbs(distance) <= reach)) {
        return 0;
    }
    Vec3_Scale(side, normal, distance);
    func_003404F0(foot, center, side);
    Vec3_Sub(toCenter, foot, capsule->start);
    if (flvecInnerProduct(toCenter, axis) < 0.0f) {
        Vec3_Sub(toCenter, capsule->start, center);
        distance = flvecCalcLength(toCenter);
        if (!(distance <= reach)) {
            return 0;
        }
        flvecNormalize(toCenter);
        Vec3_Scale(push, toCenter, reach - distance);
        return 1;
    }
    Vec3_Sub(toCenter, foot, capsule->end);
    axis[0] = -axis[0];
    axis[1] = -axis[1];
    axis[2] = -axis[2];
    if (flvecInnerProduct(toCenter, axis) < 0.0f) {
        Vec3_Sub(toCenter, capsule->end, center);
        distance = flvecCalcLength(toCenter);
        if (!(distance <= reach)) {
            return 0;
        }
        flvecNormalize(toCenter);
        Vec3_Scale(push, toCenter, reach - distance);
        return 1;
    }
    if (distance < 0.0f) {
        reach = -reach;
    }
    Vec3_Scale(push, normal, reach - distance);
    return 1;
}

#define EPSILON 0.001f
#define Vec3_Add func_003404F0
void func_003404F0(f32 *out, const f32 *a, const f32 *b);

/* Tests capsule A against capsule B (their radii added): returns 1 when they overlap, and writes in `push` the move
   that takes B out of A. It looks at where the two axes come closest: for parallel
   axes by their distance and their ends, otherwise at the closest points, each clamped to its own segment
   (regionA and regionB are 0, 1 or 2: before the segment, along it, past its end).
   Both games. */
u8 test_capsule_capsule_overlap(HitShape *a, HitShape *b, f32 *push) {
    Vec3 dirA;
    Vec3 dirB;
    Vec3 d;
    Vec3 c;
    Vec3 p;
    Vec3 q;
    f32 dotA;
    u8 regionA;
    f32 reach;
    f32 cosine;
    f32 len2;
    f32 dotB;
    f32 dist;
    f32 alongA;
    f32 alongB;
    f32 len;
    Vec3 n;
    f32 lengthB;
    f32 dotASquared;
    f32 lengthA;
    u8 regionB;

    reach = a->radius + b->radius;
    lengthA = 2.0f * (a->boundRadius - a->radius);
    if (lengthA < EPSILON) {
        lengthA = EPSILON;
    }
    lengthB = 2.0f * (b->boundRadius - b->radius);
    if (lengthB < EPSILON) {
        lengthB = EPSILON;
    }
    dirA.x = a->axis[0] / lengthA;
    dirA.y = a->axis[1] / lengthA;
    dirA.z = a->axis[2] / lengthA;
    dirB.x = b->axis[0] / lengthB;
    dirB.y = b->axis[1] / lengthB;
    dirB.z = b->axis[2] / lengthB;
    cosine = flvecInnerProduct(&dirA.x, &dirB.x);
    if (1.0f - flAbs(cosine) < EPSILON) {
        /* parallel */
        Vec3_Sub(&d.x, b->start, a->start);
        dotA = flvecInnerProduct(&d.x, &dirA.x);
        dotASquared = dotA * dotA;
        len = flvecInnerProduct(&d.x, &d.x) - dotASquared;
        if (len < 0.0f) {
            return 0;
        }
        dist = Math_SafeSqrt(len);
        if (!(dist <= reach)) {
            return 0;
        }
        if (dist < EPSILON) {
            c.x = 5.0f + dirA.x;
            c.y = dirA.y;
            c.z = dirA.z;
            flvecOuterProduct(&n.x, &dirA.x, &c.x);
            if (flAbs(n.x) < EPSILON && flAbs(n.y) < EPSILON && flAbs(n.z) < EPSILON) {
                c.y += 5.0f;
                flvecOuterProduct(&n.x, &dirA.x, &c.x);
            }
            flvecNormalize(&n);
            Vec3_Scale(&n.x, &n.x, reach);
        } else {
            Vec3_Scale(&n.x, &dirA.x, dotA);
            Vec3_Add(&p.x, a->start, &n.x);
            Vec3_Sub(&n.x, b->start, &p.x);
            len = reach - dist;
            len /= dist;
            Vec3_Scale(&n.x, &n.x, len);
        }
        if (dotA < 0.0f) {
            Vec3_Sub(&c.x, b->end, a->start);
            dotB = flvecInnerProduct(&c.x, &dirA.x);
            if (!(dotB < 0.0f)) {
                flvecCopy(push, &n.x);
                return 1;
            }
            if (dotA < dotB) {
                len = flvecCalcLength(&c.x);
                if (len <= reach) {
                    Vec3_Scale(push, &c.x, (reach - len) / len);
                    return 1;
                }
                return 0;
            }
            len = flvecCalcLength(&d.x);
            if (len <= reach) {
                Vec3_Scale(push, &d.x, (reach - len) / len);
                return 1;
            }
            return 0;
        }
        if (dotA <= lengthB) {
            flvecCopy(push, &n.x);
            return 1;
        }
        Vec3_Sub(&c.x, a->end, b->start);
        dotB = flvecInnerProduct(&c.x, &dirB.x);
        if (dotB <= lengthB) {
            flvecCopy(push, &n.x);
            return 1;
        }
        if (dotA < dotB) {
            len = dist * dist;
            len = Math_SafeSqrt(len + dotASquared);
            if (len <= reach) {
                Vec3_Scale(push, &d.x, (reach - len) / len);
                return 1;
            }
            return 0;
        }
        len = Math_SafeSqrt(dist * dist + dotB * dotB);
        if (len <= reach) {
            Vec3_Scale(push, &c.x, (reach - len) / len);
            return 1;
        }
        return 0;
    }
    Vec3_Sub(&d.x, b->start, a->start);
    dotA = flvecInnerProduct(&d.x, &dirA.x);
    dotB = flvecInnerProduct(&d.x, &dirB.x);
    len = 1.0f - cosine * cosine;
    alongA = (dotA - dotB * cosine) / len;
    alongB = (dotA * cosine - dotB) / len;
    if (alongA < 0.0f) {
        regionA = 0;
    } else if (alongA <= lengthA) {
        regionA = 1;
    } else {
        regionA = 2;
    }
    if (alongB < 0.0f) {
        regionB = 0;
    } else if (alongB <= lengthB) {
        regionB = 1;
    } else {
        regionB = 2;
    }
    switch (regionA) {
    case 0:
        find_closest_point_on_segment(lengthB, b->start, b->end, &dirB.x, a->start, &p.x);
        Vec3_Sub(&d.x, &p.x, a->start);
        len = flvecCalcLength(&d.x);
        switch (regionB) {
        case 0:
            find_closest_point_on_segment(lengthA, a->start, a->end, &dirA.x, b->start, &q.x);
            Vec3_Sub(&c.x, b->start, &q.x);
            len2 = flvecCalcLength(&c.x);
            if (len < len2) {
                if (len <= reach) {
                    scale_push_to_depth(reach, len, &d.x, push);
                    return 1;
                }
                return 0;
            }
            if (len2 <= reach) {
                scale_push_to_depth(reach, len2, &c.x, push);
                return 1;
            }
            return 0;
        case 1:
            if (len <= reach) {
                scale_push_to_depth(reach, len, &d.x, push);
                return 1;
            }
            return 0;
        case 2:
            find_closest_point_on_segment(lengthA, a->start, a->end, &dirA.x, b->end, &q.x);
            Vec3_Sub(&c.x, b->end, &q.x);
            len2 = flvecCalcLength(&c.x);
            if (len < len2) {
                if (len <= reach) {
                    scale_push_to_depth(reach, len, &d.x, push);
                    return 1;
                }
                return 0;
            }
            if (len2 <= reach) {
                scale_push_to_depth(reach, len2, &c.x, push);
                return 1;
            }
            return 0;
        }
        break;
    case 1:
        switch (regionB) {
        case 0:
            find_closest_point_on_segment(lengthA, a->start, a->end, &dirA.x, b->start, &p.x);
            Vec3_Sub(&d.x, b->start, &p.x);
            len = flvecCalcLength(&d.x);
            if (len <= reach) {
                scale_push_to_depth(reach, len, &d.x, push);
                return 1;
            }
            return 0;
        case 1:
            Vec3_Scale(&d.x, &dirA.x, alongA);
            Vec3_Add(&p.x, a->start, &d.x);
            Vec3_Scale(&d.x, &dirB.x, alongB);
            Vec3_Add(&q.x, b->start, &d.x);
            Vec3_Sub(&d.x, &q.x, &p.x);
            len = flvecCalcLength(&d.x);
            if (len <= reach) {
                if (len < EPSILON) {
                    flvecOuterProduct(&d.x, &dirA.x, &dirB.x);
                    Vec3_Scale(push, &d.x, reach);
                } else {
                    scale_push_to_depth(reach, len, &d.x, push);
                }
                return 1;
            }
            return 0;
        case 2:
            find_closest_point_on_segment(lengthA, a->start, a->end, &dirA.x, b->end, &p.x);
            Vec3_Sub(&d.x, b->end, &p.x);
            len = flvecCalcLength(&d.x);
            if (len <= reach) {
                scale_push_to_depth(reach, len, &d.x, push);
                return 1;
            }
            return 0;
        }
        /* fall through */
    case 2:
        find_closest_point_on_segment(lengthB, b->start, b->end, &dirB.x, a->end, &p.x);
        Vec3_Sub(&d.x, &p.x, a->end);
        len = flvecCalcLength(&d.x);
        switch (regionB) {
        case 0:
            find_closest_point_on_segment(lengthA, a->start, a->end, &dirA.x, b->start, &q.x);
            Vec3_Sub(&c.x, b->start, &q.x);
            len2 = flvecCalcLength(&c.x);
            if (len < len2) {
                if (len <= reach) {
                    scale_push_to_depth(reach, len, &d.x, push);
                    return 1;
                }
                return 0;
            }
            if (len2 <= reach) {
                scale_push_to_depth(reach, len2, &c.x, push);
                return 1;
            }
            return 0;
        case 1:
            if (len <= reach) {
                scale_push_to_depth(reach, len, &d.x, push);
                return 1;
            }
            return 0;
        case 2:
            find_closest_point_on_segment(lengthA, a->start, a->end, &dirA.x, b->end, &q.x);
            Vec3_Sub(&c.x, b->end, &q.x);
            len2 = flvecCalcLength(&c.x);
            if (len < len2) {
                if (len <= reach) {
                    scale_push_to_depth(reach, len, &d.x, push);
                    return 1;
                }
                return 0;
            }
            if (len2 <= reach) {
                scale_push_to_depth(reach, len2, &c.x, push);
                return 1;
            }
            return 0;
        }
        break;
    }
    return 0;
}

#undef Vec3_Add
#undef EPSILON

/* Makes `push` the vector `direction` (which is `distance` long) stretched to the depth of the overlap, `reach` -
   `distance`. Leaves `push` alone when `distance` is 0.
   Both games. */
void scale_push_to_depth(f32 reach, f32 distance, f32 *direction, f32 *push) {
    if (distance != 0.0f) {
        reach -= distance;
        if (distance < D_00239E88) {
            distance = D_00239E88;
        }
        Vec3_Scale(push, direction, reach / distance);
    }
}

/* Gives the point of the segment from `start` to `end` (along `dir`, `length` long) that lies closest to `point`.
   Both games. */
void find_closest_point_on_segment(f32 length, f32 *start, f32 *end, f32 *dir, f32 *point, f32 *out) {
    Vec3 offset;
    f32 along;

    Vec3_Sub(&offset.x, point, start);
    along = flvecInnerProduct(&offset.x, dir);
    if (along < 0.0f) {
        flvecCopy(out, start);
        return;
    }
    if (!(along <= length)) {
        flvecCopy(out, end);
        return;
    }
    Vec3_Scale(&offset.x, dir, along);
    func_003404F0(out, start, &offset.x);
}

/* get_push_past_sphere: collision, push out of sphere along.
   Works out how to push a point forward along `dir` until it is clear of a sphere (radius `radius`, centre `center`):
   writes the push in `out` and returns 1, or returns 0 when the point is already past the sphere (further along `dir`
   than the centre by more than the radius). The only caller, Face_UpdateEyes (player.c), uses it to push an eye's
   look-target out of the head sphere (bone 0x15).
   Both games. */
s32 get_push_past_sphere(f32 *p, f32 *center, f32 *dir, f32 *out, f32 radius) {
    f32 toCenter[3];
    f32 unitDir[3];
    f32 along;

    Vec3_Sub(toCenter, center, p);
    flvecCopy(unitDir, dir);
    flvecNormalize(unitDir);
    along = flvecInnerProduct(unitDir, toCenter);
    if (along <= 0.0f && !(-along <= radius)) {
        return 0;
    }
    along += radius;
    Vec3_Scale(out, unitDir, along);
    return 1;
}

/* Tests a sphere against a cone (from `coneApex` along `coneAxis`, `coneLength` long and `coneHalfWidth` wide at its
   open end): returns 1 when they touch and writes the contact offset in `outContact`.
   Both games. */
s32 resolve_directed_angular_volume_contact_point_candidate(
    f32 *sphereCenter, f32 *coneApex, f32 *coneAxis, f32 *outContact,
    f32 sphereRadius, f32 coneLength, f32 coneHalfWidth) {
    f32 sinA;
    f32 cosA;
    Vec3 dir;
    Vec3 toSphere;
    Vec3 shifted;
    Vec3 step;
    Vec3 perp;
    s32 hit = 0;
    f32 dot1;
    f32 cosSq;
    f32 sinSq;
    f32 toSphereLenSq;
    f32 dot2;
    f32 rSq;
    f32 toSphereLenSq2;
    f32 proj;
    f32 perpLen;
    f32 along;
    f32 dist;
    f32 invPerp;

    if (sphereCenter == NULL || coneApex == NULL || coneAxis == NULL) {
        return 0;
    }
    if (sphereRadius <= 0.0f || coneLength <= 0.0f || coneHalfWidth <= 0.0f) {
        return 0;
    }
    flSinCos(&sinA, &cosA, flArcTan2(coneHalfWidth, coneLength));
    if (0.0f == sinA || 0.0f == cosA) {
        return 0;
    }
    if (!(flvecCalcDistance(sphereCenter, coneApex) <= sphereRadius + coneLength / cosA)) {
        return 0;
    }
    dir = *(Vec3 *)coneAxis;
    flvecNormalize(&dir);
    Vec3_Sub(&toSphere.x, sphereCenter, coneApex);
    Vec3_Scale(&shifted.x, &dir.x, sphereRadius / sinA);
    func_003404F0(&shifted.x, &shifted.x, &toSphere.x);
    dot1 = flvecInnerProduct(&shifted, &dir);
    toSphereLenSq = shifted.x * shifted.x + shifted.y * shifted.y + shifted.z * shifted.z;
    cosSq = cosA * cosA;
    if (dot1 > 0.0f && !(dot1 * dot1 < toSphereLenSq * cosSq)) {
        sinSq = sinA * sinA;
        toSphereLenSq = toSphere.x * toSphere.x + toSphere.y * toSphere.y + toSphere.z * toSphere.z;
        dot2 = -flvecInnerProduct(&toSphere, &dir);
        if (dot2 > 0.0f && !(dot2 * dot2 < toSphereLenSq * sinSq)) {
            hit = toSphereLenSq <= sphereRadius * sphereRadius;
        } else {
            hit = 1;
        }
    }
    if (hit) {
        rSq = sphereRadius * sphereRadius;
        toSphereLenSq2 = toSphere.x * toSphere.x + toSphere.y * toSphere.y + toSphere.z * toSphere.z;
        if (toSphereLenSq2 <= rSq) {
            Vec3_Scale(&step.x, &toSphere.x, -(sphereRadius / Math_SafeSqrt(toSphereLenSq)));
            func_003404F0(outContact, sphereCenter, &step.x);
        } else {
            proj = flvecInnerProduct(&toSphere, &dir);
            if (!(proj * proj < toSphereLenSq2 * cosSq) && proj > 0.0f) {
                Vec3_Scale(&step.x, &toSphere.x, -(sphereRadius / Math_SafeSqrt(toSphereLenSq)));
                func_003404F0(outContact, sphereCenter, &step.x);
            } else {
                perpLen = Math_SafeSqrt(flAbs(toSphereLenSq2 - proj * proj));
                along = cosA * proj + sinA * perpLen;
                dist = along - Math_SafeSqrt(rSq + (along * along - toSphereLenSq2));
                invPerp = sinA / perpLen;
                Vec3_Scale(&perp.x, &dir.x, -proj);
                func_003404F0(&perp.x, &perp.x, &toSphere.x);
                outContact[0] = dist * (cosA * dir.x + invPerp * perp.x);
                outContact[1] = dist * (cosA * dir.y + invPerp * perp.y);
                outContact[2] = dist * (cosA * dir.z + invPerp * perp.z);
            }
        }
        return 1;
    }
    return 0;
}
