/* FILE 1 ONLY | online > lobby > web pages > html tags > form_tags_f1.c */
/* NETWK.BIN: the tags of forms: <FORM>, <INPUT>, <SELECT> and <OPTION>. File 1's own; those that both games share
   are in src/.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z111.c, src/lobby/f/lb_z81.c, src/lobby/f/lb_z138.c,
   src/lobby/f/lb_s15.c, src/lobby/f/lb_z82.c, src/lobby/f/lb_z83.c, src/lobby/f/lb_z139.c, src/lobby/f/lb_z84.c,
   src/lobby/f/lb_z124.c, src/lobby/f/lb_z85.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_a.h"

extern s32 bsw;
extern char lit_1140_006677B8[];
extern char input_type_dat[];

// src: MH1 0x005FECC0
s32 tagAct_133(int arg0, int arg1) {
    tagoutprintf6(arg1);
    memset(bsw + 0x101C, 0, 0x101);
    return 0;
}

// src: MH1 0x005FED00
s32 tagAct_130(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x101C, 0x100);
    return 0;
}

// src: MH1 0x005FED30
s32 tagAct_131(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter2(arg0, sp10, 0x100);
    if (strncmp(sp10, &lit_1140_006677B8, 4) == 0) {
        F(s8, bsw, 0x111C) = 1;
    }
    return 0;
}

// src: MH1 0x005FEE00
s32 tagAct_141(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s8, bsw, 0x4E4) = Html_LookupKeyword(sp10, input_type_dat, 72);
    return 0;
}

// src: MH1 0x005FEE40
s32 tagAct_142(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2E4, 0x100);
    return 0;
}

// src: MH1 0x005FEE70
s32 tagAct_143(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x3E4, 0x100);
    check_special_character(bsw + 0x3E4);
    return 0;
}

// src: MH1 0x005FEFB0
s32 tagAct_1401(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x4EB, 0x100);
    return 0;
}

// src: MH1 0x005FEFE0
s32 tagAct_1402(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s16, bsw, 0x6EC) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x005FF020
s32 tagAct_1403(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s16, bsw, 0x6EE) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x005FF060
s32 tagAct_1404(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x5EB, 0x100);
    check_special_character(bsw + 0x5EB);
    return 0;
}

// src: MH1 0x005FF180
s32 tagAct_160(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x7F1, 0x100);
    return 0;
}

// src: MH1 0x005FF6B0
s32 tagAct_150(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x6F0, 0x100);
    return 0;
}
