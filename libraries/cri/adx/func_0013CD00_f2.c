// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > adx > func_0013CD00_f2.c */
/* CRI LSC stream lists: the server.
   From a matched decomp.me scratch (decomp.me/scratch/PEp1M). */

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

extern LSC_OBJ lsc_obj[];

void lsc_ExecHndl(LSC);

/* Runs the step of every stream list in use. */
// src: DECOMPME PEp1M.c LSC_ExecServer
void LSC_ExecServer() {
    LSC lsc;
    Sint32 i;

    for (i = 0; i < 16; i++) {
        lsc = &lsc_obj[i];

        if (lsc->used == 1) {
            lsc_ExecHndl(lsc);
        }
    }
}
