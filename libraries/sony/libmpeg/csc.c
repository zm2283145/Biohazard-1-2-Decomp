// cc: ee-gcc2.9-991111+as210 -O2 -G0 -fdata-sections
/* BOTH GAMES | libraries > sony > libmpeg > csc.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libmpeg/csc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "sdk/libmpeg.h"
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"

int AddDmacHandler2(int channel, int (*handler)(int, void *), int next, void *arg);

void _doCSC2(_sceMpegDecoder *dec, unsigned int addr, int count);

typedef struct {
    volatile int count;
    int done;
    int remain;
    unsigned int addr;
    int total;
} CscDmaState;

typedef struct {
    unsigned int qwc;
    unsigned int addr;
} DmaChunk;

#define D_STAT (*(volatile unsigned int *)0x1000E010)
#define D3_CHCR (*(volatile unsigned int *)0x1000B000)
#define D3_MADR (*(volatile unsigned int *)0x1000B010)
#define D3_QWC (*(volatile unsigned int *)0x1000B020)
#define D4_CHCR (*(volatile unsigned int *)0x1000B400)
#define D4_MADR (*(volatile unsigned int *)0x1000B410)
#define D4_QWC (*(volatile unsigned int *)0x1000B420)
#define IPU_CMD (*(volatile unsigned int *)0x10002000)
#define IPU_CTRL (*(volatile int *)0x10002010)
#define DMA_CHAN_IPU_TO 4
#define IPU_CTRL_ECD 0x4000
#define IPU_CTRL_RST 0x40000000

char D_0021FC70[32] = "CSC handler error\n";

/* Clears `size` bytes at `addr` in the scratchpad with an IPU-to-memory transfer. */
// src: DW4 src/sony/libmpeg/csc.c _sprClear
void _sprClear(unsigned int addr, int size)  {
    int intr = DIntr();
    *(volatile unsigned int *)0x1000B010 = (addr & 0x0FFFFFFF) | 0x80000000;
    *(volatile int *)0x1000B020 = size >> 4;
    *(volatile int *)0x1000B000 = 0x100;
    if (intr) {
        EIntr();
    }
}

/* Converts `count` macroblocks to RGB32 at `addr` in one transfer, running the background callback
 * while the IPU works. */
// src: DW4 src/sony/libmpeg/csc.c _doCSC
void _doCSC(_sceMpegDecoder *dec, unsigned int addr, int count)  {
    sceMpegCbData cbdata;
    int intr;

    while (*(volatile int *)0x10002010 < 0);
    intr = DIntr();
    *(volatile unsigned int *)0x1000B010 = addr & 0x0FFFFFFF;
    *(volatile unsigned int *)0x1000B020 = count << 6;
    *(volatile unsigned int *)0x1000B000 = 0x100;
    if (intr) {
        EIntr();
    }
    _ipuCommand(dec, count | 0x70000000);
    cbdata.type = sceMpegCbBackground;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    while ((*(volatile unsigned int *)0x1000B000 >> 8) & 1);
    while (*(volatile int *)0x10002010 < 0);
}

int _ch3dmaCSC(int channel, CscDmaState *state);

/* Converts more than 1023 macroblocks: channel 3 is started on the first 1023 and its handler sends the rest. */
extern char D_0021FC70[];

// src: DW4 src/sony/libmpeg/csc.c _doCSC2
void _doCSC2(_sceMpegDecoder *dec, unsigned int addr, int count)  {
    sceMpegCbData cbdata;
    CscDmaState state;
    int handler;
    int intr;
    unsigned int qwc = 1023 * 64; /* matching construct: decomp-permuter — the first chunk's size set up before the wait */

    state.total = count / 1023 + 1;
    state.done = 0;
    state.count = 0;
    state.remain = count;
    state.addr = (addr + 0xFFC00) & 0x0FFFFFFF;
    while (IPU_CTRL < 0);
    handler = AddDmacHandler2(3, _ch3dmaCSC, 0, &state);
    D_STAT = 8;
    EnableDmac(3);
    intr = DIntr();
    D3_MADR = addr & 0x0FFFFFFF;
    D3_QWC = qwc;
    D3_CHCR = 0x100;
    if (intr) {
        EIntr();
    }
    IPU_CMD = 0x700003FF;
    cbdata.type = sceMpegCbBackground;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    while (state.count < state.total);
    if (state.done) {
        _sceMpegError(dec, D_0021FC70 /* "CSC handler error\n" */);
    }
    while (IPU_CTRL < 0);
    DisableDmac(3);
    RemoveDmacHandler(3, handler);
}

int _ch4dma(int channel, DmaChunk *chunk);

/* Converts a decoded picture to RGB32 in the image buffer: channel 4 feeds the picture to the IPU while
 * the conversion drains it, the handler sending what is left past one transfer's 0xFFFF quadwords. */
// src: DW4 src/sony/libmpeg/csc.c _cscStoreImage
void _cscStoreImage(_sceMpegDecoder *dec, _sceMpegPicture *picture)  {
    sceMpegCbData cbdata;
    DmaChunk chunk;
    int count = picture->mb_width * picture->mb_height;
    int handler;
    int intr;

    cbdata.type = sceMpegCbStopDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
    if (IPU_CTRL & IPU_CTRL_ECD) {
        IPU_CTRL = IPU_CTRL_RST;
    }
    while (IPU_CTRL < 0);
    _ipuCommand(dec, 0);
    while (IPU_CTRL < 0);
    chunk.addr = (unsigned int)picture->base & 0x0FFFFFFF;
    chunk.qwc = count * 24;
    if (chunk.qwc > 0xFFFF) {
        handler = AddDmacHandler2(DMA_CHAN_IPU_TO, _ch4dma, 0, &chunk);
        D_STAT = 0x10;
        EnableDmac(DMA_CHAN_IPU_TO);
        intr = DIntr();
        D4_MADR = chunk.addr;
        D4_QWC = 0xFFFF;
        D4_CHCR = 0x101;
        if (intr) {
            EIntr();
        }
        chunk.addr = (chunk.addr + 0xFFFF0) & 0x0FFFFFFF;
        chunk.qwc -= 0xFFFF;
        if (count < 1024) {
            _doCSC(dec, dec->image_buff, count);
        } else {
            _doCSC2(dec, dec->image_buff, count);
        }
        DisableDmac(DMA_CHAN_IPU_TO);
        RemoveDmacHandler(DMA_CHAN_IPU_TO, handler);
    } else {
        intr = DIntr();
        D4_MADR = (unsigned int)picture->base & 0x0FFFFFFF;
        D4_QWC = chunk.qwc;
        D4_CHCR = 0x101;
        if (intr) {
            EIntr();
        }
        chunk.qwc = 0;
        if (count < 1024) {
            _doCSC(dec, dec->image_buff, count);
        } else {
            _doCSC2(dec, dec->image_buff, count);
        }
    }
    cbdata.type = sceMpegCbRestartDMA;
    _sceMpegDispatchMpegCallback(dec->mp, &cbdata);
}
