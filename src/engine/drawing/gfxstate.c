/* BOTH GAMES | engine > drawing > gfxstate.c */
/* The renderer's state: Render_ApplyState(cmd, arg) sets one piece of it and the function after it reads it back.
   arg is a
   value, a float's bits or a pointer, depending on cmd. cmd is an RS_* number from capcom/render_state.h; the numbers
   it has no name for (0-3, 8-11, 18-21, 93, 98, 101-104 and a few more) set bits of flSystemRenderState and are
   written as numbers here. Matrices live in the scratchpad (0x70003700-0x70003FFF). SetFilterMode, at the end,
   is from Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/font/fs1_01.c. */
#include "common.h"
#include "ps2mem.h"
#include "system.h"
#include "model.h"
#include "vu0.h"
#include "options.h"
#include "scene.h"
#include "capcom/render_state.h"


extern u32 flSystemRenderState;      /* render flags */
extern u32 flSystemRenderOperation;      /* GS state flags */
extern u32 flTextureStage;      /* cmd 4-7: four values */
extern u32 gMipmapK;
extern u32 gMipmapL;
extern u32 gAlphaReference;
extern u32 gFadeColour;      /* colour (cmd 0x67) */
extern u32 gAmbientColour;      /* colour (cmd 0x0E) */
extern u32 flFogColor;
extern f32 flFogEnd;
extern f32 flFogStart;
extern u32 D_0023BAA8;
extern Material gRsMaterials[32];
extern Light flLIGHT[3];   /* the lights (cmd 0x5A-0x5C) */
extern f32 flPS2ATTENUATION1[3];
extern f32 flPS2FadeColor[4];
extern f32 flPS2Ambient[4];
extern u8 flPS2VIEWPROJ[], gProjViewportMatrix[], flACRVIEWPORT[];

s32 flReloadTexture();
s32 Gs_SendTexRegisters(u32 v);
s32 flPS2SendRenderState_ALPHA(u32 flags, u32 context);
s32 flPS2SendRenderState_FOGCOL(u32 v);
void Render_SetClearColour(u32 v);
s32 flPS2SendRenderState_TEST(u32 flags, u32 context);
s32 Gs_QueueTexFilter(s32 flags, s32 ctx);
s32 flPS2SendRenderState_ZBUF(u32 flags, u32 context);

#define SPR_MATRIX 0x70003700   /* 32 matrices */

s32 Render_GetClearColour(s32 cmd);
s32 Render_GetState(u8 cmd);

#ifdef VERSION_F2
u32 filter_mode_265[2] = {
    0x00010000U, 0x00000000U,
};
#else
unsigned int filter_mode_265[2] = {
    0x00010000U, 0x00000000U,
};
#endif

/* Applies render state command cmd with value arg to the renderer's state and draw packets.
   Both games. */
