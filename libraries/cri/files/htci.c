// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > htci.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/htci.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#ifdef VERSION_F2   /* File 2's names for these */
#define htci_err_func htg_ci_err_func
#define htci_files htg_ci_obj
#define htci_lock htci_execserver_enter_flg
#endif
#ifdef VERSION_F2   /* File 2's names for these */
#define htci_err_obj htg_ci_err_obj
#endif
#include "cri/cri_cvfs.h"
#include "cri/string_2.h"
#include "cri/svm.h"
#include "cri/cri_srd.h"
#include "cri/htci.h"
#include "cri/adxmsg.h"

typedef struct HtCiFile {
    signed char used;       /* 0x00 */
    signed char cached;     /* 0x01 */
    signed char state;      /* 0x02 */
    signed char rsv;        /* 0x03 */
    long long size;         /* 0x08 */
    int nsct;               /* 0x10 */
    int end_fg;             /* 0x14 */
    int fd;                 /* 0x18 */
    int pos;                /* 0x1c */
    char *buf;              /* 0x20 */
    int req;                /* 0x24 */
    int done;               /* 0x28 */
    SrdObj *stm;            /* 0x2c */
} HtCiFile;

typedef struct HtCiFileLoc {
    int fd;
    int size;
} HtCiFileLoc;

typedef struct HtCiTable {
    int files;
    unsigned int nfiles;
    int nent;
    int namelen;
} HtCiTable;

void htCiExecServer(void);

void htCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context);

int htCiGetFileSize(const char *fname);

int htCiSeek(HtCiFile *h, int offset, int origin);

int htCiTell(HtCiFile *h);

int htCiReqRd(HtCiFile *h, int nsct, char *buf);

int htCiGetStat(HtCiFile *h);

int htCiGetSctLen(void);

int htCiGetNumTr(HtCiFile *h);

int htCiIsExistFileOnHost(const char *name);

int htCiOptFn1(void *obj, int code);


void (*htci_err_func)(void *context, const char *message, void *detail) = 0;

extern void *htci_err_obj;

int htci_lock = 0;

HtCiFile htci_files[13] = {0};

char htci_path[304] = {0};

HtCiTable htci_dir_table = {0};

int htci_open_mode = 0x8001;

extern char htci_root_dir[264];

extern char htci_prefix[40];

long htCiGetFileSize64(const char *fname);

int htCiGetStat(HtCiFile *h);

void htci_conv_fname(const char *name, char *out);

int htci_analysis_flist(char *buf, char *list, int n, int nameLen);

void htci_init_flist(void);

void htci_get_finf(const char *name, HtCiFileLoc *loc);

#ifndef VERSION_F2
HtCiFile *htCiOpen(const char *fname, void *atr, int rw);
void htCiClose(HtCiFile *h);
void htCiStopTr(HtCiFile *h);
#endif

#ifdef VERSION_F2
extern CvFsVtbl htci_vtbl; /* File 2 takes some of its functions from other files */

char D_00225670[64] __attribute__((aligned(16))) = "\nHTCI/PS2EE Ver.2.68 Build:Jul 28 2003 17:50:10\n";

char * volatile htci_build = (char *volatile)D_00225670;
#else
char D_0021EA70[64] __attribute__((aligned(16))) = "\nHTCI/PS2EE Ver.2.68 Build:Jul 28 2003 17:50:10\n";

char * volatile htci_build = (char *volatile)D_0021EA70;

void *htci_err_obj = 0;

CvFsVtbl htci_vtbl __attribute__((aligned(8))) = {
    (void (*)(void))htCiExecServer, (void (*)(CvFsErrFn func, void *obj))htCiEntryErrFunc,
    (int (*)(const char *path))htCiGetFileSize, 0, (int (*)(const char *fname, void *atr, int rw))htCiOpen,
    (void (*)(int fd))htCiClose, (int (*)(int fd, int offset, int origin))htCiSeek, (int (*)(int fd))htCiTell,
    (int (*)(int fd, int nsct, void *buf))htCiReqRd, 0, (void (*)(int fd))htCiStopTr, (int (*)(int fd))htCiGetStat,
    (int (*)(int fd))htCiGetSctLen, 0, (int (*)(int fd))htCiGetNumTr, 0,
    (int (*)(const char *path))htCiIsExistFileOnHost, 0, 0, 0, 0, 0, 0, 0, htCiOptFn1, 0,
};
#endif

