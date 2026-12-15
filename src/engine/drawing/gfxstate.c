/* BOTH GAMES | engine > drawing > gfxstate.c */
/* The renderer's state: func_00195970(cmd, arg) sets one piece of it. arg is a value, a float's bits
   or a pointer, depending on cmd. Matrices live in the scratchpad (0x70003700-0x70003FFF). */
#include "common.h"
#include "ps2mem.h"
#include "system.h"
#include "model.h"
#include "vu0.h"

typedef struct {
    u8 unk0[0x10];
    s32 unk10;      /* 0x10 */
    u8 unk14[0x20 - 0x14];
    s32 unk20;      /* 0x20 */
    u8 unk24[0x34 - 0x24];
    u8 unk34[0x50 - 0x34];
    f32 unk50;      /* 0x50 */
    u8 unk54[0x68 - 0x54];
} Fog;              /* 0x68 */

extern u32 flSystemRenderState;      /* render flags */
extern u32 flSystemRenderOperation;      /* GS state flags */
extern u32 flTextureStage;      /* cmd 4-7: four values */
extern u32 D_0023BA58;
extern u32 D_0023BA5C;
extern u32 D_0023BA74;
extern u32 D_0023BA78;      /* colour (cmd 0x67) */
extern u32 D_0023BA7C;      /* colour (cmd 0x0E) */
extern u32 flFogColor;
extern f32 flFogEnd;
extern f32 flFogStart;
extern u32 D_0023BAA8;
extern Material gRsMaterials[32];
extern Fog flLIGHT[3];   /* the lights (cmd 0x5A-0x5C) */
extern f32 flPS2ATTENUATION1[3];
extern f32 flPS2FadeColor[4];
extern f32 flPS2Ambient[4];
extern u8 flPS2VIEWPROJ[], D_002771E0[], flACRVIEWPORT[];

void admit_texture_palette_residency(s32 mode, u32 *v);
s32 flPS2SendTextureRegister(u32 v);
s32 flPS2SendRenderState_ALPHA(u32 flags, u32 context);
s32 flPS2SendRenderState_FOGCOL(u32 v);
void set_clear_color(u32 v);
s32 flPS2SendRenderState_TEST(u32 flags, u32 context);
s32 flPS2SendRenderState_TEX1(u32 flags, u32 context);
s32 flPS2SendRenderState_ZBUF(u32 flags, u32 context);

#define SPR_MATRIX 0x70003700   /* 32 matrices */

s32 get_screen_clear_colour(s32 cmd);
s32 func_001966F0(u8 cmd);

