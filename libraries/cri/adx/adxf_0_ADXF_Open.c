// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > adxf_0_ADXF_Open.c */
/* CRI ADXF: opening a file.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxf.c. */
#include "cri/cri_adxf.h"

void adxf_SetCmdHstry(int id, int kind, int prm0, int prm1, int prm2);
AdxfHandle *adxf_CreateAdxFs(void);
int adxf_SetFileInfoEx(AdxfHandle *adxf, const char *fname, void *dir);

/* Opens a file; 0 when there is no free handle or no such file. */
// src: DW4 src/cri/adxf.c ADXF_Open
AdxfHandle *ADXF_Open(const char *fname, void *dir) {
    AdxfHandle *adxf;
    adxf_SetCmdHstry(1, 0, (int)fname, (int)dir, -1);
    adxf = adxf_CreateAdxFs();
    if (adxf != 0) {
        if (adxf_SetFileInfoEx(adxf, fname, dir) < 0) {
            ADXF_Close(adxf);
            adxf = 0;
        }
    }
    adxf_SetCmdHstry(1, 1, (int)fname, (int)dir, -1);
    return adxf;
}
