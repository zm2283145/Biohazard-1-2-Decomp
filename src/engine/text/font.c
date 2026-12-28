/* BOTH GAMES | engine > text > font.c */
/* Drawing text on the screen. load_font_and_start_text_list reads a font file (DATA\ROM\FONT\*) and sets the main draw
   list up over it. draw_text_at_cursor then adds each character to that list as one small sprite, uploading the glyph's
   picture to the graphics chip again for every character it draws. Timed lines of text (create_text_message_unless_suppressed) are
   kept in a queue of 32 that draw_queued_messages draws every frame through draw_tagged_text_runs; that function
   reads Shift JIS text with two tags: <c n> picks colour n and <p n> centres the following lines. The debug text
   printer at the end of the file uses its own 8 by 8 picture sheet. */
#include "capcom/ee_stdarg.h"
#include "system.h"
#include "sce.h"
#include "drawlist.h"
#include "options.h"
#include "game.h"

void deactivate_queued_messages_by_text(u8 *t);

void select_draw_list(s32 alt);

u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);

typedef struct {
    s32 encoding;
    s32 glyphSize;
    s32 packed;
    s32 unk14;
    s32 uploadBytes;
    u8 *clutData;       /* 0x14: 2 bytes per entry */
    s32 cluts;
    s32 glyphs;
    s32 glyphBytes;
    s32 fontSize;       /* 0x24 */
    s32 glyphCount;     /* 0x28: with a Unicode font only: see DrawList */
    s32 pages;          /* 0x2C */
    s32 unicode;        /* 0x30 */
} FontInfo;             /* 0x34 */

/* The size of each of the main list's packet buffers. */
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
#define PACKET_BYTES 0x48170
#define FONT_GLYPHS 0x400   /* how many glyphs one of them holds */
#else
#define PACKET_BYTES 0x24170
#define FONT_GLYPHS 0x200
#endif

extern u32 D_00239F78[2];       /* DMA addresses of the two packet buffers */
extern u8 D_002C0FC0[PACKET_BYTES];
extern u8 D_0029CE40[PACKET_BYTES];
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
extern char *D_00216C20[]; /* font file names */
extern s32 D_0023BB30;
extern void (*D_0029B0D0[8])(void);

/* Debug text lines */
typedef struct {
    s16 used; /* 0x00 */
    s16 x;
    s16 y;
    s16 timer; /* 0x06: frames left */
    u8 size; /* 0x08 */
    s8 fade; /* 0x09: 1 fading in, 2 fading out at the end */
    u8 color; /* 0x0A: alpha */
    u8 prio; /* 0x0B */
    u8 text[0x80]; /* 0x0C */
} TextLine; /* 0x8C */

typedef struct {
    u8 unk0[0x10];
    TextLine line[32]; /* 0x10 */
} TextLines;

extern TextLines gTextLines;
void draw_queued_messages(void);
s32 is_overlay_loaded(s32 id, s32 slot);
s32 func_006AC490(void); /* GAME.BIN */
void draw_tagged_text_runs(s32 x, s32 y, s32 size, u8 *text, u8 color);
extern u8 D_48C024[]; /* (SUBMAIN.BIN) */
void clear_message_queue(void);
void close_status_menu(void); /* GAME.BIN */
#define SJIS_LEAD(c) (((c) >= 0x80 && (c) <= 0x9F) || ((c) >= 0xE0 && (c) <= 0xFF))
extern char D_00231CB8[]; /* "<p >" */
extern char D_00231CC0[]; /* "<c >" */
/* utf82unicode: the library copy at lib/sf3/.../knjsub_scan.c (flfntGetUTF8 in Auto Modellista): the character at
   *str, moving str on; -1 for a bad sequence. */
s32 utf82unicode(const u8 **str);
extern s32 flWidth;             /* the frame buffer's size */
extern s32 flHeight;
extern u32 D_00216980[]; /* colours for <c n> */
extern u32 D_0021699C[]; /* default colour */
void draw_text_at_cursor(char *s);
s32 classify_font_char_span(u8 *s);
s32 measure_text_width(u8 *s);
void draw_unicode_text(DrawList *dl, const u8 *s);
/* The length of a line, to tell whether it is empty: US File 1 v2.00 measures it, for UTF-8 text. */
#ifdef VERSION_F1_US_200
#define TEXT_LENGTH(s) measure_text_width((u8 *)(s))
#else
#define TEXT_LENGTH(s) strlen(s)
#endif
u8 *expand_unicode_glyph(DrawList *dl, s32 g);
u8 *get_next_glyph_buffer(DrawList *dl);
s32 lookup_font_codepoint(DrawList *dl, u32 c);
#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
static s32 is_glyph_in_range(DrawList *dl, u32 glyph);
#endif
u8 *expand_glyph_pixels_for_frame(DrawList *dl, s32 glyph);
u32 *append_font_texture_glyph_packet(DrawList *dl, u32 *p, u8 *glyph, s32 half);
s32 ascii2sjis_sce(u32 c);
u32 sjis2jis_nec(u32 sj);
s32 Font_SjisToJis(u32 sjis);
s32 disabled_feature_query_zero(s32 id);
s32 vsprintf(char *buf, const char *fmt, va_list ap);
void draw_text_no_shadow(char *s);
s32 set_up_picture_font_list(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp);
extern u32 D_00239F70[2];       /* DMA addresses of the second list's two packet buffers */
extern u8 D_002EE2C0[0x9180];
extern u8 D_002E5140[0x9180];
extern u16 D_003065E4[];
extern u8 D_003065BA[];
extern u8 D_003065BB[];

#ifdef VERSION_F2
extern unsigned char D_0023DBE0[];
extern unsigned char D_0023DC00[];
extern unsigned char D_0023DC20[];
extern unsigned char D_0023DC40[];
extern unsigned char D_0023DC60[];
extern unsigned char D_0023DC80[];
extern unsigned char D_0023DCA0[];
extern unsigned char D_0023DCC0[];
extern unsigned char D_0023DCE0[];
#endif

#ifndef VERSION_F2
char D_00231CD0[32] = "DATA\\ROM\\FONT\\SCE20I22.GF";

char D_00231CF0[32] = "DATA\\ROM\\FONT\\SCE20I22.BN";

char D_00231D10[32] = "DATA\\ROM\\FONT\\SCE20I22.NEC";

char D_00231D30[32] = "DATA\\ROM\\FONT\\SCE20I22.NE1";

char D_00231D50[32] = "DATA\\ROM\\FONT\\S20RM04.BIN";

char D_00231D70[32] = "DATA\\ROM\\FONT\\S20RM16.BIN";

char D_00231D90[32] = "DATA\\ROM\\FONT\\S20LE04.BIN";

char D_00231DB0[32] = "DATA\\ROM\\FONT\\D20GO04.BIN";

char *D_00216C20[8] = {
    (char *)D_00231CD0, (char *)D_00231CF0, (char *)D_00231D10, (char *)D_00231D30, (char *)D_00231D50,
    (char *)D_00231D70, (char *)D_00231D90, (char *)D_00231DB0,
};

char D_00231DD0[264] = "\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201"
    "\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201"
    "\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201\246\201@\201I"
    "\201h\201\224\201\220\201\223\201\225\201f\201i\201j\201\226\201{\201C\201|\201D\201^\202O\202P"
    "\202Q\202R\202S\202T\202U\202V\202W\202X\201F\201G\201\203\201\201\201\204\201H\201\227\202`\202a"
    "\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r\202s\202t"
    "\202u\202v\202w\202x\202y\201m\201\217\201n\201O\201Q\201e\202\201\202\202\202\203\202\204\202"
    "\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202"
    "\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\201o\201b\201p\201`"
    "\201E";
#endif

unsigned int D_00239F70[2] = {
    (unsigned int)D_002EE2C0, (unsigned int)D_002E5140,
};

unsigned int D_00239F78[2] = {
    (unsigned int)D_002C0FC0, (unsigned int)D_0029CE40,
};

#ifdef VERSION_F2
char *D_0021C4E0[12] = {
    (char *)D_0023DBE0, (char *)D_0023DC00, (char *)D_0023DC20, (char *)D_0023DC40, (char *)D_0023DC60,
    (char *)D_0023DC80, (char *)D_0023DCA0, (char *)D_0023DCC0, (char *)D_0023DCE0, NULL, NULL, NULL,
};
#endif

#ifdef VERSION_F2
unsigned char D_0023DBE0[32] = "DATA\\ROM\\FONT\\SCE20I22.GF";

unsigned char D_0023DC00[32] = "DATA\\ROM\\FONT\\SCE20I22.BN";

unsigned char D_0023DC20[32] = "DATA\\ROM\\FONT\\SCE20I22.NEC";

unsigned char D_0023DC40[32] = "DATA\\ROM\\FONT\\SCE20I22.NE1";

unsigned char D_0023DC60[32] = "DATA\\ROM\\FONT\\S20RM04.BIN";

unsigned char D_0023DC80[32] = "DATA\\ROM\\FONT\\S20RM16.BIN";

unsigned char D_0023DCA0[32] = "DATA\\ROM\\FONT\\D20LE04.BIN";

unsigned char D_0023DCC0[32] = "DATA\\ROM\\FONT\\D20GO04.BIN";

unsigned char D_0023DCE0[32] = "DATA\\ROM\\FONT\\S20LE04.BIN";
#endif

#ifdef VERSION_F2
extern unsigned char f2_D_001E8000[];
extern unsigned char f2_D_0020A0C8[];
extern unsigned char f2_D_00228400[];
#else
extern unsigned char D_001E8000[];
extern unsigned char D_0020A0C8[];
extern unsigned char D_00228400[];
#endif

u32 D_002169C0[16] = {
    0x00190000U, 0x004C0033U, 0x33330066U, 0x3366334CU, 0x664C3380U, 0x66806666U, 0x99809966U, 0xFF80CC80U,
    0xFF80FF80U, 0xFF80FF80U, 0xCC33FF80U, 0xCC66CC4CU, 0x994CCC80U, 0x99809966U, 0x66806666U, 0x00803380U,
};

