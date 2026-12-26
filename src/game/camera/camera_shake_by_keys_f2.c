// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > camera > camera_shake_by_keys_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's task that shakes the room's camera. */

#include "common.h"
#include "camera_shake_by_keys_f2.h"

/* Moves the camera and what it looks at up and down by a table of keys, for so many frames or until the table's end.
   func_00595390 hands it on to be run.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Task_ShakeCameraByKeys(ActorF2 *t) {
    ShakeKey *k;
    f32 v;
    u8 n;

    if (D_3B31F7[0] == 0) {
        Task_Free(t);
        return;
    }
    n = D_3B31F5[0];
    if ((u32)(n - 1) <= 1 || n == 3) {
        return;
    }
    switch (t->act[0]) {
    case 0:
        if (--t->timer2 >= 0) {
            return;
        }
        t->timer0 = 0;
        t->timer1 = 0;
        t->timer2 = 0;
        t->act[0]++;
    case 1:
        k = (ShakeKey *)((u8 *)D_24980C[t->unk4] + t->timer1 * 8);
        v = (k->b - k->a) * (t->timer0 - k->from) / (k->to - k->from);
        v += k->a;
        v *= t->mtx[8];
        D_31354C[0] += v;
        D_313558[0] += v;
        t->timer0++;
        if (t->timer3 != -1) {
            t->timer2++;
            if (t->timer2 >= t->timer3) {
                Task_Free(t);
                return;
            }
        }
        if (k->to < t->timer0) {
            t->timer1++;
            if (k->next == -1) {
                t->timer0 = 0;
                t->timer1 = 0;
            }
        }
        break;
    }
}
