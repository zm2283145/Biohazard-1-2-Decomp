/* BOTH GAMES | online > lobby > web pages > html tags > form_tags.c */
/* NETWK.BIN: the tags of forms: <FORM>, <INPUT>, <SELECT> and <OPTION>.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z112.c, src/lobby/f/lb_s02.c, src/lobby/f/lb_s10.c, src/lobby/f/lb_aq.c,
   src/lobby/f/lb_z95.c, src/lobby/f/lb_z113.c, src/lobby/f/lb_z88.c, src/lobby/f/lb_z73.c, src/lobby/f/lb_z74.c,
   src/lobby/f/lb_z65.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_link_font_select_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gHtml D_0023C0A8

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_browser.h"
#include "netwk_ver.h"

void tagoutprintf4(u8 *text);
void tagoutprintf6(u8 *text);
void stockActionURL(u8 *action, u8 post);
void tagoutprintf3(u8 *text);
void input_type_clear(void);
void get_tag_in_parameter(u8 **cur, char *buf, s32 size);
s32 get_numeric_parameter2(char *str);
void Disp_Send_PullDown(u8 *text);
void *memset(void *dst, s32 c, u32 n);
void Disp_Start_PullDown(void);
void Disp_End_PullDown(void);

/* </FORM>: as <DL>, but in a table only when the innermost part open is a cell. */
// src: MH1 0x005FE260
s32 tagAct_065(u8 **cur, u8 *text) {
    u8 depth;
    u8 kind;

    tagoutprintf6(text);
    depth = gHtml->tableDepth;
    if (depth != 0) {
        kind = gHtml->cells[gHtml->cellStack[depth]].kind;
        if (kind == HTML_CELL_TH || kind == HTML_CELL_TD) {
            if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
                tagoutprintf4(text);
            }
        }
    } else if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
        tagoutprintf4(text);
    }
    return 0;
}

/* <FORM ...>'s ">": on the drawing pass outside a frame, starts the form. */
// src: MH1 0x005FED80
s32 tagAct_132(u8 **cur, u8 *text) {
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockActionURL((u8 *)gHtml->form.action, gHtml->form.post);
    }
    return 0;
}

/* <INPUT ...>: ends the text before it and clears the attributes. */
// src: MH1 0x005FE1D0 (the same code as tagAct_046, other symbols)
s32 tagAct_034(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    input_type_clear();
    return 0;
}

/* <INPUT SIZE=...>: 16 characters when it is 0. */
// src: MH1 0x005FEEB0
s32 tagAct_144(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    gHtml->input.size = get_numeric_parameter2(buf);
    if (gHtml->input.size == 0) {
        gHtml->input.size = 16;
    }
    return 0;
}

/* <INPUT MAXLENGTH=n>: 256 when it is missing, 0 or more than that. */
/* match: n is cut to 16 bits again before the comparison. */
// src: MH1 0x005FEF00
s32 tagAct_145(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];
    u16 *maxLength;
    u16 n;

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->input.maxLength = get_numeric_parameter2(value);
    maxLength = &gHtml->input.maxLength;
    n = gHtml->input.maxLength;
    if (n != 0) {
        if ((n & 0xFFFF) > 0x100) {
            *maxLength = 0x100;
        }
    } else {
        *maxLength = 0x100;
    }
    return 0;
}

/* Ends the <OPTION> that is open, if any: its text becomes an entry of the list. */
// src: MH1 0x005FF0A0
void Option_tag_close_check(u8 *text) {
    if (gHtml->select.inOption != 0) {
        Disp_Send_PullDown(text);
        gHtml->select.inOption = 0;
    }
}

/* <OPTION>: ends the one before it and opens one without a value. */
// src: MH1 0x005FF0E0
s32 tagAct_163(u8 **cur, u8 *text) {
    Option_tag_close_check(text);
    gHtml->select.inOption = 1;
    memset(&gHtml->option, 0, sizeof(gHtml->option));
    gHtml->textLen = 0;
    *text = 0;
    return 0;
}

/* <OPTION ...>: ends the one before it, opens one and clears the attributes. */
// src: MH1 0x005FF140
s32 tagAct_162(u8 **cur, u8 *text) {
    Option_tag_close_check(text);
    gHtml->select.inOption = 1;
    memset(&gHtml->option, 0, sizeof(gHtml->option));
    return 0;
}

/* <OPTION SELECTED> */
// src: MH2 0x007464E0
s32 Html_AttrOptionSelected(u8 **cur, u8 *text) {
    gHtml->option.selected = 1;
    return 0;
}

/* </OPTION>: its text becomes an entry of the list. */
// src: MH1 0x005FF1D0
s32 tagAct_202(u8 **cur, u8 *text) {
    Disp_Send_PullDown(text);
    gHtml->select.inOption = 0;
    return 0;
}

/* <SELECT>: ends the text before it and starts a list without a name. */
// src: MH1 0x005FF630
s32 tagAct_203(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    memset(&gHtml->select, 0, sizeof(gHtml->select));
    Disp_Start_PullDown();
    return 0;
}

/* <SELECT ...>: ends the text before it and clears the attributes. */
// src: MH1 0x005FF670
s32 tagAct_037(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    memset(&gHtml->select, 0, sizeof(gHtml->select));
    return 0;
}

/* Opens the drop-down list. */
s32 tagAct_200(void) {
    Disp_Start_PullDown();
    return 0;
}

/* </SELECT>: ends the last option and the list. */
// src: MH1 0x005FF700
s32 tagAct_201(u8 **cur, u8 *text) {
    Option_tag_close_check(text);
    Disp_End_PullDown();
    gHtml->textLen = 0;
    *text = 0;
    return 0;
}

/* Clears <INPUT>'s attributes: 256 characters at the most, 30 by 30 dots. */
// src: MH1 0x00604990
void input_type_clear(void) {
    memset(&gHtml->input, 0, sizeof(gHtml->input));
    gHtml->input.maxLength = 256;
    gHtml->input.width = gHtml->input.height = 30;
}