u32 D_00216A00[16] = {
    0xF02AF000U, 0xF080F055U, 0x33000000U, 0x33003300U, 0x66003300U, 0x66006600U, 0x99009900U, 0xFF00CC00U,
    0xA080F080U, 0x00805080U, 0xFF80FF80U, 0xFF80FF80U, 0xFF80FF80U, 0xFF80FF80U, 0xFF80FF80U, 0xFF80FF80U,
};

u32 D_00216A40[16] = {
    0xFF2EFF00U, 0xFF7FFF5FU, 0x33000000U, 0x33003300U, 0x66003300U, 0x66006600U, 0x99009900U, 0xFF00CC00U,
    0xA080F080U, 0x00805080U, 0xFF80FF80U, 0xFF80FF80U, 0xFF80FF80U, 0xFF80FF80U, 0xFF80FF80U, 0xFF80FF80U,
};

#ifdef VERSION_F2
FontInfo D_00216A80[9] = {
    { 0, 22, 0, 0, 256, (u8 *)D_002169C0, 2, 8836, 242, (s32)f2_D_0020A0C8, 0, 0, 0 },
    { 0, 22, 0, 1, 0, (u8 *)D_002169C0, 2, 8836, 256, (s32)f2_D_00228400, 0, 0, 0 },
    { 1, 22, 0, 1, 0, (u8 *)D_002169C0, 2, 7808, 256, (s32)f2_D_001E8000, 0, 0, 0 },
    { 1, 22, 0, 1, 0, (u8 *)D_002169C0, 2, 4375, 256, 0x111700, 0, 0, 0 },
    { 1, 20, 1, 0, 256, (u8 *)D_00216A00, 2, 7808, 100, 0xBEA00, 0, 0, 0 },
    { 1, 20, 0, 1, 0, (u8 *)D_00216A00, 2, 7808, 256, (s32)f2_D_001E8000, 0, 0, 0 },
    { 1, 20, 1, 0, 256, (u8 *)D_00216A40, 2, 7808, 100, 0xBEA00, 0, 0, 0 },
    { 1, 20, 1, 0, 256, (u8 *)D_00216A40, 2, 7808, 100, 0xBEA00, 0, 0, 0 },
    { 1, 20, 1, 0, 256, (u8 *)D_00216A00, 2, 7808, 100, 0xBEA00, 0, 0, 0 },
};
#else
FontInfo D_00216A80[8] = {
    { 0, 22, 0, 0, 256, (u8 *)D_002169C0, 2, 8836, 242, (s32)D_0020A0C8, 0, 0, 0 },
    { 0, 22, 0, 1, 0, (u8 *)D_002169C0, 2, 8836, 256, (s32)D_00228400, 0, 0, 0 },
    { 1, 22, 0, 1, 0, (u8 *)D_002169C0, 2, 7808, 256, (s32)D_001E8000, 0, 0, 0 },
    { 1, 22, 0, 1, 0, (u8 *)D_002169C0, 2, 4375, 256, 0x111700, 0, 0, 0 },
    { 1, 20, 1, 0, 256, (u8 *)D_00216A00, 2, 7808, 100, 0xBEA00, 0, 0, 0 },
    { 1, 20, 0, 1, 0, (u8 *)D_00216A00, 2, 7808, 256, 0x1E8000, 0, 0, 0 },
    { 1, 20, 1, 0, 256, (u8 *)D_00216A00, 2, 7808, 100, 0xBEA00, 0, 0, 0 },
    { 1, 20, 1, 0, 256, (u8 *)D_00216A40, 2, 7808, 100, 0xBEA00, 0, 0, 0 },
};
#endif

/* set_up_font_over_vram: set up font over graphics memory.
   Sets the font up over the VRAM block D_003065E4 holds, 0 when there is none.
   Both games. */
s32 set_up_font_over_vram(s32 a, s32 b) {
#ifdef VERSION_F2_PAL
    gOptions.unk2A = 1;
    return b;
#else
#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)
    if (gOptions.unk3 == 2) {
        gOptions.unk2A = 1;
        return b;
    }
#endif
    if (D_003065E4[0] == 0) {
        D_003065BA[0] = 0;
        return 0;
    }
    return set_up_picture_font_list(a, (u8 *)b, 0x80, D_003065E4[0]);
#endif
}

/* Sets the width of the characters, their height and the step to the next line to size, on the list that text goes
   to now.
   Both games. */
void set_font_square_size(s32 size) {
    gTextDrawList->size = size;
    gTextDrawList->height = size;
}

/* Sets the active font's text position.
   Both games. */
void set_active_font_cursor_xy(s32 x, s32 y) {
    gTextDrawList->x = x;
    gTextDrawList->y = y;
}

/* Sets the active font's draw depth.
   Both games. */
void set_active_font_draw_order(s32 z) {
    gTextDrawList->z = z;
}

/* Sets whether the active font draws without its black shadow (0 draws the shadow).
   File 1 only. */
void set_active_font_no_shadow(s32 v) {
    gTextDrawList->noShadow = v;
}

/* Sets the flag that switches render state 0x6C on when the main list is sent.
   Both games. */
void set_active_font_render_flag(s32 v) {
    gTextDrawList->unkA0 = v;
}

/* Sets the active font's palette (CLUT) index.
   Both games. */
void set_active_font_palette_index(s32 clut) {
    gTextDrawList->clutIndex = clut;
}

/* Sets the active font's colour (packed RGBA).
   Both games. */
void set_active_font_packed_rgba(u32 color) {
    gTextDrawList->color = color;
}

#ifdef VERSION_F2_PAL
u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h) {
    u64 *q;
    s32 nibbles;
    u32 qwc;
    u32 f;

    f = psm & 7;
    nibbles = 8;
    if (f == 0) {
        nibbles = 8;
    }
    if (f == 1) {
        nibbles = 6;
    }
    if (f == 2) {
        nibbles = 4;
    }
    if (f == 3) {
        nibbles = 2;
    }
    if (f == 4) {
        nibbles = 1;
    }
    f = nibbles * (w * h);
    qwc = f >> 5;
    if ((f & 0x1F) != 0) {
        qwc = qwc + 1;
    }
    *p++ = 0x10000007;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x51000007;
    q = (u64 *)p;
    *q++ = 5 | ((u64)0x10000000 << 32);
    *q++ = 0xE;
    *q++ = 0;
    *q++ = 0x3F;
    *q++ = ((u64)(u32)dbp << 32) | ((u64)(u32)dbw << 48) | ((u64)(u32)psm << 56);
    *q++ = 0x50;   /* BITBLTBUF */
    *q++ = ((u64)(u32)dx << 32) | ((u64)(u32)dy << 48);
    *q++ = 0x51;   /* TRXPOS */
    *q++ = (u32)w | ((u64)(u32)h << 32);
    *q++ = 0x52;  /* TRXREG */
    *q++ = 0;
    *q++ = 0x53;  /* TRXDIR */
    *q++ = (s64)(s32)qwc | (0x8000 | ((u64)0x08000000 << 32));
    *q++ = 0;
    p = (u32 *)q;
    *p++ = qwc | 0x30000000;
    *p++ = src;
    *p++ = 0;
    *p++ = qwc | 0x51000000;
    return p;
}
#else
u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h) {
    s32 nibbles;
    u32 qwc;
    u32 f;

    f = psm & 7;
    nibbles = 8;
    if (f == 0) {
        nibbles = 8;
    }
    if (f == 1) {
        nibbles = 6;
    }
    if (f == 2) {
        nibbles = 4;
    }
    if (f == 3) {
        nibbles = 2;
    }
    if (f == 4) {
        nibbles = 1;
    }
    f = nibbles * (w * h);
    qwc = f >> 5;
    if ((f & 0x1F) != 0) {
        qwc = qwc + 1;
    }
    p[0] = 0x10000007;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000007;
    ((u64 *)p)[2] = 5 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F;
    ((u64 *)p)[6] = ((u64)(u32)dbp << 32) | ((u64)(u32)dbw << 48) | ((u64)(u32)psm << 56);
    ((u64 *)p)[7] = 0x50;   /* BITBLTBUF */
    ((u64 *)p)[8] = ((u64)(u32)dx << 32) | ((u64)(u32)dy << 48);
    ((u64 *)p)[9] = 0x51;   /* TRXPOS */
    ((u64 *)p)[10] = (u32)w | ((u64)(u32)h << 32);
    ((u64 *)p)[11] = 0x52;  /* TRXREG */
    ((u64 *)p)[12] = 0;
    ((u64 *)p)[13] = 0x53;  /* TRXDIR */
    ((u64 *)p)[14] = (s64)(s32)qwc | (0x8000 | ((u64)0x08000000 << 32));
    ((u64 *)p)[15] = 0;
    p[32] = qwc | 0x30000000;
    p[33] = src;
    p[34] = 0;
    p[35] = qwc | 0x51000000;
    return p + 36;
}
#endif

/* GS packet at the start of a list: sets the blend mode (register 0x42) and clamps texture coordinates to the
   glyph size (register 0x08).
   Both games. */
#ifdef VERSION_F2_PAL
u32 *append_font_blend_and_clamp_packet(u32 *p, s32 size) {
    u64 *q;
    s32 m = size - 1;

    *p++ = 0x10000003;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x51000003;
    q = (u64 *)p;
    *q++ = 2 | ((u64)0x10000000 << 32);
    *q++ = 0xE;
    *q++ = 0x44;
    *q++ = 0x42;
    *q++ = ((s64)m << 14) | 0xA | ((s64)m << 34);
    *q++ = 8;
    return (u32 *)q;
}
#else
u32 *append_font_blend_and_clamp_packet(u32 *p, s32 size) {
    s32 m = size - 1;

    p[0] = 0x10000003;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000003;
    ((u64 *)p)[2] = 2 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0x44;
    ((u64 *)p)[5] = 0x42;
    ((u64 *)p)[6] = ((s64)m << 14) | 0xA | ((s64)m << 34);
    ((u64 *)p)[7] = 8;
    return p + 16;
}
#endif

/* The same as append_font_blend_and_clamp_packet's packet, then the Z buffer register with writes masked.
   Both games. */
