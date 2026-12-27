// cc: ee-gcc2.96 -O2 -G0 -g2 -fdata-sections
/* FILE 1 ONLY | libraries > cri > system > DTR_Create_f1.c */
/* CRI DTR: data transfers between two stream joints (SJ).
   From a matched decomp.me scratch (decomp.me/scratch/Vw9SM). */
#define NULL 0
#define DTR_MAX_OBJ 32

typedef char Sint8;
typedef signed int Sint32;

typedef struct {
 Sint8 *data;
 Sint32 len;
} SJCK;

typedef struct SJ_OBJ *SJ;

typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;

typedef struct {
    /* 0x00 */ Sint8 unk0;
    /* 0x01 */ Sint8 unk1;
    /* 0x02 */ Sint8 unk2;
    /* 0x04 */ SJ unk4;
    /* 0x08 */ SJ unk8;
    /* 0x0C */ SJCK unkC;
    /* 0x14 */ SJCK unk14;
    /* 0x1C */ sceSifDmaData dma_data;
    /* 0x2C */ Sint32 unk2C;
    /* 0x30 */ Sint32 unk30;
    /* 0x34 */ Sint32 unk34;
    /* 0x38 */ Sint32 unk38;
    /* 0x3C */ Sint32 unk3C;
} DTR_OBJ;

typedef DTR_OBJ* DTR;

extern DTR_OBJ dtr_obj[DTR_MAX_OBJ];

void SJCRS_Lock(void);
void SJCRS_Unlock(void);
void scePrintf(const char *fmt, ...);

char D_0021E588[24] = "i:%d DTR_MAX_OBJ:%d\n";

/* Takes a free transfer (NULL when all 32 are in use) and sets it up from sj to arg1, 0x40 bytes a block. */
// src: DECOMPME Vw9SM.c DTR_Create
DTR DTR_Create(SJ sj, SJ arg1) {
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
        scePrintf(D_0021E588 /* "i:%d DTR_MAX_OBJ:%d\n" */, i, DTR_MAX_OBJ);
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
