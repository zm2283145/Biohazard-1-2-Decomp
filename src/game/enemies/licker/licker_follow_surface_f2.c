// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > licker > licker_follow_surface_f2.c */
#include "common.h"
/* The licker going round the edges of the surface it clings to. */

#ifdef VERSION_F2
#include "licker_follow_surface_f2.h"

#define MOTION_CRAWL_RIGHT 10
#define MOTION_CRAWL_LEFT 11
#define TURN_STEP VER(15, 12)

/* Remembers what the licker was doing and starts turning onto another surface, at the given sub-step.
   File 2 only. */
static inline void start_surface_turn(Thing *t, s32 step) {
    SpiderTail *v = (SpiderTail *)t;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->motion;
    t->act[3] = t->act[1];
    t->act[1] = TURN_STEP;
    t->act[2] = step;
}

/* Turns the licker along the line between two points; when it crawls sideways, a quarter turn off it.
   File 2 only. */
static inline void face_along(Thing *t, f32 *from, f32 *to) {
    if (t->motion == MOTION_CRAWL_RIGHT) {
        t->rot[1] = func_00346C50(from, to) + 0x4000;
    } else if (t->motion == MOTION_CRAWL_LEFT) {
        t->rot[1] = func_00346C50(from, to) - 0x4000;
    } else {
        t->rot[1] = func_00346C50(from, to);
    }
}

/* Follows the surface the licker clings to round a corner, or goes back to the last place that held it.
   File 2 only. */
/* match: `goto align` as in GiantSpider_FollowSurfaceEdge: the three probes share one end. */
void Licker_FollowSurfaceEdge(Thing *t) {
    SpiderTail *v = (SpiderTail *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 innerEnd;
    Vec3 start;
    Vec3 innerStart;
    Vec3 step;
    Vec3 origin = {0};
    f32 matrix[16];
    f32 q[4];
    f32 length;
    f32 radius;
    f32 inset = 20.0f;
    s16 angle;
    u8 side;

#ifdef VERSION_F2
    if (t->pickup & 1) {
        return;
    }
#endif
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    end = *(Vec3 *)t->vel;
    if (t->motion == MOTION_CRAWL_RIGHT || t->motion == MOTION_CRAWL_LEFT) {
        Vec3_Scale(&step.x, &end.x, 60.0f / length);
        radius = 51.0f;
    } else {
        Vec3_Scale(&step.x, &end.x, 100.0f / length);
        radius = 101.0f;
    }
    end.x += step.x + (t->pos[0] + v->refVec.x);
    end.y += step.y + (t->pos[1] + v->refVec.y);
    end.z += step.z + (t->pos[2] + v->refVec.z);
    if (end.y < v->lowerHeight) {
        start_surface_turn(t, 2);
        face_along(t, &origin.x, &v->refVec.x);
        t->pos[1] = v->lowerHeight + radius;
        Licker_BuildMatrixAndMove(t);
        t->tellOthers = 7;
        return;
    }
    if (!(end.y <= v->upperHeight)) {
        start_surface_turn(t, 3);
        face_along(t, &v->refVec.x, &origin.x);
        t->pos[1] = v->upperHeight - radius;
        Licker_BuildMatrixAndMove(t);
        t->tellOthers = 7;
        return;
    }
    innerEnd.x = end.x - v->refVec.x * inset;
    innerEnd.y = end.y - v->refVec.y * inset;
    innerEnd.z = end.z - v->refVec.z * inset;
    func_003404F0(&start.x, t->prevPos, &v->refVec.x);
    innerStart.x = start.x - v->refVec.x * inset;
    innerStart.y = start.y - v->refVec.y * inset;
    innerStart.z = start.z - v->refVec.z * inset;

    if (Grid_ShortenSegment(&start.x, &end.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            start_surface_turn(t, 0);
            side = 2;
            goto align;
        }
    }
    if (Grid_ShortenSegment(&end.x, &innerEnd.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            side = 1;
            goto align;
        }
    }
    if (Grid_ShortenSegment(&innerEnd.x, &innerStart.x, &hit.x, &normal.x, -1, 0, &kind)) {
        if ((kind & 1) && (kind & 0x100000)) {
            start_surface_turn(t, 1);
            side = 3;
            goto align;
        }
    }
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
    Enemy_ForgetTargets(t);
    Licker_SnapToSurface(t);
    LICKER_CHANGE_ACTION(t, 1, 0);
    return;

align:
    if (side == 1) {
        Vec3_Sub(&v->contact.x, &hit.x, &step.x);
        v->refVec = normal;
        build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignQuat, &v->refVec.x, (s8)t->posture);
        return;
    }
    if (side == 2) {
        face_along(t, &normal.x, &origin.x);
        t->pos[0] = hit.x + normal.x * radius;
        t->pos[1] = hit.y + normal.y * radius;
        t->pos[2] = hit.z + normal.z * radius;
    } else if (side == 3) {
        face_along(t, &origin.x, &normal.x);
        t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
        t->pos[1] = hit.y - (innerEnd.y - end.y) - normal.y * radius;
        t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
    }
    Licker_BuildMatrixAndMove(t);
    build_direction_pair_quaternion_from_normalized_sum_candidate(&v->refVec.x, &normal.x, q);
    flQuatCnv(q, matrix);
    if (matrix[8] == 1.0f) {
        matrix[8] = D_00239E30;
    }
    angle = (s16)(0.5f + 65536.0f * flArcSin(matrix[8]) / kTwoPi);
    t->rot[1] += (s16)(angle & 0xFFFF);
    v->contact = hit;
    v->refVec = normal;
    t->tellOthers = 7;
}

#endif
