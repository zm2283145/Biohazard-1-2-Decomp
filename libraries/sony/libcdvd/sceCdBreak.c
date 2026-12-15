// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > sceCdBreak.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/sceCdBreak.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"


// src: DW4 src/sony/libcdvd/sceCdBreak.c sceCdBreak
int sceCdBreak(void) {
    int result;

    if (_sceCd_scmd_prechk(CD_PRECHK_BREAK) == 0) {
        return 0;
    }
    sceCdCbfunc_num = SCECdFuncBreak;
    if (sceSifCallRpc(&_sceCd_cd_scmd, CD_SCMD_BREAK, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        sceCdCbfunc_num = 0;
        return 0;
    }
    sceCdCbfunc_num = 0;
    result = UNCACHED_WORD(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return result;
}
