/* BOTH GAMES | engine > pictures and textures > texconv.c */
/* Texture sizes and swizzling 4- and 8-bit pictures into GS memory layout.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/main/texconv.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define Tex_Size flPS2GetTextureSize
#define Tex_Swizzle flPS2Conv4_8_32
#define Tex_Swizzle4Block PageConv4to32
#define Tex_Swizzle8Block PageConv8to32

#include "capcom/common_9.h"
#include "capcom/dma.h"
#include "capcom/texture.h"
#include "capcom/heap.h"
#include "capcom/gs_setup.h"
#include "capcom/mem_util.h"
#include "capcom/libc.h"

extern s32 gSwizzle4NibblesEven[128];
extern s32 gSwizzle4NibblesOdd[128];
s32 gSwizzleBlockCol[32] = {
    0, 1, 0, 1, 2, 3, 2, 3, 0, 1, 0, 1, 2, 3, 2, 3,
    4, 5, 4, 5, 6, 7, 6, 7, 4, 5, 4, 5, 6, 7, 6, 7,
};

s32 gSwizzleBlockRow[32] = {
    0, 0, 1, 1, 0, 0, 1, 1, 2, 2, 3, 3, 2, 2, 3, 3,
    0, 0, 1, 1, 0, 0, 1, 1, 2, 2, 3, 3, 2, 2, 3, 3,
};

s32 gSwizzle4BlockOrder[32] = {
    0, 2, 8, 10, 1, 3, 9, 11, 4, 6, 12, 14, 5, 7, 13, 15,
    16, 18, 24, 26, 17, 19, 25, 27, 20, 22, 28, 30, 21, 23, 29, 31,
};

s32 gSwizzle8BlockOrder[32] = {
    0, 1, 4, 5, 16, 17, 20, 21, 2, 3, 6, 7, 18, 19, 22, 23,
    8, 9, 12, 13, 24, 25, 28, 29, 10, 11, 14, 15, 26, 27, 30, 31,
};

s32 *gTexSwizzle4Tbls[4] = {
    gSwizzle4NibblesEven, gSwizzle4NibblesOdd, gSwizzle4NibblesEven, gSwizzle4NibblesOdd,
};

void Tex_Swizzle4(s32 width, s32 height, u8 *src, u8 *dst);
void Tex_Swizzle8(s32 width, s32 height, u8 *src, u8 *dst);
void Tex_Swizzle8Kernel(u8 *src, u8 *dst, s32 widthBlocks);

/*
 * Tex_Size: textures, size.
 * Bytes of a texture of psm, width x height at the top level, over levels
 * mip levels (each half the width and height of the one before).
 * Both games.
 */
// src: MH2 0x0017D4A0
// src: MH1 0x00189F30
s32 Tex_Size(u32 psm, s32 width, s32 height, s32 levels) {
    s32 size = 0;
    s32 i;

    for (i = 0; i < levels; i++) {
        switch (psm) {
        case GS_PSMCT32:
        case GS_PSMCT24:
            size += width * height * 4;
            break;
        case GS_PSMCT16:
        case GS_PSMCT16S:
            size += width * height * 2;
            break;
        case GS_PSMT8:
            size += width * height;
            break;
        case GS_PSMT4:
            size += (width * height) >> 1;
            break;
        }
        width >>= 1;
        height >>= 1;
    }
    return size;
}

/*
 * Tex_Swizzle: textures, pixel reordering.
 * Swizzles width x height pixels at src into the GS memory layout at dst:
 * is8Bit 0 for 4-bit pixels (Tex_Swizzle4), 1 for 8-bit (Tex_Swizzle8).
 * Returns 0, -1 for another is8Bit.
 * Both games.
 */
// src: MH2 0x0017E1C0
// src: MH1 0x0018AC90
s32 Tex_Swizzle(s32 width, s32 height, u8 *src, u8 *dst, s32 is8Bit) {
    switch (is8Bit) {
    case 0:
        Tex_Swizzle4(width, height, src, dst);
        return 0;
    case 1:
        Tex_Swizzle8(width, height, src, dst);
        return 0;
    default:
        return -1;
    }
}

/* Tex_Swizzle4Block: textures, pixel reordering 4 block.
 * A 128 x 128 block of 4-bit pixels (rows of 64 bytes) into GS memory,
 * as 32 swizzled 32 x 16 pieces.
 * Both games. */
// src: MH2 0x0017E370
// src: MH1 0x0018AE40
void Tex_Swizzle4Block(u8 *block, u8 *dst, s32 widthBlocks) {
    s32 y;
    s32 x;
    s32 *pieceOrder = gSwizzle4BlockOrder;
    s32 piece;

    for (y = 0; y < 8; y++) {
        for (x = 0; x < 4; x++) {
            piece = *pieceOrder++;
            Tex_Swizzle4Kernel(block + ((y * 16) << 6) + x * 16,
                               dst + widthBlocks * (gSwizzleBlockRow[piece] << 11) + (gSwizzleBlockCol[piece] << 5),
                               widthBlocks);
        }
    }
}

