/* BOTH GAMES | online > lobby > web pages > pictures > png_and_bmp.c */
/* NETWK.BIN: unpacks PNG and BMP pictures and makes textures of them.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/image_decode.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define zcalloc _zlib_calloc
#define Mem_GetAddr flPS2GetSystemBuffAdrs
#define Mem_Free flPS2ReleaseSystemMemory
#define Pal_SetupRec flPS2GetPaletteInfoFromContext
#define Pal_Upload flPS2CreatePaletteHandle

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "capcom/texture.h"
#include "capcom/heap.h"

/* A cell of the image heap's list (the same shape as the browser's NetMemCell). */
typedef struct ObPoolSlot {
    s32 used;                   /* 0x0 */
    s32 id;                     /* 0x4 */
    struct ObPoolSlot *next;    /* 0x8 */
} ObPoolSlot;

extern ObPoolSlot gImageHeapCells[];
extern ObPoolSlot gImageHeapEnd[];
static s32 Img_TexSize(s32 n);

typedef struct BmpHeader {
    u16 type;       /* 0x00: "BM" */
    u8 pad02[0x10];
    u16 widthLo;    /* 0x12 */
    u16 widthHi;    /* 0x14 */
    u16 heightLo;   /* 0x16 */
    u16 heightHi;   /* 0x18 */
    u8 pad1A[2];
    u16 bitCount;   /* 0x1C: 8 or 24 */
} BmpHeader;

char gMsgNotBmp[] = "This is not BMP image. @plBMPSetContextFromImage";
char gMsgBmpDepth[] = "Not support except 8bit or 24bit. @plCreateContextFromBMPImage";
void *flPS2GetSystemMemoryHandle(u32 size, s32 flag);
void *Mem_GetAddr(void *handle);
void Mem_Free(void *handle);
u8 gClutOrder[32] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
};

/* The palette of an 8-bit BMP as a palette handle (256 colours in the
 * GS's CLUT order, from BGRA). */
#ifdef VERSION_F2
s32 flReleasePaletteHandle_NOWAITDMA(u32 no);
#endif

extern TexRec flTexture[];       /* the texture records (mh2/texture.h gTexRecs) */
s32 flReleasePaletteHandle_NOWAITDMA(u32 handle);

#ifdef VERSION_F2
void gs_free_texture_handle(u32 handle);
#endif

/* Finds a free cell of the image heap, which has 64; NULL when all are used.
   Both games. */
static ObPoolSlot *pool_find_free_slot(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (gImageHeapCells[i].used == 0) {
            return &gImageHeapCells[i];
        }
    }
    return NULL;
}

/* Unlinks the image heap cell with the given id (the browser's BsMemFree, for this heap).
   Both games. */
void pool_free(s32 a0, s32 id) {
    ObPoolSlot *prev = gImageHeapCells;
    ObPoolSlot *c = prev;

    while (1) {
        if (c->next == gImageHeapEnd) {
            break;
        }
        c = prev->next;
        if (c->id == id) {
            c->used = 0;
            c->id = 0;
            prev->next = c->next;
            c->next = 0;
            break;
        }
        prev = c;
    }
}

/* match: reading the cell's address through this makes the call load it before the size
   Both games. */
static inline u32 U32Val(u32 v) {
    return v;
}

/* zlib's allocator for the image heap: the first gap between two cells of the list (in address order) that holds n
   bytes, rounded up to a multiple of 16 and always at least one byte more, gets a new cell; cleared. NULL when the
   list is full or no gap is big enough.
   Both games. */
void *zcalloc(void *opaque, u32 items, u32 size) {
    u32 n;
    ObPoolSlot *c;
    ObPoolSlot *nx;
    ObPoolSlot *slot;

    n = items * size;
    if (n == 0) {
        return NULL;
    }
    n += 0x10 - (n & 0xF);
    c = gImageHeapCells;
    while (1) {
        nx = c->next;
        if (n <= (u32)(nx->id - (c->id + c->used))) {
            slot = pool_find_free_slot();
            if (slot == NULL) {
                return NULL;
            }
            slot->used = n;
            slot->id = c->id + c->used;
            slot->next = c->next;
            c->next = slot;
            memset((void *)U32Val(slot->id), 0, slot->used);
            return (void *)slot->id;
        }
        if (nx == gImageHeapEnd) {
            return NULL;
        }
        c = nx;
    }
}

