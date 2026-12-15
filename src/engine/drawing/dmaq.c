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
extern u32 D_0023BA04;          /* image read-back: quadwords */
extern u64 D_0023BA08;          /* GS IMR saved during a read-back */
extern u32 D_00212370[10];      /* each DMA channel's CHCR register address */
extern u128 D_00212360;         /* VIF code MSKPATH3 0 */
#define VIF1_STAT 0x10003C00
#define VIF1_FIFO 0x10005000
#define GS_INTC 0
void start_dma_send(void);

/* Sets up a two-buffer DMA queue of the given size with its interrupt handler. */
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

/* Queue a packet for the frame being built. */
#pragma push
#pragma optimization_level 4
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

/* Queue a packet, or chain it onto the previous one when that one can be extended: an END tag becomes a NEXT
   to the new packet, a REFE becomes a REF. mode 1: the packet can't be extended itself; mode 2: never chain. */
/* match: the original puts the plain queueing first and reaches it again by goto from the chain tests; the (u32 *) cast keeps the index operand order. */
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
    switch ((lastTag & 0xF0000000) >> 28) {
    case 5:
    case 4:
    case 3:
    case 0:
        t = last[0];
        switch (t & 0x70000000) {
        case 0x70000000:
            last[0] = (t & 0xFFFF) + 0x20000000;
            last[1] = entry & 0x0FFFFFFF;
            goto chained;
        default:
            goto add;
        }
    case 1:
        t = last[0];
        switch (t & 0x70000000) {
        case 0:
            last[0] = (t & 0xFFFF) + 0x30000000;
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

/* GS finish interrupt: start reading the image back. */
s32 IntGsStoreImageHandler(s32 cause) {
    sceDmaChan *chan;

    if (D_0023BA04 != 0) {
        chan = flPs2State.dmaChan[1];
        HW_REG32(VIF1_STAT) = 0x800000;     /* FDR: VIF1 FIFO from GS to memory */
        HW_REG64(GS_BUSDIR) = 1;
        iDisableIntc(GS_INTC);
        chan->chcr.TTE = 1;
        chan->chcr.TIE = 0;
        sceDmaRecvN(chan, (void *)adxt, D_0023BA04);
        adxt = 0;
        D_0023BA04 = 0;
    }
    SYNC_EI();
    return 0;
}

/* DMA-end interrupt of the queue's channel, and the kick. */
/* match: the original inlines the sending switch into flPS2DmaInterrupt and into start_dma_send; q is passed in as the caller's pointer, the packet address is recomputed from entry at each use. */
static inline void send_entry(DmaQueue *q, sceDmaChan *chan, u32 entry, s32 inInterrupt) {

    switch ((entry & 0xF0000000) >> 28) {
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
        D_0023BA04 = ((u32 *)(entry & 0x0FFFFFFF))[0x21];
        HW_REG64(GS_CSR) = 2;               /* clear FINISH */
        D_0023BA08 = HW_REG64(GS_IMR);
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

#ifdef NON_MATCHING   /* about 110 words off: the interrupt handler's inlined send is not written like the original yet */
/* Handles the DMA channel's interrupt and starts the next queued list. */
s32 flPS2DmaInterrupt(s32 channel) {
    DmaQueue *q = &flPs2VIF1Control;
    u32 chcr;
    s32 b;
    u32 *list;
    u32 entry;

    if (channel == 1) {
        chcr = HW_REG32(D_00212370[q->channel]);
        if (chcr & 0x100) {
            goto done;                      /* still running */
        }
        if ((chcr & 0xC) == 4) {            /* chain mode: only the tag that asked for an interrupt */
            if (!(chcr & 0x80) || !(chcr & 0x80000000)) {
                goto done;
            }
        } else if ((chcr & 0xC) != 0 || !(q->flags & 1)) {
            goto done;
        }
        b = flPs2State.bufIndex ^ 1;
        list = (u32 *)flPS2GetSystemBuffAdrs(q->handle[b]);
        q->count[b]--;
        entry = list[q->rd[b]++];
        if (q->rd[b] == q->size) {
            q->rd[b] = 0;
        }
        if ((entry >> 28) == 2) {           /* a read-back finished: back to normal */
            q->flags = 0;
            HW_REG32(VIF1_STAT) = 0;
            HW_REG64(GS_BUSDIR) = 0;
            HW_REG64(GS_IMR) = D_0023BA08;
            *(volatile u128 *)VIF1_FIFO = D_00212360;
        }
        if (q->wr[b] != q->rd[b]) {
            entry = list[q->rd[b]];
            q->current = entry;
            if ((entry & 0x0FFFFFFF) != 0) {
                send_entry(q, flPs2State.dmaChan[q->channel], entry, 1);
            }
        }
    }
done:
    SYNC_EI();
    return 0;
}

#endif

/* Start sending the frame just built (and switch to filling the other buffer). */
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

/* Wait until the frame being drawn has been sent. */
// src: MH1 0x0016EFD0
s32 flPS2DmaWait(void) {
    volatile u32 *count = &flPs2VIF1Control.count[flPs2State.bufIndex ^ 1];

    while (*count != 0) {
    }
    while (sceDmaSync(flPs2State.dmaChan[1], 1, 0) != 0) {
    }
    return 1;
}

/* Finish everything queued: wait for the frame being drawn, then send and wait for the one being built. */
// src: MH1 0x0016F050
#ifdef VERSION_F2
extern s32 D_0024AC1C;
#endif

/* Waits for the queued DMA lists of the current frame to finish; returns 0 when none were queued. */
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
#ifdef VERSION_F2
    D_0024AC1C = 2;
#endif
    return 1;
}
