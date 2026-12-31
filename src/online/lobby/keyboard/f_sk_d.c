// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | online > lobby > keyboard > f_sk_d.c */
/* Drawing the on-screen keyboard (Capcom's DispSoftkeyboard) and its second key box, which marks the key that stands
   for the palette shown. Names: Capcom's, from Monster Hunter's symbol list. */
#include "common.h"
#include "capcom/types_4.h"
#include "keyboard_functions.h"
#define USE_PAL_SKEY
#include "netwk_ver.h"
#include "f_sk_d_decls.h"
#include "countdown_and_sprites_decls.h"
#include "netwk_ext_decls.h"

/* moji_size (Monster Hunter's name): each glyph font's size: the glyph's width, its scale in 16ths, its height
   (DispSoftkeyboard). */
u8 moji_size[8][4] = {
    { 0x10, 0x10, 0x10, 0x00 },
    { 0x20, 0x10, 0x10, 0x00 },
    { 0x28, 0x10, 0x10, 0x00 },
    { 0x10, 0x0B, 0x0B, 0x00 },
    { 0x10, 0x0B, 0x10, 0x00 },
    { 0x10, 0x0B, 0x0B, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00 },
};

/* disp_keybase2: draw key base 2.
   Draws a box round the key that stands for the palette shown, unless the key cursor is on that key already.
   File 1 JP/US + File 2 only.
   Both games. */
void disp_keybase2(s16 y, s32 color, f32 x) {
    SkQuad q;
    SoftKeyboard *kbd;
    u8 col = palette_set_tbl[lpSKey->mode * 2];
    u8 row = palette_set_tbl[lpSKey->mode * 2 + 1];
    KbdKeyPos *key;
    s8 idx;
    s32 colBase;

    if (lpSKey->skbActive == 1 && lpSKey->offGrid == 0 && col == lpSKey->col && row == lpSKey->row) {
        return;
    }
    kbd = lpSKey;
    /* match: the column base in its own local keeps the original's register use */
    colBase = col * 4;
    idx = *(s8 *)((u8 *)kbd->layout->grid + (colBase + row));
    key = kbd->layout->cursors + idx;
    q.color = color;
    q.x0 = (s32)(x + key->x * kbd->keyScale);
    q.x1 = (s32)(x + kbd->keyScale * (key->x + key_size_tbl[key->kind].width));
    q.y0 = y + key->y;
    q.y1 = y + key->y + key_size_tbl[key->kind].height;
    Browser_EmitSolidRect(&q, -0x1C);
}

/* key_mask_check: key mask check.
   Whether a key is drawn as refused: no key at all, a palette key whose palette the input mode bars, or, in a name, a
   character yn_mask_char_check refuses. (File 2 has its own copy, SoftKeyboard_IsKeyRefused.)
   File 1 JP/US only.
   File 1 only. */
#ifndef VERSION_F2
static inline s32 key_mask_check(KbdKey *key) {
    s32 refused = 0;

    if (key->ch.code == 0) {
        refused = 1;
    } else if (key->ch.b[0] == 1) {
        if (palette_ng_sub2(key->ch.b[1], 0, 0) != 0) {
            refused = 1;
        }
    } else if (sk_yn_check() == 1) {
        refused = yn_mask_char_check((u8 *)key);
    }
    return refused;
}
#endif

/* Whether the key under the cursor is drawn as refused. File 1 tests it in place: no key, or a palette key whose
   palette the input mode bars. */
#ifdef VERSION_F2
#define CURSOR_KEY_REFUSED(key) (SoftKeyboard_IsKeyRefused(key) == 1)
#else
#define CURSOR_KEY_REFUSED(key) \
    ((key)->ch.code == 0 || ((key)->ch.b[0] == 1 && (lpSKey->barredBoards & (1 << lpSKey->keyIdx))))
#endif

/* DispSoftkeyboard: display the soft keyboard (Capcom's name, from Monster Hunter; ported from mh1-xbox
   src/main/sk/sk_nm.c, MIT licence: LICENSES/borrowed-mh1.txt).
   Draws the whole on-screen keyboard: its frame, the text line's box, the key boxes, the key cursor (pulsing, in the
   barred colour on a key the input mode refuses), the mark on the palette's key, each key's glyph (a refused key shows
   a blank in the barred colour), the free keys' or phrases' texts, then the text being typed and the kanji
   candidates. scale 0 draws it full size, otherwise at 0.8 of its width.
   File 1 JP/US + File 2 only.
   Both games. */