/* Applies render state command cmd with value arg to the renderer's state and draw packets. */
s32 func_00195970(u8 cmd, u32 arg) {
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
        flLIGHT[n] = *(Fog *)arg;
        flvecNormalize(flLIGHT[n].unk34);
        flLIGHT[n].unk10 = 0;
        flLIGHT[n].unk20 = 0;
        flPS2ATTENUATION1[n] = 1.0f / flLIGHT[n].unk50;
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
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07:
        v = arg;
        if (cmd == 4) {
            admit_texture_palette_residency(1, &v);
            flPS2SendTextureRegister(v);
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
    case 0x0C:
        flSystemRenderState &= ~0x80;
        if (arg == 1) {
            flSystemRenderState |= 0x80;
        }
        break;
    case 0x0D:
        if ((flSystemRenderOperation & 0xC00) != arg) {
            flSystemRenderOperation &= ~0xC00;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ALPHA(flSystemRenderOperation, 0);
        }
        break;
    case 0x5E:
        if ((flSystemRenderOperation & 0xFF) != arg) {
            flSystemRenderOperation &= ~0xFF;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ALPHA(flSystemRenderOperation, 0);
        }
        break;
    case 0x61:
        if ((flSystemRenderOperation & 0x1000000) != arg) {
            flSystemRenderOperation &= ~0x1000000;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ALPHA(flSystemRenderOperation, 0);
        }
        break;
    case 0x0E:
        D_0023BA7C = arg;
        a = *(volatile u32 *)&D_0023BA7C;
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
    case 0x0F:
        if (flFogColor != arg) {
            flFogColor = arg;
            flPS2SendRenderState_FOGCOL(arg);
        }
        break;
    case 0x10:
        flFogStart = *(f32 *)&arg;
        break;
    case 0x11:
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
    case 0x14:
        set_clear_color(arg);
        break;
    case 0x15:
        flSystemRenderState &= ~3;
        if (arg != 0 && arg == 2) {
            flSystemRenderState |= 2;
        }
        break;
    case 0x16:
        *(Mat44 *)PS2_SPR(0x70003F40) = *(Mat44 *)arg;
        break;
    case 0x17:
        *(Mat44 *)PS2_SPR(0x70003F00) = *(Mat44 *)arg;
        flmatMul(flPS2VIEWPROJ, PS2_SPR(0x70003F00), PS2_SPR(0x70003F80));
        flmatMul(D_002771E0, PS2_SPR(0x70003F00), flACRVIEWPORT);
        break;
    case 0x18:
        flmatrMakeViewport(0x22, ((s32 *)arg)[0], ((s32 *)arg)[1], ((s32 *)arg)[2], ((s32 *)arg)[3], ((f32 *)arg)[4],
                      ((f32 *)arg)[5]);
        break;
    case 0x19:
        *(Mat44 *)PS2_SPR(0x70003FC0) = *(Mat44 *)arg;
        break;
    case 0x5D:
        flSystemRenderState &= 0xFFFFFF;
        flSystemRenderState |= arg;
        break;
    case 0x5F:
        switch (arg) {
        case 2:
            arg = 0x100000;
            break;
        case 5:
            arg = 0x280000;
            break;
        case 4:
            arg = 0x200000;
            break;
        case 6:
            arg = 0x300000;
            break;
        case 0:
            arg = 0;
            break;
        case 7:
            arg = 0x380000;
            break;
        case 1:
            arg = 0x80000;
            break;
        case 3:
            arg = 0x180000;
            break;
        }
        if ((flSystemRenderOperation & 0x380000) != arg) {
            flSystemRenderOperation &= ~0x380000;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_TEST(flSystemRenderOperation, 0);
        }
        break;
    case 0x60:
        if (arg != D_0023BA74) {
            D_0023BA74 = arg;
            flPS2SendRenderState_TEST(flSystemRenderOperation, 0);
        }
        break;
    case 0x62:
        flSystemRenderState &= ~0x4000;
        if (arg != 0) {
            flSystemRenderState |= 0x4000;
        }
        break;
    case 0x63:
        flSystemRenderOperation &= ~0x10000;
        if (arg == 0x10000) {
            flSystemRenderOperation |= 0x10000;
        }
        flPS2SendRenderState_TEX1(flSystemRenderOperation, 0);
        break;
    case 0x64:
        flSystemRenderOperation &= ~0x60000;
        if (arg != 0 && arg == 0x20000) {
            flSystemRenderOperation |= 0x20000;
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
    case 0x67:
        D_0023BA78 = arg;
        flPS2FadeColor[0] = ((arg >> 16) & 0xFF) / 255.0f;
        flPS2FadeColor[1] = ((arg >> 8) & 0xFF) / 255.0f;
        flPS2FadeColor[2] = (arg & 0xFF) / 255.0f;
        flPS2FadeColor[3] = ((arg >> 24) & 0xFF) / 255.0f;
        break;
    case 0x68:
        break;
    case 0x69:
        D_0023BA5C = arg;
        break;
    case 0x6A:
        D_0023BA58 = arg;
        break;
    case 0x6B:
        if ((flSystemRenderOperation & 0xC00000) != arg) {
            flSystemRenderOperation &= ~0xC00000;
            flSystemRenderOperation |= arg;
        }
        break;
    case 0x6C:
        arg = (arg == 1) ? 0x8000 : 0;
        if ((flSystemRenderOperation & 0x8000) != arg) {
            flSystemRenderOperation &= ~0x8000;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_ZBUF(flSystemRenderOperation, 0);
        }
        break;
    case 0x6D:
        switch (arg) {
        case 0:
            arg = 0;
            break;
        case 7:
            arg = 0x7000;
            break;
        case 1:
            arg = 0x1000;
            break;
        case 3:
            arg = 0x3000;
            break;
        case 2:
        case 4:
        case 5:
        case 6:
            break;
        }
        if ((flSystemRenderOperation & 0x7000) != arg) {
            flSystemRenderOperation &= ~0x7000;
            flSystemRenderOperation |= arg;
            flPS2SendRenderState_TEST(flSystemRenderOperation, 0);
        }
        break;
    }
    return 1;
}

/* Reads back a piece of the renderer's state (the commands of func_00195970).
   match: the order of the cases and of the defaults, here and in the two inner switches, sets the compare
   chains. */
s32 func_001966F0(u8 cmd) {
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
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07:
        return (&flTextureStage)[(s32)(cmd - 4)];
    case 0x08:
    case 0x09:
    case 0x0A:
    case 0x0B:
        break;
    case 0x0C:
        if ((flSystemRenderState & 0x80) == 0x80) {
            r = 1;
        }
        break;
    case 0x0D:
        return flSystemRenderOperation & 0xC00;
    case 0x0E:
        return D_0023BA7C;
    case 0x0F:
        return flFogColor;
    case 0x10:
    case 0x11:
        break;
    case 0x12:
        if ((flSystemRenderState & 0x18000) == 0x8000) {
            r = 1;
        }
        break;
    case 0x13:
        break;
    case 0x14:
        return get_screen_clear_colour(0x14);
    case 0x15:
        r = flSystemRenderState & 3;
        if (r == 0) {
            return 0;
        }
        if (r == 2) {
            return 2;
        }
        break;
    case 0x5A:
    case 0x5B:
    case 0x5C:
        return (s32)&flLIGHT[cmd - 0x5A];
    case 0x5D:
        return flSystemRenderState & 0xFF000000;
    case 0x5E:
        return (u8)flSystemRenderOperation;
    case 0x5F:
        switch (flSystemRenderOperation & 0x380000) {
        case 0:
            break;
        default:
            return 0;
        case 0x080000:
            return 1;
        case 0x100000:
            return 2;
        case 0x180000:
            return 3;
        case 0x200000:
            return 4;
        case 0x280000:
            return 5;
        case 0x300000:
            return 6;
        case 0x380000:
            r = 7;
            break;
        }
        break;
    case 0x60:
        return D_0023BA74;
    case 0x61:
        if ((flSystemRenderOperation & 0x01000000) == 0x01000000) {
            r = 1;
        }
        break;
    case 0x62:
        if ((flSystemRenderState & 0x4000) == 0x4000) {
            r = 1;
        }
        break;
    case 0x63:
        return flSystemRenderOperation & 0x10000;
    case 0x64:
        return flSystemRenderOperation & 0x60000;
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
        return D_0023BA5C;
    case 0x6A:
        return D_0023BA58;
    case 0x6B:
        return flSystemRenderOperation & 0xC00000;
    case 0x6C:
        if ((flSystemRenderOperation & 0x8000) == 0x8000) {
            r = 1;
        }
        break;
    case 0x6D:
        switch (flSystemRenderOperation & 0x7000) {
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

/* Sets the colour the frame is cleared to (0xAARRGGBB). */
void set_clear_color(u32 v) {
    flPs2State.clearColor = v;
}

/* Returns the screen clear colour. */
s32 get_screen_clear_colour(s32 cmd) {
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
#define GS_AD_PACKET_HEAD(p, n)                                       \
    (p)[0].ud[0] = ((n) + 0x70000000) | 0x80000000;                   \
    (p)[0].uw[2] = 0x13000000;                                        \
    (p)[0].uw[3] = (n) | 0x50000000;                                  \
    (p)[1].ud[0] = (u64)((n) - 1) | 0x8000 | ((u64)0x10000000 << 32); \
    (p)[1].ud[1] = 0xE

/* match: this one function was built at optimization level 4 (the order of each OR in the value) */
#pragma push
#pragma optimization_level 4
// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_SCISSOR
/* Clips drawing to the rectangle (context 0 or 1, 2 for both). */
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
        p[2].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[2].ud[1] = 0x40;
        break;
    case 1:
        flPs2State.scissor2Rect[0] = dx;
        flPs2State.scissor2Rect[1] = dy;
        flPs2State.scissor2Rect[2] = dx2;
        flPs2State.scissor2Rect[3] = dy2;
        flPs2State.scissor2 = GS_SCISSOR(dx, dx2, dy, dy2);
        p[2].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[2].ud[1] = 0x41;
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
        p[2].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[2].ud[1] = 0x40;
        p[3].ud[0] = GS_SCISSOR(dx, dx2, dy, dy2);
        p[3].ud[1] = 0x41;
        break;
    }
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}
#pragma pop

// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_ZBUF
/* Depth writes on or off (flag 0x8000). */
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
        p[2].ud[0] = flPs2State.zbuf[0] = zbuf;
        p[2].ud[1] = 0x4E;
        break;
    case 1:
        p[2].ud[0] = flPs2State.zbuf[1] = zbuf;
        p[2].ud[1] = 0x4F;
        break;
    case 2:
        p[2].ud[0] = flPs2State.zbuf[1] = flPs2State.zbuf[0] = zbuf;
        p[2].ud[1] = 0x4E;
        p[3].ud[0] = zbuf;
        p[3].ud[1] = 0x4F;
        break;
    }
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}

// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_TEST
/* The alpha and depth test, from flags 0x380000 (alpha function), 0x7000 (depth function) and the
   alpha reference. */
s32 flPS2SendRenderState_TEST(u32 state, u32 context) {
    u32 qwc;
    u32 keep;
    s32 atst;
    s32 aref;
    s32 ztst;
    u64 test;
    PktQw *p;

    aref = D_0023BA74;
    if (aref == 0xFF) {
        aref = 0x80;
    } else if (aref != 0) {
        aref = aref >> 1;
        if (aref == 0) {
            aref = 1;
        }
    }
    switch (state & 0x380000) {
    case 0x0:
        atst = 0;
        break;
    case 0x380000:
        atst = 1;
        break;
    case 0x80000:
        atst = 2;
        break;
    case 0x180000:
        atst = 3;
        break;
    case 0x100000:
        atst = 4;
        break;
    case 0x300000:
        atst = 5;
        break;
    case 0x200000:
        atst = 6;
        break;
    case 0x280000:
        atst = 7;
        break;
    }
    switch (state & 0x7000) {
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
        p[2].ud[0] = flPs2State.test[0] = test;
        p[2].ud[1] = 0x47;
        break;
    case 1:
        p[2].ud[0] = flPs2State.test[1] = test;
        p[2].ud[1] = 0x48;
        break;
    case 2:
        p[2].ud[0] = flPs2State.test[1] = flPs2State.test[0] = test;
        p[2].ud[1] = 0x47;
        p[3].ud[0] = test;
        p[3].ud[1] = 0x48;
        break;
    }
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}

