// cc: ee-gcc2.9-991111-01+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libcdvd > cdvd000_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/cdvd000.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define init_thid my_thid
#define init_thparam my_th_info
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#include "sdk/libcdvd.h"
#include "cri/string_2.h"

typedef struct _CdSearchBuffer {
    sceCdlFILE file;
    char name[256];
    struct _CdSearchBuffer *self;
    int layer;
} CdSearchBuffer;



int ncmd_sema_keep_cmd = 0;

extern volatile int _sceCd_ncmd_semid;

extern volatile int _sceCd_scmd_semid;

extern volatile int _sceCd_rcmd_semid;

extern int _ncmd_bind;

extern int _sf_bind;

extern int _scmd_dr_bind[];

extern int _scmd_bind;

extern int init_thid;

extern struct ThreadParam init_thparam;

extern CdSearchBuffer _sf_data;

extern int sfrdata[16];

extern sceSifClientData cdrdsf;

extern sceSifClientData cddr;

extern int _dr_mode;

void _sceCd_cd_callback(void *reason);

int SCE_CD_debug = 0;

int scmd_sema_keep_cmd = 0;

char D_00219128[32] = "Libcdvd bind err CdSearchFile\n";

char D_00219148[24] = "ee call cmd search %s\n";

char D_00219160[16] = "search name %s\n";

char D_00219170[16] = "search size %d\n";

char D_00219180[24] = "search loc lbn %d\n";

char D_00219198[40] = "Ncmd fail sema cur_cmd:%d keep_cmd:%d\n";

char D_002191C0[24] = "Libcdvd bind err N CMD\n";

char D_002191F8[40] = "Scmd fail sema cur_cmd:%d keep_cmd:%d\n";

char D_00219220[24] = "Libcdvd bind err S cmd\n";

char D_00219268[24] = "OLD DiskReady Call\n";

char D_00219280[32] = "Libcdvd bind err CdDiskReady\n";

char D_002192A0[24] = "DiskReady ended\n";

char D_002192B8[24] = "NEW DiskReady Call\n";

sceSifClientData _sceCd_cd_ncmd = {
    { 0, 0, 0, 0 },
    0,
    0,
    0,
    0,
    0,
    0,
};

sceSifClientData _sceCd_cd_scmd = {
    { 0, 0, 0, 0 },
    0,
    0,
    0,
    0,
    0,
    0,
};

// src: DW4 src/sony/libcdvd/cdvd000.c _sceCd_cd_read_intr
void _sceCd_cd_read_intr(void *param)  {
    CdReadIntrData *data = UNCACHED(param);
    unsigned char *cached;
    unsigned char *uncached;
    int i;

    if (data->headSize > 0) {
        uncached = UNCACHED(data->headDest);
        cached = data->headDest;
        for (i = 0; i < data->headSize; i++) {
            cached[i] = uncached[i] = data->head[i];
        }
    }
    if (data->tailSize > 0) {
        uncached = UNCACHED(data->tailDest);
        cached = data->tailDest;
        for (i = 0; i < data->tailSize; i++) {
            cached[i] = uncached[i] = data->tail[i];
        }
    }
    _sceCd_cd_callback((void *)&sceCdCbfunc_num);
}

void cmd_sem_init(void);

extern char D_00219128[];

extern char D_00219148[];

extern char D_00219160[];

extern char D_00219170[];

extern char D_00219180[];

// src: DW4 src/sony/libcdvd/cdvd000.c sceCdLayerSearchFile
int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer)  {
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
                    scePrintf(D_00219128 /* "Libcdvd bind err CdSearchFile\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (cdrdsf.serve != 0) {
                _sf_bind = 0;
                break;
            }
            spin = 0x100000;
            while (spin--);
        }
    }
    for (i = 0; i < 256 && (_sf_data.name[i] = name[i]) != 0; i++);
    if (i == 256) {
        _sf_data.name[255] = 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_00219148 /* "ee call cmd search %s\n" */, _sf_data.name);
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
        scePrintf(D_00219160 /* "search name %s\n" */, fp->name);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_00219170 /* "search size %d\n" */, fp->size);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_00219180 /* "search loc lbn %d\n" */, fp->lsn);
    }
    ret = UNCACHED_WORD(sfrdata);
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}

extern char D_00219198[];

extern char D_002191C0[];

