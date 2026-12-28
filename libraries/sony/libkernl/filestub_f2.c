// cc: ee-gcc2.9-991111 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > sony > libkernl > filestub_f2.c */
/* Sony's kernel library (libkernl): file calls that the sound processor carries out.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/sony/libkernl/filestub.c. */
#define __ps2_klibinfo__ D_001F0320
#define _fswildcard D_001F03F0
#include "sdk/libkernl/eekernel.h"
#include "sdk/sif.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"
#define FS_MAX_IOB 32
#define FS_PATH_MAX 1024
#define FS_OPEN 0
#define FS_RMDIR 8
#define FS_DELDRV 16
#define FS_CHDIR 18
#define FS_UMOUNT 21
#define UNCACHED_WORD(p) (*(int *)((unsigned int)(p) | 0x20000000))
#define FIRST_VARARG(last, type) (*(type *)((char *)__builtin_next_arg(last) - 6 * 8))
#define SCE_EAGAIN (-11)
#define SCE_ENODEV (-19)
#define SCE_EVERSION (-65540)

typedef struct {
    int fd;
    int mode;
    int pad[2];
} _sceFsIob;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    int fd;
    int mode;
    char name[FS_PATH_MAX];
} FsOpenRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    unsigned int flag;
    int mode;
    char name[FS_PATH_MAX];
    int iob;
} FsOpenCallRequest;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    char device[FS_PATH_MAX];
    char path[FS_PATH_MAX];
    char arg[FS_PATH_MAX];
    int flag;
    int arglen;
} FsMountRequest;

extern int _fs_init;
extern int _fs_iob_semid;
extern union {
    FsOpenRequest open;
    FsMountRequest mount;
} _send_data;
extern int _rcv_data_rpc[16];
extern _sceFsIob _iob[FS_MAX_IOB];
extern sceSifClientData _cd;
extern char _fsversion[4];
extern char *_fswildcard;

int sceFsInit(void);
_sceFsIob *new_iob(void);
int _sceFsWaitS(int cmd);
void _sceFsSigSema(void);
int _sceCallCode(const char *name, int cmd);

char D_00221408[8] = "....";

char *D_001F03F0 = (char *)D_00221408;

/* Nonzero when fileio's version differs from libkernl's and neither is the wildcard. */
// src: DW4 src/sony/libkernl/filestub.c _fs_version
int _fs_version(void) {
    char *expected = &__ps2_klibinfo__[12];
    char *version = _fsversion;
    int result = 0;
    if (memcmp(version, expected, 4) != 0 && memcmp(version, _fswildcard, 4) != 0) {
        result = memcmp(expected, _fswildcard, 4) != 0;
    }
    return result;
}

/* Opens a file. Sends the request, waits for its answer on a semaphore of its own, and returns the number of the
   file or a negative error. */
// src: DW4 src/sony/libkernl/filestub.c sceOpen
int sceOpen(const char *name, int flag, ...) {
    FsOpenCallRequest *req = (FsOpenCallRequest *)&_send_data;
    _sceFsIob *io;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int index;
    int mode;
    int i;
    _sceFsWaitS(FS_OPEN);
    if (_fs_init == 0) {
        sceFsInit();
    }
    if (_fs_version() != 0) {
        _sceFsSigSema();
        return SCE_EVERSION;
    }
    io = new_iob();
    if (io == 0) {
        _sceFsSigSema();
        return SCE_ENODEV;
    }
    mode = FIRST_VARARG(flag, int);
    for (i = 0; i < FS_PATH_MAX; i++) {
        if ((req->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == FS_PATH_MAX) {
        req->name[FS_PATH_MAX - 1] = 0;
    }
    req->flag = flag & 0x7fffffff;
    req->mode = mode;
    index = io - _iob;
    req->iob = index;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->result = &result;
    req->sema = sema;
    req->resultSize = 4;
    if (sceSifCallRpc(&_cd, FS_OPEN, 0, &_send_data, sizeof(FsOpenCallRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return SCE_EAGAIN;
    }
    sent = UNCACHED_WORD(_rcv_data_rpc);
    _sceFsSigSema();
    if (sent == 0) {
        DeleteSema(sema);
        return SCE_EAGAIN;
    }
    WaitSema(sema);
    DeleteSema(sema);
    if (result < 0) {
        WaitSema(_fs_iob_semid);
        io->mode = 0;
        SignalSema(_fs_iob_semid);
        return result;
    }
    sent = index;
    WaitSema(_fs_iob_semid);
    io->fd = result;
    io->mode |= flag;
    SignalSema(_fs_iob_semid);
    return sent;
}

/* Removes a folder. */
// src: DW4 src/sony/libkernl/filestub.c sceRmdir
int sceRmdir(const char *name) {
    return _sceCallCode(name, FS_RMDIR);
}

/* Removes a device driver. */
// src: DW4 src/sony/libkernl/filestub.c sceDelDrv
int sceDelDrv(const char *name) {
    return _sceCallCode(name, FS_DELDRV);
}

/* Changes the current folder. */
// src: DW4 src/sony/libkernl/filestub.c sceChdir
int sceChdir(const char *name) {
    return _sceCallCode(name, FS_CHDIR);
}

/* Takes a file system off its device name. */
// src: DW4 src/sony/libkernl/filestub.c sceUmount
int sceUmount(const char *device) {
    return _sceCallCode(device, FS_UMOUNT);
}

unsigned int __tbl_ee_retbuf_sel_f2_0[2] __asm__("ee_retbuf_sel") __attribute__((section(".data.ee_retbuf_sel"))) = {
    0x00000000U, 0x00000000U,
};