char D_0021EAD8[48] = "E0092704:fname is null.(htCiGetFileSize)";

char D_0021EB08[32] = "HTCI: sceOpen failed. \"%s\"\n";

char D_0021EB28[40] = "E0092705:sceOpen fail.(htCiGetFileSize)";

char D_0021EB50[56] = "HTCI: sceOpen failed. IOP Module version is invalid.\n";

char D_0021EB88[40] = "E0082101:sceOpen fail.(htCiGetFileSize)";

char D_0021EBB0[56] = "HTCI: sceOpen failed. file desc is insufficient.\n";

char D_0021EBE8[48] = "E0092706:sceLseek fail.(htCiGetFileSize)";

char D_0021EC18[48] = "E0092707:sceClose fail.(htCiGetFileSize)";

char D_0021EC48[40] = "E0092708:fname is null.(htCiOpen)";

char D_0021EC70[40] = "E0092709:rw is illigal.(htCiOpen)";

char D_0021EC98[48] = "E0092710:not enough handle resource.(htCiOpen)";

char D_0021ECC8[40] = "HTCI: File cache was not hit. \"%s\"\n";

char D_0021ECF0[40] = "E0092711:sceOpen fail.(htCiOpen)";

char D_0021ED18[24] = "HTCI: Failed sceClose\n";

char D_0021ED30[24] = "E0092712:handl is null.";

char D_0021ED48[32] = "E0092713:nsct < 0.(htCiReqRd)";

char D_0021ED68[40] = "E0092714:buf is null.(htCiReqRd)";

char D_0021ED90[24] = "E0082401:handl is null.";

char D_0021EDA8[32] = "HTCI: htCiStopTr timeout.\r\n";

char D_0021EDD8[40] = "HTCI: \"%s\" can't Open.(sceOpen)\n";

char D_0021EE00[32] = "HTCI: \"%s\" Opened.(sceOpen)\n";

char D_0021EE20[24] = "HTCI: Total %d files.\n";

char D_0021EE38[48] = "HTCI: Error, Can't load all cache file.%c";

char D_0021EE68[40] = "HTCI: \"%s\" can't Close.(sceClose)\n";

char D_0021EE90[32] = "HTCI: \"%s\" Closed.(sceClose)\n";

char D_0021EEB0[24] = "HTCI: Total %d files\n";

char D_0021EEC8[48] = "HTCI: Invalidate filelist buffer pointer.\r\n";

char D_0021EEF8[48] = "HTCI: Invalidate filelist buffer size.\r\n";

char D_0021EF28[40] = "HTCI: Can't read filelist file.(%s)\n";

char D_0021EF50[48] = "E0111501:can't read filelist.(htCiLoadDirInfo)";

#ifdef VERSION_F2
void *htg_ci_err_obj = 0;
#endif

// src: DW4 src/cri/htci.c htCiGetFileSystem64
int htCiGetFileSystem64(void)  {
    return SRD_GetFilesystem64();
}

// src: DW4 src/cri/htci.c htCiSetLockHost
void htCiSetLockHost(int sw)  {
    SRD_SetLockHost(sw);
}

// src: DW4 src/cri/htci.c htCiGetLockHost
int htCiGetLockHost(void)  {
    return SRD_GetLockHost();
}

// src: DW4 src/cri/htci.c htCiGetInterface
CvFsVtbl *htCiGetInterface(void)  {
    htci_build;
    htCiSetRootDir(0);
    htCiSetAccessName(0);
    return &htci_vtbl;
}

// src: DW4 src/cri/htci.c htci_wait
void htci_wait(void)  {
    int count;
    /* match: GCC deletes this empty loop when the test is `count >= 0` */
    for (count = 0x1FFF; count > -1; count -= 32) {
    }
}

// src: DW4 src/cri/htci.c htci_call_errfn
void htci_call_errfn(void *detail, const char *message)  {
    if (htci_err_func != 0) {
        htci_err_func(htci_err_obj, message, detail);
    }
}

// src: DW4 src/cri/htci.c htci_is_exec_hn
int htci_is_exec_hn(void)  {
    int i;
    for (i = 0; i < 13; i++) {
        if (htci_files[i].used == 1 && htci_files[i].state == 2) {
            return 1;
        }
    }
    return 0;
}

