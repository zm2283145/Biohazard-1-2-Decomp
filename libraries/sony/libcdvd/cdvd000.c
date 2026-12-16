// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > cdvd000.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/cdvd000.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#include "sdk/libcdvd.h"
#include "cri/string_2.h"
#define CD_CMD_POWER_OFF 0x80000012

int PowerOffCB(void);

extern int SCE_CD_debug;

extern int cb_thid;

extern volatile int cb_semid;

extern volatile int Init_seq;

extern volatile int _sceCd_ncmd_semid;

extern volatile int _sceCd_scmd_semid;

extern volatile int _sceCd_rcmd_semid;

extern volatile int _sceCd_c_cb_sem;

extern int _icmd_bind;

extern CdCallback sceCdCbfunc;

// src: SYPHON src/CW_PS2Support/gcc_wrapper_2.c Newlib_SysExit_Thunk
void Newlib_SysExit_Thunk(int a0) {
    Exit(a0);
}

// src: DW4 src/sony/libcdvd/cdvd000.c _sceCd_cd_callback
void _sceCd_cd_callback(void *reason)  {
    sceCdCbfunc_num = *(int *)reason;
    sceCdCbfunc_number = sceCdCbfunc_num;
    if (sceCdCbfunc_num == CD_FUNC_EXIT) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
    } else {
        iSignalSema(_sceCd_ncmd_semid);
        if (cb_thid != 0 && sceCdCbfunc != 0) {
            iSignalSema(cb_semid);
        } else {
            _sceCd_c_cb_sem = 0;
        }
        sceCdCbfunc_num = 0;
    }
}

// src: DW4 src/sony/libcdvd/cdvd000.c cmd_sem_init
void cmd_sem_init(void)  {
    struct SemaParam sema;

    if (_sceCd_ncmd_semid == -1 || _sceCd_scmd_semid == -1 || _sceCd_rcmd_semid == -1) {
        sema.option = 0;
        sema.initCount = 1;
        sema.maxCount = 1;
        _sceCd_ncmd_semid = CreateSema(&sema);
        _sceCd_scmd_semid = CreateSema(&sema);
        _sceCd_rcmd_semid = CreateSema(&sema);
        sema.initCount = 0;
        cb_semid = CreateSema(&sema);
        _sceCd_c_cb_sem = 0;
    }
}

// src: DW4 src/sony/libcdvd/cdvd000.c cdvd_exit
void cdvd_exit(void)  {
    int enabled;

    if (cb_thid != 0) {
        sceCdCbfunc_num = -1;
        SignalSema(cb_semid);
    }
    DeleteSema(_sceCd_ncmd_semid);
    DeleteSema(_sceCd_scmd_semid);
    DeleteSema(_sceCd_rcmd_semid);
    DeleteSema(cb_semid);
    enabled = DIntr();
    sceSifRemoveCmdHandler(CD_CMD_POWER_OFF);
    if (enabled) {
        EIntr();
    }
}

void _sceCd_Poff_Intr(void *packet, void *arg);

// src: DW4 src/sony/libcdvd/cdvd000.c PowerOffCB
int PowerOffCB(void)  {
    int enabled;

    Init_seq = 1;
    enabled = DIntr();
    sceSifAddCmdHandler(CD_CMD_POWER_OFF, _sceCd_Poff_Intr, 0);
    if (enabled) {
        EIntr();
    }
    Init_seq = 0;
    _icmd_bind = 1;
    return 1;
}

int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer);

// src: DW4 src/sony/libcdvd/cdvd000.c sceCdSearchFile
int sceCdSearchFile(sceCdlFILE *fp, const char *name)  {
    return sceCdLayerSearchFile(fp, name, 0);
}

int _sceCd_ncmd_prechk(int cmd);

// src: DW4 src/sony/libcdvd/cdvd000.c sceCdNcmdDiskReady
int sceCdNcmdDiskReady(void)  {
    int ret;

    if (_sceCd_ncmd_prechk(CD_PRECHK_NCMD_DISK_READY) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&_sceCd_cd_ncmd, CD_NCMD_DISK_READY, 0, 0, 0, _sceCd_ncmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    ret = UNCACHED_WORD(_sceCd_ncmdrdata);
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}

extern char D_002191D8[];

// src: DW4 src/sony/libcdvd/cdvd000.c sceCdSync
int sceCdSync(int mode)  {
    if (mode == 0) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_002191D8 /* "N cmd wait\n" */);
        }
        while (_sceCd_c_cb_sem || sceSifCheckStatRpc(&_sceCd_cd_ncmd.rpcd)) {
            DelayThread(4000);
        }
        return 0;
    }
    if (_sceCd_c_cb_sem || sceSifCheckStatRpc(&_sceCd_cd_ncmd.rpcd)) {
        return 1;
    }
    return 0;
}

extern char D_002191E8[];

// src: DW4 src/sony/libcdvd/cdvd000.c sceCdSyncS
int sceCdSyncS(int mode)  {
    if (mode == 0) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_002191E8 /* "S cmd wait\n" */);
        }
        while (sceSifCheckStatRpc(&_sceCd_cd_scmd.rpcd)) {
            DelayThread(4000);
        }
        return 0;
    }
    return sceSifCheckStatRpc(&_sceCd_cd_scmd.rpcd);
}

/* Hands out a channel's internals: 0x800N the N-command channel's, 0x801N the S-command channel's
 * semaphore (1), send buffer (2), receive buffer (3) and client (4). */
// src: DW4 src/sony/libcdvd/cdvd000.c _sceCdSC
int _sceCdSC(int cmd, int *result)  {
    *result = cmd == 0x8001 ? _sceCd_ncmd_semid
            : cmd == 0x8003 ? (int)_sceCd_ncmdrdata
            : cmd == 0x8002 ? (int)_sceCd_ncmdsdata
            : cmd == 0x8004 ? (int)&_sceCd_cd_ncmd
            : cmd == 0x8011 ? _sceCd_scmd_semid
            : cmd == 0x8013 ? (int)_sceCd_scmdrdata
            : cmd == 0x8012 ? (int)_sceCd_scmdsdata
            : cmd == 0x8014 ? (int)&_sceCd_cd_scmd
            : 0;
    return 1;
}

extern volatile int sceCdCbfunc_num;

extern volatile int sceCdCbfunc_number;

int _sceCd_ncmdrdata[24] __attribute__((aligned(64))) = {0};

int _sceCd_ncmdsdata[1024] __attribute__((aligned(128))) = {0};

extern sceSifClientData _sceCd_cd_ncmd;

extern int _sceCd_scmdrdata[264];

extern int _sceCd_scmdsdata[258];

extern sceSifClientData _sceCd_cd_scmd;
