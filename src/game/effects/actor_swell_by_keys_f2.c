// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > effects > actor_swell_by_keys_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's task that makes an enemy swell. */

#include "common.h"
#include "actor_swell_by_keys_f2.h"

/* Makes an enemy grow in all three directions by three tables of keys while its motion 0x104 runs, and turns it red as
   it grows.
   func_00655F50 hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Task_SwellActorByKeys(ActorF2 *t) {
    f32 size[3];
    f32 v; /* @bug: has no value yet when a curve is at its end in the first frame */
    f32 z;
    s32 i;
    s32 j;
    s32 n;
    SizeKey *k;
    ActorF2 *o = (ActorF2 *)t->owner;
    s8 done;

    if (o == NULL || o->unk1F2 != 0x104) {
        t->act[0] = 0xFF;
    }
    switch (t->act[0]) {
    case 0:
        t->timer0 = 0;
        t->timer1 = 0;
        t->timer2 = 0;
        t->act[0]++;
        o->unkCE4 = o->unkCE5 = o->unkCE6 = 0xFF;
        o->scaleX = o->scaleY = o->scaleZ = D_002491DC;
    case 1:
        n = gOptionsHalfRate[0] ? 2 : 1;
        for (i = 0; i < n; i++) {
            done = 0;
            for (j = 0; j < 3; j++) {
                k = D_00717378[j];
                while (1) {
                    if (k[1].frame == -1) {
                        break;
                    }
                    if (k[1].frame > t->timer0) {
                        break;
                    }
                    k++;
                }
                if (k[1].frame == -1) {
                    done++;
                    size[j] = v;
                } else {
                    v = (k[1].value - k[0].value) * (f32)(t->timer0 - k[0].frame) / (f32)(k[1].frame - k[0].frame);
                    v += k[0].value;
                    size[j] = v;
                }
            }
            t->timer0++;
            o->scaleX = size[0];
            o->scaleY = size[1];
            z = size[2];
            o->scaleZ = z;
            if (z <= D_002491DC) {
                o->unkCE5 = o->unkCE6 = 0xFF;
            } else {
                o->unkCE6 = o->unkCE5 = 255.0f - 63.0f * ((z - D_002491DC) / D_002492A4);
            }
            if (done >= 3) {
                t->act[0] = 0xFF;
            }
        }
        break;
    default:
        if (o->unkBBB >= o->unkBC4 + 1) {
            o->scaleX = o->scaleY = o->scaleZ = 1.0f;
            o->unkCE5 = o->unkCE6 = 0xC0;
        }
        o->unkBC5 = 0;
        Task_Free(t);
        break;
    }
}
