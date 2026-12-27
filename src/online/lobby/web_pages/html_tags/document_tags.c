/* BOTH GAMES | online > lobby > web pages > html tags > document_tags.c */
/* NETWK.BIN: the tags of the document itself: <HTML>, <HEAD>, <TITLE>, <BASE>, <META> and <BODY>.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z67.c, src/lobby/f/lb_z71.c, src/lobby/f/lb_z37.c, src/lobby/f/lb_s08.c,
   src/lobby/f/lb_z122.c, src/lobby/f/lb_z115.c, src/lobby/f/lb_s17.c, src/lobby/f/lb_z125.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_text_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "document_tags_decls.h"

char *strcpy(char *dst, const char *src);
s32 tagAct_120(u8 **cur, u8 *text);
void apply_body_settings(void);
void stockBgImage(char *name);

char lit_458_006677A8[16] = "#0000FF\0"
                            "RECT";

/* tagAct_000: web page, handle HTML tag 000.
   <!--, <HTML ...>, <MAP ...> and ends that do nothing.
   File 1 JP/US only.
   File 1 only. */
// src: MH2 0x00744E80
s32 tagAct_000(u8 **cur, u8 *text) {
    return 0;
}

/* <HTML>, and the ">" of <HTML ...>: starts the page at the top left with black text and blue links.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FDC70
s32 start_html_tag(u8 **cur, u8 *text) {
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

/* tagAct_040: web page, handle HTML tag 040.
   </HTML>, </BODY>: puts out the text left.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FE580 (the same code as lay_out_text_for_tag, other symbols)
s32 tagAct_040(u8 **cur, u8 *text) {
    tagoutprintf4(text);
    return 0;
}

/* <HEAD>, </HEAD>, <TITLE>, <BASE>, <BODY ...>, and the ends of <SCRIPT>, <STYLE>, <DIV ...> and <OPTION ...>: drops
   the text read so far.
   File 1 JP/US + File 2 only.
   Both games. */
s32 discard_text_read(u8 **cur, u8 *text) {
    gHtml->textLen = 0;
    *text = 0;
    return 0;
}

/* tagAct_210: web page, handle HTML tag 210.
   </TITLE>
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FE580 (the same code as lay_out_text_for_tag, other symbols)
s32 tagAct_210(u8 **cur, u8 *text) {
    Disp_Title(text);
    return 0;
}

/* <BASE HREF=...>: on the drawing pass outside a frame, the address the page's links start from.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FDDC0
s32 read_base_href_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockBaseURL(buf);
    }
    return 0;
}

/* tagAct_125: web page, handle HTML tag 125.
   <BODY>: drops the text read so far and applies the default colours.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FEBB0
s32 tagAct_125(u8 **cur, u8 *text) {
    gHtml->textLen = 0;
    *text = 0;
    tagAct_120(cur, text);
    return 0;
}

/* tagAct_120: web page, handle HTML tag 120.
   <BODY ...>'s ">": applies the attributes read.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FECA0
s32 tagAct_120(u8 **cur, u8 *text) {
    apply_body_settings();
    return 0;
}

/* <META CONTENT=...> of a refresh: the seconds to wait.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FF7C0
s32 read_meta_content_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    if (gHtml->meta.refresh != 0) {
        get_tag_in_parameter3(cur, buf, HTML_ATTR_MAX);
        gHtml->meta.seconds = get_numeric_parameter2(buf);
    }
    return 0;
}

/* tagAct_304: web page, handle HTML tag 304.
   <META URL=...> of a refresh
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FF800
s32 tagAct_304(u8 **cur, u8 *text) {
    if (gHtml->meta.refresh != 0) {
        get_tag_in_parameter(cur, gHtml->meta.url, HTML_ATTR_MAX);
    }
    return 0;
}

/* <META ...>'s ">": asks for a refresh outside a frame, on the drawing pass, or on any pass when it waits 0 seconds.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005FF830
s32 finish_meta_tag(u8 **cur, u8 *text) {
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
   background.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00604BD0
void apply_body_settings(void) {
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

/* tagAct_121: web page, handle HTML tag 121.
   <BODY BGCOLOR=...>: keeps the page's background colour as text for the colours applied at the tag's end.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_121(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->bgColor, sizeof(gHtml->bgColor));
    return 0;
}

/* tagAct_122: web page, handle HTML tag 122.
   <BODY BACKGROUND=...>: keeps the name of the page's background picture.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_122(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->background, sizeof(gHtml->background));
    return 0;
}

/* tagAct_123: web page, handle HTML tag 123.
   <BODY TEXT=...>: keeps the colour of the page's text as text.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_123(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->textColor, sizeof(gHtml->textColor));
    return 0;
}

/* tagAct_124: web page, handle HTML tag 124.
   <BODY LINK=...>: keeps the colour of the page's links as text.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_124(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->linkColor, sizeof(gHtml->linkColor));
    return 0;
}

/* tagAct_300: web page, handle HTML tag 300.
   <META ...>: clears the refresh settings before its attributes are read.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_300(void) {
    memset(&gHtml->meta, 0, sizeof(gHtml->meta));
    return 0;
}

/* <META HTTP-EQUIV=...>: marks the tag as a page refresh when the value starts with REFRESH.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_meta_http_equiv_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter2(cur, value, HTML_ATTR_MAX);
    if (strncmp(value, &gHtmlRefreshWord, 7) == 0) {
        gHtml->meta.refresh = 1;
    }
    return 0;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

char gHtmlRefreshWord[] = "REFRESH";
