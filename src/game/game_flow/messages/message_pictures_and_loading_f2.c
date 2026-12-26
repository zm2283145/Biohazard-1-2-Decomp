// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > game flow > messages > message_pictures_and_loading_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's pictures for the characters of a message, and the text on the loading screen. */

#include "common.h"
#include "enums/actor_type.h"
#include "message_pictures_and_loading_f2.h"

/* Shows a text on the loading screen: by its two numbers in one kind of pack, by one number in the other. Then it runs
   a frame.
   Runs when GamePhase_ChangeRoom and Msg_ShowNext call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void LoadingText_Show(u8 id, u8 sub, s32 unused, s32 how) {
    s32 i;
    u8 *a;
    u8 *b;
    s32 k;
    PackHead *head;
    u8 *p;
    LoadingText *w;
    PackRow *row;

    if (how != 2) {
        D_0024B23C = 0;
        D_0024B238 = NULL;
    }
    if (how == 1 && D_4912C8[0] != 0) {
        return;
    }
    select_loading_message_pack(how);
    if (D_0024B23C == 0 || D_0024B238 == NULL) {
        return;
    }
    D_007209B0.on = 1;
    w = &D_007209B0;
    D_00767028[0] = 0x17;
    D_00767040[0] = set_up_font_over_vram(6, D_31388C[0] + 0x2000);
    if (how == 0) {
        head = D_0024B238;
        w->count = head->count;
        p = (u8 *)head + 8;
        w->keys = p;
        p += w->count;
        w->subs = p;
        p += w->count;
        w->names = p;
        p += w->count * 0x40;
        w->texts = p;
        a = w->keys;
        b = w->subs;
        for (i = 0; i < w->count; a++, b++, i++) {
            if (*a == id && *b == sub) {
                break;
            }
        }
        if (!(w->count > i)) {
            return;
        }
        w->index = i;
        set_window_text_en(w, w->names + w->index * 0x40);
        w->next = (u16 *)expand_glyph_pictures(w->name, w->glyphs);
        set_window_text_jp(w, w->texts + w->index * 0x80);
        expand_glyph_pictures(w->text, w->next);
    } else {
        head = D_0024B238;
        row = (PackRow *)((u8 *)head + head->rows);
        for (k = 0; row->id != id;) {
            k++;
            row++;
            if (k > 0x7E) {
                return;
            }
        }
        for (i = 0; i < 64; i++) {
            w->name[i] = 0;
        }
        for (i = 0; i < 128; i++) {
            w->text[i] = 0;
        }
        decode_ff_xor_message_string(row->name, w->name);
        w->next = (u16 *)expand_glyph_pictures(w->name, w->glyphs);
        decode_ff_xor_message_string(row->title, w->text);
        expand_glyph_pictures(w->text, w->next);
        w->length = 0x80;
    }
    Frame_RunSystemFrames(1);
    D_3137DE[0] = 1;
}