u32 *append_font_gs_state_packet(u32 *p, s32 size) {
    u32 zbp = flPs2State.zbp >> 5;
    u32 zpsm = flPs2State.zPsm;
    s64 m = size - 1;

    p[0] = 0x10000004;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000004;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0x44;
    ((u64 *)p)[5] = 0x42;
    ((u64 *)p)[6] = (m << 14) | 0xA | (m << 34);
    ((u64 *)p)[7] = 8;
    ((u64 *)p)[8] = (u64)zbp | ((u64)zpsm << 24) | ((u64)1 << 32);
    ((u64 *)p)[9] = 0x4E;
    return p + 20;
}

/* Upload the palettes
   Both games. */
u32 *append_font_palette_uploads(DrawList *dl, u32 *p) {
    u32 i = 0;

    for (; i < (u32)dl->cluts; i++) {
        p = append_gs_image_upload_dma_packet(p, (u32)((u8 *)dl->clut + (i << 6)), dl->cbp + i, 1, 0, 0, 0, 8, 2);
    }
    return p;
}

/* Sets up the main text list for font `mode` loaded at `font`: its two glyph buffers and palettes are placed after the
   file, and both packet buffers get their first packets.
   Both games. */
/* match: `font` itself walks the space after the file, so the cursor takes the parameter's register */
void set_up_main_list_for_font(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp) {
    DrawList *dl = &gDrawList;
    s32 j;
    u32 *c;
    u8 *src;
    u32 i;
    s32 b;
    FontInfo *f;

    memset(dl, 0, sizeof(DrawList) - 8);
    memset(D_002C0FC0, 0, sizeof(D_002C0FC0));
    memset(D_0029CE40, 0, sizeof(D_0029CE40));
    gDrawList.mode = mode;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    gDrawList.sendNow = 0;
#endif
    gDrawList.bufferBytes = PACKET_BYTES;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    gDrawList.noShadow = 0;
    gDrawList.unkA0 = 0;
#endif
    f = &D_00216A80[gDrawList.mode];
    gDrawList.encoding = f->encoding;
    gDrawList.glyphSize = f->glyphSize;
    gDrawList.packed = f->packed;
    gDrawList.unk14 = f->unk14;
    gDrawList.uploadBytes = f->uploadBytes;
    gDrawList.glyphs = f->glyphs;
    gDrawList.glyphBytes = f->glyphBytes;
    gDrawList.cluts = f->cluts;
    gDrawList.maxGlyphs = maxGlyphs;
#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
    gDrawList.glyphCount = f->glyphCount;
    gDrawList.unk90 = f->pages;
    gDrawList.unicode = f->unicode;
#endif
    gDrawList.font = font;
    font = (u8 *)(((u32)font + f->fontSize + 0x3F) & ~0x3F);
    for (b = 0; b < 2; b++) {
        dl->glyphBuf[b] = font;
        font = (u8 *)(((u32)font + dl->uploadBytes * dl->maxGlyphs + 0x3F) & ~0x3F);
    }
    dl->clut = (u32 *)font;
    src = f->clutData;
    c = dl->clut;
    for (i = 0; i < (u32)dl->cluts; i++) {
        for (j = 0; j < 16; j++) {
            ((u8 *)c)[3] = src[0];
            ((u8 *)c)[0] = ((u8 *)c)[1] = ((u8 *)c)[2] = src[1];
            src += 2;
            c++;
        }
    }
    font += dl->cluts << 6;
    dl->tbp = tbp;
    dl->cbp = tbp + 2;
    for (b = 0; b < 2; b++) {
        dl->buf[b] = append_font_palette_uploads(dl, append_font_blend_and_clamp_packet((u32 *)(dl->head[b] =
                D_00239F78[b]), dl->glyphSize));
    }
    dl->cur = 0;
#ifdef VERSION_F2_PAL
    dl->start = dl->ptr = dl->buf[0];
#else
    dl->ptr = dl->buf[0];
#endif
    dl->memoryBytes = font - dl->font;
    dl->size = dl->glyphSize;
    dl->x = 0;
    dl->y = 0;
    dl->z = -2;
    dl->clutIndex = 0;
    dl->color = 0x80808080;
    dl->unk88 = 0;
    select_draw_list(0);
}

/* Sets the second draw list up for font mode over the font file at font, with no glyph buffers of its own, and
   returns the font file's address.
   Both games. */
s32 set_up_picture_font_list(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp) {
    s32 j;
    u32 *c;
    u8 *src;
    u32 i;
    s32 b;
    DrawList *dl = &D_0029CCD0;
    FontInfo *f;

    memset(dl, 0, sizeof(DrawList) - 8);
    memset(D_002EE2C0, 0, sizeof(D_002EE2C0));
    memset(D_002E5140, 0, sizeof(D_002E5140));
    D_0029CCD0.mode = mode;
    D_0029CCD0.bufferBytes = 0x9180;
    f = &D_00216A80[D_0029CCD0.mode];
    D_0029CCD0.encoding = f->encoding;
    D_0029CCD0.glyphSize = f->glyphSize;
    D_0029CCD0.packed = f->packed;
    D_0029CCD0.unk14 = f->unk14;
    D_0029CCD0.uploadBytes = f->uploadBytes;
    D_0029CCD0.glyphs = f->glyphs;
    D_0029CCD0.glyphBytes = f->glyphBytes;
    D_0029CCD0.cluts = f->cluts;
    D_0029CCD0.maxGlyphs = maxGlyphs;
#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)
    D_0029CCD0.glyphCount = f->glyphCount;
    D_0029CCD0.unk90 = f->pages;
    D_0029CCD0.unicode = f->unicode;
#endif
    D_0029CCD0.font = font;
    font = (u8 *)(((u32)font + 0x2703F) & ~0x3F);
    D_0029CCD0.clut = (u32 *)font;
    src = f->clutData;
    c = D_0029CCD0.clut;
    for (i = 0; i < (u32)dl->cluts; i++) {
        for (j = 0; j < 16; j++) {
            ((u8 *)c)[3] = src[0];
            ((u8 *)c)[0] = ((u8 *)c)[1] = ((u8 *)c)[2] = src[1];
            src += 2;
            c++;
        }
    }
    font += dl->cluts << 6;
    dl->tbp = tbp;
    dl->cbp = tbp + 2;
    for (b = 0; b < 2; b++) {
        dl->buf[b] = append_font_palette_uploads(dl, append_font_gs_state_packet((u32 *)(dl->head[b] = D_00239F70[b]), dl->glyphSize));
    }
    dl->cur = 0;
    dl->ptr = dl->buf[0];
    dl->memoryBytes = font - dl->font;
    D_003065BA[0] = 1;
    dl->size = dl->glyphSize;
    dl->x = 0;
    dl->y = 0;
    dl->z = 10;
    dl->clutIndex = 0;
    dl->color = 0x80808080;
    gDrawList.unk88 = -1;
    return (s32)dl->font;
}

void set_up_main_list_in_own_memory(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp) {
    s32 i;
    s32 j;
    u32 *c;
    u8 *src;
    FontInfo *f;
    u32 packetBytes;
    u32 *pp;
    DrawList *dl = &gDrawList;

    memset(dl, 0, sizeof(DrawList) - 8);
    gDrawList.mode = mode;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    gDrawList.sendNow = 0;
#endif
    gDrawList.bufferBytes = 0x48170;
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
    gDrawList.noShadow = 0;
    gDrawList.unkA0 = 0;
#endif
    f = &D_00216A80[gDrawList.mode];
    gDrawList.encoding = f->encoding;
    gDrawList.glyphSize = f->glyphSize;
    gDrawList.packed = f->packed;
    gDrawList.unk14 = f->unk14;
    gDrawList.uploadBytes = f->uploadBytes;
    gDrawList.glyphs = f->glyphs;
    gDrawList.glyphBytes = f->glyphBytes;
    gDrawList.cluts = f->cluts;
    gDrawList.maxGlyphs = maxGlyphs;
#ifdef VERSION_F2_PAL
    gDrawList.glyphCount = f->glyphCount;
    gDrawList.unk90 = f->pages;
    gDrawList.unicode = f->unicode;
#endif
    gDrawList.font = font;
    font = (u8 *)(((u32)font + f->fontSize + 0x3F) & ~0x3F);
    for (i = 0; i < 2; i++) {
        dl->glyphBuf[i] = font;
        font = (u8 *)(((u32)font + dl->uploadBytes * dl->maxGlyphs + 0x3F) & ~0x3F);
    }
    dl->clut = (u32 *)font;
    c = dl->clut;
    src = f->clutData;
    for (i = 0; i < (u32)dl->cluts; i++) {
        for (j = 0; j < 16; j++) {
            ((u8 *)c)[3] = *src++;
            ((u8 *)c)[0] = ((u8 *)c)[1] = ((u8 *)c)[2] = *src++;
            c++;
        }
    }
    font += dl->cluts * 64;
    packetBytes = (dl->cluts * 144 + 0x8F + dl->maxGlyphs * 288) & ~0x3F;
    dl->tbp = tbp;
    dl->cbp = tbp + 2;
    for (i = 0; i < 2; i++) {
        dl->head[i] = (u32)font;
        pp = (u32 *)font;
        font += packetBytes;
        pp = append_font_blend_and_clamp_packet(pp, dl->glyphSize);
        pp = append_font_palette_uploads(dl, pp);
        dl->buf[i] = pp;
    }
    dl->cur = 0;
#ifdef VERSION_F2_PAL
    dl->start = dl->ptr = dl->buf[0];
#else
    dl->ptr = dl->buf[0];
#endif
    dl->memoryBytes = font - dl->font;
    dl->size = dl->glyphSize;
    dl->x = 0;
    dl->y = 0;
    dl->z = -2;
    dl->clutIndex = 0;
    dl->color = 0x80808080;
    dl->unk88 = 0;
    select_draw_list(0);
#ifdef VERSION_F2_PAL
    set_active_font_no_shadow(1);
#endif
}

#ifdef VERSION_F2
extern s32 D_0024AD48;          /* the second font's memory handle */
extern char *D_0021C4E0[];      /* font file names */
void free_image_buffer(void);

/* Loads the eighth font file into its own 2.5 MB block and sets the main draw list up over it. File 2 only.
   File 2 only. */
