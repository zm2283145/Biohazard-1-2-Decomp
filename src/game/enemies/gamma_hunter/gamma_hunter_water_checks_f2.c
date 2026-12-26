// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_water_checks_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's gamma hunter: in and out of the water. */

#include "common.h"
#include "gamma_hunter_water_checks_f2.h"

/* Starts an attack or a leap when its target is on the other side of the water's edge from it. Returns 1 when it did.
   Runs when GammaHunter_ChooseAction calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 GammaHunter_TryStepByWater(ActorF2 *o) {
    s8 how;
    ActorF2 *who = o->target;
    s32 did = 0;
    f32 up;
    Vec3 to;
    s32 hit;

    if (who == NULL) {
        return 0;
    }
    if (o->targetAngle > 0x4000 || o->targetAngle < -0x4000) {
        return 0;
    }
    if (who->motionKind == 0x31) {
        how = 2;
    } else if (who->inWater != 0 && who->floorKind == 3) {
        how = 1;
    } else {
        how = 0;
    }
    if (o->inWater != 0 && how != 1) {
        if (o->targetDist < 200.0f) {
            up = who->pos[1] - o->waterY;
            if (who->unkBB8 & 0x8DC8) {
                return 0;
            }
            if (!(up <= 50.0f)) {
                GammaHunter_StartAction(o, 2, 0);
                did = 1;
            } else if (up < 50.0f) {
                if (test_actor_and_related_flag176_bit_zero_candidate(o) != 0) {
                    GammaHunter_StartAction(o, 2, 1);
                    did = 1;
                }
            }
        } else if (o->timer2 > 360 / gFrameStep) {
            GammaHunter_StartAction(o, 1, 6);
            did = 1;
        }
    } else if (o->inWater == 0 && how == 1) {
        if (o->targetAngle < 0x2000 && o->targetAngle > -0x2000) {
            to = *(Vec3 *)who->pos;
            to.y = o->pos[1];
            Coll_IsBlockedOnGrid0(o->pos, (f32 *)&to, 0x20FFFF, 0, &hit);
            if (hit & 0x48) {
                GammaHunter_StartAction(o, 1, 6);
                did = 1;
            }
        }
    } else if (o->inWater == 0) {
        if (o->timer2 > 120 / gFrameStep && !(o->targetDist <= 200.0f) && (random_number(1) & 1)) {
            GammaHunter_StartAction(o, 1, 6);
            did = 1;
        }
    } else if (o->inWater == 0 && how == 0 && o->wallFlags != 0) {
        if (!(flAbs(who->pos[1] - o->pos[1]) < 50.0f) && o->targetAngle < 0x2000 && o->targetAngle > -0x2000) {
            GammaHunter_StartAction(o, 1, 6);
            did = 1;
        }
    }
    return did;
}
