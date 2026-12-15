/* FILE 1 ONLY | online > lobby > web pages > html tags > document_tags_f1.c */
/* NETWK.BIN: the tags of the document itself: <HTML>, <HEAD>, <TITLE>, <BASE>, <META> and <BODY>. File 1's own;
   those that both games share are in src/.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z114.c, src/lobby/f/lb_z141.c, src/lobby/f/lb_z80.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_a.h"

extern s32 bsw;
extern char lit_1465_006677C8[];

// src: MH1 0x005FEBE0
s32 tagAct_121(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x193, 0x10);
    return 0;
}

// src: MH1 0x005FEC10
s32 tagAct_122(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x1A3, 0x100);
    return 0;
}

// src: MH1 0x005FEC40
s32 tagAct_123(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2A3, 0x10);
    return 0;
}

// src: MH1 0x005FEC70
s32 tagAct_124(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2B3, 0x10);
    return 0;
}

// src: MH1 0x005FF740
s32 tagAct_300(void) {
    memset(bsw + 0x1120, 0, 0x108);
    return 0;
}

// src: MH1 0x005FF770
s32 tagAct_302(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter2(arg0, sp10, 0x100);
    if (strncmp(sp10, &lit_1465_006677C8, 7) == 0) {
        F(s8, bsw, 0x1120) = 1;
    }
    return 0;
}
