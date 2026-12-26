// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > scissortail > scissortail_follow_surface_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* The scissortail going round the edges of the surface it clings to.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "gamedecl.h"
#include "scissortail.h"
#include "scissortail_follow_surface.h"

/* Whether it must stay on its surface (File 2: mark 2 of its pickup byte; File 1: hasGoal 1, set at set-up in the
   Outbreak scenario's room 0x12), and the step of action 1 that turns onto another one (File 2 11, File 1 15). */
#ifdef VERSION_F2
#define MUST_NOT_TURN(t) ((t)->pickup & 2)
#define TURN_STEP 11
#else
#define MUST_NOT_TURN(t) ((t)->hasGoal == 1)
#define TURN_STEP 15
#endif

/* Remembers what the scissortail was doing and starts turning onto another surface, at the given piece of its
   surface-turn step (Scissortail_StepSurfaceTurn). Scissortail_FollowSurfaceEdge calls it when it meets a new surface.
   Name: worked out from what it does (an early name, still in lower case).
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
static inline void start_surface_turn(Thing *t, s32 step) {
    ScissortailWork *v = (ScissortailWork *)t;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    v->savedMotion = t->motion;
    t->act[3] = t->act[1];
    t->act[1] = TURN_STEP;
    t->act[2] = step;
}

/* Follows the wall the scissortail clings to round a corner, or goes back to the last place that held it, so you see
   it crawl over walls and round their edges without falling off. Scissortail_Update runs it every frame it walks or
   chases on a wall. When it meets the corner at a slant it turns by an eighth of a turn first, if there is room on
   that side.
   Steps: it looks 101 game units (times its size) ahead along the way it moves. Below the floor's height: it steps
   down onto the floor (surface-turn piece 2, straight on, or pieces 12 and 22 at a slant). Else it tests three lines,
   one after another, each kept 20 game units into the wall: the way ahead (a wall in front: piece 0, side 2), down
   into the wall at the end (still on its wall: side 1), and back along the wall (round the wall's edge: piece 1, side
   3). Then it turns: straight on when the new surface is within 0x1000 (about 22 degrees) of its heading; an eighth
   of a turn (0x2000) at a slant within 0x3000 or 0x4000 (about 67 or 90 degrees), placed 1.4 times nearer. With no
   surface found it goes back to where it was, forgets its targets, sticks to the wall again and holds (step 4).
   Code note: written with `goto align`, as GiantSpider_FollowSurfaceEdge is, so the rebuilt code is the same (match:
   `goto align` as in GiantSpider_FollowSurfaceEdge: the probes share one end).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
#if 0
void Scissortail_FollowSurfaceEdge(Thing *t) {
    ScissortailWork *v = (ScissortailWork *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 away;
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
    s16 yaw;
    s16 turn;
    u8 side;

    if (MUST_NOT_TURN(t)) { /* it must stay where it is */
        return;
    }
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    /* The point 101 game units (times its size) ahead of it, along the way it moves, just off the wall. */
    radius = 101.0f * t->scale[2];
    end = *(Vec3 *)t->vel;
    Vec3_Scale(&step.x, &end.x, radius / length);
    end.x += step.x + (t->pos[0] + v->surfaceNormal[0]);
    end.y += step.y + (t->pos[1] + v->surfaceNormal[1]);
    end.z += step.z + (t->pos[2] + v->surfaceNormal[2]);
    /* Below the floor: step down onto the floor. */
    if (end.y < v->floorY) {
        start_surface_turn(t, 2);
        yaw = func_00346C50(&origin.x, v->surfaceNormal);
        turn = yaw - t->rot[1];
        if (turn >= -0x1000 && turn <= 0x1000) {
            t->rot[1] = yaw;
            t->pos[1] = v->floorY + radius;
            Scissortail_BuildMatrixAndMove(t);
            t->tellOthers = 7;
            return;
        } else if (turn > -0x3000 && turn < -0x1000) {
            if (probe_sideways_and_turn(t, yaw, 0)) {
                return;
            }
            t->act[2] += 10;
            t->rot[1] = yaw + 0x2000;
            radius /= 1.4f;
            t->pos[1] = v->floorY + radius;
            Scissortail_BuildMatrixAndMove(t);
            t->tellOthers = 7;
            return;
        } else if (turn > 0x1000 && turn < 0x3000) {
            if (probe_sideways_and_turn(t, yaw, 1)) {
                return;
            }
            t->act[2] += 20;
            t->rot[1] = yaw - 0x2000;
            radius /= 1.4f;
            t->pos[1] = v->floorY + radius;
            Scissortail_BuildMatrixAndMove(t);
            t->tellOthers = 7;
            return;
        }
    }
    /* The three lines, each kept 20 game units (inset) into the wall. */
    innerEnd.x = end.x - v->surfaceNormal[0] * inset;
    innerEnd.y = end.y - v->surfaceNormal[1] * inset;
    innerEnd.z = end.z - v->surfaceNormal[2] * inset;
    func_003404F0(&start.x, t->prevPos, v->surfaceNormal);
    innerStart.x = start.x - v->surfaceNormal[0] * inset;
    innerStart.y = start.y - v->surfaceNormal[1] * inset;
    innerStart.z = start.z - v->surfaceNormal[2] * inset;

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
    /* No surface ahead: back to where it was, stuck to the wall, holding still (step 4). */
    *(Vec3 *)t->pos = *(Vec3 *)t->prevPos;
    Enemy_ForgetTargets(t);
    snap_actor_to_support((DrawObjFull *)t);
    Scissortail_SetAction(t, 1, 4);
    return;

