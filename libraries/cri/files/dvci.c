// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > files > dvci.c */
/* CRI disc file system (DVCI): the device "files on the CD or DVD": its file table, settings and state calls.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/dvci.c. */
#define dvci_dir_table dvg_flist_tbl
#define dvci_files dvg_ci_obj
#define dvci_option dvg_ci_dbg_out_lv
#define dvci_rd_sync dvg_ci_rdmode
#define dvci_rdmode dvg_ci_cdrmode
#define dvci_root_dir dvg_ci_root_dir
#ifdef VERSION_F2   /* File 2's names for these */
#define dvci_err_func dvg_ci_err_func
#define dvci_err_obj dvg_ci_err_obj
#define dvci_lock dvci_execserver_enter_flg
#define dvCiExecHndl func_00139390
#endif
#include "cri/string_2.h"
#include "cri/svm.h"
#include "cri/cri_srd.h"
#include "cri/dvci.h"

typedef struct DvCiFile {
    signed char used;       /* 0x00 */
    signed char cached;     /* 0x01 */
    signed char state;      /* 0x02 */
    signed char instat;     /* 0x03 */
    unsigned int size;      /* 0x04 */
    int nsct;               /* 0x08 */
    int pos;                /* 0x0c */
    int req;                /* 0x10 */
    int done;               /* 0x14 */
    char *buf;              /* 0x18 */
    SrdObj *stm;            /* 0x1c */
    sceCdlFILE fp;          /* 0x20 */
    sceCdRMode rmode;       /* 0x44 */
} DvCiFile;

typedef struct DvCiFileLoc {
    unsigned int lsn;
    unsigned int size;
} DvCiFileLoc;

typedef struct DvCiTable {
    int files;
    int nfiles;
    int nent;
    int namelen;
} DvCiTable;

void (*dvci_err_func)(void *context, const char *message, void *detail) = 0;
extern void *dvci_err_obj;
int dvci_layer = 0;
extern int dvci_lock;
extern DvCiFile dvci_files[40];
extern DvCiTable dvci_dir_table;
extern sceCdRMode dvci_rdmode;
extern int dvci_rd_sync;
extern int dvci_option;
char dvci_root_dir[264] = {0};
int dvci_get_fstate(const char *name, sceCdlFILE *fp);

extern unsigned char dvCiClose[];
extern unsigned char dvCiGetFileSize[];
extern unsigned char dvCiIsExistFile[];
extern unsigned char dvCiOpen[];
extern unsigned char dvCiReqRd[];
extern unsigned char dvCiSeek[];
extern unsigned char dvCiStopTr[];
extern unsigned char dvCiTell[];
int dvCiGetNumTr(DvCiFile *h);
int dvCiGetSctLen(void);
int dvCiGetStat(DvCiFile *h);
int dvCiOptFn1(void *obj, int code);
void dvCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context);
void dvCiExecServer(void);

#ifdef VERSION_F2
char f2_D_002252A0[64] = "\nDVCI/PS2EE Ver.2.64 Build:Jul 28 2003 17:50:09\n";

char * volatile dvci_build = (char *volatile)f2_D_002252A0;
#else
char D_0021E6A0[64] = "\nDVCI/PS2EE Ver.2.64 Build:Jul 28 2003 17:50:09\n";

char * volatile dvci_build = (char *volatile)D_0021E6A0;

void *dvci_err_obj = 0;

int dvci_lock = 0;
#endif

#ifdef VERSION_F2
extern CvFsVtbl dvci_vtbl; /* File 2 takes three of its functions from other files */
#else
CvFsVtbl dvci_vtbl = {
    (void (*)(void))dvCiExecServer, (void (*)(CvFsErrFn func, void *obj))dvCiEntryErrFunc,
    (int (*)(const char *path))dvCiGetFileSize, 0, (int (*)(const char *fname, void *atr, int rw))dvCiOpen,
    (void (*)(int fd))dvCiClose, (int (*)(int fd, int offset, int origin))dvCiSeek, (int (*)(int fd))dvCiTell,
    (int (*)(int fd, int nsct, void *buf))dvCiReqRd, 0, (void (*)(int fd))dvCiStopTr, (int (*)(int fd))dvCiGetStat,
    (int (*)(int fd))dvCiGetSctLen, 0, (int (*)(int fd))dvCiGetNumTr, 0, (int (*)(const char *path))dvCiIsExistFile,
    0, 0, 0, 0, 0, 0, 0, dvCiOptFn1, 0,
};
#endif

