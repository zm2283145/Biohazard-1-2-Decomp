// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > files > dvci_2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dvci.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/cri_srd_2.h"
#include "cri/dvci_sub.h"
#include "cri/structs_2.h"
#include "cri/svm_2.h"
#include "cri/cri_xpt_2.h"
#include "cri/eekernel_7.h"
#include "cri/libcdvd_2.h"
#include "cri/string_5.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define CLAMP(val, min, max) (MAX(MIN((val), (max)), (min)))

void dvCiExecServer();

Sint32 dvCiGetFileSize(const Char8* fname);

void dvCiClose(DVG_CI handl);

Sint32 dvCiSeek(DVG_CI handl, Sint32 offset, Sint32 whence);

Sint32 dvCiTell(DVG_CI handl);

Sint32 dvCiReqRd(DVG_CI handl, Sint32 nsct, void* buf);

void dvCiStopTr(DVG_CI handl);

Sint32 dvCiGetStat(DVG_CI handl);

Sint32 dvCiIsExistFile(const Char8* fname);

DVG_CI_OBJ dvg_ci_obj[DVG_CI_MAX_OBJ] = {0};

Char8 dvg_ci_fname[297] = {0};

void dvci_call_errfn(void* obj, const Char8* msg);

Sint32 dvCiCdSearchFile(sceCdlFILE* fp, const Char8* fname);

void dvCiExecServer();

char D_0021E708[48] = "E0092901:fname is null.(dvCiGetFileSize)";

char D_0021E738[40] = "DVCI: sceCdSearchFile failed. \"%s\"\n";

char D_0021E760[48] = "E0092902:can't find file.(dvCiGetFileSize)";

char D_0021E868[24] = "E0092912:handl is null.";

char D_0021E880[32] = "E0092913:nsct < 0.(dvCiReqRd)";

char D_0021E8A0[40] = "E0092914:buf is null.(dvCiReqRd)";

char D_0021E8C8[40] = "DVCI: dvCiStopTr timeout. (10sec)\r\n";

sceCdRMode dvg_ci_cdrmode __attribute__((section(".data.dvg_ci_cdrmode"))) = {
    0, 0, 0, 0,
};

Sint32 dvg_ci_dbg_out_lv = 0;

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiIsExistFile
Sint32 dvCiIsExistFile(const Char8* fname)  {
    sceCdlFILE fp;
    Sint32 err;

    if (fname == NULL) {
        return 0;
    }

    dvci_get_fstate(fname, &fp);

    if (fp.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);

        SRD_SetHistory(0x8100);
        sceCdSync(0);
        SRD_SetHistory(0x8101);

        err = dvCiCdSearchFile(&fp, dvg_ci_fname);

        if (err == 0) {
            return 0;
        }
    }

    return 1;
}

extern char D_0021E708[];

extern char D_0021E738[];

extern char D_0021E760[];

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiGetFileSize
Sint32 dvCiGetFileSize(const Char8* fname)  {
    sceCdlFILE fp;

    if (fname == NULL) {
        dvci_call_errfn(NULL, D_0021E708 /* "E0092901:fname is null.(dvCiGetFileSize)" */);
        return 0;
    }

    dvci_get_fstate(fname, &fp);

    if (fp.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);

        SRD_SetHistory(0x8200);
        sceCdSync(0);
        SRD_SetHistory(0x8201);

        if (dvCiCdSearchFile(&fp, dvg_ci_fname) == 0) {
            if (dvg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021E738 /* "DVCI: sceCdSearchFile failed. \"%s\"\n" */, dvg_ci_fname);
            }

            dvci_call_errfn(NULL, D_0021E760 /* "E0092902:can't find file.(dvCiGetFileSize)" */);
            return 0;
        }
    }

    return fp.size;
}

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvci_alloc
DVG_CI dvci_alloc()  {
    DVG_CI dvg_ci = NULL;
    Sint32 i;

    for (i = 0; i < DVG_CI_MAX_OBJ; i++) {
        if (dvg_ci_obj[i].used == 0) {
            dvg_ci = &dvg_ci_obj[i];
        }
    }

    return dvg_ci;
}

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvci_free
void dvci_free(DVG_CI dvg_ci)  {
    memset(dvg_ci, 0, sizeof(DVG_CI_OBJ));
}

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiClose
void dvCiClose(DVG_CI handl)  {
    if (handl != NULL) {
        if ((Uint8)handl->stat >= 2) {
            dvCiStopTr(handl);
        }

        handl->used = 0;
        dvci_free(handl);
    }
}

