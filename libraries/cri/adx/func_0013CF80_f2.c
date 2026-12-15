// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > func_0013CF80_f2.c */
/* CRI LSC stream lists: how much of a stream was read.
   From a matched decomp.me scratch (decomp.me/scratch/DUqSq). */
#define NULL 0

typedef char Sint8;
typedef signed int Sint32;
typedef char Char8;
typedef struct SJ_OBJ *SJ;
typedef struct ADXSTM_OBJ *ADXSTM;

typedef struct {
    Sint32 unk0;
    const Char8 *unk4;
    Sint32 unk8;
    Sint32 unkC;
    Sint32 unk10;
    Sint32 unk14;
    Sint32 unk18;
    Sint32 unk1C;
} LSC_UNK_0;

typedef struct {
    Sint8 used;
    Sint8 unk1;
    Sint8 unk2;
    Sint8 unk3;
    Sint32 unk4;
    SJ sj;
    Sint32 unkC;
    Sint32 unk10;
    Sint32 unk14;
    Sint32 unk18;
    Sint32 unk1C;
    Sint32 unk20;
    Sint32 unk24;
    ADXSTM unk28;
    Sint32 unk2C;
    char pad30[4];
    Sint32 unk34;
    LSC_UNK_0 unk38[16];
} LSC_OBJ;

typedef LSC_OBJ *LSC;

extern char D_0021EFE8[];
extern char D_0021F058[];

void LSC_CallErrFunc(const Char8 *format, ...);

/* The sectors read of the stream with the id stm_id. 0, after an error report, when the list is NULL or has no such
   stream. */
// src: DECOMPME DUqSq.c LSC_GetStmRdSct
Sint32 LSC_GetStmRdSct(LSC lsc, Sint32 stm_id) {
    Sint32 i;

    if (lsc == NULL) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return 0;
    }

    for (i = 0; i < 16; i++) {
        if (lsc->unk38[i].unk0 == stm_id) {
            break;
        }
    }

    if (i == 16) {
        LSC_CallErrFunc(D_0021F058 /* "E0012: Can not find stream ID =%d\n" */, stm_id);
        return 0;
    }

    return lsc->unk38[i].unk1C;
}
