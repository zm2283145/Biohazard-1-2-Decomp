/* BOTH GAMES | online > lobby > web pages > pictures > png_and_bmp.c */
/* NETWK.BIN: unpacks PNG and BMP pictures and makes textures of them.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/image_decode.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define zcalloc _zlib_calloc
#define Mem_GetAddr flPS2GetSystemBuffAdrs
#define Mem_Free flPS2ReleaseSystemMemory
#define Pal_SetupRec flPS2GetPaletteInfoFromContext
#define Pal_Upload flPS2CreatePaletteHandle
#ifdef VERSION_F2
#define _png_free_all ImageHeap_Init
#endif

#include "capcom/common_9.h"
#include "netwk_ver.h"
#include "capcom/html.h"
#include "capcom/texture.h"
#include "capcom/heap.h"
#include "online_lobby_menus_decls.h"
#include "netwk_ext_decls.h"
#include "capcom/mem_util.h"
#include "netwk_cnfwork.h"
#include "mcjob.h"
#include "png_and_bmp_decls.h"

/* A cell of the image heap's list (the same shape as the browser's NetMemCell). */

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

/* The chunk names and the signature, compared with memcmp (MH2's names), and the PNG reader's messages. */
const char gPngIHDR[8] = "IHDR";
const char gPngIDAT[8] = "IDAT";
const char gPngIEND[8] = "IEND";
const char gPngtRNS[8] = "tRNS";
const u8 gPngSignature[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
const char gPngPLTE[16] = "PLTE";
const char gMsgNotPng[56] = "This is not PNG image. @plPNGSetContextFromImage";
const char gZlibVersion[8] = "1.1.4";
const char gMsgPngFormat[64] = "format not support %d %d. @plPNGSetContextFromImage";
char gMsgNotBmp[] = "This is not BMP image. @plBMPSetContextFromImage";
char gMsgBmpDepth[] = "Not support except 8bit or 24bit. @plCreateContextFromBMPImage";
u8 gClutOrder[32] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
};

/* The palette of an 8-bit BMP as a palette handle (256 colours in the
 * GS's CLUT order, from BGRA). */

#ifdef VERSION_F2
#endif

/* Finds a free cell of the image heap, which has 64; NULL when all are used.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
static inline u32 U32Val(u32 v) {
    return v;
}

/* zlib's allocator for the image heap: the first gap between two cells of the list (in address order) that holds n
   bytes, rounded up to a multiple of 16 and always at least one byte more, gets a new cell; cleared. NULL when the
   list is full or no gap is big enough.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x007513D0
// src: MH1 0x005ED930
void *_png_malloc(u32 n) {
    return zcalloc(NULL, 1, n);
}

/* Reads n bytes of the file (fewer at its end) into dst; err -3 when
 * nothing is left. Returns the bytes read.
 * File 1 JP/US + File 2 only.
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

/* Reads n raw bytes of the file (fewer at its end), not a PNG chunk as Capcom's name says: s->ptr points at them;
 * err -3 when nothing is left. Returns the bytes read.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x00751480
// src: MH1 0x005ED9E0
static s32 _png_read_chunk(PngState *s, s32 n) {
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
 * File 1 JP/US + File 2 only.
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
 * File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00751D50
// src: MH1-SYM lobby 0x005EE2B0
void _png_read_finish_row(void) {
    gPng.rowNo++;
    if (gPng.rowNo >= gPng.rows) {
        inflateReset(&gPng.zs);
    }
}

/* A big-endian u32 of a PNG. */
#define PNG_U32(p) (((p)[0] << 24) + ((p)[1] << 16) + ((p)[2] << 8) + (p)[3])

