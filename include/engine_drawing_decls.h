/* BOTH GAMES | include > engine_drawing_decls.h */
#ifndef ENGINE_DRAWING_DECLS_H
#define ENGINE_DRAWING_DECLS_H

#include "common.h"
#include "cri/stdio_2.h"
#include "drawcb.h"
#include "model.h"
#include "sprite2d.h"

void DrawCb_RunFrame(void);
void Backdrop_DrawBarsAndFade(void);
void select_draw_list(s32 alt);
void Text_WidenToDoubleByte();
/* SUBMAIN.BIN, File 2: one short function. Its place in the network wrapper comes from its address only: it waits
for the DMA and clears video memory lists, and nothing in the code ties it to the network. */
int flPS2DmaWait();
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly);
void AreaFade_Start(s32);
void AreaFade_ResetAndClearPause(void);
void Loading_DrawPicture(void);
void Loading_DrawPictureThrice(void);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Mtx_RotAngles();
s32 Sprite2D_FillScreenRect(u8 mode, u32 c);
s32 Sprite2D_DrawTexRectGame();
void Camera_SetDefaults(void);
void Camera_MoveAndAim(void);
void Camera_SendToRenderer(void);
int Render_ApplyState(u8 state, u32 value);
s32 Sprite2D_DrawRectScreen();
extern u32 adxt; /* image read-back: destination */
extern u32 gStoreImageQuadwords; /* image read-back: quadwords */
extern u64 gStoreImageSavedImr; /* GS IMR saved during a read-back */
extern u32 gDmaChannelChcr[10]; /* each DMA channel's CHCR register address */
extern u128 gVifPath3UnmaskCode; /* VIF code MSKPATH3 0 */
extern u32 gMipmapL;
extern u32 gAlphaReference;
extern u32 gFadeColour; /* colour (cmd 0x67) */
extern s32 gAmbientColour; /* colour (cmd 0x0E) */
extern Material gRsMaterials[32];
s32 Gs_SendTexRegisters(u32 v);
extern u32 filter_mode_265[2];
/* The texture-state packet in .data: a header and six A+D writes (TEXA, TEX1, TEX0, CLAMP,
MIPTBP1, MIPTBP2) that Gs_SendTexRegisters fills in for one texture and sends. */
extern u32 gTextureRegisterPacket[];
extern u64 gTexaWrite[];
extern u64 gTex1Write[];
extern u64 gTex0Write[];
extern u64 gClampWrite[];
extern u64 gMiptbp1Write[];
extern u64 gMiptbp2Write[];
extern Sprite2D gLogoSprites[2]; /* 512 wide (logo 1) and 640 wide (logos 2, 3) */
extern Sprite2D D_002168A0; /* the same picture and place again */
void plplInit(s32 count, u32 *items); /* ordering_table.c */
extern u32 gDrawCallbackBuckets[0xA0];
extern u8 D_0023BB7C;
extern u16 *gCallbackIdTop; /* top of the id stack */
extern DrawCb gDrawCallbackPool[0x100]; /* the callbacks; the id stack grows down from here */
extern s16 gCallbackIdCount; /* ids on the stack */
extern s16 D_0023BB74;
u32 plplNext(u32 *list); /* ordering_table.c */
void plplAdd(u32 *item, u32 *list); /* ordering_table.c */
extern s32 gScreenOffsetX[]; /* the screen's x offset */
extern s32 gScreenOffsetY[]; /* and y */
extern f32 gSysZMax[]; /* (an array: read absolutely) */

#endif
