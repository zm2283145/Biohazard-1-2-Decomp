// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libmpeg > sendipu.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libmpeg/sendipu.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "sdk/libmpeg.h"
#include "sdk/libkernl.h"
#define D4_CHCR (*(volatile unsigned int *)0x1000B400)
#define D4_QWC (*(volatile unsigned int *)0x1000B420)
#define D4_TADR (*(volatile unsigned int *)0x1000B430)
#define DMA_TAG_REF 3
#define DMA_CHCR_CHAIN_START 0x105
#define MAX_TRANSFER_BYTES 0xFFF40

// src: DW4 src/sony/libmpeg/sendipu.c _sendDataToIPU
void _sendDataToIPU(_sceMpegDecoder *dec, unsigned char *data, int size)  {
    unsigned long long *tag = (unsigned long long *)(((unsigned int)dec->ipu_tags + 15) >> 4 << 4);
    unsigned long long *first = tag;
    int intr;

    while (size > 0) {
        int chunk = size < MAX_TRANSFER_BYTES ? size : MAX_TRANSFER_BYTES;
        unsigned long long addr = (unsigned int)data & 0x0FFFFFFF;
        unsigned long long ref = DMA_TAG_REF;
        int qwc = (chunk + 15) / 16;
        unsigned long long id;

        size -= chunk;
        id = size ? ref : 0;
        *tag = (addr << 32) | (id << 28) | (unsigned int)qwc;
        __asm__("sync");
        data += chunk;
        tag += 2;
    }
    FlushCache(0);
    intr = DIntr();
    D4_TADR = (unsigned int)first & 0x0FFFFFFF;
    D4_QWC = 0;
    D4_CHCR = DMA_CHCR_CHAIN_START;
    if (intr) {
        EIntr();
    }
}
