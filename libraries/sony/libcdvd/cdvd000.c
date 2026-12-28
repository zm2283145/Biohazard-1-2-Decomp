// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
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

int cb_thid = 0;

extern volatile int cb_semid;

extern volatile int Init_seq;

extern volatile int _sceCd_ncmd_semid;

extern volatile int _sceCd_scmd_semid;

extern volatile int _sceCd_rcmd_semid;

extern volatile int _sceCd_c_cb_sem;

extern int _icmd_bind[];

extern CdCallback sceCdCbfunc;

char D_00219100[40] = "sceCdCbfunc= %d sceCdCbfunc_num= %d\n";

char D_002191D8[16] = "N cmd wait\n";

char D_002191E8[16] = "S cmd wait\n";

volatile int sceCdCbfunc_num __attribute__((section(".data.sceCdCbfunc_num"))) = 0;

// src: SYPHON src/CW_PS2Support/gcc_wrapper_2.c Newlib_SysExit_Thunk
void Newlib_SysExit_Thunk(int a0) {
    Exit(a0);
}

#ifdef VERSION_F2
int dpcmp(double a, double b);

/* Metrowerks' wrapper for "not equal" on doubles: whether dpcmp says they differ. File 2 only. */
// src: CVX src/ps2/veronica/prog/gcc_wrapper.c _dpfne
int _dpfne(double a, double b) {
    return dpcmp(a, b) != 0;
}
#endif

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

extern void *D_0023C484;    /* sceCdCb_Gp: the $gp sceCdCallback recorded */
extern volatile int D_0023C494;   /* sceCdPoffCbfunc_num */
extern char D_00219100[];   /* "sceCdCbfunc= %d sceCdCbfunc_num= %d\n" */
extern int my_thid;
extern struct ThreadParam my_th_info;
extern struct ThreadParam D_0023C4D0;   /* cb_tp: the callback thread's parameters */
int StartThread(int thread, void *arg);
void scePrintf(const char *format, ...);

/* The callback thread: waits for a finished command and calls the game's callback with its reason, on the $gp the
   game had when it set the callback. Ends itself when cdvd_exit asks (reason -1). Both games. */
// src: DW4 src/sony/libcdvd/cdvd000.c _sceCd_cbLoop
void _sceCd_cbLoop(void *arg) {
    void *gp;

    while (1) {
        WaitSema(cb_semid);
        if (sceCdCbfunc_num == -1) {
            _sceCd_c_cb_sem = 0;
            sceCdCbfunc_num = 0;
            cb_thid = 0;
            D_0023C494 = 0;
            ExitDeleteThread();
        }
        if (SCE_CD_debug > 0) {
            scePrintf(D_00219100, sceCdCbfunc, sceCdCbfunc_number);
        }
        if (sceCdCbfunc != 0 && sceCdCbfunc_number != 0) {
            /* the $gp switch has no C form */
            __asm__ volatile("move %0, $28\n\tlw $28, %1" : "=&r"(gp) : "m"(D_0023C484));
            sceCdCbfunc(sceCdCbfunc_number);
            __asm__("move $28, %0" : : "r"(gp));
        }
        _sceCd_c_cb_sem = 0;
    }
}

/* Starts the callback thread with the given priority and stack (1), or only changes its priority when it runs (0).
   Both games. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdInitEeCB
int sceCdInitEeCB(int cb_prio, void *stack_addr, int stack_size) {
    int ret = 1;

    if (cb_thid == 0) {
        my_thid = GetThreadId();
        ReferThreadStatus(my_thid, &my_th_info);
        D_0023C4D0.stackSize = stack_size;
        D_0023C4D0.entry = _sceCd_cbLoop;
        D_0023C4D0.stack = stack_addr;
        D_0023C4D0.gpReg = 0;
        D_0023C4D0.initPriority = cb_prio;
        cb_thid = CreateThread(&D_0023C4D0);
        StartThread(cb_thid, 0);
    } else {
        ChangeThreadPriority(cb_thid, cb_prio);
        ret = 0;
    }
    return ret;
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
    _icmd_bind[0] = 1;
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

int _icmd_bind[2] = {
    -1, -1,
};

int __sceCdCbfunc_number __asm__("sceCdCbfunc_number") __attribute__((section(".data.sceCdCbfunc_num"))) = 0;
