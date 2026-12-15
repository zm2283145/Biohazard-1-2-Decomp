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
void set_MAX_Y_SIZE(HtmlPen *pen);
void tag_button_x_over_check_t(u16 *xPtr, u16 *yPtr, u16 w, HtmlLine **linePtr);
u16 get_center_data(HtmlLine *line);
void Disp_Text(HtmlLine *line);
void tagoutprintf3_t(u8 *text);
void tagprintf(u8 *text, HtmlLine **line);
void tagoutprintf4_t(u8 *text);
void tagoutprintf_cr(HtmlLine **line);
void tagoutprintf6_t(u8 *text);
void set_align_data(HtmlCell *cell);
void Disp_Text_t(HtmlLine *line);
void tagprintf_t(u8 *text, HtmlLine **line);

/* The widths of a full and a half-width character at the current font size, bold or not. */
// src: MH1 0x00601860
void DispFontSize(u8 bold) {
    gHtml->charW = BFontSizeN[bold][gHtml->fontSize[gHtml->fontDepth]];
    gHtml->halfW = BFontSizeH[bold][gHtml->fontSize[gHtml->fontDepth]];
}

/* Goes to the next line; the page stays on the last of its 1000. */
// src: MH1 0x00602B90
void ck_line_no_add(void) {
    u16 line;

    line = gHtml->lineNo;
    gHtml->lineNo = line + 1;
    if (line >= HTML_LINES - 1) {
        gHtml->lineNo = HTML_LINES - 1;
    }
}

/* The same, moving *linePtr with it. */
// src: MH1 0x00602BC0
void ck_line_no_add2(HtmlLine **linePtr) {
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
   plus x. */
// src: MH1 0x00602E70
u16 tagprintf_cr2(HtmlLine **linePtr, u16 x) {
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        (*linePtr)->w = gHtml->pen.left + x;
    }
    gHtml->lineLen = 0;
    pos_cr(&gHtml->pen, linePtr);
    ck_line_no_add2(linePtr);
    set_MAX_Y_SIZE(&gHtml->pen);
    return gHtml->pen.runX + (gHtml->indent + gHtml->pen.left);
}

/* Before something w dots wide at (*xPtr, *yPtr): in a table, the cell's own version decides; on the drawing pass,
   moves *xPtr by the line's left edge and centring; else wraps when it would pass the page's width. */
// src: MH1 0x00602F20
void tag_button_x_over_check(u16 *xPtr, u16 *yPtr, u16 w, HtmlLine **linePtr) {
    s32 end;
    u16 x;

    if (gHtml->tableDepth != 0) {
        tag_button_x_over_check_t(xPtr, yPtr, w, linePtr);
        return;
    }
    x = *xPtr;
    end = (u16)(x + w);
    if (gHtml->measure == HTML_PASS_DRAW) {
        *xPtr += (u16)(gHtml->pen.left + get_center_data(*linePtr));
        return;
    }
    if (gHtml->pen.runX != 0 && gHtml->width < (u16)end) {
        *xPtr = tagprintf_cr2(linePtr, x);
        *yPtr = gHtml->pen.h + gHtml->pen.runY;
    }
}

/* Breaks the line of text on the page: lays out the buffer and goes to the next line. */
// src: MH1 0x006040C0
void tagprintf_cr(HtmlLine **line) {
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        (*line)->w = gHtml->pen.x;
    }
    gHtml->pen.runW = gHtml->pen.x - gHtml->pen.runX;
    gHtml->line[gHtml->lineLen] = 0;
    Disp_Text(*line);
    gHtml->lineLen = 0;
    pos_cr(&gHtml->pen, line);
    ck_line_no_add2(line);
    set_MAX_Y_SIZE(&gHtml->pen);
}

/* Adds the two-byte character at *src to the line; leaves *src at its second byte. */
// src: MH1 0x00604180
void set_2byte_lineBuf(u8 **src, HtmlPen *pen) {
    gHtml->line[gHtml->lineLen] = **src;
    gHtml->lineLen++;
    *src += 1;
    gHtml->line[gHtml->lineLen] = **src;
    gHtml->lineLen++;
    pen->x += gHtml->charW;
}

/* Adds a space for &nbsp; to the line and moves the pen by a half-width character. */
// src: MH1 0x00604200
void set_1byte_lineBuf_nbsp(u8 **src, HtmlPen *pen) {
    gHtml->line[gHtml->lineLen] = ' ';
    gHtml->lineLen++;
    pen->x += gHtml->halfW;
}

