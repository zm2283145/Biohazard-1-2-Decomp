// cc: mwcps2-3.0b52-030722 -O3 -str readonly -DTARGET_PS2 -DDEBUG
/* BOTH GAMES | engine > text > knjsub.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/sf33rd/Source/PS2/mc/knjsub.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define kata1 D_00216C40
#define kata2 D_00216C50
#include "capcom/knjsub.h"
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


// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c sjis2jis_nec
u32 sjis2jis_nec(u32 code) {
    u16 hib;
    u16 lob;

    u32 var_s2;

    hib = (code >> 8) & 0xFF;
    lob = code & 0xFF;

    if (hib < 0xA0) {
        var_s2 = 0x71;
    } else {
        var_s2 = 0xB1;
    }

    hib -= var_s2;
    hib = hib * 2 + 1;

    if (lob > 0x7F) {
        lob -= 1;
    }

    if (lob >= 0x9E) {
        lob -= 0x7D;
        hib += 1;
    } else {
        lob -= 0x1F;
    }

    return (hib << 8) | lob;
}

u32 sjis2index(u32 code, u32 sort);

u32 ascii2sjis(u8 data, u32 sort);


// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c ascii2sjis_sce
u32 ascii2sjis_sce(u8 data) {
    // Maps control characters and space to full-width space
    if (data < 0x21) {
        return 0x8140;
    }

    // Maps printable ASCII chars
    if (data < 0x7F) {
        return data + 0x7FFF + 0x6D7F;
    }

    if (data < 0xA1) {
        return 0x8140;
    }

    if (data < 0xA6) {
        return kata1[data - 0xA1] + 0x7FFF + 0x6E01;
    }

    if (data == 0xB0) {
        return 0xEEBA;
    }

    if (data == 0xDE) {
        return 0xEEAA;
    }

    if (data == 0xDF) {
        return 0xEEA9;
    }

    return kata2[data - 0xA6] + 0x7FFF + 0x6F01;
}

u32 ascii2sjis_nec(u8 data);

s32 utf82unicode(const u8** str);

u32 unicode2index(_kanji_w* kw, u32 code);

u32* get_uni_adrs(_kanji_w* kw, u32 index);

u32* get_uni_adrs2(_kanji_w* kw, u32 code);

s32 is_unicode_han(_kanji_w* kw, u32 index);

void unicode_puts(_kanji_w* kw, const s8* str);

s32 KnjStrLen(const s8* str);

s32 KnjCheckCode(const s8* str);

u32* make_env_pkt(u32* p, u32  , u32  );

u32* make_img_pkt(u32* p, u32* img, u32 dbp, u32 dbw, u32 dbsm, u32 dsax, u32 dsay, u32 rrw, u32 rrh);

u32* make_pal_pkt(_kanji_w* kw, u32* p);

u32* make_fnt_pkt(_kanji_w* kw, u32* p, u32* img, u32 han_f);

u32* make_fbg_pkt(_kanji_w* kw, u32* p, u32*  , u32 han_f);