// src: DW4 src/cri/htci.c htci_is_exec_hn_one
int htci_is_exec_hn_one(HtCiFile *h)  {
    int result;
    int ret;
    SRD_SetHistory(0x4000);
    result = SRD_SceIoctl(h->fd, 1, &h->end_fg);
    SRD_SetHistory(0x4001);
    ret = 0;
    if (result >= 0) {
        ret = h->end_fg != 1;
    }
    return ret;
}

// src: DW4 src/cri/htci.c htci_zero_padding
void htci_zero_padding(HtCiFile *h, int nsct)  {
    unsigned long long end;
    int n;
    end = ((unsigned long long)h->pos + h->req) << 11;
    if (h->size < end) {
        n = end - h->size;
        memset(h->buf + (h->req << 11) - n, 0, n);
    }
}

void htCiExecHndl(HtCiFile *h);

/* Finishes the handle's read once its SRD request ends (dvCiExecHndl's shape on the host file system). */
void htCiExecHndl(HtCiFile *h)  {
    if (h->stm == NULL) {
        return;
    }
    SVM_LockVar();
    switch (SRD_GetStat(h->stm)) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    case 9:
        h->state = 3;
        SRD_Destroy(h->stm);
        h->stm = NULL;
        break;
    case 3:
        h->done = h->req;
        h->state = 1;
        h->pos += h->req;
        SRD_Destroy(h->stm);
        h->stm = NULL;
        break;
    case 0:
        h->state = 0;
        SRD_Destroy(h->stm);
        h->stm = NULL;
        break;
    }
    SVM_UnlockVar();
}

// src: DW4 src/cri/htci.c htCiExecServer
void htCiExecServer(void)  {
    int i;
    if (SVM_TestAndSet(&htci_lock) != 0) {
        for (i = 0; i < 13; i++) {
            if (htci_files[i].used == 1) {
                htCiExecHndl(&htci_files[i]);
            }
        }
        htci_lock = 0;
    }
}

// src: DW4 src/cri/htci.c htCiEntryErrFunc
void htCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context)  {
    htci_err_func = callback;
    htci_err_obj = context;
}

// src: DW4 src/cri/htci.c htCiIsExistFileOnHost
int htCiIsExistFileOnHost(const char *name)  {
    HtCiFileLoc loc;
    int fd;
    if (name == 0) {
        return 0;
    }
    htci_get_finf(name, &loc);
    if (loc.size == 0) {
        htci_conv_fname(name, htci_path);
        SRD_SetHistory(0x4200);
        fd = SRD_SceOpen(htci_path, 1);
        SRD_SetHistory(0x4201);
        if (fd < 0) {
            return 0;
        }
        SRD_SetHistory(0x4300);
        SRD_SceClose(fd);
        SRD_SetHistory(0x4301);
    }
    return 1;
}

// src: DW4 src/cri/htci.c htCiGetFileSize
int htCiGetFileSize(const char *fname)  {
    return htCiGetFileSize64(fname);
}

long htCiGetFileSize64(const char *fname);

// src: DW4 src/cri/htci.c htci_get_fsize_opened
long htci_get_fsize_opened(int fd)  {
    long result;
    SRD_SetHistory(0x4700);
    result = SRD_SceLseek(fd, 0, 0);
    SRD_SetHistory(0x4701);
    if (result < 0) {
        return 0;
    }
    SRD_SetHistory(0x4800);
    result = SRD_SceLseek(fd, 0, 2);
    SRD_SetHistory(0x4801);
    if (result < 0) {
        return 0;
    }
    return result;
}

// src: DW4 src/cri/htci.c htci_alloc
HtCiFile *htci_alloc(void)  {
    HtCiFile *found = 0;
    int i;
    for (i = 0; i < 13; i++) {
        if (htci_files[i].used == 0) {
            found = &htci_files[i];
        }
    }
    return found;
}

// src: DW4 src/cri/htci.c htci_free
extern char D_0021ED18[];
int htg_ci_dbg_out_lv = 0;
void htCiStopTr(HtCiFile *h);
void htci_free(HtCiFile *h);