extern char D_0021E868[];

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiSeek
Sint32 dvCiSeek(DVG_CI handl, Sint32 offset, Sint32 whence)  {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }

    if (whence == 0) {
        handl->unkC = offset;
    } else if (whence == 2) {
        handl->unkC = handl->unk8 + offset;
    } else if (whence == 1) {
        handl->unkC += offset;
    }

    handl->unk14 = 0;
    handl->unkC = CLAMP(handl->unkC, 0, handl->unk8);
    return handl->unkC;
}

extern char D_0021E868[];

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiTell
Sint32 dvCiTell(DVG_CI handl)  {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return 0;
    }

    return handl->unkC;
}

extern char D_0021E868[];

extern char D_0021E880[];

extern char D_0021E8A0[];

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiReqRd
Sint32 dvCiReqRd(DVG_CI handl, Sint32 nsct, void* buf)  {
    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return NULL;
    }

    if (nsct < 0) {
        dvci_call_errfn(handl, D_0021E880 /* "E0092913:nsct < 0.(dvCiReqRd)" */);
        return NULL;
    }

    if (buf == NULL) {
        dvci_call_errfn(handl, D_0021E8A0 /* "E0092914:buf is null.(dvCiReqRd)" */);
        return NULL;
    }

    if (handl->stat == 2) {
        return NULL;
    }

    if (nsct == 0) {
        handl->stat = 1;
        return NULL;
    }

    handl->srd = SRD_Create();

    if (handl->srd == NULL) {
        return NULL;
    }

    handl->cdrmode.trycount = dvg_ci_cdrmode.trycount;
    handl->cdrmode.spindlctrl = dvg_ci_cdrmode.spindlctrl;
    handl->cdrmode.datapattern = dvg_ci_cdrmode.datapattern;
    handl->unk18 = buf;
    handl->unk10 = MIN(nsct, handl->unk8 - handl->unkC);

    InvalidDCache(buf, buf + (handl->unk10 << 11) - 1);

    if (SRD_ReqRdDvd(handl->srd, handl->unk20.lsn + handl->unkC, handl->unk10, handl->unk18, &handl->cdrmode) == 0) {
        SRD_Destroy(handl->srd);
        return NULL;
    }

    if (dvg_ci_rdmode == 1) {
        sceCdSync(0);
        SRD_WaitForExecServer();
        SRD_ExecServer();
        SRD_WaitComplete(handl->srd);
        SRD_Destroy(handl->srd);
        handl->srd = NULL;
        handl->unk14 = nsct;
        handl->stat = 1;
        handl->unkC += handl->unk10;
    } else {
        handl->stat = 2;
    }

    return handl->unk10;
}

extern char D_0021E868[];

extern char D_0021E8C8[];

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvCiStopTr
void dvCiStopTr(DVG_CI handl)  {
    Sint32 var_s2 = 0;

    if (handl == NULL) {
        dvci_call_errfn(handl, D_0021E868 /* "E0092912:handl is null." */);
        return;
    }

    if (handl->stat < 2U) {
        return;
    }

    if (handl->srd != NULL) {
        SRD_Break(handl->srd);
    }

    while (1) {
        SRD_ExecServer();
        dvCiExecServer();
        dvCiGetStat(handl);

        if (handl->stat != 2) {
            break;
        }

        var_s2 += 1;

        if (var_s2 > 0x9FFFF) {
            if (dvg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021E8C8 /* "DVCI: dvCiStopTr timeout. (10sec)\r\n" */);
            }

            break;
        }
    }

    handl->stat = 0;
    handl->unk14 = 0;
}

Sint32 dvCiGetStat(DVG_CI handl);

extern char D_0021E738[];

// src: SF3 src/anniversary/cri/libadxe/dvci.c dvci_getfilesize32
Sint32 dvci_getfilesize32(const Char8* fname)  {
    sceCdlFILE fp;

    dvci_get_fstate(fname, &fp);

    if (fp.size == 0) {
        dvci_conv_fname(fname, dvg_ci_fname);

        SRD_SetHistory(0x8400);
        sceCdSync(0);
        SRD_SetHistory(0x8401);

        if (dvCiCdSearchFile(&fp, dvg_ci_fname) == 0) {
            if (dvg_ci_dbg_out_lv != 2) {
                scePrintf(D_0021E738 /* "DVCI: sceCdSearchFile failed. \"%s\"\n" */, dvg_ci_fname);
            }

            return 0;
        }
    }

    return fp.size;
}

Sint32 __dvg_rdmode __asm__("dvg_ci_rdmode") __attribute__((section(".data.dvg_ci_cdrmode"))) = 0;
