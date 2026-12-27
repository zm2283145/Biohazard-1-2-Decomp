/* BOTH GAMES | engine > drawing > gsstate.c */
/* Drawing-state packets: each setter builds a small GS packet (A+D register writes) in the frame's packet
   buffer and queues it. ctx: 0 context 1, 1 context 2, 2 both. */
#include "system.h"
#include "capcom/render_state.h"

#ifdef VERSION_F2_PAL
/* One quadword of a GIF packet. */
typedef union {
    u64 ud[2];
    u32 uw[4];
} PktQw;
#endif

s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);

#define PHYS(p) ((u32)(p) & 0x0FFFFFFF)

/* The texture-state packet in .data: a header and six A+D writes (TEXA, TEX1, TEX0, CLAMP,
   MIPTBP1, MIPTBP2) that Gs_SendTexRegisters fills in for one texture and sends. */

extern s32 gMipmapK; /* mipmap K (cmd 6) */
extern u32 gMipmapL; /* mipmap L (cmd 7) */
extern s32 flSystemRenderOperation;
s32 flPS2psAddQueue(u32 *pkt);
/* match: int here (fltex.c returns s16): the original stores the result without sign-extending it */
s32 Tex_LevelVram(FlTexture *t, u32 mip);
s32 Gs_BuildTexRegisters(u32 h, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2, u32 flags);

u32 gTextureRegisterPacket[8] = {
    0x70000007u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00008006u, 0x10000000u,
    0x0000000Eu, 0x00000000u,
};

u64 gTexaWrite[2] = {
    0, 59,
};

u64 gTex1Write[2] = {
    0, 20,
};

u64 gTex0Write[2] = {
    0, 6,
};

u64 gClampWrite[2] = {
    0, 8,
};

u64 gMiptbp1Write[2] = {
    0, 52,
};

u64 gMiptbp2Write[2] = {
    0, 54,
};

/* Queues a write of the TEX1 register for context ctx (0 context 1, else 2): bilinear filtering, or point sampling when
   the flags hold RF_TEX_NEAREST. Despite its name it sets the filter, not a texture.
   Both games. */
s32 Gs_QueueTexFilter(s32 flags, s32 ctx) {
#ifdef VERSION_F2_PAL   /* a later version of the library, which moves the pointer along */
    PktQw *p = (PktQw *)flPS2GetSystemTmpBuff(0x30, 0x10);
    PktQw *start = p;

    p->ud[0] = (u32)(0xF000 << 16) | 2;
    p->uw[2] = 0x13000000;
    p->uw[3] = 0x50000002;
    p++;
    p->ud[0] = 1 | 0x8000 | ((u64)1 << 60);
    p->ud[1] = 0xE;
    p++;
    if ((flags & RF_TEX_NEAREST) == RF_TEX_NEAREST) {
        p->ud[0] = 0;
    } else {
        p->ud[0] = 0x60;
    }
    if (ctx == 0) {
        p->ud[1] = 0x14;
    } else {
        p->ud[1] = 0x15;
    }
    DmaQueue_AddChain(0, PHYS(start), (u32 *)start, &flPs2VIF1Control);
    return 1;
#else
    u64 *p = (u64 *)flPS2GetSystemTmpBuff(0x30, 0x10);

    p[0] = (u32)(0xF000 << 16) | 2;
    ((u32 *)p)[2] = 0x13000000;
    ((u32 *)p)[3] = 0x50000002;
    p[2] = 1 | 0x8000 | ((u64)1 << 60);
    p[3] = 0xE;
    if ((flags & RF_TEX_NEAREST) == RF_TEX_NEAREST) {
        p[4] = 0;
    } else {
        p[4] = 0x60;
    }
    if (ctx == 0) {
        p[5] = 0x14;
    } else {
        p[5] = 0x15;
    }
    DmaQueue_AddChain(0, PHYS(p), (u32 *)p, &flPs2VIF1Control);
    return 1;
#endif
}

/* Gs_SendTexRegisters: Capcom's PS2 hardware code, send texture register.
   Makes texture handle h the one drawn with: fills the texture packet with its registers (built under the current
   render flags) and queues it. Returns 0 when the texture is not in GS memory.
   Both games. */
// src: MH1 0x00179570
s32 Gs_SendTexRegisters(u32 h) {
    if (Gs_BuildTexRegisters(h, gTexaWrite, gTex1Write, gTex0Write, gClampWrite, gMiptbp1Write, gMiptbp2Write,
                      flSystemRenderOperation) == 0) {
        return 0;
    }
    flPS2psAddQueue(gTextureRegisterPacket);
    return 1;
}

