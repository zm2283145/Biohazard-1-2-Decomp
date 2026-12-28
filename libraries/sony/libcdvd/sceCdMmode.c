// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libcdvd > sceCdMmode.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/sceCdMmode.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"

extern int rpc_mmode[];
extern int outcnt_mmode;
extern int incnt_mmode[];


// src: DW4 src/sony/libcdvd/sceCdMmode.c sceCdMmode
int sceCdMmode(int media) {
    int *send = _sceCd_scmdsdata;
    int result;

    if (_sceCd_scmd_prechk(CD_PRECHK_MMODE) == 0) {
        return 0;
    }
    send[0] = media;
    sceSifWriteBackDCache(send, 4);
    if (sceSifCallRpc(&_sceCd_cd_scmd, rpc_mmode[0], 0, send, outcnt_mmode, _sceCd_scmdrdata, incnt_mmode[0], 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    result = UNCACHED_WORD(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return result;
}

int rpc_mmode[2] = {
    34, 4,
};

int incnt_mmode[6] = {
    4, 0, 0x49497350, 0x6462696C, 0x2020616D, 0x30303832,
};
