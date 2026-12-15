/* BOTH GAMES | engine > text > font.c */
/* Text: a font file (DATA\ROM\FONT\*), glyphs uploaded to GS memory as they're used, one sprite per
   character. Strings are Shift-JIS with two tags: <c n> picks a colour, <p n> centres the line. */
#ifdef VERSION_F2   /* File 2's name */
#define draw_default_font_text func_001B7130
#endif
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
    s32 pad[3];
} FontInfo;             /* 0x34 */

extern FontInfo D_00216A80[];
extern u32 D_00239F78[2];       /* DMA addresses of the two packet buffers */
extern u8 D_002C0FC0[0x24170];
extern u8 D_0029CE40[0x24170];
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

extern TextLines D_002F7440;
void draw_queued_messages(void);
s32 is_overlay_loaded(s32 id, s32 slot);
s32 func_006AC490(void); /* GAME.BIN */
void draw_tagged_text_runs(s32 x, s32 y, s32 size, u8 *text, u8 color);
extern u8 D_48C024[]; /* (SUBMAIN.BIN) */
void clear_resident_text_queue_work_only(void);
void func_006AE930(void); /* GAME.BIN */
#define SJIS_LEAD(c) (((c) >= 0x80 && (c) <= 0x9F) || ((c) >= 0xE0 && (c) <= 0xFF))
extern char D_00231CB8[]; /* "<p >" */
extern char D_00231CC0[]; /* "<c >" */
/* utf82unicode: the library copy at lib/sf3/.../knjsub_scan.c (flfntGetUTF8 in Auto Modellista): the character at
   *str, moving str on; -1 for a bad sequence. */
s32 utf82unicode(const u8 **str);
extern u32 D_00216980[]; /* colours for <c n> */
extern u32 D_0021699C[]; /* default colour */
void draw_text_at_cursor(char *s);
u8 *expand_glyph_pixels_for_frame(DrawList *dl, s32 glyph);
u32 *append_font_texture_glyph_packet(DrawList *dl, u32 *p, u8 *glyph, s32 half);
s32 ascii2sjis_sce(u32 c);
u32 sjis2jis_nec(u32 sj);
s32 Font_SjisToJis(u32 sjis);
s32 disabled_feature_query_zero(s32 id);
s32 vsprintf(char *buf, const char *fmt, va_list ap);
void draw_default_font_text(char *s);
s32 func_001B4030(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp);
extern u32 D_00239F70[2];       /* DMA addresses of the first list's two packet buffers */
extern u8 D_002EE2C0[0x9180];
extern u8 D_002E5140[0x9180];
extern u16 D_003065E4[];
extern u8 D_003065BA[];

/* Sets the font up over the VRAM block D_003065E4 holds, 0 when there is none. */
s32 set_up_font_over_vram(s32 a, s32 b) {
    if (D_003065E4[0] == 0) {
        D_003065BA[0] = 0;
        return 0;
    }
    return func_001B4030(a, (u8 *)b, 0x80, D_003065E4[0]);
}

/* Text attributes of the list text currently goes to */
void set_font_line_and_advance_size(s32 size) {
    D_00239F80->size = size;
    D_00239F80->height = size;
}

/* Sets the active font's text position. */
void set_active_font_cursor_xy(s32 x, s32 y) {
    D_00239F80->x = x;
    D_00239F80->y = y;
}

/* Sets the active font's draw depth. */
void set_active_font_draw_order_word78(s32 z) {
    D_00239F80->z = z;
}

/* Sets the active font's shadow-suppression value. */
void set_active_font_shadow_suppression_word(s32 v) {
    D_00239F80->unkA4 = v;
}

/* Sets the active font's control word at offset 0xA0. */
void set_active_font_control_word_a0(s32 v) {
    D_00239F80->unkA0 = v;
}

/* Sets the active font's palette (CLUT) index. */
void set_active_font_palette_index_word(s32 clut) {
    D_00239F80->clutIndex = clut;
}

/* Sets the active font's colour (packed RGBA). */
void set_active_font_packed_rgba(u32 color) {
    D_00239F80->color = color;
}

