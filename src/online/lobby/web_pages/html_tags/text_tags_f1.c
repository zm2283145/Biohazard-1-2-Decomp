/* FILE 1 ONLY | online > lobby > web pages > html tags > text_tags_f1.c */
/* NETWK.BIN: the tags that change how text looks: <B>, <U>, <STRIKE>, <FONT>, <BIG>, <SMALL> and <H1> to <H6>. File
   1's own; those that both games share are in src/.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z68.c, src/lobby/f/lb_z69.c, src/lobby/f/lb_z123.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_a.h"

extern s32 bsw;

// src: MH1 0x005FDF20
s32 tagAct_028(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17E) = 1;
    return 0;
}

// src: MH1 0x005FDF50
s32 tagAct_029(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17E) = 0;
    return 0;
}

// src: MH1 0x005FDF80
s32 tagAct_038(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17D) = 1;
    return 0;
}

// src: MH1 0x005FDFB0
s32 tagAct_039(int arg0, int arg1) {
    tagoutprintf3(arg1);
    F(s8, bsw, 0x17D) = 0;
    return 0;
}

// src: MH1 0x005FE1D0 (the code of MH1's tagAct_046; calls Html_PopFont)
s32 func_0057EDF0(int arg0, int arg1) {
    tagoutprintf4(arg1);
    Html_PopFont();
    return 0;
}

// src: MH1 0x005FF580
s32 tagAct_191(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2C3, 0x10);
    return 0;
}

// src: MH1 0x005FF5B0
s32 tagAct_192(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0x2D3, 0x10);
    return 0;
}