DvCiTable dvg_flist_tbl = {
    0, 0, 0, 0,
};

#ifdef VERSION_F2
void *dvg_ci_err_obj = 0;
#endif

/* The device's function table for cvFsAddDev; also sets the root directory to the disc's. */
// src: DW4 src/cri/dvci.c dvCiGetInterface
CvFsVtbl *dvCiGetInterface(void) {
    dvci_build;
    dvCiSetRootDir(0);
    return &dvci_vtbl;
}

/* Hands a message to the registered error function. */
// src: DW4 src/cri/dvci.c dvci_call_errfn
void dvci_call_errfn(void *detail, const char *message) {
    if (dvci_err_func != 0) {
        dvci_err_func(dvci_err_obj, message, detail);
    }
}

/* Finds a file on the chosen layer of the disc, noted in the read history before and after. */
// src: DW4 src/cri/dvci.c dvCiCdSearchFile
int dvCiCdSearchFile(sceCdlFILE *fp, const char *name) {
    int result;
    SRD_SetHistory(0x8000);
    result = sceCdLayerSearchFile(fp, name, dvci_layer);
    SRD_SetHistory(0x8001);
    return result;
}

/* 1 while a file is being read. */
// src: DW4 src/cri/dvci.c dvci_is_exec_hn
int dvci_is_exec_hn(void) {
    int i;
    for (i = 0; i < 40; i++) {
        if (dvci_files[i].used == 1 && dvci_files[i].state == 2) {
            return 1;
        }
    }
    return 0;
}

void dvCiExecHndl(DvCiFile *h);

/* One server step of every open file, unless another one is running. */
// src: DW4 src/cri/dvci.c dvCiExecServer
void dvCiExecServer(void) {
    int i;
    if (SVM_TestAndSet(&dvci_lock) != 0) {
        for (i = 0; i < 40; i++) {
            if (dvci_files[i].used == 1) {
                dvCiExecHndl(&dvci_files[i]);
            }
        }
        dvci_lock = 0;
    }
}

/* Registers the error function and its argument. */
// src: DW4 src/cri/dvci.c dvCiEntryErrFunc
void dvCiEntryErrFunc(void (*callback)(void *context, const char *message, void *detail), void *context) {
    dvci_err_func = callback;
    dvci_err_obj = context;
}

/* Puts a path in the disc's form: capitals, and backslashes for slashes. */
// src: DW4 src/cri/dvci.c dvci_to_large_to_yen
void dvci_to_large_to_yen(char *path) {
    unsigned int len;
    unsigned int i;
    len = strlen(path);
    for (i = 0; i < len; i++) {
        if (path[i] == '/') {
            path[i] = '\\';
        }
        if ((unsigned char)path[i] >= 'a' && (unsigned char)path[i] <= 'z') {
            path[i] -= 32;
        }
    }
}

extern char D_0021E868[];

