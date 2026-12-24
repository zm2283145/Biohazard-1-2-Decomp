// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > ps2_rna_scan.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/ps2_rna.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define RNACRS_Lock SJCRS_BeginSvr
#define RNACRS_Unlock SJCRS_EndSvr
#include "cri/structs_ob.h" /* Outbreak's layout */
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
#define PS2RNA_MAX_OBJ 16

ADXRNA_OBJ ps2rna_obj[PS2RNA_MAX_OBJ] = {0};

extern ;

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetTransSw
void PS2RNA_SetTransSw(ADXRNA rna, Sint32 sw)  {
    Sint32 i;
    Sint32 v1;

    rna->unk5C = sw;
    v1 = rna->num_chan;

    if (sw == 1) {
        return;
    }

    for (i = 0; i < v1; i++) {
        DTR_Stop(rna->dtr[i]);
        rna->unk5D = 1;
        rna->unk5C = 0;
    }
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetPlaySw
void PS2RNA_SetPlaySw(ADXRNA rna, Sint32 sw)  {
    rna->unk30 = sw;
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetDiscardSw
void PS2RNA_SetDiscardSw(ADXRNA rna, Sint32 sw)  {
    rna->unk5F = sw;
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_ExecHndl
void PS2RNA_ExecHndl(ADXRNA rna)  {
    SJCK chunk;
    Sint32 var_s2;
    Sint32 i;

    if (rna->unk5C != 1) {
        return;
    }

    var_s2 = 0;

    for (i = 0; i < rna->num_chan; i++) {
        if (DTR_GetStat(rna->dtr[i]) == 1) {
            continue;
        }

        if (SJ_GetNumData(rna->psj[i]->unk8, 0) != rna->unk2C) {
            continue;
        }

        var_s2 += 1;
    }

    if (var_s2 != rna->num_chan) {
        return;
    }

    i = 0;

    if (var_s2 <= 0) {
        return;
    }

    for (i = 0; i < rna->num_chan; i++) {
        SJ_GetChunk(rna->psj[i]->unk8, 0, SJCK_LEN_MAX, &chunk);
        SJ_PutChunk(rna->psj[i]->unk8, 0, &chunk);
        SJ_GetChunk(rna->psj[i]->unk8, 0, SJCK_LEN_MAX, &chunk);

        if (chunk.len != rna->unk2C) {
            while (1) {}
        }

        SJ_PutChunk(rna->psj[i]->unk8, 0, &chunk);
        rna->unk5F = 0;
        DTR_Start(rna->dtr[i]);
    }
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_ExecServer
void PS2RNA_ExecServer()  {
    ADXRNA rna;
    Sint32 i;

    RNACRS_Lock();

    for (i = 0; i < PS2RNA_MAX_OBJ; i++) {
        rna = &ps2rna_obj[i];

        if (rna->used == 1) {
            PS2RNA_ExecHndl(rna);
        }
    }

    RNACRS_Unlock();
    DTR_ExecServer();
    SJX_ExecServer();
}

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetNumChan
void PS2RNA_SetNumChan(ADXRNA rna, Sint32 num_chan)  {
    rna->num_chan = num_chan;
}

extern char D_0021F540[];

// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_SetSfreq
void PS2RNA_SetSfreq(ADXRNA rna, Sint32 sfreq)  {
    if ((ADXT_MAX_SFREQ % sfreq) != 0) {
        scePrintf(D_0021F540 /* "sampling frequency=%d[Hz]\n" */, sfreq);
        while (1) {}
    }

    if ((sfreq != ADXT_MAX_SFREQ) && ((ADXT_MAX_SFREQ / sfreq) % 2) != 0) {
        scePrintf(D_0021F540 /* "sampling frequency=%d[Hz]\n" */, sfreq);
        while (1) {}
    }

    rna->sfreq = sfreq;
}

extern char D_0021F518[];
extern char D_0021F590[];
void scePrintf(const char *fmt, ...);

void PS2RNA_SetStartSmpl(void) {
    scePrintf(D_0021F518);
}

int PS2RNA_GetStartSmpl(void) {
    scePrintf(D_0021F590);
    return 0;
}

/* Keeps a volume in -999..0 at +0x30. */
void set_PS2RNA_clamped_volume_attenuation_candidate(void *rna, int vol) {
    if (vol > 0) {
        vol = 0;
    }
    if (vol < -999) {
        vol = -999;
    }
    *(int *)((char *)rna + 0x30) = vol;
}

int get_PS2RNA_configured_channel_pan_candidate(void *rna, int n) {
    return *(int *)((char *)rna + n * 4 + 0x38);
}

int PS2RNA_GetBitPerSmpl(void) {
    return 16;
}

int PS2RNA_GetSjUni(char *rna, int n) {
    int **sj = (int **)(rna + n * 4);

    return sj[2][2];
}

int PS2RNA_GetSjRmt(char *rna, int n) {
    int **sj = (int **)(rna + n * 4);

    return sj[2][1];
}

#define PS2RNA_MAX_OBJ 16

extern char D_0021F430[], D_0021F458[], D_0021F480[]; /* the three error messages */

/* Takes a free renderer for up to maxnch channels: an IOP stream per channel, the renderer on the IOP and the
   transfers that feed it from the output joints. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c PS2RNA_Create
ADXRNA PS2RNA_Create(SJ* sjo, Sint32 maxnch) {
    intptr_t snd_buf[4];
    intptr_t rcv_buf[1];
    PS2PSJ psj;
    Sint32 i;
    Sint32 j;
    Sint32 k;
    ADXRNA rna;

    for (i = 0; i < PS2RNA_MAX_OBJ; i++) {
        rna = &ps2rna_obj[i];

        if (rna->used == 0) {
            break;
        }
    }

    if (i == PS2RNA_MAX_OBJ) {
        return NULL;
    }

    memset(rna, 0, sizeof(ADXRNA_OBJ));
    rna->maxnch = maxnch;

    for (i = 0; i < maxnch; i++) {
        psj = ps2rna_get_psj();
        rna->psj[i] = psj;

        if (psj == NULL) {
            scePrintf(D_0021F430);

            for (j = 0; j < maxnch; j++) {
                psj = rna->psj[j];

                if (psj != NULL) {
                    ps2rna_release_psj(psj);
                }
            }

            return NULL;
        }
    }

    snd_buf[0] = maxnch;
    snd_buf[1] = 0;

    for (i = 0; i < maxnch; i++) {
        snd_buf[2 + i] = rna->psj[i]->unk4;
    }

    rna->unk20 = DTX_CallUrpc(8, snd_buf, 4, rcv_buf, 1);

    if (rna->unk20 == 0) {
        scePrintf(D_0021F458);
        return NULL;
    }

    for (i = 0; i < maxnch; i++) {
        rna->dtr[i] = DTR_Create(sjo[i], rna->psj[i]->unk8);

        if (rna->dtr[i] == 0) {
            scePrintf(D_0021F480);

            for (k = 0; k < maxnch; k++) {
                if (rna->dtr[k] != 0) {
                    DTR_Destroy(rna->dtr[k]);
                }

                if (rna->unk20 != 0) {
                    snd_buf[0] = rna->unk20;
                    DTX_CallUrpc(9, snd_buf, 1, NULL, 0);
                }

                if (rna->psj[k] != NULL) {
                    ps2rna_release_psj(rna->psj[k]);
                }
            }

            return NULL;
        }
    }

    for (i = 0; i < maxnch; i++) {
        rna->sjo[i] = sjo[i];
    }

    rna->unk30 = 0;
    rna->unk31 = 0;
    rna->num_chan = maxnch;
    rna->unk33 = maxnch;
    rna->out_vol = 0;
    rna->unk40 = 0;
    rna->unk54 = 0;
    rna->unk58 = 0;
    rna->unk5F = 0;
    rna->unk5E = 0;

    for (i = 0; i < maxnch; i++) {
        rna->pan[i] = 0;
        rna->unk4C[i] = 0;
    }

    rna->unk5C = 0;
    rna->unk5D = 1;
    rna->unk24 = 0;
    rna->unk28 = SJ_GetNumData(sjo[0], 1) + SJ_GetNumData(sjo[0], 0);
    rna->unk2C = 0x4000;
    rna->used = 1;
    return rna;
}

typedef struct {
    Sint16 unk0;
    void* unk4;
    Sint32 unk8;
    Sint32 unkC;
} PS2RNA_UNK_Item;

typedef struct {
    Sint32 count;
    char pad4[0xC];
    PS2RNA_UNK_Item items[0];
} PS2RNA_UNK_Header;

extern Sint32 D_00202A18[];             /* ps2rna_dbtbl: the IOP volume for each attenuation */

/* The DTX send callback: writes, for every handle in use, a command for each setting that changed since the last
   send (pause, play, ..., channels, frequency, volume, pans), at most 128 commands. */
// src: SF3 src/anniversary/cri/libadxe/ps2_rna.c ps2rna_sndcbf
void serialize_PS2RNA_group_control_deltas_into_DTX_command_block_candidate(void* object, void* arg1, Sint32 arg2) {
    ADXRNA rna;
    Sint32 i;
    Sint32 j;
    Sint32 k;
    PS2RNA_UNK_Header* head = (PS2RNA_UNK_Header*)arg1;
    PS2RNA_UNK_Item* items = head->items;

    j = 0;

    for (i = 0; i < 16; i++) {
        rna = &ps2rna_obj[i];

        if (rna->used != 1) {
            continue;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->unk5F != rna->unk5E) {
            items[j].unk0 = 8;
            items[j].unk4 = rna->unk20;
            items[j].unk8 = rna->unk5F;
            rna->unk5E = rna->unk5F;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->unk30 == 0 && rna->unk31 == 1) {
            items[j].unk0 = 2;
            items[j].unk4 = rna->unk20;
            items[j].unk8 = rna->unk30;
            rna->unk31 = rna->unk30;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->unk54 != rna->unk58) {
            items[j].unk0 = 0xA;
            items[j].unk4 = rna->unk20;
            items[j].unk8 = rna->unk54;
            rna->unk58 = rna->unk54;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->num_chan != rna->unk33) {
            items[j].unk0 = 3;
            items[j].unk4 = rna->unk20;
            items[j].unk8 = rna->num_chan;
            rna->unk33 = rna->num_chan;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->sfreq != rna->unk38) {
            items[j].unk0 = 4;
            items[j].unk8 = rna->sfreq;
            rna->unk38 = rna->sfreq;
            items[j].unk4 = rna->unk20;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->out_vol != rna->unk40) {
            int y = D_00202A18[-rna->out_vol];
            items[j].unk0 = 5;
            items[j].unk4 = rna->unk20;
            items[j].unk8 = 0;
            items[j].unkC = y;
            rna->unk40 = rna->out_vol;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }

        if (j == 0x7F) {
            goto end;
        }

        for (k = 0; k < rna->num_chan; k++) {
            if (rna->pan[k] != rna->unk4C[k]) {
                items[j].unk0 = 9;
                items[j].unk4 = rna->unk20;
                items[j].unk8 = k;
                items[j].unkC = rna->pan[k];
                rna->unk4C[k] = rna->pan[k];
                j += 1;
            }
        }

        if (j == 0x80) {
            goto end;
        }

        if (rna->unk30 == 1 && rna->unk31 == 0) {
            items[j].unk0 = 2;
            items[j].unk4 = rna->unk20;
            items[j].unk8 = rna->unk30;
            rna->unk31 = rna->unk30;
            j += 1;
        }

        if (j == 0x80) {
            goto end;
        }
    }

end:
    head->count = j;
}

