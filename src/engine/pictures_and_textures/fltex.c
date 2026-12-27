// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | engine > pictures and textures > fltex.c */
/* Capcom's flPS2 texture manager (its error messages name it). In the order of the file: the DMA and VIF tag
   writers that build upload packets; finding a free texture or palette slot and releasing one; how much video
   memory (VRAM) a texture or palette needs; putting textures into VRAM (flPS2GetVramFreeArea,
   flPS2ReloadTexture); describing a texture's pixels; and converting pixel formats when a texture is filled
   (flPS2ConvertTextureFromContext, flPS2ConvertContext). A handle holds the texture's slot + 1 in its low 16 bits
   and its palette's slot + 1 in the high 16. Creating and uploading handles is texture.c; the VRAM list is vram.c
   and vr01.c. */
#include "fltex.h"
#include "sce.h"

typedef struct DmaQueue DmaQueue;
extern DmaQueue flPs2VIF1Control;
extern s32 gTexCount;      /* textures registered */
extern s32 gPalCount;      /* palettes registered */
extern s32 gVramNodeCount;      /* VRAM nodes in use */

s32 flPS2GetSystemMemoryHandle(u32 size, s32 unused);
u32 flPS2GetSystemBuffAdrs(s32 handle);
u32 flPS2GetSystemTmpBuff(u32 size, s32 align);
s32 DmaQueue_AddChain(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
s32 flLogOut(const char *fmt, ...);
void flPS2Conv4_8_32(s32 w, s32 h, u8 *src, u8 *dst, s32 is8bit);

u128 *flPS2DmaAddRefTag(u128 *p, s32 qwc, u32 addr, s32 irq);
u128 *flPS2DmaAddRefeTag(u128 *p, s32 qwc, u32 addr, s32 irq);
u32 *flPS2DmaAddEndTag(u32 *tag, s32 qwc, s32 irq, s32 unused);
u128 *Dma_BuildLoadImage(u128 *p, s32 irq, u32 src, u32 size, s16 dbp, s16 dbw, s16 psm, s16 dsax, s16 dsay, s16 w,
                         s16 h);
void Dma_BuildTexFlushPacket(u128 *p, s32 irq);
void flMemcpy(void *dst, void *src, u32 size);
s16 flPS2GetTextureBuffWidth(s16 n);
s32 flPS2GetTextureSize(s32 psm, s16 w, s16 h, s32 mips);
s32 flPS2GetTextureInfoFromContext(PixFormat *fmt, s32 mips, s32 handle, u32 owner);
s32 flPS2GetPaletteInfoFromContext(PixFormat *fmt, s32 handle, u32 owner);
s16 Tex_LevelVram(FlTexture *t, u32 mip);
void flPS2VramTrans(FlTexture *t);
FlVramNode *flPS2PullVramWork(void);
void flPS2ChainVramWork(FlVramNode *after, FlVramNode *node);
s32 flPS2AddVramList(FlVramNode *after, FlTexture *t);
FlVramNode *flPS2SearchVramSpace(s16 size, s16 align);
s32 flPS2CreateTextureHandle(s32 handle, u32 owner);
s32 flPS2CreatePaletteHandle(s32 handle, u32 owner);

/* --- DMA/VIF/GIF packet pieces --- */

s32 flPS2DeleteVramList(FlTexture *t);
s32 flPS2ReleaseSystemMemory(s32 handle);
s32 flPS2DmaTerminate(void);
void flPS2PushVramWork(FlVramNode *e);
extern void *gMotionData;

u8 gPaletteEntryOrder[32] = {
    0, 1, 2,  3,  4,  5,  6,  7,  16, 17, 18, 19, 20, 21, 22, 23,
    8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31,
};

char gTextureBitDepthMsg[64] = "Not supported texture bit depth @flPS2ConvertTextureFromContext";

/* DMA cnt tag: qwc quadwords follow.
   Both games. */
// src: MH1 0x0016D9C0
u128 *flPS2DmaAddCntTag(u128 *p, s32 qwc, s32 irq, s32 unused) {
    *p = U128_ZERO;
    *(u32 *)p = qwc + 0x10000000;
    if (irq == 1) {
        *(u32 *)p |= 0x80000000;
    }
    return p + 1;
}

/* flPS2DmaAddNextTag: Capcom's PS2 hardware code, DMA copy add next tag.
   DMA next tag: qwc quadwords follow, then the chain goes on at next.
   Both games. */
// src: MH1 0x0016D9F0
u128 *flPS2DmaAddNextTag(u128 *p, s32 qwc, u128 *next, s32 irq) {
    u32 addr = (u32)next & 0x0FFFFFFF;
    u32 spr = 0;

    if (((u32)next & 0x70000000) == 0x70000000) {
        spr = 0x80000000;
    }
    *p = U128_ZERO;
    *(u32 *)p = qwc + 0x20000000;
    ((u32 *)p)[1] = addr | spr;
    if (irq == 1) {
        *(u32 *)p |= 0x80000000;
    }
    return p + 1;
}

/* flPS2DmaAddCallTag: Capcom's PS2 hardware code, DMA copy add call tag.
   DMA call tag: qwc quadwords follow, then the chain at addr runs and comes back.
   Both games. */
// src: MH1 0x0016DB00
u128 *flPS2DmaAddCallTag(u128 *p, s32 qwc, u32 addr, s32 irq) {
    u32 a = addr & 0x0FFFFFFF;
    u32 spr = 0;

    if ((addr & 0x70000000) == 0x70000000) {
        spr = 0x80000000;
    }
    *p = U128_ZERO;
    *(u32 *)p = qwc + 0x50000000;
    ((u32 *)p)[1] = a | spr;
    if (irq == 1) {
        *(u32 *)p |= 0x80000000;
    }
    return p + 1;
}

/* DMA ret tag: qwc quadwords follow, then back to the caller.
   Both games. */
// src: MH1 0x0016DB60
u128 *flPS2DmaAddRetTag(u128 *p, s32 qwc, s32 irq, s32 unused) {
    *p = U128_ZERO;
    *(u32 *)p = qwc + 0x60000000;
    if (irq == 1) {
        *(u32 *)p |= 0x80000000;
    }
    return p + 1;
}

/* VIF MSCNT (run the VU1 program from where it stopped), after three NOPs.
   Both games. */
// src: MH1 0x0016DBC0
u128 *flPS2VIF1CodeAddMscnt(u128 *p) {
    ((u32 *)p)[0] = 0x17000000;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0;
    return p + 1;
}

/* VIF STCYCL 4/4 and UNPACK V4-32 of qwc quadwords to VU address addr (relative to TOPS).
   Both games. */
// src: MH1 0x0016DBE0
u32 *flPS2VIF1CodeAddUnpackr(u128 *p, s32 qwc, s32 addr) {
    ((u32 *)p)[0] = 0;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0x01000404;
    ((u32 *)p)[3] = addr | 0x8000 | (qwc << 16) | 0x6C000000;
    return (u32 *)(p + 1);
}

/* VIF DIRECTHL (code 0x51) of n quadwords (after three NOPs).
   Both games. */
// src: MH1 0x0016DC20
u128 *flPS2VIF1CodeAddDirectHL(u128 *p, s32 n) {
    ((u32 *)p)[0] = 0;
    ((u32 *)p)[1] = 0;
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = n | 0x51000000;
    return p + 1;
}

/* Bytes of upload packet for an image of size bytes (0x70000 bytes a transfer).
   Both games. */
// src: MH1 0x0016DC40
s32 flPS2VIF1CalcLoadImageSize(u32 size) {
    u32 n = size / 0x70000;

    if (size % 0x70000 != 0) {
        n++;
    }
    return n << 7;
}

/* Returns the fixed size (0x40) of the packet that ends an image load.
   Both games. */
// src: MH1 0x0016DC90
s32 flPS2VIF1CalcEndLoadImageSize(u32 size) {
    return 0x40;
}

/* Dma_BuildLoadImage, the GS image upload that these packets use, is in engine/drawing/flps2dma.c. */

/* --- textures --- */

/* PS2 alpha is 0-128: halves 32-bit pixels' alpha (255 becomes 128, others at least 1).
   Both games. */
void Tex_AlphaToGs(u8 *p, s32 w, s32 h) {
    s32 x, y;
    u8 a;

    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            a = p[3];
            if (a == 0xFF) {
                a = 0x80;
            } else if (a != 0) {
                a >>= 1;
                if (a == 0) {
                    a = 1;
                }
            }
            p[3] = a;
            p += 4;
        }
    }
}