/* Adds the one-byte character at *src to the line, a tab as a space. */
// src: MH1 0x00604240
void set_1byte_lineBuf(u8 **src, HtmlPen *pen) {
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

/* Places the text collected for the line, if there is any, and starts the next run where it ends. */
// src: MH1 0x00604520
void lineBuf_print(HtmlLine *line) {
    if (gHtml->lineLen != 0) {
        gHtml->pen.runW = gHtml->pen.x - gHtml->pen.runX;
        gHtml->line[gHtml->lineLen] = 0;
        Disp_Text(line);
        gHtml->pen.runX = gHtml->pen.x;
        gHtml->lineLen = 0;
        gHtml->paragraph = 0;
    }
}

/* Lays out the waiting text; what follows goes on from its end. */
// src: MH1 0x00604790
// src: MH1-SYM lobby 0x00604790
void tagoutprintf3(u8 *text) {
    HtmlLine *line;

    if (gHtml->tableDepth != 0) {
        tagoutprintf3_t(text);
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    tagprintf(text, &line);
    lineBuf_print(line);
    gHtml->pen.runX = gHtml->pen.x;
    gHtml->pen.runY = gHtml->pen.y;
    set_MAX_Y_SIZE(&gHtml->pen);
    gHtml->textLen = 0;
    *text = 0;
}

/* Lays out the waiting text and ends the line. */
// src: MH1 0x00604850
// src: MH1-SYM lobby 0x00604850
void tagoutprintf4(u8 *text) {
    HtmlLine *line;

    if (gHtml->tableDepth != 0) {
        tagoutprintf4_t(text);
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    tagprintf(text, &line);
    lineBuf_print(line);
    tagoutprintf_cr(&line);
    set_MAX_Y_SIZE(&gHtml->pen);
    gHtml->textLen = 0;
    *text = 0;
}

/* Lays out the waiting text and ends the line unless it is empty. */
// src: MH1 0x006048E0
void tagoutprintf6(u8 *text) {
    HtmlLine *line;

    if (gHtml->tableDepth != 0) {
        tagoutprintf6_t(text);
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    tagprintf(text, &line);
    lineBuf_print(line);
    if (gHtml->pen.runX != 0) {
        tagoutprintf_cr(&line);
    }
    set_MAX_Y_SIZE(&gHtml->pen);
    gHtml->textLen = 0;
    *text = 0;
}

/* As tagprintf_cr2, with the pen and the indent of the table cell. */
// src: MH1 0x00608C10
u16 tagprintf_t_cr2(HtmlCell *cell, HtmlLine **linePtr, u16 x) {
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        (*linePtr)->w = gHtml->cellPen.left + x;
    }
    gHtml->lineLen = 0;
    pos_cr(&gHtml->cellPen, linePtr);
    ck_line_no_add2(linePtr);
    set_MAX_Y_SIZE(&gHtml->cellPen);
    set_align_data(cell);
    return gHtml->cellPen.runX + (cell->indent + gHtml->cellPen.left);
}

/* As lineBuf_print, with the pen of the table cell. */
// src: MH1 0x00609300
void lineBuf_print_t(HtmlLine *line) {
    if (gHtml->lineLen != 0) {
        gHtml->pen.runW = gHtml->cellPen.x - gHtml->cellPen.runX;
        gHtml->line[gHtml->lineLen] = 0;
        Disp_Text_t(line);
        gHtml->cellPen.runX = gHtml->cellPen.x;
        gHtml->lineLen = 0;
        gHtml->paragraph = 0;
    }
}

/* Ends the line in a table cell; an empty one is as high as a character. */
// src: MH1 0x00609390
void tagoutprintf_cr_t(HtmlLine **line) {
    HtmlCell *cell = &gHtml->cells[gHtml->curCell];

    if (gHtml->measure == HTML_PASS_LAYOUT) {
        (*line)->w = gHtml->cellPen.x;
        if ((*line)->h == 0) {
            (*line)->h = gHtml->charW;
        }
    }
    gHtml->cellPenX = 0;
    pos_cr(&gHtml->cellPen, line);
    ck_line_no_add2(line);
    set_MAX_Y_SIZE(&gHtml->cellPen);
    set_align_data(cell);
}

/* tagoutprintf3 in a table cell: also keeps the height of the cell's text. */
// src: MH1 0x00609460
void tagoutprintf3_t(u8 *text) {
    HtmlLine *line;

    line = &gHtml->lines[gHtml->lineNo];
    tagprintf_t(text, &line);
    lineBuf_print_t(line);
    gHtml->cellPen.runX = gHtml->cellPen.x;
    gHtml->cellPen.runY = gHtml->cellPen.y;
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        gHtml->cells[gHtml->curCell].textH = gHtml->cellPen.y;
    }
    set_MAX_Y_SIZE(&gHtml->cellPen);
    gHtml->textLen = 0;
    *text = 0;
}

/* tagoutprintf4 in a table cell. */
// src: MH1 0x00609550
void tagoutprintf4_t(u8 *text) {
    HtmlLine *line;
    HtmlCell *cell;

    line = &gHtml->lines[gHtml->lineNo];
    cell = &gHtml->cells[gHtml->curCell];
    tagprintf_t(text, &line);
    lineBuf_print_t(line);
    tagoutprintf_cr_t(&line);
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        gHtml->cells[gHtml->curCell].textH = gHtml->cellPen.y;
    }
    set_MAX_Y_SIZE(&gHtml->cellPen);
    set_align_data(cell);
    gHtml->textLen = 0;
    *text = 0;
}

/* tagoutprintf6 in a table cell. */
// src: MH1 0x00609640
void tagoutprintf6_t(u8 *text) {
    HtmlLine *line;
    HtmlCell *cell;

    line = &gHtml->lines[gHtml->lineNo];
    cell = &gHtml->cells[gHtml->curCell];
    tagprintf_t(text, &line);
    lineBuf_print_t(line);
    if (gHtml->cellPen.runX != 0) {
        tagoutprintf_cr_t(&line);
    }
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        gHtml->cells[gHtml->curCell].textH = gHtml->cellPen.y;
    }
    set_MAX_Y_SIZE(&gHtml->cellPen);
    set_align_data(cell);
    gHtml->textLen = 0;
    *text = 0;
}
