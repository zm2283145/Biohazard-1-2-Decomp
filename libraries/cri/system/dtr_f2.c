// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2 -DDEBUG -fdata-sections
/* FILE 2 ONLY | libraries > cri > system > dtr_f2.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/dtr.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here. */

#include "cri/common_11.h"
#include "cri/dtr_2.h"
#include "cri/structs_2.h"
#include "cri/cri_xpts.h"
#include "cri/sj_3.h"
#include "cri/eekernel_7.h"
#include "cri/string_5.h"
#define DTR_MAX_OBJ 32

extern DTR_OBJ dtr_obj[DTR_MAX_OBJ];

char D_00225188[24] = "i:%d DTR_MAX_OBJ:%d\n";

/* Takes a free transfer handle for two stream joints out of the 32 there are; returns NULL when none is free. */
// src: SF3 src/anniversary/cri/libadxe/dtr.c DTR_Create
DTR DTR_Create(SJ sj, SJ arg1)  {
    DTR dtr;
    Sint32 i;

    SJCRS_Lock();

    for (i = 0; i < DTR_MAX_OBJ; i++) {
        dtr = &dtr_obj[i];

        if (dtr->unk0 == 0) {
            break;
        }
    }

    if (i == DTR_MAX_OBJ) {
        scePrintf(D_00225188 /* "i:%d DTR_MAX_OBJ:%d\n" */, i, DTR_MAX_OBJ);
        dtr = NULL;
    } else {
        memset(dtr, 0, sizeof(DTR_OBJ));
        dtr->unk1 = 0;
        dtr->unk38 = 0x40;
        dtr->unk4 = sj;
        dtr->unk8 = arg1;
        dtr->unk2 = 0;
        dtr->unk30 = 1;
        dtr->unk0 = 1;
        dtr->unk34 = 0;
    }

    SJCRS_Unlock();
    return dtr;
}
