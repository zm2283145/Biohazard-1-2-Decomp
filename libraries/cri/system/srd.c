// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > system > srd.c */
/* CRI sector reader (SRD): the one read request at a time, from the disc or from the host PC, and the checks around
   Sony's file calls.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/srd.c. */
#define SVM_LockDev SVM_LockRsc
#define SVM_UnlockDev SVM_UnlockRsc
#include "cri/string_2.h"
#include "sdk/libkernl.h"
#include "sdk/libcdvd.h"
#include "sdk/sifdev.h"
#include "cri/svm.h"
#include "cri/cri_srd.h"

struct SrdObj {
    signed char used;
    signed char devtype;
    signed char stat;
    signed char mode;
    int abort_request;
    int lsn;
    int sectors;
    void *buf;
    sceCdRMode rmode;
    void *host_buf;
    int pad1c;
    long long host_size;
    long long host_sector;
    int fd;
    int error;
};

extern int srd_enter_fg;
extern volatile int srd_geterror_locked[];
extern volatile int srd_geterror_call;
extern volatile unsigned int srd_wait_svr_cnt;
extern volatile int srd_debug_geterror;
extern volatile int srd_debug_rded_cnt;
extern int srd_filesystem64[];
extern int srd_host_lock;
int srd_check_dvd_error(SrdObj *srd);

void srd_exec_hst(SrdObj *srd);

SrdObj srd_obj = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    { 0, 0, 0, 0 },
    0,
    0,
    0,
    0,
    0,
    0,
};

char D_0021E0B0[56] = "\nSRD/PS2EE Ver.2.18a Build:Jul 28 2003 17:50:12\n";

char * volatile srd_build = (char *volatile)D_0021E0B0;

volatile int srd_dvd_exec_locked = 0;

volatile int srd_create_cnt = 0;

volatile int srd_history_pre = 0;

char D_0021E0E8[64] = "SRD: SRD_Destroy, invalidate srd handle. hn=%0x, srd_obj=%08x\r\n";

char D_0021E128[32] = "SRD: invalid SRD_Destroy.\r\n";

char D_0021E148[32] = "SRD: srd_wait_hst timeout.\r\n";

char D_0021E168[32] = "SRD: SRD_Break handle is NULL\r\n";

char D_0021E188[24] = "SRD: Already Break!\r\n";

char D_0021E1D0[32] = {
    "\123\122\104\072\040\163\143\145\103\144\102\162\145\141\153\040\151\163\040\146"
    "\141\151\154\056\040\045\144\012"
};

char D_0021E248[48] = "SRD: SRD_WaitForExecServer timeout.(10sec)\n";

char D_0021E278[16] = "SRD: SRD Info.\n";

char D_0021E288[32] = " srd_enter_fg       = %d\n";

char D_0021E2A8[32] = " srd_debug_geterror = %d\n";

char D_0021E2C8[32] = " srd_obj.stat       = %d\n";

char D_0021E2E8[32] = " srd_obj.devtype    = DVD\n";

char D_0021E308[32] = " srd_obj.devtype    = HOST\n";

char D_0021E328[32] = " Read Status(DVD=2/HST=1) = %d\n";

char D_0021E348[32] = "SRD: 64bit Host filesystem.\r\n";

char D_0021E368[24] = "SRD: Enable HostLock\r\n";

char D_0021E380[32] = {
    "\123\122\104\072\040\163\143\145\114\163\145\145\153\066\064\040\145\162\162\157"
    "\162\040\075\040\045\144\015\012"
};

char D_0021E3A0[32] = {
    "\123\122\104\072\040\163\143\145\114\163\145\145\153\040\145\162\162\157\162\040"
    "\075\040\045\144\015\012"
};

char D_0021E3C0[32] = {
    "\123\122\104\072\040\163\143\145\111\157\143\164\154\040\145\162\162\157\162\040"
    "\075\040\045\144\015\012"
};

char D_0021E3E0[32] = {
    "\123\122\104\072\040\163\143\145\117\160\145\156\040\145\162\162\157\162\040\075"
    "\040\045\144\015\012"
};