/* A file's state; 0 without a handle. */
// src: DW4 src/cri/dvci.c dvCiGetStat
int dvCiGetStat(DvCiFile *h) {
    if (h == 0) {
        dvci_call_errfn(0, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }
    return h->state;
}

/* The sector length, always 2048 bytes. */
// src: DW4 src/cri/dvci.c dvCiGetSctLen
int dvCiGetSctLen(void) {
    return 0x800;
}

/* How many bytes a finished read brought, 0 in any other state. */
// src: DW4 src/cri/dvci.c dvCiGetNumTr
int dvCiGetNumTr(DvCiFile *h) {
    if (h == 0) {
        dvci_call_errfn(0, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }
    if (h->state == 1) {
        return h->done << 11;
    }
    return 0;
}

/* The level of debug output. */
// src: DW4 src/cri/dvci.c dvCiGetOutputDebugLevel
int dvCiGetOutputDebugLevel(void) {
    return dvci_option;
}

/* Chooses the disc layer (0 or 1) that files are looked up on; any other number means 0. */
// src: DW4 src/cri/dvci.c dvCiSetDvdLayer
void dvCiSetDvdLayer(unsigned int layer) {
    dvci_layer = layer;
    if (layer >= 2) {
        dvci_layer = 0;
    }
}

/* The disc layer that files are looked up on. */
// src: DW4 src/cri/dvci.c dvCiGetDvdLayer
int dvCiGetDvdLayer(void) {
    return dvci_layer;
}

int dvci_getfilesize32(const char *fname);

/* The upper 32 bits of how many bytes have arrived. */
// src: DW4 src/cri/dvci.c dvci_getnumtr_upper
int dvci_getnumtr_upper(h)
    DvCiFile *h;
{
    return (long)h->done * 2048 >> 32;
}

/* The lower 32 bits of how many bytes have arrived. */
// src: DW4 src/cri/dvci.c dvci_getnumtr_lower
int dvci_getnumtr_lower(h)
    DvCiFile *h;
{
    return ((long long)h->done << 11) & 0xFFFFFFFF;
}

/* The upper 32 bits of a file's size: always 0. */
// src: DW4 src/cri/dvci.c dvci_filesize_upper
int dvci_filesize_upper(fname)
    const char *fname;
{
    return 0;
}

/* The lower 32 bits of a file's size. */
// src: DW4 src/cri/dvci.c dvci_filesize_lower
int dvci_filesize_lower(fname)
    const char *fname;
{
    return dvci_getfilesize32(fname);
}

/* The device's extra calls (CVFS_OPT_*): 64-bit transfer counts and file sizes in halves, and 1 for "knows 64
   bits". obj is the open file or the file name, by the call. */
// src: DW4 src/cri/dvci.c dvCiOptFn1
int dvCiOptFn1(void *obj, int code) {
    /* match: the four calls pass nothing (obj is still in the argument register); with obj written out it is first
       copied to another register. That needs the old-style definitions above. */
    int result;
    result = 0;
    if (obj == 0) {
        return 0;
    }
    switch (code) {
    case CVFS_OPT_NUM_TR64_HIGH:
        result = dvci_getnumtr_upper();
        break;
    case CVFS_OPT_NUM_TR64_LOW:
        result = dvci_getnumtr_lower();
        break;
    case CVFS_OPT_FILE_SIZE64_HIGH:
    case CVFS_OPT_FILE_SIZE_EX64_HIGH:
        result = dvci_filesize_upper();
        break;
    case CVFS_OPT_FILE_SIZE64_LOW:
    case CVFS_OPT_FILE_SIZE_EX64_LOW:
        result = dvci_filesize_lower();
        break;
    case CVFS_OPT_FSYS64_INFO:
        result = 1;
        break;
    }
    return result;
}

extern char D_0021E8F0[];
extern char D_0021E8F8[];

/* Makes the disc path of a file name: root directory, capitals, backslashes and the version ";1" at the end. */
// src: DW4 src/cri/dvci.c dvci_conv_fname
void dvci_conv_fname(const char *name, char *path) {
    char c;
    strcpy(path, dvci_root_dir);
    c = *name;
    if (c != '/' && c != '\\') {
        strcat(path, D_0021E8F0 /* "\\" */);
    }
    strcat(path, name);
    if (strcmp(path + strlen(path) - 2, D_0021E8F8 /* ";1" */) != 0) {
        strcat(path, D_0021E8F8 /* ";1" */);
    }
    dvci_to_large_to_yen(path);
}

/* A character in the form names are compared in: capitals, and slashes for backslashes. */
// src: DW4 src/cri/dvci.c dvci_conv_cmp
char dvci_conv_cmp(char c) {
    char upper;
    upper = c;
    if ((unsigned int)(upper - 'a') < 26) {
        upper -= 32;
    }
    return ((c ^ 0x5C) != 0) ? upper : 0x2F;
}

/* 0 when two characters of a file name count as the same, otherwise -1. */
// src: DW4 src/cri/dvci.c dvci_charicmp
int dvci_charicmp(char a, char b) {
    int ca;
    ca = dvci_conv_cmp(a);
    return ((ca ^ dvci_conv_cmp(b)) != 0) ? -1 : 0;
}

/* 0 when two file names count as the same, otherwise -1. */
// src: DW4 src/cri/dvci.c dvci_stricmp
int dvci_stricmp(const char *a, const char *b) {
    int len;
    int i;
    len = strlen(a);
    if (len != strlen(b)) {
        return -1;
    }
    for (i = 0; i < len; i++) {
        if (dvci_charicmp(a[i], b[i]) != 0) {
            return -1;
        }
    }
    return 0;
}

/* Splits a text of file names, one a line, into the file cache: up to n names in the disc's form, behind room for n
   places and sizes. Returns how many names it took. */
// src: DW4 src/cri/dvci.c dvci_analysis_flist
int dvci_analysis_flist(char *buf, char *list, int listlen, int n, int nameLen) {
    int i;
    int start;
    int count;
    int len;
    char *dst;
    i = 0;
    count = 0;
    start = 0;
    while (list[i] != 0) {
        if (list[i] == '\n' || list[i] == 0) {
            if (list[i + 1] == '\n' || list[i + 1] == 0) {
                i++;
            }
            len = i - start;
            if (list[i - 1] == '\n' || list[i - 1] == '\r') {
                list[i - 1] = 0;
            }
            if (list[i - 2] == '\n' || list[i - 2] == '\r') {
                list[i - 2] = 0;
            }
            dst = buf + (n * sizeof(DvCiFileLoc) + count * (nameLen + 1));
            memcpy(dst, list + start, len);
            dvci_to_large_to_yen(dst);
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
        if (i > listlen) {
            break;
        }
    }
    if (dvci_dir_table.files == 0) {
        dvci_dir_table.files = (int)buf;
        dvci_dir_table.nfiles = count;
        dvci_dir_table.nent = n;
        dvci_dir_table.namelen = nameLen;
    }
    return count;
}

extern char D_0021E9B0[], D_0021E9E0[]; /* the two warnings about a missing buffer and a zero size */
extern char dvg_rbuf[];
void dvci_init_flist(void);
int search_fstate(DvCiFileLoc *files, int n);

/* Builds the file cache in buf from a text of file names (listlen bytes) and looks every file up on the disc;
   returns how many bytes of buf are in use, 0 on an error. */
// src: DW4 src/cri/dvci.c dvCiSetFcache
int dvCiSetFcache(char *list, int listlen, char *buf, unsigned int size, int nameLen) {
    int n;
    int found;

    memset(dvg_rbuf, 0, 4096);
    if (dvci_dir_table.files != 0) {
        dvci_init_flist();
    }
    if (list == 0 || buf == 0 || listlen == 0 || size == 0) {
        dvci_init_flist();
    }
    if (list == 0) {
        return 0;
    }
    if (buf == 0) {
        if (dvci_option == 0) {
            scePrintf(D_0021E9B0, 0);
        }
        return 0;
    }
    if (listlen == 0 || size == 0) {
        if (dvci_option == 0) {
            scePrintf(D_0021E9E0, 0);
        }
        return 0;
    }
    n = dvci_analysis_flist(buf, list, listlen, size / (nameLen + 9), nameLen);
    found = search_fstate((DvCiFileLoc *)buf, n);
    return size / (nameLen + 9) * 8 + found * (nameLen + 1);
}

/* 1 when the file is found, in the cache or on the disc. */
// src: DW4 src/cri/dvci.c dvCiIsExistFcache
int dvCiIsExistFcache(const char *name) {
    sceCdlFILE fp;
    dvci_get_fstate(name, &fp);
    return fp.lsn != 0;
}

/* Sets how the disc is read: tries, spindle control, data pattern, and the mode of the read calls. */
// src: DW4 src/cri/dvci.c dvCiSetRdMode
void dvCiSetRdMode(int trycount, int spindlctrl, int datapattern, int mode) {
    dvci_rdmode.trycount = trycount;
    dvci_rdmode.spindlctrl = spindlctrl;
    dvci_rdmode.datapattern = datapattern;
    dvci_rd_sync = mode;
}

/* The root directory put in front of file names. */
// src: DW4 src/cri/dvci.c dvCiGetRootDir
char *dvCiGetRootDir(void) {
    return dvci_root_dir;
}

/* Asks the read server to move the disc's head to a sector. */
// src: DW4 src/cri/dvci.c dvCiSetSeekPos
int dvCiSetSeekPos(int lsn) {
    return SRD_SetDvdSeekPos(lsn);
}