s32 Render_ApplyState(u8 cmd, u32 arg) {
    s32 n;
    s32 i;
    u32 v;
    u32 a;

    if (cmd >= 0x1A && cmd < 0x3A) {
        if (arg != 0) {
            i = cmd - 0x1A;
            ((Mat44 *)PS2_SPR(SPR_MATRIX))[i] = *(Mat44 *)arg;
        }
        return 1;
    }
    if (cmd >= 0x3A && cmd < 0x5A) {
        i = cmd - 0x3A;
        gRsMaterials[i] = *(Material *)arg;
        return 1;
    }
    if (cmd >= 0x5A && cmd < 0x5D) {
        n = cmd - 0x5A;
        flLIGHT[n] = *(Light *)arg;
        flvecNormalize(&flLIGHT[n].w[13]);  /* the direction, at +0x34 */
        flLIGHT[n].w[4] = 0;                /* clears the floats at +0x10 and +0x20 */
        flLIGHT[n].w[8] = 0;
        flPS2ATTENUATION1[n] = 1.0f / flLIGHT[n].w[20];  /* +0x50: the reach */
        return 1;
    }
    switch (cmd) {
    case 0x00:
        flSystemRenderState &= ~0x60;
        flSystemRenderState |= arg;
        break;
    case 0x03:
        break;
    case 0x01:
        flSystemRenderState &= ~0xF00;
        switch (arg) {
        case 0x200:
            flSystemRenderState |= 0x200;
            break;
        case 0x100:
            flSystemRenderState |= 0x100;
            break;
        case 0x300:
            flSystemRenderState |= 0x300;
            break;
        case 0x400:
            flSystemRenderState |= 0x400;
            break;
        case 0x500:
            flSystemRenderState |= 0x500;
            break;
        case 0x600:
            flSystemRenderState |= 0x600;
            break;
        case 0x700:
            flSystemRenderState |= 0x700;
            break;
        case 0x800:
            flSystemRenderState |= 0x800;
            break;
        case 0:
            break;
        }
        break;
    case 0x02:
        flSystemRenderState &= ~0x1C;
        if (arg == 0) {
            break;
        }
        switch (arg) {
        case 0x04:
        case 0x08:
        case 0x0C:
        case 0x10:
        case 0x14:
        case 0x18:
            flSystemRenderState |= arg;
            break;
        }
        break;
    case RS_TEXTURE:
    case RS_TEXTURE_1:
    case RS_TEXTURE_2:
    case RS_TEXTURE_3:
        v = arg;
        if (cmd == 4) {
            flReloadTexture(1, &v);
            Gs_SendTexRegisters(v);
            D_0023BAA8 = v;
        }
        i = cmd - 4;
        (&flTextureStage)[i] = v;
        break;
    case 0x08:
    case 0x09:
    case 0x0A:
    case 0x0B:
        break;
    case RS_SCISSOR:
        flSystemRenderState &= ~0x80;
        if (arg == 1) {
            flSystemRenderState |= 0x80;
        }
        break;
    case RS_BLEND_OP:
        if ((flSystemRenderOperation & RF_BLEND_OP_MASK) != arg) {
            flSystemRenderOperation &= ~RF_BLEND_OP_MASK;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ALPHA(flSystemRenderOperation, 0);
        }
        break;
    case RS_BLEND:
        if ((flSystemRenderOperation & RF_BLEND_MASK) != arg) {
            flSystemRenderOperation &= ~RF_BLEND_MASK;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ALPHA(flSystemRenderOperation, 0);
        }
        break;
    case RS_BLEND_ON:
        if ((flSystemRenderOperation & RF_BLEND_ON) != arg) {
            flSystemRenderOperation &= ~RF_BLEND_ON;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ALPHA(flSystemRenderOperation, 0);
        }
        break;
    case RS_COLOR:
        gAmbientColour = arg;
        a = *(volatile u32 *)&gAmbientColour;
        flPS2Ambient[0] = ((a >> 16) & 0xFF) / 255.0f;
        flPS2Ambient[1] = ((a >> 8) & 0xFF) / 255.0f;
        flPS2Ambient[2] = (a & 0xFF) / 255.0f;
        a = (a >> 24) & 0xFF;
        if (a == 0xFF) {
            flPS2Ambient[3] = 128.0f;
        } else if (a != 0) {
            a >>= 1;
            if (a == 0) {
                a = 1;
            }
            flPS2Ambient[3] = a;
        } else {
            flPS2Ambient[3] = 0.0f;
        }
        break;
    case RS_FOG_COLOR:
        if (flFogColor != arg) {
            flFogColor = arg;
            flPS2SendRenderState_FOGCOL(arg);
        }
        break;
    case RS_FOG_NEAR:
        flFogStart = *(f32 *)&arg;
        break;
    case RS_FOG_FAR:
        flFogEnd = *(f32 *)&arg;
        break;
    case 0x12:
        flSystemRenderState &= ~0x18000;
        if (arg == 0x8000) {
            flSystemRenderState |= 0x8000;
        }
        break;
    case 0x13:
        break;
    case RS_BG_COLOR:
        Render_SetClearColour(arg);
        break;
    case 0x15:
        flSystemRenderState &= ~3;
        if (arg != 0 && arg == 2) {
            flSystemRenderState |= 2;
        }
        break;
    case RS_VIEW_MTX:
        *(Mat44 *)PS2_SPR(0x70003F40) = *(Mat44 *)arg;
        break;
    case RS_PROJ_MTX:
        *(Mat44 *)PS2_SPR(0x70003F00) = *(Mat44 *)arg;
        flmatMul(flPS2VIEWPROJ, PS2_SPR(0x70003F00), PS2_SPR(0x70003F80));
        flmatMul(gProjViewportMatrix, PS2_SPR(0x70003F00), flACRVIEWPORT);
        break;
    case RS_ORTHO:
        flmatrMakeViewport(0x22, ((s32 *)arg)[0], ((s32 *)arg)[1], ((s32 *)arg)[2], ((s32 *)arg)[3], ((f32 *)arg)[4],
                      ((f32 *)arg)[5]);
        break;
    case RS_UV_MTX:
        *(Mat44 *)PS2_SPR(0x70003FC0) = *(Mat44 *)arg;
        break;
    case 0x5D:
        flSystemRenderState &= 0xFFFFFF;
        flSystemRenderState |= arg;
        break;
    case RS_ALPHA_TEST:
        switch (arg) {
        case 2:
            arg = RF_ATEST(2);
            break;
        case 5:
            arg = RF_ATEST(5);
            break;
        case 4:
            arg = RF_ATEST(4);
            break;
        case 6:
            arg = RF_ATEST(6);
            break;
        case 0:
            arg = 0;
            break;
        case 7:
            arg = RF_ATEST_MASK;
            break;
        case 1:
            arg = RF_ATEST(1);
            break;
        case 3:
            arg = RF_ATEST(3);
            break;
        }
        if ((flSystemRenderOperation & RF_ATEST_MASK) != arg) {
            flSystemRenderOperation &= ~RF_ATEST_MASK;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_TEST(flSystemRenderOperation, 0);
        }
        break;
    case RS_ALPHA_REF:
        if (arg != gAlphaReference) {
            gAlphaReference = arg;
            flPS2SendRenderState_TEST(flSystemRenderOperation, 0);
        }
        break;
    case 0x62:
        flSystemRenderState &= ~0x4000;
        if (arg != 0) {
            flSystemRenderState |= 0x4000;
        }
        break;
    case RS_TEX_FILTER:
        flSystemRenderOperation &= ~RF_TEX_NEAREST;
        if (arg == RF_TEX_NEAREST) {
            flSystemRenderOperation |= RF_TEX_NEAREST;
        }
        Gs_QueueTexFilter(flSystemRenderOperation, 0);
        break;
    case RS_TEX_CLAMP:
        flSystemRenderOperation &= ~RF_TEX_CLAMP_MASK;
        if (arg != 0 && arg == RF_TEX_CLAMP) {
            flSystemRenderOperation |= RF_TEX_CLAMP;
        }
        break;
    case 0x65:
        break;
    case 0x66:
        flSystemRenderState &= ~0x20000;
        if (arg == 1) {
            flSystemRenderState |= 0x20000;
        }
        break;
    case RS_COLOR2:
        gFadeColour = arg;
        flPS2FadeColor[0] = ((arg >> 16) & 0xFF) / 255.0f;
        flPS2FadeColor[1] = ((arg >> 8) & 0xFF) / 255.0f;
        flPS2FadeColor[2] = (arg & 0xFF) / 255.0f;
        flPS2FadeColor[3] = ((arg >> 24) & 0xFF) / 255.0f;
        break;
    case 0x68:
        break;
    case RS_TEX_LOD_L:
        gMipmapL = arg;
        break;
    case RS_TEX_LOD_K:
        gMipmapK = arg;
        break;
    case RS_MIPMAP:
        if ((flSystemRenderOperation & RF_MIPMAP_MASK) != arg) {
            flSystemRenderOperation &= ~RF_MIPMAP_MASK;
            flSystemRenderOperation |= arg;
        }
        break;
    case RS_ZWRITE:
        arg = (arg == 1) ? RF_ZWRITE : 0;
        if ((flSystemRenderOperation & RF_ZWRITE) != arg) {
            flSystemRenderOperation &= ~RF_ZWRITE;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ZBUF(flSystemRenderOperation, 0);
        }
        break;
    case RS_ZTEST:
        switch (arg) {
        case 0:
            arg = 0;
            break;
        case 7:
            arg = RF_ZTEST_MASK;
            break;
        case 1:
            arg = RF_ZTEST(1);
            break;
        case 3:
            arg = RF_ZTEST(3);
            break;
        case 2:
        case 4:
        case 5:
        case 6:
            break;
        }
        if ((flSystemRenderOperation & RF_ZTEST_MASK) != arg) {
            flSystemRenderOperation &= ~RF_ZTEST_MASK;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_TEST(flSystemRenderOperation, 0);
        }
        break;
    }
    return 1;
}

