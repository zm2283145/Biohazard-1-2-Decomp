// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* FILE 1 ONLY | engine > drawing > flps2render_f1.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/sf33rd/AcrSDK/ps2/flps2render.c. The function below compiles to the same bytes as Outbreak's. Its
   name stays in the code; the game's symbol lists give the asm the same name. */
#include "capcom/flps2render.h"
#include "cri/common_11.h"
#include "capcom/flps2debug.h"
#include "capcom/flps2dma.h"
#include "capcom/flps2etc.h"
#include "capcom/flps2math.h"
#include "capcom/flps2ps.h"
#include "capcom/flps2vram.h"
#include "capcom/foundaps2.h"

// src: SF3 src/anniversary/sf33rd/AcrSDK/ps2/flps2render.c flPS2InitRenderState
/* Gs_InitRenderState: graphics chip, set up render state.
   Sets the GS drawing state to its start values (alpha, test, depth buffer, scissor, fog colour and texture filter for
   context 2), the frame's texture scale (the screen size rounded up to a power of two) and the identity matrix.
   File 1 only. */
s32 Gs_InitRenderState() {
    s32 wk0;

    flInitPhaseStarted();
    flPS2SendRenderState_ALPHA(flSystemRenderOperation, 2);
    flPS2SendRenderState_TEST(flSystemRenderOperation, 2);
    flPS2SendRenderState_ZBUF(flSystemRenderOperation, 2);
    flPS2SendRenderState_SCISSOR(0, 0, flWidth, flHeight, 2);
    flPS2SendRenderState_FOGCOL(flFogColor);
    Gs_QueueTexFilter(flSystemRenderOperation, 0U);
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
