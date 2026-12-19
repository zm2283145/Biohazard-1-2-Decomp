/* BOTH GAMES | online > lobby > web pages > page layout > line_of_text.c */
/* NETWK.BIN: the line of text being collected: adding characters, wrapping, and putting the line on the page or in
   a table cell.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_aw.c, src/lobby/f/lb_ax.c, src/lobby/f/lb_z131.c, src/lobby/f/lb_z132.c,
   src/lobby/f/lb_z130.c, src/lobby/f/lb_z91.c, src/lobby/f/lb_z92.c, src/lobby/f/lb_z93.c, src/lobby/f/lb_z99.c,
   src/lobby/f/lb_dr2.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define gHtml D_0023C0A8

#include "capcom/html.h"
#include "capcom/common_9.h"

extern u8 BFontSizeN[][8];           /* [bold][font size]: the width of a full-width character */
extern u8 BFontSizeH[][8];           /* and of a half-width one */
void pos_cr(HtmlPen *pen, HtmlLine **linePtr);
void lower_page_bottom(HtmlPen *pen);
void tag_button_x_over_check_t(u16 *xPtr, u16 *yPtr, u16 w, HtmlLine **linePtr);
u16 get_centre_offset(HtmlLine *line);
void Disp_Text(HtmlLine *line);
void lay_out_text_in_cell(u8 *text);
void tagprintf(u8 *text, HtmlLine **line);
void lay_out_text_and_end_cell_line(u8 *text);
void tagoutprintf_cr(HtmlLine **line);
void lay_out_text_and_end_nonempty_cell_line(u8 *text);
void set_align_data(HtmlCell *cell);
void Disp_Text_t(HtmlLine *line);
void tagprintf_t(u8 *text, HtmlLine **line);

/* The widths of a full and a half-width character at the current font size, bold or not.
   Both games. */
// src: MH1 0x00601860
void set_font_widths(u8 bold) {
    gHtml->charW = BFontSizeN[bold][gHtml->fontSize[gHtml->fontDepth]];
    gHtml->halfW = BFontSizeH[bold][gHtml->fontSize[gHtml->fontDepth]];
}

/* Goes to the next line; the page stays on the last of its 1000.
   Both games. */
// src: MH1 0x00602B90
void next_line(void) {
    u16 line;

    line = gHtml->lineNo;
    gHtml->lineNo = line + 1;
    if (line >= HTML_LINES - 1) {
        gHtml->lineNo = HTML_LINES - 1;
    }
}

/* The same, moving *linePtr with it.
   Both games. */
// src: MH1 0x00602BC0
void next_line_at(HtmlLine **linePtr) {
    u16 line;

    line = gHtml->lineNo;
    gHtml->lineNo = line + 1;
    if (line >= HTML_LINES - 1) {
        gHtml->lineNo = HTML_LINES - 1;
        return;
    }
    (*linePtr)++;
}

/* Wraps to the next line and returns the x it starts at; the second pass keeps the finished line's width, its left edge
   plus x.
   Both games. */
// src: MH1 0x00602E70
u16 wrap_to_next_line(HtmlLine **linePtr, u16 x) {
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        (*linePtr)->w = gHtml->pen.left + x;
    }
    gHtml->lineLen = 0;
    pos_cr(&gHtml->pen, linePtr);
    next_line_at(linePtr);
    lower_page_bottom(&gHtml->pen);
    return gHtml->pen.runX + (gHtml->indent + gHtml->pen.left);
}

/* Before something w dots wide at (*xPtr, *yPtr): in a table, the cell's own version decides; on the drawing pass,
   moves *xPtr by the line's left edge and centring; else wraps when it would pass the page's width.
   Both games. */
// src: MH1 0x00602F20
void wrap_before_item(u16 *xPtr, u16 *yPtr, u16 w, HtmlLine **linePtr) {
    s32 end;
    u16 x;

    if (gHtml->tableDepth != 0) {
        tag_button_x_over_check_t(xPtr, yPtr, w, linePtr);
        return;
    }
    x = *xPtr;
    end = (u16)(x + w);
    if (gHtml->measure == HTML_PASS_DRAW) {
        *xPtr += (u16)(gHtml->pen.left + get_centre_offset(*linePtr));
        return;
    }
    if (gHtml->pen.runX != 0 && gHtml->width < (u16)end) {
        *xPtr = wrap_to_next_line(linePtr, x);
        *yPtr = gHtml->pen.h + gHtml->pen.runY;
    }
}