/* Reads back a piece of the renderer's state (the commands of Render_ApplyState).
   match: the order of the cases and of the defaults, here and in the two inner switches, sets the compare
   chains.
   Both games. */
s32 Render_GetState(u8 cmd) {
    s32 r = 0;

    switch (cmd) {
    default:
        return 0;
    case 0x00:
    case 0x03:
        break;
    case 0x01:
        return flSystemRenderState & 0xF00;
    case 0x02:
        return flSystemRenderState & 0x1C;
    case RS_TEXTURE:
    case RS_TEXTURE_1:
    case RS_TEXTURE_2:
    case RS_TEXTURE_3:
        return (&flTextureStage)[(s32)(cmd - 4)];
    case 0x08:
    case 0x09:
    case 0x0A:
    case 0x0B:
        break;
    case RS_SCISSOR:
        if ((flSystemRenderState & 0x80) == 0x80) {
            r = 1;
        }
        break;
    case RS_BLEND_OP:
        return flSystemRenderOperation & 0xC00;
    case RS_COLOR:
        return gAmbientColour;
    case RS_FOG_COLOR:
        return flFogColor;
    case RS_FOG_NEAR:
    case RS_FOG_FAR:
        break;
    case 0x12:
        if ((flSystemRenderState & 0x18000) == 0x8000) {
            r = 1;
        }
        break;
    case 0x13:
        break;
    case RS_BG_COLOR:
        return Render_GetClearColour(0x14);
    case 0x15:
        r = flSystemRenderState & 3;
        if (r == 0) {
            return 0;
        }
        if (r == 2) {
            return 2;
        }
        break;
    case RS_LIGHT(0):
    case RS_LIGHT(1):
    case RS_LIGHT(2):
        return (s32)&flLIGHT[cmd - 0x5A];
    case 0x5D:
        return flSystemRenderState & 0xFF000000;
    case RS_BLEND:
        return (u8)flSystemRenderOperation;
    case RS_ALPHA_TEST:
        switch (flSystemRenderOperation & RF_ATEST_MASK) {
        case 0:
            break;
        default:
            return 0;
        case RF_ATEST(1):
            return 1;
        case RF_ATEST(2):
            return 2;
        case RF_ATEST(3):
            return 3;
        case RF_ATEST(4):
            return 4;
        case RF_ATEST(5):
            return 5;
        case RF_ATEST(6):
            return 6;
        case RF_ATEST_MASK:
            r = 7;
            break;
        }
        break;
    case RS_ALPHA_REF:
        return gAlphaReference;
    case RS_BLEND_ON:
        if ((flSystemRenderOperation & 0x01000000) == 0x01000000) {
            r = 1;
        }
        break;
    case 0x62:
        if ((flSystemRenderState & 0x4000) == 0x4000) {
            r = 1;
        }
        break;
    case RS_TEX_FILTER:
        return flSystemRenderOperation & 0x10000;
    case RS_TEX_CLAMP:
        return flSystemRenderOperation & RF_TEX_CLAMP_MASK;
    case 0x65:
        break;
    case 0x66:
        if ((flSystemRenderState & 0x20000) == 0x20000) {
            r = 1;
        }
        break;
    case 0x68:
        break;
    case 0x69:
        return gMipmapL;
    case 0x6A:
        return gMipmapK;
    case 0x6B:
        return flSystemRenderOperation & RF_MIPMAP_MASK;
    case 0x6C:
        if ((flSystemRenderOperation & 0x8000) == 0x8000) {
            r = 1;
        }
        break;
    case 0x6D:
        switch (flSystemRenderOperation & RF_ZTEST_MASK) {
        case 0:
            break;
        case 0x1000:
            return 1;
        case 0x2000:
            return 2;
        case 0x3000:
            return 3;
        case 0x4000:
            return 4;
        case 0x5000:
            return 5;
        case 0x6000:
            return 6;
        case 0x7000:
            r = 7;
            break;
        }
        break;
    }
    return r;
}