/* n bytes from the image heap, cleared.
   Both games. */
// src: MH2 0x007513D0
// src: MH1 0x005ED930
void *_png_malloc(u32 n) {
    return zcalloc(NULL, 1, n);
}

/* Reads n bytes of the file (fewer at its end) into dst; err -3 when
 * nothing is left. Returns the bytes read.
 * Both games. */
// src: MH2 0x007513F0
s32 Png_ReadInto(PngState *s, u8 *dst, s32 n) {
    s32 left = s->left;

    if (left == 0) {
        s->err = -3;
        return 0;
    }
    if (left < n) {
        n = left;
    }
    memcpy(dst, s->data + (s->size - left), n);
    s->left -= n;
    return n;
}

/* Reads n bytes of the file (fewer at its end): s->ptr points at them;
 * err -3 when nothing is left. Returns the bytes read.
 * Both games. */
// src: MH2 0x00751480
// src: MH1 0x005ED9E0
s32 _png_read_chunk(PngState *s, s32 n) {
    s32 left = s->left;

    if (left == 0) {
        s->err = -3;
        return 0;
    }
    if (left < n) {
        n = left;
    }
    s->ptr = s->data + (s->size - left);
    s->left -= n;
    return n;
}

/* Undoes a row's filter (the row's first byte): 1 Sub, 2 Up, 3 Average,
 * 4 Paeth; prev is the row above (zeros for the first row).
 * Both games. */
// src: MH2 0x007514E0
void Png_FilterRow(PngRowInfo *info, u8 *row, u8 *prev, s32 filter) {
    switch (filter) {
    case 0:
        break;
    case 1: {
        u32 i;
        u32 end = info->rowBytes;
        u32 bpp = (info->pixelBits + 7) >> 3;
        u8 *rp = row + bpp;
        u8 *lp = row;

        for (i = bpp; i < end; i++) {
            *rp = *rp + *lp++;
            rp++;
        }
        break;
    }
    case 2: {
        u32 i;
        u32 end = info->rowBytes;
        u8 *rp = row;
        u8 *pp = prev;

        for (i = 0; i < end; i++) {
            *rp = *rp + *pp++;
            rp++;
        }
        break;
    }
    case 3: {
        u32 i;
        u8 *rp = row;
        u8 *pp = prev;
        u8 *lp = row;
        u32 bpp = (info->pixelBits + 7) >> 3;
        u32 end = info->rowBytes - bpp;

        for (i = 0; i < bpp; i++) {
            u32 v = (u32)*pp++ >> 1;
            *rp = *rp + v;
            rp++;
        }
        for (i = 0; i < end; i++) {
            *rp = *rp + (*pp++ + *lp++) / 2;
            rp++;
        }
        break;
    }
    case 4: {
        u32 i;
        u8 *rp = row;
        u8 *pp = prev;
        u8 *lp = row;
        u8 *cp = prev;
        u32 bpp = (info->pixelBits + 7) >> 3;
        u32 end = info->rowBytes - bpp;

        for (i = 0; i < bpp; i++) {
            *rp = *rp + *pp++;
            rp++;
        }
        for (i = 0; i < end; i++) {
            s32 a, b, c, pa, pb, pc, p;

            b = *pp++;
            c = *cp++;
            a = *lp++;
            p = b - c;
            pc = a - c;
            pa = p < 0 ? -p : p;
            pb = pc < 0 ? -pc : pc;
            pc = (p + pc) < 0 ? -(p + pc) : p + pc;
            p = (pa <= pb && pa <= pc) ? a : (pb <= pc) ? b : c;
            *rp = *rp + p;
            rp++;
        }
        break;
    }
    default:
        *row = 0;
        break;
    }
}

/* Sets up the rows: the row buffer (32 bytes of room before it) and the
 * previous row (zeros).
 * Both games. */
