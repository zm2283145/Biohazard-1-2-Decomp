/* FILE 2 ONLY | online > lobby > web pages > html tags > text_tags_f2.c */
/* NETWK.BIN: the tags that change how text looks: <B>, <U>, <STRIKE>, <FONT>, <BIG>, <SMALL> and <H1> to <H6>. File
   2's own copies: the same C as File 1's functions, with File 2's addresses.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z68.c, src/lobby/f/lb_z69.c, src/lobby/f/lb_z76.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_f.h"

extern s32 bsw;

// src: MH1 0x005FDF20
s32 func_00580040(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17E) = 1;
    return 0;
}

// src: MH1 0x005FDF50
s32 func_00580070(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17E) = 0;
    return 0;
}

// src: MH1 0x005FDF20
s32 func_005800A0(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17d) = 1;
    return 0;
}

// src: MH1 0x005FDF50
s32 func_005800D0(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17d) = 0;
    return 0;
}

// src: MH1 0x005FE1D0
s32 func_005802F0(int arg0, int arg1) {
    tagoutprintf4(arg1);
    Html_PopFont();
    return 0;
}

// src: MH1 0x005FE600
s32 func_00581590(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2d3, 0x10);
    return 0;
}

// src: MH1 0x005FE1D0
s32 func_005815E0(int arg0, int arg1) {
    tagoutprintf3(arg1);
    Html_PopFont();
    return 0;
}
