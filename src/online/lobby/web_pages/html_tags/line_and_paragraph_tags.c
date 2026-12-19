/* BOTH GAMES | online > lobby > web pages > html tags > line_and_paragraph_tags.c */
/* NETWK.BIN: the tags that start, indent or centre lines: <BR>, <P>, <HR>, <DL>, <DT>, <DD>, <PRE>, <CENTER> and <DIV>.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z67.c, src/lobby/f/lb_s02.c, src/lobby/f/lb_s03.c, src/lobby/f/lb_z109.c,
   src/lobby/f/lb_z75.c, src/lobby/f/lb_s11.c, src/lobby/f/lb_aq.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_table_tags.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gHtml D_0023C0A8

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"

void set_align_data(HtmlCell *cell);
void DISP_HR_LINE(s32 center);
extern HtmlKeyword tr_align_dat[4];

/* <BR>: ends the line.
   Both games. */
// src: MH1 0x005FE580 (the same code as lay_out_text_for_tag, other symbols)
s32 end_line_tag(u8 **cur, u8 *text) {
    lay_out_text_and_end_line(text);
    return 0;
}

/* <CENTER>: lays out the text so far and centres what follows, in the table cell or on the page.
   Both games. */
// src: MH1 0x005FDFE0
s32 start_center_tag(u8 **cur, u8 *text) {
    HtmlState *html;
    HtmlCell *cell;
    u8 center;
    u8 depth;

    lay_out_text_and_end_nonempty_line(text);
    html = gHtml;
    if (html->tableDepth != 0) {
        cell = &html->cells[html->curCell];
        center = cell->center;
        depth = center & 0xF;
        if (depth != 0xF) {
            depth += 1;
            cell->center = (center & 0xF0) | depth;
        }
        set_align_data(cell);
    } else {
        center = html->center;
        depth = center & 0xF;
        if (depth != 0xF) {
            depth += 1;
            html->center = (center & 0xF0) | depth;
        }
    }
    return 0;
}

/* </CENTER>: lays out the text so far and takes one <CENTER> back.
   Both games. */
// src: MH1 0x005FE0A0
s32 end_center_tag(u8 **cur, u8 *text) {
    HtmlState *html;
    HtmlCell *cell;
    u8 center;
    u8 depth;

    lay_out_text_and_end_nonempty_line(text);
    html = gHtml;
    if (html->tableDepth != 0) {
        cell = &html->cells[html->curCell];
        center = cell->center;
        depth = center & 0xF;
        if (depth != 0) {
            depth -= 1;
            cell->center = (center & 0xF0) | depth;
        }
    } else {
        center = html->center;
        depth = center & 0xF;
        if (depth != 0) {
            depth -= 1;
            html->center = (center & 0xF0) | depth;
        }
    }
    return 0;
}

/* <DL>: ends the text before it, with an empty line unless the line above is one.
   Both games. */
// src: MH1 0x005FE200
s32 start_definition_list_tag(u8 **cur, u8 *text) {
    lay_out_text_and_end_nonempty_line(text);
    if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
        lay_out_text_and_end_line(text);
    }
    return 0;
}

/* <P>: as <DL>, unless a paragraph is open; opens one.
   Both games. */
// src: MH1 0x005FE340
s32 start_paragraph_tag(u8 **cur, u8 *text) {
    lay_out_text_and_end_nonempty_line(text);
    if (gHtml->paragraph == 0) {
        if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
            lay_out_text_and_end_line(text);
        }
        gHtml->paragraph = 1;
    }
    return 0;
}

/* </P>: closes the paragraph, then as <DL>.
   Both games. */
// src: MH1 0x005FE3B0
s32 end_paragraph_tag(u8 **cur, u8 *text) {
    gHtml->paragraph = 0;
    lay_out_text_and_end_nonempty_line(text);
    if (gHtml->lines[gHtml->lineNo - 1].w != 0) {
        lay_out_text_and_end_line(text);
    }
    return 0;
}

/* </DL>: ends the text before it and the indent of <DD>.
   Both games. */
// src: MH1 0x005FE410
s32 end_definition_list_tag(u8 **cur, u8 *text) {
    lay_out_text_and_end_line(text);
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].indent = 0;
    } else {
        gHtml->indent = 0;
    }
    return 0;
}

/* <DD>: ends the text before it and indents what follows by 60 dots.
   Both games. */
// src: MH1 0x005FE480
s32 start_definition_tag(u8 **cur, u8 *text) {
    HtmlCell *cell;

    lay_out_text_and_end_line(text);
    if (gHtml->tableDepth != 0) {
        cell = &gHtml->cells[gHtml->curCell];
        set_align_data(cell);
        cell->indent = 60;
    } else {
        gHtml->indent = 60;
    }
    return 0;
}

/* <DT>: ends the indent of <DD> and the text before it.
   Both games. */
// src: MH1 0x005FE510
s32 start_term_tag(u8 **cur, u8 *text) {
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].indent = 0;
    } else {
        gHtml->indent = 0;
    }
    lay_out_text_and_end_nonempty_line(text);
    return 0;
}

/* <HR>: a rule 4 dots thick across the page.
   Both games. */
// src: MH1 0x005FF380
s32 start_rule_tag(u8 **cur, u8 *text) {
    lay_out_text_and_end_nonempty_line(text);
    gHtml->hrSize = 4;
    gHtml->hrWidth = 0;
    DISP_HR_LINE(0);
    return 0;
}