/* Sets the colour the frame is cleared to (0xAARRGGBB).
   Both games. */
void Render_SetClearColour(u32 v) {
    flPs2State.clearColor = v;
}

/* Returns the screen clear colour. It ignores its argument (the state reader passes the command number).
   Both games. */
s32 Render_GetClearColour(s32 cmd) {
    return flPs2State.clearColor;
}

/* One quadword of a GIF packet. */
typedef union {
    u64 ud[2];
    u32 uw[4];
} PktQw;

extern s32 flHeight;      /* screen height */
extern s32 flWidth;       /* screen width */

u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);

#define GS_SCISSOR(x0, x1, y0, y1) \
    ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))

/* The head of a packet of `n` quadwords of GS register writes: the DMA tag, the VIF codes (FLUSHA,
   DIRECT) and the GIF tag (packed, A+D). */
/* PAL File 2 has a later version of this library, which moves the pointer past the head. GS_AD is where the register
   writes begin. */
#ifdef VERSION_F2_PAL
#define GS_AD_PACKET_HEAD(p, n)                                     \
    (p)->ud[0] = ((n) + 0x70000000) | 0x80000000;                   \
    (p)->uw[2] = 0x13000000;                                        \
    (p)->uw[3] = (n) | 0x50000000;                                  \
    (p)++;                                                          \
    (p)->ud[0] = (u64)((n) - 1) | 0x8000 | ((u64)0x10000000 << 32); \
    (p)->ud[1] = 0xE;                                               \
    (p)++
