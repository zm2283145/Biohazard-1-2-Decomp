/* BOTH GAMES | engine > drawing > dmaq.c */
/* The DMA queue: packets queued while a frame is built and sent one per DMA-end interrupt while the next is built;
   image read-backs from the GS go through it too. */
#include "system.h"
#include "kernel.h"
#include "sce.h"
#include "ps2mem.h"

extern s32 D_0023BA70;
s32 IntGsStoreImageHandler(s32 cause);

extern u32 adxt;          /* image read-back: destination */
extern u32 gStoreImageQuadwords;          /* image read-back: quadwords */
extern u64 gStoreImageSavedImr;          /* GS IMR saved during a read-back */
extern u32 gDmaChannelChcr[10];      /* each DMA channel's CHCR register address */
extern u128 gVifPath3UnmaskCode;         /* VIF code MSKPATH3 0 */
#define VIF1_STAT 0x10003C00
#define VIF1_FIFO 0x10005000
#define GS_INTC 0
void start_dma_send(void);

/* A queue entry is a DMA address with a kind in its top nibble (flPS2psAddQueue makes kind 4): 2 reads an image back
   from the GS and is never chained to; 1 is a packet that starts with a REFE tag; 0 and 3-5 start with an END tag. */
#define ENTRY_KIND(entry) (((entry) & 0xF0000000) >> 28)
#define ENTRY_READ_BACK 2
/* The id bits of a DMA tag's first word. */
#define DMA_TAG_ID_MASK 0x70000000
#define DMA_TAG_REFE 0
#define DMA_TAG_NEXT 0x20000000
#define DMA_TAG_REF 0x30000000
#define DMA_TAG_END 0x70000000

u32 gDmaChannelChcr[10] = {
    0x10008000, 0x10009000, 0x1000A000, 0x1000B000, 0x1000B400,
    0x1000C000, 0x1000C400, 0x1000C800, 0x1000D000, 0x1000D400,
};

/* flPS2DmaInitControl: Capcom's PS2 hardware code, DMA copy set up control.
   Sets up a two-buffer DMA queue of the given size with its interrupt handler.
   Both games. */
void flPS2DmaInitControl(DmaQueue *q, s32 size, s32 (*handler)(s32)) {
    s32 i;

    q->size = size;
    for (i = 0; i < 2; i++) {
        q->handle[i] = flPS2GetSystemMemoryHandle(size * 4, 1);
        q->count[i] = 0;
        q->wr[i] = 0;
        q->rd[i] = 0;
    }
    q->handlerId = AddDmacHandler(q->channel, handler, 0);
    q->flags = 0;
    EnableDmac(q->channel);
    D_0023BA70 = AddIntcHandler(0, IntGsStoreImageHandler, 0);
}

/* match: built at optimization level 4 while the rest of the file is at level 3 (6 words differ without it). */
#pragma push
#pragma optimization_level 4
/* flPS2DmaAddQueue: Capcom's PS2 hardware code, DMA copy add queue.
   Queues a packet for the frame being built: the entry (a DMA address) goes on the current buffer's list of queue q.
   Returns 0 when it was queued and -1 when the list is full.
   Both games. */
s32 flPS2DmaAddQueue(u32 entry, DmaQueue *q) {
    u32 *list;
    s32 b = flPs2State.bufIndex;

    if (q->count[b] <= q->size - 1) {
        list = (u32 *)flPS2GetSystemBuffAdrs(q->handle[b]);
        q->count[b]++;
        list[q->wr[b]++] = entry;
        if (q->wr[b] == q->size) {
            q->wr[b] = 0;
        }
        q->lastTag = 0;
        q->lastPtr = NULL;
        return 0;
    }
    return -1;
}
#pragma pop

/* Queues a packet, or chains it onto the previous one when that one can be extended: its END tag becomes a NEXT to the
   new packet, or its REFE becomes a REF (which continues after it). Mode 1: the new packet can't be extended itself;
   mode 2: never chain. Returns 0 when it was queued, -1 when the list is full.
   Both games. */