#ifdef VERSION_F2_PAL
void load_eighth_font_into_own_block(void) {
    u8 *buf;

    gOptions.fontReady = 0;
    buf = gOptions.fontBuf;
    if (gOptions.fontLoaded != 1 || gDrawList.mode != 0) {
        if (gfx_decode_image_dispatch(D_00216C20[0], buf, 1, 0) > 0) {
            gOptions.fontLoaded = 1;
        }
    }
    set_up_main_list_for_font(0, buf, FONT_GLYPHS, gOptions.fontTbp);
    gOptions.fontReady = 1;
    set_active_font_render_flag(0);
}
#else
void load_eighth_font_into_own_block(void) {
    void *buf;

    if (D_0024AD48 == 0) {
        D_0024AD48 = flPS2GetSystemMemoryHandle(0x280000, 1);
        if (D_0024AD48 == 0) {
            return;
        }
    }
    buf = (void *)flPS2GetSystemBuffAdrs(D_0024AD48);
    if (buf == NULL) {
        free_image_buffer();
        return;
    }
    gfx_decode_image_dispatch(D_0021C4E0[7], buf, 1, 0);
    D_003065BB[0] = 1;
    set_up_main_list_in_own_memory(7, buf, 0x600, D_003065E4[0]);
}
#endif
#endif

/* match: opt_propagation off masks the mode once, into its own register */
#pragma push
#pragma opt_propagation off
/* Loads font file mode (its top bit set means the file is already loaded), sets the main draw list up over it and
   starts the text.
   Both games. */
void load_font_and_start_text_list(u32 mode) {
    s32 loaded;
    u8 *buf;

#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)
    mode = (gOptions.unk3 == 2) ? 8 : mode;
#endif
    gOptions.fontReady = 0;
    buf = gOptions.fontBuf;
    loaded = (mode & 0x80000000) != 0;
    mode &= 0x7FFFFFFF;
    if (gOptions.fontLoaded != 1 || mode != gDrawList.mode) {
        if (loaded) {
            return;
        }
        if (gfx_decode_image_dispatch(D_00216C20[mode], buf, 1, 0) > 0) {
            gOptions.fontLoaded = 1;
        }
    }
    set_up_main_list_for_font(mode, buf, FONT_GLYPHS, gOptions.fontTbp);
    gOptions.fontReady = 1;
    set_active_font_render_flag(0);
}
#pragma pop

/* Adds a function to the per-frame draw callbacks (at most 8) unless it is already there.
   Both games. */
void register_unique_render_callback_up(void (*fn)(void)) {
    s32 i;

    for (i = 0; i < D_0023BB30; i++) {
        if (D_0029B0D0[i] == fn) {
            return;
        }
    }
    if (D_0023BB30 != 8) {
        D_0029B0D0[D_0023BB30] = fn;
        D_0023BB30++;
    }
}

/* Removes a per-frame callback.
   Both games. */
void unregister_render_callback(void (*fn)(void)) {
    s32 i;

    for (i = 0; i < D_0023BB30; i++) {
        if (D_0029B0D0[i] == fn) {
            D_0029B0D0[i] = NULL;
            break;
        }
    }
    if (i >= D_0023BB30) {
        return;
    }
    for (; i < D_0023BB30 - 1; i++) {
        D_0029B0D0[i] = D_0029B0D0[i + 1];
    }
    D_0029B0D0[i] = NULL;
    D_0023BB30--;
}

/* Tells whether a line of size at y can be added: no when a line of a smaller priority number overlaps it on the
   screen or all 32 lines are in use.
   Both games. */
static s32 admit_text_priority_span(s32 prio, s32 x, s32 y, s32 size) {
    TextLines *t = &gTextLines;
    TextLine *l;
    s32 i;
    s32 bottom = y + size;

    for (l = gTextLines.line, i = 0; i < 32; i++, l++) {
        if (l->used != 0 && l->prio < prio && l->y < bottom && y < l->y + l->size) {
            return 0;
        }
    }
    for (l = t->line, i = 0; i < 32; i++, l++) {
        if (l->used == 0) {
            return 1;
        }
    }
    return 0;
}

/* Returns 0 when a line with the same text is already shown at y, else 1.
   Both games. */
s32 is_message_new(s32 x, s32 y, u8 *text) {
    TextLine *l = gTextLines.line;
    s32 i;

    for (i = 0; i < 32; i++, l++) {
        if (l->used != 0 && l->y == y && strcmp((char *)l->text, (char *)text) == 0) {
            return 0;
        }
    }
    return 1;
}

/* Puts up a line of text (fade 0: at once, else fading in) if nothing above prio is in its way;
   its alpha, or NULL.
   Both games. */
u8 *create_queued_text_record(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text, s32 fade) {
    TextLines *t = &gTextLines;
    TextLine *l;
    s32 i;

    if (admit_text_priority_span(prio, x, y, size) == 0) {
        return NULL;
    }
    if (is_message_new(x, y, text) == 0) {
        return NULL;
    }
    for (i = 0, l = t->line; i < 32; i++, l++) {
        if (l->used == 0) {
            break;
        }
    }
    if (i == 32) {
        return NULL;
    }
    l->used = 1;
    l->prio = prio;
    l->x = x & 0xFFFE;
    l->y = y & 0xFFFE;
    strcpy((char *)l->text, (char *)text);
    l->timer = timer;
    l->size = size;
    if (fade == 0) {
        l->color = 0x80;
    } else {
        l->color = 0;
    }
    l->fade = (s16)fade;
    return &l->color;
}

/* Shows a line of text with no fade, except that a line of priority below 6 is dropped while the game shows the text
   itself (an overlay is loaded and the game's own check says so).
   Both games. */
void create_text_message_unless_suppressed(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text) {
    if (is_overlay_loaded(2, 0) && gOptions.inGame != 0 && prio < 6 && func_006AC490()) {
        return;
    }
    create_queued_text_record(prio, x, y, timer, size, text, 0);
}

/* Shows text at x, y for timer frames (prio 1, no fade) at alpha.
   Both games. */
void create_priority1_text_message_alpha(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha) {
    u8 *a = create_queued_text_record(1, x, y, timer, size, text, 0);

    if (a != NULL) {
        *a = alpha;
    }
}



/* Drops the text of every line in use that is timed and has a priority.
   Both games. */
void clear_timed_messages(void) {
    TextLine *l = gTextLines.line;
    s32 i;

    for (i = 0; i < 32; i++, l++) {
        if (l->used != 0 && l->timer != 0 && l->prio != 0) {
            deactivate_queued_messages_by_text(l->text);
        }
    }
}

/* Takes away the lines showing text t.
   Both games. */
void deactivate_queued_messages_by_text(u8 *t) {
    TextLine *l = gTextLines.line;
    s32 i = 0;

    do {
        if (l->used != 0 && strcmp((char *)l->text, (char *)t) == 0) {
            l->used = 0;
        }
        i++;
        l++;
    } while (i < 32);
}

/* Clears every line.
   Both games. */
void clear_message_queue(void) {
    memset(&gTextLines, 0, sizeof(TextLines));
}

/* Clears the 32 queued text lines and registers the callback that draws them.
   Both games. */
void start_message_queue(void) {
    memset(&gTextLines, 0, sizeof(TextLines));
    register_unique_render_callback_up(draw_queued_messages);
}

/* Does nothing.
   File 1 only. */
void func_001B2C70(void) {
}

/* Does nothing.
   File 1 only. */
void func_001B2C80(void) {
}

/* Selects font 6, then clears the queued text lines and registers their draw callback.
   Both games. */
void select_font6_reset_text_workspace(void) {
#ifdef VERSION_F1_PAL
    if (gOptions.fontReady == 1) {
        return;
    }
#endif
    load_font_and_start_text_list(6);
    start_message_queue();
}

/* The text is cleared and its drawing taken off the frame's jobs.
   Both games. */
void clear_text_queue_and_unregister(void) {
    clear_message_queue();
    unregister_render_callback(draw_queued_messages);
    if (gOptions.unk2A == 1) {
        return;
    }
}

/* Hide lines covered by a higher-priority line
   Both games. */
/* match: b is set between y and end, and prio declared before them: the original's registers. */
void suppress_overlapping_text(void) {
    TextLines *t = &gTextLines;
    TextLine *a = gTextLines.line;
    TextLine *b;
    s32 i;
    s32 j;
    s32 prio;
    s32 y;
    s32 end;

    for (i = 0; i < 32; i++, a++) {
        if (a->used == 0) {
            continue;
        }
        y = a->y;
        b = t->line;
        end = y + a->size;
        prio = a->prio;
        for (j = 0; j < 32; j++, b++) {
            if (b->used != 0 && b->prio < prio && b->y < end && y < b->y + b->size) {
                a->used = 0;
                break;
            }
        }
    }
}

/* Each frame, when messages are switched on, draws every used line of the text queue at its position, size and
   colour.
   Both games. */
void draw_queued_messages(void) {
    TextLine *l;
    s32 i;

    if (gOptions.fontReady != 0 && D_48C024[0] == 0) {
        suppress_overlapping_text();
        l = gTextLines.line;
        set_active_font_draw_order(-2);
        i = 0;
        do {
            if (l->used != 0) {
                draw_tagged_text_runs(l->x, l->y, l->size, l->text, l->color);
            }
            i++;
            l++;
        } while (i < 32);
    }
}

/* Once a frame: counts down each line's timer, fades lines in and out, and removes finished ones. It does nothing
   while the map is open, and clears the queue when the font is not loaded. For a line of priority 0 while an
   overlay is loaded in the game it also asks the game to hide its own text.
   Both games. */
void advance_queued_text_lifetimes(void) {
    TextLine *l;
    s32 i;
    s32 busy;
    s32 a;

    if (gGame.mapOpen != 0) {
        return;
    }
    if (gOptions.inGame != 0) {
        gGame.unkBC = 1;
    }
    if (gOptions.fontLoaded == 0) {
        clear_message_queue();
        unregister_render_callback(draw_queued_messages);
        return;
    }
    busy = is_overlay_loaded(2, 0);
    l = gTextLines.line;
    for (i = 0; i < 32; i++, l++) {
        if (l->used == 0) {
            continue;
        }
        l->timer--;
        if (l->timer == 0) {
            l->used = 0;
            continue;
        }
        if (busy != 0 && gOptions.inGame != 0 && l->prio == 0) {
            close_status_menu();
            gGame.unkBC = 0;
        }
        switch (l->fade) {
        case 0:
            break;
        case 1:
            if (l->color < 100) {
                l->color += 5;
            } else {
                l->color += 3;
            }
            if (l->color >= 0x80) {
                l->color = 0x80;
                l->fade = 2;
            }
            break;
        case 2:
            if (l->timer < 0x1F && l->color != 0) {
                a = l->color - 4;
                if (a < 0) {
                    a = 0;
                }
                l->color = a;
            }
            break;
        }
    }
}