/* Reads the next row of the picture into dst (libpng's png_read_row): IDAT data through zlib, then the row's filter
   undone.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 Png_ReadRow (mh2-decomp image_decode.c, CC0): the same steps
void Png_DecodeIdat(u8 *dst) {
    s32 ret;

    if (!gPng.started) {
        _png_read_start_row();
    }
    gPng.zs.next_out = gPng.row;
    gPng.zs.avail_out = gPng.rowSize;
    do {
        if (gPng.zs.avail_in == 0) {
            while (!gPng.idatLeft) {
                _png_read_chunk(&gPng, 4);
                _png_read_chunk(&gPng, 4);
                gPng.idatLeft = PNG_U32(gPng.ptr);
                _png_read_chunk(&gPng, 4);
                if (memcmp(gPng.ptr, gPngIDAT, 4) != 0) {
                    if (memcmp(gPng.ptr, gPngIEND, 4) == 0) {
                        goto done;
                    }
                    _png_read_chunk(&gPng, gPng.idatLeft);
                    gPng.idatLeft = 0;
                }
                if (gPng.err) {
                    goto done;
                }
            }
            gPng.zs.avail_in = gPng.zbufSize;
            gPng.zs.next_in = gPng.zbuf;
            if (gPng.idatLeft < gPng.zbufSize) {
                gPng.zs.avail_in = gPng.idatLeft;
            }
            Png_ReadInto(&gPng, gPng.zbuf, gPng.zs.avail_in);
            if (gPng.err) {
                goto done;
            }
            gPng.idatLeft -= gPng.zs.avail_in;
        }
        ret = inflate_blocks_statemachine(&gPng.zs, Z_PARTIAL_FLUSH);
        if (ret == Z_STREAM_END) {
            break;
        }
        if (ret < 0) {
            gPng.err = ret;
            return;
        }
    } while (gPng.zs.avail_out);
done:
    gPng.rowInfo.colorType = gPng.colorType;
    gPng.rowInfo.width = gPng.rowWidth;
    gPng.rowInfo.channels = gPng.channels;
    gPng.rowInfo.bitDepth = gPng.bitDepth;
    gPng.rowInfo.pixelBits = gPng.pixelBits;
    gPng.rowInfo.rowBytes = (gPng.rowInfo.width * gPng.rowInfo.pixelBits + 7) >> 3;
    if (((char *)gPng.row)[0]) {
        Png_FilterRow(&gPng.rowInfo, gPng.row + 1, gPng.prevRow + 1, ((char *)gPng.row)[0]);
    }
    memcpy(gPng.prevRow, gPng.row, gPng.rowBytes + 1);
    memcpy(dst, gPng.row + 1, (gPng.width * gPng.rowInfo.pixelBits + 7) >> 3);
    _png_read_finish_row();
}

/* A texture width for an image w wide (see Img_TexSize); 8-bit images
 * not 32 or 64 high are at least 128 wide.
 * File 1 JP/US + File 2 only.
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

/* Checks a PNG's signature, sets up zlib, reads the chunks up to IDAT (IHDR, PLTE, tRNS) and describes the picture
   in img, its sizes rounded up for a texture (8-bit palette or 32-bit RGBA); 0 when it is not a PNG this reads.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 plPNGSetContextFromImage (mh2-decomp image_decode.c, CC0): the same steps
s32 plPNGSetContextFromImage(Image *img, u8 *data) {
    u32 len;
    s32 ct;

    if (memcmp(data, gPngSignature, 8) != 0) {
        plReport(gMsgNotPng);
        return 0;
    }
    gPng.zbufSize = 0x2100;
    gPng.zbuf = _png_malloc(gPng.zbufSize);
    gPng.zs.opaque = &gPng;
    switch (inflateInit_(&gPng.zs, gZlibVersion, sizeof(z_stream))) {
    case Z_OK:
        break;
    case Z_MEM_ERROR:
    case Z_STREAM_ERROR:
    case Z_VERSION_ERROR:
    default:
        return 0;
    }
    gPng.data = data;
    gPng.zs.next_out = gPng.zbuf;
    gPng.zs.avail_out = gPng.zbufSize;
    _png_read_chunk(&gPng, 8);
    do {
        _png_read_chunk(&gPng, 4);
        len = PNG_U32(gPng.ptr);
        _png_read_chunk(&gPng, 4);
        if (memcmp(gPng.ptr, gPngIHDR, 4) == 0) {
            _png_read_chunk(&gPng, 13);
            gPng.width = PNG_U32(gPng.ptr);
            gPng.height = PNG_U32(gPng.ptr + 4);
            gPng.bitDepth = gPng.ptr[8];
            gPng.colorType = gPng.ptr[9];
            gPng.compression = gPng.ptr[10];
            gPng.filterMethod = gPng.ptr[11];
            gPng.interlace = gPng.ptr[12];
            _png_read_chunk(&gPng, 4);
            switch (gPng.colorType) {
            case 0:
            case 3:
                gPng.channels = 1;
                break;
            case 2:
                gPng.channels = 3;
                break;
            case 4:
                gPng.channels = 2;
                break;
            case 6:
                gPng.channels = 4;
                break;
            }
            gPng.pixelBits = gPng.bitDepth * gPng.channels;
            gPng.rowBytes = (gPng.width * gPng.pixelBits + 7) >> 3;
        } else if (memcmp(gPng.ptr, gPngtRNS, 4) == 0) {
            if (gPng.colorType == 2) {
                _png_read_chunk(&gPng, len);
                gPng.hasTrns = 1;
                gPng.trnsR = (gPng.ptr[0] << 8) + gPng.ptr[1];
                gPng.trnsG = (gPng.ptr[2] << 8) + gPng.ptr[3];
                gPng.trnsB = (gPng.ptr[4] << 8) + gPng.ptr[5];
            } else if (gPng.colorType == 3) {
                gPng.trns = gPng.ptr + 4;
                gPng.hasTrns = 1;
                _png_read_chunk(&gPng, len);
                gPng.trnsCount = len;
            }
            _png_read_chunk(&gPng, 4);
        } else if (memcmp(gPng.ptr, gPngIEND, 4) == 0) {
            break;
        } else if (memcmp(gPng.ptr, gPngIDAT, 4) == 0) {
            gPng.idatLeft = len;
            break;
        } else if (memcmp(gPng.ptr, gPngPLTE, 4) == 0) {
            gPng.palette = gPng.ptr + 4;
            _png_read_chunk(&gPng, len);
            gPng.paletteCount = len / 3;
            _png_read_chunk(&gPng, 4);
        } else {
            _png_read_chunk(&gPng, len);
            _png_read_chunk(&gPng, 4);
        }
    } while (!gPng.err);
    if (gPng.err != 0) {
        return 0;
    }
    if (gPng.bitDepth != 8 || gPng.width > 0x100 || gPng.height > 0x100 ||
        ((ct = gPng.colorType & 7) != 2 && gPng.pixelBits != 24 && ct != 3 && gPng.pixelBits != 8)) {
        plReport(gMsgPngFormat, gPng.colorType, gPng.bitDepth);
        return 0;
    }
    img->width = gPng.width;
    img->height = gPng.height;
    img->height = Img_TexSize(img->height);
    img->width = Img_TexWidth(img->width, img->height);
    img->flags = 0;
    if (gPng.pixelBits != 8) {
        img->bpp = 4;
        img->pitch = img->width * 4;
        IMAGE_RGBA8888(img);
        IMAGE_GS_ORDER_32(img);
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

/* A texture size for n: n itself for 32 .. 512, else the next of them.
   File 1 JP/US + File 2 only.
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

/* Reads the picture's rows into dst, a texture of img's size: 8-bit indices, or RGB with alpha 0x80 (0 for tRNS's
   colour); the rest of the texture is cleared.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 Png_ReadImage (mh2-decomp image_decode.c, CC0): the same steps
void Png_ReadImage(Image *img, u8 *dst) {
    u8 *row;
    u8 *src;
    s32 y;
    s32 x;
    u8 r;
    u8 g;
    u8 b;

    row = _png_malloc(gPng.rowBytes + 1);
    switch (gPng.pixelBits) {
    case 24:
        for (y = 0; y < img->height; y++) {
            if (gPng.height <= y) {
                for (x = 0; x < img->width; x++) {
#ifdef VERSION_F2_PAL
                    *dst++ = 0;
                    *dst++ = 0;
                    *dst++ = 0;
                    *dst++ = 0x80;
#else
                    dst[0] = 0;
                    dst[1] = 0;
                    dst[2] = 0;
                    dst[3] = 0x80;
                    dst += 4;
#endif
                }
            } else {
                Png_DecodeIdat(row);
                if (gPng.err) {
                    return;
                }
                src = row;
                for (x = 0; x < img->width; x++) {
                    if (gPng.width <= x) {
                        for (; x < img->width; x++) {
#ifdef VERSION_F2_PAL
                            *dst++ = 0;
                            *dst++ = 0;
                            *dst++ = 0;
                            *dst++ = 0x80;
#else
                            dst[0] = 0;
                            dst[1] = 0;
                            dst[2] = 0;
                            dst[3] = 0x80;
                            dst += 4;
#endif
                        }
                        break;
                    }
#ifdef VERSION_F2_PAL
                    r = *src++;
                    g = *src++;
                    b = *src++;
                    *dst++ = r;
                    *dst++ = g;
                    *dst++ = b;
                    if (gPng.hasTrns) {
                        if (gPng.trnsR == r && gPng.trnsG == g && gPng.trnsB == b) {
                            *dst++ = 0;
                        } else {
                            *dst++ = 0x80;
                        }
                    } else {
                        *dst++ = 0x80;
                    }
#else
                    r = src[0];
                    g = src[1];
                    b = src[2];
                    dst[0] = r;
                    dst[1] = g;
                    dst[2] = b;
                    src += 3;
                    if (gPng.hasTrns) {
                        if (gPng.trnsR == r && gPng.trnsG == g && gPng.trnsB == b) {
                            dst[3] = 0;
                            dst += 4;
                        } else {
                            dst[3] = 0x80;
                            dst += 4;
                        }
                    } else {
                        dst[3] = 0x80;
                        dst += 4;
                    }
#endif
                }
            }
        }
        break;
    case 8:
        for (y = 0; y < img->height; y++) {
            if (gPng.height <= y) {
                for (x = 0; x < img->width; x++) {
                    *dst++ = 0;
                }
            } else {
                Png_DecodeIdat(row);
                if (gPng.err) {
                    return;
                }
                src = row;
                for (x = 0; x < img->width; x++) {
                    if (gPng.width <= x) {
                        for (; x < img->width; x++) {
                            *dst++ = 0;
                        }
                        break;
                    }
                    *dst++ = *src++;
                }
            }
        }
        break;
    }
}

/* Makes a texture of a PNG picture of size bytes: reads its chunks, unpacks its rows into the texture's memory and, for
   an 8-bit picture, uploads its palette; gives the texture handle (the palette's in the high half) and the picture's
   size, or -1 (no free texture), -2 (not a PNG this reads, or bad data) or -3. File 1 gives the texture back at once
   when its record is of mode 4; File 2 instead gives up when the memory or the palette fails.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 Png_CreateTexture (mh2-decomp, CC0): the same steps
s32 load_png_texture(u8 *data, s32 size, s32 mode, u16 *w, u16 *h) {
    Image img;
    u32 handle;
    TexRec *t;
    u32 pal;

    Img_InitHeap();
    memset(&gPng, 0, sizeof(PngState));
    gPng.size = size;
    gPng.left = size;
    gPng.ptr = NULL;
    handle = Tex_FindFree();
    if (handle == 0) {
        return -1;
    }
    t = &flTexture[(handle & 0xFFFF) - 1];
    if (plPNGSetContextFromImage(&img, data) == 0) {
        _png_free_all();
        return -2;
    }
    if (flPS2GetTextureInfoFromContext(&img, 1, handle, mode) == 0) {
        _png_free_all();
        return -3;
    }
    t->mem = flPS2GetSystemMemoryHandle(t->size, 2);
#ifdef VERSION_F2
    if (t->mem == NULL) {
        _png_free_all();
        gs_free_texture_handle(handle);
        return -1;
    }
#endif
    Png_ReadImage(&img, Mem_GetAddr(t->mem));
    if (gPng.err) {
        inflateEnd(&gPng.zs);
        _png_free_all();
        Mem_Free(t->mem);
#ifdef VERSION_F2
        gs_free_texture_handle(handle);
#endif
        return -2;
    }
    flPS2CreateTextureHandle(handle, mode);
#ifdef VERSION_F2
    if (gPng.pixelBits == 8) {
        pal = Png_CreatePalette(mode);
        if (pal == 0) {
            inflateEnd(&gPng.zs);
            _png_free_all();
            Mem_Free(t->mem);
            gs_free_texture_handle(handle);
            return -1;
        }
        handle |= pal;
    }
    inflateEnd(&gPng.zs);
    _png_free_all();
#else
    if (t->mode != 4 && gPng.pixelBits == 8) {
        handle |= Png_CreatePalette(mode);
    }
    inflateEnd(&gPng.zs);
    _png_free_all();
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
    *w = gPng.width;
    *h = gPng.height;
    return handle;
}

/* Describes a BMP (8-bit palette or 24-bit RGB) in img; 0 when it is neither.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
u8 *bmp_pixel_data_offset(u8 *p) {
    if (((BmpHeader *)p)->type != 0x4D42) {
        return NULL;
    }
    return p + (*(u16 *)(p + 0xA) | (*(u16 *)(p + 0xC) << 16));
}

/* Copies a BMP's bottom-up pixels (24-bit BGR as RGB, or 8-bit indices) into img, rows padded to 4 bytes; zeros
   past the source's w by h.
   File 1 JP/US + File 2 only.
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
#ifdef VERSION_F2_PAL
                    *dst++ = 0;
                    *dst++ = 0;
                    *dst++ = 0;
#else
                    dst[0] = 0;
                    dst[1] = 0;
                    dst[2] = 0;
                    dst += 3;
#endif
                }
            } else {
                for (x = 0; x < img->width; x++) {
                    if (w <= x) {
#ifdef VERSION_F2_PAL
                        *dst++ = 0;
                        *dst++ = 0;
                        *dst++ = 0;
#else
                        dst[0] = 0;
                        dst[1] = 0;
                        dst[2] = 0;
                        dst += 3;
#endif
                    } else {
                        p = src + x * 3 + stride * (h - 1 - y);
#ifdef VERSION_F2_PAL
                        b = *p++;
                        g = *p++;
                        r = *p;
                        *dst++ = r;
                        *dst++ = g;
                        *dst++ = b;
#else
                        b = p[0];
                        g = p[1];
                        r = p[2];
                        dst[0] = r;
                        dst[1] = g;
                        dst[2] = b;
                        dst += 3;
#endif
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
   File 1 JP/US + File 2 only.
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
#ifdef VERSION_F2_PAL
        p[2] = *src++;
        p[1] = *src++;
        p[0] = *src++;
        p[3] = 0x80;
        src++;
#else
        p[2] = src[0];
        p[1] = src[1];
        p[0] = src[2];
        p[3] = 0x80;
        src += 4;
#endif
    }
    Pal_Upload(handle, mode);
#ifndef VERSION_F2
    Mem_Free(t->mem);
#endif
    return handle;
}

#pragma push
#pragma optimization_level 4
/* The palette of an 8-bit PNG as a palette handle: 256 colours in the GS's CLUT order, transparent where the tRNS
   chunk says so.
   match: built at optimization level 4 (the masked colour number is shared between the loop test and the body).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 src/lobby/image_decode.c Png_CreatePalette (mh2-decomp, CC0)
u32 Png_CreatePalette(s32 mode) {
    Image img;
    u32 handle;
    TexRec *t;
    u8 *pal;
    u8 *src;
    u8 *p;
    u16 i;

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
#ifdef VERSION_F2
    if (t->mem == NULL) {
        flReleasePaletteHandle_NOWAITDMA((handle & 0xFFFF0000) >> 16);
        return 0;
    }
#endif
    pal = Mem_GetAddr(t->mem);
    src = gPng.palette;
    for (i = 0; i < gPng.paletteCount; i++) {
        p = pal + (u16)((u16)((i & 0xE0) + gClutOrder[i & 0x1F]) * 4);
#ifdef VERSION_F2_PAL
        p[0] = *src++;
        p[1] = *src++;
        p[2] = *src++;
#else
        p[0] = src[0];
        p[1] = src[1];
        p[2] = src[2];
        src += 3;
#endif
        if (gPng.hasTrns) {
            if (i < gPng.trnsCount && gPng.trns[i] != 0xFF) {
                p[3] = 0;
            } else {
                p[3] = 0x80;
            }
        } else {
            p[3] = 0x80;
        }
    }
    Pal_Upload(handle, mode);
#ifndef VERSION_F2
    Mem_Free(t->mem);
#endif
    return handle;
}
#pragma pop

/* Makes a texture (and, for an 8-bit picture, a palette) from a BMP picture and returns its handle: -1 when none is
   free or the picture cannot be used, -2 when it is not a BMP, -3 when there is no texture information.
   File 1 JP/US + File 2 only.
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

#ifndef VERSION_F2
/* Loads the network settings from the memory card, a step a frame: checks the card in the port in unk79, loads the
   file and unpacks the settings; on an error it shows the message for it (no card, no file, a broken save) for a
   while or until the player confirms. Returns 1 when loaded, -1 when it gave up, 0 while working.
   wait holds the card job's result, and the error steps count down wait, not timer, before their message's wait.
   File 1 JP/US only.
   File 1 only. */
