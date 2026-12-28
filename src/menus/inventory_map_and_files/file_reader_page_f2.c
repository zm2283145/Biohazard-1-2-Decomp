// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | menus > inventory map and files > file_reader_page_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's file reader: a page of the open file. */

#include "file_reader_page_f2.h"


/* Draws the open file's text page: the title, the page counter, then the page body with its line breaks and the
   <c0> and <c1> colour tags, and the arrows for the neighbouring pages.
   Runs when draw_file_reader_page calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void FileReader_DrawTextPageF2(void) {
    char line[256];
    char text[256];
    s32 chars;
    s32 start;
    s32 ty;
    u32 len;
    char *dst;
    u8 *base;
    char *src;
    s32 x;
    s32 pos;
    s32 *entry;
    s32 i;
    s32 end;
    s32 y;
    s32 n;
    s32 tx;

    base = D_0024B224;
    entry = D_0023BFBC->pages;
    for (i = 0; i < D_0023BFBC->page; i++) {
        entry++;
    }
    if (i == D_0023BFBC->pageCount - 1) {
        end = (s32)D_0023BFBC->bankEnd - (s32)base;
    } else {
        end = entry[1];
    }
    start = entry[0];
    len = end - start;
    if (len < 0x100) {
        set_active_font_draw_order(-2);
        set_active_font_packed_rgba(0x80808080);
        set_active_font_palette_index(0);
        set_font_square_size(0x14);
        set_active_font_cursor_xy(0x8C, 0x7C);
        sprintf(line, D_00755248, D_0023BFBC->title);
        draw_text_at_cursor(line);
        set_font_square_size(0x14);
        x = 0x1D8;
        y = 0x60;
        sprintf(line, D_00755250, D_0023BFBC->page + 1, D_0023BFBC->pageCount);
        n = strlen(line) - 3;
        if (n > 0) {
            x -= n * (10);
        }
        set_active_font_cursor_xy(x, y);
        draw_text_at_cursor(line);
        memcpy(line, (u8 *)(start + (s32)base), len);   /* match: the offset is added first */
        line[len] = 0;
        set_font_square_size(0x14);
        tx = 0x8C;
        ty = 0x98;
        decode_ff_xor_message_string(line, text);
        set_active_font_cursor_xy(tx, ty);
        set_active_font_packed_rgba(0x80808080);
        src = text;
        line[0] = 0;
        dst = line;
        chars = strlen(src);
        for (pos = 0; pos < chars; pos++) {
            if (*src == '\n') {
                *dst = 0;
                draw_text_at_cursor(line);
                ty += 0x14;
                set_active_font_cursor_xy(tx, ty);
                line[0] = 0;
                dst = line;
                src++;
            } else if (*src == '<') {
                if (src[1] == 'c' && src[3] == '>') {
                    *dst = 0;
                    draw_text_at_cursor(line);
                    line[0] = 0;
                    dst = line;
                    n = src[2] - '0';
                    set_active_font_packed_rgba(D_00740AF0[n]);
                    src += 4;
                } else {
                    *dst = *src;
                    src++;
                    dst++;
                }
            } else {
                *dst = *src;
                src++;
                dst++;
            }
        }
        *dst = 0;
        draw_text_at_cursor(line);
        if (D_0023BFBC->page != 0) {
            draw_ui_sprites(D_0073FF98, 1, -1);
        }
        if (D_0023BFBC->page != D_0023BFBC->pageCount - 1) {
            draw_ui_sprites(D_0073FFA4, 1, -1);
        }
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u32 D_00740AF0[8] = {
    0x80808080U, 0x80008000U, 0x80000080U, 0x80802080U, 0x80808020U, 0x80008080U, 0x00000000U, 0x00000000U,
};

char D_00755248[] = "\201u%s\201v";

char D_00755250[16] =
    "%d/%d\0\0\0"
    "%3.02f";
