// cc: ee-gcc2.96 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > cri > adx > ps2rna.c */
/* CRI ADX renderer (PS2RNA): the voices and their paths to the IOP.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/ps2rna.c. */
#define ADXMSG_PrintErr scePrintf
#define ps2rna_nvoice ps2rna_max_voice
#define ps2rna_psj ps2psj_obj
#include "cri/ps2rna.h"
#include "cri/adxmsg.h"
#include "cri/string_2.h"
#include "sdk/sifdev.h"

#define PS2RNA_MAX_PSJ 32
#define PS2RNA_DEF_NVOICE 16
#define PS2RNA_DEF_IOP_WKSIZE 0x41000
#define PS2RNA_VOICE_IOP_WKSIZE 0x4100 /* PS2RNA_RMT_WKSIZE + PS2RNA_PSJ_BUFSIZE */
#define PS2RNA_RMT_WKSIZE 256           /* IOP work per SJRMT */
#define PS2RNA_UNI_WKSIZE 256           /* EE work per SJUNI */
#define PS2RNA_PSJ_BUFSIZE 0x4000       /* IOP buffer per voice */

extern int ps2rna_nvoice;
int ps2rna_iop_wksize = 0;
void *ps2rna_iop_heap = 0;
signed char ps2rna_iop_alloced = 0;
int ps2rna_nmono = 0;
Ps2RnaPsj ps2rna_psj[PS2RNA_MAX_PSJ] = {0};
char ps2rna_psj_buf[PS2RNA_MAX_PSJ][PS2RNA_UNI_WKSIZE] = {0};

/* no code uses these two; their names, sizes and place are from Street Fighter III 3rd Strike's decomp (sf3-3s-decomp,
   used with the author's permission): src/anniversary/cri/libadxe/ps2_rna.c */
char ps2psj_sjiop_wk[0x80] = {0};
char ps2psj_sjiop_buf[0x80] = {0};

const char PS2RNA_SetupVoice_Illigal_parameter_nste_d[] = "PS2RNA_SetupVoice:Illigal parameter(nste=%d).";
const char PS2RNA_SetupVoice_Illigal_parameter_nmono_d[] = "PS2RNA_SetupVoice:Illigal parameter(nmono=%d).";
const char PS2RNA_SetupVoice_The_set_up_value_exceeded_maximum_MAX_d[] =
    "PS2RNA_SetupVoice:The set-up value exceeded maximum(MAX=%d).";
const char PS2RNA_E01112903_Failed_sceSifAllocIopHeap_in_ps2rna_init_psj[] =
    "PS2RNA: E01112903: Failed, sceSifAllocIopHeap(%d) in ps2rna_init_psj\n";
const char PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x[] = "PS2RNA: sceSifAllocIopHeap(%d) ret=0x%08x\n";
const char E0110101_ps2rna_init_psj_wk_size_error[] = "E0110101: ps2rna_init_psj wk size error\n";
const char E0110102_ps2rna_init_psj_can_t_creat_SJUNI_CreaetRmt[] =
    "E0110102: ps2rna_init_psj: can't creat SJUNI_CreaetRmt\n";
const char E0110103_ps2rna_init_psj_wk_size_error[] = "E0110103: ps2rna_init_psj: wk size error\n";
const char E0110104_ps2rna_init_psj_can_t_creat_SJUNI_Creaet[] =
    "E0110104: ps2rna_init_psj: can't creat SJUNI_Creaet\n";
const char E0110105_ps2rna_init_psj_can_t_creat_SJX_Create[] = "E0110105: ps2rna_init_psj: can't creat SJX_Create\n";

int ps2rna_max_voice = 0;

int ps2rna_setup_voice = 0;

int ps2rna_iop_work = 0;

int ps2rna_nste = 0;

/* Sets how many stereo and mono voices the renderer makes when it starts, instead of 16 in all; reports a negative
   count or more than 32 voices. */
// src: DW4 src/cri/ps2rna.c PS2RNA_SetupVoice
void PS2RNA_SetupVoice(int nste, int nmono) {
    int nvoice;

    if (nste < 0) {
        ADXMSG_PrintErr(PS2RNA_SetupVoice_Illigal_parameter_nste_d, nste);
        return;
    }
    if (nmono < 0) {
        ADXMSG_PrintErr(PS2RNA_SetupVoice_Illigal_parameter_nmono_d, nmono);
        return;
    }
    nvoice = nste * 2 + nmono;
    if (nvoice > PS2RNA_MAX_PSJ) {
        ADXMSG_PrintErr(PS2RNA_SetupVoice_The_set_up_value_exceeded_maximum_MAX_d, PS2RNA_MAX_PSJ);
        return;
    }
    ps2rna_nvoice = nvoice;
    ps2rna_nste = nste;
    ps2rna_nmono = nmono;
    ps2rna_iop_wksize = nvoice * PS2RNA_VOICE_IOP_WKSIZE;
    ps2rna_setup_voice = 1;
}

