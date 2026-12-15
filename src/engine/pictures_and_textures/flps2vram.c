// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* BOTH GAMES | engine > pictures and textures > flps2vram.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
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

void __assert(const s8* file, s32 line, const s8* expr);
#define assert(e) (__assert("flps2vram.c", 0, "0"))

#define LPVRAM_ERROR ((LPVram*)-1)

#define ERR_STOP                                                                                                       \
    while (1) {}

s32 flPS2ConvertTextureFromContext(plContext* lpcontext, FLTexture* lpflTexture, u32 type);
s32 flPS2GetVramFreeArea(u32* lpflhTexture, s32 tex_num);
s16 flPS2GetTextureBuffWidth(s16 width);
u32 flPS2GetTextureSize(u32 format, s32 dw, s32 dh, s32 bnum);
s16 flPS2GetTextureVramBlock(FLTexture* lpflTexture);
s16 flPS2GetPaletteVramBlock(FLTexture* lpflTexture);
s32 flPS2AddVramList(LPVram* lpVram, FLTexture* lpflTexture);
s32 flPS2RewriteVramList(LPVram* lpVram, FLTexture* lpflTexture);
LPVram* flPS2SearchVramChange(FLTexture* lpflTexture, u32* lpflhTexture, s32 tex_num);
LPVram* flPS2SearchVramSpace(u32 size, u32 align);
void flPS2VramTrans(FLTexture* lpflTexture);
s32 flPS2DeleteAllVramList();
s32 flPS2DeleteVramList(FLTexture* lpflTexture);
s32 flPS2LockTexture(Rect* /* unused */, FLTexture* lpflTexture, plContext* lpcontext, u32 flag, s32 /* unused */);
s32 flPS2UnlockTexture(FLTexture*);
s32 flPS2ReloadTexture(s32 count, u32* texlist);
void Tex_Swizzle4(s32 width, s32 height, u8* p_input, u8* p_output);
void PageConv4to32(u8* p_input, u8* p_output, s32 p_page_w);
void BlockConv4to32(u8* p_input, u8* p_output, s32 p_page_w);
void Tex_Swizzle8(s32 width, s32 height, u8* p_input, u8* p_output);
void PageConv8to32(u8* p_input, u8* p_output, s32 p_page_w);
void Tex_Swizzle8Kernel(u8* p_input, u8* p_output, s32 p_page_w);

u16 flPS2GetStaticVramArea(u32 size);

u32 flCreateTextureHandle(plContext* bits, u32 flag);

s32 flPS2GetTextureInfoFromContext(plContext* bits, s32 bnum, u32 th, u32 flag);

s32 flPS2CreateTextureHandle(u32 th, u32 flag);

void flPS2VramTrans(FLTexture* lpflTexture);

s32 flPS2GetVramTransAdrs(FLTexture* lpflTexture, s32 bnum);

u32 flPS2GetTextureHandle();

u32 flCreatePaletteHandle(plContext* lpcontext, u32 flag);

s32 flPS2GetPaletteInfoFromContext(plContext* bits, u32 ph, u32 flag);

s32 flPS2CreatePaletteHandle(u32 ph, u32 flag);

u32 flPS2GetPaletteHandle();

s32 flReleaseTextureHandle(u32 texture_handle);

s32 flReleasePaletteHandle(u32 palette_handle);

s32 flLockTexture(Rect* lprect, u32 th, plContext* lpcontext, u32 flag);

s32 flLockPalette(Rect* lprect, u32 th, plContext* lpcontext, u32 flag);

s32 flPS2LockTexture(Rect*  , FLTexture* lpflTexture, plContext* lpcontext, u32 flag, s32  );

s32 flUnlockTexture(u32 th);

s32 flUnlockPalette(u32 th);

s32 flPS2UnlockTexture(FLTexture* lpflTexture);

void flReloadTexture(s32 count, u32* texlist);

s32 flPS2ReloadTexture(s32 count, u32* texlist);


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

u32 flPS2GetTextureSize(u32 format, s32 dw, s32 dh, s32 bnum);

s16 flPS2GetTextureVramBlock(FLTexture* lpflTexture);

s16 flPS2GetPaletteVramBlock(FLTexture* lpflPalette);

s32 flPS2ConvertTextureFromContext(plContext* lpcontext, FLTexture* lpflTexture, u32 type);

s32 flPS2ConvertContext(plContext* lpSrc, plContext* lpDst, u32 direction, u32 type);

extern s32 column_tbl4[2][128];

extern s32 column_tbl8[2][64];

extern s32 idx32_h[32];

extern s32 idx32_v[32];

extern s32 block_table4[32];

extern s32 block_table8[32];

extern s32* clm_tbl4_ptr[4];
extern s32* clm_tbl8_ptr[4];

s32 flPS2Conv4_8_32(s32 width, s32 height, u8* p_input, u8* p_output, s32 n_bit);


// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c Conv4to32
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

void PageConv4to32(u8* p_input, u8* p_output, s32 p_page_w);

void BlockConv4to32(u8* p_input, u8* p_output, s32 p_page_w);


// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c Conv8to32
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

void PageConv8to32(u8* p_input, u8* p_output, s32 p_page_w);


// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2vram.c BlockConv8to32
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

void flPS2VramInit();

LPVram* flPS2PullVramWork();

void flPS2PushVramWork(LPVram* lpVram);

void flPS2ChainVramWork(LPVram* lpParent, LPVram* lpVram);

s16 flPS2GetVramSize();

s32 flPS2AddVramList(LPVram* lpVram, FLTexture* lpflTexture);

s32 flPS2RewriteVramList(LPVram* lpVram, FLTexture* lpflTexture);

s32 flPS2DeleteAllVramList();

s32 flPS2DeleteVramList(FLTexture* lpflTexture);

void flPS2PurgeTextureFromVRAM(u32 th);

void flPS2PurgePaletteFromVRAM(u32 ph);

s32 flPS2GetVramFreeArea(u32* lpflhTexture, s32 tex_num);

LPVram* flPS2SearchVramSpace(u32 size, u32 align);

LPVram* flPS2SearchVramChange(FLTexture* lpflTexture, u32* lpflhTexture, s32 tex_num);
