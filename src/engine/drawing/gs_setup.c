/* BOTH GAMES | engine > drawing > gs_setup.c */
/* The GS display set-up (frame and Z buffers, display mode) and showing a frame buffer.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/gs_setup.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define gClearPacket flPs2DrawStart
#define gDispWidth flWidth
#define gDispHeight flHeight
#define VBlankHandler flPS2VSyncCallback
#define DmaTag_End flPS2DmaAddEndTag
#define Dma_WaitIdle flPS2DmaWait
#define gSysWork flPs2State

#include "capcom/common_9.h"
#include "capcom/dma.h"
#include "capcom/syswork.h"
#include "capcom/image.h"
#include "capcom/hw_regs.h"
#include "capcom/prim.h"
#include "capcom/texture.h"
#include "capcom/ee_stdarg.h"
#include "capcom/render_state.h"
#include "capcom/gs_setup.h"
#include "capcom/display.h"
#include "capcom/mem_util.h"
#include "capcom/packet_tim2.h"
#include "capcom/libgraph_3.h"
#include "capcom/libkernl_2.h"

typedef struct ClearPacket {
    u64 dmaTag;                 /* 0x000: an END tag of 19 quadwords (DmaTag_End) */
    u32 vifFlush;               /* 0x008: VIF FLUSHA */
    u32 vifDirect;              /* 0x00C: VIF DIRECTHL of 19 quadwords */
    u64 gifTag;                 /* 0x010: 18 loops, EOP */
    u64 gifRegs;                /* 0x018: GIF_REG_AD */
    GsAd fba;                   /* 0x020: FBA_1 0 */
    GsAd scissor;               /* 0x030: SCISSOR_1: the display */
    GsAd test;                  /* 0x040: TEST_1: 0x30003, depth test off */
    GsAd prim;                  /* 0x050: PRIM: GS_PRIM_SPRITE */
    GsAd rgbaq;                 /* 0x060: RGBAQ: gSysBgColor */
    GsAd xyz[2];                /* 0x070: XYZ2: the two corners */
    GsAd scissor1;              /* 0x090: SCISSOR_1 put back (gGsScissor1) */
    GsAd scissor2;              /* 0x0A0: SCISSOR_2 (gGsScissor2) */
    GsAd test1;                 /* 0x0B0: TEST_1 (gGsTest1) */
    GsAd test2;                 /* 0x0C0: TEST_2 (gGsTest2) */
    GsAd zbuf1;                 /* 0x0D0: ZBUF_1 (gGsZbuf1) */
    GsAd zbuf2;                 /* 0x0E0: ZBUF_2 (gGsZbuf2) */
    GsAd fba1;                  /* 0x0F0: FBA_1 (gGsFba) */
    GsAd fba2;                  /* 0x100: FBA_2 (gGsFba) */
    GsAd pabe;                  /* 0x110: PABE 0 */
    GsAd prmodecont;            /* 0x120: PRMODECONT 1 */
    GsAd dimx;                  /* 0x130: DIMX: the dither matrix */
} ClearPacket;

typedef char ClearPacket_size_check[(sizeof(ClearPacket) == 320) ? 1 : -1];

extern s32 gDispHeight;

extern s32 gDispWidth;

extern Image gFrameImage;

extern ClearPacket gClearPacket;

extern u64 gDrawEnv[2][20];

extern struct SysWork gSysWork;

s32 sceDmaSend(DmaChan *chan, void *tag);

s32 sceDmaSync(DmaChan *chan, s32 mode, s32 timeout);

#pragma optimization_level 4

#define GS_SET_DISPFB(fbp, fbw, psm) ((u64)(fbp) | ((u64)(fbw) << 9) | ((u64)(psm) << 15))

#define GS_SET_DISPLAY(dx, dy, magh, dw, dh) \
    ((u64)(dx) | ((u64)(dy) << 12) | ((u64)(magh) << 23) | ((u64)(dw) << 32) | ((u64)(dh) << 44))