// src: MH2 0x00751C60
// src: MH1-SYM lobby 0x005EE1C0
void _png_read_start_row(void) {
    u32 n;
    u8 depth;

    gPng.zs.avail_in = 0;
    gPng.rows = gPng.height;
    gPng.rowWidth = gPng.width;
    gPng.rowSize = gPng.rowBytes + 1;
    depth = gPng.pixelBits;
    n = (gPng.width + 7) & ~7;
    n = ((n * depth + 7) >> 3) + 1 + ((depth + 7) >> 3);
    gPng.rowAlloc = _png_malloc(n + 64);
    gPng.row = gPng.rowAlloc + 32;
    gPng.prevRow = _png_malloc(gPng.rowBytes + 1);
    memset(gPng.prevRow, 0, gPng.rowBytes + 1);
    gPng.started = 1;
}

/* The next row: after the last one, zlib is reset.
   Both games. */
// src: MH2 0x00751D50
// src: MH1-SYM lobby 0x005EE2B0
void _png_read_finish_row(void) {
    gPng.rowNo++;
    if (gPng.rowNo >= gPng.rows) {
        inflateReset(&gPng.zs);
    }
}

/* A texture width for an image w wide (see Img_TexSize); 8-bit images
 * not 32 or 64 high are at least 128 wide.
 * Both games. */
// src: MH2 0x007520C0
s32 Img_TexWidth(s32 w, s32 h) {
    s32 r;

    if (gPng.pixelBits != 8 || h == 32 || h == 64) {
        return Img_TexSize(w);
    }
    switch (w) {
    default:
        if (w < 128) {
            r = 128;
        } else if (w < 256) {
            r = 256;
        } else {
            r = 512;
        }
        return r;
    case 512:
    case 256:
    case 128:
        return w;
    }
}

/* A texture size for n: n itself for 32 .. 512, else the next of them.
   Both games. */
// src: MH2 0x00752860
static s32 Img_TexSize(s32 n) {
    s32 r;

    switch (n) {
    default:
        if (n < 32) {
            r = 32;
        } else if (n < 64) {
            r = 64;
        } else if (n < 128) {
            r = 128;
        } else if (n < 256) {
            r = 256;
        } else {
            r = 512;
        }
        return r;
    case 512:
    case 256:
    case 128:
    case 64:
    case 32:
        return n;
    }
}

/* Describes a BMP (8-bit palette or 24-bit RGB) in img; 0 when it is neither.
   Both games. */
// src: MH2 0x00753040
s32 plBMPSetContextFromImage(Image *img, BmpHeader *bmp) {
    u16 bits;

    if (bmp->type != 0x4D42) {
        plReport(gMsgNotBmp /* "This is not BMP image. @plBMPSetContextFromImage" */);
        return 0;
    }
    img->width = bmp->widthLo | (bmp->widthHi << 16);
    img->height = bmp->heightLo | (bmp->heightHi << 16);
    bits = bmp->bitCount;
    if (bits != 24 && bits != 8) {
        plReport(gMsgBmpDepth /* "Not support except 8bit or 24bit. @plCreateContextFromBMPImage" */);
        return 0;
    }
    img->flags = 0;
    if (bits == 24) {
        img->bpp = 3;
        img->pitch = img->width * 3;
        IMAGE_RGB888(img);
    } else {
        img->flags |= IMAGE_INDEXED;
        img->bpp = 1;
        img->pitch = img->bpp * img->width;
        img->r.shift = 0;
        img->r.bits = 0;
        img->r.mask = 0;
        img->g.shift = 0;
        img->g.bits = 0;
        img->g.mask = 0;
        img->b.shift = 0;
        img->b.bits = 0;
        img->b.mask = 0;
        img->a.shift = 0;
        img->a.bits = 0;
        img->a.mask = 0;
    }
    return 1;
}

/* The pixels of the BMP at p; NULL when it is not one.
   Both games. */
u8 *bmp_pixel_data_offset(u8 *p) {
    if (((BmpHeader *)p)->type != 0x4D42) {
        return NULL;
    }
    return p + (*(u16 *)(p + 0xA) | (*(u16 *)(p + 0xC) << 16));
}

/* Copies a BMP's bottom-up pixels (24-bit BGR as RGB, or 8-bit indices) into img, rows padded to 4 bytes; zeros
   past the source's w by h.
   Both games. */
