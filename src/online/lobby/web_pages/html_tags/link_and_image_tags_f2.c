/* FILE 2 ONLY | online > lobby > web pages > html tags > link_and_image_tags_f2.c */
/* NETWK.BIN: the tags of links and pictures: <A>, <IMG>, <MAP> and <AREA>. File 2's own copies: the same C
   as File 1's functions, with File 2's addresses.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z69.c, src/lobby/f/lb_z110.c, src/lobby/f/lb_z137.c, src/lobby/f/lb_z76.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_a.h"

extern s32 bsw;

// src: MH1 0x005FE1D0
s32 func_005806C0(int arg0, int arg1) {
    tagoutprintf3(arg1);
    Init_Image();
    return 0;
}

// src: MH1 0x005FE600
s32 func_005806F0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xAF6, 0x100);
    return 0;
}

// src: MH1 0x005FE630
s32 func_00580720(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s16, bsw, 0xDF6) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x005FE630
s32 func_00580760(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s16, bsw, 0xdf8) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x005FE600
s32 func_005807E0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xcf6, 0x100);
    return 0;
}

// src: MH1 0x005FE7A0
s32 func_00580890(void) {
    memset(bsw + 0x1228, 0, 0x318);
    return 0;
}

// src: MH1 0x005FE600
s32 func_005808C0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x1528, 0x10);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580AD0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x1428, 0x100);
    return 0;
}
