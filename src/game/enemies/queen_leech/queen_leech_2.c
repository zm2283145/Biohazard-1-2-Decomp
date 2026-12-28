// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* BOTH GAMES | game > enemies > queen leech > queen_leech_2.c */
/* Queen leech (type 19). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"
#include "queen_leech.h"

u8 D_006FB960[16] = {
    9, 0x0A, 4, 5, 6, 7, 0x15, 0x16, 0x18, 0x19, 0x1B, 0x1C, 0x1F, 0x20, 0x22, 0x23,
};

/* Sets the 16 joint oscillators to their starting angle and frame-rate-scaled speed, with paired start delays.
   Both games. */
void QueenLeech_InitTailSwing(Enemy *t) {
    u8 rate = gFrameStep;
    s8 delay = 2;
    s16 i;
    s16 scale = rate;

    for (i = 0; i < 16; i++) {
        JointSwing *j = &D_00720130[i];

        j->phase = 0;
        j->bone = D_006FB960[i];
        j->angles.v[0] = 0;
        j->angles.v[1] = 0;
        j->angles.v[2] = 0x666;
        j->speed.v[2] = 0x18A;
        j->speed.v[2] *= scale;
        j->acceleration.v[2] = 0;
        j->acceleration.v[2] *= scale;
    }
    for (i = 0; i < 16; i += 2) {
        JointSwing *j = &D_00720130[i];

        j[0].delay = delay / rate;
        j[1].delay = delay / rate;
        delay += 12;
    }
}

/* Steps one joint oscillator through its initial delay, outward swing, deceleration, reversal, and return.
   Both games. */
void QueenLeech_StepJointSwing(Enemy *t, u8 index) {
    switch (D_00720130[index].phase) {
    case 0:
        if (--D_00720130[index].delay > 0) {
            break;
        }
        D_00720130[index].phase = 1;
        /* fall through */
    case 1:
        D_00720130[index].angles.v[2] += D_00720130[index].speed.v[2];
        if (D_00720130[index].angles.v[2] > 0x71C) {
            D_00720130[index].phase++;
            D_00720130[index].acceleration.v[2] = -20;
            D_00720130[index].acceleration.v[2] *= gFrameStep;
        }
        break;
    case 2:
        D_00720130[index].angles.v[2] += D_00720130[index].speed.v[2];
        D_00720130[index].speed.v[2] += D_00720130[index].acceleration.v[2];
        if (D_00720130[index].angles.v[2] > 0x18E2) {
            D_00720130[index].phase++;
            D_00720130[index].speed.v[2] = -D_00720130[index].speed.v[2];
            D_00720130[index].acceleration.v[2] = -D_00720130[index].acceleration.v[2];
            D_00720130[index].acceleration.v[2] = 0;
        }
        break;
    case 3:
        D_00720130[index].angles.v[2] += D_00720130[index].speed.v[2];
        D_00720130[index].speed.v[2] += D_00720130[index].acceleration.v[2];
        if (D_00720130[index].angles.v[2] < 0x9F4) {
            D_00720130[index].phase++;
        }
        break;
    case 4:
        D_00720130[index].angles.v[2] += D_00720130[index].speed.v[2];
        if (D_00720130[index].angles.v[2] < 0x666) {
            D_00720130[index].phase = 1;
            D_00720130[index].speed.v[2] = 0x18A;
            D_00720130[index].speed.v[2] *= gFrameStep;
        }
        break;
    case 5:
        if (--D_00720130[index].delay <= 0) {
            D_00720130[index].phase = 1;
        }
        break;
    }
}
