// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libcdvd > cdvd000_f2.c */
/* Sony's CD and DVD library (libcdvd): finding a file on the disc and asking whether the drive is ready.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/sony/libcdvd/cdvd000.c. */
#define init_thid my_thid
#define init_thparam my_th_info
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"
#include "cri/string_2.h"

typedef struct _CdSearchBuffer {
    sceCdlFILE file;
    char name[256];
    struct _CdSearchBuffer *self;
    int layer;
} CdSearchBuffer;

extern int ncmd_sema_keep_cmd;
extern int _sf_bind;
extern int _scmd_dr_bind;
extern int init_thid;
extern struct ThreadParam init_thparam;
extern CdSearchBuffer _sf_data;
extern int sfrdata[16];
extern sceSifClientData cdrdsf;
extern sceSifClientData cddr;
extern int _dr_mode;
extern char D_0021FD28[];
extern char D_0021FD48[];
extern char D_0021FD60[];
extern char D_0021FD70[];
extern char D_0021FD80[];
extern char D_0021FE80[];
extern char D_0021FEA0[];
extern char D_0021FEB8[];

void cmd_sem_init(void);

/* Looks a file up on a disc layer through the sound processor's search server and fills in its place, size and date.
   0 when the drive is busy or the call fails, else the server's answer. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdLayerSearchFile
int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer) {
    int i;
    int spin;
    int ret;

    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid)) {
        return 0;
    }
    ncmd_sema_keep_cmd = 1;
    ReferThreadStatus(init_thid, &init_thparam);
    if (sceCdSync(1)) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_sf_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cdrdsf, CD_SEARCH_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_0021FD28 /* "Libcdvd bind err CdSearchFile\n" */);
                }
                spin = 0x100000;
                while (spin--) {
                }
                continue;
            }
            if (cdrdsf.serve != 0) {
                _sf_bind = 0;
                break;
            }
            spin = 0x100000;
            while (spin--) {
            }
        }
    }
    for (i = 0; i < 256 && (_sf_data.name[i] = name[i]) != 0; i++) {
    }
    if (i == 256) {
        _sf_data.name[255] = 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FD48 /* "ee call cmd search %s\n" */, _sf_data.name);
    }
    _sf_data.layer = layer;
    _sf_data.self = &_sf_data;
    sceSifWriteBackDCache(&_sf_data, sizeof(CdSearchBuffer));
    if (sceSifCallRpc(&cdrdsf, CD_NCMD_SEARCH, 0, &_sf_data, sizeof(CdSearchBuffer), sfrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    memcpy(fp, UNCACHED(&_sf_data), sizeof(sceCdlFILE));
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FD60 /* "search name %s\n" */, fp->name);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FD70 /* "search size %d\n" */, fp->size);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FD80 /* "search loc lbn %d\n" */, fp->lsn);
    }
    ret = UNCACHED_WORD(sfrdata);
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}

/* Asks whether the disc is ready. Tries the newer server for 17 binds, then falls back to the old one. 6, or -1 for
   mode 8, when another call is running or this one fails. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdDiskReady
int sceCdDiskReady(int mode) {
    int tries;
    int spin;
    int ret;

    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FEB8 /* "NEW DiskReady Call\n" */);
    }
    cmd_sem_init();
    if (_sceCd_rcmd_semid != PollSema(_sceCd_rcmd_semid)) {
        return mode != 8 ? 6 : -1;
    }
    sceSifInitRpc(0);
    tries = 0;
    if (_scmd_dr_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, CD_DISK_READY_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_0021FE80 /* "Libcdvd bind err CdDiskReady\n" */);
                }
                spin = 0x100000;
                while (spin--) {
                }
                continue;
            }
            if (cddr.serve != 0) {
                _scmd_dr_bind = 0;
                break;
            }
            if (tries >= 17) {
                SignalSema(_sceCd_rcmd_semid);
                return sceCdDiskReady_old(mode);
            }
            spin = 0x100000;
            while (spin--) {
            }
            tries++;
        }
    }
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, 4);
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, 4, _sceCd_rcmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_rcmd_semid);
        return mode != 8 ? 6 : -1;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FEA0 /* "DiskReady ended\n" */);
    }
    ret = UNCACHED_WORD(_sceCd_rcmdrdata);
    SignalSema(_sceCd_rcmd_semid);
    return ret;
}
