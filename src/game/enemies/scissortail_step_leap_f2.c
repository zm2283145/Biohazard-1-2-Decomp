// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > scissortail_step_leap_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's scissortail leaps. */

#include "common.h"
#include "scissortail_step_leap_f2.h"

/* Leaps at its target: takes off, flies in an arc, and lands or falls off a wall.
   File 2 only. */
void Scissortail_StepLeap(ScissortailLeaper *o) {
    LeapSpeeds speed = D_00249CD8;
    Vec3 v = {0.0f, 0.0f, 0.0f};
    f32 up;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Scissortail_StartMotion(o, 0x13);
        Actor_SetTrackRestartMarks(o);
        o->unkB36 = 0;
        break;
    case 1:
        if (--o->timer1 < 0) {
            o->act[2]++;
            Scissortail_StartMotion(o, 0x14);
            v.z = (f32)(u32)D_0024B1D0 * (speed.v[o->act[3]] / 32.0f);
            flvecRotY((f32 *)&v, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
            o->step = v;
            o->unkC5C = o->act[3] == 0 ? 1.5f : 1.0f;
            o->timer0 = 0;
            o->unk115 &= ~1;
            Sound_StartFromBank(o, 0x18, 1);
        } else {
            Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f);
        }
        break;
    case 2:
        o->unkBBD = 1;
        o->pos[0] += o->step.x;
        o->pos[2] += o->step.z;
        up = o->pos[1] - o->floorY;
        if (o->unk1E4 < 16.0f && up > D_002492CC) {
            if (o->timer0 == 0) {
                o->unk115 |= 1;
                o->timer0 = 1;
            } else if (o->timer0 == 1) {
                o->unk115 &= ~1;
                Sound_StartFromBank(o, 0x19, 1);
                o->timer0 = 2;
            }
        } else if (o->unk1E4 > 16.0f && up < D_002492CC) {
            if (o->timer0 == 2) {
                o->unk115 |= 1;
                o->timer0 = 3;
            } else if (o->timer0 == 3) {
                o->unk115 &= ~1;
                Sound_StartFromBank(o, 0x18, 1);
                o->timer0 = 4;
            }
        }
        if (o->unk1E4 < 16.0f) {
            o->rot[1] += S16_ClampAbs(o->unkBF4, 0x71C);
            v.z = (f32)(u32)D_0024B1D0 * (speed.v[o->act[3]] / 32.0f);
            flvecRotY((f32 *)&v, D_00239D30 * (f32)(s32)(u16)o->rot[1] / 65536.0f);
            o->step = v;
        }
        if (o->unkB36 == 1 && Enemy_TakeCachedTarget(o) != 0) {
            o->unkB37 = Char_IsInFrontOf(o, o->target, 0);
            o->unkCB0 |= 0x2000;
            Scissortail_SetAction(o, 2, 3);
        } else if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) > 0) {
            o->act[2]++;
            o->unk115 |= 1;
        }
        break;
    case 3:
        o->act[2]++;
        o->pos[1] = o->floorY;
        Scissortail_StartMotion(o, 0x15);
        o->unk115 &= ~1;
        Sound_StartFromBank(o, 0x18, 1);
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)o, 1.0f) > 0) {
            Scissortail_ReactToTarget(o);
        } else if (o->unk1E4 == 4.0f) {
            o->unk115 |= 1;
        }
        break;
    }
}
