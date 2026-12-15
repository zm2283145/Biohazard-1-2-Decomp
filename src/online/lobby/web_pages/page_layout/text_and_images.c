/* BOTH GAMES | online > lobby > web pages > page layout > text_and_images.c */
/* NETWK.BIN: lays out runs of text, rules and pictures on the page, and the stack of fonts.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_text.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define gHtml D_0023C0A8
#define Layout_Anchor Set_AnchorName
#define Layout_CellAlign set_align_data
#define Layout_CenterOffset get_center_data
#define Layout_PlaceRun Disp_Text
#define Html_NoteBottom set_MAX_Y_SIZE
#define Layout_NextLine ck_line_no_add
#define Layout_Rule DISP_HR_LINE
#define Layout_Wrap tagprintf_cr2
#define Layout_AddChar set_1byte_lineBuf
#define Layout_AddNbsp set_1byte_lineBuf_nbsp
#define Layout_AddWideChar set_2byte_lineBuf
#define Layout_BreakLine tagprintf_cr
#define Layout_Text tagprintf
#define gCharClass gAttrCharClass
#define Layout_EndLine tagoutprintf_cr
#define Layout_NextLineEntry ck_line_no_add2
#define Layout_PenNewLine pos_cr
#define Layout_TextFull tagoutprintf2
#define Layout_Flush tagoutprintf3
#define Html_ClearFontAttrs font_data_clear
#define Html_ParseColor get_numeric_parameter5
#define Html_PushFont font_data_set
#define Html_SetCharWidths DispFontSize

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_math.h"
#include "capcom/browser.h"

s32 strlen(const char *s);
u16 Layout_CenterOffset(HtmlLine *line);
void Layout_NextLine(void);
void *memcpy(void *dst, const void *src, u32 n);
u8 Html_MapKeyCode(u8 *key);
s32 strcmp(const char *a, const char *b);
extern const char gHtmlMapNoSrc[1];
u16 Layout_Wrap(HtmlLine **linePtr, u16 x);
void Layout_BreakLine(HtmlLine **linePtr);
void Layout_AddWideChar(u8 **src, HtmlPen *pen);
void Layout_AddNbsp(u8 **src, HtmlPen *pen);
void Layout_AddChar(u8 **src, HtmlPen *pen);
void Layout_NextLineEntry(HtmlLine **linePtr);
void Layout_PenNewLine(HtmlPen *pen, HtmlLine **linePtr);
void Layout_TextFull(u8 *text);
void Layout_Flush(u8 *text);
void *memset(void *dst, s32 c, u32 n);
s32 Html_ParseColor(char *s);

#pragma push
#pragma optimization_level 4
/* Draws the pending run of text (gHtml->line) at (x, y) on its line, by
 * what it is (HtmlState.link): plain, struck or underlined text, or a
 * link with its target. */
// src: MH2 0x00749AA0
void Layout_DrawRun(u16 x, u16 y, HtmlLine *line) {
    u8 bold;

    if (strlen(gHtml->line) != 0 || gHtml->inFrame != 0) {
        if (gHtml->tableDepth != 0) {
            HtmlCell *cell = &gHtml->cells[gHtml->curCell];
            bold = cell->bold;
        } else {
            bold = gHtml->bold;
        }
        switch (gHtml->link) {
        case HTML_LINK_NONE:
            gHtml->anchor[0] = 0;
            if (gHtml->strike != 0) {
                Draw_StruckText(x, y + line->h - gHtml->charW, gHtml->fontColor[gHtml->fontDepth],
                              gHtml->charW, x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line,
                              (u8 *) gHtml->anchor, bold);
            } else if (gHtml->underline != 0) {
                Draw_UnderlinedText(x, y + line->h - gHtml->charW, gHtml->fontColor[gHtml->fontDepth],
                              gHtml->charW, x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line,
                              (u8 *) gHtml->anchor, bold);
            } else {
                Draw_Text(x, y + line->h - gHtml->charW, gHtml->fontColor[gHtml->fontDepth],
                              gHtml->charW, x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, bold);
            }
            break;
        case HTML_LINK_LOCAL:
            if (gHtml->strike != 0) {
                Draw_StruckText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->anchor, bold);
            } else if (gHtml->underline != 0) {
                Draw_UnderlinedText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->anchor, bold);
            } else {
                Draw_LinkText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->anchor, bold);
            }
            break;
        case HTML_LINK_URL:
            if (gHtml->strike != 0) {
                Draw_StruckText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->href, bold);
            } else if (gHtml->underline != 0) {
                Draw_UnderlinedText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->href, bold);
            } else {
                Draw_LinkText(x, y + line->h - gHtml->charW, gHtml->linkColorValue, gHtml->charW,
                              x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, (u8 *) gHtml->href, bold);
            }
            break;
        case HTML_LINK_NAME:
            Draw_Text(x, y + line->h - gHtml->charW, gHtml->fontColor[gHtml->fontDepth],
                          gHtml->charW, x + gHtml->pen.runW, y + line->h, (u8 *) gHtml->line, bold);
            break;
        }
    }
}