/* Stops any read, closes the host file unless it came from the file cache, and frees the handle. */
void htCiClose(HtCiFile *h) {
    int result;

    if (h != 0) {
        if ((unsigned char)h->state >= 2) {
            htCiStopTr(h);
        }
        if (h->cached == 0) {
            SRD_SetHistory(0x5000);
            result = SRD_SceClose(h->fd);
            SRD_SetHistory(0x5001);
            if (result < 0 && htg_ci_dbg_out_lv == 0) {
                scePrintf(D_0021ED18);
            }
        }
        h->used = 0;
        htci_free(h);
    }
}

void htci_free(HtCiFile *h)  {
    memset(h, 0, sizeof(HtCiFile));
}

extern char D_0021ED30[];

// src: DW4 src/cri/htci.c htCiSeek
int htCiSeek(HtCiFile *h, int offset, int origin)  {
    int position;
    if (h == 0) {
        htci_call_errfn(h, D_0021ED30 /* "E0092712:handl is null." */);
        return 0;
    }
    if (origin == 0) {
        h->pos = offset;
    } else if (origin == 2) {
        h->pos = h->nsct + offset;
    } else if (origin == 1) {
        h->pos += offset;
    }
    position = h->pos;
    h->done = 0;
    if (position >= h->nsct) {
        position = h->nsct;
    }
    if (position < 0) {
        position = 0;
    }
    h->pos = position;
    return position;
}

extern char D_0021ED30[];

// src: DW4 src/cri/htci.c htCiTell
int htCiTell(HtCiFile *h)  {
    if (h == 0) {
        htci_call_errfn(0, D_0021ED30 /* "E0092712:handl is null." */);
        return 0;
    }
    return h->pos;
}

extern char D_0021ED30[];

extern char D_0021ED48[];

extern char D_0021ED68[];

// src: DW4 src/cri/htci.c htCiReqRd
int htCiReqRd(HtCiFile *h, int nsct, char *buf)  {
    unsigned long nbyte;
    if (h == 0) {
        htci_call_errfn(h, D_0021ED30 /* "E0092712:handl is null." */);
        return 0;
    }
    if (nsct < 0) {
        htci_call_errfn(h, D_0021ED48 /* "E0092713:nsct < 0.(htCiReqRd)" */);
        return 0;
    }
    if (buf == 0) {
        htci_call_errfn(h, D_0021ED68 /* "E0092714:buf is null.(htCiReqRd)" */);
        return 0;
    }
    if (htci_is_exec_hn() == 1) {
        return 0;
    }
    if (h->state == 2) {
        return 0;
    }
    if (nsct == 0) {
        h->state = 1;
        return 0;
    }
    h->stm = SRD_Create();
    if (h->stm == 0) {
        return 0;
    }
    h->buf = buf;
    h->req = (nsct < h->nsct - h->pos) ? nsct : h->nsct - h->pos;
    nbyte = nsct << 11;
    if (h->size < nbyte) {
        nbyte = h->size;
    }
    htci_zero_padding(h, h->req);
    if (SRD_ReqRdHst(h->stm, h->fd, h->pos, nbyte, buf) == 0) {
        return 0;
    }
    if (htci_open_mode == 1) {
        SRD_WaitForExecServer();
        SRD_ExecServer();
        h->pos += h->req;
        SRD_Destroy(h->stm);
        h->stm = 0;
        h->state = 1;
        h->done = h->req;
    } else {
        h->state = 2;
        h->done = 0;
    }
    h->end_fg = 0;
    return h->req;
}

extern char D_0021ED30[];

// src: DW4 src/cri/htci.c htCiGetStat
int htCiGetStat(HtCiFile *h)  {
    if (h == 0) {
        htci_call_errfn(0, D_0021ED30 /* "E0092712:handl is null." */);
        return 0;
    }
    return h->state;
}

// src: DW4 src/cri/htci.c htCiGetSctLen
int htCiGetSctLen(void)  {
    return 0x800;
}

extern char D_0021ED30[];

// src: DW4 src/cri/htci.c htCiGetNumTr
int htCiGetNumTr(HtCiFile *h)  {
    if (h == 0) {
        htci_call_errfn(0, D_0021ED30 /* "E0092712:handl is null." */);
        return 0;
    }
    if (h->state == 1) {
        return h->done << 11;
    }
    return 0;
}

// src: DW4 src/cri/htci.c htci_get_filesize64
long htci_get_filesize64(const char *fname)  {
    return htCiGetFileSize64(fname);
}