#define GS_AD 0
#else
#define GS_AD_PACKET_HEAD(p, n)                                       \
    (p)[0].ud[0] = ((n) + 0x70000000) | 0x80000000;                   \
    (p)[0].uw[2] = 0x13000000;                                        \
    (p)[0].uw[3] = (n) | 0x50000000;                                  \
    (p)[1].ud[0] = (u64)((n) - 1) | 0x8000 | ((u64)0x10000000 << 32); \
    (p)[1].ud[1] = 0xE
#define GS_AD 2
#endif

/* match: this one function was built at optimization level 4 (the order of each OR in the value) */
#pragma push
#pragma optimization_level 4
// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_SCISSOR
/* flPS2SendRenderState_SCISSOR: Capcom's PS2 hardware code, send render state scissor.
   Clips drawing to the rectangle (context 0 or 1, 2 for both).
   Both games. */
s32 flPS2SendRenderState_SCISSOR(s32 dx, s32 dy, s32 dw, s32 dh, u32 context) {
    s32 dx2;
    s32 dy2;
    u32 qwc;
    u32 keep;
    PktQw *p;

    if (dx < 0) {
        dx = 0;
    }
    if (dx + dw > flWidth) {
        dw = flWidth - dx;
    }
    dx2 = dx + dw - 1;
    if (dy < 0) {
        dy = 0;
    }
    if (dy + dh > flHeight) {
        dh = flHeight - dy;
    }
    dy2 = dy + dh - 1;
    if (context != 2) {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
        qwc = 2;
    } else {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x40, 0x10);
        qwc = 3;
    }
    keep = (u32)p;
    GS_AD_PACKET_HEAD(p, qwc);
    switch (context) {
    case 0:
        flPs2State.scissor1Rect[0] = dx;
        flPs2State.scissor1Rect[1] = dy;
        flPs2State.scissor1Rect[2] = dx2;
        flPs2State.scissor1Rect[3] = dy2;
        flPs2State.scissor1 = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[1] = 0x40;
        break;
    case 1:
        flPs2State.scissor2Rect[0] = dx;
        flPs2State.scissor2Rect[1] = dy;
        flPs2State.scissor2Rect[2] = dx2;
        flPs2State.scissor2Rect[3] = dy2;
        flPs2State.scissor2 = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[1] = 0x41;
        break;
    case 2:
        flPs2State.scissor1Rect[0] = dx;
        flPs2State.scissor1Rect[1] = dy;
        flPs2State.scissor1Rect[2] = dx2;
        flPs2State.scissor1Rect[3] = dy2;
        flPs2State.scissor1 = GS_SCISSOR(dx, dx2, dy, dy2);
        flPs2State.scissor2Rect[0] = dx;
        flPs2State.scissor2Rect[1] = dy;
        flPs2State.scissor2Rect[2] = dx2;
        flPs2State.scissor2Rect[3] = dy2;
        flPs2State.scissor2 = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD].ud[1] = 0x40;
        p[GS_AD + 1].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[GS_AD + 1].ud[1] = 0x41;
        break;
    }
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}
#pragma pop

// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_ZBUF
/* Depth writes on or off (flag 0x8000).
   Both games. */
s32 flPS2SendRenderState_ZBUF(u32 state, u32 context) {
    u32 qwc;
    u32 keep;
    s32 zmsk;
    u64 zbuf;
    PktQw *p;

    zmsk = (state & 0x8000) != 0x8000;
    zbuf = (u64)(s32)(flPs2State.zbp >> 5) | (u64)((s64)flPs2State.zPsm << 24) | ((u64)zmsk << 32);
    if (context != 2) {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
        qwc = 2;
    } else {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x40, 0x10);
        qwc = 3;
    }
    keep = (u32)p;
    GS_AD_PACKET_HEAD(p, qwc);
    switch (context) {
    case 0:
        p[GS_AD].ud[0] = flPs2State.zbuf[0] = zbuf;
        p[GS_AD].ud[1] = 0x4E;
        break;
    case 1:
        p[GS_AD].ud[0] = flPs2State.zbuf[1] = zbuf;
        p[GS_AD].ud[1] = 0x4F;
        break;
    case 2:
        p[GS_AD].ud[0] = flPs2State.zbuf[1] = flPs2State.zbuf[0] = zbuf;
        p[GS_AD].ud[1] = 0x4E;
        p[GS_AD + 1].ud[0] = zbuf;
        p[GS_AD + 1].ud[1] = 0x4F;
        break;
    }
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}

// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_TEST
/* flPS2SendRenderState_TEST: Capcom's PS2 hardware code, send render state test.
   The alpha and depth test, from the flags RF_ATEST_MASK (alpha function) and RF_ZTEST_MASK (depth function) and the
   alpha reference.
   Both games. */
s32 flPS2SendRenderState_TEST(u32 state, u32 context) {
    u32 qwc;
    u32 keep;
    s32 atst;
    s32 aref;
    s32 ztst;
    u64 test;
    PktQw *p;

    aref = gAlphaReference;
    if (aref == 0xFF) {
        aref = 0x80;
    } else if (aref != 0) {
        aref = aref >> 1;
        if (aref == 0) {
            aref = 1;
        }
    }
    switch (state & RF_ATEST_MASK) {
    case 0x0:
        atst = 0;
        break;
    case RF_ATEST_MASK:
        atst = 1;
        break;
    case 0x80000:
        atst = 2;
        break;
    case RF_ATEST(3):
        atst = 3;
        break;
    case RF_ATEST(2):
        atst = 4;
        break;
    case RF_ATEST(6):
        atst = 5;
        break;
    case RF_ATEST(4):
        atst = 6;
        break;
    case RF_ATEST(5):
        atst = 7;
        break;
    }
    switch (state & RF_ZTEST_MASK) {
    case 0x1000:
        ztst = 3;
        break;
    case 0x3000:
        ztst = 2;
        break;
    case 0x7000:
        ztst = 1;
        break;
    case 0x0:
        ztst = 0;
        break;
    case 0x2000:
    case 0x5000:
    case 0x4000:
    case 0x6000:
        ztst = 1;
        break;
    }
    /* TEST: ATE 1, ATST, AREF, ZTE 1, ZTST */
    test = (u64)((s64)aref << 4) | ((u64)((s64)atst << 1) | 1) | 0x10000 | (u64)((s64)ztst << 17);
    if (context != 2) {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
        qwc = 2;
    } else {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x40, 0x10);
        qwc = 3;
    }
    keep = (u32)p;
    GS_AD_PACKET_HEAD(p, qwc);
    switch (context) {
    case 0:
        p[GS_AD].ud[0] = flPs2State.test[0] = test;
        p[GS_AD].ud[1] = 0x47;
        break;
    case 1:
        p[GS_AD].ud[0] = flPs2State.test[1] = test;
        p[GS_AD].ud[1] = 0x48;
        break;
    case 2:
        p[GS_AD].ud[0] = flPs2State.test[1] = flPs2State.test[0] = test;
        p[GS_AD].ud[1] = 0x47;
        p[GS_AD + 1].ud[0] = test;
        p[GS_AD + 1].ud[1] = 0x48;
        break;
    }
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}

