// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* BOTH GAMES | engine > pictures and textures > flps2vram.c */
/* Texture swizzling for the GS's memory layout: 4-bit and 8-bit pictures are cut into pages (128 x 128 or 128 x 64
   pixels) and each page is rearranged into the order the GS reads them. Tex_Swizzle4 and Tex_Swizzle8 do a whole
   picture; Tex_Swizzle8Kernel (and texconv.c's block functions) do one page. flPS2GetTextureBuffWidth gives the
   width exponent a texture is set up with.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c. These functions compile to the same bytes as Outbreak's. The
   decomp's names stay in the code; the game's symbol lists give the assembly the same names. */
#include "capcom/flps2vram.h"
#include "cri/common_11.h"
#include "capcom/memfound.h"
#include "capcom/plcommon.h"
#include "capcom/prilay.h"
#include "capcom/flps2debug.h"
#include "capcom/flps2dma.h"
#include "capcom/flps2etc.h"
#include "capcom/foundaps2.h"

#include "capcom/libgraph_4.h"

#include "capcom/memory.h"


void PageConv4to32(u8* p_input, u8* p_output, s32 p_page_w);
void PageConv8to32(u8* p_input, u8* p_output, s32 p_page_w);

#ifndef VERSION_F2
u32 D_00213310[64] = {
    0x00000000U, 0x00000104U, 0x00000008U, 0x0000010CU, 0x00000001U, 0x00000105U, 0x00000009U, 0x0000010DU,
    0x00000002U, 0x00000106U, 0x0000000AU, 0x0000010EU, 0x00000003U, 0x00000107U, 0x0000000BU, 0x0000010FU,
    0x00000004U, 0x00000100U, 0x0000000CU, 0x00000108U, 0x00000005U, 0x00000101U, 0x0000000DU, 0x00000109U,
    0x00000006U, 0x00000102U, 0x0000000EU, 0x0000010AU, 0x00000007U, 0x00000103U, 0x0000000FU, 0x0000010BU,
    0x00000080U, 0x00000184U, 0x00000088U, 0x0000018CU, 0x00000081U, 0x00000185U, 0x00000089U, 0x0000018DU,
    0x00000082U, 0x00000186U, 0x0000008AU, 0x0000018EU, 0x00000083U, 0x00000187U, 0x0000008BU, 0x0000018FU,
    0x00000084U, 0x00000180U, 0x0000008CU, 0x00000188U, 0x00000085U, 0x00000181U, 0x0000008DU, 0x00000189U,
    0x00000086U, 0x00000182U, 0x0000008EU, 0x0000018AU, 0x00000087U, 0x00000183U, 0x0000008FU, 0x0000018BU,
};
#endif

u32 D_00213410[64] = {
    0x00000004U, 0x00000100U, 0x0000000CU, 0x00000108U, 0x00000005U, 0x00000101U, 0x0000000DU, 0x00000109U,
    0x00000006U, 0x00000102U, 0x0000000EU, 0x0000010AU, 0x00000007U, 0x00000103U, 0x0000000FU, 0x0000010BU,
    0x00000000U, 0x00000104U, 0x00000008U, 0x0000010CU, 0x00000001U, 0x00000105U, 0x00000009U, 0x0000010DU,
    0x00000002U, 0x00000106U, 0x0000000AU, 0x0000010EU, 0x00000003U, 0x00000107U, 0x0000000BU, 0x0000010FU,
    0x00000084U, 0x00000180U, 0x0000008CU, 0x00000188U, 0x00000085U, 0x00000181U, 0x0000008DU, 0x00000189U,
    0x00000086U, 0x00000182U, 0x0000008EU, 0x0000018AU, 0x00000087U, 0x00000183U, 0x0000008FU, 0x0000018BU,
    0x00000080U, 0x00000184U, 0x00000088U, 0x0000018CU, 0x00000081U, 0x00000185U, 0x00000089U, 0x0000018DU,
    0x00000082U, 0x00000186U, 0x0000008AU, 0x0000018EU, 0x00000083U, 0x00000187U, 0x0000008BU, 0x0000018FU,
};

#ifdef VERSION_F2
u32 f2_D_00217390[64] = {
    0x00000000U, 0x00000104U, 0x00000008U, 0x0000010CU, 0x00000001U, 0x00000105U, 0x00000009U, 0x0000010DU,
    0x00000002U, 0x00000106U, 0x0000000AU, 0x0000010EU, 0x00000003U, 0x00000107U, 0x0000000BU, 0x0000010FU,
    0x00000004U, 0x00000100U, 0x0000000CU, 0x00000108U, 0x00000005U, 0x00000101U, 0x0000000DU, 0x00000109U,
    0x00000006U, 0x00000102U, 0x0000000EU, 0x0000010AU, 0x00000007U, 0x00000103U, 0x0000000FU, 0x0000010BU,
    0x00000080U, 0x00000184U, 0x00000088U, 0x0000018CU, 0x00000081U, 0x00000185U, 0x00000089U, 0x0000018DU,
    0x00000082U, 0x00000186U, 0x0000008AU, 0x0000018EU, 0x00000083U, 0x00000187U, 0x0000008BU, 0x0000018FU,
    0x00000084U, 0x00000180U, 0x0000008CU, 0x00000188U, 0x00000085U, 0x00000181U, 0x0000008DU, 0x00000189U,
    0x00000086U, 0x00000182U, 0x0000008EU, 0x0000018AU, 0x00000087U, 0x00000183U, 0x0000008FU, 0x0000018BU,
};