// src: DW4 src/cri/htci.c htci_getnumtr_upper
int htci_getnumtr_upper(h)
    HtCiFile *h;
{
    unsigned long long size = (long long)h->done << 11;
    return (long long)(h->size < size ? h->size : size) >> 32;
}

// src: DW4 src/cri/htci.c htci_getnumtr_lower
int htci_getnumtr_lower(h)
    HtCiFile *h;
{
    unsigned long long size = (long long)h->done << 11;
    return (int)((h->size < size ? h->size : size) & 0xFFFFFFFF);
}

// src: DW4 src/cri/htci.c htci_filesize_upper
int htci_filesize_upper(fname)
    const char *fname;
{
    return htci_get_filesize64(fname) >> 0x20;
}

// src: DW4 src/cri/htci.c htci_filesize_lower
int htci_filesize_lower(fname)
    const char *fname;
{
    return (int)(htci_get_filesize64(fname) & 0xFFFFFFFF);
}

/* match: old-style getter definitions called with no arguments; retail never loads a0 before these calls */
// src: DW4 src/cri/htci.c htCiOptFn1
int htCiOptFn1(void *obj, int code)  {
    int result;
    result = 0;
    if (obj == 0) {
        return 0;
    }
    switch (code) {
    case 200:
        result = htci_getnumtr_upper();
        break;
    case 201:
        result = htci_getnumtr_lower();
        break;
    case 202:
    case 204:
        result = htci_filesize_upper();
        break;
    case 203:
    case 205:
        result = htci_filesize_lower();
        break;
    case 299:
        result = 1;
        break;
    }
    return result;
}

// src: DW4 src/cri/htci.c htci_is_inc_colon
int htci_is_inc_colon(const char *path)  {
    unsigned int len;
    unsigned int i;
    len = strlen(path);
    if (len > 16) {
        len = 16;
    }
    for (i = 0; i < len; i++) {
        if (path[i] == ':') {
            return 1;
        }
    }
    return 0;
}

void htci_conv_fname(const char *name, char *out);

// src: DW4 src/cri/htci.c htci_conv_cmp
char htci_conv_cmp(char c)  {
    return ((c ^ 0x5C) != 0) ? c : 0x2F;
}

// src: DW4 src/cri/htci.c htci_charicmp
int htci_charicmp(char a, char b)  {
    int ca;
    ca = htci_conv_cmp(a);
    return ((ca ^ htci_conv_cmp(b)) != 0) ? -1 : 0;
}

// src: DW4 src/cri/htci.c htci_stricmp
int htci_stricmp(const char *a, const char *b)  {
    int len;
    int i;
    len = strlen(a);
    if (len != strlen(b)) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        if (htci_charicmp(a[i], b[i]) != 0) {
            return -1;
        }
    }
    return 0;
}

// src: DW4 src/cri/htci.c htci_analysis_flist
int htci_analysis_flist(char *buf, char *list, int n, int nameLen)  {
    int i;
    int start;
    int count;
    int len;
    char *dst;
    i = 0;
    count = 0;
    start = 0;
    while (list[i] != 0) {
        if (list[i] == '\\') {
            list[i] = '/';
        }
        if (list[i] == '\n' || list[i] == '\r' || list[i] == 0) {
            if (list[i + 1] == '\n' || list[i + 1] == '\r' || list[i + 1] == 0) {
                i++;
            }
            len = i - start;
            if (list[i - 1] == '\n' || list[i - 1] == '\r') {
                list[i - 1] = 0;
            }
            dst = buf + (n * sizeof(HtCiFileLoc) + count * (nameLen + 1));
            memcpy(dst, list + start, len);
            if (dst[len - 1] != 0) {
                dst[len] = 0;
            }
            start = i + 1;
            count++;
            if (count == n) {
                break;
            }
        }
        i++;
    }
    if (htci_dir_table.files == 0) {
        htci_dir_table.files = (int)buf;
        htci_dir_table.nfiles = count;
        htci_dir_table.nent = n;
        htci_dir_table.namelen = nameLen;
    }
    return count;
}

