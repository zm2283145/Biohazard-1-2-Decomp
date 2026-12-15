/* FILE 2 ONLY | online > lobby > web pages > html tags > form_tags_f2.c */
/* NETWK.BIN: the tags of forms: <FORM>, <INPUT>, <SELECT> and <OPTION>. File 2's own copies: the same C
   as File 1's functions, with File 2's addresses.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_s15.c, src/lobby/f/lb_z111.c, src/lobby/f/lb_z137.c,
   src/lobby/f/lb_z138.c,
   src/lobby/f/lb_z68.c, src/lobby/f/lb_z69.c, src/lobby/f/lb_z77.c, src/lobby/f/lb_z76.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_a.h"

extern s32 bsw;
extern char D_005F3250[];
extern char D_005E2B60[];

// src: MH1 0x005FECC0
s32 func_00580CB0(int arg0, int arg1) {
    tagoutprintf6(arg1);
    memset(bsw + 0x101C, 0, 0x101);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580CF0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x101c, 0x100);
    return 0;
}

// src: MH1 0x005FED30
s32 func_00580D20(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter2(arg0, sp10, 0x100);
    if (strncmp(sp10, &D_005F3250, 4) == 0) {
        F(s8, bsw, 0x111C) = 1;
    }
    return 0;
}

// src: MH1 0x005FE1D0
s32 func_00580DC0(int arg0, int arg1) {
    tagoutprintf3(arg1);
    input_type_clear();
    return 0;
}

// src: MH1 0x005FEE00
s32 func_00580DF0(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s8, bsw, 0x4E4) = Html_LookupKeyword(sp10, D_005E2B60, 72);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580E30(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2e4, 0x100);
    return 0;
}

// src: MH1 0x005FE6B0
s32 func_00580E60(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x3e4, 0x100);
    text_token_expand(bsw + 0x3e4);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00580FA0(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x4eb, 0x100);
    return 0;
}

// src: MH1 0x005FE630
s32 func_00580FD0(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s16, bsw, 0x6ec) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x005FE630
s32 func_00581010(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s16, bsw, 0x6ee) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x005FE6B0
s32 func_00581050(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x5eb, 0x100);
    text_token_expand(bsw + 0x5eb);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00581170(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x7f1, 0x100);
    return 0;
}

// src: MH1 0x005FDF50
s32 func_005811C0(int arg0, int arg1) {
    Disp_Send_PullDown(arg1);
    F(s8, bsw, 0x7f0) = 0;
    return 0;
}

// src: MH1 0x005FECC0
s32 func_00581650(int arg0, int arg1) {
    tagoutprintf3(arg1);
    memset(bsw + 0x6f0, 0, 0x101);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00581690(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x6f0, 0x100);
    return 0;
}