/* Gs_BuildTexRegisters: Capcom's PS2 hardware code, set texture register.
   Builds the six register writes (TEXA, TEX1, TEX0, CLAMP, MIPTBP1, MIPTBP2) for texture handle h into the given
   packet words; returns 0 when the texture is not in GS memory. flags: RF_TEX_NEAREST point sampling, RF_TEX_CLAMP
   clamp to the texture's size, RF_MIPMAP_NEAREST or RF_MIPMAP_LINEAR mipmapping (the nearest level, or a blend of
   two).
   Both games. */
s32 Gs_BuildTexRegisters(u32 h, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2, u32 flags) {
    FlTexture *t = &flTexture[(h & 0xFFFF) - 1];
    FlTexture *c;
    s32 tbp[6];
    s32 tbw[6];
    s32 w;
    s32 i;
    s16 bw;

    if ((h & 0xFFFF) == 0) {
        return 0;
    }
    if (t->vram == 0) {
        return 0;
    }
    if (t->inVram == 0) {
        return 0;
    }
    if (t->flags & 4) {
        if ((h & 0xFFFF0000) >> 16 == 0) {
            return 0;
        }
        c = &gPalRecs[((h & 0xFFFF0000) >> 16) - 1];
        if (c->vram == 0) {
            return 0;
        }
        if (c->inVram == 0) {
            return 0;
        }
    }

    if (!(flags & 0xC00000) || t->mips == 1) {
        if ((flags & 0x10000) == 0x10000) {
            *tex1 = 0;
        } else {
            *tex1 = 0x60;
        }
    } else if ((flags & 0xC00000) == 0x400000) {
        if ((flags & 0x10000) == 0x10000) {
            *tex1 =
                ((u64)(t->mips - 1) << 2 | 0x80) | (u64)gMipmapL << 19 | (u64)(u32)((gMipmapK << 4) & 0xFFF) << 32;
        } else {
            *tex1 =
                ((u64)(t->mips - 1) << 2 | 0x120) | (u64)gMipmapL << 19 | (u64)(u32)((gMipmapK << 4) & 0xFFF) << 32;
        }
    } else {
        if ((flags & 0x10000) == 0x10000) {
            *tex1 =
                ((u64)(t->mips - 1) << 2 | 0xC0) | (u64)gMipmapL << 19 | (u64)(u32)((gMipmapK << 4) & 0xFFF) << 32;
        } else {
            *tex1 =
                ((u64)(t->mips - 1) << 2 | 0x160) | (u64)gMipmapL << 19 | (u64)(u32)((gMipmapK << 4) & 0xFFF) << 32;
        }
    }

    bw = t->w / 64;
    if (bw == 0) {
        bw = 1;
    }
    if (t->flags & 4) {
        c = &gPalRecs[((h & 0xFFFF0000) >> 16) - 1];
        if (c->bpp == 3) {
            *texa = 0x80 | (u64)0x80 << 32;
        } else {
            *texa = (u64)0x80 << 32;
        }
        *tex0 = (u64)t->vram | (u64)bw << 14 | (u64)t->format << 20 | (u64)t->tw << 26 | (u64)t->th << 30 |
                (u64)4 << 32 | (u64)c->vram << 37 | (u64)(u32)c->psm << 51 | (u64)0x40000000 << 32;
    } else {
        if (t->bpp == 3) {
            *texa = 0x80 | (u64)0x80 << 32;
        } else {
            *texa = (u64)0x80 << 32;
        }
        *tex0 =
            (u64)t->vram | (u64)bw << 14 | (u64)t->format << 20 | (u64)t->tw << 26 | (u64)t->th << 30 | (u64)4 << 32;
    }

    switch (flags & 0x60000) {
    case 0:
        *clamp = 0;
        break;
    case 0x20000:
    default:
        *clamp = ((u64)t->w << 14 | 0xA) | (u64)t->h << 34;
        break;
    }

    *mip1 = 0;
    *mip2 = 0;
    if (t->mips > 1) {
#ifdef VERSION_F2_PAL
        for (i = 0; i < 6; i++) {
#else
        for (i = 5; i >= 0; i--) {
#endif
            tbp[i] = 0;
            tbw[i] = 0;
        }
        w = t->w >> 1;
        for (i = 0; i < t->mips - 1; i++) {
            tbp[i] = Tex_LevelVram(t, i + 1);
            tbw[i] = w / 64;
            if (tbw[i] == 0) {
                tbw[i] = 1;
            }
            w >>= 1;
        }
        *mip1 = (u64)tbp[0] | (u64)tbw[0] << 14 | (u64)tbp[1] << 20 | (u64)tbw[1] << 34 |
                (u64)tbp[2] << 40 | (u64)tbw[2] << 54;
        *mip2 = (u64)tbp[3] | (u64)tbw[3] << 14 | (u64)tbp[4] << 20 | (u64)tbw[4] << 34 |
                (u64)tbp[5] << 40 | (u64)tbw[5] << 54;
    }
    return 1;
}