/* <HR ...>: the same thickness and width until its attributes say otherwise.
   Both games. */
// src: MH1 0x005FF3C0
s32 start_rule_with_attributes_tag(u8 **cur, u8 *text) {
    lay_out_text_and_end_nonempty_line(text);
    gHtml->hrSize = 4;
    gHtml->hrWidth = 0;
    return 0;
}

/* <HR ...>'s ">": draws the rule, centred when a WIDTH was given.
   Both games. */
// src: MH1 0x005FF400
s32 finish_rule_tag(u8 **cur, u8 *text) {
    lay_out_text_and_end_nonempty_line(text);
    if (gHtml->hrWidth != 0) {
        DISP_HR_LINE(1);
    } else {
        DISP_HR_LINE(0);
    }
    return 0;
}

/* <HR SIZE=...>: 4 dots at the least.
   Both games. */
// src: MH1 0x005FF450
s32 read_rule_size_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    gHtml->hrSize = get_numeric_parameter2(buf);
    if (gHtml->hrSize < 4) {
        gHtml->hrSize = 4;
    }
    return 0;
}

/* <HR WIDTH=...>: 2 dots at the least.
   Both games. */
// src: MH1 0x005FF4B0
s32 read_rule_width_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    gHtml->hrWidth = Html_ParseLength(buf, 0);
    if (gHtml->hrWidth < 2) {
        gHtml->hrWidth = 2;
    }
    return 0;
}

/* <PRE>
   Both games. */
// src: MH2 0x00746C30
s32 Html_TagPre(u8 **cur, u8 *text) {
    lay_out_text_and_end_line(text);
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].flags |= HTML_FLAG_PRE;
    } else {
        gHtml->flags |= HTML_FLAG_PRE;
    }
    gHtml->pre = 1;
    lay_out_text_and_end_line(text);
    return 0;
}

/* </PRE>
   Both games. */
// src: MH2 0x00746CE0
s32 Html_TagEndPre(u8 **cur, u8 *text) {
    lay_out_text_and_end_line(text);
    if (gHtml->tableDepth != 0) {
        gHtml->cells[gHtml->curCell].flags &= ~HTML_FLAG_PRE;
    } else {
        gHtml->flags &= ~HTML_FLAG_PRE;
    }
    gHtml->pre = 0;
    return 0;
}

/* <DIV>: one deeper, with no ALIGN yet; the text so far is laid out.
   Both games. */
// src: MH1 0x005FF9C0
s32 start_div_tag(u8 **cur, u8 *text) {
    gHtml->divAlign[gHtml->divDepth] = 0;
    gHtml->divDepth++;
    lay_out_text(text);
    return 0;
}

/* <DIV ALIGN=...>
   Both games. */
// src: MH2 0x00746DE0
s32 Html_AttrDivAlign(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];
    HtmlState *html;
    HtmlCell *cell;
    u8 packed;
    u8 depth;

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    html = gHtml;
    if (html->divDepth <= HTML_DIV_DEPTH_MAX) {
        html->divAlign[html->divDepth - 1] = Html_LookupKeyword(buf, tr_align_dat, sizeof(tr_align_dat));
        if (gHtml->divAlign[gHtml->divDepth - 1] == HTML_ALIGN_CENTER) {
            if (gHtml->tableDepth != 0) {
                cell = &gHtml->cells[gHtml->curCell];
                packed = cell->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != HTML_DIV_CENTER_DEPTH) {
                    depth += HTML_DIV_CENTER_STEP;
                    cell->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
                set_align_data(cell);
            } else {
                HtmlState *state = gHtml;
                packed = state->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != HTML_DIV_CENTER_DEPTH) {
                    depth += HTML_DIV_CENTER_STEP;
                    state->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
            }
        }
    }
    return 0;
}

/* </DIV>
   Both games. */
// src: MH2 0x00746F30
s32 Html_TagEndDiv(u8 **cur, u8 *text) {
    HtmlCell *cell;
    u8 packed;
    u8 depth;
    u8 divLevel;

    if (gHtml->divDepth > 0) {
        gHtml->divDepth--;
        divLevel = gHtml->divDepth;
        if (divLevel < HTML_DIV_DEPTH_MAX && gHtml->divAlign[divLevel] == HTML_ALIGN_CENTER) {
            if (gHtml->tableDepth != 0) {
                cell = &gHtml->cells[gHtml->curCell];
                packed = cell->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != 0) {
                    depth -= HTML_DIV_CENTER_STEP;
                    cell->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
            } else {
                HtmlState *html = gHtml;
                packed = html->center;
                depth = packed & HTML_DIV_CENTER_DEPTH;
                if (depth != 0) {
                    depth -= HTML_DIV_CENTER_STEP;
                    html->center = (packed & HTML_CENTER_DEPTH) | depth;
                }
            }
        }
    } else if (gHtml->tableDepth != 0) {
        cell = &gHtml->cells[gHtml->curCell];
        cell->center &= HTML_CENTER_DEPTH;
    } else {
        gHtml->center &= HTML_CENTER_DEPTH;
    }
    return 0;
}

/* </DT>, </DD>, <SCRIPT> and <STYLE>: lays out the text read so far, without ending the line.
   Both games. */
s32 lay_out_text_for_tag(u8 **cur, u8 *text) {
    lay_out_text(text);
    return 0;
}