/* match: the original puts the plain queueing first and reaches it again by goto from the chain tests; the (u32 *)
   cast keeps the index operand order. */
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q) {
    s32 b;
    u32 *list;
    u32 *cnt;
    u32 t;
    u32 lastTag;
    u32 *last;

    if (mode != 2) {
        goto try_chain;
    }
add:
    b = flPs2State.bufIndex;
    cnt = (u32 *)q->count + b;
    if (*cnt <= q->size - 1) {
        list = (u32 *)flPS2GetSystemBuffAdrs(q->handle[b]);
        (*cnt)++;
        list[q->wr[b]++] = entry;
        if (q->wr[b] == q->size) {
            q->wr[b] = 0;
        }
        q->lastTag = entry;
        q->lastPtr = tag;
        return 0;
    }
    goto full;
try_chain:
    lastTag = q->lastTag;
    if (lastTag == 0) {
        goto add;
    }
    last = q->lastPtr;
    if (last == NULL) {
        goto add;
    }
    switch (ENTRY_KIND(lastTag)) {
    case 5:
    case 4:
    case 3:
    case 0:
        t = last[0];
        switch (t & DMA_TAG_ID_MASK) {
        case DMA_TAG_END:
            last[0] = (t & 0xFFFF) + DMA_TAG_NEXT;
            last[1] = entry & 0x0FFFFFFF;
            goto chained;
        default:
            goto add;
        }
    case 1:
        t = last[0];
        switch (t & DMA_TAG_ID_MASK) {
        case DMA_TAG_REFE:
            last[0] = (t & 0xFFFF) + DMA_TAG_REF;
            goto chained;
        default:
            goto add;
        }
    case 2:
        break;
    }
    goto add;
chained:
    if (mode == 1) {
        q->lastTag = 0;
        q->lastPtr = NULL;
    } else {
        q->lastTag = entry;
        q->lastPtr = tag;
    }
    return 0;
full:
    q->lastTag = 0;
    q->lastPtr = NULL;
    return -1;
}

/* Sending the queue: on each DMA-end interrupt the next packet of the frame being drawn goes out, until the
   queue is empty. Type 2 entries read an image back from the GS: the GS "finish" interrupt starts that
   transfer (IntGsStoreImageHandler). */

/* GS finish interrupt: start reading the image back.
   Both games. */
s32 IntGsStoreImageHandler(s32 cause) {
    sceDmaChan *chan;

    if (gStoreImageQuadwords != 0) {
        chan = flPs2State.dmaChan[1];
        HW_REG32(VIF1_STAT) = 0x800000;     /* FDR: VIF1 FIFO from GS to memory */
        HW_REG64(GS_BUSDIR) = 1;
        iDisableIntc(GS_INTC);
        chan->chcr.TTE = 1;
        chan->chcr.TIE = 0;
        sceDmaRecvN(chan, (void *)adxt, gStoreImageQuadwords);
        adxt = 0;
        gStoreImageQuadwords = 0;
    }
    SYNC_EI();
    return 0;
}

/* Sends one queued entry down the channel: a packet chain (kinds 0, 1, 3-5) goes as it is; a read-back (kind 2) first
   saves the GS interrupt mask and lets the FINISH interrupt through, then sends its command packet, and
   IntGsStoreImageHandler collects the image. inInterrupt picks the interrupt-safe calls and skips the cache flush.
   Both games. */
/* match: the original inlines the sending switch into flPS2DmaInterrupt and into start_dma_send; q is passed in as the
   caller's pointer, the packet address is recomputed from entry at each use. */
static inline void send_entry(DmaQueue *q, sceDmaChan *chan, u32 entry, s32 inInterrupt) {
    switch (ENTRY_KIND(entry)) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
        chan->chcr.TTE = 1;
        chan->chcr.TIE = 1;
        if (!inInterrupt) {
            FlushCache(0);
        }
        sceDmaSend(chan, (void *)(entry & 0x0FFFFFFF));
        break;
    case 2:
        adxt = ((u32 *)(entry & 0x0FFFFFFF))[0x20];
        gStoreImageQuadwords = ((u32 *)(entry & 0x0FFFFFFF))[0x21];
        HW_REG64(GS_CSR) = 2;               /* clear FINISH */
        gStoreImageSavedImr = HW_REG64(GS_IMR);
        HW_REG64(GS_IMR) = ~(u64)0x200;     /* let FINISH through */
        if (inInterrupt) {
            iEnableIntc(GS_INTC);
        } else {
            EnableIntc(GS_INTC);
        }
        q->flags |= 1;
        chan->chcr.TTE = 0;
        chan->chcr.TIE = 0;
        if (!inInterrupt) {
            FlushCache(0);
        }
        sceDmaSend(chan, (void *)(entry & 0x0FFFFFFF));
        break;
    }
}

/* flPS2DmaInterrupt: Capcom's PS2 hardware code, DMA copy interrupt.
   The DMA-end interrupt of the queue's channel: once the packet just sent has finished, sends the next queued entry.
   match: the handler ends in Sony's ExitHandler() (SYNC_EI), an `__asm__ volatile`: with it MWCC keeps each local
   in one register for the whole function and shares nothing across the call or between blocks, which is how the
   original reads (the queue entry in $s1 from its first read, b * 4 worked out again after the call).
   Both games. */