align:
    /* Side 1, still on its wall: keep the point and the wall's out direction, lined up with it. */
    if (side == 1) {
        Vec3_Sub(v->surfacePoint, &hit.x, &step.x);
        *(Vec3 *)v->surfaceNormal = normal;
        build_up_alignment_quaternion_for_one_or_two_modes_candidate(v->alignment, v->surfaceNormal, (s8)t->posture);
        return;
    }
    /* Side 2, a wall ahead: face along it, straight on or at a slant (if there is room to step sideways). */
    if (side == 2) {
        yaw = func_00346C50(&normal.x, &origin.x);
        away = normal;
        turn = yaw - t->rot[1];
        if (turn >= -0x1000 && turn <= 0x1000) {
            t->rot[1] = yaw;
            t->pos[0] = hit.x + away.x * radius;
            t->pos[2] = hit.z + away.z * radius;
        } else if (turn > -0x4000 && turn < -0x1000) {
            if (Scissortail_CanStepSideways(
                    t, yaw, 0, &normal.x)) {
                return;
            }
            t->act[2] += 10;
            t->rot[1] = yaw + 0x2000;
            radius /= 1.4f;
            t->pos[0] = hit.x + away.x * radius;
            t->pos[2] = hit.z + away.z * radius;
        } else if (turn > 0x1000 && turn < 0x4000) {
            if (Scissortail_CanStepSideways(
                    t, yaw, 1, &normal.x)) {
                return;
            }
            t->act[2] += 20;
            t->rot[1] = yaw - 0x2000;
            radius /= 1.4f;
            t->pos[0] = hit.x + away.x * radius;
            t->pos[2] = hit.z + away.z * radius;
        }
    /* Side 3, round the wall's edge: 96 game units (times its size) round the corner. */
    } else if (side == 3) {
        yaw = func_00346C50(&origin.x, &normal.x);
        radius = 96.0f * t->scale[2];
        turn = yaw - t->rot[1];
        if (turn >= -0x1000 && turn <= 0x1000) {
            t->rot[1] = yaw;
            t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
            t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
        } else if (turn > -0x4000 && turn < -0x1000) {
            if (Scissortail_CanStepSideways(
                    t, yaw, 2, &normal.x)) {
                return;
            }
            t->act[2] += 10;
            t->rot[1] = yaw + 0x2000;
            radius /= 1.4f;
            t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
            t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
        } else if (turn > 0x1000 && turn < 0x4000) {
            if (Scissortail_CanStepSideways(
                    t, yaw, 3, &normal.x)) {
                return;
            }
            t->act[2] += 20;
            t->rot[1] = yaw - 0x2000;
            radius /= 1.4f;
            t->pos[0] = hit.x - (innerEnd.x - end.x) - normal.x * radius;
            t->pos[2] = hit.z - (innerEnd.z - end.z) - normal.z * radius;
        }
    }
    /* Place it, then turn it by how much the surface's out direction changed (worked out from a turn table made from
       the two directions), and keep the new surface; online, message 7 tells the others. */
    Scissortail_BuildMatrixAndMove(t);
    build_direction_pair_quaternion_from_normalized_sum_candidate(v->surfaceNormal, &normal.x, q);
    flQuatCnv(q, matrix);
    if (matrix[8] == 1.0f) {
        matrix[8] = D_00239E30;
    }
    angle = (s16)(0.5f + 65536.0f * flArcSin(matrix[8]) / 6.2831855f);
    t->rot[1] += (s16)(angle & 0xFFFF);
    *(Vec3 *)v->surfacePoint = hit;
    *(Vec3 *)v->surfaceNormal = normal;
    t->tellOthers = 7;
}
#endif

