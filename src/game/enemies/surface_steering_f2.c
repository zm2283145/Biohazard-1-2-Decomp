// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > surface_steering_f2.c */
#define UPSTREAM_F2_PORT 1
/* How File 2's scissortail and licker turn away from what is in their way on a wall. */

#include "common.h"
#include "surface_steering_f2.h"

/* The product, the first one first.
   File 2 only. */
static inline f32 F32_Times(f32 a, f32 b) {
    return a * b;
}

/* Turns away from a wall, or from the lower end of the one it is on, along it.
   Runs when Enemy_FlyChaseA, Enemy_FlyChaseB and Scissortail_WalkRoute call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Scissortail_SteerOffSurface(ActorF2 *o) {
    f32 len;
    f32 reach;
    Vec3 to;
    Vec3 out;
    Vec3 norm;
    Vec3 a;
    Vec3 b;
    s32 what;
    s16 hit = 0;
    s16 turn;

    if (o->unkC56 & 2) {
        return;
    }
    if (D_0071A069[o->set].v != 0) {
        return;
    }
    len = flvecCalcLength(o->velocity);
    if (len <= 0.0f) {
        return;
    }
    reach = 2.0f * (101.0f * o->scaleZ);
    Vec3_Scale((f32 *)&to, o->velocity, reach / len);
    func_003404F0(&to, &to, o->pos);
    a.x = o->pos[0] - F32_Times(o->unkD18, 20.0f);
    a.y = o->pos[1];
    a.z = o->pos[2] - F32_Times(o->unkD20[0], 20.0f);
    b.x = to.x - F32_Times(o->unkD18, 20.0f);
    b.y = to.y;
    b.z = to.z - F32_Times(o->unkD20[0], 20.0f);
    if (o->unkBBB == 1 && to.y < o->unkD40) {
        hit = 1;
        to = *(Vec3 *)o->pos;
        to.y -= reach;
    } else if (Grid_ShortenSegment(o->pos, &to, &out, &norm, -1, 0, &what) != 0 && (what & 1) && (what & 0x100000)) {
        Vec3_Scale((f32 *)&to, (f32 *)&norm, -reach);
        func_003404F0(&to, &to, o->pos);
        hit = 1;
    } else if (Grid_ShortenSegment(&b, &a, &out, &norm, -1, 0, &what) != 0 && (what & 1) && (what & 0x100000)) {
        Vec3_Scale((f32 *)&to, (f32 *)&norm, reach);
        func_003404F0(&to, &to, o->pos);
        hit = 1;
    }
    if (hit) {
        turn = heading_to_target_aligned(o, &to) - o->rot[1];
        if (turn >= -0x1000 && turn <= 0x1000) {
            o->rot[1] += S16_ClampAbs(turn, o->unkBF6);
        } else if (turn > -0x4000 && turn < -0x1000) {
            o->rot[1] += S16_ClampAbs(turn + 0x2000, o->unkBF6);
        } else if (turn > 0x1000 && turn < 0x4000) {
            o->rot[1] += S16_ClampAbs(turn - 0x2000, o->unkBF6);
        }
    }
}

/* Turns away from a wall, or from an end of the one it is on. Returns 1 when it had to.
   Runs when Licker_ChaseRunStep, Licker_ChaseWalkStep and Licker_WalkRouteStep call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s8 Licker_SteerOffSurface(WallWalker *o) {
    f32 to[3];
    f32 hit[3];
    f32 normal[3];
    f32 from[3];
    f32 side[3];
    s32 kind;
    s8 turn = 0;
    f32 len;
    f32 far;

    if (o->flags & 1) {
        return 0;
    }
    len = flvecCalcLength(o->velocity);
    if (len <= 0.0f) {
        return 0;
    }
    far = 2.0f * (101.0f * o->size);
    Vec3_Scale(to, o->velocity, far / len);
    func_003404F0(to, to, o->pos);
    from[0] = o->pos[0] - F32_Times(o->ahead.x, 20.0f);
    from[1] = o->pos[1];
    from[2] = o->pos[2] - F32_Times(o->ahead.z, 20.0f);
    side[0] = to[0] - F32_Times(o->ahead.x, 20.0f);
    side[1] = to[1];
    side[2] = to[2] - F32_Times(o->ahead.z, 20.0f);
    if (o->wall == 1 && to[1] < o->bottom) {
        turn = 1;
        *(Vec3 *)to = *(Vec3 *)o->pos;
        to[1] -= far;
    } else if (o->wall == 1 && to[1] > o->top) {
        turn = 1;
        *(Vec3 *)to = *(Vec3 *)o->pos;
        to[1] += far;
    } else if (Grid_ShortenSegment(o->pos, to, hit, normal, -1, 0, &kind) && (kind & 1) && (kind & 0x100000)) {
        Vec3_Scale(to, normal, -far);
        func_003404F0(to, to, o->pos);
        turn = 1;
    } else if (Grid_ShortenSegment(side, from, hit, normal, -1, 0, &kind) && (kind & 1) && (kind & 0x100000)) {
        Vec3_Scale(to, normal, far);
        func_003404F0(to, to, o->pos);
        turn = 1;
    }
    if (turn) {
        o->rot[1] += S16_ClampAbs((s16)Licker_GetHeadingToPoint(o, to) - o->rot[1], o->maxTurn);
    }
    return turn;
}