void copy_bmp_rows_bottom_up(Image *img, u8 *dst, u8 *src, s32 depth, u16 w, u16 h, BmpHeader *bmp) {
    s32 pad;
    s32 x;
    s32 y;
    s32 stride;
    u8 *p;
    u8 b;
    u8 g;
    u8 r;

    switch (depth) {
    case 24:
        pad = w % 4;
        stride = w * 3 + pad;
        for (y = 0; y < img->height; y++) {
            if (h <= y) {
                for (x = 0; x < img->width; x++) {
                    dst[0] = 0;
                    dst[1] = 0;
                    dst[2] = 0;
                    dst += 3;
                }
            } else {
                for (x = 0; x < img->width; x++) {
                    if (w <= x) {
                        dst[0] = 0;
                        dst[1] = 0;
                        dst[2] = 0;
                        dst += 3;
                    } else {
                        p = src + x * 3 + stride * (h - 1 - y);
                        b = p[0];
                        g = p[1];
                        r = p[2];
                        dst[0] = r;
                        dst[1] = g;
                        dst[2] = b;
                        dst += 3;
                    }
                }
            }
        }
        break;
    case 8:
        stride = w % 4;
        if (stride != 0) {
            stride = 4 - stride;
        }
        stride += w;
        for (y = 0; y < img->height; y++) {
            if (h <= y) {
                for (x = 0; x < img->width; x++) {
                    *dst++ = 0;
                }
            } else {
                for (x = 0; x < img->width;) {
                    if (w <= x) {
                        for (; x < img->width; x++) {
                            *dst++ = 0;
                        }
                        break;
                    } else {
                        /* match: src + x before the row offset; as src[x + ...] mwcc adds the row first */
                        *dst++ = *(u8 *)((u32)(src + x) + stride * (h - 1 - y));
                        x++;
                    }
                }
            }
        }
        break;
    }
}

/* Copies a BMP picture's palette into a free palette slot in video memory; returns the slot's handle, 0 when none is
   free.
   Both games. */
u32 upload_bmp_palette_to_clut(s32 mode, u8 *bmp) {
    Image img;
    u32 handle;
    TexRec *t;
    u8 *pal;
    u8 *src;
    s32 i;
    u8 *p;

    handle = Pal_FindFree();
    /* @bug: Pal_FindFree gives 0x101 << 16 when all 256 palette records are in use, never 0, so this test cannot catch
       a full table (as in flCreateTextureHandle). */
    if (handle == 0) {
        return handle;
    }
    t = &gPalRecs[((handle & 0xFFFF0000) >> 16) - 1];
    img.flags = 0;
    img.bpp = 4;
    IMAGE_RGBA8888(&img);
    IMAGE_GS_ORDER_32(&img);
    img.width = 0x100;
    img.height = 1;
    img.pitch = img.bpp * img.width;
    Pal_SetupRec(&img, handle, mode);
    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
#ifdef VERSION_F2
    if (t->mem == NULL) {
        flReleasePaletteHandle_NOWAITDMA((handle & 0xFFFF0000) >> 16);
        return 0;
    }
#endif
    pal = Mem_GetAddr(t->mem);
    src = bmp + 54; /* past the BMP file and picture headers */
    for (i = 0; i < 256; i++) {
        p = pal + (u16)((u16)((i & 0xE0) + gClutOrder[i & 0x1F]) * 4);
        p[2] = src[0];
        p[1] = src[1];
        p[0] = src[2];
        p[3] = 0x80;
        src += 4;
    }
    Pal_Upload(handle, mode);
#ifndef VERSION_F2
    Mem_Free(t->mem);
#endif
    return handle;
}

#ifndef VERSION_F2
/* What the PNG reader keeps of the picture being read (from 0x6B8594). */
typedef struct {
    u8 hasTrns;         /* 0x00: the picture has a transparency chunk */
    u8 pad1[0x8B];
    u8 *pal;            /* 0x8C (0x6B8620): its palette, red, green and blue */
    u16 count;          /* 0x90: its colours */
    u8 pad92[2];
    u8 *trns;           /* 0x94: the transparency chunk, an alpha a colour */
    u16 ntrns;          /* 0x98: its length */
} PngPicture;
extern PngPicture D_006B8594;

/* As upload_bmp_palette_to_clut, for the PNG being read: copies its palette into a free palette slot in video memory,
   each colour opaque unless the transparency chunk gives it an alpha other than 0xFF (then fully clear); returns the
   slot's handle, 0 when none is free.
   File 1 only. */
