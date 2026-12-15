/* FILE 2 ONLY | online > lobby > web pages > html tags > character_entities_f2.c */
/* NETWK.BIN: the characters a page writes by name: &lt; &gt; &quot; &amp; &nbsp; and &#039;. File 2's own copies:
   the same C as File 1's functions, with File 2's addresses.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_aq.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_f.h"

extern u8 *bsw;
void tagoutprintf2();

// src: MH1 0x005FFD90
s32 func_00581D60(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 60;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFD90
s32 func_00581DD0(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 62;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFD90
s32 func_00581E40(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 34;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFD90
s32 func_00581EB0(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 38;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFD90
s32 func_00581F20(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 7;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}

// src: MH1 0x005FFD90
s32 func_00581F90(int arg0, char *buf) {
    int c;
    if (*(s32 *)(bsw + 4) > 0x7D) {
        tagoutprintf2(bsw + 0xD8E4);
    }
    buf[(*(s32 *)(bsw + 4))++] = 39;
    buf[*(s32 *)(bsw + 4)] = 0;
    return 0;
}