// src: DW4 src/cri/htci.c htci_load_flist
int htci_load_flist(const char *name, void *buf)  {
    char path[256];
    int fd;
    long size;
    int ret;
    memset(path, 0, 256);
    htci_conv_fname(name, path);
    SRD_SetHistory(0x6000);
    fd = SRD_SceOpen(path, 1);
    SRD_SetHistory(0x6001);
    if (fd < 0) {
        return 0;
    }
    SRD_SetHistory(0x6100);
    size = SRD_SceLseek(fd, 0, 2);
    SRD_SetHistory(0x6101);
    if (size < 0) {
        return 0;
    }
    SRD_SetHistory(0x6200);
    ret = SRD_SceLseek(fd, 0, 0);
    SRD_SetHistory(0x6201);
    if (ret < 0) {
        return 0;
    }
    if (size > 4096) {
        size = 4096;
    }
    SRD_SetHistory(0x6300);
    ret = SRD_SceRead(fd, buf, size);
    SRD_SetHistory(0x6301);
    if (ret < 0) {
        SRD_SetHistory(0x6500);
        SRD_SceClose(fd);
        SRD_SetHistory(0x6501);
        return 0;
    }
    SRD_SetHistory(0x6400);
    SRD_SceClose(fd);
    SRD_SetHistory(0x6401);
    return 1;
}

extern char htg_rbuf[0x1000];
extern char D_0021EEC8[], D_0021EEF8[], D_0021EF28[], D_0021EF50[];
int close_file_all(void);
int open_file_all(char *buf, int n);

extern char D_0021EDD8[], D_0021EE00[], D_0021EE20[], D_0021EE38[];
extern int htg_ci_dbg_out_lv;

/* Opens up to 13 of the cached files by their listed names, recording each one's handle and size; the count
   opened. */
// src: DW4 src/cri/htci.c open_file_all
int open_file_all(char *buf, int n) {
    HtCiFileLoc *files = (HtCiFileLoc *)buf;
    char path[256];
    char *name;
    int i;
    int fd;
    int opened;
    int failed;

    opened = 0;
    failed = 0;
    memset(path, 0, 256);
    if (n > 13) {
        n = 13;
    }
    for (i = 0; i < n; i++) {
        name = (char *)files + (htci_dir_table.nent * 8 + (htci_dir_table.namelen + 1) * i);
        htci_conv_fname(name, path);
        if (name[0] == 0) {
            continue;
        }
        SRD_SetHistory(0x6600);
        fd = SRD_SceOpen(path, 1);
        SRD_SetHistory(0x6601);
        if (fd < 0) {
            if (htg_ci_dbg_out_lv == 0) {
                scePrintf(D_0021EDD8, path);
            }
            failed++;
            continue;
        }
        files[i].fd = fd;
        opened++;
        files[i].size = htci_get_fsize_opened(fd);
        if (htg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021EE00, name);
        }
        SRD_SetHistory(0x6800);
        SRD_SceClose(fd);
        SRD_SetHistory(0x6801);
        SRD_SetHistory(0x6700);
        SRD_SceOpen(path, htci_open_mode);
        SRD_SetHistory(0x6701);
    }
    if (htg_ci_dbg_out_lv == 0) {
        scePrintf(D_0021EE20, opened);
    }
    if (failed > 0) {
        if (htg_ci_dbg_out_lv != 2) {
            scePrintf(D_0021EE38, 10);
        }
    }
    return opened;
}

extern char D_0021EE68[], D_0021EE90[], D_0021EEB0[];

/* Closes the cached files and empties the list; 0 when there is no list. */
/* match: defined above htci_init_flist, as in the game: the compiler treats a call to a function it has
   already compiled differently, and the last print's delay slot shows it. */
// src: DW4 src/cri/htci.c close_file_all
int close_file_all(void) {
    char path[256];
    HtCiFileLoc *files;
    char *name;
    unsigned int i;
    unsigned int n;
    int closed;
    int ret;

    closed = 0;
    files = (HtCiFileLoc *)htci_dir_table.files;
    if (files == 0) {
        return 0;
    }
    n = htci_dir_table.nfiles;
    for (i = 0; i < n; i++) {
        name = (char *)files + (htci_dir_table.nent * 8 + (htci_dir_table.namelen + 1) * i);
        htci_conv_fname(name, path);
        if (name[0] == 0) {
            continue;
        }
        SRD_SetHistory(0x6900);
        ret = SRD_SceClose(files[i].fd);
        SRD_SetHistory(0x6901);
        if (ret < 0) {
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EE68, path);
            }
        } else {
            closed++;
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EE90, path);
            }
        }
    }
    if (htg_ci_dbg_out_lv != 2) {
        scePrintf(D_0021EEB0, closed);
    }
    htci_init_flist();
    return 1;
}

