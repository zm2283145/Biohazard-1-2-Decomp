/* BOTH GAMES | online > lobby > web pages > html tags > document_tags.c */
/* NETWK.BIN: the tags of the document itself: <HTML>, <HEAD>, <TITLE>, <BASE>, <META> and <BODY>.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z67.c, src/lobby/f/lb_z71.c, src/lobby/f/lb_z37.c, src/lobby/f/lb_s08.c,
   src/lobby/f/lb_z122.c, src/lobby/f/lb_z115.c, src/lobby/f/lb_s17.c, src/lobby/f/lb_z125.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_text_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gHtml D_0023C0A8

#include "capcom/common_9.h"
#include "capcom/html.h"

extern char lit_457_006677A0[];      /* "#000000" */
extern char lit_458_006677A8[];      /* "#0000FF" */
char *strcpy(char *dst, const char *src);
void tagoutprintf4(u8 *text);
void Disp_Title(u8 *text);
void get_tag_in_parameter(u8 **cur, char *buf, s32 size);
void stockBaseURL(char *url);
s32 tagAct_120(u8 **cur, u8 *text);
void body_data_set(void);
void get_tag_in_parameter3(u8 **cur, char *buf, s32 size);
s32 get_numeric_parameter2(char *str);
void stockMetaRefresh(s32 secs, char *url);
s32 get_numeric_parameter5(char *str);
void DispFontSize(u8 bold);
void stockBgColor(u32 color);
void stockBgImage(char *name);

/* <!--, <HTML ...>, <MAP ...> and ends that do nothing. */
// src: MH2 0x00744E80
s32 Html_TagIgnore(u8 **cur, u8 *text) {
    return 0;
}

/* <HTML>, and the ">" of <HTML ...>: starts the page at the top left with black text and blue links. */
// src: MH1 0x005FDC70
s32 tagAct_001(u8 **cur, u8 *text) {
    gHtml->textLen = 0;
    *text = 0;
    gHtml->pen.left = 0;
    gHtml->pen.h = 0;
    gHtml->pen.x = 0;
    gHtml->pen.runX = 0;
    gHtml->pen.y = 0;
    gHtml->pen.runY = 0;
    gHtml->pen.lineUsed = 0;
    gHtml->lineLen = 0;
    strcpy(gHtml->textColor, lit_457_006677A0);
    strcpy(gHtml->linkColor, lit_458_006677A8);
    return 0;
}

/* </HTML>, </BODY>: puts out the text left. */
// src: MH1 0x005FE580 (the same code as tagAct_030, other symbols)
s32 tagAct_040(u8 **cur, u8 *text) {
    tagoutprintf4(text);
    return 0;
}

/* <HEAD>, </HEAD>, <TITLE>, <BASE>, <BODY ...>, and the ends of <SCRIPT>, <STYLE>, <DIV ...> and <OPTION ...>: drops
   the text read so far. */
s32 tagAct_002(u8 **cur, u8 *text) {
    gHtml->textLen = 0;
    *text = 0;
    return 0;
}

/* </TITLE> */
// src: MH1 0x005FE580 (the same code as tagAct_030, other symbols)
s32 tagAct_210(u8 **cur, u8 *text) {
    Disp_Title(text);
    return 0;
}

/* <BASE HREF=...>: on the drawing pass outside a frame, the address the page's links start from. */
// src: MH1 0x005FDDC0
s32 tagAct_110(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockBaseURL(buf);
    }
    return 0;
}

/* <BODY>: drops the text read so far and applies the default colours. */
// src: MH1 0x005FEBB0
s32 tagAct_125(u8 **cur, u8 *text) {
    gHtml->textLen = 0;
    *text = 0;
    tagAct_120(cur, text);
    return 0;
}

/* <BODY ...>'s ">": applies the attributes read. */
// src: MH1 0x005FECA0
s32 tagAct_120(u8 **cur, u8 *text) {
    body_data_set();
    return 0;
}

/* <META CONTENT=...> of a refresh: the seconds to wait. */
// src: MH1 0x005FF7C0
s32 tagAct_303(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    if (gHtml->meta.refresh != 0) {
        get_tag_in_parameter3(cur, buf, HTML_ATTR_MAX);
        gHtml->meta.seconds = get_numeric_parameter2(buf);
    }
    return 0;
}

/* <META URL=...> of a refresh */
// src: MH1 0x005FF800
s32 tagAct_304(u8 **cur, u8 *text) {
    if (gHtml->meta.refresh != 0) {
        get_tag_in_parameter(cur, gHtml->meta.url, HTML_ATTR_MAX);
    }
    return 0;
}

/* <META ...>'s ">": asks for a refresh outside a frame, on the drawing pass, or on any pass when it waits 0 seconds. */
// src: MH1 0x005FF830
s32 tagAct_301(u8 **cur, u8 *text) {
    if (gHtml->meta.refresh != 0 && gHtml->inFrame == 0) {
        if (gHtml->measure == HTML_PASS_DRAW) {
            stockMetaRefresh(gHtml->meta.seconds, gHtml->meta.url);
        } else if (gHtml->meta.seconds == 0) {
            stockMetaRefresh(gHtml->meta.seconds, gHtml->meta.url);
        }
    }
    return 0;
}

/* Sets the page's font size and the colours <BODY> gave; on the drawing pass outside a frame, also the page's
   background. */
// src: MH1 0x00604BD0
void body_data_set(void) {
    u8 bold;
    s32 color;

    bold = gHtml->bold;
    gHtml->fontDepth = 0;
    gHtml->fontSize[gHtml->fontDepth] = HTML_FONT_SIZE_BASE;
    color = get_numeric_parameter5(gHtml->textColor);
    if (color >= 0) {
        gHtml->fontColor[gHtml->fontDepth] = color;
    }
    color = get_numeric_parameter5(gHtml->bgColor);
    if (color >= 0) {
        gHtml->bgColorValue = color;
    }
    color = get_numeric_parameter5(gHtml->linkColor);
    if (color >= 0) {
        gHtml->linkColorValue = color;
    }
    DispFontSize(bold);
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockBgColor(gHtml->bgColorValue);
        stockBgImage(gHtml->background);
    }
}
