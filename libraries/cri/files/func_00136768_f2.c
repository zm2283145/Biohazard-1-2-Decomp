// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* FILE 2 ONLY | libraries > cri > files > func_00136768_f2.c */
/* CRI CVFS files: a device's first extra function.
   From a matched decomp.me scratch (decomp.me/scratch/lzOnV). */
#define NULL	((void *)0)

typedef int Sint32;
typedef signed char Sint8;

typedef enum {
	CVE_FS_ST_IDLE = 0,
	CVE_FS_ST_COMPLETE = 1,
	CVE_FS_ST_TRANS = 2,
	CVE_FS_ST_ERR = 3,
	CVE_FS_ST_NUM = 4
} CVE_FS_ST;

typedef enum {
	CVE_FS_OP_READ = 0,
	CVE_FS_OP_WRITE = 1,
	CVE_FS_OP_NUM = 2
} CVE_FS_OP;

typedef enum {
	CVE_FS_SK_SET = 0,
	CVE_FS_SK_CUR = 1,
	CVE_FS_SK_END = 2,
	CVE_FS_SK_NUM = 3
} CVE_FS_SK;

typedef void (*CVF_FS_ERRFN)(void *err_obj, const Sint8 *msg, void *obj);

/* A device's functions. obj is the device's own handle of the file. */
typedef struct _vfs_vtbl {
	/* 0x00 */ void (*ExecServer)(void);
	/* 0x04 */ void (*EntryErrFunc)(CVF_FS_ERRFN errfn, void *obj);
	/* 0x08 */ Sint32 (*GetFileSize)(const Sint8 *fname);
	/* 0x0C */ Sint32 (*GetFreeSize)(Sint8 *devname);
	/* 0x10 */ void *(*Open)(const Sint8 *fname, void *prm, CVE_FS_OP op_mode);
	/* 0x14 */ void (*Close)(void *obj);
	/* 0x18 */ Sint32 (*Seek)(void *obj, Sint32 nsct, CVE_FS_SK sk_mode);
	/* 0x1C */ Sint32 (*Tell)(void *obj);
	/* 0x20 */ Sint32 (*ReqRd)(void *obj, Sint32 nsct, void *buf);
	/* 0x24 */ Sint32 (*ReqWr)(void *obj, Sint32 nsct, void *buf);
	/* 0x28 */ void (*StopTr)(void *obj);
	/* 0x2C */ CVE_FS_ST (*GetStat)(void *obj);
	/* 0x30 */ Sint32 (*GetSctLen)(void *obj);
	/* 0x34 */ void (*SetSctLen)(void *obj, Sint32 sctlen);
	/* 0x38 */ Sint32 (*GetNumTr)(void *obj);
	/* 0x3C */ Sint32 (*ChangeDir)(const Sint8 *dirname);
	/* 0x40 */ Sint32 (*IsExistFile)(const Sint8 *fname);
	/* 0x44 */ Sint32 (*GetNumFiles)(const Sint8 *devname);
	/* 0x48 */ Sint32 (*LoadDirInfo)(const Sint8 *name, void *inf, Sint32 num);
	/* 0x4C */ Sint32 (*GetMaxByteRate)(void *obj);
	/* 0x50 */ Sint32 (*MakeDir)(const Sint8 *dirname);
	/* 0x54 */ Sint32 (*RemoveDir)(const Sint8 *dirname);
	/* 0x58 */ Sint32 (*DeleteFile)(const Sint8 *fname);
	/* 0x5C */ Sint32 (*GetFileSizeEx)(const Sint8 *fname, void *prm);
	/* 0x60 */ Sint32 (*OptFn1)(void *obj, Sint32 p0, Sint32 p1, Sint32 p2);
	/* 0x64 */ Sint32 (*OptFn2)(void *obj, Sint32 p0, Sint32 p1, Sint32 p2);
} CVS_FS_IF;

typedef CVS_FS_IF *CVFS_IF;

typedef struct {
	/* 0x0 */ CVFS_IF vtbl;
	/* 0x4 */ void *obj;
} CVS_FS_OBJ;

typedef CVS_FS_OBJ *CVFS;


void cvFsError(const char *msg);

char f2_D_00224940[32] = "cvFsOptFn1 #1:handle error";

char f2_D_00224960[32] = "cvFsOptFn1 #2:vtbl error";

/* Calls the first extra function of the file's device, where p0 is the request. 0, after an error report, when the
   handle is NULL or the device has no such function. */
// src: DECOMPME lzOnV.c cvFsOptFn1
Sint32 cvFsOptFn1(CVFS cvfs, Sint32 p0, Sint32 p1, Sint32 p2) {
    Sint32 val;

    val = 0;

    if (cvfs == NULL) {
        cvFsError(f2_D_00224940 /* "cvFsOptFn1 #1:handle error" */);
        return val;
    }

    if (cvfs->vtbl->OptFn1 != NULL) {
        val = cvfs->vtbl->OptFn1(cvfs->obj, p0, p1, p2);
    } else {
        cvFsError(f2_D_00224960 /* "cvFsOptFn1 #2:vtbl error" */);
    }

    return val;
}