char D_0021E400[32] = {
    "\123\122\104\072\040\163\143\145\103\154\157\163\145\040\145\162\162\157\162\040"
    "\075\040\045\144\015\012"
};

char D_0021E420[32] = {
    "\123\122\104\072\040\163\143\145\122\145\141\144\040\145\162\162\157\162\040\075"
    "\040\045\144\015\012"
};

#ifdef VERSION_F2
char f2_D_00225040[48] = "\nDTR Ver.1.03 Build:Jul 28 2003 17:50:08\n";
#else
char D_0021E440[48] = "\nDTR Ver.1.03 Build:Jul 28 2003 17:50:08\n";
#endif

#ifndef VERSION_F2
int srd_enter_fg = 0;
#endif

volatile int srd_hst_exec_locked = 0;

int srd_destroy_cnt = 0;

volatile int srd_history = 0;

volatile int srd_debug_rdbg_cnt = 0;

volatile int srd_debug_rded_cnt = 0;

#ifdef VERSION_F2
int srd_enter_fg = 0;
#endif

/* Clears the request. */
// src: DW4 src/cri/srd.c srd_reset_obj
void srd_reset_obj(void) {
    srd_build; /* match: a read of the volatile pointer to the version text. */
    memset(&srd_obj, 0, sizeof(srd_obj));
}

/* Takes the one request handle, or 0 when it is in use. */
// src: DW4 src/cri/srd.c SRD_Create
SrdObj *SRD_Create(void) {
    SrdObj *srd = 0;

    SVM_LockVar();
    if (srd_obj.used == 0) {
        srd_reset_obj();
        srd_obj.used = 1;
        srd_obj.stat = 0;
        srd_obj.mode = -1;
        srd_obj.abort_request = 0;
        srd_create_cnt++;
        srd = &srd_obj;
    }
    SVM_UnlockVar();
    return srd;
}

/* Frees the handle; complains when it is another one or a read is still going on. */
// src: DW4 src/cri/srd.c SRD_Destroy
void SRD_Destroy(SrdObj *h) {
    SVM_LockVar();
    if (h != &srd_obj) {
        scePrintf(D_0021E0E8 /* "SRD: SRD_Destroy, invalidate srd handle. hn=%0x, srd_obj=%08x\r\n" */, h, &srd_obj);
    } else {
        if (h->stat != 0 && h->stat != 3 && h->stat != 9) {
            scePrintf(D_0021E128 /* "SRD: invalid SRD_Destroy.\r\n" */);
        }
        srd_reset_obj();
        srd_obj.used = 0;
        srd_destroy_cnt++;
    }
    SVM_UnlockVar();
}

/* Asks for sectors of the disc; 0 when the drive or the handle is busy. */
// src: DW4 src/cri/srd.c SRD_ReqRdDvd
int SRD_ReqRdDvd(SrdObj *srd, int lsn, int sectors, void *buf, sceCdRMode *mode) {
    int ret;
    int busy;

    ret = 0;
    SRD_SetHistory(0x1200);
    busy = sceCdSync(1);
    SRD_SetHistory(0x1201);
    if (busy == 1) {
        return 0;
    }
    SVM_LockVar();
    if (srd->stat == 0 || srd->stat == 3 || srd->stat == 9) {
        srd->devtype = 1;
        srd->stat = 1;
        srd->lsn = lsn;
        srd->rmode = *mode;
        srd->sectors = sectors;
        srd->buf = buf;
        srd->abort_request = 0;
        ret = 1;
    }
    SVM_UnlockVar();
    return ret;
}

/* Asks for sectors of an open file on the host; 0 when the handle is busy. */
// src: DW4 src/cri/srd.c SRD_ReqRdHst
int SRD_ReqRdHst(SrdObj *srd, int fd, long long sector, long long size, void *buf) {
    int queued = 0;

    SVM_LockVar();
    if (srd->stat == 0 || srd->stat == 3 || srd->stat == 9) {
        srd->devtype = 2;
        srd->stat = 1;
        srd->fd = fd;
        srd->host_buf = buf;
        srd->host_size = size;
        srd->host_sector = sector;
        srd->abort_request = 0;
        queued = 1;
    }
    SVM_UnlockVar();
    return queued;
}