/* Sets the display up for a TV mode, frame mode and pixel depths: resets the GS, takes GS memory for the two frame
 * buffers and the Z buffer, builds the two draw environments and the packet that clears the screen, and installs
 * the VBlank callback. narrow: 512 pixels wide instead of 640.
 * match: built at level 4. The clear packet's stores follow the game's order: the store
 * order decides where the compiler schedules the two stores of 71
 * (GS_REG_TEST_1, also the VBlank callback's argument) and the two
 * stores of 1. gSysWork's fields must be
 * struct members (they are reloaded after the stores through the
 * environment pointer), and `case TV_MODE_NTSC: default:` keeps the default body from
 * reusing the compare constants. */
// src: MH2 0x00180B20
void Gs_SetupDisplay(s32 fbDepth, s32 zDepth, s32 frameMode, s32 tvMode, s32 narrow) {
    s32 frameWidth;
    s32 frameHeight;
    s32 lines;
    u32 size;
    u64 *firstEnv;
    u64 *secondEnv;
    u64 fbw;

    gSysWork.tvMode = tvMode;
    gSysWork.frameMode = frameMode;
    gSysWork.fbDepth = fbDepth;
    gSysWork.zDepth = zDepth;
    gSysWork.dispAdjX = 0;
    gSysWork.dispAdjY = 0;
    if (narrow != 1) {
        gSysWork.magH = 3;
        frameWidth = 640;
    } else {
        gSysWork.magH = 4;
        frameWidth = 512;
    }
    if (frameMode == FRAME_MODE_FIELD) {
        switch (tvMode) {
        case TV_MODE_NTSC:
        default:
            sceGsResetGraph(0, 1, 2, 1);
            frameHeight = 224;
            lines = 448;
            gSysWork.dispX = 636;
            gSysWork.dispY = 50;
            break;
        case TV_MODE_PAL_NTSC_HEIGHT:
            sceGsResetGraph(0, 1, 3, 1);
            frameHeight = 224;
            lines = 448;
            gSysWork.dispX = 656;
            gSysWork.dispY = 98;
            break;
        case TV_MODE_PAL:
            sceGsResetGraph(0, 1, 3, 1);
            frameHeight = 256;
            lines = 512;
            gSysWork.dispX = 656;
            gSysWork.dispY = 72;
            break;
        }
    } else {
        switch (tvMode) {
        case TV_MODE_NTSC:
        default:
            sceGsResetGraph(0, 1, 2, 0);
            gSysWork.dispX = 636;
            frameHeight = 448;
            lines = 448;
            gSysWork.dispY = 50;
            break;
        case TV_MODE_PAL_NTSC_HEIGHT:
            sceGsResetGraph(0, 1, 3, 0);
            gSysWork.dispX = 656;
            frameHeight = 448;
            lines = 448;
            gSysWork.dispY = 98;
            break;
        case TV_MODE_PAL:
            sceGsResetGraph(0, 1, 3, 0);
            gSysWork.dispX = 656;
            frameHeight = 512;
            lines = 512;
            gSysWork.dispY = 72;
            break;
        }
    }
    gSysWork.fbLines = lines;
    gDispWidth = frameWidth;
    gDispHeight = frameHeight;
    gSysWork.fbWidth = frameWidth;
    switch (gSysWork.fbDepth) {
    case 2:
        gSysWork.fbPsm = GS_PSMCT16;
        gSysWork.fbPageW = 64;
        gSysWork.fbPageH = 64;
        break;
    case 3:
        gSysWork.fbPsm = GS_PSMCT24;
        gSysWork.fbPageW = 64;
        gSysWork.fbPageH = 32;
        break;
    default:
    case 4:
        gSysWork.fbPsm = GS_PSMCT32;
        gSysWork.fbPageW = 64;
        gSysWork.fbPageH = 32;
        break;
    }
    size =
        fbDepth * (gSysWork.fbPageH * (((frameHeight + gSysWork.fbPageH - 1) / gSysWork.fbPageH) *
                                       (gSysWork.fbPageW * ((frameWidth + gSysWork.fbPageW - 1) / gSysWork.fbPageW))));
    gSysWork.fbBlock[0] = Vram_AllocBlock(size) & 0xFFFF;
    gSysWork.fbBlock[1] = Vram_AllocBlock(size) & 0xFFFF;
    switch (gSysWork.zDepth) {
    case 2:
        if (gSysWork.fbDepth == 2) {
            gSysWork.zPsm = GS_PSMZ16;
        } else {
            gSysWork.zPsm = GS_PSMZ16S;
        }
        gSysWork.zPageW = 64;
        gSysWork.zPageH = 64;
        gSysWork.zMax = 65535.0f;
        break;
    case 3:
        gSysWork.zPsm = GS_PSMZ24;
        gSysWork.zPageW = 64;
        gSysWork.zPageH = 32;
        gSysWork.zMax = 16777000.0f;
        break;
    default:
    case 4:
        if (gSysWork.fbDepth == 2) {
            gSysWork.fbPsm = GS_PSMCT16S;
        }
        gSysWork.zPsm = GS_PSMZ32;
        gSysWork.zPageW = 64;
        gSysWork.zPageH = 32;
        gSysWork.zMax = 16777000.0f;
        break;
    }
    gSysWork.zBlock =
        Vram_AllocBlock(zDepth * (gSysWork.zPageW * ((frameWidth + gSysWork.zPageW - 1) / gSysWork.zPageW) *
                                  (gSysWork.zPageH * ((frameHeight + gSysWork.zPageH - 1) / gSysWork.zPageH)))) &
        0xFFFF;
    gSysWork.scrollX = 0;
    gSysWork.scrollY = 0;
    gFrameImage.width = frameWidth;
    gSysWork.offsetX = GS_COORD_RANGE / 2 - (frameWidth >> 1);
    gFrameImage.height = frameHeight;
    gSysWork.offsetY = GS_COORD_RANGE / 2 - (frameHeight >> 1);
    gFrameImage.pixels = 0;
    gFrameImage.flags = 0;
    gFrameImage.bpp = gSysWork.fbDepth;
    gFrameImage.pitch = frameWidth * gSysWork.fbDepth;
    switch (gSysWork.fbDepth) {
    case 2:
        IMAGE_RGBA5551(&gFrameImage);
        IMAGE_GS_ORDER_16(&gFrameImage);
        break;
    case 3:
        IMAGE_RGB888(&gFrameImage);
        IMAGE_GS_ORDER_32(&gFrameImage);
        break;
    case 4:
        IMAGE_RGBA8888(&gFrameImage);
        IMAGE_GS_ORDER_32(&gFrameImage);
        break;
    }
    Gs_ResetState();
    gSysWork.curBuf = 0;
    gSysWork.field = 1;
    firstEnv = gDrawEnv[0];
    secondEnv = gDrawEnv[1];
    DmaTag_End((u128 *)firstEnv, 9, 0, 0);
    DmaTag_End((u128 *)secondEnv, 9, 0, 0);
    gDrawEnv[0][2] = 0x1000000000008008;
    gDrawEnv[0][3] = GIF_REG_AD;
    secondEnv[2] = 0x1000000000008008;
    secondEnv[3] = GIF_REG_AD;
    fbw = (u64)(gDispWidth / 64) << 16;
    gDrawEnv[0][6] = gDrawEnv[0][4] =
        ((u64)gSysWork.fbPsm << 24) | ((u64)(gSysWork.fbBlock[1] >> 5) | fbw) | ((u64)1 << 32);
    gDrawEnv[0][5] = GS_REG_FRAME_1;
    gDrawEnv[0][7] = GS_REG_FRAME_2;
    secondEnv[4] = ((u64)gSysWork.fbPsm << 24) | ((u64)(gSysWork.fbBlock[0] >> 5) | fbw) | ((u64)1 << 32);
    secondEnv[6] = ((u64)gSysWork.fbPsm << 24) | ((u64)(gSysWork.fbBlock[0] >> 5) | fbw) | ((u64)1 << 32);
    secondEnv[5] = GS_REG_FRAME_1;
    secondEnv[7] = GS_REG_FRAME_2;
    gDrawEnv[0][9] = GS_REG_ZBUF_1;
    gDrawEnv[0][11] = GS_REG_ZBUF_2;
    gDrawEnv[0][10] = gDrawEnv[0][8] = (u64)(gSysWork.zBlock >> 5) | ((u64)gSysWork.zPsm << 24);
    secondEnv[8] = (u64)(gSysWork.zBlock >> 5) | ((u64)gSysWork.zPsm << 24);
    secondEnv[10] = (u64)(gSysWork.zBlock >> 5) | ((u64)gSysWork.zPsm << 24);
    secondEnv[9] = GS_REG_ZBUF_1;
    secondEnv[11] = GS_REG_ZBUF_2;
    gDrawEnv[0][13] = GS_REG_XYOFFSET_1;
    gDrawEnv[0][15] = GS_REG_XYOFFSET_2;
    gDrawEnv[0][14] = gDrawEnv[0][12] = (u64)(gSysWork.offsetX << 4) | ((u64)(gSysWork.offsetY << 4) << 32);
    secondEnv[12] = (u64)(gSysWork.offsetX << 4) | ((u64)(gSysWork.offsetY << 4) << 32);
    secondEnv[14] = (u64)(gSysWork.offsetX << 4) | ((u64)(gSysWork.offsetY << 4) << 32);
    secondEnv[13] = GS_REG_XYOFFSET_1;
    secondEnv[15] = GS_REG_XYOFFSET_2;
    if (gSysWork.fbDepth == 2) {
        firstEnv[16] = 1;
        secondEnv[16] = 1;
    } else {
        firstEnv[16] = 0;
        secondEnv[16] = 0;
    }
    firstEnv[17] = GS_REG_DTHE;
    secondEnv[17] = GS_REG_DTHE;
    firstEnv[18] = 1;
    secondEnv[18] = 1;
    firstEnv[19] = GS_REG_COLCLAMP;
    secondEnv[19] = GS_REG_COLCLAMP;
    DmaTag_End((u128 *)&gClearPacket, 19, 1, 0);
    gClearPacket.fba.data = 0;
    gClearPacket.vifFlush = VIF_FLUSHA;
    gClearPacket.scissor.data = 0;
    gClearPacket.vifDirect = VIF_DIRECTHL | 19;
    gClearPacket.prim.reg = GS_REG_PRIM;
    gClearPacket.rgbaq.data = 0;
    gClearPacket.xyz[0].data = 0;
    gClearPacket.gifTag = 0x1000000000008012;
    gClearPacket.gifRegs = GIF_REG_AD;
    gClearPacket.fba.reg = GS_REG_FBA_1;
    gClearPacket.fba1.reg = GS_REG_FBA_1;
    gClearPacket.scissor.reg = GS_REG_SCISSOR_1;
    gClearPacket.test.data = 0x30003;
    gClearPacket.scissor1.reg = GS_REG_SCISSOR_1;
    gClearPacket.prim.data = GS_PRIM_SPRITE;
    gClearPacket.test.reg = GS_REG_TEST_1;
    gClearPacket.test1.reg = GS_REG_TEST_1;
    gClearPacket.rgbaq.reg = GS_REG_RGBAQ;
    gClearPacket.xyz[0].reg = GS_REG_XYZ2;
    gClearPacket.scissor2.reg = GS_REG_SCISSOR_2;
    gClearPacket.test2.reg = GS_REG_TEST_2;
    gClearPacket.zbuf1.reg = GS_REG_ZBUF_1;
    gClearPacket.zbuf2.reg = GS_REG_ZBUF_2;
    gClearPacket.fba2.reg = GS_REG_FBA_2;
    gClearPacket.pabe.reg = GS_REG_PABE;
    gClearPacket.prmodecont.data = 1;
    gClearPacket.prmodecont.reg = GS_REG_PRMODECONT;
    gClearPacket.xyz[1].reg = GS_REG_XYZ2;
    gClearPacket.xyz[1].data = 0;
    gClearPacket.dimx.data = 0x6071243571603524;
    gClearPacket.dimx.reg = GS_REG_DIMX;
    gClearPacket.scissor1.data = 0;
    gClearPacket.scissor2.data = 0;
    gClearPacket.test1.data = 0;
    gClearPacket.test2.data = 0;
    gClearPacket.zbuf1.data = 0;
    gClearPacket.zbuf2.data = 0;
    gClearPacket.fba1.data = 0;
    gClearPacket.fba2.data = 0;
    gClearPacket.pabe.data = 0;
    sceGsSyncVCallback(VBlankHandler, 71);
}