/* <A NAME=...>: an anchor at the pen's position. */
// src: MH2 0x00749FE0
void Layout_Anchor(char *name) {
    HtmlCell *cell;
    HtmlLine *line;
    u16 x;
    u16 y;

    if (gHtml->measure == HTML_PASS_DRAW) {
        line = &gHtml->lines[gHtml->lineNo];
        if (gHtml->tableDepth == 0) {
            x = gHtml->pen.runX + (gHtml->indent + gHtml->pen.left);
            x += Layout_CenterOffset(line);
            y = gHtml->pen.h + gHtml->pen.runY;
        } else {
            cell = &gHtml->cells[gHtml->curCell];
            x = gHtml->cellPen.runX + (cell->indent + gHtml->cellPen.left);
            Layout_CellAlign(cell);
            x += cell->alignX;
            y = cell->valignY;
            y += gHtml->cellPen.h + gHtml->cellPen.runY;
        }
        if (gHtml->inFrame == 0) {
            Draw_Anchor(x, y + line->h - gHtml->charW, (u8 *) name);
        }
    }
}

/* Lays out the current run of text (line[]) at the pen. */
// src: MH2 0x0074A180
void Layout_PlaceRun(HtmlLine *line) {
    u16 x;

    if (gHtml->measure == HTML_PASS_DRAW) {
        x = gHtml->pen.runX + (gHtml->indent + gHtml->pen.left);
        x += Layout_CenterOffset(line);
        Layout_DrawRun(x, gHtml->pen.h + gHtml->pen.runY, line);
    }
}

/* <HR>: a rule of hrSize x hrWidth (the page's width when not given),
 * centred when asked, on a line of its own. */
// src: MH2 0x0074A2C0
void Layout_Rule(s32 center) {
    HtmlLine *line;
    u16 x;
    s32 room;
    u16 *w;
    s32 y;

    if (gHtml->tableDepth != 0) {
        Layout_CellRule(center);
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    x = gHtml->indent + gHtml->pen.runX;
    w = &gHtml->hrWidth;
    if (*w == 0) {
        if (gHtml->measure != HTML_PASS_DRAW) {
            *w = PAGE_VIEW_W;
        } else {
            *w = gHtml->width;
        }
    } else if (*w < 2) {
        *w = 2;
    }
    gHtml->pen.runY += 10;
    if (gHtml->measure == HTML_PASS_DRAW) {
        if (center != 0) {
            room = gHtml->width - gHtml->indent;
            if (line->w < room) {
                x += (room - line->w) / 2;
            }
        }
        if (gHtml->inFrame == 0) {
            y = gHtml->pen.h + gHtml->pen.runY;
            Draw_Rule(x, y, x + gHtml->hrWidth, gHtml->hrSize + y);
        }
    }
    gHtml->pen.runY += gHtml->hrSize + 10;
    gHtml->pen.y = gHtml->pen.runY;
    Html_NoteBottom(&gHtml->pen);
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        line->w = x + gHtml->hrWidth;
        line->h = gHtml->hrSize + 20;
    }
    gHtml->hrSize = 0;
    Layout_NextLine();
}

/* Draws an <IMG> at x, y on a line (in a link: an image map area); an
 * image with USEMAP places its map. */
