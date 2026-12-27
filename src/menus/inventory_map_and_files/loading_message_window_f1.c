// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 1 ONLY | menus > inventory map and files > loading_message_window_f1.c */
/* Opens the loading subtitle window (D_007209B0) from either the load-message file (mode 0) or the map's room
   entry, expands its speaker and body glyph pictures, and advances one system frame. */

#include "common.h"
#include "menu_ver.h"
#include "ver.h"
#include "options.h"
#include "game.h"

typedef struct {
    s32 active;         /* 0x00 */
    s32 count;          /* 0x04: how many texts the load message file has */
    s32 timer;          /* 0x08 */
    s32 index;          /* 0x0C: the text of the file shown */
    u8 *rooms;          /* 0x10: per text of the file, its room */
    u8 *kinds;          /* 0x14: per text of the file, its kind */
    char *en;           /* 0x18: the file's English texts, 0x40 bytes each */
    char *jp;           /* 0x1C: the file's Japanese texts, 0x80 bytes each */
    s32 speakerGlyphs;  /* 0x20 */
    s32 textGlyphs;     /* 0x24 */
    char speaker[0x40]; /* 0x28 */
    char text[0x80];    /* 0x68 */
} TextWindowState;

extern TextWindowState D_007209B0;
extern s32 D_0023BFC8;
extern s32 D_0023BFCC;

void load_loading_message(s32 mode);
s32 set_up_font_over_vram(s32 a, s32 b);
s32 expand_glyph_pictures(char *s, s32 p);
void set_window_text_en(TextWindowState *window, char *id);
void set_window_text_jp(TextWindowState *window, char *id);
void String_CopyInverted(char *src, char *dst);
void Frame_RunSystemFrames(s32 n);

/* advance_msg_hdr: reads the load-message count before advancing past the 8-byte header.
   File 1 only. */
static inline u8 *advance_msg_hdr(u8 *m, TextWindowState *w) {
    s32 c = ((s32 *)m)[1];

    m += 8;
    w->count = c;
    return m;
}

/* Opens the text window with a load message: mode 0 picks the text of this room and kind from the load message file
   (shown for 0x17 frames), any other mode the room's name and line from the map (0x80 frames); mode 2 keeps the areas
   load_loading_message set, and mode 1 does nothing while gGame.unk28 is set. Then it runs a frame and sets
   gOptions.unk3E.
   File 1 only. */
#ifdef VERSION_F1_PAL
extern s32 gLoadTextMemory[];      /* SLES_515.89: the word after gOptions (see load_loading_message) */
#endif
void func_006ABD70(u8 room, u8 kind, s32 unused, s32 mode) {
    TextWindowState *w;
    u8 *msg;
    s32 i;
    u8 *r;
    u8 *k;
    s32 n;

    if (mode != 2) {
        D_0023BFCC = 0;
        D_0023BFC8 = 0;
    }
    if (mode == 1 && gGame.unk28 != 0) {
        return;
    }
    load_loading_message(mode);
    if (D_0023BFCC == 0 || D_0023BFC8 == 0) {
        return;
    }
    D_007209B0.active = 1;
    w = &D_007209B0;
    D_007209B0.timer = 0x17;
#ifdef VERSION_F1_PAL
    /* SLES_515.89 keeps the font in the load text memory, and shows one line: the name. */
    D_007209B0.speakerGlyphs = set_up_font_over_vram(6, gLoadTextMemory[0] + 0x2000);
#else
    D_007209B0.speakerGlyphs = set_up_font_over_vram(6, gOptions.unk48 + 0x216000);
#endif
    if (mode == 0) {
        msg = (u8 *)D_0023BFC8;
        msg = advance_msg_hdr(msg, w);
        w->rooms = msg;
        msg += w->count;
        w->kinds = msg;
        msg += w->count;
        w->en = (char *)msg;
        msg += w->count * 0x40;
        w->jp = (char *)msg;
        r = w->rooms;
        k = w->kinds;
        n = w->count;
        for (i = 0; i < n; r++, k++, i++) {
            if (*r == room && *k == kind) {
                break;
            }
        }
        if (i >= n) {
            return;
        }
        w->index = i;
        set_window_text_en(w, w->en + w->index * 0x40);
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
        expand_glyph_pictures(w->speaker, w->speakerGlyphs);    /* the US discs show one line too */
#else
        w->textGlyphs = expand_glyph_pictures(w->speaker, w->speakerGlyphs);
        set_window_text_jp(w, w->jp + w->index * 0x80);
        expand_glyph_pictures(w->text, w->textGlyphs);
#endif
    } else {
        msg = (u8 *)D_0023BFC8;
        r = msg + ((s32 *)msg)[2];
        {
            s32 j = 0;
            while (r[1] != room) {
                j++;
                r += 0x58;
                if (j >= 0x7F) {
                    return;
                }
            }
        }
        for (i = 0; i < 0x40; i++) {
            w->speaker[i] = 0;
        }
        for (i = 0; i < 0x80; i++) {
            w->text[i] = 0;
        }
        String_CopyInverted((char *)r + 0x28, w->speaker);
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
        expand_glyph_pictures(w->speaker, w->speakerGlyphs);
#else
        w->textGlyphs = expand_glyph_pictures(w->speaker, w->speakerGlyphs);
        String_CopyInverted((char *)r + 8, w->text);
        expand_glyph_pictures(w->text, w->textGlyphs);
#endif
        w->timer = 0x80;
    }
    Frame_RunSystemFrames(1);
    gOptions.unk3E = 1;
}
