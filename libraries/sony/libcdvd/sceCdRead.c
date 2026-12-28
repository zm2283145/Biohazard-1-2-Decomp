// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libcdvd > sceCdRead.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/sceCdRead.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"

typedef struct {
    unsigned int lbn;
    unsigned int sectors;
    void *buffer;
    sceCdRMode mode;
    CdReadIntrData *intrData;
    int *curPos;
} CdReadCommand;

int _sceCd_Read_cur_pos[4] = {
    0, 0, 0, 0,
};

char D_002192D0[24] = "call cdread cmd\n";

char D_002192E8[16] = "cdread end\n";

// src: DW4 src/sony/libcdvd/sceCdRead.c sceCdRead
int sceCdRead(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode) {
    CdReadCommand *cmd = (CdReadCommand *)_sceCd_ncmdsdata;
    int size;

    if (!(_sceCd_ee_read_mode & 1)) {
        if (sceCdNcmdDiskReady() == 6) {
            return 0;
        }
    }
    if (_sceCd_ncmd_prechk(CD_PRECHK_READ) == 0) {
        return 0;
    }
    cmd->lbn = lbn;
    cmd->sectors = sectors;
    cmd->buffer = buf;
    cmd->mode.trycount = mode->trycount;
    cmd->mode.spindlctrl = mode->spindlctrl;
    cmd->mode.datapattern = mode->datapattern;
    cmd->intrData = &_sceCd_rd_intr_data;
    cmd->curPos = _sceCd_Read_cur_pos;
    switch (mode->datapattern) {
    case SCECdSecS2048:
        size = sectors << 11;
        break;
    case SCECdSecS2328:
        size = sectors * 2328;
        break;
    case SCECdSecS2340:
        size = sectors * 2340;
        break;
    default:
        size = sectors << 11;
        break;
    }
    _sceCd_Read_cur_pos[0] = 0;
    if (!(_sceCd_ee_read_mode & 2)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(&_sceCd_rd_intr_data, sizeof(CdReadIntrData));
    sceSifWriteBackDCache(cmd, sizeof(CdReadCommand));
    sceSifWriteBackDCache(_sceCd_Read_cur_pos, 4);
    if (SCE_CD_debug > 0) {
        scePrintf(D_002192D0 /* "call cdread cmd\n" */);
    }
    sceCdCbfunc_num = SCECdFuncRead;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, CD_NCMD_READ, SIF_RPCM_NOWAIT, cmd, sizeof(CdReadCommand), 0, 0,
                      _sceCd_cd_read_intr, &_sceCd_rd_intr_data) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_002192E8 /* "cdread end\n" */);
    }
    return 1;
}

#ifdef VERSION_F2
unsigned int __tbl__sceCd_rd_intr_data_f2_0[2] __asm__("_sceCd_rd_intr_data") __attribute__((section(".data._sceCd_rd_intr_data"))) = {
    0x00000000U, 0x00000000U,
};
#else
unsigned int __tbl__sceCd_rd_intr_data_f1_0[2] __asm__("_sceCd_rd_intr_data") __attribute__((section(".data._sceCd_rd_intr_data"))) = {
    0x00000000U, 0x00000000U,
};
#endif