/* Tex_FindFree: textures, find free.
   A free texture slot (+1; 0x101 when full).
   Both games. */
s32 Tex_FindFree(void) {
    s32 i;

    for (i = 0; i < 256; i++) {
        if (!flTexture[i].used) {
            break;
        }
    }
    return i + 1;
}

/* flReleaseTextureHandle: Capcom's low-level library, release texture handle.
   Free texture handle tex: out of VRAM, its pixels released, its slot cleared.
   Both games. */
s32 flReleaseTextureHandle(u32 tex) {
    FlTexture *t = &flTexture[tex - 1];

    if (tex == 0) {
        return 0;
    }
    if (tex > 0x100) {
        return 0;
    }
    if (t->used == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    flPS2DeleteVramList(t);
    if (t->mem != 0) {
        flPS2ReleaseSystemMemory(t->mem);
    }
    flMemset(t, 0, sizeof(FlTexture));
    gTexCount--;
    return 1;
}

/* flReleasePaletteHandle: Capcom's low-level library, release palette handle.
   Free palette slot pal (1-based), the same way.
   Both games. */
s32 flReleasePaletteHandle(u32 pal) {
    FlTexture *t = &gPalRecs[pal - 1];

    if (pal == 0) {
        return 0;
    }
    if (pal > 0x100) {
        return 0;
    }
    if (t->used == 0) {
        return 0;
    }
    flPS2DmaTerminate();
    flPS2DeleteVramList(t);
    if (t->mem != 0) {
        flPS2ReleaseSystemMemory(t->mem);
    }
    flMemset(t, 0, sizeof(FlTexture));
    gPalCount--;
    return 1;
}

/* Pal_FindFree: palettes, find free.
   A free palette slot, as a handle's high half (0x101 << 16 when full).
   Both games. */
s32 Pal_FindFree(void) {
    s32 i;

    for (i = 0; i < 256; i++) {
        if (!gPalRecs[i].used) {
            break;
        }
    }
    return (i + 1) << 16;
}

/* flPS2GetTextureVramBlock: Capcom's PS2 hardware code, get texture graphics memory block.
   VRAM blocks a texture needs: whole pages per mipmap level.
   Both games. */
// src: MH1 0x00189FF0
s16 flPS2GetTextureVramBlock(FlTexture *t) {
    s16 pw, ph;
    s16 w, h;
    s16 n;
    u32 i;

    switch (t->psm) {
    case PSMCT32:
    case PSMCT24:
        pw = 0x40;
        ph = 0x20;
        break;
    case PSMCT16:
    case PSMCT16S:
        pw = 0x40;
        ph = 0x40;
        break;
    case PSMT8:
        pw = 0x80;
        ph = 0x40;
        break;
    case PSMT4:
        pw = 0x80;
        ph = 0x80;
        break;
    }
    w = t->w;
    h = t->h;
    n = 0;
    for (i = 0; i < t->mips; i++) {
        n += (((w + pw - 1) / pw) * ((h + ph - 1) / ph)) << 5;
        w >>= 1;
        h >>= 1;
    }
    return n;
}

/* flPS2GetPaletteVramBlock: Capcom's PS2 hardware code, get palette graphics memory block.
   VRAM blocks a palette needs.
   Both games. */
// src: MH1 0x0018A490
s16 flPS2GetPaletteVramBlock(FlTexture *t) {
    if (t->h == 1) {
        return 2;
    }
    switch (t->psm) {
    case PSMCT32:
    case PSMCT24:
        return 4;
    case PSMCT16:
        return 4;
    }
}

/* --- VRAM --- */

/* flPS2GetVramFreeArea: Capcom's PS2 hardware code, get graphics memory free area.
   Gives each handle's texture and palette VRAM if they haven't any.
   Both games. */
// src: MH1 0x0018B8A0
s32 flPS2GetVramFreeArea(s32 *handles, s32 n) {
    s32 h;
    s32 i;
    FlTexture *t;
    FlVramNode *at;
    u32 c;

    for (i = 0; i < n; i++) {
        h = *handles++;
        if ((h & 0xFFFF) != 0) {
            t = &flTexture[(h & 0xFFFF) - 1];
            if (!t->inVram) {
                at = flPS2SearchVramSpace(t->blocks, t->align);
                if (at == (FlVramNode *)-1) {
                    return 0;
                }
                if (flPS2AddVramList(at, t) == 0) {
                    return 0;
                }
            }
        }
        c = (u32)(h & 0xFFFF0000) >> 16;
        if (c != 0) {
            t = &gPalRecs[c - 1];
            if (!t->inVram) {
                at = flPS2SearchVramSpace(t->blocks, t->align);
                if (at == (FlVramNode *)-1) {
                    return 0;
                }
                if (flPS2AddVramList(at, t) == 0) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* Describes a texture's pixels.
   Both games. */
s32 flRetrieveTextureInfo(PixFormat *fmt, s32 handle) {
    FlTexture *t = &flTexture[(handle & 0xFFFF) - 1];

    fmt->width = t->w;
    fmt->height = t->h;
    fmt->bpp = t->bpp;
    fmt->pitch = fmt->width * fmt->bpp;
    switch (t->psm) {
    case PSMCT32:
        fmt->r.bits = 8;
        fmt->r.shift = 16;
        fmt->r.mask = 0xFF;
        fmt->g.bits = 8;
        fmt->g.shift = 8;
        fmt->g.mask = 0xFF;
        fmt->b.bits = 8;
        fmt->b.shift = 0;
        fmt->b.mask = 0xFF;
        fmt->a.bits = 8;
        fmt->a.shift = 24;
        fmt->a.mask = 0xFF;
        fmt->r.shift = 0;
        fmt->b.shift = 16;
        break;
    case PSMCT24:
        fmt->r.bits = 8;
        fmt->r.shift = 16;
        fmt->r.mask = 0xFF;
        fmt->g.bits = 8;
        fmt->g.shift = 8;
        fmt->g.mask = 0xFF;
        fmt->b.bits = 8;
        fmt->b.shift = 0;
        fmt->b.mask = 0xFF;
        fmt->a.bits = 0;
        fmt->a.shift = 0;
        fmt->a.mask = 0;
        fmt->r.shift = 0;
        fmt->b.shift = 16;
        break;
    case PSMCT16:
        fmt->r.bits = 5;
        fmt->r.shift = 10;
        fmt->r.mask = 0x1F;
        fmt->g.bits = 5;
        fmt->g.shift = 5;
        fmt->g.mask = 0x1F;
        fmt->b.bits = 5;
        fmt->b.shift = 0;
        fmt->b.mask = 0x1F;
        fmt->a.bits = 1;
        fmt->a.shift = 15;
        fmt->a.mask = 1;
        fmt->r.shift = 0;
        fmt->b.shift = 10;
        fmt->g.bits = 5;
        fmt->g.mask = 0x1F;
        break;
    case PSMT8:
    case PSMT4:
        fmt->r.mask = 0;
        fmt->r.shift = 0;
        fmt->r.bits = 0;
        fmt->g.mask = 0;
        fmt->g.shift = 0;
        fmt->g.bits = 0;
        fmt->b.mask = 0;
        fmt->b.shift = 0;
        fmt->b.bits = 0;
        fmt->a.mask = 0;
        fmt->a.shift = 0;
        fmt->a.bits = 0;
        break;
    }
    return 1;
}

/* flPS2ReloadTexture: Capcom's PS2 hardware code, reload texture.
   Makes the textures and palettes of n handles resident in VRAM (uploading what isn't).
   Returns how many were uploaded.
   Both games. */
s32 flPS2ReloadTexture(s32 n, s32 *handles) {
    FlTexture *last = NULL;
    FlTexture *t;
    FlTexture *texture;
    FlTexture *pal;
    FlVramNode *at;
    s32 i;
    s32 k;
    s32 count = 0;
    u32 tex;
    u32 c;
    u128 *p;

    for (i = 0; i < n; i++) {
        tex = handles[i] & 0xFFFF;
        c = (u32)(handles[i] & 0xFFFF0000) >> 16;
        texture = &flTexture[tex - 1];
        pal = &gPalRecs[c - 1];
        for (k = 0; k < 2; k++) {
            if (k == 0) {
                if (tex == 0 || tex >= 0x100) {
                    continue;
                }
                t = texture;
            } else {
                if (c == 0 || c >= 0x100) {
                    continue;
                }
                t = pal;
            }
            if (!t->inVram) {
                at = flPS2SearchVramSpace(t->blocks, t->align);
                if (at != (FlVramNode *)-1) {
                    flPS2AddVramList(at, t);
                } else {
                    do {
                        at = (FlVramNode *)VramSlot_FindVictim(t, handles, n);
                    } while (at == (FlVramNode *)-1);
                    flPS2RewriteVramList(at, t);
                }
                flPS2VramTrans(t);
                last = t;
                count++;
            }
        }
    }
    if (last != NULL) {
        p = (u128 *)flPS2GetSystemTmpBuff(flPS2VIF1CalcEndLoadImageSize(0), 0x10);
        Dma_BuildTexFlushPacket(p, 1);
        DmaQueue_AddChain(0, (u32)p & 0x0FFFFFFF, (u32 *)p, &flPs2VIF1Control);
    }
    return count;
}

/* flReloadTexture: Capcom's low-level library, reload texture.
   Makes sure the textures and palettes of the n listed handles are in VRAM; it only calls
   flPS2ReloadTexture.
   Both games. */
s32 flReloadTexture(s32 n, s32 *handles) {
    return flPS2ReloadTexture(n, handles);
}

/* flFCVSetBaseAddress: Capcom's low-level library, animation curve set base address.
   Sets gMotionData (the current motion's data).
   Both games. */
// src: MH1-SYM 0x00170230
void flFCVSetBaseAddress(void *p) {
    gMotionData = p;
}

/* Frees palette handle pal like flReleasePaletteHandle, but without ending the DMA first. MH1 calls it
   flReleasePaletteHandle_NOWAITDMA; its texture twin is flReleaseTextureHandle_NOWAITDMA (texture_f1.c and
   texture_f2.c).
   Both games. */
s32 flReleasePaletteHandle_NOWAITDMA(u32 pal) {
    FlTexture *t = &gPalRecs[pal - 1];

    if (pal == 0) {
        return 0;
    }
    if (pal > 0x100) {
        return 0;
    }
    if (t->used == 0) {
        return 0;
    }
    flPS2DeleteVramList(t);
    if (t->mem != 0) {
        flPS2ReleaseSystemMemory(t->mem);
    }
    flMemset(t, 0, sizeof(FlTexture));
    gPalCount--;
    return 1;
}

s32 read_bmp_header(PixFormat *fmt, u8 *bmp);   /* the pixel format of a BMP file */
u8 *plBMPGetPixelAddressFromImage(u8 *bmp);

/* A texture from a 24-bit BMP file in memory (stored bottom-up, B G R); 0 for any other depth.
   Both games. */
// src: sf3-3s-decomp flps2etc.c flCreateTextureFromBMP_mem
u32 flCreateTextureFromBMP_mem(u8 *bmp, u32 flag) {
    s32 x;
    s32 y;
    FlTexture *t;
    u8 *keep;
    u8 r;
    u8 *src;
    u32 th;
    u8 *dst;
    u8 g;
    u8 b;
    PixFormat fmt;

    th = Tex_FindFree();
    t = &flTexture[(th & 0xFFFF) - 1];
    read_bmp_header(&fmt, bmp);
    if (fmt.bpp != 3) {
        return 0;
    }
    flPS2GetTextureInfoFromContext(&fmt, 1, th, flag);
    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
    dst = (u8 *)flPS2GetSystemBuffAdrs(t->mem);
    keep = plBMPGetPixelAddressFromImage(bmp);
    switch (fmt.bpp) {
    case 3:
        for (y = 0; y < fmt.height; y++) {
            for (x = 0; x < fmt.width; x++) {
                src = keep + x * fmt.bpp + (fmt.height - 1 - y) * fmt.pitch;
                b = *src++;
                g = *src++;
                r = *src++;
                *dst++ = r;
                *dst++ = g;
                *dst++ = b;
            }
        }
        break;
    default:
        return 0;
    }
    flPS2CreateTextureHandle(th, flag);
    return th;
}

s32 flPS2ConvertContext(PixFormat *lpSrc, PixFormat *lpDst, u32 direction, u32 type);

char *mflTemporaryUse(s32 size);
extern char gTextureBitDepthMsg[];   /* "Not supported texture bit depth @flPS2ConvertTextureFromContext" */

/* flPS2ConvertTextureFromContext: Capcom's PS2 hardware code, convert texture from context.
   Fills the texture's pixel memory from the pixel format of each of its mipmap levels, converting the pixels to the
   texture's GS format and swizzling 4- and 8-bit ones.
   Both games. */
// src: sf3-3s-decomp flps2vram.c flPS2ConvertTextureFromContext
s32 flPS2ConvertTextureFromContext(PixFormat *lpcontext, FlTexture *t, u32 type) {
    u32 lp0;
    s32 dw;
    s32 dh;
    PixFormat tcon;
    u8 *dst_ptr;
    s32 tex_size;

    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
    dst_ptr = (u8 *)flPS2GetSystemBuffAdrs(t->mem);
    tcon.bpp = lpcontext->bpp;
    tcon.flags = lpcontext->flags;
    dw = t->w;
    dh = t->h;
    for (lp0 = 0; lp0 < t->mips; lp0++) {
        tcon.width = dw;
        tcon.height = dh;
        tcon.pitch = tcon.width * tcon.bpp;
        switch (t->psm) {
        default:
            flLogOut(gTextureBitDepthMsg);
            break;
        case 0x14:
            tex_size = (dw * dh) >> 1;
            if (t->swizzled == 0) {
                flMemcpy(dst_ptr, lpcontext->pixels, t->size);
            } else {
                tcon.pixels = mflTemporaryUse(tex_size);
                flMemcpy(tcon.pixels, lpcontext->pixels, tex_size);
                flPS2Conv4_8_32(dw, dh, tcon.pixels, dst_ptr, 0);
            }
            break;
        case 0x13:
            tex_size = dw * dh;
            if (t->swizzled == 0) {
                flMemcpy(dst_ptr, lpcontext->pixels, t->size);
            } else {
                tcon.pixels = mflTemporaryUse(tex_size);
                flMemcpy(tcon.pixels, lpcontext->pixels, tex_size);
                flPS2Conv4_8_32(dw, dh, tcon.pixels, dst_ptr, 1);
            }
            break;
        case 2:
            tex_size = dw * dh * 2;
            tcon.pixels = dst_ptr;
            tcon.r.bits = 5;
            tcon.r.shift = 0xA;
            tcon.r.mask = 0x1F;
            tcon.g.bits = 5;
            tcon.g.shift = 5;
            tcon.g.mask = 0x1F;
            tcon.b.bits = 5;
            tcon.b.shift = 0;
            tcon.b.mask = 0x1F;
            tcon.a.bits = 1;
            tcon.a.shift = 0xF;
            tcon.a.mask = 1;
            tcon.r.shift = 0;
            tcon.b.shift = 0xA;
            tcon.g.bits = 5;
            tcon.g.mask = 0x1F;
            flPS2ConvertContext(lpcontext, &tcon, 0, type);
            break;
        case 1:
            tex_size = dw * dh * 4;
            tcon.pixels = dst_ptr;
            tcon.r.bits = 8;
            tcon.r.shift = 0x10;
            tcon.r.mask = 0xFF;
            tcon.g.bits = 8;
            tcon.g.shift = 8;
            tcon.g.mask = 0xFF;
            tcon.b.bits = 8;
            tcon.b.shift = 0;
            tcon.b.mask = 0xFF;
            tcon.a.bits = 0;
            tcon.a.shift = 0;
            tcon.a.mask = 0;
            tcon.r.shift = 0;
            tcon.b.shift = 0x10;
            flPS2ConvertContext(lpcontext, &tcon, 0, type);
            break;
        case 0:
            tex_size = dw * dh * 4;
            tcon.pixels = dst_ptr;
            tcon.r.bits = 8;
            tcon.r.shift = 0x10;
            tcon.r.mask = 0xFF;
            tcon.g.bits = 8;
            tcon.g.shift = 8;
            tcon.g.mask = 0xFF;
            tcon.b.bits = 8;
            tcon.b.shift = 0;
            tcon.b.mask = 0xFF;
            tcon.a.bits = 8;
            tcon.a.shift = 0x18;
            tcon.a.mask = 0xFF;
            tcon.r.shift = 0;
            tcon.b.shift = 0x10;
            flPS2ConvertContext(lpcontext, &tcon, 0, type);
            break;
        }
        dst_ptr = &dst_ptr[tex_size];
        dw >>= 1;
        dh >>= 1;
        lpcontext++;
    }
    return 1;
}

extern u8 gPaletteEntryOrder[32];   /* a 256-colour palette's entry order in GS memory (CSM1) */

/* flPS2ConvertContext: Capcom's PS2 hardware code, convert context.
   Converts a context's pixels to another's format: direction 0 to GS alpha (0-0x80), else back;
   type 1 reorders a 256-colour palette.
   Both games. */
// src: sf3-3s-decomp flps2vram.c flPS2ConvertContext
s32 flPS2ConvertContext(PixFormat *lpSrc, PixFormat *lpDst, u32 direction, u32 type) {
    s32 x;
    s32 y;
    u32 r;
    u32 g;
    u32 b;
    u32 a;
    u32 color;
    u32 wk0;
    u32 wk1;
    u8 *keep_src;
    u8 *keep_dst;
    u8 *src;
    u8 *dst;

    keep_src = (u8 *)lpSrc->pixels;
    keep_dst = (u8 *)lpDst->pixels;
    wk0 = 0;
    wk1 = 0;

    for (y = 0; y < lpDst->height; y++) {
        for (x = 0; x < lpDst->width; x++) {
            if ((type == 1) && (direction == 1)) {
                src = keep_src;
                src += lpSrc->bpp * ((wk0 & 0xE0) + gPaletteEntryOrder[wk0 & 0x1F]);
            } else {
                src = keep_src + wk1;
                wk1 += lpSrc->bpp;
            }

            switch (lpSrc->bpp) {
            case 2:
                color = ((u16 *)src)[0];
                break;

            case 3:
                color = (src[2] << 16) | (src[1] << 8) | src[0];
                break;

            case 4:
                color = ((u32 *)src)[0];
                break;
            }

            r = (lpSrc->r.mask & (color >> lpSrc->r.shift)) << (8 - lpSrc->r.bits);
            g = (lpSrc->g.mask & (color >> lpSrc->g.shift)) << (8 - lpSrc->g.bits);
            b = (lpSrc->b.mask & (color >> lpSrc->b.shift)) << (8 - lpSrc->b.bits);
            a = (lpSrc->a.mask & (color >> lpSrc->a.shift)) << (8 - lpSrc->a.bits);

            if ((type == 1) && (direction == 0)) {
                dst = keep_dst;
                dst += lpDst->bpp * ((wk0 & 0xE0) + gPaletteEntryOrder[wk0 & 0x1F]);
            } else {
                dst = keep_dst + (lpDst->pitch * y) + (lpDst->bpp * x);
            }

            if (direction == 0) {
                if (a == 0xFF) {
                    a = 0x80;
                } else {
                    a >>= 1;
                }
            } else if (a == 0x80) {
                a = 0xFF;
            } else {
                a *= 2;
            }

            color = ((lpDst->a.mask & (a >> (8 - lpDst->a.bits))) << lpDst->a.shift) |
                    (((lpDst->b.mask & (b >> (8 - lpDst->b.bits))) << lpDst->b.shift) |
                     (((lpDst->r.mask & (r >> (8 - lpDst->r.bits))) << lpDst->r.shift) |
                      ((lpDst->g.mask & (g >> (8 - lpDst->g.bits))) << lpDst->g.shift)));

            switch (lpSrc->bpp) {
            case 2:
                ((u16 *)dst)[0] = color;
                break;

            case 3:
                dst[0] = r;
                dst[1] = g;
                dst[2] = b;
                break;

            case 4:
                ((u32 *)dst)[0] = color;
                break;
            }

            wk0 += 1;
        }
    }

    return 1;
}