/* match: the address sum */
// src: DW4 src/cri/htci.c get_fstate
void get_fstate(HtCiFileLoc *out, const char *name, HtCiFileLoc *entries, int n)  {
    int i;
    for (i = 0; i < n; i++) {
        const char *entryName = (char *)entries + (htci_dir_table.nent * sizeof(HtCiFileLoc) + i * (htci_dir_table.namelen + 1));
        if (htci_stricmp(name, entryName) == 0) {
            out->fd = entries[i].fd;
            out->size = entries[i].size;
            return;
        }
    }
    out->fd = 0;
    out->size = 0;
}

// src: DW4 src/cri/htci.c htci_init_flist
void htci_init_flist(void)  {
    memset(&htci_dir_table, 0, sizeof(HtCiTable));
}

// src: DW4 src/cri/htci.c htci_get_finf
void htci_get_finf(const char *name, HtCiFileLoc *loc)  {
    loc->fd = 0;
    loc->size = 0;
    if (htci_dir_table.files != 0) {
        get_fstate(loc, name, (HtCiFileLoc *)htci_dir_table.files, htci_dir_table.nfiles);
    }
}

// src: DW4 src/cri/htci.c htCiIsExistFcache
int htCiIsExistFcache(const char *name)  {
    HtCiFileLoc loc;
    htci_get_finf(name, &loc);
    return loc.size != 0;
}

/* match: retail tests mode 0 separately before mode 1, which an if/else does not emit. */
// src: DW4 src/cri/htci.c htCiSetOpenMode
void htCiSetOpenMode(int mode)  {
    switch (mode) {
    case 0:
        htci_open_mode = 0x8001;
        break;
    case 1:
        htci_open_mode = mode;
        break;
    default:
        htci_open_mode = 0x8001;
        break;
    }
}

void htCiSetRootDir(const char *path);

// src: DW4 src/cri/htci.c htCiGetRootDir
char *htCiGetRootDir(void)  {
    return htci_root_dir;
}

void htCiSetAccessName(const char *prefix);

// src: DW4 src/cri/htci.c htCiGetAccessName
char *htCiGetAccessName(void)  {
    return htci_prefix;
}

// src: DW4 src/cri/htci.c htci_get_opmode
int htci_get_opmode(void)  {
    return htci_open_mode;
}

extern char htci_root_dir[264];

extern char htci_prefix[40];

extern char D_0021ED90[], D_0021EDA8[];
extern int htg_ci_dbg_out_lv;

/* Stops the handle's read, waiting (up to a timeout) for it to finish (dvCiStopTr's shape). */
void htCiStopTr(HtCiFile *h)  {
    int count = 0;

    if (h == 0) {
        htci_call_errfn(h, D_0021ED90);
        return;
    }
    if ((unsigned char)h->state < 2) {
        return;
    }
    if (h->stm != 0) {
        SRD_Break(h->stm);
    }
    while (1) {
        SRD_ExecServer();
        htCiExecServer();
        htCiGetStat(h);
        if (h->state != 2) {
            break;
        }
        count += 1;
        if (count > 0x63FFF6) {
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EDA8);
            }
            break;
        }
        htci_wait();
    }
    h->state = 0;
    h->done = 0;
}

/* Reads the file list flist and fills the file cache in fcbuf (dvCiLoadFcache's shape); the bytes used.
   Both games. */
// src: DW4 src/cri/htci.c htCiLoadFcache
int htCiLoadFcache(const char *flist, void *fcbuf, unsigned int fcsize, int maxflen)  {
    int n;
    int found;
    int stride;

    memset(htg_rbuf, 0, sizeof(htg_rbuf));
    if (htci_dir_table.files == 0) {
        htci_init_flist();
    }
    close_file_all();
    if (flist == 0) {
        return 0;
    }
    if (fcbuf == 0) {
        if (htg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021EEC8, fcbuf);
        }
        return 0;
    }
    if (fcsize == 0) {
        if (htg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021EEF8, fcsize);
        }
        return 0;
    }
    memset(fcbuf, 0, fcsize);
    if (htci_load_flist(flist, htg_rbuf) == 0) {
        if (htg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021EF28, flist);
        }
        htci_call_errfn(0, D_0021EF50);
        return 0;
    }
    n = htci_analysis_flist(fcbuf, htg_rbuf, fcsize / (maxflen + 9), maxflen);
    stride = maxflen + 1;
    found = open_file_all(fcbuf, n);
    return fcsize / (maxflen + 9) * 8 + found * stride;
}