/* Reads the tag that starts with `c` ("<p >", "<c >") into tag; s is the text after `c`.
   Both games. */
static inline void read_tag(char *tag, u8 *s, u32 c) {
    u8 t;
    s32 i;

    tag[0] = c;
    for (i = 1; i < 4; i++) {
        if (((char *)s)[i - 1] == 0) {
            break;
        }
        t = s[(s32)(i - 1)];
        /* @bug: this tests c, the '<' that opened the tag, not the byte just read (t), so a Shift JIS lead byte inside
           the tag never ends it early; the tag is cut at 3 bytes whatever it holds. */
        if (SJIS_LEAD(c)) {
            break;
        }
        tag[i] = t;
    }
    tag[i] = 0;
}

/* Width of a line in half-width units (tags don't count)
   Both games. */
s32 measure_first_line_half_width(u8 *s) {
    char tag[8];
    s32 n = 0;
    char *mid = &tag[2];
    u32 c;

    for (;;) {
        c = *(u8 *)s++;
        if (c == 0 || c == '\n') {
            break;
        }
        if (SJIS_LEAD(c)) {
            n++;
            if (*s++ == 0) {
                break;
            }
            n++;
            continue;
        }
        if (c == '<') {
            read_tag(tag, s, c);
            if (*mid != 0) {
                *mid = ' ';
            }
            if (strcmp((char *)tag, D_00231CB8) == 0) {
                s += 3;
                continue;
            }
            if (strcmp((char *)tag, D_00231CC0) == 0) {
                s += 3;
                continue;
            }
        }
        n++;
    }
    return n;
}

/* Draw a string at (x, y); \n starts a new line at x. The tags: "<p n>" centres the following lines when n is
   not 0 and "<c n>" picks colour n.
   Both games. */
#if defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
void draw_tagged_text_runs(s32 x, s32 y, s32 size, u8 *text, u8 alpha) {
    u32 c;
    s32 arg;
    u8 buf[0x200];
    char tag[8];
    s32 done;
    u8 *o;
    s32 shift;
    s32 centre;
    s32 colorIndex;
#ifdef VERSION_F1_PAL
    char *tagArg = &tag[2];
#else
    char *tagArg;
#endif
    s32 half;
    s32 i;
    s32 span;
    u32 alphaBits;
    s32 width;
    s32 cx;

    if (text == NULL) {
        return;
    }
    set_font_square_size(size);
    set_active_font_palette_index(0);
    colorIndex = 7;
    cx = x;
    buf[0] = 0;
    o = buf;
    centre = 0;
    set_font_square_size(size);
    set_active_font_palette_index(0);
    alphaBits = (alpha & 0xFF) << 24;
    set_active_font_packed_rgba(alphaBits | (D_0021699C[0] & 0xFFFFFF));
    set_active_font_cursor_xy(x, y);
    done = 0;
    half = size / 2;
    for (;;) {
        if (done == 0 && centre != 0) {
            width = measure_first_line_half_width(text);
            if (width == 0) {
                return;
            }
            cx = (640 - width * half) / 2;
            set_active_font_cursor_xy(cx, y);
            done = 1;
        }
        span = classify_font_char_span(text);
        shift = !(span & 0x10);
        switch (span & 3) {
        case 1:
            c = *text++;
            if (c == 0 || c == '\r') {
                goto finish;
            }
            if (c == '\n') {
                cx = x;
                y += size;
                done = 0;
                goto flush;
            }
            if (c < 0x80 && c == '<') {
                tag[0] = c;
                for (i = 1; i < 4; i++) {
                    if (((char *)text)[i - 1] == 0) {
                        break;
                    }
                    arg = text[(s32)(i - 1)];
                    tag[i] = arg;
                }
                tag[i] = 0;
#ifdef VERSION_F2_PAL
                tagArg = &tag[2];
#endif
                if (*tagArg != 0) {
                    arg = *tagArg;
                    *tagArg = ' ';
                }
                if (strcmp((char *)tag, D_00231CB8) == 0) {
                    text += 3;
                    centre = arg - '0';
                    goto flush;
                }
                if (strcmp((char *)tag, D_00231CC0) == 0) {
                    text += 3;
                    colorIndex = arg - '0';
                    goto flush;
                }
            }
            *o++ = c;
            goto advance;
        case 3:
            *o++ = *text++;
            /* fall through */
        case 2:
            o[0] = text[0];
            o[1] = text[1];
            text += 2;
            o += 2;
            goto advance;
        default:
            goto finish;
        }
    flush:
        *o = 0;
        if (measure_text_width(buf) != 0) {
            draw_text_at_cursor((char *)buf);
            buf[0] = 0;
            o = buf;
        }
        set_active_font_packed_rgba(alphaBits | (D_00216980[colorIndex] & 0xFFFFFF));
        set_active_font_cursor_xy(cx, y);
        continue;
    advance:
        cx += size >> shift;
    }
finish:
    *o = 0;
    if (measure_text_width(buf) != 0) {
        draw_text_at_cursor((char *)buf);
    }
}
#else
void draw_tagged_text_runs(s32 x, s32 y, s32 size, u8 *text, u8 alpha) {
    char tag[8];
    char *tagArg = &tag[2]; /* the digit of "<p n>" or "<c n>" */
    u8 buf[0x200];
    s32 centre;
    s32 colorIndex;
    s32 half;
    u32 alphaBits;
    s32 done;
    s32 arg;
    u32 c;
    u8 *o;
    s32 cx;
    s32 shift;
    s32 width;
    u8 trail;
    s32 i;

    if (text == NULL) {
        return;
    }
    set_font_square_size(size);
    set_active_font_palette_index(0);
    colorIndex = 7;
    cx = x;
    buf[0] = 0;
    o = buf;
    centre = 0;
    set_font_square_size(size);
    set_active_font_palette_index(0);
    alphaBits = (alpha & 0xFF) << 24;
    set_active_font_packed_rgba(alphaBits | (D_0021699C[0] & 0xFFFFFF));
    set_active_font_cursor_xy(x, y);
    done = 0;
    half = size / 2;
    for (;;) {
        if (done == 0 && centre != 0) {
            width = measure_first_line_half_width(text);
            if (width == 0) {
                return;
            }
            cx = (640 - width * half) / 2;
            set_active_font_cursor_xy(cx, y);
            done = 1;
        }
        c = *text++;
        if (c == 0 || c == '\r') {
            break;
        }
        if (c == '\n') {
            cx = x;
            y += size;
            done = 0;
            goto flush;
        }
        if (SJIS_LEAD(c)) {
            *o++ = c;
            trail = *text++;
            if (trail == 0) {
                break;
            }
            *o++ = trail;
            shift = 0;
            goto advance;
        }
        if (c == '<') {
            tag[0] = c;
            for (i = 1; i < 4; i++) {
                if (((char *)text)[i - 1] == 0) {
                    break;
                }
                arg = text[(s32)(i - 1)];
                /* @bug: tests c, the '<', not the byte just read (as in read_tag), so a Shift JIS lead byte
                   inside the tag never ends it early. */
                if (SJIS_LEAD(c)) {
                    break;
                }
                tag[i] = arg;
            }
            tag[i] = 0;
            if (*tagArg != 0) {
                arg = *tagArg;
                *tagArg = ' ';
            }
            if (strcmp((char *)tag, D_00231CB8) == 0) {
                text += 3;
                centre = arg - '0';
                goto flush;
            }
            if (strcmp((char *)tag, D_00231CC0) == 0) {
                text += 3;
                colorIndex = arg - '0';
                goto flush;
            }
        }
        *o++ = c;
        shift = 1;
        goto advance;
    flush:
        *o = 0;
        if (TEXT_LENGTH((char *)buf) != 0) {
            draw_text_at_cursor((char *)buf);
            buf[0] = 0;
            o = buf;
        }
        set_active_font_packed_rgba(alphaBits | (D_00216980[colorIndex] & 0xFFFFFF));
        set_active_font_cursor_xy(cx, y);
        continue;
    advance:
        cx += size >> shift;
    }
    *o = 0;
    if (TEXT_LENGTH((char *)buf) != 0) {
        draw_text_at_cursor((char *)buf);
    }
}
#endif

/* Gives the font code of a half-width character for fonts that are not Shift JIS: shifts the code into the font's
   range, with 0xA5 special.
   Both games. */
s32 remap_byte_to_extended_pair(s32 c) {
    c &= 0xFF;
    if (c < 0x60) {
        return c + 0x7FFF + 0x520;
    }
    if (c < 0x80) {
        return c + 0x7FFF + 0x521;
    }
    if (c == 0xA5) {
        return 0x85A3;
    }
    return c + 0x7FFF + 0x4FF;
}

/* Maps a one-byte character to a font code: Sony's ASCII-to-Shift-JIS table for encoding 0, else
   remap_byte_to_extended_pair.
   Both games. */
s32 remap_single_byte_font_code(u32 c, s32 encoding) {
    if (encoding == 0) {
        return ascii2sjis_sce(c);
    }
    return remap_byte_to_extended_pair(c);
}

/* Glyph number of a character's JIS code: its cell within the row
   Both games. */
static inline s32 JisCell(u32 v) {
    return (v & 0xFF) - 0x21;
}

/* The character's glyph number in the font: row * 94 + cell of its JIS code.
   Both games. */
u32 map_char_pair_to_glyph_index(u32 c, s32 encoding) {
    u32 r;

    if (encoding == 0) {
        c = Font_SjisToJis(c);
        r = ((c >> 8) - 0x21) * 94 + JisCell(c);
    } else {
        c = sjis2jis_nec(c);
        r = (c & 0xFF) - 0x21 + (((c >> 8) & 0xFF) - 0x21) * 94;
    }
    return r;
}

/* The glyph's pixels, expanded into this frame's upload buffer when the font is packed
   Both games. */
