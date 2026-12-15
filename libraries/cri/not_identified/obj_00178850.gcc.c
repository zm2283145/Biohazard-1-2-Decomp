// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00178850.gcc.c */
/* CRI Sofdec player (MWSFD): the flow limit of seamless playback, and the size of the sound stream's work area.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00178850.gcc.c. */
#define func_0015AB90 LSC_SetFlowLimit
#define func_00178B48 MWSFLSC_SetFlowLimit
#define func_00178CA8 mwPlyGetDolbyDigitalWorkSize
#define func_00178D20 mwsst_GetWorkSizes
#include "cri/mwply_ob.h" /* Outbreak's layout */

void func_0015AB90(struct LscObj *lsc, int min);
int func_00178D20(int *size0, int *size1, int *size2);

/* Sets how little data may wait before the link stream reads on, if the player has one. */
// src: DMC3 src/lib/sdk/obj_00178850.gcc.c func_00178B48
void func_00178B48(MwsfdPly *ply, int min) {
    if (ply->lsc != 0) {
        func_0015AB90(ply->lsc, min);
    }
}

/* How many bytes of work area Dolby Digital sound needs: the three parts together. */
// src: DMC3 src/lib/sdk/obj_00178850.gcc.c func_00178CA8
int func_00178CA8() {
    int size0;
    int size1;
    int size2;

    return func_00178D20(&size0, &size1, &size2);
}