// src: MH2 0x0074B220
void Layout_DrawImage(u16 x, u16 y, HtmlLine *line) {
    s32 key;
    s32 b;
    s32 b2;

    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        switch (gHtml->link) {
        case 0:
            Draw_Image(x, y + line->h - gHtml->imgHeight, x + gHtml->imgWidth, y + line->h,
                          (u8 *) gHtml->imgSrc, (u8 *) gHtml->imgAlt);
            if ((u8)gHtml->imgUsemap[0] != 0) {
                memcpy(gHtml->maps[gHtml->mapCount].usemap, gHtml->imgUsemap, 256);
                gHtml->maps[gHtml->mapCount].x = x;
                gHtml->maps[gHtml->mapCount].y = y + line->h - gHtml->imgHeight;
                gHtml->mapCount++;
            }
            break;
        case 1:
            key = Html_MapKeyCode(&gHtml->accessKey);
            b = y + line->h;
            Draw_ImageMap(x, b - gHtml->imgHeight, x + gHtml->imgWidth, b,
                          (u8 *) gHtml->imgSrc, (u8 *) gHtml->anchor, (u8 *) gHtml->imgAlt, key);
            break;
        case 2:
            key = Html_MapKeyCode(&gHtml->accessKey);
            b2 = y + line->h;
            Draw_ImageMap(x, b2 - gHtml->imgHeight, x + gHtml->imgWidth, b2,
                          (u8 *) gHtml->imgSrc, (u8 *) gHtml->href, (u8 *) gHtml->imgAlt, key);
            break;
        }
    }
}

/* On the drawing pass, draws an <AREA> of the image map named by <MAP>
 * (HtmlState.mapName) as a link over the image that uses it, with its
 * access key. */
// src: MH2 0x0074B470
void Layout_MapArea(void) {
    s32 key;
    s32 i;

    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        for (i = 0; i < 16; i++) {
            if (strcmp(&gHtml->maps[i].usemap[1], gHtml->mapName) == 0) {
                key = Html_MapKeyCode(&gHtml->accessKey);
                Draw_ImageMap(gHtml->maps[i].x + gHtml->area.coords[0],
                              gHtml->maps[i].y + gHtml->area.coords[1],
                              gHtml->maps[i].x + gHtml->area.coords[2],
                              gHtml->maps[i].y + gHtml->area.coords[3], (u8 *) gHtmlMapNoSrc,
                              (u8 *) gHtml->area.href, (u8 *) gHtml->area.alt, key | 0x80);
                return;
            }
        }
    }
}

/* <IMG>'s ">": the image is laid out (a new line when it doesn't fit)
 * and drawn. */
// src: MH2 0x0074B610
void Layout_Image(void) {
    HtmlLine *line;
    u16 x;

    if (gHtml->tableDepth != 0) {
        Layout_CellImage();
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    x = gHtml->indent + gHtml->pen.runX;
    if (gHtml->measure == HTML_PASS_DRAW) {
        x += Layout_CenterOffset(line);
    }
    if (gHtml->pen.runX != 0 && gHtml->width < x + gHtml->imgWidth) {
        x = Layout_Wrap(&line, x);
        if (gHtml->measure == HTML_PASS_DRAW) {
            x += Layout_CenterOffset(line);
        }
    } else {
        x += gHtml->pen.left;
    }
    if (gHtml->measure == HTML_PASS_MEASURE) {
        Html_MaxU16(&gHtml->pageWidth, x + gHtml->imgWidth);
    }
    Layout_DrawImage(x, gHtml->pen.h + gHtml->pen.runY, line);
    gHtml->pen.runX = gHtml->pen.x = gHtml->pen.runX + gHtml->imgWidth;
    gHtml->pen.lineUsed = 1;
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        Html_MaxU16(&line->w, gHtml->pen.x);
        if (line->h < gHtml->imgHeight) {
            line->h = gHtml->imgHeight;
        }
    }
}

/* Lays out text (spaces collapsed unless in <PRE>) into runs, breaking
 * lines at the page's width; -1 when there is nothing to lay out. */
// src: MH2 0x0074BA80
s32 Layout_Text(u8 *text, HtmlLine **linePtr) {
    u8 *src;
    u8 space;
    u16 indent;

    src = Html_SkipSpaces(text);
    space = 0;
    indent = gHtml->indent;
    if (*src == 0) {
        return -1;
    }
    gHtml->paragraph = 0;
    for (; *src != 0; src++) {
        if (*src == ' ' || *src == '\t') {
            if (space != 0 && gHtml->flags == 0) {
                continue;
            }
        }
        if (*src == ' ' || *src == '\t') {
            space = 1;
        } else {
            space = 0;
        }
        if (gCharClass[*src] & HTML_CHAR_SJIS_LEAD) {
            if (gHtml->flags == 0 && gHtml->width < gHtml->charW + (indent + gHtml->pen.x)) {
                Layout_BreakLine(linePtr);
            }
            Layout_AddWideChar(&src, &gHtml->pen);
        } else if (*src == HTML_CHAR_NBSP) {
            if (gHtml->width < gHtml->halfW + (indent + gHtml->pen.x)) {
                Layout_BreakLine(linePtr);
            }
            Layout_AddNbsp(&src, &gHtml->pen);
        } else {
            if (gHtml->flags == 0 && gHtml->width < gHtml->halfW + (indent + gHtml->pen.x)) {
                Layout_BreakLine(linePtr);
            }
            Layout_AddChar(&src, &gHtml->pen);
        }
        if (gHtml->measure == HTML_PASS_LAYOUT) {
            if ((*linePtr)->h < gHtml->charW) {
                (*linePtr)->h = gHtml->charW;
            }
        }
    }
    return 0;
}