/*
 * Swizzles one 32 x 16 piece of 4-bit pixels at src into dst: four
 * column groups, each by its table of gTexSwizzle4Tbls giving the source
 * nibble of every destination nibble. widthBlocks sets the destination
 * row stride.
 * Both games.
 */
// src: MH2 0x0017E460
void Tex_Swizzle4Kernel(u8 *src, u8 *dst, s32 widthBlocks) {
    s32 j;
    s32 k;
    s32 i;
    s32 **tables = gTexSwizzle4Tbls;
    s32 *nibbleOrder;
    s32 nibbleIdx;
    u8 lowNibble;
    u8 highNibble;

    for (i = 0; i < 4; i++, src += 256) {
        nibbleOrder = *tables++;
        for (j = 0; j < 2; j++, dst += (widthBlocks << 8) - 32) {
            for (k = 0; k < 32; k++) {
                nibbleIdx = nibbleOrder[0];
                if ((nibbleIdx & 1) == 0) {
                    lowNibble = src[nibbleIdx / 2] & 0xF;
                } else {
                    lowNibble = (src[nibbleIdx / 2] & 0xF0) >> 4;
                }
                nibbleIdx = nibbleOrder[1];
                nibbleOrder += 2;
                if ((nibbleIdx & 1) == 0) {
                    highNibble = (src[nibbleIdx / 2] & 0xF) << 4;
                } else {
                    highNibble = src[nibbleIdx / 2] & 0xF0;
                }
                *dst++ = lowNibble | highNibble;
            }
        }
    }
}

/* Tex_Swizzle8Block: textures, pixel reordering 8 block.
 * A 128 x 64 block of 8-bit pixels into GS memory, as 32 swizzled
 * 16 x 16 pieces.
 * Both games. */
// src: MH2 0x0017E6E0
// src: MH1 0x0018B1B0
void Tex_Swizzle8Block(u8 *block, u8 *dst, s32 widthBlocks) {
    s32 y;
    s32 x;
    s32 *pieceOrder = gSwizzle8BlockOrder;
    s32 piece;

    for (y = 0; y < 4; y++) {
        for (x = 0; x < 8; x++) {
            piece = *pieceOrder++;
            Tex_Swizzle8Kernel(block + ((y * 16) << 7) + x * 16,
                               dst + widthBlocks * (gSwizzleBlockRow[piece] << 11) + (gSwizzleBlockCol[piece] << 5),
                               widthBlocks);
        }
    }
}

s32 gSwizzle4NibblesEven[128] = {
    0, 260, 8, 268, 16, 276, 24, 284, 1, 261, 9, 269, 17, 277, 25, 285,
    2, 262, 10, 270, 18, 278, 26, 286, 3, 263, 11, 271, 19, 279, 27, 287,
    4, 256, 12, 264, 20, 272, 28, 280, 5, 257, 13, 265, 21, 273, 29, 281,
    6, 258, 14, 266, 22, 274, 30, 282, 7, 259, 15, 267, 23, 275, 31, 283,
    128, 388, 136, 396, 144, 404, 152, 412, 129, 389, 137, 397, 145, 405, 153, 413,
    130, 390, 138, 398, 146, 406, 154, 414, 131, 391, 139, 399, 147, 407, 155, 415,
    132, 384, 140, 392, 148, 400, 156, 408, 133, 385, 141, 393, 149, 401, 157, 409,
    134, 386, 142, 394, 150, 402, 158, 410, 135, 387, 143, 395, 151, 403, 159, 411,
};

s32 gSwizzle4NibblesOdd[128] = {
    4, 256, 12, 264, 20, 272, 28, 280, 5, 257, 13, 265, 21, 273, 29, 281,
    6, 258, 14, 266, 22, 274, 30, 282, 7, 259, 15, 267, 23, 275, 31, 283,
    0, 260, 8, 268, 16, 276, 24, 284, 1, 261, 9, 269, 17, 277, 25, 285,
    2, 262, 10, 270, 18, 278, 26, 286, 3, 263, 11, 271, 19, 279, 27, 287,
    132, 384, 140, 392, 148, 400, 156, 408, 133, 385, 141, 393, 149, 401, 157, 409,
    134, 386, 142, 394, 150, 402, 158, 410, 135, 387, 143, 395, 151, 403, 159, 411,
    128, 388, 136, 396, 144, 404, 152, 412, 129, 389, 137, 397, 145, 405, 153, 413,
    130, 390, 138, 398, 146, 406, 154, 414, 131, 391, 139, 399, 147, 407, 155, 415,
};
