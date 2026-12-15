// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > startcode.c */
/* CRI MPEG video decoder (MPV): searching for start codes, and B pictures that change nothing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/startcode.c. */
#include "cri/mpv.h"
#include "cri/mpvbits.h"

/* The code of every macroblock_address_increment: its length, and the code from bit 8 on. */
extern short mpvsc_mbaddr_incr_vlc[];

/* The kind of start code at p: 4 picture, 1 slice (3 for the first), 32 user data, 64 sequence header, 16 extension,
   128 sequence end, 8 group of pictures, 0 anything else. */
// src: DW4 src/cri/startcode.c MPV_CheckDelim
int MPV_CheckDelim(const unsigned char *p) {
    unsigned int code = p[0];
    int type;
    code <<= 8;
    code |= p[1];
    code <<= 8;
    code |= p[2];
    code <<= 8;
    code |= p[3];
    if (code == 0x100) {
        type = 4;
    } else if (code == 0x101) {
        type = 3;
    } else if (code - 0x102 < 0xAE) {
        type = 1;
    } else if (code == 0x1B2) {
        type = 32;
    } else if (code == 0x1B3) {
        type = 64;
    } else if (code == 0x1B5) {
        type = 16;
    } else if (code == 0x1B7) {
        type = 128;
    } else if (code == 0x1B8) {
        type = 8;
    } else {
        type = 0;
    }
    return type;
}

/* Searches backwards from end through len bytes for a start code of a kind in mask; gives its address or 0. */
// src: DW4 src/cri/startcode.c MPV_BsearchDelim
char *MPV_BsearchDelim(char *end, int len, int mask) {
    char c;
    unsigned int state = 0;
    char *p = end;
    char *start = end - len;
    while (start < p) {
        p--;
        c = *p;
        switch (state) {
        case 0:
            state = 1;
            break;
        case 1:
            if (c == 1) {
                state = 2;
            }
            break;
        case 2:
            if (c == 0) {
                state = 3;
            } else if (c != 1) {
                state = 1;
            }
            break;
        case 3:
            if (c == 0) {
                if (mask & MPV_CheckDelim((const unsigned char *)p)) {
                    return p;
                }
                state = 0;
            } else {
                state = c != 1 ? 1 : 2;
            }
            break;
        }
    }
    return 0;
}

/* Searches len bytes for a start code of a kind in mask; gives its address or 0. */
// src: DW4 src/cri/startcode.c MPV_SearchDelim
char *MPV_SearchDelim(char *buf, int len, int mask) {
    char *p = buf;
    char *end = buf + len;
    unsigned int state = 0;
    char c;
    char *hit;
    while (p < end) {
        c = *p++;
        switch (state) {
        case 0:
            if (c == 0) {
                state = 1;
            }
            break;
        case 1:
            state = c != 0 ? 0 : 2;
            break;
        case 2:
            if (c == 1) {
                state = 3;
            } else if (c != 0) {
                state = 0;
            }
            break;
        case 3:
            hit = p - 4;
            if (mask & MPV_CheckDelim((const unsigned char *)hit)) {
                return hit;
            }
            state = 0;
            break;
        }
    }
    return 0;
}

/* Copies up to len bytes, stopping after a start code of a kind in mask; gives the end of what was copied. */
// src: DW4 src/cri/startcode.c MPV_CopyStm
char *MPV_CopyStm(char *dst, char *src, int len, int mask) {
    char *p = src;
    char *end = src + len;
    unsigned int state = 0;
    char c;
    while (p < end) {
        c = *p++;
        *dst++ = c;
        switch (state) {
        case 0:
            if (c == 0) {
                state = 1;
            }
            break;
        case 1:
            state = c != 0 ? 0 : 2;
            break;
        case 2:
            if (c == 1) {
                state = 3;
            } else if (c != 0) {
                state = 0;
            }
            break;
        case 3:
            if (mask & MPV_CheckDelim((const unsigned char *)(p - 4))) {
                return p;
            }
            state = 0;
            break;
        }
    }
    return p;
}

/* Whether the B picture at buf (nbyte bytes, nmb macroblocks) changes nothing: one slice whose first and last
   macroblocks have no coded data, with all between them skipped. */
// src: DW4 src/cri/startcode.c MPV_IsEmptyBpic
int MPV_IsEmptyBpic(unsigned char *buf, int nbyte, int nmb) {
    int bit;
    char *rp;
    unsigned int cur, nxt;
    int cnt;
    unsigned int val;
    int code;
    int len;
    int pos;
    char *q;

    BITS_INIT(buf, cur, nxt, bit, rp);
    BITS_GET32(val, cur, nxt, bit, rp);
    if (val != 0x101) {
        return 0;
    }
    BITS_GET(val, 5, cur, nxt, bit, rp);
    BITS_GET1(val, cur, nxt, bit, rp);
    if (val != 0) {
        return 0;
    }
    BITS_GET1(val, cur, nxt, bit, rp);
    if (val == 0) {
        return 0;
    }
    BITS_PEEK(val, 6, cur, nxt, bit);
    switch (val) {
    case 0x16:
    case 0x17:
        BITS_SKIP(5, cur, nxt, bit, rp);
        break;
    case 0x0B:
        BITS_SKIP(6, cur, nxt, bit, rp);
        break;
    default:
        return 0;
    }
    cnt = nmb - 1;
    for (;;) {
        BITS_PEEK(val, 11, cur, nxt, bit);
        if (val != 8) {
            break;
        }
        BITS_SKIP(11, cur, nxt, bit, rp);
        cnt -= 33;
        if (cnt <= 33) {
            break;
        }
    }
    if (cnt <= 0 || cnt > 33) {
        return 0;
    }
    code = mpvsc_mbaddr_incr_vlc[cnt];
    len = code & 0xFF;
    BITS_GET(val, len, cur, nxt, bit, rp);
    if (val != code >> 8) {
        return 0;
    }
    BITS_PEEK(val, 6, cur, nxt, bit);
    switch (val) {
    case 0x16:
    case 0x17:
        BITS_SKIP(5, cur, nxt, bit, rp);
        break;
    case 0x0B:
        BITS_SKIP(6, cur, nxt, bit, rp);
        break;
    default:
        return 0;
    }
    q = rp;
    q += (bit + 7) >> 3;
    q -= 8;
    pos = q - (char *)buf;
    if (pos > nbyte) {
        return 0;
    }
    return 1;
}
