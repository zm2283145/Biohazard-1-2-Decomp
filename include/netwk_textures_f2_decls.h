/* BOTH GAMES | include > netwk_textures_f2_decls.h */
#ifndef NETWK_TEXTURES_F2_DECLS_H
#define NETWK_TEXTURES_F2_DECLS_H

#include "common.h"
#include "netwk_ext_decls.h"

extern char D_005F6C50[];
s32 gfx_decode_image_dispatch(char *, void*, s32, s32);
void lz_decompress_halfwords(u16*, u16*);
s32 rescache_lookup_current(s32);
#ifdef NON_MATCHING
TexSlot *rescache_alloc_load_variantA(s32, u32);
#endif
void load_single_resource(void);

#endif
