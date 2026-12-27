/* FILE 2 ONLY | game > enemies > giant spider > spider_tilt_to_floor_port_f2.c */
#define UPSTREAM_F2_PORT 1
/* Probes floor height at two points along the spider's heading while on the floor and sets its pitch from the
   slope. */

#include "spider_tilt_to_floor_decls.h"

Vec3 D_006FD1F0 = {0.0f, 0.0f, 60.0f};

Vec3 D_006FD200 = {0.0f, 0.0f, -60.0f};

/* Tilts the spider to the slope of the floor under it, while it stands on the floor and is held by it (or attacks). It
   reads the floor height 60 game units in front of it and 60 behind (D_006FD1F0, D_006FD200, turned to its heading). It
   stays level when either reading misses the floor (kind 0xFF), or when the front reading is less than 5 or more than
   99 game units from its own height and neither floor is a slope (floor kind 1).
   Runs every frame from the spider's update; you see it lie along a slope.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese.
   File 2 only. */
void Spider_TiltToFloor(Thing *t) {
    u8 kindA;
    u8 kindB;
    Vec3 ptB;
    Vec3 ptA;
    Vec3 flat;
    Vec3 probeB;
    Vec3 probeA;
    Vec3 offA = D_006FD1F0;
    Vec3 offB = D_006FD200;

#ifdef VERSION_F2
    if (gOptionsScenario[0] == 6) {
        return;
    }
#endif
    /* On the floor, held by it (or attacking): read the floor in front and behind. */
    if ((t->noFloor != 1 || t->act[0] == GIANT_SPIDER_ACT_ATTACK) && t->posture == 0) {
        flvecRotY(&offA.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeA.x, &offA.x, t->pos);
        probeA.y = Coll_GetFloorHeight(&probeA.x, &kindA, 0xFF);
        flvecRotY(&offB.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeB.x, &offB.x, t->pos);
        probeB.y = Coll_GetFloorHeight(&probeB.x, &kindB, 0xFF);
        /* A reading missed the floor: leave its tilt. */
        if (kindA == 0xFF || kindB == 0xFF) {
            return;
        }
        {
            f32 diff = flAbs(probeA.y - VER_LABEL(t->pos[1], probeB.y));

            /* A slope (floor kind 1), or a step of 5 to 99 game units: tilt to it; else level. */
            if (kindA == 1 || kindB == 1) {
                ptA = probeA;
                ptB = probeB;
            } else if (diff > 5.0f && diff < 99.0f) {
                ptA = probeA;
                ptB = probeB;
            } else {
                t->rot[0] = 0;
                return;
            }
            flat.x = ptA.x;
            flat.y = ptB.y;
            flat.z = ptA.z;
            {
                /* The slope's angle from the two heights, turned into the game's angle units (0x10000 a full turn). */
                f32 horiz = flvecCalcDistance(&ptB.x, &flat.x);
                f32 hyp = flvecCalcDistance(&ptB.x, &ptA.x);
                f32 angle;

                if (hyp == 0.0f) {
                    hyp = kTinyX;
                }
                angle = flArcCos(horiz / hyp);
                if (ptB.y <= ptA.y) {
                    t->rot[0] = -(s16)((s16)(0.5f + 65536.0f * angle / kTwoPi) & 0xFFFF);
                } else {
                    t->rot[0] = (s16)(0.5f + 65536.0f * angle / kTwoPi);
                }
            }
        }
    }
}
