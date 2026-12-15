/* BOTH GAMES | engine > drawing > gsstate.c */
/* Drawing-state packets: each setter builds a small GS packet (A+D register writes) in the frame's packet
   buffer and queues it. ctx: 0 context 1, 1 context 2, 2 both. */
#include "system.h"

s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);

#define PHYS(p) ((u32)(p) & 0x0FFFFFFF)

s32 flPS2SendRenderState_SCISSOR(s32 x, s32 y, s32 w, s32 h, s32 ctx); /* gfxstate.c */

s32 flPS2SendRenderState_ZBUF(s32 flags, s32 ctx); /* gfxstate.c */

s32 flPS2SendRenderState_TEST(s32 flags, s32 ctx); /* gfxstate.c */

/* ALPHA: blend mode from flags (bits 0-3 the operation, 4-7 the factor, 10-11 the source of alpha).
   Unknown combinations leave the state alone. */
s32 flPS2SendRenderState_ALPHA(s32 flags, s32 ctx); /* gfxstate.c */

s32 flPS2SendRenderState_FOGCOL(u32 color); /* gfxstate.c */

/* The texture-state packet in .data: a header and six A+D writes (TEXA, TEX1, TEX0, CLAMP,
   MIPTBP1, MIPTBP2) that flPS2SendTextureRegister fills in for one texture and sends. */
extern u32 D_002126E0[];

extern u64 D_00212700[];
extern u64 D_00212710[];
extern u64 D_00212720[];
extern u64 D_00212730[];
extern u64 D_00212740[];
extern u64 D_00212750[];
extern s32 D_0023BA58; /* mipmap K (cmd 6) */
extern u32 D_0023BA5C; /* mipmap L (cmd 7) */
extern s32 flSystemRenderOperation;
s32 flPS2psAddQueue(u32 *pkt);
/* match: int here (fltex.c returns s16): the original stores the result without sign-extending it */
s32 Tex_LevelVram(FlTexture *t, u32 mip);
s32 flPS2SetTextureRegister(u32 h, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2, u32 flags);
void Gs_ResetState(void); /* gfxstate.c */

/* TEX1: bilinear filtering unless flags bit 16. */
s32 flPS2SendRenderState_TEX1(s32 flags, s32 ctx) {
    u64 *p = (u64 *)flPS2GetSystemTmpBuff(0x30, 0x10);

    p[0] = (u32)(0xF000 << 16) | 2;
    ((u32 *)p)[2] = 0x13000000;
    ((u32 *)p)[3] = 0x50000002;
    p[2] = 1 | 0x8000 | ((u64)1 << 60);
    p[3] = 0xE;
    if ((flags & 0x10000) == 0x10000) {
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
}

/* Use texture handle h for drawing (0 if it isn't in GS memory). */
// src: MH1 0x00179570
s32 flPS2SendTextureRegister(u32 h) {
    if (flPS2SetTextureRegister(h, D_00212700, D_00212710, D_00212720, D_00212730, D_00212740, D_00212750,
                      flSystemRenderOperation) == 0) {
        return 0;
    }
    flPS2psAddQueue(D_002126E0);
    return 1;
}

/* The GS registers for texture handle h: flags bit 16 point sampling, bits 17-18 clamp to the
   texture's size, bits 22-23 mipmapping (1 nearest level, 2/3 blend levels). */
s32 flPS2SetTextureRegister(u32 h, u64 *texa, u64 *tex1, u64 *tex0, u64 *clamp, u64 *mip1, u64 *mip2, u32 flags) {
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
                ((u64)(t->mips - 1) << 2 | 0x80) | (u64)D_0023BA5C << 19 | (u64)(u32)((D_0023BA58 << 4) & 0xFFF) << 32;
        } else {
            *tex1 =
                ((u64)(t->mips - 1) << 2 | 0x120) | (u64)D_0023BA5C << 19 | (u64)(u32)((D_0023BA58 << 4) & 0xFFF) << 32;
        }
    } else {
        if ((flags & 0x10000) == 0x10000) {
            *tex1 =
                ((u64)(t->mips - 1) << 2 | 0xC0) | (u64)D_0023BA5C << 19 | (u64)(u32)((D_0023BA58 << 4) & 0xFFF) << 32;
        } else {
            *tex1 =
                ((u64)(t->mips - 1) << 2 | 0x160) | (u64)D_0023BA5C << 19 | (u64)(u32)((D_0023BA58 << 4) & 0xFFF) << 32;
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
        for (i = 5; i >= 0; i--) {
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
