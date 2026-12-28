// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > enemy_type_18_tilt_f2.c */
#define UPSTREAM_F2_PORT 1
/* How enemy type 18 of File 2 stands on the floor. */

#include "common.h"
#include "enemy_type_18_tilt_f2_names.h"

Vec3 D_007202A8 = {
    0.0f, 100.0f, 0.0f,
};

Vec3 D_007202B8 = {
    0.0f, 100.0f, 0.0f,
};

/* Enemy type 18: tilts it to the floor under its front and its back, whose distance goes by its span; level while it
   does action 5 or has no floor, and as it is during the start of a lunge.
   Runs when Enemy18_Update calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy18_TiltToFloor(Thing *t) {
    SpiderSpan *span = (SpiderSpan *)t;
    f32 z;
    u8 kindA;
    u8 kindB;
    Vec3 ptB;
    Vec3 ptA;
    Vec3 flat;
    Vec3 probeB;
    Vec3 probeA;
    Vec3 offA = D_007202A8;
    Vec3 offB = D_007202B8;

    if (span->noTilt != 0) {
        return;
    }
    if (t->act[0] == 2 && t->act[1] == 1 && t->act[2] < 2) {
        return;
    }
    if (t->noFloor == 1 || t->act[0] == 5) {
        t->rot[0] = 0;
        return;
    }
    {
        z = D_002492A4 * span->front;
        offA.z = z + span->ahead;
        flvecRotY(&offA.x, D_00239D30 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeA.x, &offA.x, t->pos);
        probeA.y = Coll_GetFloorHeight(&probeA.x, &kindA, 0xFF);
        z = D_00239D50 * span->front;
        offB.z = z + span->ahead;
        flvecRotY(&offB.x, D_00239D30 * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeB.x, &offB.x, t->pos);
        probeB.y = Coll_GetFloorHeight(&probeB.x, &kindB, 0xFF);
        if (kindA == 0xFF || kindB == 0xFF) {
            return;
        }
        {
            f32 diff = flAbs(probeA.y - probeB.y);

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
                f32 horiz = flvecCalcDistance(&ptB.x, &flat.x);
                f32 hyp = flvecCalcDistance(&ptB.x, &ptA.x);
                f32 angle;

                if (hyp == 0.0f) {
                    hyp = kTinyX;
                }
                angle = flArcCos(horiz / hyp);
                if (ptB.y <= ptA.y) {
                    t->rot[0] = -(s16)((s16)(0.5f + 65536.0f * angle / D_00239D30) & 0xFFFF);
                } else {
                    t->rot[0] = (s16)(0.5f + 65536.0f * angle / D_00239D30);
                }
            }
        }
    }
}
