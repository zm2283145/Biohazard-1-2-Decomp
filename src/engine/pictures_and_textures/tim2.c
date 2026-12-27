/* BOTH GAMES | engine > pictures and textures > tim2.c */
/* TIM2 pictures (the PS2's common picture file). A file is a header, then per picture a picture header, the image of
   each mipmap level and a palette (clut), each padded to the file's alignment. This file finds those parts
   (get the picture header, locate the mip pixels and the palette) and describes their pixel formats for the texture
   code. Only single-picture files are accepted. */
#include "tim2.h"

/* The pixel formats of image types 1-5 (images) and clut types 1-3 (palettes). R and B are
   set the other way round first and then swapped. */
#define SET_16(f) \
    (f)->r.bits = 5; (f)->r.shift = 10; (f)->r.mask = 0x1F; \
    (f)->g.bits = 5; (f)->g.shift = 5; (f)->g.mask = 0x1F; \
    (f)->b.bits = 5; (f)->b.shift = 0; (f)->b.mask = 0x1F; \
    (f)->a.bits = 1; (f)->a.shift = 15; (f)->a.mask = 1; \
    (f)->r.shift = 0; (f)->b.shift = 10
#define SET_24(f) \
    (f)->r.bits = 8; (f)->r.shift = 16; (f)->r.mask = 0xFF; \
    (f)->g.bits = 8; (f)->g.shift = 8; (f)->g.mask = 0xFF; \
    (f)->b.bits = 8; (f)->b.shift = 0; (f)->b.mask = 0xFF; \
    (f)->a.bits = 0; (f)->a.shift = 0; (f)->a.mask = 0; \
    (f)->r.shift = 0; (f)->b.shift = 16
#define SET_32(f) \
    (f)->r.bits = 8; (f)->r.shift = 16; (f)->r.mask = 0xFF; \
    (f)->g.bits = 8; (f)->g.shift = 8; (f)->g.mask = 0xFF; \
    (f)->b.bits = 8; (f)->b.shift = 0; (f)->b.mask = 0xFF; \
    (f)->a.bits = 8; (f)->a.shift = 24; (f)->a.mask = 0xFF; \
    (f)->r.shift = 0; (f)->b.shift = 16
#define SET_NONE(f) \
    (f)->r.shift = 0; (f)->r.bits = 0; (f)->r.mask = 0; \
    (f)->g.shift = 0; (f)->g.bits = 0; (f)->g.mask = 0; \
    (f)->b.shift = 0; (f)->b.bits = 0; (f)->b.mask = 0; \
    (f)->a.shift = 0; (f)->a.bits = 0; (f)->a.mask = 0

/* After a picture header with mipmaps: the levels' GS registers, then each level's image size (level 1 on). */
typedef struct {
    u64 miptbp1;
    u64 miptbp2;
    u32 sizes[0];   /* 0x10 */
} Tim2MipHeader;

/* Mipmap levels after the first.
   Both games. */
// src: MH1 0x001935C0
s32 plTIM2GetMipmapTextureNum(Tim2File *tim, s32 unused) {
    if (validate_single_picture_tim2_header(tim) == 0) {
        return 0;
    }
    return (u8)(get_tim2_picture_header(tim, 0)->mipmaps - 1);
}

/* Describes each mipmap level's pixels (fmt[0..mipmaps-1]).
   Both games. */
// src: MH1 0x00193610
s32 plTIM2SetContextFromImage(PixFormat *fmt, Tim2File *tim) {
    Tim2Picture *ph;
    s32 i;
    s32 w, h;

    if (validate_single_picture_tim2_header(tim) == 0) {
        return 0;
    }
    ph = get_tim2_picture_header(tim, 0);
    if (ph->mipmaps > 7) {
        return 0;
    }
    w = ph->width;
    h = ph->height;
    for (i = 0; i < ph->mipmaps; i++) {
        fmt->flags = 0;
        fmt->width = w;
        fmt->height = h;
        switch (ph->imageType) {
        case 4:
            fmt->flags |= 0x14;
            fmt->bpp = 0;
            fmt->pitch = fmt->width >> 1;
            SET_NONE(fmt);
            break;
        case 5:
            fmt->flags |= 4;
            fmt->bpp = 1;
            fmt->pitch = fmt->bpp * fmt->width;
            SET_NONE(fmt);
            break;
        case 1:
            fmt->bpp = 2;
            fmt->pitch = fmt->bpp * fmt->width;
            SET_16(fmt);
            break;
        case 2:
            fmt->bpp = 3;
            fmt->pitch = fmt->bpp * fmt->width;
            SET_24(fmt);
            break;
        case 3:
            fmt->bpp = 4;
            fmt->pitch = fmt->bpp * fmt->width;
            SET_32(fmt);
            break;
        }
        fmt++;
        w >>= 1;
        h >>= 1;
    }
    return 1;
}

/* Describes the palette.
   Both games. */
// src: MH1 0x001938D0
s32 plTIM2SetPaletteContextFromImage(PixFormat *fmt, Tim2File *tim, s32 unused) {
    Tim2Picture *ph;

    if (validate_single_picture_tim2_header(tim) == 0) {
        return 0;
    }
    ph = get_tim2_picture_header(tim, 0);
    if (ph->mipmaps > 7) {
        return 0;
    }
    fmt->flags = 0;
    switch (ph->clutType) {
    case 1:
        fmt->bpp = 2;
        SET_16(fmt);
        break;
    case 2:
        fmt->bpp = 3;
        SET_24(fmt);
        break;
    case 3:
        fmt->bpp = 4;
        SET_32(fmt);
        break;
    default:
        return 0;
    }
    switch (ph->imageType) {
    case 4:
        if (ph->clutColors != 16) {
            return 0;
        }
        fmt->width = 16;
        fmt->height = 1;
        break;
    case 5:
        if (ph->clutColors != 256) {
            return 0;
        }
        fmt->width = 256;
        fmt->height = 1;
        break;
    default:
        return 0;
    }
    fmt->pitch = fmt->bpp * fmt->width;
    return 1;
}