#ifdef NON_MATCHING /* 127 of 127 words, 37 differ: the loop counter and the palette pointer sit one register later, and the
                       colour copy is scheduled before the slot address */
u32 upload_png_palette_with_clut_swizzle_and_binary_transparency(s32 mode) {
    Image img;
    u32 handle;
    TexRec *t;
    u8 *pal;
    u8 *src;
    u16 i;
    u8 *p;

    handle = Pal_FindFree();
    if (handle == 0) {
        return handle;
    }
    t = &gPalRecs[((handle & 0xFFFF0000) >> 16) - 1];
    img.flags = 0;
    img.bpp = 4;
    IMAGE_RGBA8888(&img);
    IMAGE_GS_ORDER_32(&img);
    img.width = 0x100;
    img.height = 1;
    img.pitch = img.bpp * img.width;
    Pal_SetupRec(&img, handle, mode);
    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
    pal = Mem_GetAddr(t->mem);
    src = D_006B8594.pal;
    for (i = 0; i < D_006B8594.count; i++) {
        p = pal + (u16)((u16)((i & 0xE0) + gClutOrder[i & 0x1F]) * 4);
        p[0] = src[0];
        p[1] = src[1];
        p[2] = src[2];
        src += 3;
        if (D_006B8594.hasTrns) {
            if (i < D_006B8594.ntrns && D_006B8594.trns[i] != 0xFF) {
                p[3] = 0;
            } else {
                p[3] = 0x80;
            }
        } else {
            p[3] = 0x80;
        }
    }
    Pal_Upload(handle, mode);
    Mem_Free(t->mem);
    return handle;
}
#endif
#endif
/* Makes a texture (and, for an 8-bit picture, a palette) from a BMP picture and returns its handle: -1 when none is
   free or the picture cannot be used, -2 when it is not a BMP, -3 when there is no texture information.
   Both games. */
/* match: Img_TexSize is static above, so mwcc keeps &img.height in t0 across its call.
   Both games. */
s32 load_bmp_texture(u8 *bmp, s32 mode, u16 *w, u16 *h) {
    Image img;
    u16 width;
    u16 height;
    u32 handle;
    TexRec *t;
    s32 bits;
    u32 pal;

    handle = Tex_FindFree();
    /* @bug: Tex_FindFree gives 0x101 when all 256 texture records are in use, never 0, so this test cannot catch a
       full table (as in flCreateTextureHandle). */
    if (handle == 0) {
        return -1;
    }
    t = &flTexture[(handle & 0xFFFF) - 1];
    if (plBMPSetContextFromImage(&img, (BmpHeader *)bmp) == 0) {
        return -2;
    }
    width = img.width;
    height = img.height;
    img.height = Img_TexSize(img.height);
    img.width = Img_TexWidth(img.width, img.height);
    if (flPS2GetTextureInfoFromContext(&img, 1, handle, mode) == 0) {
        return -3;
    }
    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
#ifdef VERSION_F2
    if (t->mem == NULL) {
        gs_free_texture_handle(handle);
        return -1;
    }
#endif
    copy_bmp_rows_bottom_up(&img, Mem_GetAddr(t->mem), bmp_pixel_data_offset(bmp),
        bits = ((BmpHeader *)bmp)->bitCount, width, height, (BmpHeader *)bmp);
    flPS2CreateTextureHandle(handle, mode);
#ifdef VERSION_F2
    /* File 2 keeps the pixels when it succeeds and gives up when the palette fails */
    if (bits == 8) {
        pal = upload_bmp_palette_to_clut(mode, bmp);
        if (pal == 0) {
            Mem_Free(t->mem);
            gs_free_texture_handle(handle);
            return -1;
        }
        handle |= pal;
    }
#else
    if (t->mode != 4 && bits == 8) {
        handle |= upload_bmp_palette_to_clut(mode, bmp);
    }
    Mem_Free(t->mem);
    if (t->mode == 4) {
        flReleaseTextureHandle_NOWAITDMA(handle & 0xFFFF);
        pal = (handle & 0xFFFF0000) >> 16;
        if (pal != 0) {
            flReleasePaletteHandle_NOWAITDMA(pal);
        }
        return -1;
    }
#endif
    *w = width;
    *h = height;
    return handle;
}
