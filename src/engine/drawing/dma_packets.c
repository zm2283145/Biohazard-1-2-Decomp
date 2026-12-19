/* BOTH GAMES | engine > drawing > dma_packets.c */
/* Building DMA chain tags and end packets.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/dma_packets.c. */

#include "capcom/common_9.h"
#include "capcom/dma.h"

u128 *flPS2DmaAddEndTag(u128 *tag, s32 qwc, s32 irq, s32 unused);
u128 *flPS2VIF1CodeAddDirectHL(u128 *pos, s32 qwc);

/*
 * Writes a REF tag at tag: qwc quadwords are sent from addr, then the chain
 * goes on after the tag. An addr in scratchpad memory (top nibble 7) gets
 * the SPR bit. irq 1 sets the IRQ bit; unused is ignored. Returns the next
 * quadword.
 * Both games.
 */
// src: MH2 0x00179620
// src: MH1 0x0016DA50
u128 *flPS2DmaAddRefTag(u128 *tag, s32 qwc, u32 addr, s32 irq, s32 unused) {
    u32 *words = (u32 *)tag;
    u32 physAddr = DMA_TAG_ADDR(addr);
    u32 scratchpadBit = 0;

    if (DMA_ADDR_IS_SPR(addr)) {
        scratchpadBit = 0x80000000;
    }
    *tag = 0;
    words[0] = qwc + 0x30000000;
    words[1] = physAddr | scratchpadBit;
    if (irq == 1) {
        words[0] |= 0x80000000;
    }
    return tag + 1;
}

/*
 * Writes a REFE tag at tag: qwc quadwords are sent from addr and the chain
 * ends. An addr in scratchpad memory (top nibble 7) gets the SPR bit.
 * irq 1 sets the IRQ bit; unused is ignored. Returns the next quadword.
 * Both games.
 */
// src: MH2 0x00179680
// src: MH1 0x0016DAB0
u128 *flPS2DmaAddRefeTag(u128 *tag, s32 qwc, u32 addr, s32 irq, s32 unused) {
    u32 *words = (u32 *)tag;
    u32 physAddr = DMA_TAG_ADDR(addr);
    u32 scratchpadBit = 0;

    if (DMA_ADDR_IS_SPR(addr)) {
        scratchpadBit = 0x80000000;
    }
    *tag = 0;
    words[0] = qwc;
    words[1] = physAddr | scratchpadBit;
    if (irq == 1) {
        words[0] |= 0x80000000;
    }
    return tag + 1;
}

/* Dma_BuildTexFlushPacket: Capcom's PS2 hardware code, vector unit input (VIF) 1 make end load image.
   Writes an END tag (3 quadwords follow, irq sets its IRQ bit) and a GIF packet with one A+D write of 0 to TEXFLUSH,
   which flushes the GS's texture cache.
   Both games. */
/* match: the tags are written through the u64 view (`(u128 *)words`), which orders the argument set-up as the
   original. */
// src: MH2 0x00179D20
// src: MH1-SYM 0x0016E150
void Dma_BuildTexFlushPacket(u128 *pkt, s32 irq) {
    u64 *words = (u64 *)pkt;

    flPS2DmaAddEndTag((u128 *)words, 3, irq, 0);
    flPS2VIF1CodeAddDirectHL((u128 *)words + 1, 2);
    words[4] = 0x1000000000008001;
    words[5] = 14;
    words[6] = 0;
    words[7] = 63;
}
