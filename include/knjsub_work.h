#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > knjsub_work.h */
#ifndef KNJSUB_WORK_H
#define KNJSUB_WORK_H

/* The Shift JIS and Unicode kanji drawing work (kanji_w) and the declarations of the functions that fill and read it,
   shared by knjsub.c and utf8_to_unicode.c. */

#include "cri/common_11.h"
#include "capcom/flps2dma.h"
#include "capcom/foundaps2.h"

#include "capcom/eestruct.h"
#include "capcom/libgraph_4.h"

#include "cri/stdio_4.h"
#include "cri/string_5.h"

#include "capcom/mw_stdarg.h"

typedef struct _rgba {
    // total size: 0x4
    u8 r; // offset 0x0, size 0x1
    u8 g; // offset 0x1, size 0x1
    u8 b; // offset 0x2, size 0x1
    u8 a; // offset 0x3, size 0x1
} _rgba;

typedef struct _kanji_w {
    // total size: 0x9C
    u32 type;              // offset 0x0, size 0x4
    u32 sort;              // offset 0x4, size 0x4
    u32 fontw;             // offset 0x8, size 0x4
    u32 fonth;             // offset 0xC, size 0x4
    u32 grada;             // offset 0x10, size 0x4
    u32 bound;             // offset 0x14, size 0x4
    u32 bsize;             // offset 0x18, size 0x4
    u32 fmax;              // offset 0x1C, size 0x4
    u32 fone;              // offset 0x20, size 0x4
    u32 pmax;              // offset 0x24, size 0x4
    uintptr_t font_adrs;   // offset 0x28, size 0x4
    uintptr_t img_adrs[2]; // offset 0x2C, size 0x8
    _rgba* rgba_adrs;      // offset 0x34, size 0x4
    u32* pack_top[2];      // offset 0x38, size 0x8
    u32* pack_fnt[2];      // offset 0x40, size 0x8
    u32 pack_idx;          // offset 0x48, size 0x4
    u32* pack_cur;         // offset 0x4C, size 0x4
    u32 pack_size;         // offset 0x50, size 0x4
    u32 fdbp;              // offset 0x54, size 0x4
    u32 pdbp;              // offset 0x58, size 0x4
    u32 mem_size;          // offset 0x5C, size 0x4
    u32 dmax;              // offset 0x60, size 0x4
    u32 dcur;              // offset 0x64, size 0x4
    u32 dlast;             // offset 0x68, size 0x4
    u32 dispw;             // offset 0x6C, size 0x4
    u32 disph;             // offset 0x70, size 0x4
    s32 x;                 // offset 0x74, size 0x4
    s32 y;                 // offset 0x78, size 0x4
    u32 z;                 // offset 0x7C, size 0x4
    u32 palet;             // offset 0x80, size 0x4
    u32 color;             // offset 0x84, size 0x4
    u32 bg_mode;           // offset 0x88, size 0x4
    u32 bg_color;          // offset 0x8C, size 0x4
    u32 uni_half;          // offset 0x90, size 0x4
    u32 uni_table;         // offset 0x94, size 0x4
    u32 uni_ascii;         // offset 0x98, size 0x4
} _kanji_w;

typedef struct _kanji_tbl {
    // total size: 0x38
    u32 sort;      // offset 0x0, size 0x4
    u32 fontw;     // offset 0x4, size 0x4
    u32 fonth;     // offset 0x8, size 0x4
    u32 grada;     // offset 0xC, size 0x4
    u32 bound;     // offset 0x10, size 0x4
    u32 bsize;     // offset 0x14, size 0x4
    u8* pal_tbl;   // offset 0x18, size 0x4
    u32 pal_max;   // offset 0x1C, size 0x4
    u32 font_max;  // offset 0x20, size 0x4
    u32 one_size;  // offset 0x24, size 0x4
    u32 file_size; // offset 0x28, size 0x4
    u32 uni_half;  // offset 0x2C, size 0x4
    u32 uni_table; // offset 0x30, size 0x4
    u32 uni_ascii; // offset 0x34, size 0x4
} _kanji_tbl;

