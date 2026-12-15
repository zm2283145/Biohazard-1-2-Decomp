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
#pragma optimization_level 4

extern s32 gSwizzleBlockCol[32];

extern s32 gSwizzleBlockRow[32];

extern s32 gSwizzle4BlockOrder[32];

extern s32 gSwizzle8BlockOrder[32];

extern s32 *gTexSwizzle4Tbls[4];

void Tex_Swizzle4(s32 width, s32 height, u8 *src, u8 *dst);
void Tex_Swizzle8(s32 width, s32 height, u8 *src, u8 *dst);
void Tex_Swizzle8Kernel(u8 *src, u8 *dst, s32 widthBlocks);

/*
 * Bytes of a texture of psm, width x height at the top level, over levels
 * mip levels (each half the width and height of the one before).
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
        case 10:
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
 * Swizzles width x height pixels at src into the GS memory layout at dst:
 * is8Bit 0 for 4-bit pixels (Tex_Swizzle4), 1 for 8-bit (Tex_Swizzle8).
 * Returns 0, -1 for another is8Bit.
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

/* A 128 x 128 block of 4-bit pixels (rows of 64 bytes) into GS memory,
 * as 32 swizzled 32 x 16 pieces. */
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

/* A 128 x 64 block of 8-bit pixels into GS memory, as 32 swizzled
 * 16 x 16 pieces. */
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
