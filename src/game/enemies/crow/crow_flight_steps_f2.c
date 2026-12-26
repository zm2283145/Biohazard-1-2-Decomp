// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > crow > crow_flight_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's crow in the air. */

#include "common.h"
#include "crow_flight_steps_f2.h"

/* Turns it away from a wall, to the side of `turn`.
   File 2 only. */
static inline void Crow_TurnFromWall(ActorF2 *o, s32 d) {
    if ((s16)d >= 0) {
        o->unk9A = gFrameStep * 0x400;
    } else {
        o->unk9A = -gFrameStep * 0x400;
    }
}

/* Crow_TurnFromWall, by a third more.
   File 2 only. */
static inline void Crow_TurnFromWallFast(ActorF2 *o, s32 d) {
    if ((s16)d >= 0) {
        o->unk9A = gFrameStep * 0x555;
    } else {
        o->unk9A = gFrameStep * -0x555;
    }
}

/* Leans it into its turn: `way` 1 to one side, else to the other.
   File 2 only. */
static inline void Crow_Bank(ActorF2 *o, s8 way) {
    if (way == 1) {
        if ((o->rot[2] += 0x400) >= 0x2000) {
            o->rot[2] = 0x2000;
        }
    } else {
        if ((o->rot[2] -= 0x400) <= -0x2000) {
            o->rot[2] = -0x2000;
        }
    }
}