u8 *expand_glyph_pixels_for_frame(DrawList *dl, s32 glyph) {
#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)
    u8 *src;
#else
    u8 *src = dl->font + glyph * dl->glyphBytes;
#endif
    u8 *dst;
    s32 i;
    s32 n;
    u8 *start;
    u8 b;

#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)
    if (dl->encoding == 2) {
        return expand_unicode_glyph(dl, glyph);
    }
    src = dl->font + glyph * dl->glyphBytes;
#endif
    if (dl->packed == 0 && dl->unk14 == 1) {
        return src;
    }
    dst = dl->glyphBuf[dl->cur] + dl->uploadBytes * dl->count;
    if (dl->packed == 0) {
        memcpy(dst, src, dl->glyphBytes);
        return dst;
    }
    start = dst;
    n = (u32)(dl->glyphSize * ((dl->glyphSize + 3) & ~3)) >> 2;
    for (i = 0; i < n; i++) {
        b = *src++;
        *(u16 *)dst = ((b & 0xC0) >> 6) | (b & 0x30) | ((b & 0xC) << 6) | ((b & 3) << 12);
        dst += 2;
    }
    return start;
}

/* Expands glyph g's 2-bit pixels to 4-bit ones at dst, turned a quarter when the list's turned member is set;
   returns the end. It reads the font and glyph size of the main list, not of dl.
   Both games. */
u8 *expand_glyph_2bit_to_4bit(DrawList *dl, u32 g, u8 *dst) {
    u8 pix[20][20];
    u8 rot[20][20];
    u8 *src;
    u8 *end;
    s32 i;
    s32 n;
    s32 x;
    u8 c;
    DrawList *m;

    /* @bug: the font, glyph size and upload size come from the main list (gDrawList), not from dl. Its one caller,
       expand_glyph_pictures, passes the picture list (D_0029CCD0), which set_up_picture_font_list set up over its own
       font file, so the glyphs come out right only while both lists use the same font (the original's loading-message
       code starts the picture list with font 6). */
    m = &gDrawList;
    end = dst;
    src = gDrawList.font + g * gDrawList.glyphBytes;
    n = (u32)(gDrawList.glyphSize * ((gDrawList.glyphSize + 3) & ~3)) >> 2;
    if (dl->turned == 0) {
        for (i = 0; i < n; i++) {
            c = *src++;
            *(u16 *)dst = ((c & 0xC0) >> 6) | (c & 0x30) | ((c & 0xC) << 6) | ((c & 3) << 12);
            dst += 2;
        }
    } else {
        for (i = 0; i < 20; i++) {
            for (x = 0; x < 20; x += 4) {
                c = *src++;
                pix[i][x] = (c & 0xC0) >> 6;
                pix[i][x + 1] = (c & 0x30) >> 4;
                pix[i][x + 2] = (c & 0xC) >> 2;
                pix[i][x + 3] = c & 3;
            }
        }
        for (i = 0; i < 20; i++) {
            for (x = 19; x >= 0; x--) {
                rot[x][19 - i] = pix[i][x];
            }
        }
        for (i = 0; i < 20; i++) {
            for (x = 0; x < 20; x += 4) {
                *(u16 *)dst = rot[i][x] | (rot[i][x + 1] << 4) | (rot[i][x + 2] << 8) | (rot[i][x + 3] << 12);
                dst += 2;
            }
        }
    }
    return end + m->uploadBytes;
}

/* GS packet: upload the glyph and draw it as a sprite at the list's position
   Both games. */
#ifdef VERSION_F2_PAL
u32 *append_font_texture_glyph_packet(DrawList *dl, u32 *p, u8 *glyph, s32 half) {
    u64 *q;
    s32 ox;
    s32 oy;
    s32 x;
    s32 x0;
    s32 y0;
    s32 y;
    u32 h;
    f32 sx;
    u32 adv;
    u32 w;
    u32 tw;
    s64 xy0;
    s64 xy1;
    u32 u;
    u32 v;

    p = append_gs_image_upload_dma_packet(p, (u32)glyph, dl->tbp, 1, 20, 0, 0, dl->glyphSize, dl->glyphSize);
    ox = (0x1000 - flWidth) / 2 * 16;
    oy = (0x1000 - flHeight) / 2 * 16;
    adv = dl->size >> half;
    y = dl->y * 16;
    h = dl->height * 16;
    sx = flWidth / 640.0f;
    x = 16.0f * (dl->x * sx);
    w = 16.0f * (adv * sx);
    if (flPs2State.field == 0) {
        y >>= 1;
        h >>= 1;
    }
    x0 = ox + x;
    y0 = oy + y;
    xy0 = (s64)x0 | ((s64)y0 << 16);
    xy1 = (s64)(s32)(x0 + w) | ((s64)(s32)(y0 + h) << 16);
    tw = dl->glyphSize * 16;
    u = (tw >> half) + 8;
    v = tw + 8;
    *p++ = 0x10000008;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0x51000008;
    q = (u64 *)p;
    *q++ = 3 | ((u64)0x10000000 << 32);
    *q++ = 0xE;
    *q++ = 0;
    *q++ = 0x3F; /* TEXFLUSH */
    *q++ = (u64)(u32)dl->tbp | 0x55404000 | ((u64)5 << 32) |
                    ((u64)(u32)(dl->cbp + dl->clutIndex) << 37) | ((u64)0x20000000 << 32);
    *q++ = 6; /* TEX0_1 */
    *q++ = 0x60;
    *q++ = 0x14; /* TEX1_1 */
    *q++ = 0x8001 | ((u64)0x64000000 << 32);
    *q++ = 0x535310;
    *q++ = 0x156; /* PRIM: sprite, textured, blended, UV */
    *q++ = dl->color;
    *q++ = 0x80008;
    *q++ = ((u64)(u32)dl->z << 32) | xy0;
    *q++ = (u64)u | ((u64)v << 16);
    *q++ = ((u64)(u32)dl->z << 32) | xy1;
    return (u32 *)q;
}
#else
u32 *append_font_texture_glyph_packet(DrawList *dl, u32 *p, u8 *glyph, s32 half) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 x0;
    s32 y0;
    s32 y;
    u32 h;
    f32 sx;
    u32 adv;
    u32 w;
    u32 tw;
    s64 xy0;
    s64 xy1;
    u32 u;
    u32 v;

    p = append_gs_image_upload_dma_packet(p, (u32)glyph, dl->tbp, 1, 20, 0, 0, dl->glyphSize, dl->glyphSize);
    ox = (0x1000 - flPs2State.width) / 2 * 16;
    oy = (0x1000 - flPs2State.dispHeight) / 2 * 16;
    adv = dl->size >> half;
    y = dl->y * 16;
    h = dl->height * 16;
    sx = flPs2State.width / 640.0f;
    x = 16.0f * (dl->x * sx);
    w = 16.0f * (adv * sx);
    if (flPs2State.field == 0) {
        y >>= 1;
        h >>= 1;
    }
    x0 = ox + x;
    y0 = oy + y;
    xy0 = (s64)x0 | ((s64)y0 << 16);
    xy1 = (s64)(s32)(x0 + w) | ((s64)(s32)(y0 + h) << 16);
    tw = dl->glyphSize * 16;
    u = (tw >> half) + 8;
    v = tw + 8;
    p[0] = 0x10000008;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x51000008;
    ((u64 *)p)[2] = 3 | ((u64)0x10000000 << 32);
    ((u64 *)p)[3] = 0xE;
    ((u64 *)p)[4] = 0;
    ((u64 *)p)[5] = 0x3F; /* TEXFLUSH */
    ((u64 *)p)[6] = (u64)(u32)dl->tbp | 0x55404000 | ((u64)5 << 32) |
                    ((u64)(u32)(dl->cbp + dl->clutIndex) << 37) | ((u64)0x20000000 << 32);
    ((u64 *)p)[7] = 6; /* TEX0_1 */
    ((u64 *)p)[8] = 0x60;
    ((u64 *)p)[9] = 0x14; /* TEX1_1 */
    ((u64 *)p)[10] = 0x8001 | ((u64)0x64000000 << 32);
    ((u64 *)p)[11] = 0x535310;
    ((u64 *)p)[12] = 0x156; /* PRIM: sprite, textured, blended, UV */
    ((u64 *)p)[13] = dl->color;
    ((u64 *)p)[14] = 0x80008;
    ((u64 *)p)[15] = ((u64)(u32)dl->z << 32) | xy0;
    ((u64 *)p)[16] = (u64)u | ((u64)v << 16);
    ((u64 *)p)[17] = ((u64)(u32)dl->z << 32) | xy1;
    return p + 36;
}
#endif

/* Adds a string's characters to the main list, each with a black shadow unless the list's noShadow is set, the
   online mode is 3 or a disabled-feature query for 0x50 says so.
   Both games. */
#ifdef VERSION_F2_PAL
void draw_text_at_cursor(char *s) {
    DrawList *dl = &gDrawList;

    if ((gOptions.fontReady == 0 && gOptions.unk2A == 0) || gOptions.fontTbp == 0) {
        return;
    }
    if (dl->encoding == 2) {
        draw_unicode_text(dl, (const u8 *)s);
    }
}
#else
void draw_text_at_cursor(char *s) {
    /* match: the declaration order decides which locals get which saved registers */
#ifdef VERSION_F2_US
    s32 x;
#endif
    s32 x0;
    u8 *glyph;
    u8 c2;
    u32 *p;
    s32 ch;
    s32 half;
    DrawList *dl = &gDrawList;
    u32 scol;
    u32 g;
    s32 sx;
    u32 c;
    s32 sy;
    s32 sz;

    if (gOptions.fontReady == 0 && gOptions.unk2A == 0) {
        return;
    }
#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL)
    if (dl->encoding == 2) {
        draw_unicode_text(dl, (const u8 *)s);
        return;
    }
#endif
    x0 = dl->x;
    p = dl->ptr;
    for (;;) {
        if (dl->count >= dl->maxGlyphs) {
            break;
        }
        c = *(u8 *)s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
#if defined(VERSION_F1_US) || defined(VERSION_F1_PAL)
        if (c == ' ') {
            dl->x += dl->size >> 1;
            continue;
        }
#endif
#ifdef VERSION_F2_US
        x = dl->x;
        if (dl->mode == 6) {    /* font 6: round brackets stand 2 closer to the text between them */
            if (c == '(') {
                dl->x = x - 2;
            }
            if (c == ')') {
                dl->x += 2;
            }
        }
#endif
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            half = 0;
            ch = (c << 8) | c2;
        } else {
            ch = remap_single_byte_font_code((u8)c, dl->encoding);
            half = 1;
        }
        g = map_char_pair_to_glyph_index(ch, dl->encoding);
        if (g < (u32)dl->glyphs) {
            glyph = expand_glyph_pixels_for_frame(dl, g);
            if (dl->noShadow == 0 && gOptions.online != 3 && disabled_feature_query_zero(0x50) == 0) {
                sx = dl->x;
                scol = dl->color;
                sy = dl->y;
                sz = dl->z;
                dl->color = scol & 0xFF000000;
                dl->x += 2;
                dl->y += 2;
                dl->z--;
                p = append_font_texture_glyph_packet(dl, p, glyph, half);
                dl->color = scol;
                dl->x = sx;
                dl->y = sy;
                dl->z = sz;
                if (++dl->count >= dl->maxGlyphs) {
                    break;
                }
            }
            p = append_font_texture_glyph_packet(dl, p, glyph, half);
            dl->count++;
        }
#ifdef VERSION_F2_US
        dl->x = x;
#endif
        dl->x += dl->size >> half;
    }
    dl->ptr = p;
}
#endif