/* Allocates the IOP memory once and makes each voice's path: a joint on the IOP, one on the EE and the link between
   them. Hangs when a step fails. */
// src: DW4 src/cri/ps2rna.c ps2rna_init_psj
void ps2rna_init_psj(void) {
    Ps2RnaPsj *psj;
    int work;
    int i;

    if (ps2rna_setup_voice == 0) {
        ps2rna_nvoice = PS2RNA_DEF_NVOICE;
        ps2rna_iop_wksize = PS2RNA_DEF_IOP_WKSIZE;
    }
    if (ps2rna_iop_heap == 0) {
        ps2rna_iop_heap = sceSifAllocIopHeap(ps2rna_iop_wksize + 64);
        if (ps2rna_iop_heap == 0) {
            ADXMSG_PrintErr(PS2RNA_E01112903_Failed_sceSifAllocIopHeap_in_ps2rna_init_psj, ps2rna_iop_wksize + 64);
            for (;;) {
            }
        }
        ADXMSG_PrintErr(PS2RNA_sceSifAllocIopHeap_d_ret_0x_08x, ps2rna_iop_wksize + 64, ps2rna_iop_heap);
        ps2rna_iop_work = ((int)ps2rna_iop_heap + 64) & ~63;
        ps2rna_iop_alloced = 1;
    }
    memset(ps2rna_psj, 0, sizeof(ps2rna_psj));
    work = ps2rna_iop_work;
    for (i = 0; i < ps2rna_nvoice; i++) {
        psj = &ps2rna_psj[i];
        psj->used = 0;
        if (work & 63) {
            ADXMSG_PrintErr(E0110101_ps2rna_init_psj_wk_size_error);
            for (;;) {
            }
        }
        psj->sjrmt = SJUNI_CreateRmt(1, work, PS2RNA_RMT_WKSIZE);
        work += PS2RNA_RMT_WKSIZE;
        if (psj->sjrmt == 0) {
            ADXMSG_PrintErr(E0110102_ps2rna_init_psj_can_t_creat_SJUNI_CreaetRmt);
            for (;;) {
            }
        }
        if (work & 63) {
            ADXMSG_PrintErr(E0110103_ps2rna_init_psj_wk_size_error);
            for (;;) {
            }
        }
        psj->sjuni = SJUNI_Create(1, ps2rna_psj_buf[i], PS2RNA_UNI_WKSIZE);
        if (psj->sjuni == 0) {
            ADXMSG_PrintErr(E0110104_ps2rna_init_psj_can_t_creat_SJUNI_Creaet);
            for (;;) {
            }
        }
        psj->ck.len = PS2RNA_PSJ_BUFSIZE;
        psj->ck.data = (char *)work;
        psj->sjuni->vtbl->putChunk(psj->sjuni, SJ_LIN_FREE, &psj->ck);
        work += PS2RNA_PSJ_BUFSIZE;
        psj->sjx = SJX_Create(psj->sjuni, psj->sjrmt, 1);
        if (psj->sjx == 0) {
            ADXMSG_PrintErr(E0110105_ps2rna_init_psj_can_t_creat_SJX_Create);
            for (;;) {
            }
        }
    }
}

/* Frees every voice's path and the IOP memory. */
// src: DW4 src/cri/ps2rna.c ps2rna_finish_psj
void ps2rna_finish_psj(void) {
    Ps2RnaPsj *psj;
    int i;

    for (i = 0; i < ps2rna_nvoice; i++) {
        psj = &ps2rna_psj[i];
        if (psj->sjrmt != 0) {
            SJRMT_Destroy(psj->sjrmt);
        }
        if (psj->sjuni != 0) {
            psj->sjuni->vtbl->destroy(psj->sjuni);
        }
        if (psj->sjx != 0) {
            SJX_Destroy(psj->sjx);
        }
        memset(psj, 0, sizeof(*psj));
    }
    if (ps2rna_iop_alloced == 1) {
        sceSifFreeIopHeap(ps2rna_iop_heap);
        ps2rna_iop_heap = 0;
        ps2rna_iop_alloced = 0;
    }
}