#ifdef NON_MATCHING /* 94 of 94 words, 6 differ: the original sets nibbles = 8 before the first compare, ours in its delay slot */
/* GS packet: an image upload of w x h pixels from src to (dx, dy) in the buffer at dbp. */
u32 *append_gs_image_upload_dma_packet(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h) {
    s32 nibbles;
    u32 qwc;
    u32 f;

    f = psm & 7;
    nibbles = 8;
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

/* GS packet: TEXFLUSH and friends at the start of a list */
u32 *append_font_gs_mode_packet40bytes(u32 *p, s32 size) {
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

/* The same as append_font_gs_mode_packet40bytes's packet, then the Z buffer register with writes masked. */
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

/* Upload the palettes */
u32 *append_font_palette_uploads(DrawList *dl, u32 *p) {
    u32 i = 0;

    for (; i < (u32)dl->cluts; i++) {
        p = append_gs_image_upload_dma_packet(p, (u32)((u8 *)dl->clut + (i << 6)), dl->cbp + i, 1, 0, 0, 0, 8, 2);
    }
    return p;
}

/* Sets up the main text list for font `mode` loaded at `font`: its two glyph buffers and palettes are placed after the
   file, and both packet buffers get their first packets. */
/* match: `font` itself walks the space after the file, so the cursor takes the parameter's register */
void set_up_main_list_for_font(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp) {
    DrawList *dl = &D_0029CD80;
    s32 j;
    u32 *c;
    u8 *src;
    u32 i;
    s32 b;
    FontInfo *f;

    memset(dl, 0, sizeof(DrawList) - 8);
    memset(D_002C0FC0, 0, sizeof(D_002C0FC0));
    memset(D_0029CE40, 0, sizeof(D_0029CE40));
    D_0029CD80.mode = mode;
    D_0029CD80.unk9C = 0x24170;
    f = &D_00216A80[D_0029CD80.mode];
    D_0029CD80.encoding = f->encoding;
    D_0029CD80.glyphSize = f->glyphSize;
    D_0029CD80.packed = f->packed;
    D_0029CD80.unk14 = f->unk14;
    D_0029CD80.uploadBytes = f->uploadBytes;
    D_0029CD80.glyphs = f->glyphs;
    D_0029CD80.glyphBytes = f->glyphBytes;
    D_0029CD80.cluts = f->cluts;
    D_0029CD80.maxGlyphs = maxGlyphs;
    D_0029CD80.font = font;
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
        dl->buf[b] = append_font_palette_uploads(dl, append_font_gs_mode_packet40bytes((u32 *)(dl->head[b] = D_00239F78[b]), dl->glyphSize));
    }
    dl->cur = 0;
    dl->ptr = dl->buf[0];
    dl->unk5C = font - dl->font;
    dl->size = dl->glyphSize;
    dl->x = 0;
    dl->y = 0;
    dl->z = -2;
    dl->clutIndex = 0;
    dl->color = 0x80808080;
    dl->unk88 = 0;
    select_draw_list(0);
}

/* Sets the first text list up for font `mode` over `font`, with no glyph space of its own, and returns
   the font file's address. */
s32 func_001B4030(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp) {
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
    D_0029CCD0.unk9C = 0x9180;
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
    dl->unk5C = font - dl->font;
    D_003065BA[0] = 1;
    dl->size = dl->glyphSize;
    dl->x = 0;
    dl->y = 0;
    dl->z = 10;
    dl->clutIndex = 0;
    dl->color = 0x80808080;
    D_0029CD80.unk88 = -1;
    return (s32)dl->font;
}

#ifdef NON_MATCHING   /* 159 of 159 words, 28 differ: the two palette loop counters are in each other's registers and the packet size is scheduled differently */
/* Sets a second text list up for font `mode`, with its packet buffers in the space after the glyphs
   instead of the fixed ones. */
void func_001B3DB0(s32 mode, u8 *font, s32 maxGlyphs, s32 tbp) {
    DrawList *dl = &D_0029CD80;
    u32 *c;
    u8 *src;
    s32 j;
    u32 i;
    s32 b;
    FontInfo *f;
    u32 packetBytes;

    memset(dl, 0, sizeof(DrawList) - 8);
    D_0029CD80.mode = mode;
    D_0029CD80.unk9C = 0x48170;
    f = &D_00216A80[D_0029CD80.mode];
    D_0029CD80.encoding = f->encoding;
    D_0029CD80.glyphSize = f->glyphSize;
    D_0029CD80.packed = f->packed;
    D_0029CD80.unk14 = f->unk14;
    D_0029CD80.uploadBytes = f->uploadBytes;
    D_0029CD80.glyphs = f->glyphs;
    D_0029CD80.glyphBytes = f->glyphBytes;
    D_0029CD80.cluts = f->cluts;
    D_0029CD80.maxGlyphs = maxGlyphs;
    D_0029CD80.font = font;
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
    packetBytes = (dl->cluts * 144 + 0x8F + dl->maxGlyphs * 288) & ~0x3F;
    dl->tbp = tbp;
    dl->cbp = tbp + 2;
    for (b = 0; b < 2; b++) {
        dl->buf[b] = append_font_palette_uploads(dl, append_font_gs_mode_packet40bytes((u32 *)(dl->head[b] = (u32)font), dl->glyphSize));
        font += packetBytes;
    }
    dl->cur = 0;
    dl->ptr = dl->buf[0];
    dl->unk5C = font - dl->font;
    dl->size = dl->glyphSize;
    dl->x = 0;
    dl->y = 0;
    dl->z = -2;
    dl->clutIndex = 0;
    dl->color = 0x80808080;
    dl->unk88 = 0;
    select_draw_list(0);
}
#endif

#ifdef VERSION_F2
extern s32 D_0024AD48;          /* the second font's memory handle */
extern char *D_0021C4E0[];      /* font file names */
extern u8 D_003065BB[];
void free_image_buffer(void);

/* Loads the eighth font file into its own 2.5 MB block and sets the second text list up over it. */
void func_001B4750(void) {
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
    func_001B3DB0(7, buf, 0x600, D_003065E4[0]);
}
#endif

/* Load font `mode` (top bit: already loaded) and start the text list. */
/* match: opt_propagation off masks the mode once, into its own register */
#pragma push
#pragma opt_propagation off
void load_font_and_start_text_list(u32 mode) {
    s32 loaded;
    u8 *buf;

    D_00306590.unk16 = 0;
    buf = D_00306590.fontBuf;
    loaded = (mode & 0x80000000) != 0;
    mode &= 0x7FFFFFFF;
    if (D_00306590.unk2B != 1 || mode != D_0029CD80.mode) {
        if (loaded) {
            return;
        }
        if (gfx_decode_image_dispatch(D_00216C20[mode], buf, 1, 0) > 0) {
            D_00306590.unk2B = 1;
        }
    }
    set_up_main_list_for_font(mode, buf, 0x200, D_00306590.fontTbp);
    D_00306590.unk16 = 1;
    set_active_font_control_word_a0(0);
}
#pragma pop

/* Per-frame callbacks */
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

/* Removes a per-frame callback. */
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

/* 1 if a line of size at y doesn't cross one above prio and a line is free. */
static s32 admit_text_priority_span(s32 prio, s32 x, s32 y, s32 size) {
    TextLines *t = &D_002F7440;
    TextLine *l;
    s32 i;
    s32 bottom = y + size;

    for (l = D_002F7440.line, i = 0; i < 32; i++, l++) {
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

/* 0 if text is shown at y already. */
s32 reject_duplicate_message(s32 x, s32 y, u8 *text) {
    TextLine *l = D_002F7440.line;
    s32 i;

    for (i = 0; i < 32; i++, l++) {
        if (l->used != 0 && l->y == y && strcmp((char *)l->text, (char *)text) == 0) {
            return 0;
        }
    }
    return 1;
}

/* Puts up a line of text (fade 0: at once, else fading in) if nothing above prio is in its way;
   its alpha, or NULL. */
u8 *create_queued_text_record(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text, s32 fade) {
    TextLines *t = &D_002F7440;
    TextLine *l;
    s32 i;

    if (admit_text_priority_span(prio, x, y, size) == 0) {
        return NULL;
    }
    if (reject_duplicate_message(x, y, text) == 0) {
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

/* Shows text (no fade), unless it is busy (is_overlay_loaded) online and func_006AC490 says the game shows it (prio < 6). */
void create_text_message_unless_suppressed(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text) {
    if (is_overlay_loaded(2, 0) && D_00306590.unk0 != 0 && prio < 6 && func_006AC490()) {
        return;
    }
    create_queued_text_record(prio, x, y, timer, size, text, 0);
}

/* Shows text at x, y for timer frames (prio 1, no fade) at alpha. */
void create_priority1_text_message_alpha(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha) {
    u8 *a = create_queued_text_record(1, x, y, timer, size, text, 0);

    if (a != NULL) {
        *a = alpha;
    }
}



/* Drops the text of every line in use that is timed and has a priority. */
void remove_messages_by_text_key(void) {
    TextLine *l = D_002F7440.line;
    s32 i;

    for (i = 0; i < 32; i++, l++) {
        if (l->used != 0 && l->timer != 0 && l->prio != 0) {
            deactivate_queued_messages_by_text(l->text);
        }
    }
}

/* Takes away the lines showing text t. */
void deactivate_queued_messages_by_text(u8 *t) {
    TextLine *l = D_002F7440.line;
    s32 i = 0;

    do {
        if (l->used != 0 && strcmp((char *)l->text, (char *)t) == 0) {
            l->used = 0;
        }
        i++;
        l++;
    } while (i < 32);
}

/* Clears every line. */
void clear_resident_text_queue_work_only(void) {
    memset(&D_002F7440, 0, sizeof(TextLines));
}

/* Clears the 32 queued text lines and registers the callback that draws them. */
void clear_ui_render_state_and_register(void) {
    memset(&D_002F7440, 0, sizeof(TextLines));
    register_unique_render_callback_up(draw_queued_messages);
}

/* (empty: debug output, gone from the release) */
void func_001B2C70(void) {
}

/* Empty function. */
void func_001B2C80(void) {
}

/* Selects font 6, then clears the queued text lines and registers their draw callback. */
void select_font6_reset_text_workspace(void) {
    load_font_and_start_text_list(6);
    clear_ui_render_state_and_register();
}

/* The text is cleared and its drawing taken off the frame's jobs. */
void clear_text_queue_and_unregister(void) {
    clear_resident_text_queue_work_only();
    unregister_render_callback(draw_queued_messages);
    if (D_00306590.unk2A == 1) {
        return;
    }
}

/* Hide lines covered by a higher-priority line */
/* match: b is set between y and end, and prio declared before them: the original's registers. */
void suppress_overlapping_text(void) {
    TextLines *t = &D_002F7440;
    TextLine *a = D_002F7440.line;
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
   colour. */
void draw_queued_messages(void) {
    TextLine *l;
    s32 i;

    if (D_00306590.unk16 != 0 && D_48C024[0] == 0) {
        suppress_overlapping_text();
        l = D_002F7440.line;
        set_active_font_draw_order_word78(-2);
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

/* Once a frame: the lines' timers and fades. */
void advance_queued_text_lifetimes(void) {
    TextLine *l;
    s32 i;
    s32 busy;
    s32 a;

    if (D_0048BF60.unkC4 != 0) {
        return;
    }
    if (D_00306590.unk0 != 0) {
        D_0048BF60.unkBC = 1;
    }
    if (D_00306590.unk2B == 0) {
        clear_resident_text_queue_work_only();
        unregister_render_callback(draw_queued_messages);
        return;
    }
    busy = is_overlay_loaded(2, 0);
    l = D_002F7440.line;
    for (i = 0; i < 32; i++, l++) {
        if (l->used == 0) {
            continue;
        }
        l->timer--;
        if (l->timer == 0) {
            l->used = 0;
            continue;
        }
        if (busy != 0 && D_00306590.unk0 != 0 && l->prio == 0) {
            func_006AE930();
            D_0048BF60.unkBC = 0;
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

/* Reads the tag that starts with `c` ("<p >", "<c >") into tag; s is the text after `c`. */
static inline void read_tag(char *tag, u8 *s, u32 c) {
    u8 t;
    s32 i;

    tag[0] = c;
    for (i = 1; i < 4; i++) {
        if (((char *)s)[i - 1] == 0) {
            break;
        }
        t = s[(s32)(i - 1)];
        if (SJIS_LEAD(c)) {
            break;
        }
        tag[i] = t;
    }
    tag[i] = 0;
}

/* Width of a line in half-width units (tags don't count) */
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
   not 0 and "<c n>" picks colour n. */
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
    set_font_line_and_advance_size(size);
    set_active_font_palette_index_word(0);
    colorIndex = 7;
    cx = x;
    buf[0] = 0;
    o = buf;
    centre = 0;
    set_font_line_and_advance_size(size);
    set_active_font_palette_index_word(0);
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
        if (strlen((char *)buf) != 0) {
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
    if (strlen((char *)buf) != 0) {
        draw_text_at_cursor((char *)buf);
    }
}

/* Half-width (ASCII, katakana) to the full-width Shift-JIS character (matched in the sf3 library, knjsub.c) */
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

/* Maps a one-byte character to a font code: through the ASCII-to-Shift-JIS table for encoding 0, else through the
   extended pair table. */
s32 remap_single_byte_font_code(u32 c, s32 encoding) {
    if (encoding == 0) {
        return ascii2sjis_sce(c);
    }
    return remap_byte_to_extended_pair(c);
}

/* Glyph number of a character's JIS code: its cell within the row */
static inline s32 JisCell(u32 v) {
    return (v & 0xFF) - 0x21;
}

/* The character's glyph number in the font: row * 94 + cell of its JIS code. */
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

/* The glyph's pixels, expanded into this frame's upload buffer when the font is packed */
u8 *expand_glyph_pixels_for_frame(DrawList *dl, s32 glyph) {
    u8 *src = dl->font + glyph * dl->glyphBytes;
    u8 *dst;
    s32 i;
    s32 n;
    u8 *start;
    u8 b;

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

/* Expands glyph g's 2-bit pixels to 4-bit ones at dst, turned a quarter when unk84 is set; returns the end. */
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

    m = &D_0029CD80;
    end = dst;
    src = D_0029CD80.font + g * D_0029CD80.glyphBytes;
    n = (u32)(D_0029CD80.glyphSize * ((D_0029CD80.glyphSize + 3) & ~3)) >> 2;
    if (dl->unk84 == 0) {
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

/* GS packet: upload the glyph and draw it as a sprite at the list's position */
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

/* Add a string's characters to the list (with a black shadow unless turned off). */
void draw_text_at_cursor(char *s) {
    /* match: the declaration order decides which locals get which saved registers */
    s32 x0;
    u8 *glyph;
    u8 c2;
    u32 *p;
    s32 ch;
    s32 half;
    DrawList *dl = &D_0029CD80;
    u32 scol;
    u32 g;
    s32 sx;
    u32 c;
    s32 sy;
    s32 sz;

    if (D_00306590.unk16 == 0 && D_00306590.unk2A == 0) {
        return;
    }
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
            if (dl->unkA4 == 0 && D_00306590.online != 3 && disabled_feature_query_zero(0x50) == 0) {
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
        dl->x += dl->size >> half;
    }
    dl->ptr = p;
}

extern u8 D_003065BB[];
u8 *expand_glyph_2bit_to_4bit(DrawList *dl, u32 glyph, u8 *dst);

/* Expands the glyph pictures of s, one after another, into the buffer at p, and returns its new end. Dashes and
   brackets are turned a quarter (unk84). */
u8 *expand_glyph_pictures(char *s, u8 *p) {
    DrawList *dl = &D_0029CCD0;
    u32 c;
    u32 g;
    u8 c2;

    if (D_003065BB[0] == 0) {
        return p;
    }
    for (;;) {
        dl->unk84 = 0;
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
                dl->unk84 = 1;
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

u32 *append_font_gs_mode_packet40bytes(u32 *p, s32 size);
u32 *append_font_palette_uploads(DrawList *dl, u32 *p);
u32 *append_font_texture_glyph_packet(DrawList *dl, u32 *p, u8 *glyph, s32 half);
u32 *end_font_packet_segment(u32 *p, u32 n);
u8 *expand_glyph_pixels_for_frame(DrawList *dl, s32 glyph);

/* Draws s at the main list's pen without a shadow, if its buffer has room. A newline goes back to the starting x;
   single-byte characters advance half a cell. */
void add_text_without_shadow(char *s) {
    u32 *p;
    s32 x0;
    s32 half;
    DrawList *dl;
    u32 *head;
    u32 c;
    u32 g;
    u8 c2;

    dl = &D_0029CD80;
    if ((u32)D_0029CD80.unk50 < 0x170) {
        return;
    }
    p = dl->ptr;
    p = end_font_packet_segment(append_font_palette_uploads(dl, append_font_gs_mode_packet40bytes(p, dl->glyphSize)), (u32)p);
    head = p;
    dl->unk50 -= 0x170;
    x0 = dl->x;
    for (;;) {
        if ((u32)dl->unk50 < 0x130) {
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
            dl->unk50 -= 0x120;
            dl->count++;
        }
        dl->x += dl->size >> half;
    }
    p = end_font_packet_segment(p, (u32)head);
    dl->unk50 -= 0x10;
    dl->ptr = p;
}

/* The glyph for a Unicode character: a 256-entry page table at the start of the font, then
   pages of 256 u16 glyph numbers (+1, 0 = none). Missing ones become '?' when the font has
   all of Unicode. */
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
    return lookup_font_codepoint(dl, '?');
}

/* Whether a glyph number is inside the draw list's glyph count. */
s32 glyph_in_draw_list(DrawList *dl, u32 glyph) {
    return glyph < dl->glyphCount;
}

/* Bytes in the character at s, | 0x10 when the font has no glyph for it (0 at the end). */
// src: SF3 src/anniversary/sf33rd/Source/PS2/mc/knjsub.c KnjCheckCode
s32 classify_font_char_span(u8 *s) {
    s32 n;
    DrawList *dl = &D_0029CD80;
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
    if (glyph_in_draw_list(dl, lookup_font_codepoint(dl, u)) == 0) {
        n |= 0x10;
    }
    return n;
}

/* Empty hooks (the first answers 1). */
s32 func_001B5ED0(void) {
    return 1;
}

/* Empty function. */
void func_001B5EE0(void) {
}

/* Empty function. */
void func_001B5EF0(void) {
}

/* Empty function. */
void func_001B5F00(void) {
}

/* Empty function. */
void func_001B5F10(void) {
}

/* Empty function. */
void func_001B5F20(void) {
}

/* Empty function. */
void func_001B5F30(void) {
}

/* The text attributes again (a second set of setters, set_font_line_and_advance_size's family) */
void set_font_glyph_sizes(u32 size, u32 height) {
    D_00239F80->size = size;
    D_00239F80->height = height;
}

/* Sets the cursor position of the second font entry. */
void set_active_font_cursor_xy_second_entry(s32 x, s32 y) {
    D_00239F80->x = x;
    D_00239F80->y = y;
}

/* Sets the draw order of the second font entry. */
void set_active_font_draw_order_second_entry(s32 z) {
    D_00239F80->z = z;
}

/* Sets the palette index of the second font entry. */
void set_second_font_clut(s32 clut) {
    D_00239F80->clutIndex = clut;
}

/* Sets the colour of the second font entry. */
void set_second_font_color(u32 color) {
    D_00239F80->color = color;
}

/* Draws s at the main list's pen: with a shadow when the list is drawn straight (unk0), else glyph by glyph
   while there is room. */
void draw_default_font_text(char *s) {
    s32 x0;
    u32 *p;
    s32 half;
    DrawList *dl;
    u32 c;
    u32 g;
    u8 c2;

    dl = &D_0029CD80;
    if (D_00306590.unk16 == 0 && D_00306590.unk2A == 0) {
        return;
    }
    if (dl->unk0 != 0) {
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        if (dl->unkA0 != 0) {
            flSetRenderState(0x6C, 1);
        } else {
            flSetRenderState(0x6C, 0);
        }
        add_text_without_shadow(s);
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

/* printf through draw_default_font_text. */
void draw_formatted_default_font_text(const char *fmt, ...) {
    char buf[0x200];
    char *p;
    va_list ap;

    va_start(ap, fmt);
    p = buf;
    p += vsprintf(p, fmt, ap);
    *p = 0;
    draw_default_font_text(buf);
}

/* Starts the draw list again from its first buffer. */
void reset_default_font_state(void) {
    D_0029CD80.unk0 = 1;
    D_0029CD80.ptr = (u32 *)D_0029CD80.head[0];
    D_0029CD80.unk50 = D_0029CD80.unk9C;
}

/* Ends the packet at p with an end tag, queues n for the VIF1 channel, and gives where the next one goes. */
u32 *end_font_packet_segment(u32 *p, u32 n) {
    p[0] = 0xF0000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    DmaQueue_AddChain(0, n & 0x0FFFFFFF, p, flPs2VIF1Control);
    return p + 4;
}

/* Draws s from glyph pictures already expanded one after another in buf: each glyph twice, first as a shadow
   (offset 2,2, one layer back, colour reduced to its top bit). Lines run across, or down the screen when
   vertical (a newline then moves one column left). Gives the end of the glyphs used. */
s32 append_preexpanded_text_bitmap_glyphs_with_horizontal_or_vertical_layout_candidate(char *s, s32 buf, s32 vertical);
#ifdef NON_MATCHING   /* 161 of 162 instructions: the character is kept in $a0 instead of $a1, and the registers around the lead-byte and call paths differ with it */
s32 append_preexpanded_text_bitmap_glyphs_with_horizontal_or_vertical_layout_candidate(char *s, s32 buf, s32 vertical) {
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
            half = 0;
            if (((c << 8) | c2) == 0x8141) {
                dl->x += dl->size >> 1;
                dl->y -= dl->size >> 1;
            }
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
#endif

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

/* Prints a string at the cursor, wrapping at 640 and stopping below 448. */
void append_debug_glyph_packets(const char *str) {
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
   corners' UV and XYZ. Returns the next packet slot. */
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
