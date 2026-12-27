/* FILE 2 ONLY | online > lobby > rooms and floors > msg_lines_f2.c */
/* NETWK.BIN, File 2: a centred list of message lines in which a mark stands for the converted text D_005F1EE0. */
#include "common.h"
#include "capcom/types_4.h"
#include "options.h"

extern char D_005F1ED0[], D_005F1ED8[], D_005F1EE0[], D_005F1EE8[];  /* "%s", "<C3>", "1", "<C7>" (two colour tags) */

char *strcpy(char *, const char *);
char *strcat(char *, const char *);
char *strstr(const char *, const char *);
void Text_WidenToDoubleByte();
void draw_tagged_text_line(s32, s32, char *, s32);
void func_001B5F00(s32);
void func_001B5F10(void);
void func_001B5F20(void);
void set_font_glyph_sizes(s32, s32);
void set_second_font_clut(s32);
void set_second_font_color(u32);
s32 measure_text_width(char *);

char D_005F1ED0[16] = {
    37, 115, 0, 0, 0, 0, 0, 0, 60, 67, 51, 62, 0, 0, 0, 0,
};

char D_005F1EE0[16] = {
    49, 0, 0, 0, 0, 0, 0, 0, 60, 67, 55, 62, 0, 0, 0, 0,
};

/* Draws a message line; a "%s" in it is replaced by the text "1" (passed through the text converter unless an
   option turns that off), between two wrapper strings.
   File 2 only. */
void MsgText_DrawLine(s16 x, s16 y, char *msg) {
    char name[0x10];
    char word[0x10];
    char out[0x80];
    char line[0x80];
    char *p;
    char *rest;

    out[0] = 0;
    rest = line;
    strcpy(rest, msg);
    if ((p = strstr(rest, D_005F1ED0)) != NULL) {
        *p = 0;
        strcat(out, rest);
        strcat(out, D_005F1ED8);
        rest = p + 2;
        strcpy(word, D_005F1EE0);
        if (gOptions.unk3D == 0) {
            Text_WidenToDoubleByte(word, name);
        } else {
            strcpy(name, word);
        }
        strcat(out, name);
        strcat(out, D_005F1EE8);
    }
    strcat(out, rest);
    draw_tagged_text_line(x, y, out, 0);
}

/* Draws the lines (a list ended by NULL) centred, 20 pixels apart, from y down.
   File 2 only. */
void MsgText_DrawCentred(char **lines, s32 y) {
    s32 w;
    s32 x;

    func_001B5F10();
    func_001B5F00(1);
    set_font_glyph_sizes(0x14, 0x14);
    set_second_font_clut(0);
    set_second_font_color(0x80808080);
    for (; *lines != NULL; y += 0x14, lines++) {
        w = measure_text_width(*lines);
        x = (0x280 - w * 0xA) / 2;
        if (w != 0) {
            MsgText_DrawLine(x, y, *lines);
        }
    }
    func_001B5F20();
}