#pragma optimization_level reset

/*
 * Shows frame buffer buf (0 or 1): sends its draw environment
 * (gDrawEnv[buf], with the field's drawing offset when the frames are
 * interlaced) and waits for the DMA, then sets the display registers
 * (PMODE, SMODE2, DISPFB, DISPLAY) for it. boot is 0 from the VBlank
 * handler (hence iFlushCache), 1 at boot.
 */
// src: MH2 0x00181670
void Gs_ShowFrame(s32 buf, s32 boot) {
    u64 *env = gDrawEnv[buf];
    s32 displayX;
    s32 displayY;

    if (gSysWork.frameMode != FRAME_MODE_FULL) {
        if (gSysWork.field == 1) {
            env[12] = (u64)(gSysWork.offsetX << 4) | ((u64)(gSysWork.offsetY << 4) << 32);
            env[14] = (u64)(gSysWork.offsetX << 4) | ((u64)(gSysWork.offsetY << 4) << 32);
        } else {
            env[12] = (u64)(gSysWork.offsetX << 4) | ((u64)((gSysWork.offsetY << 4) + 8) << 32);
            env[14] = (u64)(gSysWork.offsetX << 4) | ((u64)((gSysWork.offsetY << 4) + 8) << 32);
        }
    }
    if (boot == 0) {
        iFlushCache(0);
    } else {
        FlushCache(0);
    }
    Dma_WaitIdle();
    sceDmaSend(gDmaChan[2], env);
    while (sceDmaSync(gDmaChan[2], 1, 0) != 0) {
    }
    displayX = gSysWork.dispX + gSysWork.dispAdjX * gSysWork.magH;
    displayY = gSysWork.dispY + gSysWork.dispAdjY;
    if (gSysWork.frameMode == FRAME_MODE_FIELD) {
        HW_WR64(GS_SMODE2, 3);
        HW_WR64(GS_PMODE, 0x66);
        if (buf == 0) {
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(gSysWork.fbBlock[0] >> 5, gDispWidth / 64, gSysWork.fbPsm));
        } else {
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(gSysWork.fbBlock[1] >> 5, gDispWidth / 64, gSysWork.fbPsm));
        }
        HW_WR64(GS_DISPLAY2, GS_SET_DISPLAY(displayX, displayY, gSysWork.magH, 0x9FF, gSysWork.fbLines - 1));
    } else if (gSysWork.oneCircuit == 0) {
        HW_WR64(GS_SMODE2, 1);
        HW_WR64(GS_PMODE, 0x7F27);
        if (buf == 0) {
            HW_WR64(GS_DISPFB1, GS_SET_DISPFB(gSysWork.fbBlock[0] >> 5, gDispWidth / 64, gSysWork.fbPsm));
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(gSysWork.fbBlock[0] >> 5, gDispWidth / 64, gSysWork.fbPsm));
        } else {
            HW_WR64(GS_DISPFB1, GS_SET_DISPFB(gSysWork.fbBlock[1] >> 5, gDispWidth / 64, gSysWork.fbPsm));
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(gSysWork.fbBlock[1] >> 5, gDispWidth / 64, gSysWork.fbPsm));
        }
        HW_WR64(GS_DISPLAY1, GS_SET_DISPLAY(displayX, displayY + 1, gSysWork.magH, 0x9FF, gSysWork.fbLines - 1));
        HW_WR64(GS_DISPLAY2, GS_SET_DISPLAY(displayX, displayY, gSysWork.magH, 0x9FF, gSysWork.fbLines - 1));
    } else {
        HW_WR64(GS_SMODE2, 1);
        HW_WR64(GS_PMODE, 0x66);
        if (buf == 0) {
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(gSysWork.fbBlock[0] >> 5, gDispWidth / 64, gSysWork.fbPsm));
        } else {
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(gSysWork.fbBlock[1] >> 5, gDispWidth / 64, gSysWork.fbPsm));
        }
        HW_WR64(GS_DISPLAY2, GS_SET_DISPLAY(displayX, displayY, gSysWork.magH, 0x9FF, gSysWork.fbLines - 1));
    }
    HW_WR64(GS_EXTWRITE, 0);
}
