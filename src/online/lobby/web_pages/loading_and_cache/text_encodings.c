/* BOTH GAMES | online > lobby > web pages > loading and cache > text_encodings.c */
/* NETWK.BIN: changes text between Shift-JIS and EUC-JP, and into the %XX form of addresses.

   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_url.c. */

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "netwk_browser.h"
#include "netwk_lobby_screens.h"
#include "text_encodings_decls.h"

s8 gHexDigits[32] = {
    48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 65, 66,
    67, 68, 69, 70, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};

/* Writes every byte of s as %XX to d; returns the length written.
   File 1 JP/US + File 2 only.
   Both games. */
s32 percent_encode_text(char *d, u8 *s) {
    s32 n = 0;

    while (*s != 0) {
        d[0] = '%';
        n += 3;
        d[1] = gHexDigits[(*s & 0xF0) >> 4];
        d[2] = gHexDigits[*s & 0xF];
        s++;
        d += 3;
    }
    *d = 0;
    return n;
}

/* A double-byte character from Shift-JIS to EUC-JP. File 2 also turns a second byte of 0xA0 into 0xFE of the row
   before.
   match: static in the same file, so sjis_string_to_euc_in_place keeps its values in temporary registers across the
   call
   File 1 JP/US + File 2 only.
   Both games. */
static s32 sjis_pair_to_euc_row_cell(u32 sjis) {
    u32 hi = (sjis >> 8) & 0xFF;
    u32 lo = sjis & 0xFF;

    hi -= hi < 0xA0 ? 0x71 : 0xB1;
    hi = hi * 2 + 1;
    if (lo >= 0x9E) {
        lo -= 0x7E;
        hi += 1;
    } else if (lo > 0x7F) {
        lo -= 0x20;
    } else {
        lo -= 0x1F;
    }
#ifdef VERSION_F2
    lo |= 0x80;
    hi |= 0x80;
    if (lo == 0xA0) {
        lo = 0xFE;
        hi--;
    }
    return (hi << 8) | lo;
#else
    return ((hi | 0x80) << 8) | (lo | 0x80);
#endif
}

/* Converts one double-byte character from EUC-JP to Shift-JIS.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00731940
// src: MH1 0x005E9760
static u32 euc2sjis_sub(u32 code) {
    u32 highByte;
    u32 lowByte;

    lowByte = code & 0xFFFF7F7F;
    highByte = (lowByte >> 8) & 0xFF;
    lowByte &= 0xFF;
    lowByte += (highByte & 1) ? 31 : 125;
    if (lowByte >= 127) {
        lowByte++;
    }
    highByte = ((highByte - 33) >> 1) + 129;
    if (highByte > 159) {
        highByte += 64;
    }
    return (highByte << 8) | lowByte;
}

/* Converts s from Shift-JIS to EUC-JP in place; half-width katakana become '_'.
   File 1 JP/US + File 2 only.
   Both games. */
void sjis_string_to_euc_in_place(u8 *s) {
    s32 len = strlen((char *)s);
    s32 i;
    s32 j;
    s32 c;
    s32 euc;

    for (i = 0, j = 0; i < len; i++) {
        c = s[i];
        if (c < 0x80) {
            s[j] = c;
            j++;
        } else if (c >= 0xA0 && c < 0xE0) {
            s[j] = '_';
            j++;
        } else {
            c = (c << 8) | s[i + 1];
            i++;
            euc = sjis_pair_to_euc_row_cell(c);
            s[j] = euc >> 8;
            s[j + 1] = euc;
            j += 2;
        }
    }
    s[j] = 0;
}

/* Rewrites an EUC string as Shift-JIS in place; codes 0x8EA1 to 0x8EFE (half-width kana) lose the 0x8E.
   match: euc2sjis_sub is static here, so mwcc keeps len, i and j in registers it leaves alone.
   File 1 JP/US + File 2 only.
   Both games. */
void euc_string_to_sjis_in_place(u8 *s) {
    s32 len = strlen((char *)s);
    s32 i;
    s32 j;
    s32 c;

    for (i = 0, j = 0; i < len; i++) {
        c = s[i];
        if (c < 0x80) {
            s[j++] = c;
        } else {
            c <<= 8;
            c |= s[i + 1];
            i++;
            if (c > 0x8EA0 && c < 0x8EFF) {
                s[j++] = c;
            } else {
                c = euc2sjis_sub(c);
                s[j] = c >> 8;
                s[j + 1] = c;
                j += 2;
            }
        }
    }
    s[j] = 0;
}
