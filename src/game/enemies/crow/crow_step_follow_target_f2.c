// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > crow > crow_step_follow_target_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's crow follows its target. */

#include "common.h"
#include "crow_step_follow_target_f2.h"

/* Flies after its target, at the height of its head, until it is near enough to attack or has lost it.
   File 2 only. */
void Crow_StepFollowTarget(FollowingCrow *o) {
    Vec3 hit;
    Vec3 to;
    Vec3 dir;
    Vec3 at;
    u8 kind;
    FollowingCrow *who = o->target;
    s32 side;
    s32 up;
    s32 d;
    f32 dx;
    f32 dz;
    f32 dist;
    s32 turn;
    f32 floor;
    f32 over;

    Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
    if (Enemy_PickTarget(o, 250) != 0) {
        o->lostTarget = 0;
    } else {
        if (o->lostTarget == 0) {
            o->lost = o->pos;
        }
        o->lostTarget = 1;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkBBD = 1;
        o->lift.x = 0.0f;
        o->lift.z = 0.0f;
        o->lift.y = 3.5f;
        o->timer2 = 180;
        o->timer0 = 90;
        if (o->before[0] != 1 || o->before[1] != 8) {
            o->lastTurn = 0;
            o->keepTurning = 0;
        }
        Crow_SetMotion((Thing *)o, 7, 20.0f);
        Actor_SetTrackRestartMarks(o);
    case 1:
        if (--o->timer0 <= 0) {
            o->timer0 = 90;
            request_spatial_actor_sound_bank12(o, ((u16)random_number(1) & 1) + 8, 0);
        }
        o->unkC9E = 1;
        Crow_MoveByMotionStepF2(o);
        side = 0;
        o->turn = 0;
        if (o->keepTurning > 0) {
            if (--o->keepTurning <= 0) {
                o->keepTurning = 0;
            }
            o->turn = o->lastTurn;
        } else if (Crow_ProbeForward((DrawObjFull *)o, (f32 *)&dir, (f32 *)&hit, 0, 100.0f) != 0) {
            if ((d = o->lastTurn) != 0) {
                if ((s16)d >= 0) {
                    o->turn = D_0024B1D0 << 10;
                } else {
                    o->turn = -D_0024B1D0 << 10;
                }
            } else {
                Vec3_Scale((f32 *)&to, (f32 *)&dir, 300.0f);
                Vec3_Add((f32 *)&to, (f32 *)&to, (f32 *)&hit);
                if ((s16)((s16)Geom_HeadingTo(&o->pos, &to) - o->rot[1]) >= 0) {
                    o->turn = D_0024B1D0 << 10;
                } else {
                    o->turn = -D_0024B1D0 << 10;
                }
            }
            o->keepTurning = 4 / D_0024B1D0;
        } else {
            if (o->lostTarget != 0) {
                dx = o->lost.x - o->pos.x;
                dz = o->lost.z - o->pos.z;
                dist = Math_SafeSqrt(dx * dx + dz * dz);
                turn = (s16)((s16)Geom_HeadingTo(&o->pos, &o->lost) - o->rot[1]);
            } else {
                dist = o->targetDist;
                turn = o->targetTurn;
            }
            if (!(dist <= 125.0f) && ((s16)turn >= 0x38F || (s16)turn <= -0x38F)) {
                o->turn = S16_ClampAbs(turn, o->turnRate);
            }
            o->keepTurning = 0;
        }
        if (o->turn > 0) {
            side = 2;
        } else if (o->turn < 0) {
            side = 1;
        }
        o->rot[1] += o->turn;
        o->lastTurn = o->turn;
        if (side != 0) {
            if ((s8)side == 1) {
                if ((o->rot[2] += 0x400) >= 0x2000) {
                    o->rot[2] = 0x2000;
                }
            } else {
                if ((o->rot[2] -= 0x400) <= -0x2000) {
                    o->rot[2] = -0x2000;
                }
            }
        } else if (o->rot[2] > 0) {
            if ((o->rot[2] -= 0x400) <= 0) {
                o->rot[2] = 0;
            }
        } else {
            if ((o->rot[2] += 0x400) >= 0) {
                o->rot[2] = 0;
            }
        }
        up = 0;
        if (o->indoors != 0) {
            if (!(D_0047092C[0] - 100.0f <= o->pos.y)) {
                Vec3_Add((f32 *)&o->pos, (f32 *)&o->pos, (f32 *)&o->lift);
                up = 1;
            } else if (D_0047092C[0] - 20.0f < o->pos.y) {
                Vec3_Sub((f32 *)&o->pos, (f32 *)&o->pos, (f32 *)&o->lift);
            }
        } else {
            at = o->pos;
            at.y += 500.0f;
            floor = Coll_GetFloorHeight(&at, &kind, 0x81);
            if (kind != 0x81) {
                floor = o->floor;
            }
            if (o->lostTarget != 0) {
                over = floor;
            } else {
                over = who->pos.y;
            }
            if (!(200.0f + floor <= o->pos.y) || !(200.0f + over < o->pos.y)) {
            Vec3_Add((f32 *)&o->pos, (f32 *)&o->pos, (f32 *)&o->lift);
            up = 1;
            } else if (250.0f + floor <= o->pos.y) {
                Vec3_Sub((f32 *)&o->pos, (f32 *)&o->pos, (f32 *)&o->lift);
            }
        }
        if (up != 0) {
            if ((o->rot[0] -= 0x400) <= -0x1000) {
                o->rot[0] = -0x1000;
            }
        } else {
            if ((o->rot[0] += 0x400) >= 0) {
                o->rot[0] = 0;
            }
        }
        if (--o->timer2 <= 0) {
            o->timer2 = 180;
            if (((u16)random_number(1) & 0xF) != 0) {
                Effect_SpawnFallingSpinners(o, 2);
            }
        }
        if (--o->timer1 <= 0) {
            Crow_ChooseActionF2(o);
        }
        break;
    }
}