#ifdef VERSION_F2
/* Turns the scissortail onto the wall it walks into: straight up it, or by an eighth to one side first when it meets
   the wall at a slant and that side has room.
   Runs when Scissortail_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Scissortail_TurnOntoWallAhead(Thing *t) {
    ScissortailWork *v = (ScissortailWork *)t;
    s32 kind;
    Vec3 hit;
    Vec3 normal;
    Vec3 end;
    Vec3 step;
    Vec3 origin = {0};
    Vec3 away;
    f32 length;
    f32 radius;
    s16 yaw;
    s16 turn;
    s8 way;

    if (t->pickup & 2) {
        return;
    }
    if (D_0071A069[t->set][0] != 0) {
        return;
    }
    length = flvecCalcLength(t->vel);
    if (length <= 0.0f) {
        return;
    }
    radius = 101.0f * t->scale[2];
    Vec3_Scale(&step.x, t->vel, radius / length);
    func_003404F0(&end.x, &step.x, t->pos);
    if (Grid_ShortenSegment(t->pos, &end.x, &hit.x, &normal.x, -1, 0, &kind) == 0) {
        return;
    }
    if (!(kind & 1)) {
        return;
    }
    if (!(kind & 0x100000)) {
        return;
    }
    yaw = func_00346C50(&normal.x, &origin.x);
    turn = yaw - t->rot[1];
    away = normal;
    if (turn >= -0x1000 && turn <= 0x1000) {
        t->rot[1] = yaw;
        way = 0;
        t->pos[0] = hit.x + away.x * radius;
        t->pos[1] = hit.y + away.y * radius;
        t->pos[2] = hit.z + away.z * radius;
    } else if (turn > -0x3000 && turn < -0x1000) {
        if (probe_sideways_and_turn(t, yaw, 0) != 0) {
            return;
        }
        t->rot[1] = yaw + 0x2000;
        flvecRotY(&away.x, 0.785398185253143310546875f);
        way = 10;
        t->pos[0] = hit.x + away.x * radius;
        t->pos[1] = hit.y + away.y * radius;
        t->pos[2] = hit.z + away.z * radius;
    } else if (turn > 0x1000 && turn < 0x3000) {
        if (probe_sideways_and_turn(t, yaw, 1) != 0) {
            return;
        }
        t->rot[1] = yaw - 0x2000;
        flvecRotY(&away.x, 5.4977874755859375f);
        way = 20;
        t->pos[0] = hit.x + away.x * radius;
        t->pos[1] = hit.y + away.y * radius;
        t->pos[2] = hit.z + away.z * radius;
    } else {
        return;
    }
    start_surface_turn(t, way + 2);
    t->moveFlags |= 1;
    Scissortail_BuildMatrixAndMove(t);
    t->tellOthers = 7;
    *(Vec3 *)v->surfacePoint = hit;
    *(Vec3 *)v->surfaceNormal = normal;
}
#endif
