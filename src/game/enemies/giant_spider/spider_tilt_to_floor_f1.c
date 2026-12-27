/* FILE 1 ONLY | game > enemies > giant spider > spider_tilt_to_floor_f1.c */
/* Giant spider (type 7).
 *
 * t->unkBA3 says what it holds on to: 0 the floor, 1 a wall, 2 the ceiling. Its actions are in D_006FD0C0: 1 moving
 * (steps in D_006FD0E0), 2 attacking, 3 hurt (steps in jtbl_006FD120), 4 down or dead (steps in
 * jtbl_006FD130). */

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "giant_spider.h"

extern void (*D_006FD0E0[])(Thing *t); /* the steps of action 1 */
extern void (*jtbl_006FD120[])(Thing *); /* the steps of action 3 */
extern void (*const jtbl_006FD130[6])(Thing *t); /* the steps of action 4 */

void func_003404F0(f32 *out, f32 *a, f32 *b);

Vec3 D_006FD1F0 = {0.0f, 20.0f, 85.0f};

Vec3 D_006FD200 = {0.0f, 20.0f, -85.0f};

/* Probes floor height at two points along the spider's heading while on the floor and sets its pitch from the slope.
   File 1 only. */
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

    if ((t->noFloor != 1 || t->act[0] == 2) && t->posture == 0) {
        flvecRotY(&offA.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeA.x, &offA.x, t->pos);
        probeA.y = Coll_GetFloorHeight(&probeA.x, &kindA, 0xFF);
        flvecRotY(&offB.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        func_003404F0(&probeB.x, &offB.x, t->pos);
        probeB.y = Coll_GetFloorHeight(&probeB.x, &kindB, 0xFF);
        if (kindA == 0xFF || kindB == 0xFF) {
            return;
        }
        {
            f32 diff = flAbs(probeA.y - t->pos[1]);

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
                    t->rot[0] = -(s16)((s16)(0.5f + 65536.0f * angle / kTwoPi) & 0xFFFF);
                } else {
                    t->rot[0] = (s16)(0.5f + 65536.0f * angle / kTwoPi);
                }
            }
        }
    }
}