s32 *clm_tbl8_ptr[4] = {
    (s32 *)f2_D_00217390, (s32 *)D_00213410, (s32 *)f2_D_00217390, (s32 *)D_00213410,
};
#else
s32 *clm_tbl8_ptr[4] = {
    (s32 *)D_00213310, (s32 *)D_00213410, (s32 *)D_00213310, (s32 *)D_00213410,
};
#endif

/* Returns the exponent a texture of this width is set up with: the smallest power of two from 2 to 1024 that is at
   least the width, as its logarithm (1 when the width is over 1024).
   Both games. */
// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c flPS2GetTextureBuffWidth
s16 flPS2GetTextureBuffWidth(s16 width) {
    s32 i = 1;

    while (1) {
        if ((1 << i) >= width) {
            return i;
        }

        i += 1;

        if (i > 10) {
            return 1;
        }
    }
}

// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c Conv4to32
/* Tex_Swizzle4: textures, pixel reordering 4.
   Swizzles a picture of 4-bit pixels (width x height, rows of width / 2 bytes) from p_input into the GS layout at
   p_output, one 128 x 128 page at a time.
   Both games. */
void Tex_Swizzle4(s32 width, s32 height, u8* p_input, u8* p_output) {
    s32 i;
    s32 j;
    s32 k;
    s32 n_page_h;
    s32 n_page_w;
    s32 p_page_w;
    s32 n_input_width;
    s32 n_output_width;
    s32 n_input_height;
    s32 n_output_height;
    u8* pi0;
    u8* pi1;
    u8* po;
    u8 input_page[8192];

    n_page_w = p_page_w = (width - 1) / 128 + 1;
    n_page_h = (height - 1) / 128 + 1;
    n_input_width = 0x40;
    n_output_width = 0x100;
    n_input_height = 0x80;
    n_output_height = 0x20;

    for (i = 0; i < n_page_h; i++) {
        for (j = 0; j < n_page_w; j++) {
            pi0 = p_input + (n_input_width * n_input_height * i * n_page_w) + (j * n_input_width);
            pi1 = input_page;

            for (k = 0; k < n_input_height; k++) {
                memcpy(pi1, pi0, n_input_width);
                pi0 += n_input_width * n_page_w;
                pi1 += n_input_width;
            }

            po = p_output + (n_output_width * n_output_height * i * n_page_w) + (j * n_output_width);
            PageConv4to32(input_page, po, p_page_w);
        }
    }
}

// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c Conv8to32
/* Tex_Swizzle8: textures, pixel reordering 8.
   Swizzles a picture of 8-bit pixels (width x height) from p_input into the GS layout at p_output, one 128 x 64 page
   at a time.
   Both games. */
void Tex_Swizzle8(s32 width, s32 height, u8* p_input, u8* p_output) {
    s32 i;
    s32 j;
    s32 k;
    s32 n_page_h;
    s32 n_page_w;
    s32 p_page_w;
    s32 n_input_width;
    s32 n_output_width;
    s32 n_input_height;
    s32 n_output_height;
    u8* pi0;
    u8* pi1;
    u8* po;
    u8 input_page[8192];

    p_page_w = n_page_w = (width - 1) / 128 + 1;
    n_page_h = (height - 1) / 64 + 1;
    n_input_width = 0x80;
    n_output_width = 0x100;
    n_input_height = 0x40;
    n_output_height = 0x20;

    for (i = 0; i < n_page_h; i++) {
        for (j = 0; j < n_page_w; j++) {
            pi0 = p_input + (n_input_width * n_input_height * i * n_page_w) + (j * n_input_width);
            pi1 = input_page;

            for (k = 0; k < n_input_height; k++) {
                memcpy(pi1, pi0, n_input_width);
                pi0 += n_input_width * n_page_w;
                pi1 += n_input_width;
            }

            po = p_output + (n_output_width * n_output_height * i * n_page_w) + (j * n_output_width);
            PageConv8to32(input_page, po, p_page_w);
        }
    }
}

// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c BlockConv8to32
/* Swizzles one 8-bit page: copies it in four groups of two rows of 32 bytes each, picking the bytes through the
   column tables clm_tbl8_ptr; p_page_w is the picture's width in pages, which sets the output row spacing.
   Both games. */
void Tex_Swizzle8Kernel(u8* p_input, u8* p_output, s32 p_page_w) {
    s32 i;
    s32 j;
    s32 k;
    s32** pTbl;
    s32* tbl;
    u8* pIn = p_input;
    u8* pOut = p_output;

    pTbl = clm_tbl8_ptr;

    for (k = 0; k < 4; k++) {
        tbl = *pTbl++;

        for (i = 0; i < 2; i++) {
            for (j = 0; j < 32; j++) {
                *pOut++ = pIn[*tbl++];
            }

            pOut += (p_page_w << 8) - 0x20;
        }

        pIn += 0x200;
    }
}