/* Expands the glyph pictures of s, one after another, into the buffer at p, and returns its new end. Dashes and
   brackets are turned a quarter (the list's turned member).
   Both games. */
u8 *expand_glyph_pictures(char *s, u8 *p) {
    DrawList *dl = &D_0029CCD0;
    u32 c;
    u32 g;
    u8 c2;

    if (D_003065BB[0] == 0) {
        return p;
    }
    for (;;) {
        dl->turned = 0;
        c = (u8)*s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            c = (c << 8) | c2;
            if (c == 0x815B || c == 0x815C || c == 0x8160 || c == 0x8175 || c == 0x8176) {
                dl->turned = 1;
            }
        } else {
            c = remap_single_byte_font_code((u8)c, dl->encoding);
        }
        g = map_char_pair_to_glyph_index(c, dl->encoding);
        if (g < dl->glyphs) {
            p = expand_glyph_2bit_to_4bit(dl, g, p);
        }
    }
    return p;
}

u32 *end_font_packet_segment(u32 *p, u32 n);

/* Draws s at the main list's pen without a shadow, as its own packet chain that is queued at once (the send-now
   mode), if the buffer has room. A newline goes back to the starting x; single-byte characters advance half a
   cell.
   Both games. */
#ifdef VERSION_F2_PAL
void draw_text_immediately(char *s) {
    s32 x0;
    u32 g;
    u32 *p;
    s32 half;
    DrawList *dl;
    u32 *head;
    u8 *glyph;
    u32 c;

    dl = &gDrawList;
    if ((u32)gDrawList.bytesLeft < 0x170) {
        return;
    }
    p = dl->ptr;
    p = end_font_packet_segment(append_font_palette_uploads(dl, append_font_blend_and_clamp_packet(p, dl->glyphSize)),
            (u32)p);
    head = p;
    dl->bytesLeft -= 0x170;
    x0 = dl->x;
    for (;;) {
        if ((u32)dl->bytesLeft < 0x130) {
            return;
        }
        half = 1;
        c = utf82unicode((const u8 **)&s);
        if (c == 0) {
            break;
        }
        if (c == ' ') {
            goto advance;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
        if (dl->unicode == 0) {
            if (c < 0x10) {
                half = 0;
                glyph = get_next_glyph_buffer(dl);
                goto draw;
            }
            if (c < 0x80) {
                glyph = get_next_glyph_buffer(dl);
                goto draw;
            }
        }
        g = lookup_font_codepoint(dl, c);
        half = is_glyph_in_range(dl, g);
        if (g >= (u32)dl->glyphs) {
            goto advance;
        }
        if (dl->count >= dl->maxGlyphs) {
            break;
        }
        glyph = expand_unicode_glyph(dl, g);
draw:
        p = append_font_texture_glyph_packet(dl, p, glyph, half);
        dl->bytesLeft -= 0x120;
        dl->count++;
advance:
        dl->x += dl->size >> half;
    }
    p = end_font_packet_segment(p, (u32)head);
    dl->bytesLeft -= 0x10;
    dl->ptr = p;
}
#else
void draw_text_immediately(char *s) {
    u32 *p;
    s32 x0;
    s32 half;
    DrawList *dl;
    u32 *head;
    u32 c;
    u32 g;
    u8 c2;

    dl = &gDrawList;
    if ((u32)gDrawList.bytesLeft < 0x170) {
        return;
    }
    p = dl->ptr;
    p = end_font_packet_segment(append_font_palette_uploads(dl, append_font_blend_and_clamp_packet(p, dl->glyphSize)),
            (u32)p);
    head = p;
    dl->bytesLeft -= 0x170;
    x0 = dl->x;
    for (;;) {
        if ((u32)dl->bytesLeft < 0x130) {
            return;
        }
        c = (u8)*s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
#ifdef VERSION_F2_US
        if (c == ' ') {
            dl->x += dl->size >> 1;
            continue;
        }
#endif
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            half = 0;
            c = (c << 8) | c2;
        } else {
            c = remap_single_byte_font_code((u8)c, dl->encoding);
            half = 1;
        }
        g = map_char_pair_to_glyph_index(c, dl->encoding);
        if (g < (u32)dl->glyphs) {
            p = append_font_texture_glyph_packet(dl, p, expand_glyph_pixels_for_frame(dl, g), half);
            dl->bytesLeft -= 0x120;
            dl->count++;
        }
        dl->x += dl->size >> half;
    }
    p = end_font_packet_segment(p, (u32)head);
    dl->bytesLeft -= 0x10;
    dl->ptr = p;
}
#endif

/* The glyph for a Unicode character: a 256-entry page table at the start of the font, then
   pages of 256 u16 glyph numbers (+1, 0 = none). Missing ones become '?' when the font has
   all of Unicode.
   Both games. */
s32 lookup_font_codepoint(DrawList *dl, u32 c) {
    u8 *font = dl->font;
    u8 page = font[(c >> 8) & 0xFF];
    u16 g;

    if (page != 0) {
        g = ((u16 (*)[0x100])(font - 0x100))[page][c & 0xFF];
        if (g != 0) {
            return g - 1;
        }
    }
    if (dl->unicode == 0) {
        return 0;
    }
    /* @bug: a font that maps all of Unicode but has no '?' glyph makes this call itself for ever (its page table has no
       entry for '?', so every miss lands here again). No shipped font is known to lack it. */
    return lookup_font_codepoint(dl, '?');
}

/* Tells whether a glyph number is below the draw list's glyph count.
   Both games. */
#if defined(VERSION_F1_US_200) || defined(VERSION_F1_PAL) || defined(VERSION_F2_PAL)
/* match: static, so draw_unicode_text keeps the glyph number in a1 across the call. */
static
#endif
s32 is_glyph_in_range(DrawList *dl, u32 glyph) {
    return glyph < dl->glyphCount;
}

/* Returns the number of bytes in the character at s (0 at the end), plus 0x10 when it takes two cells: every two-
   byte Shift JIS character, a control character, or a UTF-8 character whose glyph is not below the glyph count.
   Both games. */
// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c KnjCheckCode
s32 classify_font_char_span(u8 *s) {
    s32 n;
    DrawList *dl = &gDrawList;
    u32 c = *s;
    u32 u;

    if (c == 0) {
        return 0;
    }
    if (dl->encoding != 2) {
        if (((c >= 0x80) && (c <= 0xBF)) || ((c >= 0xE0) && (c < 0x100))) {
            return 0x12;
        }
        return 1;
    }
    if (c < 0x80) {
        n = 1;
    } else if ((c >= 0xC0) && (c < 0xE0)) {
        n = 2;
    } else if ((c >= 0xE0) && (c < 0xF0)) {
        n = 3;
    } else {
        return 1;
    }
    u = utf82unicode((const u8 **)&s);
    if (dl->unicode == 0) {
        if (u < 0x10) {
            n |= 0x10;
            return n;
        }
        if (u < 0x80) {
            return n;
        }
    }
    if (is_glyph_in_range(dl, lookup_font_codepoint(dl, u)) == 0) {
        n |= 0x10;
    }
    return n;
}

/* Always answers 1 (the lobby code tests it).
   Both games. */
s32 func_001B5ED0(void) {
    return 1;
}

/* Does nothing.
   Both games. */
void func_001B5EE0(void) {
}

/* Does nothing.
   Both games. */
void func_001B5EF0(void) {
}

/* Does nothing.
   Both games. */
void func_001B5F00(void) {
}

/* Does nothing.
   Both games. */
void func_001B5F10(void) {
}

/* Does nothing.
   Both games. */
void func_001B5F20(void) {
}

/* Does nothing.
   Both games. */
void func_001B5F30(void) {
}

/* Sets the width of the characters and their height separately, on the list that text goes to now.
   Both games. */
void set_font_glyph_sizes(u32 size, u32 height) {
    gTextDrawList->size = size;
    gTextDrawList->height = height;
}

/* Same as set_active_font_cursor_xy; the lobby code calls this copy.
   Both games. */
void set_active_font_cursor_xy_second_entry(s32 x, s32 y) {
    gTextDrawList->x = x;
    gTextDrawList->y = y;
}

/* Same as set_active_font_draw_order; the lobby code calls this copy.
   Both games. */
void set_active_font_draw_order_second_entry(s32 z) {
    gTextDrawList->z = z;
}

/* Same as set_active_font_palette_index; the lobby code calls this copy.
   Both games. */
void set_second_font_clut(s32 clut) {
    gTextDrawList->clutIndex = clut;
}

/* Same as set_active_font_packed_rgba; the lobby code calls this copy.
   Both games. */
void set_second_font_color(u32 color) {
    gTextDrawList->color = color;
}

/* Draws s at the main list's pen without a shadow. When the list is in send-now mode it hands the text to
   draw_text_immediately; otherwise it adds each glyph to the list while there is room.
   Both games. */
