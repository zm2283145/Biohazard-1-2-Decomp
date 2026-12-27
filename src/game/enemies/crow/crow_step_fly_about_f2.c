// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > crow > crow_step_fly_about_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's crow flies about. */

#include "common.h"
#include "crow_step_fly_about_f2.h"

/* Flies about without a goal: turns now and then, stays at its height, and keeps clear of walls.
   File 2 only. */
void Crow_StepFlyAbout(WanderingCrow *o) {
    Vec3 hit;
    Vec3 to;
    Vec3 dir;
    WanderingCrow *who = o->target;
    s32 side;
    s32 up;
    s32 d;
    f32 dx;
    f32 dz;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkBBD = 1;
        o->lift.x = 0.0f;
        o->lift.z = 0.0f;
        o->lift.y = 3.5f;
        o->timer2 = 180;
        o->timer0 = 90;
        if (o->before[0] != 1 || o->before[1] != 0xC) {
            o->lastTurn = 0;
            o->keepTurning = 0;
        }
        Crow_SetMotion((Thing*)o, 7, 20.0f);
        Actor_SetTrackRestartMarks(o);
        o->next = flGetHierarchySI(&o->pos, -1);
        o->from = o->next;
        o->next = Nav_NeighbourToward(&o->goal, &o->pos, o->from, 0, -1, o->rot[1]);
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
        } else if (Crow_ProbeForward((DrawObjFull*)o, (f32*)&dir, (f32*)&hit, 0, 100.0f) != 0) {
            if ((d = o->lastTurn) != 0) {
                if ((s16)d >= 0) {
                    o->turn = D_0024B1D0 * 0x555;
                } else {
                    o->turn = D_0024B1D0 * -0x555;
                }
            } else {
                Vec3_Scale((f32 *)&to, (f32 *)&dir, 300.0f);
                Vec3_Add((f32 *)&to, (f32 *)&to, (f32 *)&hit);
                if ((s16)((s16)(s32)Geom_HeadingTo((f32 *)&o->pos, (f32 *)&to) - o->rot[1]) >= 0) {
                    o->turn = D_0024B1D0 * 0x555;
                } else {
                    o->turn = D_0024B1D0 * -0x555;
                }
            }
            o->keepTurning = 4 / D_0024B1D0;
        } else {
            dx = o->goal.x - o->pos.x;
            dz = o->goal.z - o->pos.z;
            if (Math_SafeSqrt(dx * dx + dz * dz) <= 125.0f) {
                o->from = o->next;
                o->next = Nav_NeighbourToward(&o->goal, &o->pos, o->from, 0, -1, o->rot[1]);
            }
            o->turn = S16_ClampAbs((s16)(s32)Geom_HeadingTo((f32 *)&o->pos, (f32 *)&o->goal), o->turnRate);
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
        } else if (!(200.0f + o->floor <= o->pos.y) || !(200.0f + who->pos.y < o->pos.y)) {
            Vec3_Add((f32 *)&o->pos, (f32 *)&o->pos, (f32 *)&o->lift);
            up = 1;
        } else if (250.0f + o->floor <= o->pos.y) {
            Vec3_Sub((f32 *)&o->pos, (f32 *)&o->pos, (f32 *)&o->lift);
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
        Actor_AdvanceMotionTracks((DrawObjFull*)o, 1.0f);
        if (--o->timer2 <= 0) {
            o->timer2 = 180;
            if (((u16)random_number(1) & 0xF) != 0) {
                Effect_SpawnFallingSpinners(o, 2);
            }
        }
        if (Enemy_PickTarget(o, 250) != 0) {
            Crow_StartActionF2(o, 1, 8);
        }
        return;
    }
}
