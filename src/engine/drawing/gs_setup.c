/* BOTH GAMES | engine > drawing > gs_setup.c */
/* The GS display set-up (frame and Z buffers, display mode) and showing a frame buffer.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/gs_setup.c. */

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
    u64 dmaTag;                 /* 0x000: an END tag of 19 quadwords (flPS2DmaAddEndTag) */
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

extern s32 flHeight;

extern s32 flWidth;

extern Image gFrameImage;

extern ClearPacket flPs2DrawStart;

#ifdef VERSION_F2_PAL   /* its packets also copy the back buffer to the front one, stretched to the PAL lines */
#define DRAW_ENV_WORDS 44
#define ENV_XYOFFSET 36
#else
#define DRAW_ENV_WORDS 20
#define ENV_XYOFFSET 12
#endif
extern u64 gDrawEnv[2][DRAW_ENV_WORDS];

extern struct SysWork flPs2State;

s32 sceDmaSend(DmaChan *chan, void *tag);

s32 sceDmaSync(DmaChan *chan, s32 mode, s32 timeout);

#pragma optimization_level 4

#define GS_SET_DISPFB(fbp, fbw, psm) ((u64)(fbp) | ((u64)(fbw) << 9) | ((u64)(psm) << 15))

#define GS_SET_DISPLAY(dx, dy, magh, dw, dh) \
    ((u64)(dx) | ((u64)(dy) << 12) | ((u64)(magh) << 23) | ((u64)(dw) << 32) | ((u64)(dh) << 44))

/* Gs_SetupDisplay: graphics chip, setup display.
 * Sets the display up for a TV mode, frame mode and pixel depths: resets the GS, takes GS memory for the two frame
 * buffers and the Z buffer, builds the two draw environments and the packet that clears the screen, and installs
 * the VBlank callback. narrow: 512 pixels wide instead of 640.
 * match: built at level 4. The clear packet's stores follow the game's order: the store
 * order decides where the compiler schedules the two stores of 71
 * (GS_REG_TEST_1, also the VBlank callback's argument) and the two
 * stores of 1. flPs2State's fields must be
 * struct members (they are reloaded after the stores through the
 * environment pointer), and `case TV_MODE_NTSC: default:` keeps the default body from
 * reusing the compare constants.
 * Both games. */
