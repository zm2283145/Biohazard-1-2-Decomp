/* FILE 1 ONLY | online > lobby > web pages > html tags > table_tags_f1.c */
/* NETWK.BIN: the tags of tables: <TABLE>, <TR>, <TH> and <TD>. File 1's own; those that both games share are in
   src/.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z126.c, src/lobby/f/lb_gz09.c, src/lobby/f/lb_s05.c,
   src/lobby/f/lb_s07.c, src/lobby/f/lb_s13.c, src/lobby/f/lb_s18.c, src/lobby/f/lb_s19.c, src/lobby/f/lb_s20.c,
   src/lobby/f/lb_s22.c, src/lobby/f/lb_z127.c, src/lobby/f/lb_z142.c, src/lobby/f/lb_z143.c, src/lobby/f/lb_z145.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_a.h"
#include "capcom/html.h"

extern int bsw;
extern HtmlKeyword tr_align_dat[];
extern HtmlKeyword tr_valign_dat[];

// src: MH1 0x006001A0
s32 tagAct_312(u8 **cur) {
    char sp10[0x108];

    get_tag_in_parameter(cur, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s16, bsw, 0xDFE) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x00600200
s32 tagAct_313(u8 **cur) {
    char sp10[0x108];

    get_tag_in_parameter(cur, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s16, bsw, 0xE00) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x00600260
s32 tagAct_314(u8 **cur) {
    char sp20[0x108];
    int var_s0;
    int temp_a0;
    int temp_v0;

    var_s0 = 0;
    get_tag_in_parameter(cur, sp20, 0x100);
    temp_a0 = bsw;
    if (F(s8, temp_a0, 0x186) != -0xA) {
        return 0;
    }
    temp_v0 = BSC(int, temp_a0, F(u16, temp_a0, 0xD894), 0x24E0);
    if (temp_v0 != 0) {
        var_s0 = F(u16, temp_v0, 0x1C);
    }
    F(s16, bsw, 0xE02) = Html_ParseLength(sp20, var_s0);
    return 0;
}

// src: MH1 0x00600300
s32 tagAct_315(u8 **cur) {
    char sp10[0x108];

    get_tag_in_parameter(cur, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s16, bsw, 0xE04) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x00600360
s32 tagAct_316(u8 **cur) {
    u8 sp10[0x108];

    get_tag_in_parameter(cur, (char *)sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    if (sp10[0] == 0) {
        return 0;
    }
    F(s32, bsw, 0xE0C) = get_numeric_parameter5(sp10);
    return 0;
}

// src: MH1 0x00600430
s32 tagAct_319(u8 **cur) {
    get_tag_in_parameter(cur, ((HtmlState *)bsw)->tableAttr.background, 0x100);
    return 0;
}

// src: MH1 0x00600A60
s32 tagAct_321(u8 **cur) {
    char sp10[0x108];

    get_tag_in_parameter(cur, sp10, 0x100);
    F(s8, bsw, 0xF16) = Html_LookupKeyword(sp10, tr_align_dat, 32);
    return 0;
}

// src: MH1 0x00600AA0
s32 tagAct_322(u8 **cur) {
    char sp10[0x108];

    get_tag_in_parameter(cur, sp10, 0x100);
    F(s8, bsw, 0xF17) = Html_LookupKeyword(sp10, tr_valign_dat, 32);
    return 0;
}

// src: MH1 0x006010F0
s32 tagAct_341(u8 **cur) {
    char sp10[0x108];

    get_tag_in_parameter(cur, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s8, bsw, 0xF16) = Html_LookupKeyword(sp10, tr_align_dat, 0x20);
    return 0;
}

// src: MH1 0x00601150
s32 tagAct_342(u8 **cur) {
    char sp10[0x108];

    get_tag_in_parameter(cur, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s8, bsw, 0xF17) = Html_LookupKeyword(sp10, tr_valign_dat, 0x20);
    return 0;
}

// src: MH1 0x006011B0
s32 tagAct_343(u8 **cur) {
    char sp20[0x108];
    int var_s0;
    int temp_a0;
    int temp_v0;

    var_s0 = 0;
    get_tag_in_parameter(cur, sp20, 0x100);
    temp_a0 = bsw;
    if (F(s8, temp_a0, 0x186) != -0xA) {
        return 0;
    }
    temp_v0 = BSC(int, temp_a0, F(u16, temp_a0, 0xD894), 0x24E0);
    if (temp_v0 != 0) {
        var_s0 = F(u16, temp_v0, 0x1C);
    }
    F(s16, bsw, 0xF10) = Html_ParseLength(sp20, var_s0);
    return 0;
}

// src: MH1 0x00601250
s32 tagAct_344(u8 **cur) {
    char sp10[0x108];

    get_tag_in_parameter(cur, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s16, bsw, 0xF12) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x006012B0
s32 tagAct_345(u8 **cur) {
    u8 *pp;
    char sp10[0x108];
    int temp_v0;

    get_tag_in_parameter(cur, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(u8, bsw, 0xF14) = get_numeric_parameter2(sp10);
    temp_v0 = bsw;
    pp = &F(u8, temp_v0, 0xF14);
    if (F(u8, temp_v0, 0xF14) == 1) {
        *pp = 0U;
    }
    return 0;
}

// src: MH1 0x00601330
s32 tagAct_346(u8 **cur) {
    u8 *pp;
    char sp10[0x108];
    int temp_v0;

    get_tag_in_parameter(cur, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(u8, bsw, 0xF15) = get_numeric_parameter2(sp10);
    temp_v0 = bsw;
    pp = &F(u8, temp_v0, 0xF15);
    if (F(u8, temp_v0, 0xF15) == 1) {
        *pp = 0U;
    }
    return 0;
}

// src: MH1 0x006013B0
s32 tagAct_347(u8 **cur) {
    u8 sp10[0x108];

    get_tag_in_parameter(cur, (char *)sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    if (sp10[0] == 0) {
        return 0;
    }
    F(s32, bsw, 0xF18) = get_numeric_parameter5(sp10);
    return 0;
}

// src: MH1 0x00601460
s32 tagAct_3401(u8 **cur) {
    get_tag_in_parameter(cur, ((HtmlState *)bsw)->tdAttr.background, 0x100);
    return 0;
}