// src: MH1 NetAutoLoad (mh1-xbox netfile2l.c): the same steps for one card port
s32 NetAutoLoad(void) {
    s32 r = 0;
    u8 u;

    switch (net_common_w.sub) {
    case 0:
#ifdef VERSION_F1_US
        net_common_w.timer = 20;
        net_common_w.sub++;
        net_common_w.unk3 = 0;
        net_common_w.unk79 = 0;
        err_status_no_card = 0;
        err_status_no_file = 0;
        err_status_ng_err = 0;
#else
        net_common_w.timer = 20;
        net_common_w.unk3 = 0;
        err_status_no_card = 0;
        net_common_w.sub++;
        err_status_no_file = 0;
        net_common_w.unk79 = 0;
        err_status_ng_err = 0;
#endif
        McActInit(0);
        break;
    case 1:
        Ncm_mssage_disp_req(NET_MSG(0x7B));
        if (--net_common_w.timer > 0) {
            net_common_w.sub++;
            McActSave0Set(net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000, 1);
        }
        break;
    case 2:
        Ncm_mssage_disp_req(NET_MSG(0x7B));
        McActMain();
        net_common_w.wait = McActResult();
        switch (net_common_w.wait) {
        case -251:
        case 0:
            net_common_w.sub++;
            net_common_w.timer = 20;
        case -1:
            return 0;
        case -255:
            err_status_no_card |= 1 << net_common_w.unk79;
            break;
        case -254:
        case -253:
        case -252:
            err_status_no_file |= 1 << net_common_w.unk79;
            break;
        case -256:
            err_status_ng_err |= 1 << net_common_w.unk79;
            break;
        }
        if (err_status_no_card == 1) {
            net_common_w.sub = 10;
            net_common_w.timer = 20;
        } else if ((err_status_no_card | err_status_no_file) == 1) {
            net_common_w.sub = 20;
            net_common_w.timer = 20;
        } else {
            net_common_w.unk79 = ((err_status_ng_err & 1) != 0) ^ 1;
            net_common_w.sub = 40;
            net_common_w.timer = 20;
        }
        break;
    case 3:
        Ncm_mssage_disp_req(NET_MSG(0x7C));
        if (--net_common_w.timer > 0) {
            net_common_w.sub++;
            McActLoadSet(net_common_w.unk79, gOptionsWorkMemory[0] + 0x31F000);
        }
        break;
    case 4:
        McActMain();
        net_common_w.wait = McActResult();
        switch (net_common_w.wait) {
        case 0:
            if (NetSettings_Unpack() == 0) {
                u = net_common_w.sub;
                net_common_w.timer = 300;
                net_common_w.sub = u + 1;
            case -1:
                return 0;
            }
            goto e256;
        case -255:
            net_common_w.sub = 10;
            net_common_w.timer = 20;
            break;
        case -254:
        case -253:
        case -252:
            net_common_w.sub = 20;
            net_common_w.timer = 20;
            break;
        case -256:
        e256:
            net_common_w.sub = 30;
            net_common_w.timer = 20;
            break;
        }
        break;
    case 5:
        Ncm_mssage_disp_req(NET_MSG(0x7D));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xF0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 6:
        r = 1;
        break;
    case 10:
        Ncm_mssage_disp_req(NET_MSG(0x80));
        if (--net_common_w.wait <= 0) {
            u = net_common_w.sub;
            net_common_w.timer = 300;
            net_common_w.sub = u + 1;
        }
        break;
    case 11:
        Ncm_mssage_disp_req(NET_MSG(0x80));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xF0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 12:
        r = -1;
        break;
    case 20:
        Ncm_mssage_disp_req(NET_MSG(0x7F));
        if (--net_common_w.wait <= 0) {
            u = net_common_w.sub;
            net_common_w.timer = 300;
            net_common_w.sub = u + 1;
        }
        break;
    case 21:
        Ncm_mssage_disp_req(NET_MSG(0x7F));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xF0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 22:
        r = -1;
        break;
    case 30:
        Ncm_mssage_disp_req(NET_MSG(0x7E));
        if (--net_common_w.wait <= 0) {
            u = net_common_w.sub;
            net_common_w.timer = 300;
            net_common_w.sub = u + 1;
        }
        break;
    case 31:
        Ncm_mssage_disp_req(NET_MSG(0x7E));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xF0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 32:
        r = -1;
        break;
    case 40:
        Ncm_mssage_disp_req(NET_MSG(0x86));
        if (--net_common_w.wait <= 0) {
            u = net_common_w.sub;
            net_common_w.timer = 300;
            net_common_w.sub = u + 1;
        }
        break;
    case 41:
        Ncm_mssage_disp_req(NET_MSG(0x7E));
        if (--net_common_w.timer <= 0) {
            net_common_w.sub++;
        } else if (net_common_w.timer < 0xF0) {
            if (is_confirm_pressed() != 0) {
                net_common_w.sub++;
            }
        }
        break;
    case 42:
        r = -1;
        break;
    }
    return r;
}
#endif
