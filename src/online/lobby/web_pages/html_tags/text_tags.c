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
#include "html_tag_handlers.h"

extern u8 gHeadingSizes[8];                /* the font size of each heading */
extern char lit_155_006676E0[];      /* ">" */
u8 *strstr(const void *s, const void *sub);
void font_data_clear(void);
void font_data_set(void);
extern char lit_1389_006677C0[];     /* "3" */
char *strcpy(char *dst, const char *src);

/* <B>, <STRONG>: bold text from here, in the open cell or on the page.
   Both games. */
// src: MH1 0x005FDE10
s32 start_bold_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].bold = 1;
    } else {
        gHtml->bold = 1;
    }
    set_font_widths(1);
    return 0;
}

/* </B>, </STRONG>
   Both games. */
// src: MH2 0x007450D0
s32 Html_TagEndB(u8 **cur, u8 *text) {
    u16 i;

    lay_out_text(text);
    if (gHtml->tableDepth != 0) {
        i = gHtml->curCell;
        if (gHtml->cells[i].kind == HTML_CELL_TH) {
            return 0;
        }
        gHtml->cells[i].bold = 0;
    } else {
        gHtml->bold = 0;
    }
    set_font_widths(0);
    return 0;
}

/* <H1> to <H6>: the font size of the heading's digit, which is just before *cur; goes on after the tag's ">".
   Both games. */
// src: MH1 0x005FE140
s32 start_heading_tag(u8 **cur, u8 *text) {
    font_data_clear();
    gHtml->fontAttr.size[0] = gHeadingSizes[(u8)((*cur)[-1] - '0')] + '0';
    gHtml->fontAttr.size[1] = 0;
    *cur = strstr(*cur, lit_155_006676E0) + 1;
    lay_out_text_and_end_line(text);
    font_data_set();
    return 0;
}

/* <FONT>: back to the normal font size, 3.
   Both games. */
// src: MH1 0x005FF510
s32 start_font_tag(u8 **cur, u8 *text) {
    font_data_clear();
    strcpy(gHtml->fontAttr.size, lit_1389_006677C0);
    font_data_set();
    return 0;
}

/* <FONT ...>
   Both games. */
// src: MH2 0x007468A0
// src: MH1 0x005FF550
s32 start_font_with_attributes_tag(u8 **cur, u8 *text) {
    font_data_clear();
    lay_out_text(text);
    return 0;
}

/* <FONT ...>'s ">": uses the colour and size read.
   Both games. */
// src: MH1 0x005FF5E0
s32 finish_font_tag(u8 **cur, u8 *text) {
    font_data_set();
    return 0;
}

/* </FONT>, </SMALL>, </BIG>
   Both games. */
// src: MH2 0x00746950
// src: MH1-SYM lobby 0x005FF600
s32 end_font_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    Html_PopFont();
    return 0;
}

/* <SMALL>: the font one size down, 1 at the least.
   Both games. */
// src: MH1 0x005FFCB0
s32 start_small_tag(u8 **cur, u8 *text) {
    u8 size;

    font_data_clear();
    lay_out_text(text);
    size = gHtml->fontSize[gHtml->fontDepth];
    if (size > 1) {
        size--;
    }
    gHtml->fontAttr.size[0] = size + '0';
    gHtml->fontAttr.size[1] = 0;
    font_data_set();
    return 0;
}

/* <BIG>: the font one size up, 7 at the most.
   Both games. */
// src: MH1 0x005FFD20
s32 start_big_tag(u8 **cur, u8 *text) {
    u8 size;

    font_data_clear();
    lay_out_text(text);
    size = gHtml->fontSize[gHtml->fontDepth];
    if (size < HTML_FONT_SIZE_MAX) {
        size++;
    }
    gHtml->fontAttr.size[0] = size + '0';
    gHtml->fontAttr.size[1] = 0;
    font_data_set();
    return 0;
}

/* <U>: lays out the text before it and underlines what follows.
   Both games. */
s32 start_underline_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    gHtml->underline = 1;
    return 0;
}

/* </U>: lays out the text before it and stops underlining.
   Both games. */
s32 end_underline_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    gHtml->underline = 0;
    return 0;
}

/* <STRIKE>: lays out the text before it and strikes out what follows.
   Both games. */
s32 start_strike_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    gHtml->strike = 1;
    return 0;
}

/* </STRIKE>: lays out the text before it and stops striking out.
   Both games. */
s32 end_strike_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    gHtml->strike = 0;
    return 0;
}

/* </H1> to </H6>: lays out the text, ends the line and goes back to the font before the heading.
   Both games. */
s32 end_heading_tag(u8 **cur, u8 *text) {
    lay_out_text_and_end_line(text);
    Html_PopFont();
    return 0;
}

/* <FONT SIZE=...>: keeps the font size as text.
   Both games. */
s32 read_font_size_attribute(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->fontAttr.size, sizeof(gHtml->fontAttr.size));
    return 0;
}