/* The state of the request: 0 none, 1 asked for, 2 reading, 3 done, 9 error. */
// src: DW4 src/cri/srd.c SRD_GetStat
char SRD_GetStat(SrdObj *srd) {
    return srd->stat;
}

/* Waits a short while. */
// src: DW4 src/cri/srd.c srd_wait
void srd_wait(void) {
    int i;

    for (i = 0x3FFF; i > -1; i -= 32) {
    }
}

/* Waits until the drive is done. */
// src: DW4 src/cri/srd.c srd_wait_dvd
void srd_wait_dvd(SrdObj *srd) {
    SRD_SetHistory(0x1300);
    sceCdSync(0);
    SRD_SetHistory(0x1301);
}

/* Waits until the host's read is done, fails or takes too long. */
// src: DW4 src/cri/srd.c srd_wait_hst
void srd_wait_hst(SrdObj *f) {
    int busy;
    int ret;
    int count;

    busy = 1;
    count = 0;
    for (;;) {
        if (busy != 1) {
            return;
        }
        SRD_SetHistory(0x1100);
        ret = SRD_SceIoctl(f->fd, 1, &busy);
        SRD_SetHistory(0x1101);
        if (ret < 0) {
            f->stat = 9;
            f->error = ret;
            return;
        }
        srd_wait();
        if (++count > 0x9000) {
            scePrintf(D_0021E148 /* "SRD: srd_wait_hst timeout.\r\n" */);
            return;
        }
    }
}

/* Waits until the read that is going on is done. */
// src: DW4 src/cri/srd.c SRD_WaitComplete
void SRD_WaitComplete(SrdObj *h) {
    short i;
    int stat;
    SrdObj *srd;

    for (i = 0; i < 1000; i++) {
        SVM_Lock();
        if (srd_enter_fg == 1) {
            SVM_Unlock();
            srd_wait();
            continue;
        }
        srd_enter_fg = 1;
        SVM_Unlock();
        break;
    }
    stat = h->stat;
    if (stat == 2) {
        srd = &srd_obj;
        if (srd->devtype == 1) {
            srd_wait_dvd(h);
        }
        if (srd->devtype == stat) {
            srd_wait_hst(h);
        }
        if (h->stat != 9) {
            h->stat = 3;
            srd_debug_rded_cnt++;
        }
    }
    srd_enter_fg = 0;
}

/* The same for the one request there is. */
// src: DW4 src/cri/srd.c SRD_WaitCompleteVoid
void SRD_WaitCompleteVoid(void) {
    SRD_WaitComplete(&srd_obj);
}

/* Asks for the read to be given up. */
// src: DW4 src/cri/srd.c SRD_Break
void SRD_Break(SrdObj *object) {
    SVM_LockVar();
    if (object == 0) {
        scePrintf(D_0021E168 /* "SRD: SRD_Break handle is NULL\r\n" */);
    } else if (object->abort_request == 1) {
        scePrintf(D_0021E188 /* "SRD: Already Break!\r\n" */);
    } else {
        object->abort_request = 1;
    }
    SVM_UnlockVar();
}

/* One step of a read from the disc: gives a read up when asked to, starts one that was asked for, or looks whether it
   is done. */
// src: DW4 src/cri/srd.c srd_exec_dvd
void srd_exec_dvd(SrdObj *srd) {
    int busy;
    int result;

    if (srd->abort_request == 1) {
        switch (srd->stat) {
        case 2:
            SRD_SetHistory(0x1600);
            busy = sceCdBreak();
            SRD_SetHistory(0x1601);
            if (busy == 0) {
                scePrintf(D_0021E1D0 /* "SRD: sceCdBreak is fail. %d\n" */, srd_debug_geterror);
            }
            SRD_SetHistory(0x1700);
            sceCdSync(0);
            SRD_SetHistory(0x1701);
            srd->stat = 0;
            srd_debug_rded_cnt++;
            break;
        case 1:
        case 3:
        case 9:
            srd->stat = 0;
            break;
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
        }
        srd->abort_request = 0;
    }
    if (srd->stat == 1) {
        SRD_SetHistory(0x1800);
        busy = sceCdRead(srd->lsn, srd->sectors, srd->buf, &srd->rmode);
        SRD_SetHistory(0x1801);
        if (busy == 1) {
            srd_debug_rdbg_cnt++;
            srd->stat = 2;
        } else {
            srd->stat = 9;
            srd->error = -1;
        }
    }
    if (srd->stat == 2) {
        SRD_SetHistory(0x1900);
        busy = sceCdSync(1);
        SRD_SetHistory(0x1901);
        result = srd_check_dvd_error(srd);
        if (busy == 0) {
            srd->stat = (result == 1) ? 9 : 3;
            srd_debug_rded_cnt++;
        }
    }
}

