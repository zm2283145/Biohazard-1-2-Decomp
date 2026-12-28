// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > files > dvci_sub.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dvci_sub.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/cri_srd_2.h"
#include "cri/dvci_2.h"
#include "cri/dvci_sub.h"
#include "cri/htci_sub.h"
#include "cri/structs_2.h"
#include "cri/eekernel_7.h"
#include "cri/libcdvd_2.h"
#include "cri/string_5.h"
#if !defined(TARGET_PS2)
#include <strings.h>
#endif

extern DVG_FLIST_TBL dvg_flist_tbl;

extern Sint32 dvg_ci_dbg_out_lv;


#if defined(TARGET_PS2)
#endif

void dvci_conv_fname(const Char8* fname, Char8* path);

Sint32 dvci_stricmp(const Char8* a, const Char8* b);

#if defined(TARGET_PS2)
#else
#endif

const char D_0021E900[] = "HST:";

unsigned int dvg_fpath[32] = { 0 };

// src: SF3 src/anniversary/cri/libadxe/dvci_sub.c load_flist
Sint32 load_flist(Char8* flist, Sint8* buf)  {
    sceCdlFILE fp;
    sceCdRMode cd_rmode;
    Char8 flist_prefix[5];

    memcpy(flist_prefix, flist, 5);
    flist_prefix[4] = '\0';

    if (strcasecmp(&flist_prefix, D_0021E900 /* "HST:" */) == 0) {
        return htci_load_flist(flist + 4, buf);
    }

    memset(dvg_fpath, 0, sizeof(dvg_fpath));
    dvci_conv_fname(flist, dvg_fpath);

    SRD_SetHistory(0x9000);

    while (sceCdSync(1) == 1) {
        // Do nothing
    }

    SRD_SetHistory(0x9001);

    SRD_SetHistory(0x9100);

    if (dvCiCdSearchFile(&fp, &dvg_fpath) == 0) {
        SRD_SetHistory(0x9101);
        return 0;
    }

    SRD_SetHistory(0x9102);

    cd_rmode.spindlctrl = 1;
    cd_rmode.trycount = 0;
    cd_rmode.datapattern = 0;
    cd_rmode.pad = 0;

    SRD_SetHistory(0x9200);

    if (sceCdRead(fp.lsn, 2, buf, &cd_rmode) == 0) {
        SRD_SetHistory(0x9201);
        return 0;
    }

    SRD_SetHistory(0x9202);

    SRD_SetHistory(0x9300);

    while (sceCdSync(1) == 1) {
        // Do nothing
    }

    SRD_SetHistory(0x9301);

    return 1;
}

const char D_0021E908[] = "DVCI: \"%s\" found.\n";

const char D_0021E920[] = "DVCI: \"%s\" Not found.\n";

const char D_0021E938[] = "DVCI: Total %d files.\n";

const char D_0021E950[] = "DVCI: Warning, Can't load all cache file.%c";

// src: SF3 src/anniversary/cri/libadxe/dvci_sub.c search_fstate
Sint32 search_fstate(Sint8* arg0, Sint32 arg1)  {
    sceCdlFILE fp;
    Sint32 numf = 0;
    Sint32 numf_not_found = 0;
    Sint32 i;
    Char8* fname;
    DVG_FLIST_SUB* flist_sub = arg0;

    for (i = 0; i < arg1; i++) {
        fname = arg0 + ((dvg_flist_tbl.unk8 * 8) + ((dvg_flist_tbl.unkC + 1) * i));

        if (fname[0] == '\0') {
            continue;
        }

        dvci_conv_fname(fname, dvg_fpath);

        SRD_SetHistory(0x9400);

        while (sceCdSync(1) == 1) {
            // Do nothing
        }

        SRD_SetHistory(0x9401);

        SRD_SetHistory(0x9500);

        if (dvCiCdSearchFile(&fp, dvg_fpath) == 1) {
            numf += 1;
            SRD_SetHistory(0x9501);
            flist_sub[i].lsn = fp.lsn;
            flist_sub[i].size = fp.size;

            if (dvg_ci_dbg_out_lv == 0) {
                scePrintf(D_0021E908 /* "DVCI: \"%s\" found.\n" */, fname);
            }
        } else {
            SRD_SetHistory(0x9502);

            if (dvg_ci_dbg_out_lv == 0) {
                scePrintf(D_0021E920 /* "DVCI: \"%s\" Not found.\n" */, fname);
            }

            numf_not_found += 1;
        }
    }

    if (dvg_ci_dbg_out_lv == 0) {
        scePrintf(D_0021E938 /* "DVCI: Total %d files.\n" */, numf);
    }

    if (numf_not_found > 0 && dvg_ci_dbg_out_lv != 2) {
        scePrintf(D_0021E950 /* "DVCI: Warning, Can't load all cache file.%c" */, '\n');
    }

    return numf;
}

// src: SF3 src/anniversary/cri/libadxe/dvci_sub.c get_fp_from_fname
void get_fp_from_fname(sceCdlFILE* fp, const Char8* fname, uintptr_t arg2, Sint32 arg3)  {
    DVG_FLIST_SUB* flist_sub = (DVG_FLIST_SUB*)arg2;
    Sint32 i;

    for (i = 0; i < arg3; i++) {
        if (dvci_stricmp(fname, (Char8*)arg2 + ((dvg_flist_tbl.unk8 * 8) + ((dvg_flist_tbl.unkC + 1) * i))) == 0) {
            fp->lsn = flist_sub[i].lsn;
            fp->size = flist_sub[i].size;
            return;
        }
    }

    fp->lsn = 0;
    fp->size = 0;
}

// src: SF3 src/anniversary/cri/libadxe/dvci_sub.c dvci_init_flist
void dvci_init_flist()  {
    memset(&dvg_flist_tbl, 0, sizeof(DVG_FLIST_TBL));
}

#if defined(TARGET_PS2)
#endif
#if defined(TARGET_PS2)
#else
#endif
