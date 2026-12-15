// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfdrsc.c */
/* CRI Sofdec player: saving and loading the scratchpad by DMA, and sharing it with the game.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfdrsc.c. */
#include "sdk/libdma_2.h"

#define DMA_CH_FROM_SPR 8
#define DMA_CH_TO_SPR 9

void MWDMA_WaitEnd(int id);
void MWRSC_SaveRsc(void);
void MWRSC_RestoreRsc(void);

/* Waits for both scratchpad DMA channels. */
// src: DW4 src/cri/mwsfdrsc.c mwrsc_WaitSprDmaEnd
void mwrsc_WaitSprDmaEnd(void) {
    MWDMA_WaitEnd(DMA_CH_FROM_SPR);
    MWDMA_WaitEnd(DMA_CH_TO_SPR);
}

/* Starts copying size bytes from the scratchpad at sprOfs to dst. */
// src: DW4 src/cri/mwsfdrsc.c MWSPR_SaveSprByDma
int MWSPR_SaveSprMem(int sprOfs, int size, void *dst) {
    sceDmaChan *ch = sceDmaGetChan(DMA_CH_FROM_SPR);
    ch->sadr = sprOfs;
    sceDmaRecvN(ch, dst, size / 16);
    return 0;
}

/* Starts copying size bytes from src to the scratchpad at sprOfs. */
// src: DW4 src/cri/mwsfdrsc.c MWSPR_RestoreSprByDma
int MWSPR_RestoreSprMem(void *src, int size, int sprOfs) {
    sceDmaChan *ch = sceDmaGetChan(DMA_CH_TO_SPR);
    ch->sadr = sprOfs;
    sceDmaSendN(ch, src, size / 16);
    return 0;
}

/* Waits for a DMA channel. */
// src: DW4 src/cri/mwsfdrsc.c MWDMA_WaitEnd
void MWDMA_WaitEnd(int id) {
    sceDmaChan *ch = sceDmaGetChan(id);
    while (sceDmaSync(ch, 1, 30) != 0) {
    }
}

/* Gives the state of a DMA channel, 0 when it is done. */
// src: DW4 src/cri/mwsfdrsc.c MWDMA_GetStat
void MWDMA_GetStat(int id, int *stat) {
    *stat = sceDmaSync(sceDmaGetChan(id), 1, 30);
}

/* Gives the scratchpad to the movie and keeps the game's contents. */
// src: DW4 src/cri/mwsfdrsc.c mwPlySaveRsc
void mwPlySaveRsc(void) {
    MWRSC_SaveRsc();
}

/* Gives the scratchpad back to the game and keeps the movie's contents. */
// src: DW4 src/cri/mwsfdrsc.c mwPlyRestoreRsc
void mwPlyRestoreRsc(void) {
    MWRSC_RestoreRsc();
}

/* Empty in this build; called when the player starts a part of a file. */
// src: DW4 src/cri/mwsfdrsc.c MWSFSEE_StartFnameSub1
void MWSFSEE_StartFnameSub1(void *ply, int ofst, int nsct) {
}