/* Whether the server is at work. */
// src: DW4 src/cri/srd.c SRD_IsExecute
int SRD_IsExecute(void) {
    return srd_enter_fg;
}

/* One step of the request, unless the server is at work already. */
// src: DW4 src/cri/srd.c SRD_ExecServer
void SRD_ExecServer(void) {
    SrdObj *srd = &srd_obj;

    if (SVM_TestAndSet(&srd_enter_fg) == 0) {
        return;
    }
    if (srd->devtype == 1) {
        if (srd_dvd_exec_locked == 1) {
            SVM_LockDev();
        }
        srd_exec_dvd(srd);
        if (srd_dvd_exec_locked == 1) {
            SVM_UnlockDev();
        }
    }
    if (srd->devtype == 2) {
        if (srd_hst_exec_locked == 1) {
            SVM_LockDev();
        }
        srd_exec_hst(srd);
        if (srd_hst_exec_locked == 1) {
            SVM_UnlockDev();
        }
    }
    srd_enter_fg = 0;
}

/* Where the last request reads from: 1 the disc, 2 the host. */
// src: DW4 src/cri/srd.c SRD_GetDevTypeNow
signed char SRD_GetDevTypeNow(void) {
    return srd_obj.devtype;
}

/* The error of the last request. */
// src: DW4 src/cri/srd.c SRD_GetErrCode
int SRD_GetErrCode(void) {
    return srd_obj.error;
}

/* Waits until the server is not at work, for about ten seconds at most. */
// src: DW4 src/cri/srd.c SRD_WaitForExecServer
void SRD_WaitForExecServer(void) {
    srd_wait_svr_cnt = 0;
    while (srd_enter_fg == 1) {
        srd_wait_svr_cnt++;
        if (srd_wait_svr_cnt > 0x19640000) {
            scePrintf(D_0021E248 /* "SRD: SRD_WaitForExecServer timeout.(10sec)\n" */);
            break;
        }
    }
}

/* Sets whether the server holds the device lock during a step from the disc. */
// src: DW4 src/cri/srd.c SRD_LockedForDvdExec
void SRD_LockedForDvdExec(int value) {
    SRD_WaitForExecServer();
    srd_dvd_exec_locked = (signed char)value;
}

/* The same for a step from the host. */
// src: DW4 src/cri/srd.c SRD_LockedForHstExec
void SRD_LockedForHstExec(int value) {
    SRD_WaitForExecServer();
    srd_hst_exec_locked = (char)value;
}

/* Sets whether asking for the drive's error holds the lock. */
// src: DW4 src/cri/srd.c SRD_LockedForGetError
void SRD_LockedForGetError(int value) {
    SRD_WaitForExecServer();
    srd_geterror_locked[0] = (char)value;
}

/* Sets whether the drive is asked for its error. */
// src: DW4 src/cri/srd.c SRD_CallForGetError
void SRD_CallForGetError(int value) {
    SRD_WaitForExecServer();
    srd_geterror_call = (char)value;
}

/* Marks the request as failed. */
// src: DW4 src/cri/srd.c SRD_SetError
void SRD_SetError(void) {
    srd_obj.stat = 9;
}

/* Whether the drive is busy. */
// src: DW4 src/cri/srd.c SRD_GetReadStatusDvd
int SRD_GetReadStatusDvd(void) {
    int busy;

    SRD_SetHistory(0x2300);
    busy = sceCdSync(1);
    SRD_SetHistory(0x2301);
    return busy;
}

