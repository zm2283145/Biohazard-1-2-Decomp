/* BOTH GAMES | engine > drawing > display.c */
/* Video helpers: clearing the GS's memory, the DMA end tag and the v-blank handler. */
#include "system.h"
#include "libgraph.h"
#include "sce.h"
#include "kernel.h"

extern s32 ps2_v_counter;
#ifdef VERSION_F2_PAL
extern s32 D_0027E578;   /* not 0: leave the sound library's v-blank work out */
#endif

void flPS2_Clear_Mem16_16A(u128 *dst, s32 count);   /* asm: clear 16-byte units */
s32 flPS2ReleaseSystemMemory(s32 handle);
void Gs_ShowFrame(s32 buffer, s32 inInterrupt);
s32 service_adx_vblank(void);

/* flPS2VramFullClear: Capcom's PS2 hardware code, graphics memory full clear.
   Clears all of GS memory (16 strips of 1024x64 32-bit pixels) from a zeroed 256 KiB block.
   Both games. */
void flPS2VramFullClear(void) {
    sceGsLoadImage gp;
    s32 handle;
    void *zero;
    u32 i = 0;

    handle = flPS2GetSystemMemoryHandle(0x40000, 0);
    zero = (void *)flPS2GetSystemBuffAdrs(handle);

    flPS2_Clear_Mem16_16A(zero, 0x4000);
    for (; i < 16; i++) {
        sceGsSetDefLoadImage(&gp, 0, 16, 0, 0, i * 64, 1024, 64);
        FlushCache(0);
        sceGsExecLoadImage(&gp, zero);
        sceGsSyncPath(0, 0);
    }
    flPS2ReleaseSystemMemory(handle);
}

/* flPS2DmaAddEndTag: Capcom's PS2 hardware code, DMA copy add end tag.
   Starts a DMA packet: an "end" tag for qwc quadwords (with an interrupt when irq is 1).
   Both games. */
// src: MH1 0x0016DB90
u32 *flPS2DmaAddEndTag(u32 *tag, s32 qwc, s32 irq, s32 unused) {
    *(u128 *)tag = U128_ZERO;
    tag[0] = qwc + 0x70000000;
    if (irq == 1) {
        tag[0] |= 0x80000000;
    }
    return tag + 4;
}

/* V-blank handler: flips to the finished frame buffer once the frame's wait has passed.
   Both games. */
/* match: typed s32 as the handler type sceGsSyncVCallback takes; it returns no value, as in the original. */
// src: MH1-SYM 0x0018C110
s32 flPS2VSyncCallback(s32 cause) {
    flPs2State.vcount++;
    ps2_v_counter++;
    if (flPs2State.vcount > flPs2State.swapWait && flPs2State.swapRequest == 1) {
        flPs2State.swapRequest = 0;
        flPs2State.swapWait = flPs2State.nextSwapWait;
#ifdef VERSION_F2_PAL
        if (flPs2State.videoMode != 1)
#endif
            flPs2State.dispBuffer ^= 1;
        Gs_ShowFrame(flPs2State.dispBuffer, 0);
    }
#ifdef VERSION_F2_PAL
    if (D_0027E578 == 0)
#endif
        service_adx_vblank();
    SYNC_EI();
}