// src: MH2 0x00180B20
void Gs_SetupDisplay(s32 fbDepth, s32 zDepth, s32 frameMode, s32 tvMode, s32 narrow) {
    s32 frameWidth;
    s32 frameHeight;
    s32 lines;
#ifndef VERSION_F2_PAL
    u32 size;
#endif
    u64 *firstEnv;
    u64 *secondEnv;
#ifndef VERSION_F2_PAL
    u64 fbw;
#endif

    flPs2State.tvMode = tvMode;
    flPs2State.frameMode = frameMode;
    flPs2State.fbDepth = fbDepth;
    flPs2State.zDepth = zDepth;
    flPs2State.dispAdjX = 0;
    flPs2State.dispAdjY = 0;
    if (narrow != 1) {
        flPs2State.magH = 3;
        frameWidth = 640;
    } else {
        flPs2State.magH = 4;
        frameWidth = 512;
    }
    if (frameMode == FRAME_MODE_FIELD) {
        switch (tvMode) {
        case TV_MODE_NTSC:
        default:
            sceGsResetGraph(0, 1, 2, 1);
            frameHeight = 224;
            lines = 448;
            flPs2State.dispX = 636;
            flPs2State.dispY = 50;
            break;
        case TV_MODE_PAL_NTSC_HEIGHT:
            sceGsResetGraph(0, 1, 3, 1);
            frameHeight = 224;
            lines = 448;
            flPs2State.dispX = 656;
            flPs2State.dispY = 98;
            break;
        case TV_MODE_PAL:
            sceGsResetGraph(0, 1, 3, 1);
            frameHeight = 256;
            lines = 512;
            flPs2State.dispX = 656;
            flPs2State.dispY = 72;
            break;
        }
    } else {
        switch (tvMode) {
        case TV_MODE_NTSC:
        default:
            sceGsResetGraph(0, 1, 2, 0);
            flPs2State.dispX = 636;
            frameHeight = 448;
            lines = 448;
            flPs2State.dispY = 50;
            break;
        case TV_MODE_PAL_NTSC_HEIGHT:
            sceGsResetGraph(0, 1, 3, 0);
#ifdef VERSION_F2_PAL
            frameHeight = 448;
            lines = 512;
            flPs2State.dispX = 656;
            flPs2State.dispY = 72;
#else
            flPs2State.dispX = 656;
            frameHeight = 448;
            lines = 448;
            flPs2State.dispY = 98;
#endif
            break;
        case TV_MODE_PAL:
            sceGsResetGraph(0, 1, 3, 0);
            flPs2State.dispX = 656;
            frameHeight = 512;
            lines = 512;
            flPs2State.dispY = 72;
            break;
        }
    }
#ifdef VERSION_F2_PAL
    flWidth = frameWidth;
    flHeight = frameHeight;
    flPs2State.fbWidth = frameWidth;
    flPs2State.fbLines = lines;
#else
    flPs2State.fbLines = lines;
    flWidth = frameWidth;
    flHeight = frameHeight;
    flPs2State.fbWidth = frameWidth;
#endif
    switch (flPs2State.fbDepth) {
    case 2:
        flPs2State.fbPsm = GS_PSMCT16;
        flPs2State.fbPageW = 64;
        flPs2State.fbPageH = 64;
        break;
    case 3:
        flPs2State.fbPsm = GS_PSMCT24;
        flPs2State.fbPageW = 64;
        flPs2State.fbPageH = 32;
        break;
    default:
    case 4:
        flPs2State.fbPsm = GS_PSMCT32;
        flPs2State.fbPageW = 64;
        flPs2State.fbPageH = 32;
        break;
    }
#ifdef VERSION_F2_PAL
    flPs2State.fbBlock[0] = Vram_AllocBlock(
        fbDepth * (flPs2State.fbPageH * (((lines + flPs2State.fbPageH - 1) / flPs2State.fbPageH) *
                                       (flPs2State.fbPageW *
                                        ((frameWidth + flPs2State.fbPageW - 1) / flPs2State.fbPageW))))) & 0xFFFF;
    flPs2State.fbBlock[1] = Vram_AllocBlock(
        fbDepth * (flPs2State.fbPageH * (((frameHeight + flPs2State.fbPageH - 1) / flPs2State.fbPageH) *
                                       (flPs2State.fbPageW *
                                        ((frameWidth + flPs2State.fbPageW - 1) / flPs2State.fbPageW))))) & 0xFFFF;
#else
    size =
        fbDepth * (flPs2State.fbPageH * (((frameHeight + flPs2State.fbPageH - 1) / flPs2State.fbPageH) *
                                       (flPs2State.fbPageW *
                                        ((frameWidth + flPs2State.fbPageW - 1) / flPs2State.fbPageW))));
    flPs2State.fbBlock[0] = Vram_AllocBlock(size) & 0xFFFF;
    flPs2State.fbBlock[1] = Vram_AllocBlock(size) & 0xFFFF;
#endif
    switch (flPs2State.zDepth) {
    case 2:
        if (flPs2State.fbDepth == 2) {
            flPs2State.zPsm = GS_PSMZ16;
        } else {
            flPs2State.zPsm = GS_PSMZ16S;
        }
        flPs2State.zPageW = 64;
        flPs2State.zPageH = 64;
        flPs2State.zMax = 65535.0f;
        break;
    case 3:
        flPs2State.zPsm = GS_PSMZ24;
        flPs2State.zPageW = 64;
        flPs2State.zPageH = 32;
        flPs2State.zMax = 16777000.0f;
        break;
    default:
    case 4:
        if (flPs2State.fbDepth == 2) {
            flPs2State.fbPsm = GS_PSMCT16S;
        }
        flPs2State.zPsm = GS_PSMZ32;
        flPs2State.zPageW = 64;
        flPs2State.zPageH = 32;
        flPs2State.zMax = 16777000.0f;
        break;
    }
    flPs2State.zBlock =
        Vram_AllocBlock(zDepth * (flPs2State.zPageW * ((frameWidth + flPs2State.zPageW - 1) / flPs2State.zPageW) *
                                  (flPs2State.zPageH * ((frameHeight + flPs2State.zPageH - 1) / flPs2State.zPageH)))) &
        0xFFFF;
    flPs2State.scrollX = 0;
    flPs2State.scrollY = 0;
    gFrameImage.width = frameWidth;
    flPs2State.offsetX = GS_COORD_RANGE / 2 - (frameWidth >> 1);
    gFrameImage.height = frameHeight;
    flPs2State.offsetY = GS_COORD_RANGE / 2 - (frameHeight >> 1);
    gFrameImage.pixels = 0;
    gFrameImage.flags = 0;
    gFrameImage.bpp = flPs2State.fbDepth;
    gFrameImage.pitch = frameWidth * flPs2State.fbDepth;
    switch (flPs2State.fbDepth) {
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
    Gs_InitRenderState();
    flPs2State.curBuf = 0;
    flPs2State.field = 1;
    firstEnv = gDrawEnv[0];
    secondEnv = gDrawEnv[1];
#ifdef VERSION_F2_PAL
    flPS2DmaAddEndTag((u128 *)firstEnv, 21, 0, 0);
    flPS2DmaAddEndTag((u128 *)secondEnv, 21, 0, 0);
    firstEnv[2] = 0x1000000000008014;
    firstEnv[3] = GIF_REG_AD;
    secondEnv[2] = 0x1000000000008014;
    secondEnv[3] = GIF_REG_AD;
    {
        u64 frame = ((u64)flPs2State.fbPsm << 24) |
                    ((u64)(flPs2State.fbBlock[0] >> 5) | ((u64)(flWidth / 64) << 16)) | ((u64)1 << 32);
        u64 clip = ((u64)(frameWidth - 1) << 16) | ((u64)(lines - 1) << 48);

        firstEnv[4] = frame;
        secondEnv[4] = frame;
        firstEnv[5] = GS_REG_FRAME_1;
        secondEnv[5] = GS_REG_FRAME_1;
        firstEnv[6] = clip;
        secondEnv[6] = clip;
        firstEnv[7] = GS_REG_SCISSOR_1;
        secondEnv[7] = GS_REG_SCISSOR_1;
    }
    if (flPs2State.tvMode == TV_MODE_PAL_NTSC_HEIGHT) {
        firstEnv[8] = 0x31001;
        secondEnv[8] = 0x31001;
    } else {
        firstEnv[8] = 0x30001;
        secondEnv[8] = 0x30001;
    }
    firstEnv[9] = GS_REG_TEST_1;
    secondEnv[9] = GS_REG_TEST_1;
    firstEnv[14] = 0;
    secondEnv[14] = 0;
    firstEnv[15] = 8;
    secondEnv[15] = 8;
    firstEnv[10] = (u64)flPs2State.fbBlock[1] | ((u64)(flWidth / 64) << 14) | ((u64)flPs2State.fbPsm << 20) | 0x2A8000000;
    secondEnv[10] = (u64)flPs2State.fbBlock[1] | ((u64)(flWidth / 64) << 14) | ((u64)flPs2State.fbPsm << 20) | 0x2A8000000;
    firstEnv[11] = 6;
    secondEnv[11] = 6;
    firstEnv[12] = 0x60;
    secondEnv[12] = 0x60;
    firstEnv[13] = 0x14;
    secondEnv[13] = 0x14;
    firstEnv[16] = 0x116;
    secondEnv[16] = 0x116;
    firstEnv[17] = GS_REG_PRIM;
    secondEnv[17] = GS_REG_PRIM;
    firstEnv[18] = 0x3F80000080808080;
    secondEnv[18] = 0x3F80000080808080;
    firstEnv[19] = GS_REG_RGBAQ;
    secondEnv[19] = GS_REG_RGBAQ;
    {
        s32 x = flPs2State.offsetX;
        s32 y = flPs2State.offsetY;
        s32 x1 = x + flPs2State.fbWidth;
        s32 y1 = y + flPs2State.fbLines;
        u64 to = (u64)(x1 << 4) | ((u64)(y1 << 4) << 16);
        u64 from = (u64)(x << 4) | ((u64)(y << 4) << 16);

        firstEnv[20] = 0x80008;
        secondEnv[20] = 0x80008;
        firstEnv[21] = 3;
        secondEnv[21] = 3;
        firstEnv[22] = from;
        secondEnv[22] = from;
        firstEnv[23] = GS_REG_XYZ2;
        secondEnv[23] = GS_REG_XYZ2;
        secondEnv[24] = firstEnv[24] = (u64)(flWidth * 16 - 8) | ((u64)(flHeight * 16 - 8) << 16);
        firstEnv[25] = 3;
        secondEnv[25] = 3;
        firstEnv[26] = to;
        secondEnv[26] = to;
    }
    firstEnv[27] = GS_REG_XYZ2;
    secondEnv[27] = GS_REG_XYZ2;
    firstEnv[28] = ((u64)flPs2State.fbPsm << 24) | ((u64)(flPs2State.fbBlock[1] >> 5) | ((u64)(flWidth / 64) << 16)) | ((u64)1 << 32);
    firstEnv[30] = ((u64)flPs2State.fbPsm << 24) | ((u64)(flPs2State.fbBlock[1] >> 5) | ((u64)(flWidth / 64) << 16)) | ((u64)1 << 32);
    firstEnv[29] = GS_REG_FRAME_1;
    firstEnv[31] = GS_REG_FRAME_2;
    secondEnv[28] = ((u64)flPs2State.fbPsm << 24) | ((u64)(flPs2State.fbBlock[0] >> 5) | ((u64)(flWidth / 64) << 16)) | ((u64)1 << 32);
    secondEnv[30] = ((u64)flPs2State.fbPsm << 24) | ((u64)(flPs2State.fbBlock[0] >> 5) | ((u64)(flWidth / 64) << 16)) | ((u64)1 << 32);
    secondEnv[29] = GS_REG_FRAME_1;
    secondEnv[31] = GS_REG_FRAME_2;
    firstEnv[32] = (u64)(flPs2State.zBlock >> 5) | ((u64)flPs2State.zPsm << 24);
    firstEnv[34] = (u64)(flPs2State.zBlock >> 5) | ((u64)flPs2State.zPsm << 24);
    firstEnv[33] = GS_REG_ZBUF_1;
    firstEnv[35] = GS_REG_ZBUF_2;
    secondEnv[32] = (u64)(flPs2State.zBlock >> 5) | ((u64)flPs2State.zPsm << 24);
    secondEnv[34] = (u64)(flPs2State.zBlock >> 5) | ((u64)flPs2State.zPsm << 24);
    secondEnv[33] = GS_REG_ZBUF_1;
    secondEnv[35] = GS_REG_ZBUF_2;
    firstEnv[36] = (u64)(flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 32);
    firstEnv[38] = (u64)(flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 32);
    firstEnv[37] = GS_REG_XYOFFSET_1;
    firstEnv[39] = GS_REG_XYOFFSET_2;
    secondEnv[36] = (u64)(flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 32);
    secondEnv[38] = (u64)(flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 32);
    secondEnv[37] = GS_REG_XYOFFSET_1;
    secondEnv[39] = GS_REG_XYOFFSET_2;
#else
    flPS2DmaAddEndTag((u128 *)firstEnv, 9, 0, 0);
    flPS2DmaAddEndTag((u128 *)secondEnv, 9, 0, 0);
    gDrawEnv[0][2] = 0x1000000000008008;
    gDrawEnv[0][3] = GIF_REG_AD;
    secondEnv[2] = 0x1000000000008008;
    secondEnv[3] = GIF_REG_AD;
    fbw = (u64)(flWidth / 64) << 16;
    gDrawEnv[0][6] = gDrawEnv[0][4] =
        ((u64)flPs2State.fbPsm << 24) | ((u64)(flPs2State.fbBlock[1] >> 5) | fbw) | ((u64)1 << 32);
    gDrawEnv[0][5] = GS_REG_FRAME_1;
    gDrawEnv[0][7] = GS_REG_FRAME_2;
    secondEnv[4] = ((u64)flPs2State.fbPsm << 24) | ((u64)(flPs2State.fbBlock[0] >> 5) | fbw) | ((u64)1 << 32);
    secondEnv[6] = ((u64)flPs2State.fbPsm << 24) | ((u64)(flPs2State.fbBlock[0] >> 5) | fbw) | ((u64)1 << 32);
    secondEnv[5] = GS_REG_FRAME_1;
    secondEnv[7] = GS_REG_FRAME_2;
    gDrawEnv[0][9] = GS_REG_ZBUF_1;
    gDrawEnv[0][11] = GS_REG_ZBUF_2;
    gDrawEnv[0][10] = gDrawEnv[0][8] = (u64)(flPs2State.zBlock >> 5) | ((u64)flPs2State.zPsm << 24);
    secondEnv[8] = (u64)(flPs2State.zBlock >> 5) | ((u64)flPs2State.zPsm << 24);
    secondEnv[10] = (u64)(flPs2State.zBlock >> 5) | ((u64)flPs2State.zPsm << 24);
    secondEnv[9] = GS_REG_ZBUF_1;
    secondEnv[11] = GS_REG_ZBUF_2;
    gDrawEnv[0][13] = GS_REG_XYOFFSET_1;
    gDrawEnv[0][15] = GS_REG_XYOFFSET_2;
    gDrawEnv[0][14] = gDrawEnv[0][12] = (u64)(flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 32);
    secondEnv[12] = (u64)(flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 32);
    secondEnv[14] = (u64)(flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 32);
    secondEnv[13] = GS_REG_XYOFFSET_1;
    secondEnv[15] = GS_REG_XYOFFSET_2;
#endif
    if (flPs2State.fbDepth == 2) {
        firstEnv[DRAW_ENV_WORDS - 4] = 1;
        secondEnv[DRAW_ENV_WORDS - 4] = 1;
    } else {
        firstEnv[DRAW_ENV_WORDS - 4] = 0;
        secondEnv[DRAW_ENV_WORDS - 4] = 0;
    }
    firstEnv[DRAW_ENV_WORDS - 3] = GS_REG_DTHE;
    secondEnv[DRAW_ENV_WORDS - 3] = GS_REG_DTHE;
    firstEnv[DRAW_ENV_WORDS - 2] = 1;
    secondEnv[DRAW_ENV_WORDS - 2] = 1;
    firstEnv[DRAW_ENV_WORDS - 1] = GS_REG_COLCLAMP;
    secondEnv[DRAW_ENV_WORDS - 1] = GS_REG_COLCLAMP;
    flPS2DmaAddEndTag((u128 *)&flPs2DrawStart, 19, 1, 0);
    flPs2DrawStart.fba.data = 0;
    flPs2DrawStart.vifFlush = VIF_FLUSHA;
    flPs2DrawStart.scissor.data = 0;
    flPs2DrawStart.vifDirect = VIF_DIRECTHL | 19;
    flPs2DrawStart.prim.reg = GS_REG_PRIM;
    flPs2DrawStart.rgbaq.data = 0;
    flPs2DrawStart.xyz[0].data = 0;
    flPs2DrawStart.gifTag = 0x1000000000008012;
    flPs2DrawStart.gifRegs = GIF_REG_AD;
    flPs2DrawStart.fba.reg = GS_REG_FBA_1;
    flPs2DrawStart.fba1.reg = GS_REG_FBA_1;
    flPs2DrawStart.scissor.reg = GS_REG_SCISSOR_1;
    flPs2DrawStart.test.data = 0x30003;
    flPs2DrawStart.scissor1.reg = GS_REG_SCISSOR_1;
    flPs2DrawStart.prim.data = GS_PRIM_SPRITE;
    flPs2DrawStart.test.reg = GS_REG_TEST_1;
    flPs2DrawStart.test1.reg = GS_REG_TEST_1;
    flPs2DrawStart.rgbaq.reg = GS_REG_RGBAQ;
    flPs2DrawStart.xyz[0].reg = GS_REG_XYZ2;
    flPs2DrawStart.scissor2.reg = GS_REG_SCISSOR_2;
    flPs2DrawStart.test2.reg = GS_REG_TEST_2;
    flPs2DrawStart.zbuf1.reg = GS_REG_ZBUF_1;
    flPs2DrawStart.zbuf2.reg = GS_REG_ZBUF_2;
    flPs2DrawStart.fba2.reg = GS_REG_FBA_2;
    flPs2DrawStart.pabe.reg = GS_REG_PABE;
    flPs2DrawStart.prmodecont.data = 1;
    flPs2DrawStart.prmodecont.reg = GS_REG_PRMODECONT;
    flPs2DrawStart.xyz[1].reg = GS_REG_XYZ2;
    flPs2DrawStart.xyz[1].data = 0;
    flPs2DrawStart.dimx.data = 0x6071243571603524;
    flPs2DrawStart.dimx.reg = GS_REG_DIMX;
    flPs2DrawStart.scissor1.data = 0;
    flPs2DrawStart.scissor2.data = 0;
    flPs2DrawStart.test1.data = 0;
    flPs2DrawStart.test2.data = 0;
    flPs2DrawStart.zbuf1.data = 0;
    flPs2DrawStart.zbuf2.data = 0;
    flPs2DrawStart.fba1.data = 0;
    flPs2DrawStart.fba2.data = 0;
    flPs2DrawStart.pabe.data = 0;
    sceGsSyncVCallback(flPS2VSyncCallback, 71);
}

#pragma optimization_level reset

/*
 * Gs_ShowFrame: graphics chip, show frame.
 * Shows frame buffer buf (0 or 1): sends its draw environment
 * (gDrawEnv[buf], with the field's drawing offset when the frames are
 * interlaced) and waits for the DMA, then sets the display registers
 * (PMODE, SMODE2, DISPFB, DISPLAY) for it. boot is 0 from the VBlank
 * handler (hence iFlushCache), 1 at boot.
 * Both games.
 */
// src: MH2 0x00181670
void Gs_ShowFrame(s32 buf, s32 boot) {
    u64 *env = gDrawEnv[buf];
    s32 displayX;
    s32 displayY;

    if (flPs2State.frameMode != FRAME_MODE_FULL) {
        if (flPs2State.field == 1) {
            env[ENV_XYOFFSET] = (u64)(flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 32);
            env[ENV_XYOFFSET + 2] = (u64)(flPs2State.offsetX << 4) | ((u64)(flPs2State.offsetY << 4) << 32);
        } else {
            env[ENV_XYOFFSET] = (u64)(flPs2State.offsetX << 4) | ((u64)((flPs2State.offsetY << 4) + 8) << 32);
            env[ENV_XYOFFSET + 2] = (u64)(flPs2State.offsetX << 4) | ((u64)((flPs2State.offsetY << 4) + 8) << 32);
        }
    }
    if (boot == 0) {
        iFlushCache(0);
    } else {
        FlushCache(0);
    }
    flPS2DmaWait();
    sceDmaSend(gDmaChan[2], env);
    while (sceDmaSync(gDmaChan[2], 1, 0) != 0) {
    }
    displayX = flPs2State.dispX + flPs2State.dispAdjX * flPs2State.magH;
    displayY = flPs2State.dispY + flPs2State.dispAdjY;
    if (flPs2State.frameMode == FRAME_MODE_FIELD) {
        HW_WR64(GS_SMODE2, 3);
        HW_WR64(GS_PMODE, 0x66);
        if (buf == 0) {
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(flPs2State.fbBlock[0] >> 5, flWidth / 64, flPs2State.fbPsm));
        } else {
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(flPs2State.fbBlock[1] >> 5, flWidth / 64, flPs2State.fbPsm));
        }
        HW_WR64(GS_DISPLAY2, GS_SET_DISPLAY(displayX, displayY, flPs2State.magH, 0x9FF, flPs2State.fbLines - 1));
#ifdef VERSION_F2_PAL
    } else if (flPs2State.oneCircuit == 0 && flPs2State.tvMode != TV_MODE_PAL_NTSC_HEIGHT) {
#else
    } else if (flPs2State.oneCircuit == 0) {
#endif
        HW_WR64(GS_SMODE2, 1);
        HW_WR64(GS_PMODE, 0x7F27);
        if (buf == 0) {
            HW_WR64(GS_DISPFB1, GS_SET_DISPFB(flPs2State.fbBlock[0] >> 5, flWidth / 64, flPs2State.fbPsm));
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(flPs2State.fbBlock[0] >> 5, flWidth / 64, flPs2State.fbPsm));
        } else {
            HW_WR64(GS_DISPFB1, GS_SET_DISPFB(flPs2State.fbBlock[1] >> 5, flWidth / 64, flPs2State.fbPsm));
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(flPs2State.fbBlock[1] >> 5, flWidth / 64, flPs2State.fbPsm));
        }
        HW_WR64(GS_DISPLAY1, GS_SET_DISPLAY(displayX, displayY + 1, flPs2State.magH, 0x9FF, flPs2State.fbLines - 1));
        HW_WR64(GS_DISPLAY2, GS_SET_DISPLAY(displayX, displayY, flPs2State.magH, 0x9FF, flPs2State.fbLines - 1));
    } else {
        HW_WR64(GS_SMODE2, 1);
        HW_WR64(GS_PMODE, 0x66);
        if (buf == 0) {
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(flPs2State.fbBlock[0] >> 5, flWidth / 64, flPs2State.fbPsm));
        } else {
            HW_WR64(GS_DISPFB2, GS_SET_DISPFB(flPs2State.fbBlock[1] >> 5, flWidth / 64, flPs2State.fbPsm));
        }
        HW_WR64(GS_DISPLAY2, GS_SET_DISPLAY(displayX, displayY, flPs2State.magH, 0x9FF, flPs2State.fbLines - 1));
    }
    HW_WR64(GS_EXTWRITE, 0);
}