extern char D_0021EAD8[], D_0021EB08[], D_0021EB28[], D_0021EB50[]; /* the error messages */
extern char D_0021EB88[], D_0021EBB0[], D_0021EBE8[], D_0021EC18[];
extern int htg_ci_dbg_out_lv;

/* The size of the host file fname: from the cached list, else by opening it and seeking to its end. */
// src: DW4 src/cri/htci.c htCiGetFileSize64
long htCiGetFileSize64(const char *fname) {
    HtCiFileLoc loc;
    long size;
    int fd;

    if (fname == 0) {
        htci_call_errfn(0, D_0021EAD8);
        return 0;
    }
    htci_get_finf(fname, &loc);
    if (loc.size == 0) {
        htci_conv_fname(fname, htci_path);
        SRD_SetHistory(0x4400);
        fd = SRD_SceOpen(htci_path, 1);
        SRD_SetHistory(0x4401);
        if (fd < 0) {
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EB08, htci_path);
            }
            htci_call_errfn(0, D_0021EB28);
            return 0;
        }
        if (fd == 0x10004) {
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EB50);
            }
            htci_call_errfn(0, D_0021EB88);
            return 0;
        }
        if (fd == 19) {
            if (htg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021EBB0);
            }
            htci_call_errfn(0, D_0021EB88);
            return 0;
        }
        SRD_SetHistory(0x4600);
        SRD_SceLseek(fd, 0, 0);
        SRD_SetHistory(0x4601);
        SRD_SetHistory(0x4600);
        size = SRD_SceLseek(fd, 0, 2);
        SRD_SetHistory(0x4601);
        if (size < 0) {
            htci_call_errfn(0, D_0021EBE8);
            SRD_SetHistory(0x4500);
            SRD_SceClose(fd);
            SRD_SetHistory(0x4501);
            return 0;
        }
        SRD_SetHistory(0x5000);
        fd = SRD_SceClose(fd);
        SRD_SetHistory(0x5001);
        if (fd < 0) {
            htci_call_errfn(0, D_0021EC18);
            return 0;
        }
    } else {
        size = loc.size;
    }
    return size;
}

extern char D_0021EC48[], D_0021EC70[], D_0021EC98[], D_0021ECC8[], D_0021ECF0[];

/* Opens a file for the cache: the cached copy when the file list has it, else the file on the disc. Zero (with
   the error callback told) when the name is missing, the mode is not read, no handle is free or the open fails. */
// src: DW4 src/cri/htci.c htCiOpen
HtCiFile *htCiOpen(const char *fname, void *atr, int rw)  {
    HtCiFileLoc loc;
    HtCiFile *h;

    memset(&loc, 0, sizeof(loc));
    if (fname == 0) {
        htci_call_errfn(0, D_0021EC48);
        return 0;
    }
    if (rw != 0) {
        htci_call_errfn(0, D_0021EC70);
        return 0;
    }
    h = htci_alloc();
    if (h == 0) {
        htci_call_errfn(0, D_0021EC98);
        return 0;
    }
    htci_get_finf(fname, &loc);
    if (loc.size == 0) {
        htci_conv_fname(fname, htci_path);
        if (htg_ci_dbg_out_lv == 0) {
            scePrintf(D_0021ECC8, fname);
        }
        h->size = htCiGetFileSize64(fname);
        if (h->size == 0) {
            return 0;
        }
        SRD_SetHistory(0x4900);
        h->fd = SRD_SceOpen(htci_path, htci_open_mode);
        SRD_SetHistory(0x4901);
        if (h->fd < 0) {
            htci_call_errfn(0, D_0021ECF0);
            htci_free(h);
            return 0;
        }
        h->cached = 0;
    } else {
        h->cached = 1;
        h->fd = loc.fd;
        h->size = loc.size;
    }
    h->pos = 0;
    h->buf = 0;
    h->req = 0;
    h->nsct = (h->size + 2047) >> 11;
    h->end_fg = 0;
    h->state = 0;
    h->used = 1;
    return h;
}
