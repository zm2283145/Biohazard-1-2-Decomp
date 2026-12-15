// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > filestub_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/filestub.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libkernl/eekernel.h"
#include "sdk/sif.h"
#include "sdk/sifdev.h"
#include "sdk/libkernl.h"
#include "cri/string_2.h"
#define FS_MAX_IOB 32
#define FS_PATH_MAX 1024
#define FS_WRITE 3
#define FS_LSEEK 4
#define FS_LSEEK64 22
#define UNCACHED_WORD(p) (*(int *)((unsigned int)(p) | 0x20000000))
#define SCE_NOWAIT 0x8000
#define SCE_NOWBDC 0x20000000
#define SCE_EBADF (-9)
#define SCE_EAGAIN (-11)
#define UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))
#define FS_NOWAIT_SLOTS 32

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
    int fd;
    int offset;
    int whence;
    int iob;
} FsLseekRequest;

typedef struct {
    int sema;
    long long *result;
    int resultSize;
    int fd;
    long long offset;
    int whence;
    int iob;
} FsLseek64Request;

typedef struct {
    int sema;
    int *result;
    int resultSize;
    int fd;
    const void *buf;
    unsigned int size;
    unsigned int headSize;
    char head[16];
    int iob;
} FsWriteRequest;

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

extern volatile int _sceFs_q[FS_NOWAIT_SLOTS];

extern int _fs_init;

extern int _fs_fsq_semid;

extern union {
    FsOpenRequest open;
    FsMountRequest mount;
} _send_data;

extern int _rcv_data_rpc[16];

extern _sceFsIob _iob[FS_MAX_IOB];

extern sceSifClientData _cd;

#define FS_QUEUE_NOWAIT(req) \
    { \
        WaitSema(_fs_fsq_semid); \
        for (i = 0; i < FS_NOWAIT_SLOTS; i++) { \
            if (_sceFs_q[i] == -1) { \
                _sceFs_q[i] = (req)->sema; \
                (req)->sema = -(req)->sema; \
                break; \
            } \
        } \
        SignalSema(_fs_fsq_semid); \
    }

_sceFsIob *get_iob(unsigned int fd);

int _sceFsWaitS(int cmd);

void _sceFsSigSema(void);

// src: DW4 src/sony/libkernl/filestub.c sceLseek
int sceLseek(int fd, int offset, int whence)  {
    _sceFsIob *io = get_iob(fd);
    FsLseekRequest *req = (FsLseekRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int mode;
    int i;
    _sceFsWaitS(FS_LSEEK);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (io == 0 || (mode = io->mode) == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    req->fd = io->fd;
    req->offset = offset;
    req->whence = whence;
    req->iob = io - _iob;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 4;
    if (mode & SCE_NOWAIT) FS_QUEUE_NOWAIT(req)
    if (sceSifCallRpc(&_cd, FS_LSEEK, 0, &_send_data, sizeof(FsLseekRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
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
    /* matching construct: manual spelling search — keeps gcse from reusing the first test's result */
    if ((short)mode & SCE_NOWAIT) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

// src: DW4 src/sony/libkernl/filestub.c sceWrite
int sceWrite(int fd, const void *buf, int size)  {
    _sceFsIob *io = get_iob(fd);
    FsWriteRequest *req = (FsWriteRequest *)&_send_data;
    struct SemaParam param;
    int result;
    int sema;
    int sent;
    int mode;
    int headSize;
    int i;
    int j;
    _sceFsWaitS(FS_WRITE);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (io == 0 || (mode = io->mode) == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    req->fd = io->fd;
    req->iob = io - _iob;
    req->size = size;
    req->buf = buf;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 4;
    if (mode & SCE_NOWAIT) FS_QUEUE_NOWAIT(req)
    if (((unsigned int)buf & 0xf) == 0) {
        headSize = 0;
    } else {
        headSize = (((unsigned int)buf >> 4) << 4) + 16 - (unsigned int)buf;
    }
    if (size < headSize) {
        headSize = size;
    }
    if (!(mode & SCE_NOWBDC)) {
        sceSifWriteBackDCache((void *)buf, size);
    }
    buf = UNCACHED(buf);
    req->headSize = headSize;
    for (j = 0; j < headSize; j++) {
        req->head[j] = ((const char *)buf)[j];
    }
    if (sceSifCallRpc(&_cd, FS_WRITE, 0, &_send_data, sizeof(FsWriteRequest), _rcv_data_rpc, 4, 0, 0) < 0) {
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
    /* matching construct: manual spelling search — keeps gcse from reusing the first test's result */
    if ((short)mode & SCE_NOWAIT) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}

// src: DW4 src/sony/libkernl/filestub.c sceLseek64
long long sceLseek64(int fd, long long offset, int whence)  {
    _sceFsIob *io = get_iob(fd);
    FsLseek64Request *req = (FsLseek64Request *)&_send_data;
    struct SemaParam param;
    long long result;
    int sema;
    int sent;
    int mode;
    int i;
    _sceFsWaitS(FS_LSEEK64);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (io == 0 || (mode = io->mode) == 0) {
        _sceFsSigSema();
        return SCE_EBADF;
    }
    req->fd = io->fd;
    req->offset = offset;
    req->whence = whence;
    req->iob = io - _iob;
    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    sema = CreateSema(&param);
    req->sema = sema;
    req->result = &result;
    req->resultSize = 8;
    if (mode & SCE_NOWAIT) FS_QUEUE_NOWAIT(req)
    if (sceSifCallRpc(&_cd, FS_LSEEK64, 0, &_send_data, sizeof(FsLseek64Request), _rcv_data_rpc, 4, 0, 0) < 0) {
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
    /* matching construct: manual spelling search — keeps gcse from reusing the first test's result */
    if ((short)mode & SCE_NOWAIT) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
