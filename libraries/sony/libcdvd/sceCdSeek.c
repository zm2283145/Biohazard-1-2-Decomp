// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > sceCdSeek.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/sceCdSeek.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"


// src: DW4 src/sony/libcdvd/sceCdSeek.c sceCdSeek
int sceCdSeek(unsigned int lbn) {
    int *send = _sceCd_ncmdsdata;

    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(CD_PRECHK_SEEK) == 0) {
        return 0;
    }
    send[0] = lbn;
    sceSifWriteBackDCache(send, 4);
    sceCdCbfunc_num = SCECdFuncSeek;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, CD_NCMD_SEEK, SIF_RPCM_NOWAIT, send, 4, 0, 0,
                      _sceCd_cd_callback, (void *)&sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    return 1;
}
