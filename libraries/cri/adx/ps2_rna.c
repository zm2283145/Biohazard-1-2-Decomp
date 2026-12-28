// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > ps2_rna.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/ps2_rna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/dtr_2.h"
#include "cri/dtx_2.h"
#include "cri/ps2_rna.h"
#include "cri/rna_crs.h"
#include "cri/sjr_clt.h"
#include "cri/sjx.h"
#include "cri/structs_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/eekernel_7.h"
#include "cri/sifdev_2.h"
#include "cri/string_5.h"
#define PS2PSJ_MAX_OBJ 32

extern Sint32 ps2rna_max_voice;

extern void* ps2rna_psm_wk0;

extern Sint32 ps2rna_init_cnt;

extern void* ps2rna_iopwk0;

extern PS2PSJ_OBJ ps2psj_obj[PS2PSJ_MAX_OBJ];

extern DTX ps2rna_dtx;

void ps2rna_finish_psj();

int ps2rna_dolby_flg = 0;

char D_0021F4A8[32] = "PS2RNA_Start: not implemented\n";

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c ps2rna_get_psj
PS2PSJ ps2rna_get_psj()  {
    PS2PSJ psj = NULL;
    Sint32 i;

    for (i = 0; i < ps2rna_max_voice; i++) {
        psj = &ps2psj_obj[i];

        if (psj->used == 0) {
            break;
        }
    }

    if (i == ps2rna_max_voice) {
        return NULL;
    }

    psj->used = 1;
    return psj;
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c ps2rna_release_psj
void ps2rna_release_psj(PS2PSJ psj)  {
    psj->used = 0;
}

extern ;

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c ps2rna_rcvcbf
void ps2rna_rcvcbf(void* object, void* arg1, Sint32 arg2)  {
    Sint32 i;
    Sint32 ticks;

    if (arg1 == NULL) {
        while (1) {}
    }

    ticks = ((Sint32*)arg1)[0];

    for (i = 0; i < ticks; i++) {
        // Do nothing
    }
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_FinishIopSnd
void PS2RNA_FinishIopSnd()  {
    DTX_CallUrpc(13, NULL, 0, NULL, 0);
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_Finish
void PS2RNA_Finish()  {
    if (--ps2rna_init_cnt == 0) {
        sceSifFreeIopHeap(ps2rna_psm_wk0);
        ps2rna_psm_wk0 = NULL;
        DTX_Destroy(ps2rna_dtx);
        ps2rna_dtx = NULL;
        sceSifFreeIopHeap(ps2rna_iopwk0);
        ps2rna_iopwk0 = NULL;
        ps2rna_finish_psj();
        PS2RNA_FinishIopSnd();
        DTX_Finish();
        SJX_Finish();
        SJRMT_Finish();
    }
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_Destroy
void PS2RNA_Destroy(ADXRNA rna)  {
    intptr_t snd_buf[1];
    Sint32 i;

    for (i = 0; i < rna->maxnch; i++) {
        if (rna->dtr[i] != 0) {
            DTR_Destroy(rna->dtr[i]);
        }
    }

    snd_buf[0] = rna->unk20;
    DTX_CallUrpc(9, snd_buf, 1, NULL, 0);

    for (i = 0; i < rna->maxnch; i++) {
        if (rna->psj[i] != NULL) {
            ps2rna_release_psj(rna->psj[i]);
        }
    }

    rna->used = 0;
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_GetNumData
Sint32 PS2RNA_GetNumData(ADXRNA rna)  {
    return (0x4000 - SJ_GetNumData(rna->psj[0]->unk8, 0)) / 2;
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_GetNumRoom
Sint32 PS2RNA_GetNumRoom(ADXRNA rna)  {
    return SJ_GetNumData(rna->psj[0]->unk8, 0) / 2;
}

extern char D_0021F4A8[];
void scePrintf(const char *fmt, ...);

/* Not provided on the PS2: prints its message. */
void PS2RNA_Start(void) {
    scePrintf(D_0021F4A8);
}

extern int ps2rna_dolby_flg;

void PS2RNA_StartAux(void) {
    if (ps2rna_dolby_flg != 1) {
        DTX_CallUrpc(0xE, 0, 0, 0, 0);
        ps2rna_dolby_flg = 1;
    }
}

extern int ps2rna_dolby_flg;

void PS2RNA_StopAux(void) {
    if (ps2rna_dolby_flg != 0) {
        DTX_CallUrpc(0xF, 0, 0, 0, 0);
        ps2rna_dolby_flg = 0;
    }
}

void PS2RNA_SetAuxSw(char *rna, int sw) {
    if (*(int *)(rna + 0x48) != sw) {
        if (ps2rna_dolby_flg != 0 || sw != 1) {
            *(int *)(rna + 0x48) = (signed char)sw;
        }
    }
}
