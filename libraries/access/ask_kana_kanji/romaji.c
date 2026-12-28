/* BOTH GAMES | libraries > access > ask kana kanji > romaji.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): turning a romaji request string into two-byte
   character codes.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "common.h"

extern u16 wdsbuf[0x200];   /* the text widened to 16 bits */

int func_005A3A40(u16 *src, int n, u16 *out, int *cnt);
int row_cell_to_two_byte_code(int c);

/* Converts args[0] (romaji) into two-byte codes at args[1], NUL-ended; args[-1] says whether the call is 0x0F, which
   picks the flag put on each byte. Returns 0, or 1 plus the number of characters read before one that could not be
   converted.
   match: !(!*src) keeps the byte test as a value, and p moves on before n is taken down. */
int convert_command_text_to_external_two_byte_romanization(int *args) {
    u8 *src = (u8 *)args[0];
    u8 *dst = (u8 *)args[1];
    u16 flag;
    u16 *p;
    u16 out[2];
    int cnt;
    int k;
    u16 *q;
    int n;
    u16 c;

    if (args[-1] == 0xF) {
        flag = 0x4100;
    } else {
        flag = 0x4000;
    }
    p = wdsbuf;
    n = 0;
    /* The end of wdsbuf, not the buffer after it: on the US discs another variable lies in between. */
    while (!(!*src) && p < &wdsbuf[0x200]) {
        u8 b = *src++;

        *p++ = b | flag;
        n++;
    }
    for (p = wdsbuf; n > 0; ) {
        k = func_005A3A40(p, n, out, &cnt);
        if (k <= 0) {
            if (k != -1) {
                return p - wdsbuf + 1;
            }
            k = 1;
        }
        p += k;
        n -= k;
        q = out;
        while (cnt-- != 0) {
            c = row_cell_to_two_byte_code(*q++);
            if (c == 0x82F2) {
                c = 0x8394;
            }
            dst[0] = c >> 8;
            dst[1] = c;
            dst += 2;
        }
    }
    *dst = 0;
    return 0;
}