/* Flies about its target, or where it lost it, away from walls and between two heights, leaning as it turns.
   Runs as entry 8 of the table that func_006F3020 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Crow_StepFlyAtTarget(ActorF2 *o) {
    CrowFlight *c = (CrowFlight *)o;
    u8 kind;
    Vec3 hit;
    Vec3 ahead;
    Vec3 dir;
    Vec3 at;
    DrawObjFull *target = o->target;
    s32 way;
    s32 up;
    f32 d;
    s16 turn;
    f32 h;
    f32 low;

    tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
    if (Thing_PickTarget(o, 250) != 0) {
        c->lost = 0;
    } else {
        if (c->lost == 0) {
            *(Vec3 *)c->home = *(Vec3 *)o->pos;
        }
        c->lost = 1;
    }
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->noFloor = 1;
        o->unkCC = 0;
        o->unkD4 = 0;
        o->unkD0 = 3.5f;
        o->timer2 = 180;
        o->timer0 = 90;
        if (o->unkBFC != 1 || o->unkBFD != 8) {
            o->unk9C = 0;
            c->turnWait = 0;
        }
        Enemy_SetMotion((Thing *)o, 7, 20.0f);
        activate_actor_animation_track_banks(o);
    case 1:
        if (--o->timer0 <= 0) {
            o->timer0 = 90;
            request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 8, 0);
        }
        o->unkC9E = 1;
        Actor_ApplyRootMotion(o);
        o->unk9A = 0;
        way = 0;
        if (c->turnWait > 0) {
            if (--c->turnWait <= 0) {
                c->turnWait = 0;
            }
            o->unk9A = o->unk9C;
        } else if (Actor_ProbeForward((DrawObjFull *)o, &dir.x, &hit.x, 0, 100.0f) != 0) {
            if (o->unk9C != 0) {
                Crow_TurnFromWall(o, o->unk9C);
            } else {
                Vec3_Scale(&ahead.x, &dir.x, 300.0f);
                func_003404F0(&ahead.x, &ahead.x, &hit.x);
                Crow_TurnFromWall(o, func_00346C50(o->pos, &ahead) - o->rot[1]);
            }
            c->turnWait = 4 / gFrameStep;
        } else {
            if (c->lost != 0) {
                f32 dx = c->home[0] - o->pos[0];
                f32 dz = c->home[2] - o->pos[2];

                d = Math_SafeSqrt(dx * dx + dz * dz);
                turn = func_00346C50(o->pos, c->home) - o->rot[1];
            } else {
                d = o->targetDist;
                turn = o->targetAngle;
            }
            if (!(d <= 125.0f) && (turn >= 0x38F || turn <= -0x38F)) {
                o->unk9A = S16_ClampAbs(turn, o->unkBF8);
            }
            c->turnWait = 0;
        }
        if (o->unk9A > 0) {
            way = 2;
        } else if (o->unk9A < 0) {
            way = 1;
        }
        o->rot[1] += o->unk9A;
        o->unk9C = o->unk9A;
        if (way != 0) {
            Crow_Bank(o, way);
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
        if (o->unk4 != 0) {
            if (!(D_00475078[0].height - 100.0f <= o->pos[1])) {
                func_003404F0(o->pos, o->pos, (f32 *)&o->unkCC);
                up = 1;
            } else if (D_00475078[0].height - 20.0f < o->pos[1]) {
                Vec3_Sub(o->pos, o->pos, (f32 *)&o->unkCC);
            }
        } else {
            at = *(Vec3 *)o->pos;
            at.y += 500.0f;
            h = Coll_GetFloorHeight(&at.x, &kind, 0x81);
            if (kind != 0x81) {
                h = c->floorY;
            }
            low = c->lost != 0 ? h : target->pos[1];
            if (!(200.0f + h <= o->pos[1]) || !(200.0f + low < o->pos[1])) {
                func_003404F0(o->pos, o->pos, (f32 *)&o->unkCC);
                up = 1;
            } else if (250.0f + h <= o->pos[1]) {
                Vec3_Sub(o->pos, o->pos, (f32 *)&o->unkCC);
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
            if (random_number(1) & 0xF) {
                Crow_SpawnFeatherBurst(o, 2);
            }
        }
        if (--o->timer1 <= 0) {
            func_006F6F10(o);
        }
        break;
    }
}

/* Flies from nav point to nav point in the same way until it finds a target.
   Runs as entry 12 of the table that func_006F3020 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Crow_StepFlyRoute(ActorF2 *o) {
    CrowFlight *c = (CrowFlight *)o;
    Vec3 hit;
    Vec3 ahead;
    Vec3 dir;
    DrawObjFull *target = o->target;
    s32 way;
    s32 up;
    f32 dx;
    f32 dz;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->noFloor = 1;
        o->unkCC = 0;
        o->unkD4 = 0;
        o->unkD0 = 3.5f;
        o->timer2 = 180;
        o->timer0 = 90;
        if (o->unkBFC != 1 || o->unkBFD != 12) {
            o->unk9C = 0;
            c->turnWait = 0;
        }
        Enemy_SetMotion((Thing *)o, 7, 20.0f);
        activate_actor_animation_track_banks(o);
        o->unkCB7 = flGetHierarchySI(o->pos, -1);
        o->unkCB6 = o->unkCB7;
        o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, -1, o->rot[1]);
    case 1:
        if (--o->timer0 <= 0) {
            o->timer0 = 90;
            request_spatial_actor_sound_bank12(o, (random_number(1) & 1) + 8, 0);
        }
        o->unkC9E = 1;
        Actor_ApplyRootMotion(o);
        o->unk9A = 0;
        way = 0;
        if (c->turnWait > 0) {
            if (--c->turnWait <= 0) {
                c->turnWait = 0;
            }
            o->unk9A = o->unk9C;
        } else if (Actor_ProbeForward((DrawObjFull *)o, &dir.x, &hit.x, 0, 100.0f) != 0) {
            if (o->unk9C != 0) {
                Crow_TurnFromWallFast(o, o->unk9C);
            } else {
                Vec3_Scale(&ahead.x, &dir.x, 300.0f);
                func_003404F0(&ahead.x, &ahead.x, &hit.x);
                Crow_TurnFromWallFast(o, func_00346C50(o->pos, &ahead) - o->rot[1]);
            }
            c->turnWait = 4 / gFrameStep;
        } else {
            dx = o->unkC60[0] - o->pos[0];
            dz = o->unkC60[2] - o->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) <= 125.0f) {
                o->unkCB6 = o->unkCB7;
                o->unkCB7 = Nav_NeighbourToward(o->unkC60, o->pos, o->unkCB6, 0, -1, o->rot[1]);
            }
            o->unk9A = S16_ClampAbs((s32)func_00346C50(o->pos, o->unkC60), o->unkBF8);
            c->turnWait = 0;
        }
        if (o->unk9A > 0) {
            way = 2;
        } else if (o->unk9A < 0) {
            way = 1;
        }
        o->rot[1] += o->unk9A;
        o->unk9C = o->unk9A;
        if (way != 0) {
            Crow_Bank(o, way);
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
        if (o->unk4 != 0) {
            if (!(D_00475078[0].height - 100.0f <= o->pos[1])) {
                func_003404F0(o->pos, o->pos, (f32 *)&o->unkCC);
                up = 1;
            } else if (D_00475078[0].height - 20.0f < o->pos[1]) {
                Vec3_Sub(o->pos, o->pos, (f32 *)&o->unkCC);
            }
        } else {
            if (!(200.0f + c->floorY <= o->pos[1]) || !(200.0f + target->pos[1] < o->pos[1])) {
                func_003404F0(o->pos, o->pos, (f32 *)&o->unkCC);
                up = 1;
            } else if (250.0f + c->floorY <= o->pos[1]) {
                Vec3_Sub(o->pos, o->pos, (f32 *)&o->unkCC);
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
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (--o->timer2 <= 0) {
            o->timer2 = 180;
            if (random_number(1) & 0xF) {
                Crow_SpawnFeatherBurst(o, 2);
            }
        }
        if (Thing_PickTarget(o, 250) != 0) {
            Enemy_EnterActionStep(o, 1, 8);
            return;
        }
        break;
    }
}