void DispSoftkeyboard(s32 scale) {
    KbdKey *cur;
    SkQuad q;
    Sprite2D spr;
    f32 x;
    KbdLayout *layout;
    KbdKeyPos *pos;
    KbdKey *key;
    u32 i;
    s16 y;
    KbdKeyPos *box;
    KbdKeyPos *label;
    u8 glyph;
    u8 font;
    u8 *size;
    s16 u;
    s16 gw;
    s16 gs;
    s16 gh;
    s16 v;
    char *text;
    s32 color;
    u16 t;
    f32 wave;

    x = lpSKey->x;
    y = lpSKey->y;
    if (scale == 0) {
        lpSKey->keyScale = 1.0f;
    } else {
        lpSKey->keyScale = 0.8f;
    }
    x = x * lpSKey->keyScale;
    q.x0 = x;
    q.x1 = x + 488.0f * lpSKey->keyScale;
    q.y0 = y - 4;
    q.y1 = q.y0 + 0x68;
    q.color = lpSKey->kindConf->boxColor;
    Browser_EmitSolidRect(&q, -0x1C);

    q.x0 += (s16)(6.0f * lpSKey->keyScale);
    q.x1 -= (s16)(6.0f * lpSKey->keyScale);
    q.y0 = y;
    q.y1 = y + 0x14;
    q.color = lpSKey->kindConf->lineColor;
    if (lpSKey->skbActive == 1 && lpSKey->offGrid == 1 && lpSKey->converting == 0) {
        q.color = lpSKey->kindConf->cursorColor;
        q.color |= 0xF0000000;
    }
    Browser_EmitSolidRect(&q, -0x1C);

    q.color = lpSKey->kindConf->keyColor;
    layout = lpSKey->layout;
    box = layout->cursors;
    for (i = layout->nBoxes; i != 0; i--, box++) {
        q.x0 = x + box->x * lpSKey->keyScale;
        q.x1 = x + lpSKey->keyScale * (box->x + key_size_tbl[box->kind].width);
        q.y0 = y + box->y;
        q.y1 = y + box->y + key_size_tbl[box->kind].height;
        Browser_EmitSolidRect(&q, -0x1C);
    }
    SetFilterMode(0);

    if (lpSKey->offGrid == 0 || hk_cursor_check() == 1) {
        cur = lpSKey->key;
        SetBlendingMode(1);
        t = (lpSKey->frame & 0x3F) << 10;
        wave = flSin(0.0000958738f * t);
        if (CURSOR_KEY_REFUSED(cur)) {
            color = lpSKey->kindConf->barredCursorColor;
        } else {
            color = lpSKey->kindConf->cursorColor;
        }
        color |= ((s8)(64.0f * wave) + 0xBF) << 24;
        disp_keybase(y, color, x);
    }
    SetBlendingMode(1);
    disp_keybase2(y, lpSKey->kindConf->cursorColor | 0xD0000000, x);
    SetBlendingMode(0);
    SoftkeyTextureSet();
    SetFilterMode(1);

    pos = lpSKey->layout->cursors;
    key = lpSKey->layout->keys;
    for (i = 0; i < (layout = lpSKey->layout)->nKeys; i++, pos++, key++) {
#ifdef VERSION_F2
        if (SoftKeyboard_IsKeyRefused(key) == 1) {
            glyph = 0xC5;
            font = 0;
            spr.color = lpSKey->kindConf->barredGlyphColor;
        } else {
            spr.color = lpSKey->kindConf->glyphColor;
            glyph = key->glyph;
            font = key->font & 0xF;
        }
#else
        glyph = key->glyph;
        font = key->font & 0xF;
        if (key_mask_check(key)) {
            glyph = 0xC5;
            font = 0;
            spr.color = lpSKey->kindConf->barredGlyphColor;
        } else {
            spr.color = lpSKey->kindConf->glyphColor;
        }
#endif
        size = moji_size[font];
        gs = size[1];
        gh = size[2];
        gw = size[0];
        u = ((glyph & 0xF) << 4) + 1;
        v = (glyph & 0xF0) + 1;
        spr.w = (gw * gs) >> 4;
        spr.h = gh;
        spr.x = ((s16)((s16)(lpSKey->keyScale * key_size_tbl[pos->kind].width) - spr.w) >> 1)
                + (s16)(x + pos->x * lpSKey->keyScale);
        spr.y = (y + pos->y + 0x10) - gh;
        spr.u0 = u;
        spr.u1 = (spr.u0 + gw) - 1;
        spr.v0 = v;
        spr.v1 = spr.v0 + 0xF;
        emit_scaled_sprite_with_depth(&spr, -0x1B);
    }

    text = (char *)layout->extra;
    if (text != 0 && lpSKey->freeKeysFailed == 0) {
        label = layout->cursors + 12;
        set_font_glyph_sizes(0x14, 0x10);
        set_second_font_clut(0);
        ui_draw_set_color(0);
        for (i = 0; i < 12; i++, label++, text += 0x10) {
            set_active_font_cursor_xy_second_entry((s16)(label->x + x / lpSKey->keyScale), y + label->y);
            set_active_font_draw_order_second_entry(-0x1A);
            draw_formatted_default_font_text(text);
        }
    }
    /* match: `y + 0` (an offset of 0, as the next line has -1) makes y an int that is converted to the s16 argument
       again, as the original does */
    kbd_disp_input(2.0f + (14.0f + x) / lpSKey->keyScale, y + 0);
    kbd_Disp_KouhoGun(2.0f + (14.0f + x) / lpSKey->keyScale, y - 1);
}
