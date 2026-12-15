// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* BOTH GAMES | engine > drawing > flps2dma.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/sf33rd/AcrSDK/ps2/flps2dma.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "capcom/flps2dma.h"
#include "cri/common_11.h"
#include "capcom/flps2debug.h"
#include "capcom/flps2etc.h"
#include "capcom/foundaps2.h"

#include "cri/eekernel_7.h"
#include "cri/eeregs_4.h"
#include "capcom/libdma_3.h"
#include "capcom/libgraph_4.h"

extern u64 flPs2StoreImageOldIMR;
extern u32 flPs2StoreImageSize;
extern uintptr_t flPs2StoreImageAdrs;

extern __int128 vif1_fifo;
extern u32* dma_chcr_adrs[10];

uintptr_t flPS2DmaAddCntTag(uintptr_t tag, s32 qwc, s32 irq, s32  );

uintptr_t flPS2DmaAddRefTag(uintptr_t tag, s32 qwc, uintptr_t data_adrs, s32 irq, s32  );

uintptr_t flPS2DmaAddRefeTag(uintptr_t tag, s32 qwc, uintptr_t data_adrs, s32 irq, s32  );

uintptr_t flPS2DmaAddEndTag(uintptr_t tag, s32 qwc, s32 irq, s32  );

uintptr_t flPS2VIF1CodeAddDirectHL(uintptr_t tag, s32 qwc);

u32 flPS2VIF1CalcLoadImageSize(u32 size);

u32 flPS2VIF1CalcEndLoadImageSize(s32  );


// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2dma.c flPS2VIF1MakeLoadImage
uintptr_t Dma_BuildLoadImage(uintptr_t buff_ptr, u32 irq, uintptr_t data_ptr, u32 size, s16 dbp, s16 dbw, s16 dpsm,
                                 s16 x, s16 y, s16 w, s16 h) {
    u_long* work_ptr;
    u32 lp0;
    u32 count;
    u32 trans_size;
    s16 wk_h;
    FLPS2LoadImageData* load_image;
    uintptr_t last_tag;

    last_tag = 0;
    count = size / 0x70000;

    if ((size % 0x70000) != 0) {
        count += 1;
    }

    if (count == 1) {
        wk_h = h;
    } else {
        switch (dpsm) {
        case SCE_GS_PSMCT32:
        case SCE_GS_PSMCT24:
            wk_h = 0x70000 / (w * 4);
            break;

        case SCE_GS_PSMCT16:
        case SCE_GS_PSMCT16S:
            wk_h = 0x70000 / (w * 2);
            break;

        case SCE_GS_PSMT8:
            wk_h = 0x70000 / w;
            break;

        case SCE_GS_PSMT4:
            wk_h = 0x70000 / (w >> 1);
            break;
        }
    }

    if (dbw == 0) {
        dbw = 1;
    }

    work_ptr = (u_long*)buff_ptr;

    for (lp0 = 0; lp0 < count; lp0++) {
        switch (dpsm) {
        case SCE_GS_PSMCT32:
        case SCE_GS_PSMCT24:
            trans_size = w * wk_h * 4;
            break;

        case SCE_GS_PSMCT16:
        case SCE_GS_PSMCT16S:
            trans_size = w * wk_h * 2;
            break;

        case SCE_GS_PSMT8:
            trans_size = w * wk_h;
            break;

        case SCE_GS_PSMT4:
            trans_size = (w * wk_h) / 2;
            break;
        }

        load_image = (FLPS2LoadImageData*)work_ptr;
        flPS2DmaAddCntTag((uintptr_t)load_image, 6, 0, 0);
        load_image->dmatag.data.UI32[2] = 0x13000000;
        load_image->dmatag.data.UI32[3] = 0x51000006;

        load_image->giftag.data.UI64[0] = SCE_GIF_SET_TAG(4, 0, 0, 0, SCE_GIF_PACKED, 1);
        load_image->giftag.data.UI64[1] = SCE_GIF_PACKED_AD;

        load_image->bitbltbuf.UI64[0] = SCE_GS_SET_BITBLTBUF(0, 0, 0, dbp, dbw, dpsm);
        load_image->bitbltbuf.UI64[1] = SCE_GS_BITBLTBUF;

        load_image->trxpos.UI64[0] = SCE_GS_SET_TRXPOS(0, 0, x, y, 0);
        load_image->trxpos.UI64[1] = SCE_GS_TRXPOS;

        load_image->trxreg.UI64[0] = SCE_GS_SET_TRXREG(w, wk_h);
        load_image->trxreg.UI64[1] = SCE_GS_TRXREG;

        load_image->trxdir.UI64[0] = SCE_GS_SET_TRXDIR(0);
        load_image->trxdir.UI64[1] = SCE_GS_TRXDIR;

        if (lp0 >= count - 1) {
            load_image->giftag1.data.UI64[0] = SCE_GIF_SET_TAG(size / 16, 1, 0, 0, SCE_GIF_IMAGE, 0);
            load_image->giftag1.data.UI64[1] = 0;
            flPS2DmaAddRefeTag((uintptr_t)load_image + 0x70, size / 16, data_ptr, irq, 0);

            load_image->dmatag1.data.UI32[2] = 0;
            load_image->dmatag1.data.UI32[3] = (size / 16) | 0x51000000;
            last_tag = (uintptr_t)load_image + 0x70;
        } else {
            load_image->giftag1.data.UI64[0] = SCE_GIF_SET_TAG(0xF000, 0, 0, 0, 2, 0);
            load_image->giftag1.data.UI64[1] = 0;
            flPS2DmaAddRefTag((uintptr_t)load_image + 0x70, 0x7000, data_ptr, 0, 0);

            load_image->dmatag1.data.UI32[2] = 0;
            load_image->dmatag1.data.UI32[3] = 0x51000000 | 0x7000;
            work_ptr = (u_long*)load_image + 0x10;
            data_ptr += trans_size;
            y += wk_h;

            if (y + wk_h > h) {
                wk_h = h - y;
            }

            size -= trans_size;
        }
    }

    return last_tag;
}

void flPS2VIF1MakeEndLoadImage(uintptr_t buff_ptr, u32 irq);

void flPS2StoreImageB(uintptr_t load_ptr, u32 size, s16 dbp, s16 dbw, s16 dpsm, s16 x, s16 y, s16 w, s16 h);

s32 IntGsStoreImageHandler();

void flPS2DmaInitControl(FLPS2VIF1Control* dma_ptr, u32 queue_size, void* handler);

s32 flPS2DmaAddQueue2(s32 type, uintptr_t data_adrs, uintptr_t endtag_adrs, FLPS2VIF1Control* dma_ptr);

s32 flPS2DmaInterrupt(s32 ch);

void flPS2DmaSend();

s32 flPS2DmaWait();

s32 flPS2DmaTerminate();
