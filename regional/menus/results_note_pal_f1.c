// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 1 ONLY, PAL DISC | menus > results_note_pal_f1.c */
#include "common.h"
#include "game.h"
#include "sgltext.h"

/* Draws the note shown on the PAL results screen, sizing and centring its per-language title sprite. */

typedef struct {
    SglPos p[3];
} SpritePairs;

extern u8 gOptionsLanguage[];
extern SglPicture D_0083A2A0[];
extern SglSprite D_0083ABB8[];
extern SglSprite D_0083AF00[];
extern SglSprite D_0083AF0C[];
extern SpritePairs D_0072B320;
extern SglSprite D_0072B32C[];
extern s32 D_0072B340[];
extern s32 D_0072B360[];

void flSetRenderState(s32 cmd, u32 arg);
void draw_menu_backdrop_and_border(void);
void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque);
char *get_results_note_text(s32 k);
s32 measure_text_width(const char *s);
void set_active_font_draw_order(s32 a);
void set_active_font_packed_rgba(u32 c);
void set_font_square_size(s32 a);
void set_active_font_palette_index(s32 a);
void set_active_font_cursor_xy(s32 x, s32 y);
void draw_text_at_cursor(char *s);

#define NOTE_TITLE 103
static inline s32 Centred(s32 n) {
    return (0x280 - n * 10) / 2;
}

void draw_results_note(void) {
    char line[0x100];
    s32 y;
    char *s;
    s32 n;
    SglSprite title;
    s32 v;

    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0x30000060, 0);
    draw_single_sprites(D_0083AF00, 1, 0xFFFFFFFF, 0);
    draw_menu_backdrop_and_border();
    flSetRenderState(0x6C, 0);
    draw_single_sprites(D_0083ABB8, 1, 0, 0);
    draw_single_sprites(D_0083AF0C, 0x13, 0xFFFFFFFF, 0);
    D_0083A2A0[NOTE_TITLE].w = D_0072B360[gOptionsLanguage[0]];
    *(SpritePairs *)&title = D_0072B320;
    v = D_0072B340[gOptionsLanguage[0]];
    title.w = v;
    v = (0x280 - v) / 2;
    title.x = v;
    draw_single_sprites(&title, 1, 0xFFFFFFFF, 0);
    draw_single_sprites(D_0072B32C, 1, 0xFFFFFFFF, 0);
    set_active_font_draw_order(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    y = 0x90;
    for (s = get_results_note_text(gSglText->note), n = 0; *s != 0; s++) {
        if (*s == '\n') {
            line[n] = 0;
            set_active_font_cursor_xy(Centred(measure_text_width(line)), y);
            draw_text_at_cursor(line);
            y += 0x18;
            n = 0;
        } else {
            line[n] = *s;
            n++;
        }
    }
}
