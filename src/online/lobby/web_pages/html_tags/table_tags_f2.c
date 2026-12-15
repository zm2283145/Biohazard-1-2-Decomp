/* FILE 2 ONLY | online > lobby > web pages > html tags > table_tags_f2.c */
/* NETWK.BIN: the tags of tables: <TABLE>, <TR>, <TH> and <TD>. File 2's own copies: the same C
   as File 1's functions, with File 2's addresses.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_gz09.c, src/lobby/f/lb_s05.c, src/lobby/f/lb_s06.c, src/lobby/f/lb_s13.c,
   src/lobby/f/lb_s15.c, src/lobby/f/lb_s18.c, src/lobby/f/lb_z142.c, src/lobby/f/lb_z76.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define bsw D_0023C0A8

#include "capcom/lobby_a.h"

extern int bsw;
extern char tr_align_dat[];
extern char D_005E2BD0[];

// src: MH1 0x006001A0
s32 func_005821D0(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s16, bsw, 0xDFE) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x006001A0
s32 func_00582220(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s16, bsw, 0xe00) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x00600260
s32 func_00582270(s32 arg0) {
    char sp20[0x108];
    int var_s0;
    int temp_a0;
    int temp_v0;

    var_s0 = 0;
    get_tag_in_parameter(arg0, sp20, 0x100);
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

// src: MH1 0x006001A0
s32 func_00582300(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s16, bsw, 0xe04) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x00600360
s32 func_00582350(s32 arg0) {
    u8 sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    if (sp10[0] == 0) {
        return 0;
    }
    F(s32, bsw, 0xE0C) = get_numeric_parameter5(sp10);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00582410(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xe10, 0x100);
    return 0;
}

// src: MH1 0x00600930
s32 func_005828E0(s32 arg0, s32 arg1) {
    if (chack_TableTagClose(arg0, arg1, 2) < 0) {
        return -1;
    }
    F(s32, bsw, 4) = 0;
    (*(u8 *)arg1) = 0;
    init_tr_data();
    if (SetTableData(2) < 0) {
        return -1;
    }
    tagAct_320(arg0, arg1);
    return 0;
}

// src: MH1 0x005FEE00
s32 func_00582A00(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s8, bsw, 0xf16) = Html_LookupKeyword(sp10, tr_align_dat, 32);
    return 0;
}

// src: MH1 0x005FEE00
s32 func_00582A40(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    F(s8, bsw, 0xf17) = Html_LookupKeyword(sp10, D_005E2BD0, 32);
    return 0;
}

// src: MH1 0x00600930
s32 func_00582E20(s32 arg0, s32 arg1) {
    if (chack_TableTagClose(arg0, arg1, 4) < 0) {
        return -1;
    }
    F(s32, bsw, 4) = 0;
    (*(u8 *)arg1) = 0;
    init_td_data();
    if (SetTableData(4) < 0) {
        return -1;
    }
    tagAct_340(arg0, arg1);
    return 0;
}

// src: MH1 0x006010F0
s32 func_00583060(int arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s8, bsw, 0xF16) = Html_LookupKeyword(sp10, &tr_align_dat, 0x20);
    return 0;
}

// src: MH1 0x006010F0
s32 func_005830C0(int arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s8, bsw, 0xf17) = Html_LookupKeyword(sp10, &D_005E2BD0, 0x20);
    return 0;
}

// src: MH1 0x00600260
s32 func_00583120(s32 arg0) {
    char sp20[0x108];
    int var_s0;
    int temp_a0;
    int temp_v0;

    var_s0 = 0;
    get_tag_in_parameter(arg0, sp20, 0x100);
    temp_a0 = bsw;
    if (F(s8, temp_a0, 0x186) != -0xA) {
        return 0;
    }
    temp_v0 = BSC(int, temp_a0, F(u16, temp_a0, 0xD894), 0x24E0);
    if (temp_v0 != 0) {
        var_s0 = F(u16, temp_v0, 0x1C);
    }
    F(s16, bsw, 0xf10) = Html_ParseLength(sp20, var_s0);
    return 0;
}

// src: MH1 0x006001A0
s32 func_005831B0(s32 arg0) {
    char sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(s16, bsw, 0xf12) = get_numeric_parameter2(sp10);
    return 0;
}

// src: MH1 0x006012B0
s32 func_00583200(s32 arg0) {
    u8 *pp;
    char sp10[0x108];
    int temp_v0;

    get_tag_in_parameter(arg0, sp10, 0x100);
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

// src: MH1 0x006012B0
s32 func_00583270(s32 arg0) {
    u8 *pp;
    char sp10[0x108];
    int temp_v0;

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    F(u8, bsw, 0xf15) = get_numeric_parameter2(sp10);
    temp_v0 = bsw;
    pp = &F(u8, temp_v0, 0xf15);
    if (F(u8, temp_v0, 0xf15) == 1) {
        *pp = 0U;
    }
    return 0;
}

// src: MH1 0x00600360
s32 func_005832E0(s32 arg0) {
    u8 sp10[0x108];

    get_tag_in_parameter(arg0, sp10, 0x100);
    if (F(s8, bsw, 0x186) != -0xA) {
        return 0;
    }
    if (sp10[0] == 0) {
        return 0;
    }
    F(s32, bsw, 0xf18) = get_numeric_parameter5(sp10);
    return 0;
}

// src: MH1 0x005FE600
s32 func_00583380(int arg0) {
    get_tag_in_parameter(arg0, bsw + 0xf1c, 0x100);
    return 0;
}