#define GS_ALPHA(a, b, c, d, fix) \
    ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | ((u64)(d) << 6) | ((u64)(fix) << 32))

// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_ALPHA
/* flPS2SendRenderState_ALPHA: Capcom's PS2 hardware code, send render state alpha.
   The blend equation from flags 0xC00 (operation), 0xF0 (destination) and 0xF (source); without
   flag 0x1000000, blending is off. Returns 0 for a combination there is no equation for.
   Both games. */
s32 flPS2SendRenderState_ALPHA(u32 state, u32 context) {
    u32 qwc;
    u32 keep;
    u64 alpha;
    PktQw *p;
    u32 blend_ope;

    if (context != 2) {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
        qwc = 2;
    } else {
        p = (PktQw *)flPS2GetSystemTmpBuff(0x40, 0x10);
        qwc = 3;
    }
    keep = (u32)p;
    GS_AD_PACKET_HEAD(p, qwc);
    blend_ope = state & 0xC00;

    if (blend_ope == 0) {
        switch (state & 0xF) {
        case 0x1:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(0, 2, 2, 1, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(0, 2, 2, 2, 128);
                break;
            case 0x20:
                alpha = GS_ALPHA(1, 2, 0, 0, 0);
                break;
            case 0x30:
                alpha = GS_ALPHA(2, 1, 0, 0, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(1, 2, 1, 0, 0);
                break;
            case 0x50:
                alpha = GS_ALPHA(2, 1, 1, 0, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x0:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(2, 2, 2, 1, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(2, 2, 2, 2, 128);
                break;
            case 0x20:
                alpha = GS_ALPHA(1, 2, 0, 2, 0);
                break;
            case 0x30:
                alpha = GS_ALPHA(2, 1, 0, 1, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(1, 2, 1, 2, 0);
                break;
            case 0x50:
                alpha = GS_ALPHA(2, 1, 1, 1, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x2:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(0, 2, 0, 1, 0);
                break;
            case 0x0:
                alpha = GS_ALPHA(0, 2, 0, 2, 0);
                break;
            case 0x30:
                alpha = GS_ALPHA(0, 1, 0, 1, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x3:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 0, 0, 0, 0);
                break;
            case 0x20:
                alpha = GS_ALPHA(1, 0, 0, 0, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x4:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(0, 2, 1, 1, 0);
                break;
            case 0x0:
                alpha = GS_ALPHA(0, 2, 1, 2, 0);
                break;
            case 0x50:
                alpha = GS_ALPHA(0, 1, 1, 1, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x5:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 0, 1, 0, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(1, 0, 1, 0, 0);
                break;
            default:
                return 0;
            }
            break;
        default:
            return 0;
        }
    } else if (blend_ope == 0x400) {
        switch (state & 0xF) {
        case 0x1:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(0, 9, 8, 0, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(2, 10, 2, 0, 128);
                break;
            default:
                return 0;
            }
            break;
        case 0x0:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(2, 9, 8, 0, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(2, 10, 8, 0, 128);
                break;
            case 0x20:
                alpha = GS_ALPHA(2, 1, 0, 2, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(2, 1, 1, 2, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x2:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(0, 2, 0, 2, 0);
                break;
            case 0x20:
                alpha = GS_ALPHA(0, 1, 0, 2, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x3:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 0, 0, 0, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x4:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(0, 2, 1, 2, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(0, 1, 1, 2, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x5:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 1, 1, 1, 0);
                break;
            default:
                return 0;
            }
            break;
        default:
            return 0;
        }
    } else if (blend_ope == 0x800) {
        switch (state & 0xF) {
        case 0x1:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(1, 0, 2, 2, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(2, 0, 2, 2, 128);
                break;
            default:
                return 0;
            }
            break;
        case 0x0:
            switch (state & 0xF0) {
            case 0x10:
                alpha = GS_ALPHA(1, 2, 2, 2, 128);
                break;
            case 0x0:
                alpha = GS_ALPHA(2, 2, 2, 2, 128);
                break;
            case 0x20:
                alpha = GS_ALPHA(1, 2, 0, 2, 0);
                break;
            case 0x30:
                alpha = GS_ALPHA(2, 1, 0, 1, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(1, 2, 1, 2, 0);
                break;
            case 0x50:
                alpha = GS_ALPHA(2, 1, 1, 1, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x2:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 0, 0, 2, 0);
                break;
            case 0x20:
                alpha = GS_ALPHA(1, 0, 0, 2, 0);
                break;
            default:
                return 0;
            }
            break;
        case 0x4:
            switch (state & 0xF0) {
            case 0x0:
                alpha = GS_ALPHA(2, 0, 1, 2, 0);
                break;
            case 0x40:
                alpha = GS_ALPHA(1, 0, 1, 2, 0);
                break;
            default:
                return 0;
            }
            break;
        default:
            return 0;
        }
    }

    if (!(state & 0x01000000)) {
        alpha = GS_ALPHA(0, 2, 2, 2, 128);
    }

    switch (context) {
    case 0:
        p[GS_AD].ud[0] = alpha;
        p[GS_AD].ud[1] = 0x42;
        break;
    case 1:
        p[GS_AD].ud[0] = alpha;
        p[GS_AD].ud[1] = 0x43;
        break;
    case 2:
        p[GS_AD].ud[0] = alpha;
        p[GS_AD].ud[1] = 0x42;
        p[GS_AD + 1].ud[0] = alpha;
        p[GS_AD + 1].ud[1] = 0x43;
        break;
    }
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}

// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_FOGCOL
/* Sends the fog colour (0xRRGGBB).
   Both games. */
s32 flPS2SendRenderState_FOGCOL(u32 fogcol) {
    PktQw *p;
#ifdef VERSION_F2_PAL
    u32 keep;

    p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
    keep = (u32)p;
    p->ud[0] = (2 + 0x70000000) | 0x80000000;
    p->uw[2] = 0x13000000;
    p->uw[3] = 2 | 0x51000000;
    p++;
    p->ud[0] = (u64)1 | 0x8000 | ((u64)0x10000000 << 32);
    p->ud[1] = 0xE;
    p++;
    p->ud[0] = (u64)((fogcol >> 16) & 0xFF) | ((u64)((fogcol >> 8) & 0xFF) << 8) | ((u64)(fogcol & 0xFF) << 16);
    p->ud[1] = 0x3D;
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
#else

    p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
    p[0].ud[0] = (2 + 0x70000000) | 0x80000000;
    p[0].uw[2] = 0x13000000;
    p[0].uw[3] = 2 | 0x51000000;
    p[1].ud[0] = (u64)1 | 0x8000 | ((u64)0x10000000 << 32);
    p[1].ud[1] = 0xE;
    p[GS_AD].ud[0] = (u64)((fogcol >> 16) & 0xFF) | ((u64)((fogcol >> 8) & 0xFF) << 8) | ((u64)(fogcol & 0xFF) << 16);
    p[GS_AD].ud[1] = 0x3D;
    DmaQueue_AddChain(0, (u32)p & 0x0FFFFFFF, (u32 *)p, &flPs2VIF1Control);
#endif
    return 1;
}

extern u32 filter_mode_265[2];
void flSetRenderState(int, u32);

/* Sets the texture filter mode (an index into filter_mode_265), applying it only when it changes.
   Both games. */
// src: MH1 0x00161500
void SetFilterMode(int mode) {
    if (gOptions.filter != mode) {
        gOptions.filter = mode;
        flSetRenderState(RS_TEX_FILTER, filter_mode_265[mode]);
    }
}