/* Returns the address of a TIM2 image's pixels for a mip level.
   Both games. */
// src: MH1 0x00193B00
u8 *plTIM2GetPixelAddressFromImage(Tim2File *tim, s32 mip) {
    return locate_tim2_mip_pixels(tim, 0, mip);
}

/* Returns the address of a TIM2 image's palette.
   Both games. */
// src: MH1-SYM 0x00193B10
u8 *plTIM2GetPaletteAddressFromImage(Tim2File *tim) {
    return locate_tim2_palette(tim, 0);
}

/* A TIM2 file with one picture?
   Both games. */
s32 validate_single_picture_tim2_header(Tim2File *tim) {
    u32 fmt;

    if (tim->magic[0] != 'T' || tim->magic[1] != 'I' || tim->magic[2] != 'M' || tim->magic[3] != '2') {
#ifdef VERSION_F2_PAL
        if (tim->magic[0] == 'C' && tim->magic[1] == 'L' && tim->magic[2] == 'T' && tim->magic[3] == '2') {
            return 0;       /* a file with only a palette */
        }
#endif
        return 0;
    }
    fmt = tim->format;
    if (tim->version != 3) {
        if (tim->version != 4 || (fmt & 0xFF) > 1) {
            return 0;
        }
    }
    if (tim->pictures != 1) {
        return 0;
    }
    return 1;
}

/* n rounded up to the file's alignment.
   Both games. */
// src: MH1 0x00193BF0
static u32 InputTim2AlignRegulation(Tim2File *tim, u32 n) {
    u32 align = tim->format == 0 ? 0x10 : 0x80;

    if (n % align != 0) {
        n += align - (n - align * (n / align)) % align;
    }
    return n;
}

#pragma push
#pragma opt_lifetimes off
/* Picture header `index` of a TIM2 file (built with opt_lifetimes off: p and ph stay apart).
   Both games. */
static Tim2Picture *get_tim2_picture_header(Tim2File *tim, s32 index) {
    s32 i;
    Tim2File *f = tim;
    Tim2Picture *ph;

    tim = (Tim2File *)((u8 *)tim + InputTim2AlignRegulation(f, 0x10));
    ph = (Tim2Picture *)tim;
    for (i = 0; i < index; i++) {
        if (i >= f->pictures) {
            break;
        }
        tim = (Tim2File *)((u8 *)tim + InputTim2AlignRegulation(f, 0x30));
        tim = (Tim2File *)((u8 *)tim + ph->totalSize);
        ph = (Tim2Picture *)tim;
    }
    return ph;
}
#pragma pop

#pragma push
#pragma optimization_level 4
u8 *locate_tim2_mip_pixels(Tim2File *tim, s32 index, s32 mip) {
    s32 headerSize;
    s32 mipHeaderSize;
    s32 i;
    s32 imageSize;
    u8 *data;
    u8 *image;
    u8 *picture;
    s32 k;
    s32 n;
    u8 *sizes[7];
    u32 size;

    data = (u8 *)get_tim2_picture_header(tim, 0);
    picture = data;
    headerSize = sizeof(Tim2Picture);
    data += headerSize;
    if (picture[0x11] > 1) { /* Tim2Picture.mipmaps */
        n = picture[0x11];
        for (i = 0, k = n - 1; i < k; i++) {
            /* the address of size i in the mipmap header: the offset of its sizes member is added last */
#ifdef VERSION_F2_PAL
            sizes[i] = (u8 *)((i << 2) + (u32)picture + sizeof(Tim2Picture) + (u32)&((Tim2MipHeader *)0)->sizes);
#else
            sizes[i] = (u8 *)((u32)data + (i << 2) + (u32)&((Tim2MipHeader *)0)->sizes);
#endif
        }
        if (n < 5) {
            mipHeaderSize = 0x20;
        } else {
            mipHeaderSize = 0x30;
        }
        data += mipHeaderSize;
        headerSize += mipHeaderSize;
    }
    data = picture + InputTim2AlignRegulation(tim, headerSize);
    if (picture[0x11] > 1) {
        imageSize = 0;
        for (i = 0; i < mip; i++) {
            size = *(u32 *)sizes[i];
            size = InputTim2AlignRegulation(tim, size);
            imageSize += size;
        }
        image = data + imageSize;
    } else {
        image = data;
    }
    return image;
}
#pragma pop

/* The palette, or NULL.
   Both games. */
u8 *locate_tim2_palette(Tim2File *tim, s32 index) {
    u8 *p = (u8 *)get_tim2_picture_header(tim, 0);
    Tim2Picture *ph = (Tim2Picture *)p;
    s32 hsize = 0x30;
    if (ph->mipmaps > 1) {
        hsize += ph->mipmaps <= 4 ? 0x20 : 0x30;
    }
    p += InputTim2AlignRegulation(tim, hsize);
    if (ph->clutSize != 0) {
        return p + ph->imageSize;
    }
    return NULL;
}