#define GS_ALPHA(a, b, c, d, fix) \
    ((u64)(a) | ((u64)(b) << 2) | ((u64)(c) << 4) | ((u64)(d) << 6) | ((u64)(fix) << 32))

// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_ALPHA
/* The blend equation from flags 0xC00 (operation), 0xF0 (destination) and 0xF (source); without
   flag 0x1000000, blending is off. Returns 0 for a combination there is no equation for. */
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
        p[2].ud[0] = alpha;
        p[2].ud[1] = 0x42;
        break;
    case 1:
        p[2].ud[0] = alpha;
        p[2].ud[1] = 0x43;
        break;
    case 2:
        p[2].ud[0] = alpha;
        p[2].ud[1] = 0x42;
        p[3].ud[0] = alpha;
        p[3].ud[1] = 0x43;
        break;
    }
    DmaQueue_AddChain(0, keep & 0x0FFFFFFF, (u32 *)keep, &flPs2VIF1Control);
    return 1;
}

// src: sf3-3s-decomp flps2render.c flPS2SendRenderState_FOGCOL
/* Sends the fog colour (0xRRGGBB). */
s32 flPS2SendRenderState_FOGCOL(u32 fogcol) {
    PktQw *p;

    p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
    p[0].ud[0] = (2 + 0x70000000) | 0x80000000;
    p[0].uw[2] = 0x13000000;
    p[0].uw[3] = 2 | 0x51000000;
    p[1].ud[0] = (u64)1 | 0x8000 | ((u64)0x10000000 << 32);
    p[1].ud[1] = 0xE;
    p[2].ud[0] = (u64)((fogcol >> 16) & 0xFF) | ((u64)((fogcol >> 8) & 0xFF) << 8) | ((u64)(fogcol & 0xFF) << 16);
    p[2].ud[1] = 0x3D;
    DmaQueue_AddChain(0, (u32)p & 0x0FFFFFFF, (u32 *)p, &flPs2VIF1Control);
    return 1;
}
