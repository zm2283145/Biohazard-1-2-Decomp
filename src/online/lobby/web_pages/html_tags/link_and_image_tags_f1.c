/* FILE 1 ONLY | online > lobby > web pages > html tags > link_and_image_tags_f1.c */
/* NETWK.BIN: the tags of links and pictures: <A>, <IMG>, <MAP> and <AREA>. File 1's own; those that both games share
   are in src/.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z69.c, src/lobby/f/lb_z76.c, src/lobby/f/lb_z77.c,
   src/lobby/f/lb_z137.c, src/lobby/f/lb_z110.c, src/lobby/f/lb_z78.c, src/lobby/f/lb_z79.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_a.h"

extern s32 bsw;

// src: MH1 0x005FE1D0
s32 tagAct_046(int arg0, int arg1) {
    tagoutprintf3(arg1);
    Init_Image();
    return 0;
}

// src: MH1 0x005FE600
s32 tagAct_100(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xAF6, 0x100);
    return 0;
}

// src: MH1 0x005FE630
s32 tagAct_101(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s16, bsw, 0xDF6) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x005FE670
s32 tagAct_102(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s16, bsw, 0xDF8) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x005FE6B0
s32 tagAct_104(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xBF6, 0x100);
    check_special_character(bsw + 0xBF6);
    return 0;
}

// src: MH1 0x005FE6F0
s32 tagAct_106(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xCF6, 0x100);
    return 0;
}

// src: MH1 0x005FE7A0
s32 tagAct_710(void) {
    memset(bsw + 0x1228, 0, 0x318);
    return 0;
}

// src: MH1 0x005FE7D0
s32 tagAct_711(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x1528, 0x10);
    return 0;
}

// src: MH1 0x005FEA30
s32 tagAct_713(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x1428, 0x100);
    return 0;
}

// src: MH1 0x005FEA60
s32 tagAct_714(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x1328, 0x100);
    return 0;
}
