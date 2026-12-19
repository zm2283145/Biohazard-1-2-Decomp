// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | engine > pictures and textures > packet_tim2_p.c */
/* The frame's packet buffer allocator: Packet_Alloc hands out aligned memory from the temporary buffer that
   texture.c and the other packet builders write their DMA packets into.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/packet_tim2.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Packet_Alloc flPS2GetSystemTmpBuff
#define Dma_WaitIdle flPS2DmaWait

#include "capcom/common_9.h"
#include "capcom/texture.h"
#include "capcom/dma.h"
#include "capcom/pad_2.h"
#include "capcom/syswork.h"
#include "capcom/packet_tim2.h"
#include "capcom/mem_util.h"
#include "capcom/tim2_file.h"

extern u8 *gPacketBuf;

extern u8 *gPacketEnd;

extern u8 *gPacketCur;

/*
 * Returns size bytes of the frame's packet buffer at the next multiple
 * of align (a power of two). When the buffer has no room, waits for the
 * DMA to finish and takes the bytes from the buffer's start.
 * Both games.
 */
// src: MH2 0x001801A0
// src: MH1-SYM 0x0016F990
void *Packet_Alloc(u32 size, s32 align) {
    u8 *cur = gPacketCur;
    u8 *block;
    u8 *end;

    /* match: an empty check that align is a power of two; without it the compiler gives the values other
       registers */
    if (align == 0 || (align & (align - 1)) != 0) {
    }
    block = (u8 *)(~(align - 1) & (u32)(cur + align - 1));
    end = block + size;
    if (gPacketEnd < end) {
        Dma_WaitIdle();
        block = gPacketBuf;
        end = block + size;
    }
    gPacketCur = end;
    return block;
}
