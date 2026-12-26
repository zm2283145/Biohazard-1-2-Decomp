// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > five_splashes_job_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* A job of File 2's rooms that makes splashes at up to five spots. */

#include "common.h"
#include "five_splashes_job_f2.h"

/* Makes a splash with its mark on the floor at each of up to five spots, and ends. A spot is a row of the four, 0 for
   none.
   File 2 only. */
void Job_MakeFiveSplashes(SplashSpotsJob *job) {
    Mat44 m;
    s32 n;
    s32 i;

    for (i = 0; i < 5; i++) {
        n = job->spot[i];
        if (n != 0) {
            n = n - 1;
            Effect_SpawnWithFloorMark(D_0074E020[n], D_24A398[n], D_0074E050[n], D_0074E060[n]);
            if (n != 0) {
                flmatInit(&m);
                Mtx_RotAngles(0, (u16)D_24A398[n], 0, &m);
                Effect_SpawnWithCounter(0x5C, &m, D_0074E020[n], 0);
            }
        }
    }
    Job_Clear(job);
}
