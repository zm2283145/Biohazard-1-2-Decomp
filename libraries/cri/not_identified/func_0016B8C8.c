// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing
/* BOTH GAMES | libraries > cri > not identified > func_0016B8C8.c */
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/middleware/cri/cri_cvfs/func_0016B8C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_0050E580 cvfs_devices
#define func_0016B8C8 cvFsGetNumFiles
#define sfmpv_IsVbvEnough isNeedDevName
extern enum CvFsOptCode {
    CVFS_OPT_SET_CUR_VOLUME = 1,
    CVFS_OPT_ADD_VOLUME = 2,
    CVFS_OPT_DEL_VOLUME = 3,
    CVFS_OPT_GET_NUM_FILES = 4,
    CVFS_OPT_GET_VOLUME_INFO = 5,
    CVFS_OPT_SET_DEF_VOL = 6,
    CVFS_OPT_IS_FULL_PATH = 100,
    CVFS_OPT_NUM_TR64_HIGH = 200,
    CVFS_OPT_NUM_TR64_LOW = 201,
    CVFS_OPT_FILE_SIZE64_HIGH = 202,
    CVFS_OPT_FILE_SIZE64_LOW = 203,
    CVFS_OPT_FILE_SIZE_EX64_HIGH = 204,
    CVFS_OPT_FILE_SIZE_EX64_LOW = 205,
    CVFS_OPT_FSYS64_INFO = 299,
    CVFS_OPT_FILE_SIZE_BY_HNDL = 300
};
typedef void (*CvFsErrFn)(void *obj, const char *msg, int code);
typedef void (*CvFsEntryErrFuncFn)(CvFsErrFn func, void *obj);
typedef int (*CvFsPathFn)(const char *path);
typedef int (*CvFsGetFreeSizeFn)(void);
typedef int (*CvFsOpenFn)(const char *fname, void *atr, int rw);
typedef void (*CvFsFdFn)(int fd);
typedef int (*CvFsFdIntFn)(int fd);
typedef int (*CvFsSeekFn)(int fd, int offset, int origin);
typedef int (*CvFsXferFn)(int fd, int nsct, void *buf);
typedef void (*CvFsSetSctLenFn)(int fd, int len);
typedef int (*CvFsGetNumFilesFn)(void);
typedef int (*CvFsLoadDirInfoFn)(const char *path, void *work, int nfile);
typedef int (*CvFsGetFileSizeExFn)(const char *path, int arg);
typedef int (*CvFsOptFn2)(int fd, int code, int arg);
typedef struct CvFsVtbl {
    void (*exec_server)(void);
    CvFsEntryErrFuncFn entry_err_func;
    CvFsPathFn get_file_size;
    CvFsGetFreeSizeFn get_free_size;
    CvFsOpenFn open;
    CvFsFdFn close;
    CvFsSeekFn seek;
    CvFsFdIntFn tell;
    CvFsXferFn req_rd;
    CvFsXferFn req_wr;
    CvFsFdFn stop_tr;
    CvFsFdIntFn get_stat;
    CvFsFdIntFn get_sct_len;
    CvFsSetSctLenFn set_sct_len;
    CvFsFdIntFn get_num_tr;
    CvFsPathFn change_dir;
    CvFsPathFn is_exist_file;
    CvFsGetNumFilesFn get_num_files;
    CvFsLoadDirInfoFn load_dir_info;
    CvFsFdIntFn get_max_byte_rate;
    CvFsPathFn make_dir;
    CvFsPathFn remove_dir;
    CvFsPathFn delete_file;
    CvFsGetFileSizeExFn get_file_size_ex;
    int (*opt_fn1)();
    CvFsOptFn2 opt_fn2;
} CvFsVtbl;
typedef struct CvFsDevice {
    CvFsVtbl *vtbl;
    char name[12];
} CvFsDevice;
typedef struct CvFsOptPrm {
    void *prm[5];
} CvFsOptPrm;
extern CvFsDevice D_0050E580[32];
typedef unsigned int size_t;
int func_001C83D8__as_strncmp(const char *, const char *, size_t) __asm__("strncmp");
size_t func_001C80F0__as_strlen(const char *) __asm__("strlen");
extern size_t func_001C80F0__as_strlen(const char *);
extern int func_001C83D8__as_strncmp(const char *, const char *, size_t);
extern int sfmpv_IsVbvEnough(const char *devname);

// src: PES6 src/middleware/cri/cri_cvfs/func_0016B8C8.c func_0016B8C8
int func_0016B8C8(const char *devname) {
    CvFsOptPrm arg;
    CvFsVtbl *vtbl;
    unsigned int len;
    int nfile;
    int i;
    nfile = 0;
    len = func_001C80F0__as_strlen(devname);
    for (i = 0; i < 32; i++) {
        if (func_001C83D8__as_strncmp(devname, D_0050E580[i].name, len) != 0) {
            continue;
        }
        vtbl = D_0050E580[i].vtbl;
        if (sfmpv_IsVbvEnough(devname) != 0) {
            if ((vtbl != 0) && (vtbl->opt_fn1 != 0)) {
                arg.prm[1] = (void *)devname;
                nfile = vtbl->opt_fn1(&arg, CVFS_OPT_GET_NUM_FILES, 0, 0);
                break;
            }
        } else {
            if ((vtbl != 0) && (vtbl->get_num_files != 0)) {
                nfile = vtbl->get_num_files();
                break;
            }
        }
    }

    return nfile;
}