/* Ends a line: its width (measuring), the pen to the next line. */
// src: MH2 0x0074BD90
void Layout_EndLine(HtmlLine **linePtr) {
    s8 pass = gHtml->measure;

    if (pass == -10) {
        Html_MaxU16(&gHtml->pageWidth, gHtml->pen.x);
    } else if (pass == 1) {
        (*linePtr)->w = gHtml->pen.x;
        if ((*linePtr)->h == 0) {
            (*linePtr)->h = gHtml->charW;
        }
    }
    Layout_PenNewLine(&gHtml->pen, linePtr);
    Layout_NextLineEntry(linePtr);
}

#pragma pop

#pragma push
#pragma optimization_level 3
#ifdef NON_MATCHING   /* 6 instructions: the length, the last index and the loop's copy of i take three other registers */
/* Lays out the pending text when text[] is full, keeping a Shift-JIS lead byte left at its end for the next text. */
void Layout_TextFull(u8 *text) {
    u8 i = 0;
    u8 ch = 0;
    s32 n;
    s32 last;
    u8 next;
    u8 *src;

    n = gHtml->textLen;
    last = n - 1;
    for (i = 0; i < last; i++) {
        if (gCharClass[text[i]] & HTML_CHAR_SJIS_LEAD) {
            i++;
        }
    }
    if (i == last) {
        src = (u8 *)(n + (s32)text);
        next = src[-1];
        if (gCharClass[next] & HTML_CHAR_SJIS_LEAD) {
            src[-1] = 0;
            ch = next;
        }
    }
    Layout_Flush(text);
    if (ch == 0) {
        gHtml->textLen = 0;
        text[0] = 0;
    } else {
        gHtml->textLen = 1;
        text[0] = ch;
        text[1] = 0;
    }
}
#endif

#pragma pop

/* Clears <FONT>'s attributes. */
// src: MH2 0x0074C210
void Html_ClearFontAttrs(void) {
    memset(&gHtml->fontAttr, 0, sizeof(HtmlFontAttr));
}

/* Pushes a font (<FONT>, <Hn>, <SMALL>, <BIG>): the colour and size read,
 * or the current ones. */
// src: MH2 0x0074C230
void Html_PushFont(void) {
    u8 bold;
    HtmlState *html;
    s32 color;
    char *sizeText;

    if (gHtml->tableDepth != 0) {
        bold = gHtml->cells[gHtml->curCell].bold;
    } else {
        bold = gHtml->bold;
    }
    if (gHtml->fontDepth > 14) {
        gHtml->fontDepth = 14;
    }
    if ((u8)gHtml->fontAttr.color[0] == 0) {
        gHtml->fontColor[gHtml->fontDepth + 1] = gHtml->fontColor[gHtml->fontDepth];
    } else {
        color = Html_ParseColor(gHtml->fontAttr.color);
        if (color < 0) {
            gHtml->fontColor[gHtml->fontDepth + 1] = gHtml->fontColor[gHtml->fontDepth];
        } else {
            gHtml->fontColor[gHtml->fontDepth + 1] = color;
        }
    }
    html = gHtml;
    sizeText = html->fontAttr.size;
    if ((u8)*sizeText == 0) {
        html->fontSize[html->fontDepth + 1] = html->fontSize[html->fontDepth];
    } else {
        html->fontSize[html->fontDepth + 1] = Html_ParseFontSize(sizeText);
    }
    if (gHtml->fontDepth < 14) {
        gHtml->fontDepth++;
    }
    Html_SetCharWidths(bold);
}

/* Pops a font (</FONT>, </Hn>, </SMALL>, </BIG>). */
// src: MH2 0x0074C3B0
void Html_PopFont(void) {
    u8 bold;

    if (gHtml->tableDepth != 0) {
        bold = gHtml->cells[gHtml->curCell].bold;
    } else {
        bold = gHtml->bold;
    }
    if (gHtml->fontDepth > 0) {
        gHtml->fontDepth--;
    } else {
        gHtml->fontDepth = 0;
    }
    Html_SetCharWidths(bold);
}