// src: shaped after Monster Hunter 2's DmaQueue_Handler (mh2-decomp, CC0), src/main/dma_queue.c
s32 flPS2DmaInterrupt(s32 channel) {
    DmaQueue *q = &flPs2VIF1Control;
    u32 chcr;
    u32 entry;
    s32 b;
    u32 *list;

    switch (channel) {
    case 1:
        chcr = HW_REG32(gDmaChannelChcr[q->channel]);
        if (chcr & 0x100) {
            break;                          /* still running */
        }
        if ((chcr & 0xC) == 4) {            /* chain mode: only the tag that asked for an interrupt */
            if (!(chcr & 0x80)) {
                break;
            }
            if (!(chcr & 0x80000000)) {
                break;
            }
        } else if ((chcr & 0xC) != 0 || !(q->flags & 1)) {
            break;
        }
        b = flPs2State.bufIndex ^ 1;
        list = (u32 *)flPS2GetSystemBuffAdrs(q->handle[b]);
        q->count[b]--;
        entry = list[q->rd[b]++];
        if (q->rd[b] == q->size) {
            q->rd[b] = 0;
        }
        switch (ENTRY_KIND(entry)) {
        case ENTRY_READ_BACK:               /* a read-back finished: back to normal */
            q->flags = 0;
            HW_REG32(VIF1_STAT) = 0;
            HW_REG64(GS_BUSDIR) = 0;
            HW_REG64(GS_IMR) = gStoreImageSavedImr;
            *(volatile u128 *)VIF1_FIFO = gVifPath3UnmaskCode;
            break;
        }
        if (q->wr[b] != q->rd[b]) {
            entry = list[q->rd[b]];
            q->current = entry;
            chcr = ENTRY_KIND(entry);
            entry &= 0x0FFFFFFF;
            if (entry != 0) {
                switch (chcr) {
                case 0:
                case 1:
                case 3:
                case 4:
                case 5:
                    flPs2State.dmaChan[q->channel]->chcr.TTE = 1;
                    flPs2State.dmaChan[q->channel]->chcr.TIE = 1;
                    sceDmaSend(flPs2State.dmaChan[q->channel], (void *)entry);
                    break;
                case 2:
                    adxt = ((u32 *)entry)[0x20];
                    gStoreImageQuadwords = ((u32 *)entry)[0x21];
                    HW_REG64(GS_CSR) = 2;               /* clear FINISH */
                    gStoreImageSavedImr = HW_REG64(GS_IMR);
                    HW_REG64(GS_IMR) = ~(u64)0x200;     /* let FINISH through */
                    iEnableIntc(GS_INTC);
                    q->flags |= 1;
                    flPs2State.dmaChan[q->channel]->chcr.TTE = 0;
                    flPs2State.dmaChan[q->channel]->chcr.TIE = 0;
                    sceDmaSend(flPs2State.dmaChan[q->channel], (void *)entry);
                    break;
                }
            }
        }
        break;
    }
    SYNC_EI();
    return 0;
}

/* start_dma_send: start DMA copy send.
   Starts sending the frame just built (the kick), and switches to filling the other buffer.
   Both games. */
void start_dma_send(void) {
    DmaQueue *q = &flPs2VIF1Control;
    s32 b;
    u32 *list;
    u32 entry;
    sceDmaChan *chan;

    q->lastTag = 0;
    q->lastPtr = NULL;
    b = flPs2State.bufIndex;
    flPs2State.bufIndex = b ^ 1;
    if (q->count[b] == 0) {
        return;
    }
    chan = flPs2State.dmaChan[q->channel];
    list = (u32 *)flPS2GetSystemBuffAdrs(q->handle[b]);
    entry = list[q->rd[b]];
    q->current = entry;
    send_entry(q, chan, entry, 0);
}

/* flPS2DmaWait: Capcom's PS2 hardware code, DMA copy wait.
   Wait until the frame being drawn has been sent.
   Both games. */
// src: MH1 0x0016EFD0
s32 flPS2DmaWait(void) {
#ifdef VERSION_F2_PAL
    s32 b = flPs2State.bufIndex ^ 1;

    while (*(volatile u32 *)&flPs2VIF1Control.count[b] != 0) {
    }
#else
    volatile u32 *count = &flPs2VIF1Control.count[flPs2State.bufIndex ^ 1];

    while (*count != 0) {
    }
#endif
    while (sceDmaSync(flPs2State.dmaChan[1], 1, 0) != 0) {
    }
    return 1;
}

#if defined(VERSION_F2) || defined(VERSION_F1_US)
extern s32 D_0024AC1C;
#endif

// src: MH1 0x0016F050
/* flPS2DmaTerminate: Capcom's PS2 hardware code, DMA copy terminate.
   Finishes everything queued: waits for the frame being drawn, then sends and waits for the one being built. Returns 0
   when nothing was queued, else 1. File 2 and the US File 1 also set D_0024AC1C to 2 (what that means is not known).
   Both games. */
s32 flPS2DmaTerminate(void) {
    if (flPs2VIF1Control.count[0] == 0 && flPs2VIF1Control.count[1] == 0) {
        return 0;
    }
    flPS2DmaWait();
    if (flPs2VIF1Control.count[flPs2State.bufIndex] == 0) {
        return 0;
    }
    start_dma_send();
    flPS2DmaWait();
    flPS2SystemTmpBuffFlush();
#if defined(VERSION_F2) || defined(VERSION_F1_US)
    D_0024AC1C = 2;
#endif
    return 1;
}

u128 gVifPath3UnmaskCode = 0x06000000;
