// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* BOTH GAMES | engine > drawing > flps2render.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/sf33rd/AcrSDK/ps2/flps2render.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "capcom/flps2render.h"
#include "cri/common_11.h"
#include "capcom/flps2debug.h"
#include "capcom/flps2dma.h"
#include "capcom/flps2etc.h"
#include "capcom/flps2math.h"
#include "capcom/flps2ps.h"
#include "capcom/flps2vram.h"
#include "capcom/foundaps2.h"

void flPS2SetClearColor(u32 col);
s32 flPS2SendTextureRegister(u32 th);

s32 flBeginRender();

s32 flEndRender();


/* NOT USED BY FILE 2: its own is in engine/drawing/flps2render_f2.c. */
// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2render.c flPS2InitRenderState
s32 Gs_ResetState() {
    s32 wk0;

    flInitPhaseStarted();
    flPS2SendRenderState_ALPHA(flSystemRenderOperation, 2);
    flPS2SendRenderState_TEST(flSystemRenderOperation, 2);
    flPS2SendRenderState_ZBUF(flSystemRenderOperation, 2);
    flPS2SendRenderState_SCISSOR(0, 0, flWidth, flHeight, 2);
    flPS2SendRenderState_FOGCOL(flFogColor);
    flPS2SendRenderState_TEX1(flSystemRenderOperation, 0U);
    flPs2FBA = 0;
    flInitPhaseFinished();

    for (wk0 = 0; flWidth > (1 << wk0); wk0++) {}
    flPS2FrameTexScaleX = (f32)flWidth / (f32)(1 << wk0);
    for (wk0 = 0; flHeight > (1 << wk0); wk0++) {}
    flPS2FrameTexScaleY = (f32)flHeight / (1 << wk0);
    flPS2INITMATRIX.m._11 = 1.0f;
    flPS2INITMATRIX.m._12 = 0.0f;
    flPS2INITMATRIX.m._13 = 0.0f;
    flPS2INITMATRIX.m._14 = 0.0f;
    flPS2INITMATRIX.m._21 = 0.0f;
    flPS2INITMATRIX.m._22 = 1.0f;
    flPS2INITMATRIX.m._23 = 0.0f;
    flPS2INITMATRIX.m._24 = 0.0f;
    flPS2INITMATRIX.m._31 = 0.0f;
    flPS2INITMATRIX.m._32 = 0.0f;
    flPS2INITMATRIX.m._33 = 1.0f;
    flPS2INITMATRIX.m._34 = 0.0f;
    flPS2INITMATRIX.m._41 = 0.0f;
    flPS2INITMATRIX.m._42 = 0.0f;
    flPS2INITMATRIX.m._43 = 0.0f;
    flPS2INITMATRIX.m._44 = 1.0f;

    return 1;
}

s32 flSetRenderState(enum _FLSETRENDERSTATE func, u32 value);

void flPS2SetClearColor(u32 col);

s32 flPS2SendRenderState_SCISSOR(s32 dx, s32 dy, s32 dw, s32 dh, u32 flag);

s32 flPS2SendRenderState_ZBUF(u32 render_state, u32 flag);

s32 flPS2SendRenderState_TEST(u32 render_state, u32 flag);

s32 flPS2SendRenderState_ALPHA(u32 render_state, u32 flag);

s32 flPS2SendRenderState_FOGCOL(u32 fogcol);

s32 flPS2SendRenderState_TEX1(u32 render_state, u32 flag);

s32 flPS2SendTextureRegister(u32 th);

s32 flPS2SetTextureRegister(u32 th, u64* texA, u64* tex1, u64* tex0, u64* clamp, u64* miptbp1, u64* miptbp2,
                            u32 render_ope);

s16 flPS2ConvScreenX(s16 x);

s16 flPS2ConvScreenY(s16 y);

f32 flPS2ConvScreenFX(f32 x);

f32 flPS2ConvScreenFY(f32 y);

f32 flPS2ConvScreenFZ(f32 z);

u32 flPS2ConvColor(u32 c, s32 type);

void flAdjustScreen(s32 x, s32 y);
