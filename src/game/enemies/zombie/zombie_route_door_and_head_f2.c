// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > zombie_route_door_and_head_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's zombies: how one goes to the next door of its route, and how one turns its head. */

#include "common.h"
#include "zombie_route_door_and_head_f2.h"

/* An angle in radians as one of 65,536 parts of a turn.
   File 2 only. */
static inline s16 Angle_FromRadians(f32 r) {
    return (s16)(0.5f + 65536.0f * r / D_002492E0) & 0xFFFF;
}

/* Goes to the next door of its route, by a nav point when something is in the way, and there on with action 7; before a
   wall it turns instead.
   Runs as entry 32 of the table that Zombie_MoveKind7, Zombie_MoveStepOffFloor and Zombie_RunMoveStep read.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
/* match: Coll_IsBlockedOnGrid0 has no prototype here: the original takes its result as a full int. */
void Zombie_StepGoToRouteDoor(ActorF2 *o) {
    RouteWalker *w = (RouteWalker *)o;
    s32 which;
    Vec3 from;
    Vec3 to;
    Vec3 out;
    Vec3 hit;
    Vec3 ahead;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        if (Enemy_FindNextRouteDoorPose(o, &o->doorId, &o->standHeading, &w->door) == 0) {
            Enemy_EnterState(o, 1, 0);
            break;
        }
        w->goal = w->door;
        Zombie_SetMotionBlend((Thing *)o, 3, 0);
        activate_actor_animation_track_banks(o);
        o->unkC55 = 1;
        break;
    case 1:
        o->act[2]++;
        o->timer1 = 60;
        from = *(Vec3 *)o->pos;
        to = w->goal;
        from.y += 20.0f;
        to.y += 20.0f;
        if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &which) == 1) {
            o->unkCB7 = Nav_NextPoint(o->unkC60, &w->goal.x, o->pos);
            o->timer2 = 0;
        } else {
            *(Vec3 *)o->unkC60 = w->goal;
            o->timer2 = 1;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        Enemy_TurnTowardPoint(o, o->unkC60, o->unkBF6);
        if (Enemy_IsPointWithinRange(o->unkC60, o->pos, 50.0f) != 0) {
            if (o->timer2 != 0) {
                if (o->doorId >= 16) {
                    Enemy_EnterState(o, 7, 1);
                } else {
                    Enemy_EnterState(o, 7, 0);
                }
                break;
            }
            o->act[2] = 1;
            break;
        }
        if (o->enemyFlags & 0x800) {
            Zombie_StartWander(o);
            break;
        }
        if (--o->timer1 <= 0) {
            o->timer1 = 60;
            ahead.x = 0.0f;
            ahead.y = 110.0f;
            ahead.z = 120.0f;
            if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(o, &ahead, o->rot[1], &out, &hit) == 1) {
                Enemy_EnterState(o, 1, 18);
            }
        }
        break;
    case 3:
        return;
    }
}

/* Turns the head by the angles in `turn`, no more than 67 degrees and sideways by 5.6 degrees a frame, on top of its
   motion.
   Runs when Zombie_PickHeadTurn calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Zombie_TurnHeadBy(DrawObjFull *o, s16 *turn) {
    s16 off;
    ModelOfHead *model;
    HeadParts *parts;
    HeadActor *h = (HeadActor *)o;

    if (h->unk5 != 0) {
        return;
    }
    switch (h->locks & 1) {
    case 0:
        break;
    default:
        return;
    }
    if (h->unk4 == 6 || h->unk4 == 9) {
        return;
    }
    if (!(h->eventB & 8) && !(h->eventA & 8) && !(h->eventB & 0x10) && !(h->eventA & 0x10)) {
        if (turn[0] >= 0x3000) {
            turn[0] = 0x2FFF;
        }
        if (turn[0] < -0x2FFF) {
            turn[0] = -0x2FFF;
        }
        if (turn[1] >= 0x3000) {
            turn[1] = 0x2FFF;
        }
        if (turn[1] < -0x2FFF) {
            turn[1] = -0x2FFF;
        }
        if (turn[2] >= 0x3000) {
            turn[2] = 0x2FFF;
        }
        if (turn[2] < -0x2FFF) {
            turn[2] = -0x2FFF;
        }
        off = turn[1] - h->nowY;
        if (off <= 0x400 && off >= -0x400) {
            h->nowY = turn[1];
        } else if (off > 0) {
            h->nowY += 0x400;
        } else {
            h->nowY -= 0x400;
        }
        turn[0] = h->nowX;
        turn[1] = h->nowY;
        turn[2] = h->nowZ;
        model = (ModelOfHead *)o->model;
        parts = &model->parts;
        turn[0] += Angle_FromRadians(model->parts.head->turnX);
        turn[1] += Angle_FromRadians(model->parts.head->turnY);
        turn[2] += Angle_FromRadians(model->parts.head->turnZ);
        func_00340310(turn[0], turn[1], turn[2], &model->parts.head->at);
        flCalcTransSISub((FlBone *)parts->head, (f32 *)parts->look, parts->look->atX, parts->look->atY,
                         parts->look->atZ);
    }
}