u32 ascii2sjis(u8 data, u32 sort);
u32 ascii2sjis_sce(u8 data);
u32 ascii2sjis_nec(u8 data);
u32 sjis2index(u32 code, u32 sort);
void unicode_puts(_kanji_w* kw, const s8* str);
u32* make_fbg_pkt(_kanji_w* kw, u32* p, u32* /* unused */, u32 han_f);
u32* make_fnt_pkt(_kanji_w* kw, u32* p, u32* img, u32 han_f);
u32* make_env_pkt(u32* p, u32 /* unused */, u32 /* unused */);
u32* make_pal_pkt(_kanji_w* kw, u32* p);
u32* get_img_adrs(_kanji_w* kw, u32 index);
u32* get_uni_adrs(_kanji_w* kw, u32 index);

extern u8 rgba_tbl16[64];

extern u8 rgba_tbl4[64];

extern u8 kata1[9];

extern u8 kata2[56];

extern _kanji_tbl kanji_tbl[14];

extern s32 knj_use_flag;
extern u8 ascii_chr_tbl[1];

extern _kanji_w kanji_w;

void KnjInit(u32 type, uintptr_t adrs, u32 disp_max, u32 top_dbp);

void KnjFinish();

s32 KnjUseCheck();

void KnjSetSize(s32 dispw, s32 disph);

void KnjLocate(s32 x, s32 y);

void KnjSetColor(u32 color);

void KnjSetAlpha(u32 alpha);

void KnjSetRgb(u32 color);

void KnjPuts(const s8* str);

u32* get_img_adrs(_kanji_w* kw, u32 index);

void KnjPrintf(const s8* fmt, ...);

void KnjFlush();

u32 sjis2jis_sce(u32 code);

u32 sjis2jis_nec(u32 code);

u32 sjis2index(u32 code, u32 sort);

u32 ascii2sjis(u8 data, u32 sort);

u32 ascii2sjis_sce(u8 data);

u32 ascii2sjis_nec(u8 data);

#endif

#else
#ifndef KNJSUB_WORK_H
#define KNJSUB_WORK_H

/* The Shift JIS and Unicode kanji drawing work (kanji_w) and the declarations of the functions that fill and read it,
   shared by knjsub.c and utf8_to_unicode.c. */

#include "cri/common_11.h"
#include "capcom/flps2dma.h"
#include "capcom/foundaps2.h"

#include "capcom/eestruct.h"
#include "capcom/libgraph_4.h"

#include "cri/stdio_4.h"
#include "cri/string_5.h"

#include "capcom/mw_stdarg.h"

typedef struct _rgba {
    // total size: 0x4
    u8 r; // offset 0x0, size 0x1
    u8 g; // offset 0x1, size 0x1
    u8 b; // offset 0x2, size 0x1
    u8 a; // offset 0x3, size 0x1
} _rgba;

typedef struct _kanji_w {
    // total size: 0x9C
    u32 type;              // offset 0x0, size 0x4
    u32 sort;              // offset 0x4, size 0x4
    u32 fontw;             // offset 0x8, size 0x4
    u32 fonth;             // offset 0xC, size 0x4
    u32 grada;             // offset 0x10, size 0x4
    u32 bound;             // offset 0x14, size 0x4
    u32 bsize;             // offset 0x18, size 0x4
    u32 fmax;              // offset 0x1C, size 0x4
    u32 fone;              // offset 0x20, size 0x4
    u32 pmax;              // offset 0x24, size 0x4
    uintptr_t font_adrs;   // offset 0x28, size 0x4
    uintptr_t img_adrs[2]; // offset 0x2C, size 0x8
    _rgba* rgba_adrs;      // offset 0x34, size 0x4
    u32* pack_top[2];      // offset 0x38, size 0x8
    u32* pack_fnt[2];      // offset 0x40, size 0x8
    u32 pack_idx;          // offset 0x48, size 0x4
    u32* pack_cur;         // offset 0x4C, size 0x4
    u32 pack_size;         // offset 0x50, size 0x4
    u32 fdbp;              // offset 0x54, size 0x4
    u32 pdbp;              // offset 0x58, size 0x4
    u32 mem_size;          // offset 0x5C, size 0x4
    u32 dmax;              // offset 0x60, size 0x4
    u32 dcur;              // offset 0x64, size 0x4
    u32 dlast;             // offset 0x68, size 0x4
    u32 dispw;             // offset 0x6C, size 0x4
    u32 disph;             // offset 0x70, size 0x4
    s32 x;                 // offset 0x74, size 0x4
    s32 y;                 // offset 0x78, size 0x4
    u32 z;                 // offset 0x7C, size 0x4
    u32 palet;             // offset 0x80, size 0x4
    u32 color;             // offset 0x84, size 0x4
    u32 bg_mode;           // offset 0x88, size 0x4
    u32 bg_color;          // offset 0x8C, size 0x4
    u32 uni_half;          // offset 0x90, size 0x4
    u32 uni_table;         // offset 0x94, size 0x4
    u32 uni_ascii;         // offset 0x98, size 0x4
} _kanji_w;