// src: DW4 src/sony/libcdvd/cdvd000.c _sceCd_ncmd_prechk
int _sceCd_ncmd_prechk(int cmd)  {
    int spin;

    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid)) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_00219198 /* "Ncmd fail sema cur_cmd:%d keep_cmd:%d\n" */, cmd, ncmd_sema_keep_cmd);
        }
        return 0;
    }
    ncmd_sema_keep_cmd = cmd;
    ReferThreadStatus(init_thid, &init_thparam);
    if (sceCdSync(1)) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_ncmd_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCd_cd_ncmd, CD_NCMD_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_002191C0 /* "Libcdvd bind err N CMD\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (_sceCd_cd_ncmd.serve != 0) {
                break;
            }
            spin = 0x100000;
            while (spin--);
        }
        _ncmd_bind = 0;
    }
    return 1;
}

int sceCdSync(int mode);

int sceCdSyncS(int mode);

extern char D_002191F8[];

extern char D_00219220[];

// src: DW4 src/sony/libcdvd/cdvd000.c _sceCd_scmd_prechk
int _sceCd_scmd_prechk(int cmd)  {
    int spin;

    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_002191F8 /* "Scmd fail sema cur_cmd:%d keep_cmd:%d\n" */, cmd, scmd_sema_keep_cmd);
        }
        return 0;
    }
    scmd_sema_keep_cmd = cmd;
    ReferThreadStatus(init_thid, &init_thparam);
    if (sceCdSyncS(1)) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_scmd_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCd_cd_scmd, CD_SCMD_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_00219220 /* "Libcdvd bind err S cmd\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (_sceCd_cd_scmd.serve != 0) {
                break;
            }
            spin = 0x100000;
            while (spin--);
        }
        _scmd_bind = 0;
    }
    return 1;
}

extern char D_00219268[];

extern char D_00219280[];

extern char D_002192A0[];

// src: DW4 src/sony/libcdvd/cdvd000.c sceCdDiskReady_old
int sceCdDiskReady_old(int mode)  {
    int spin;
    int ret;

    if (SCE_CD_debug > 0) {
        scePrintf(D_00219268 /* "OLD DiskReady Call\n" */);
    }
    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
        return 6;
    }
    if (sceCdSyncS(1)) {
        SignalSema(_sceCd_scmd_semid);
        return mode != 8 ? 6 : -1;
    }
    sceSifInitRpc(0);
    if (_scmd_dr_bind[0] < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, CD_DISK_READY_OLD_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_00219280 /* "Libcdvd bind err CdDiskReady\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (cddr.serve != 0) {
                _scmd_dr_bind[0] = 0;
                break;
            }
            spin = 0x100000;
            while (spin--);
        }
    }
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, 4);
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, 4, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return mode != 8 ? 6 : -1;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_002192A0 /* "DiskReady ended\n" */);
    }
    ret = UNCACHED_WORD(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return ret;
}

/* Tries the newer disk-ready server for 17 binds, then falls back to the old one. */
extern char D_00219280[];

extern char D_002192A0[];

extern char D_002192B8[];

// src: DW4 src/sony/libcdvd/cdvd000.c sceCdDiskReady
int sceCdDiskReady(int mode)  {
    int tries;
    int spin;
    int ret;

    if (SCE_CD_debug > 0) {
        scePrintf(D_002192B8 /* "NEW DiskReady Call\n" */);
    }
    cmd_sem_init();
    if (_sceCd_rcmd_semid != PollSema(_sceCd_rcmd_semid)) {
        return mode != 8 ? 6 : -1;
    }
    sceSifInitRpc(0);
    tries = 0;
    if (_scmd_dr_bind[0] < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, CD_DISK_READY_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_00219280 /* "Libcdvd bind err CdDiskReady\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (cddr.serve != 0) {
                _scmd_dr_bind[0] = 0;
                break;
            }
            if (tries >= 17) {
                SignalSema(_sceCd_rcmd_semid);
                return sceCdDiskReady_old(mode);
            }
            spin = 0x100000;
            while (spin--);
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
        scePrintf(D_002192A0 /* "DiskReady ended\n" */);
    }
    ret = UNCACHED_WORD(_sceCd_rcmdrdata);
    SignalSema(_sceCd_rcmd_semid);
    return ret;
}

extern volatile int sceCdCbfunc_num;

extern sceSifClientData _sceCd_cd_ncmd;

int _sceCd_scmdrdata[264] __attribute__((aligned(64))) = {0};

int _sceCd_scmdsdata[258] __attribute__((aligned(64))) = {0};

int _sceCd_rcmdrdata[64] __attribute__((aligned(64))) = {0};

extern sceSifClientData _sceCd_cd_scmd;

int _scmd_dr_bind[2] = {
    -1, -1,
};

#ifdef VERSION_F2
unsigned int __tbl__sceCd_ee_read_mode_f2_0[2] __asm__("_sceCd_ee_read_mode") __attribute__((section(".data._sceCd_ee_read_mode"))) = {
    0x00000000U, 0xFFFFFFFFU,
};
#else
unsigned int __tbl__sceCd_ee_read_mode_f1_0[2] __asm__("_sceCd_ee_read_mode") __attribute__((section(".data._sceCd_ee_read_mode"))) = {
    0x00000000U, 0xFFFFFFFFU,
};
#endif
