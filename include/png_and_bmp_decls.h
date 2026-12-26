#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > png_and_bmp_decls.h */
#ifndef PNG_AND_BMP_DECLS_H
#define PNG_AND_BMP_DECLS_H

#include "common.h"
#include "capcom/texture.h"

s32 flReleasePaletteHandle_NOWAITDMA(u32 handle);
extern TexRec flTexture[]; /* the texture records (mh2/texture.h gTexRecs) */
#ifdef VERSION_F2
s32 flReleasePaletteHandle_NOWAITDMA(u32 no);
#endif
typedef struct ObPoolSlot {
s32 used;
s32 id;
struct ObPoolSlot *next;
} ObPoolSlot;
extern ObPoolSlot gImageHeapCells[];
extern ObPoolSlot gImageHeapEnd[];
/* The chunk names and the signature, compared with memcmp (MH2's names). */
extern const char gPngIHDR[];
extern const char gPngIDAT[];
extern const char gPngIEND[];
extern const char gPngtRNS[];
extern const u8 gPngSignature[];
extern const char gPngPLTE[];
extern const char gMsgNotPng[];
extern const char gZlibVersion[]; /* zlib's ZLIB_VERSION, for inflateInit_ */
extern const char gMsgPngFormat[];
void Img_InitHeap(void);
void _png_free_all(void);
s32 plPNGSetContextFromImage(Image *img, u8 *data);
void Png_ReadImage(Image *img, u8 *dst);
u32 Png_CreatePalette(s32 mode);
#ifndef VERSION_F2
extern s8 err_status_no_card, err_status_no_file, err_status_ng_err; /* a bit per card port: what NetAutoLoad found */
extern s32 gOptionsWorkMemory[];
s32 is_confirm_pressed(void);
void Ncm_mssage_disp_req(u8 id);
s32 Save_UnpackBlock(void);
#endif

#endif

#else
/* BOTH GAMES | include > png_and_bmp_decls.h */
#ifndef PNG_AND_BMP_DECLS_H
#define PNG_AND_BMP_DECLS_H

#include "common.h"
#include "capcom/texture.h"

s32 flReleasePaletteHandle_NOWAITDMA(u32 handle);
extern TexRec flTexture[]; /* the texture records (mh2/texture.h gTexRecs) */
#ifdef VERSION_F2
s32 flReleasePaletteHandle_NOWAITDMA(u32 no);
#endif
typedef struct ObPoolSlot {
s32 used;
s32 id;
struct ObPoolSlot *next;
} ObPoolSlot;
extern ObPoolSlot gImageHeapCells[];
extern ObPoolSlot gImageHeapEnd[];
/* The chunk names and the signature, compared with memcmp (MH2's names). */
extern const char gPngIHDR[];
extern const char gPngIDAT[];
extern const char gPngIEND[];
extern const char gPngtRNS[];
extern const u8 gPngSignature[];
extern const char gPngPLTE[];
extern const char gMsgNotPng[];
extern const char gZlibVersion[]; /* zlib's ZLIB_VERSION, for inflateInit_ */
extern const char gMsgPngFormat[];
void Img_InitHeap(void);
void _png_free_all(void);
s32 plPNGSetContextFromImage(Image *img, u8 *data);
void Png_ReadImage(Image *img, u8 *dst);
u32 Png_CreatePalette(s32 mode);
#ifndef VERSION_F2
extern s8 err_status_no_card, err_status_no_file, err_status_ng_err; /* a bit per card port: what NetAutoLoad found */
extern s32 gOptionsWorkMemory[];
s32 is_confirm_pressed(void);
void Ncm_mssage_disp_req(u8 id);
s32 NetSettings_Unpack(void);
#endif

#endif

#endif