/* Breaks the line of text on the page: lays out the buffer and goes to the next line.
   Both games. */
// src: MH1 0x006040C0
void break_text_line(HtmlLine **line) {
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        (*line)->w = gHtml->pen.x;
    }
    gHtml->pen.runW = gHtml->pen.x - gHtml->pen.runX;
    gHtml->line[gHtml->lineLen] = 0;
    Disp_Text(*line);
    gHtml->lineLen = 0;
    pos_cr(&gHtml->pen, line);
    next_line_at(line);
    lower_page_bottom(&gHtml->pen);
}

/* Adds the two-byte character at *src to the line; leaves *src at its second byte.
   Both games. */
// src: MH1 0x00604180
void add_two_byte_char(u8 **src, HtmlPen *pen) {
    gHtml->line[gHtml->lineLen] = **src;
    gHtml->lineLen++;
    *src += 1;
    gHtml->line[gHtml->lineLen] = **src;
    gHtml->lineLen++;
    pen->x += gHtml->charW;
}

/* Adds a space for &nbsp; to the line and moves the pen by a half-width character.
   Both games. */
// src: MH1 0x00604200
void add_nbsp_char(u8 **src, HtmlPen *pen) {
    gHtml->line[gHtml->lineLen] = ' ';
    gHtml->lineLen++;
    pen->x += gHtml->halfW;
}

/* Adds the one-byte character at *src to the line, a tab as a space.
   Both games. */
// src: MH1 0x00604240
void add_one_byte_char(u8 **src, HtmlPen *pen) {
    u8 c;

    c = **src;
    if (c != '\t') {
        gHtml->line[gHtml->lineLen] = c;
    } else {
        gHtml->line[gHtml->lineLen] = ' ';
    }
    gHtml->lineLen++;
    pen->x += gHtml->halfW;
}

/* Places the text collected for the line, if there is any, and starts the next run where it ends.
   Both games. */
// src: MH1 0x00604520
void place_line_text(HtmlLine *line) {
    if (gHtml->lineLen != 0) {
        gHtml->pen.runW = gHtml->pen.x - gHtml->pen.runX;
        gHtml->line[gHtml->lineLen] = 0;
        Disp_Text(line);
        gHtml->pen.runX = gHtml->pen.x;
        gHtml->lineLen = 0;
        gHtml->paragraph = 0;
    }
}

/* Lays out the waiting text; what follows goes on from its end.
   Both games. */