/* Whether a read from the host is going on. */
// src: DW4 src/cri/srd.c SRD_GetReadStatusHost
int SRD_GetReadStatusHost(void) {
    int status;

    if (srd_obj.stat == 2) {
        SVM_Lock();
        SRD_SetHistory(0x2400);
        if (SRD_SceIoctl(srd_obj.fd, 1, &status) < 0) {
            SRD_SetHistory(0x2401);
        } else {
            SRD_SetHistory(0x2402);
            if (status != 0) {
                SVM_Unlock();
                return 1;
            }
        }
        SVM_Unlock();
    }
    return 0;
}

/* Whether a read is going on: 2 from the disc, 1 from the host, 0 none. */
// src: DW4 src/cri/srd.c SRD_GetReadStatus
int SRD_GetReadStatus(void) {
    if (srd_obj.devtype == 1) {
        return SRD_GetReadStatusDvd() * 2;
    }
    if (srd_obj.devtype == 2) {
        return SRD_GetReadStatusHost();
    }
    return 0;
}

/* Prints the state of the reader. */
// src: DW4 src/cri/srd.c SRD_DebugPrint
int SRD_DebugPrint(void) {
    scePrintf(D_0021E278 /* "SRD: SRD Info.\n" */);
    scePrintf(D_0021E288 /* " srd_enter_fg       = %d\n" */, srd_enter_fg);
    scePrintf(D_0021E2A8 /* " srd_debug_geterror = %d\n" */, srd_debug_geterror);
    scePrintf(D_0021E2C8 /* " srd_obj.stat       = %d\n" */, srd_obj.stat);
    if (srd_obj.devtype == 1) {
        scePrintf(D_0021E2E8 /* " srd_obj.devtype    = DVD\n" */);
    }
    if (srd_obj.devtype == 2) {
        scePrintf(D_0021E308 /* " srd_obj.devtype    = HOST\n" */);
    }
    scePrintf(D_0021E328 /* " Read Status(DVD=2/HST=1) = %d\n" */, SRD_GetReadStatus());
    return 0;
}

/* How many reads have ended. */
// src: DW4 src/cri/srd.c SRD_GetReadEndCount
int SRD_GetReadEndCount(void) {
    return srd_debug_rded_cnt;
}

/* How many reads have begun. */
// src: DW4 src/cri/srd.c SRD_GetReadBeginCount
int SRD_GetReadBeginCount(void) {
    return srd_debug_rdbg_cnt;
}

/* Notes a number for the place in the code, and keeps the one before it, for finding hangs. */
// src: DW4 src/cri/srd.c SRD_SetHistory
void SRD_SetHistory(int value) {
    srd_history_pre = srd_history;
    srd_history = value;
}

/* The number noted last. */
// src: DW4 src/cri/srd.c SRD_GetHistory
int SRD_GetHistory(void) {
    return srd_history;
}

/* Sets whether seeks in host files take 64-bit positions. */
// src: DW4 src/cri/srd.c SRD_SetFilesystem64
void SRD_SetFilesystem64(int mode) {
    srd_filesystem64[0] = mode;
    if (mode == 1) {
        scePrintf(D_0021E348 /* "SRD: 64bit Host filesystem.\r\n" */);
    }
}

/* Whether seeks in host files take 64-bit positions. */
// src: DW4 src/cri/srd.c SRD_GetFilesystem64
int SRD_GetFilesystem64(void) {
    return srd_filesystem64[0];
}

/* Sets whether calls to the host hold the device lock. */
// src: DW4 src/cri/srd.c SRD_SetLockHost
void SRD_SetLockHost(int value) {
    srd_hst_exec_locked = (char)value;
    srd_host_lock = srd_hst_exec_locked;
    if (value == 1) {
        scePrintf(D_0021E368 /* "SRD: Enable HostLock\r\n" */);
    }
}

/* Whether calls to the host hold the device lock. */
// src: DW4 src/cri/srd.c SRD_GetLockHost
int SRD_GetLockHost(void) {
    return srd_host_lock;
}

