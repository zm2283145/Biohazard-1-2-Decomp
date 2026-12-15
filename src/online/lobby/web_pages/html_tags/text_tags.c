/* BOTH GAMES | online > lobby > web pages > html tags > text_tags.c */
/* NETWK.BIN: the tags that change how text looks: <B>, <U>, <STRIKE>, <FONT>, <BIG>, <SMALL> and <H1> to <H6>.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_s01.c, src/lobby/f/lb_z86.c, src/lobby/f/lb_z87.c, src/lobby/f/lb_dr2.c,
   src/lobby/f/lb_z129.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_text_tags.c, src/lobby/html_link_font_select_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gHtml D_0023C0A8

#include "capcom/common_9.h"
#include "capcom/html.h"

void tagoutprintf3(u8 *text);
void DispFontSize(u8 bold);
extern u8 gHeadingSizes[8];                /* the font size of each heading */
extern char lit_155_006676E0[];      /* ">" */
u8 *strstr(const void *s, const void *sub);
void tagoutprintf4(u8 *text);
void font_data_clear(void);
void font_data_set(void);
extern char lit_1389_006677C0[];     /* "3" */
char *strcpy(char *dst, const char *src);

/* <B>, <STRONG>: bold text from here, in the open cell or on the page. */
// src: MH1 0x005FDE10
s32 tagAct_bon(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].bold = 1;
    } else {
        gHtml->bold = 1;
    }
    DispFontSize(1);
    return 0;
}

/* </B>, </STRONG> */
// src: MH2 0x007450D0
s32 Html_TagEndB(u8 **cur, u8 *text) {
    u16 i;

    tagoutprintf3(text);
    if (gHtml->tableDepth != 0) {
        i = gHtml->curCell;
        if (gHtml->cells[i].kind == HTML_CELL_TH) {
            return 0;
        }
        gHtml->cells[i].bold = 0;
    } else {
        gHtml->bold = 0;
    }
    DispFontSize(0);
    return 0;
}

/* <H1> to <H6>: the font size of the heading's digit, which is just before *cur; goes on after the tag's ">". */
// src: MH1 0x005FE140
s32 tagAct_042(u8 **cur, u8 *text) {
    font_data_clear();
    gHtml->fontAttr.size[0] = gHeadingSizes[(u8)((*cur)[-1] - '0')] + '0';
    gHtml->fontAttr.size[1] = 0;
    *cur = strstr(*cur, lit_155_006676E0) + 1;
    tagoutprintf4(text);
    font_data_set();
    return 0;
}

/* <FONT>: back to the normal font size, 3. */
// src: MH1 0x005FF510
s32 tagAct_193(u8 **cur, u8 *text) {
    font_data_clear();
    strcpy(gHtml->fontAttr.size, lit_1389_006677C0);
    font_data_set();
    return 0;
}

/* <FONT ...> */
// src: MH2 0x007468A0
// src: MH1 0x005FF550
s32 tagAct_032(u8 **cur, u8 *text) {
    font_data_clear();
    tagoutprintf3(text);
    return 0;
}

/* <FONT ...>'s ">": uses the colour and size read. */
// src: MH1 0x005FF5E0
s32 tagAct_190(u8 **cur, u8 *text) {
    font_data_set();
    return 0;
}

/* </FONT>, </SMALL>, </BIG> */
// src: MH2 0x00746950
// src: MH1-SYM lobby 0x005FF600
s32 tagAct_033(u8 **cur, u8 *text) {
    tagoutprintf3(text);
    Html_PopFont();
    return 0;
}

/* <SMALL>: the font one size down, 1 at the least. */
// src: MH1 0x005FFCB0
s32 tagAct_602(u8 **cur, u8 *text) {
    u8 size;

    font_data_clear();
    tagoutprintf3(text);
    size = gHtml->fontSize[gHtml->fontDepth];
    if (size > 1) {
        size--;
    }
    gHtml->fontAttr.size[0] = size + '0';
    gHtml->fontAttr.size[1] = 0;
    font_data_set();
    return 0;
}

/* <BIG>: the font one size up, 7 at the most. */
// src: MH1 0x005FFD20
s32 tagAct_603(u8 **cur, u8 *text) {
    u8 size;

    font_data_clear();
    tagoutprintf3(text);
    size = gHtml->fontSize[gHtml->fontDepth];
    if (size < HTML_FONT_SIZE_MAX) {
        size++;
    }
    gHtml->fontAttr.size[0] = size + '0';
    gHtml->fontAttr.size[1] = 0;
    font_data_set();
    return 0;
}