typedef struct _kanji_tbl {
    // total size: 0x38
    u32 sort;      // offset 0x0, size 0x4
    u32 fontw;     // offset 0x4, size 0x4
    u32 fonth;     // offset 0x8, size 0x4
    u32 grada;     // offset 0xC, size 0x4
    u32 bound;     // offset 0x10, size 0x4
    u32 bsize;     // offset 0x14, size 0x4
    u8* pal_tbl;   // offset 0x18, size 0x4
    u32 pal_max;   // offset 0x1C, size 0x4
    u32 font_max;  // offset 0x20, size 0x4
    u32 one_size;  // offset 0x24, size 0x4
    u32 file_size; // offset 0x28, size 0x4
    u32 uni_half;  // offset 0x2C, size 0x4
    u32 uni_table; // offset 0x30, size 0x4
    u32 uni_ascii; // offset 0x34, size 0x4
} _kanji_tbl;

u32 ascii2sjis(u8 data, u32 sort);
u32 ascii2sjis_sce(u8 data);
u32 ascii2sjis_nec(u8 data);
u32 sjis2index(u32 code, u32 sort);
void unicode_puts(_kanji_w* kw, const s8* str);
u32* make_fbg_pkt(_kanji_w* kw, u32* p, u32* /* unused */, u32 han_f);
u32* make_fnt_pkt(_kanji_w* kw, u32* p, u32* img, u32 han_f);
u32* make_env_pkt(u32* p, u32 /* unused */, u32 /* unused */);
u32* make_pal_pkt(_kanji_w* kw, u32* p);
u32* get_img_adrs(_kanji_w* kw, u32 index);
u32* get_uni_adrs(_kanji_w* kw, u32 index);

extern u8 rgba_tbl16[64];

extern u8 rgba_tbl4[64];

extern u8 kata1[9];

extern u8 kata2[56];

extern _kanji_tbl kanji_tbl[14];

extern s32 knj_use_flag;
extern u8 ascii_chr_tbl[1];

extern _kanji_w kanji_w;

void KnjInit(u32 type, uintptr_t adrs, u32 disp_max, u32 top_dbp);

void KnjFinish();

s32 KnjUseCheck();

void KnjSetSize(s32 dispw, s32 disph);

void KnjLocate(s32 x, s32 y);

void KnjSetColor(u32 color);

void KnjSetAlpha(u32 alpha);

void KnjSetRgb(u32 color);

void KnjPuts(const s8* str);

u32* get_img_adrs(_kanji_w* kw, u32 index);

void KnjPrintf(const s8* fmt, ...);

void KnjFlush();

u32 sjis2jis_sce(u32 code);

u32 sjis2jis_nec(u32 code);

u32 sjis2index(u32 code, u32 sort);

u32 ascii2sjis(u8 data, u32 sort);

u32 ascii2sjis_sce(u8 data);

u32 ascii2sjis_nec(u8 data);

#endif

#endif
