/* FILE 2 ONLY | online > lobby > web pages > html tags > document_tags_f2.c */
/* NETWK.BIN: the tags of the document itself: <HTML>, <HEAD>, <TITLE>, <BASE>, <META> and <BODY>. File 2's own
   copies: the same C as File 1's functions, with File 2's addresses.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z70.c, src/lobby/f/lb_z110.c, src/lobby/f/lb_z138.c,
   src/lobby/f/lb_z76.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_a.h"

extern s32 bsw;
extern char D_005F3260[];

// src: MH1 0x005FE580
s32 func_0057FE60(int arg0, int arg1) {
    tagoutprintf4(arg1);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580BD0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x193, 0x10);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580C00(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x1a3, 0x100);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580C30(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2a3, 0x10);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580C60(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2b3, 0x10);
    return 0;
}

// src: MH1 0x005FE7A0
s32 func_00581720(void) {
    memset(bsw + 0x1120, 0, 0x108);
    return 0;
}

// src: MH1 0x005FED30
s32 func_00581750(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter2(arg0, sp10, 0x100);
    if (strncmp(sp10, &D_005F3260, 7) == 0) {
        F(s8, bsw, 0x1120) = 1;
    }
    return 0;
}