#ifdef VERSION_F2_PAL
void draw_text_no_shadow(char *s) {
    DrawList *dl = &gDrawList;

    if (gOptions.fontReady == 0 && gOptions.unk2A == 0) {
        return;
    }
    if (dl->sendNow != 0) {
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        if (dl->unkA0 != 0) {
            flSetRenderState(0x6C, 1);
        } else {
            flSetRenderState(0x6C, 0);
        }
        draw_text_immediately(s);
        return;
    }
    draw_unicode_text(dl, (const u8 *)s);
}
#else
void draw_text_no_shadow(char *s) {
    s32 x0;
    u32 *p;
    s32 half;
    DrawList *dl;
    u32 c;
    u32 g;
    u8 c2;

    dl = &gDrawList;
    if (gOptions.fontReady == 0 && gOptions.unk2A == 0) {
        return;
    }
    if (dl->sendNow != 0) {
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        if (dl->unkA0 != 0) {
            flSetRenderState(0x6C, 1);
        } else {
            flSetRenderState(0x6C, 0);
        }
        draw_text_immediately(s);
        return;
    }
    x0 = dl->x;
    p = dl->ptr;
    for (;;) {
        c = (u8)*s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            dl->x = x0;
            dl->y += dl->size;
            continue;
        }
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            half = 0;
            c = (c << 8) | c2;
        } else {
            c = remap_single_byte_font_code((u8)c, dl->encoding);
            half = 1;
        }
        g = map_char_pair_to_glyph_index(c, dl->encoding);
        if (g < (u32)dl->glyphs) {
            if (dl->count >= dl->maxGlyphs) {
                break;
            }
            p = append_font_texture_glyph_packet(dl, p, expand_glyph_pixels_for_frame(dl, g), half);
            dl->count++;
        }
        dl->x += dl->size >> half;
    }
    dl->ptr = p;
}
#endif

/* printf through draw_text_no_shadow.
   Both games. */
void draw_formatted_default_font_text(const char *fmt, ...) {
    char buf[0x200];
    char *p;
    va_list ap;

    va_start(ap, fmt);
    p = buf;
    p += vsprintf(p, fmt, ap);
    *p = 0;
    draw_text_no_shadow(buf);
}

/* Puts the main list into send-now mode: starts again from its first buffer with all of its packet space free.
   Both games. */
void begin_immediate_text_list(void) {
    gDrawList.sendNow = 1;
    gDrawList.ptr = (u32 *)gDrawList.head[0];
    gDrawList.bytesLeft = gDrawList.bufferBytes;
}

/* Ends the packet at p with an end tag, queues n for the VIF1 channel, and gives where the next one goes.
   Both games. */
#ifdef VERSION_F2_PAL
u32 *end_font_packet_segment(u32 *p, u32 n) {
    u32 *end = p;

    *p++ = 0xF0000000;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    DmaQueue_AddChain(0, n & 0x0FFFFFFF, end, flPs2VIF1Control);
    return p;
}
#else
u32 *end_font_packet_segment(u32 *p, u32 n) {
    p[0] = 0xF0000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    DmaQueue_AddChain(0, n & 0x0FFFFFFF, p, flPs2VIF1Control);
    return p + 4;
}
#endif

/* Draws s from glyph pictures already expanded one after another in buf: each glyph twice, first as a shadow
   (offset 2,2, one layer back, colour reduced to its top bit). Lines run across, or down the screen when
   vertical (a newline then moves one column left). Gives the end of the glyphs used.
   Both games. */
s32 draw_expanded_glyphs_with_shadow(char *s, s32 buf, s32 vertical) {
    u32 *p;
    s32 half;
    DrawList *dl = &D_0029CCD0;
    u8 *glyph;
    s32 x0;
    s32 y0;
    s32 x;
    s32 y;
    s32 x1;
    s32 y1;
    s32 z;
    u32 color;
    u8 c2;
    u32 c;

    if (buf == 0) {
        return buf;
    }
    x0 = dl->x;
    y0 = dl->y;
    p = dl->ptr;
    for (;;) {
        c = *(u8 *)s++;
        if (c == 0) {
            break;
        }
        if (c == '\n') {
            if (vertical == 0) {
                dl->x = x0;
                dl->y += dl->size;
            } else {
                dl->x -= dl->size + 4;
                dl->y = y0;
            }
            continue;
        }
        x = dl->x;
        y = dl->y;
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            c2 = *s++;
            if (c2 == 0) {
                break;
            }
            if (((c << 8) | c2) == 0x8141) {
                dl->x += dl->size >> 1;
                dl->y -= dl->size >> 1;
            }
            /* match: set after the test, so the end of this branch is a block of its own (the original's
               separate `b`, with the next block's first instruction in its delay slot) */
            half = 0;
        } else {
            remap_single_byte_font_code((u8)c, dl->encoding);
            half = 1;
        }
        glyph = (u8 *)buf;
        color = dl->color;
        buf += dl->uploadBytes;
        x1 = dl->x;
        y1 = dl->y;
        z = dl->z;
        dl->color = color & 0x80000000;
        dl->x += 2;
        dl->y += 2;
        dl->z -= 1;
        p = append_font_texture_glyph_packet(dl, p, glyph, half);
        dl->color = color;
        dl->x = x1;
        dl->y = y1;
        dl->z = z;
        dl->count++;
        if (dl->count >= dl->maxGlyphs) {
            break;
        }
        p = append_font_texture_glyph_packet(dl, p, glyph, half);
        dl->count++;
        dl->x = x;
        dl->y = y;
        if (vertical == 0) {
            dl->x += dl->size >> half;
        } else {
            dl->y += dl->size;
        }
    }
    dl->ptr = p;
    return buf;
}


/* The debug text printer: cell size, cursor, the sprite's depth and colour, and the packet. */
typedef struct {
    u32 cw;             /* 0x00 */
    u32 ch;             /* 0x04 */
    u32 col;            /* 0x08 */
    u32 row;            /* 0x0C */
    u32 z;              /* 0x10 */
    u32 color;          /* 0x14 */
    s32 keepColumn;     /* 0x18: new lines return to the string's first column, else to 0 */
    u8 unk1C[0x44 - 0x1C];
    u64 *packet;        /* 0x44 */
    u32 max;            /* 0x48: glyphs the packet holds */
    u32 count;          /* 0x4C */
} DebugFont;

extern DebugFont D_0029CC80;

u64 *append_atlas_glyph_sprite(u64 *p, s32 code, u32 color, s32 x, s32 y, s32 z, s32 w, s32 h);

/* Prints a string at the cursor, wrapping at 640 and stopping below 448.
   Both games. */
void draw_debug_text(const char *str) {
    const char *s;
    u64 *p;
    u32 left;
    u32 x;
    u32 y;
    DebugFont *f = &D_0029CC80;
    s32 c;

    if (D_003065E4[0] == 0) {
        return;
    }
    p = f->packet;
    if (p == NULL) {
        return;
    }
    x = f->col * f->cw;
    y = f->row * f->ch;
    left = x;
    s = str;
    while ((c = *s++) != 0) {
        if (c == '\n') {
            x = left;
            if (!f->keepColumn) {
                x = 0;
            }
            y += f->ch;
        } else {
            if (x >= 640) {
                y += f->ch;
                x = 0;
                if (y >= 448) {
                    break;
                }
            }
            if (f->count < f->max && c >= 0x10 && c != ' ') {
                p = append_atlas_glyph_sprite(p, c, f->color, x, y, f->z, f->cw, f->ch);
                f->count++;
            }
            x += f->cw;
        }
    }
    f->col = x / f->cw;
    f->row = y / f->ch;
    f->packet = p;
}

/* A glyph sprite of the 8x8 font sheet (16 per row) at pixels (x, y), w by h: colour, then the two
   corners' UV and XYZ. Returns the next packet slot.
   Both games. */
#ifdef VERSION_F2_PAL
u64 *append_atlas_glyph_sprite(u64 *p, s32 code, u32 color, s32 x, s32 y, s32 z, s32 w, s32 h) {
    s32 u = (code % 16) * 8;
    s32 v = (code / 16) * 8;
    s32 x0 = (x << 4) + 0x6C00;
    s32 y0 = (y << 4) + 0x7200;
    s32 x1 = ((x + w) << 4) + 0x6C00;
    s32 y1 = ((y + h) << 4) + 0x7200;

    p++;
    *p++ = color | ((u64)0x3F800000 << 32);
    *p++ = (u << 4) | ((u64)(v << 4) << 16);
    *p++ = (s64)x0 | ((s64)y0 << 16) | ((s64)z << 32);
    *p++ = ((u + 8) << 4) | ((u64)((v + 8) << 4) << 16);
    *p++ = (s64)x1 | ((s64)y1 << 16) | ((s64)z << 32);
    return p;
}
#else
u64 *append_atlas_glyph_sprite(u64 *p, s32 code, u32 color, s32 x, s32 y, s32 z, s32 w, s32 h) {
    s32 u = (code % 16) * 8;
    s32 v = (code / 16) * 8;
    s32 x0 = (x << 4) + 0x6C00;
    s32 y0 = (y << 4) + 0x7200;
    s32 x1 = ((x + w) << 4) + 0x6C00;
    s32 y1 = ((y + h) << 4) + 0x7200;

    p[1] = color | ((u64)0x3F800000 << 32);
    p[2] = (u << 4) | ((u64)(v << 4) << 16);
    p[3] = (s64)x0 | ((s64)y0 << 16) | ((s64)z << 32);
    p[4] = ((u + 8) << 4) | ((u64)((v + 8) << 4) << 16);
    p[5] = (s64)x1 | ((s64)y1 << 16) | ((s64)z << 32);
    return p + 6;
}
#endif

extern unsigned char D_80000000[];

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

unsigned int D_00216980[16] __attribute__((aligned(16))) = {
    (unsigned int)D_80000000, 0x80000080U, 0x80008000U, 0x80800000U, 0x80008080U, 0x80808000U, 0x80008080U,
    0x80808080U, 0x80404040U, 0x80408047U, 0x8043807DU, 0x80115D00U, 0x80006663U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

#ifndef VERSION_F2
char D_00231CB8[8] = "<p >";

char D_00231CC0[16] = "<c >";
#endif

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

#ifdef VERSION_F2
char D_00231CB8[8] = "<p >";

char D_00231CC0[16] = "<c >";
#endif