/* Takes the device lock, if calls to the host hold it. */
// src: DW4 src/cri/srd.c srd_sw_lock
void srd_sw_lock(void) {
    if (srd_host_lock == 1) {
        SVM_LockDev();
    }
}

/* Gives back what srd_sw_lock took. */
// src: DW4 src/cri/srd.c srd_sw_unlock
void srd_sw_unlock(void) {
    if (srd_host_lock == 1) {
        SVM_UnlockDev();
    }
}

/* Moves the drive's head to a sector ahead of a read; gives the drive's error if it refuses, and 0 without doing
   anything when the server is at work. */
// src: DW4 src/cri/srd.c SRD_SetDvdSeekPos
int SRD_SetDvdSeekPos(int lsn) {
    int ok;
    int err;
    int ret;

    ret = SVM_TestAndSet(&srd_enter_fg);
    err = 0;
    if (ret != 0) {
        SRD_SetHistory(0x9600);
        ok = sceCdSeek(lsn);
        SRD_SetHistory(0x9601);
        if (ok == 0) {
            err = sceCdGetError();
        }
        srd_enter_fg = 0;
        ret = err;
    }
    return ret;
}

/* Sony's seek in a file, 64-bit if set so, with the lock and an error message. */
// src: DW4 src/cri/srd.c SRD_SceLseek
long long SRD_SceLseek(int fd, long long offset, int whence) {
    long long ret;

    srd_sw_lock();
    if (srd_filesystem64[0] == 1) {
        ret = sceLseek64(fd, offset, whence);
        if (ret < 0) {
            scePrintf(D_0021E380 /* "SRD: sceLseek64 error = %d\r\n" */, ret);
        }
    } else {
        ret = sceLseek(fd, offset, whence);
        if (ret < 0) {
            scePrintf(D_0021E3A0 /* "SRD: sceLseek error = %d\r\n" */, ret);
        }
    }
    srd_sw_unlock();
    return ret;
}

/* Sony's device call, with the lock and an error message. */
// src: DW4 src/cri/srd.c SRD_SceIoctl
int SRD_SceIoctl(int fd, int cmd, int *result) {
    int ret;

    srd_sw_lock();
    ret = sceIoctl(fd, cmd, result);
    if (ret < 0) {
        scePrintf(D_0021E3C0 /* "SRD: sceIoctl error = %d\r\n" */, ret);
    }
    srd_sw_unlock();
    return ret;
}

/* Sony's file open, with the lock and an error message. */
// src: DW4 src/cri/srd.c SRD_SceOpen
int SRD_SceOpen(const char *name, int flags) {
    int ret;

    srd_sw_lock();
    ret = sceOpen(name, flags);
    if (ret < 0) {
        scePrintf(D_0021E3E0 /* "SRD: sceOpen error = %d\r\n" */, ret);
    }
    srd_sw_unlock();
    return ret;
}

/* Sony's file close, with the lock and an error message. */
// src: DW4 src/cri/srd.c SRD_SceClose
int SRD_SceClose(int fd) {
    int ret;

    srd_sw_lock();
    ret = sceClose(fd);
    if (ret < 0) {
        scePrintf(D_0021E400 /* "SRD: sceClose error = %d\r\n" */, ret);
    }
    srd_sw_unlock();
    return ret;
}

/* Sony's file read, with the lock and an error message. */
// src: DW4 src/cri/srd.c SRD_SceRead
int SRD_SceRead(int fd, void *buf, int size) {
    int ret;

    srd_sw_lock();
    ret = sceRead(fd, buf, size);
    if (ret < 0) {
        scePrintf(D_0021E420 /* "SRD: sceRead error = %d\r\n" */, ret);
    }
    srd_sw_unlock();
    return ret;
}

volatile int srd_geterror_locked[4] = {
    0, 1, 0, 0,
};

#ifdef VERSION_F2
int srd_filesystem64[3] = {
    0, 0, (int)f2_D_00225040,
};
#else
int srd_filesystem64[3] = {
    0, 0, (int)D_0021E440,
};
#endif