// src: MH1 0x00604790
// src: MH1-SYM lobby 0x00604790
void lay_out_text(u8 *text) {
    HtmlLine *line;

    if (gHtml->tableDepth != 0) {
        lay_out_text_in_cell(text);
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    tagprintf(text, &line);
    place_line_text(line);
    gHtml->pen.runX = gHtml->pen.x;
    gHtml->pen.runY = gHtml->pen.y;
    lower_page_bottom(&gHtml->pen);
    gHtml->textLen = 0;
    *text = 0;
}

/* Lays out the waiting text and ends the line.
   Both games. */
// src: MH1 0x00604850
// src: MH1-SYM lobby 0x00604850
void lay_out_text_and_end_line(u8 *text) {
    HtmlLine *line;

    if (gHtml->tableDepth != 0) {
        lay_out_text_and_end_cell_line(text);
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    tagprintf(text, &line);
    place_line_text(line);
    tagoutprintf_cr(&line);
    lower_page_bottom(&gHtml->pen);
    gHtml->textLen = 0;
    *text = 0;
}

/* Lays out the waiting text and ends the line unless it is empty.
   Both games. */
// src: MH1 0x006048E0
void lay_out_text_and_end_nonempty_line(u8 *text) {
    HtmlLine *line;

    if (gHtml->tableDepth != 0) {
        lay_out_text_and_end_nonempty_cell_line(text);
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    tagprintf(text, &line);
    place_line_text(line);
    if (gHtml->pen.runX != 0) {
        tagoutprintf_cr(&line);
    }
    lower_page_bottom(&gHtml->pen);
    gHtml->textLen = 0;
    *text = 0;
}

/* As wrap_to_next_line, with the pen and the indent of the table cell.
   Both games. */
// src: MH1 0x00608C10
u16 wrap_to_next_line_in_cell(HtmlCell *cell, HtmlLine **linePtr, u16 x) {
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        (*linePtr)->w = gHtml->cellPen.left + x;
    }
    gHtml->lineLen = 0;
    pos_cr(&gHtml->cellPen, linePtr);
    next_line_at(linePtr);
    lower_page_bottom(&gHtml->cellPen);
    set_align_data(cell);
    return gHtml->cellPen.runX + (cell->indent + gHtml->cellPen.left);
}

/* As place_line_text, with the pen of the table cell.
   Both games. */
// src: MH1 0x00609300
void place_line_text_in_cell(HtmlLine *line) {
    if (gHtml->lineLen != 0) {
        gHtml->pen.runW = gHtml->cellPen.x - gHtml->cellPen.runX;
        gHtml->line[gHtml->lineLen] = 0;
        Disp_Text_t(line);
        gHtml->cellPen.runX = gHtml->cellPen.x;
        gHtml->lineLen = 0;
        gHtml->paragraph = 0;
    }
}

/* Ends the line in a table cell; an empty one is as high as a character.
   Both games. */
// src: MH1 0x00609390
void end_line_in_cell(HtmlLine **line) {
    HtmlCell *cell = &gHtml->cells[gHtml->curCell];

    if (gHtml->measure == HTML_PASS_LAYOUT) {
        (*line)->w = gHtml->cellPen.x;
        if ((*line)->h == 0) {
            (*line)->h = gHtml->charW;
        }
    }
    gHtml->cellPenX = 0;
    pos_cr(&gHtml->cellPen, line);
    next_line_at(line);
    lower_page_bottom(&gHtml->cellPen);
    set_align_data(cell);
}

/* lay_out_text in a table cell: also keeps the height of the cell's text.
   Both games. */
// src: MH1 0x00609460
void lay_out_text_in_cell(u8 *text) {
    HtmlLine *line;

    line = &gHtml->lines[gHtml->lineNo];
    tagprintf_t(text, &line);
    place_line_text_in_cell(line);
    gHtml->cellPen.runX = gHtml->cellPen.x;
    gHtml->cellPen.runY = gHtml->cellPen.y;
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        gHtml->cells[gHtml->curCell].textH = gHtml->cellPen.y;
    }
    lower_page_bottom(&gHtml->cellPen);
    gHtml->textLen = 0;
    *text = 0;
}

/* lay_out_text_and_end_line in a table cell.
   Both games. */
// src: MH1 0x00609550
void lay_out_text_and_end_cell_line(u8 *text) {
    HtmlLine *line;
    HtmlCell *cell;

    line = &gHtml->lines[gHtml->lineNo];
    cell = &gHtml->cells[gHtml->curCell];
    tagprintf_t(text, &line);
    place_line_text_in_cell(line);
    end_line_in_cell(&line);
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        gHtml->cells[gHtml->curCell].textH = gHtml->cellPen.y;
    }
    lower_page_bottom(&gHtml->cellPen);
    set_align_data(cell);
    gHtml->textLen = 0;
    *text = 0;
}

/* lay_out_text_and_end_nonempty_line in a table cell.
   Both games. */
// src: MH1 0x00609640
void lay_out_text_and_end_nonempty_cell_line(u8 *text) {
    HtmlLine *line;
    HtmlCell *cell;

    line = &gHtml->lines[gHtml->lineNo];
    cell = &gHtml->cells[gHtml->curCell];
    tagprintf_t(text, &line);
    place_line_text_in_cell(line);
    if (gHtml->cellPen.runX != 0) {
        end_line_in_cell(&line);
    }
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        gHtml->cells[gHtml->curCell].textH = gHtml->cellPen.y;
    }
    lower_page_bottom(&gHtml->cellPen);
    set_align_data(cell);
    gHtml->textLen = 0;
    *text = 0;
}
