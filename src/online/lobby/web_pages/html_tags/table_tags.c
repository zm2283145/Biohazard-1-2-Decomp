/* BOTH GAMES | online > lobby > web pages > html tags > table_tags.c */
/* NETWK.BIN: the tags of tables: <TABLE>, <TR>, <TH> and <TD>.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_table_tags.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_gz06.c, src/lobby/f/lb_gz07.c, src/lobby/f/lb_gz08.c,
   src/lobby/f/lb_s06.c,
   src/lobby/f/lb_s12.c, src/lobby/f/lb_s21.c, src/lobby/f/lb_z89.c, src/lobby/f/lb_z144.c, src/lobby/f/lb_z96.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gHtml D_0023C0A8

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_math.h"

void DispFontSize(u8 bold);
void set_TABLE_data_1st(HtmlCell *table);
void pushTableImage(char *background);
s32 set_TABLE_position(HtmlCell *table);
void get_tag_in_parameter(u8 **cur, char *buf, s32 size);
s32 get_numeric_parameter2(char *str);
s32 get_numeric_parameter5(char *str);
s32 chack_TableTagClose(u8 **cur, u8 *text, u8 kind);
s32 SetTableData(s32 kind);
void init_tr_data(void);
s32 tagAct_320(u8 **cur, u8 *text);
void set_TR_data_1st(HtmlCell *row, HtmlCell *table);
void set_TR_position(HtmlCell *row, HtmlCell *table);
void init_td_data(void);
s32 tagAct_340(u8 **cur, u8 *text);
void *memset(void *dst, s32 c, u32 n);

/* <TABLE ...> */
// src: MH2 0x00747480
// src: MH1 0x005FFFC0
s32 tagAct_050(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TABLE) < 0) {
        return -1;
    }
    tagoutprintf6(text);
    init_table_data();
    return -(SetTableData(HTML_CELL_TABLE) < 0);
}

/* <TABLE> */
// src: MH2 0x007474E0
// src: MH1 0x00600020
s32 tagAct_318(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TABLE) < 0) {
        return -1;
    }
    tagoutprintf6(text);
    init_table_data();
    if (SetTableData(HTML_CELL_TABLE) < 0) {
        return -1;
    }
    tagAct_310(cur, text);
    return 0;
}

/* <TABLE ...>'s ">": sets the new table up from the attributes read and places it. */
// src: MH1 0x006000A0
void tagAct_310(u8 **cur, u8 *text) {
    HtmlState *html;
    HtmlCell *table;

    html = gHtml;
    table = &html->cells[html->curCell];
    html->paragraph = 0;
    DispFontSize(table->bold);
    set_TABLE_data_1st(table);
    if (gHtml->measure == HTML_PASS_DRAW) {
        pushTableImage(gHtml->tableAttr.background);
    }
    set_TABLE_position(table);
}

/* <TABLE BORDER=...>, read on the measuring pass: one dot wider than given, unless it is 0. */
// src: MH1 0x00600120
s32 tagAct_311(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tableAttr.border = get_numeric_parameter2(buf);
    if (gHtml->tableAttr.border != 0) {
        gHtml->tableAttr.border++;
    }
    return 0;
}

/* <TABLE BORDERCOLOR=...>, read on the measuring pass */
// src: MH1 0x006003D0
s32 tagAct_317(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tableAttr.borderColor = get_numeric_parameter5(buf);
    return 0;
}

/* </TABLE> */
// src: MH2 0x00747960
s32 Html_TagEndTable(u8 **cur, u8 *text) {
    HtmlCell *cell;
    HtmlCell *parent;
    s32 n;
    u16 w;

    if (gHtml->tableDepth == 0) {
        return 0;
    }
    if (Layout_BeforeClose(cur, text, 1) < 0) {
        return -1;
    }
    gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
    cell = &gHtml->cells[gHtml->curCell];
    parent = cell->parent;
    if (cell->first != NULL) {
        w = Layout_MeasureColumns(cell->first, -10);
        n = cell->spacing + (w + cell->border * 2);
        if (cell->w < n) {
            cell->w = n;
        }
    }
    cell->open = 0;
    gHtml->textLen = 0;
    *text = 0;
    n = cell->border + (cell->innerH + cell->spacing);
    if (cell->h < n) {
        cell->h = n;
    }
    if (gHtml->tableDepth <= 1) {
        if (gHtml->tableDepth != 0) {
            gHtml->tableDepth--;
        }
        if (gHtml->tableDepth == 0) {
            if (gHtml->measure == HTML_PASS_LAYOUT) {
                gHtml->lines[gHtml->lineNo].w = cell->x + cell->w;
                gHtml->lines[gHtml->lineNo].h = cell->y + cell->h;
            } else if (gHtml->measure == HTML_PASS_MEASURE) {
                n = cell->x + cell->w;
                Html_MaxU16(&gHtml->pageWidth, n);
            }
            gHtml->pen.y += cell->h;
            gHtml->pen.runY = gHtml->pen.y;
            set_MAX_Y_SIZE(&gHtml->pen);
            ck_line_no_add();
            if (gHtml->flags != 0) {
                gHtml->pre = 1;
            }
        }
    } else {
        if (parent == NULL) {
            return -1;
        }
        parent->innerH += cell->h;
        parent->penY += cell->h;
        if (gHtml->measure == HTML_PASS_MEASURE) {
            n = cell->w + parent->indent;
            if (parent->minW < n) {
                parent->minW = n;
            }
            parent->cellCount++;
        }
        if (gHtml->tableDepth != 0) {
            gHtml->tableDepth--;
        }
        if (parent->flags & HTML_FLAG_PRE) {
            gHtml->pre = 1;
        }
    }
    Disp_TABLE_Line(cell);
    if (gHtml->tableDepth >= 2) {
        gHtml->cellPenX = 0;
        gHtml->cellPen.left = parent->x;
        gHtml->cellPen.h = parent->y;
        gHtml->cellPen.x = 0;
        gHtml->cellPen.runX = 0;
        gHtml->cellPen.lineUsed = 0;
        gHtml->cellPen.runY = gHtml->cellPen.y = parent->penY;
        gHtml->cellPen.wrapW = parent->minW;
    }
    return 0;
}

/* <TR ...>: opens a row. After the measuring pass its attributes are known, so it goes on from its first cell. */
// src: MH1 0x00600850
s32 tagAct_051(u8 **cur, u8 *text) {
    u8 *src;

    if (chack_TableTagClose(cur, text, HTML_CELL_TR) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_tr_data();
    if (SetTableData(HTML_CELL_TR) < 0) {
        return -1;
    }
    if (gHtml->measure != HTML_PASS_MEASURE) {
        src = gHtml->cells[gHtml->curCell].src;
        if (src != NULL) {
            *cur = src;
            gHtml->mode = 2;    /* the body's tags */
            tagAct_320(cur, text);
        }
    }
    return 0;
}

/* <TR>: the same without attributes. */
// src: MH1 0x00600930
s32 tagAct_324(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TR) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_tr_data();
    if (SetTableData(HTML_CELL_TR) < 0) {
        return -1;
    }
    tagAct_320(cur, text);
    return 0;
}

/* <TR ...>'s ">": sets the new row up from its table and places it; while measuring, also keeps where its cells start
   in the page. -1 outside a table. */
// src: MH1 0x006009B0
s32 tagAct_320(u8 **cur, u8 *text) {
    HtmlCell *row;
    HtmlCell *table;

    row = &gHtml->cells[gHtml->curCell];
    table = row->parent;
    if (table == NULL) {
        return -1;
    }
    gHtml->paragraph = 0;
    row->colNo = 0;
    if (gHtml->measure == HTML_PASS_MEASURE) {
        row->src = *cur;
    }
    set_TR_data_1st(row, table);
    set_TR_position(row, table);
    return 0;
}

/* <TR BGCOLOR=...> */
// src: MH1 0x00600AE0
s32 tagAct_323(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if ((u8)buf[0] == 0) {
        return 0;
    }
    gHtml->tdAttr.bgColor = get_numeric_parameter5(buf);
    return 0;
}

/* </TR> */
// src: MH2 0x007480D0
s32 Html_TagEndTr(u8 **cur, u8 *text) {
    HtmlCell *cell;
    HtmlCell *parent;
    s32 n;

    if (gHtml->tableDepth == 0) {
        return 0;
    }
    if (Layout_BeforeClose(cur, text, 2) < 0) {
        return -1;
    }
    gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
    cell = &gHtml->cells[gHtml->curCell];
    parent = cell->parent;
    if (parent == NULL) {
        return -1;
    }
    cell->open = 0;
    gHtml->textLen = 0;
    *text = 0;
    parent->penY += cell->spacing + cell->h;
    parent->innerH = parent->penY;
    n = cell->minW - cell->spacing;
    if (cell->w < n) {
        cell->w = n;
    }
    n = cell->w + cell->border * 2 + cell->spacing * 2;
    if (parent->w < n) {
        parent->w = n;
    }
    if (gHtml->measure == HTML_PASS_MEASURE) {
        n = cell->x + cell->w;
        Html_MaxU16(&gHtml->pageWidth, n);
    }
    if (gHtml->tableDepth != 0) {
        gHtml->tableDepth--;
    }
    return 0;
}

/* <TH ...>: opens a heading cell, in bold. */
// src: MH1 0x00600CE0
s32 tagAct_052(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TH) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_td_data();
    if (SetTableData(HTML_CELL_TH) < 0) {
        return -1;
    }
    gHtml->cells[gHtml->curCell].bold = 1;
    DispFontSize(1);
    return 0;
}

/* <TH>: the same without attributes. */
// src: MH1 0x00600D80
s32 tagAct_339(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TH) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_td_data();
    if (SetTableData(HTML_CELL_TH) < 0) {
        return -1;
    }
    gHtml->cells[gHtml->curCell].bold = 1;
    DispFontSize(1);
    tagAct_340(cur, text);
    return 0;
}

/* <TD ...>: opens a cell. */
// src: MH1 0x00600E40
s32 tagAct_053(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TD) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_td_data();
    return -(SetTableData(HTML_CELL_TD) < 0);
}

/* <TD>: the same without attributes. */
// src: MH1 0x00600EA0
s32 tagAct_349(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TD) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_td_data();
    if (SetTableData(HTML_CELL_TD) < 0) {
        return -1;
    }
    tagAct_340(cur, text);
    return 0;
}

/* <TD NOWRAP>, <TH NOWRAP>, read on the measuring pass */
// src: MH1 0x00601420
s32 tagAct_348(u8 **cur, u8 *text) {
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->nowrap = HTML_FLAG_NOWRAP;
    return 0;
}

/* </TD>, </TH> */
// src: MH2 0x00748AC0
s32 Html_TagEndTd(u8 **cur, u8 *text) {
    HtmlCell *cell;
    HtmlCell *parent;
    s32 n;

    if (gHtml->tableDepth == 0) {
        return 0;
    }
    if (Layout_BeforeClose(cur, text, HTML_CELL_TD) < 0) {
        return -1;
    }
    gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
    cell = &gHtml->cells[gHtml->curCell];
    parent = cell->parent;
    if (parent == NULL) {
        return -1;
    }
    DispFontSize(cell->bold);
    cell->open = 0;
    tagoutprintf6(text);
    gHtml->cells[gHtml->curCell].flags &= ~HTML_FLAG_PRE;
    gHtml->pre = 0;
    gHtml->cells[gHtml->curCell].bold = 0;
    if (gHtml->measure == HTML_PASS_MEASURE && cell->colSpan) {
        n = (cell->colSpan - 1) * (cell->spacing + cell->padding * 2);
        if (cell->minW < n) {
            cell->minW = n;
        }
    }
    if (cell->w < cell->minW) {
        cell->w = cell->minW;
    }
    if (cell->rowSpan == 0) {
        Html_MaxU16(&cell->h, gHtml->cellPen.runY);
        if (cell->h < cell->innerH) {
            cell->h = cell->innerH;
        }
    } else if (gHtml->measure != HTML_PASS_DRAW) {
        cell->spanH = gHtml->cellPen.runY;
    }
    cell->textH = gHtml->cellPen.runY;
    n = cell->h + cell->padding * 2;
    if (parent->h < n) {
        parent->h = n;
    }
    if (cell->colSpan == 0) {
        parent->penX += cell->spacing + (cell->w + cell->padding * 2);
        if (gHtml->measure == HTML_PASS_MEASURE) {
            parent->minW += cell->spacing + (cell->w + cell->padding * 2);
            parent->cellCount++;
        }
    }
    if (gHtml->measure == HTML_PASS_MEASURE) {
        parent->maxW += cell->spacing + (cell->maxW + cell->padding * 2);
    }
    Layout_DrawCellBox(cell);
    if (gHtml->measure == HTML_PASS_MEASURE) {
        Html_MaxU16(&gHtml->pageWidth, cell->x + cell->w);
    }
    if (gHtml->tableDepth != 0) {
        gHtml->tableDepth--;
    } else {
        return -1;
    }
    if (Layout_CellColSpan(cell) < 0) {
        return -1;
    }
    set_align_data(cell);
    ck_line_no_add();
    set_align_data(cell);
    return 0;
}

/* Clears <TABLE>'s attributes: no colours, 2 dots between cells. */
// src: MH1 0x00604D20
void init_table_data(void) {
    memset(&gHtml->tableAttr, 0, sizeof(gHtml->tableAttr));
    gHtml->tableAttr.borderColor = gHtml->tableAttr.bgColor = -1;
    gHtml->tableAttr.cellSpacing = 2;
}

/* Clears <TR>'s attributes: no alignment, no colour. */
// src: MH1 0x00604D70
void init_tr_data(void) {
    gHtml->tdAttr.align = 0;
    gHtml->tdAttr.valign = 0;
    gHtml->tdAttr.bgColor = -1;
}

/* Clears <TD>'s and <TH>'s attributes: no colour, wrapping on. */
// src: MH1 0x00604D90
void init_td_data(void) {
    memset(&gHtml->tdAttr, 0, sizeof(gHtml->tdAttr));
    gHtml->tdAttr.bgColor = -1;
    gHtml->nowrap = 0;
    gHtml->pre = 0;
}

/* Sets the y offset of the cell's text: 0 for VALIGN=TOP (2) and in a <PRE> cell, at the bottom for BOTTOM (3), else in
   the middle (1). A ROWSPAN cell has its height in spanH. */
// src: MH1 0x00604DE0
void set_valign_data(HtmlCell *cell) {
    if (cell->flags & HTML_FLAG_PRE) {
        cell->valignY = 0;
        return;
    }
    if (cell->rowSpan == 0) {
        switch (cell->valign) {
        case 3:
            cell->valignY = gHtml->cellPen.y + cell->h - cell->textH;
            return;
        case 2:
            cell->valignY = 0;
            return;
        default:
            cell->valignY = (gHtml->cellPen.y + cell->h - cell->textH) / 2;
            return;
        }
    } else {
        switch (cell->valign) {
        case 3:
            cell->valignY = gHtml->cellPen.y + cell->spanH - cell->textH;
            return;
        case 2:
            cell->valignY = 0;
            return;
        default:
            cell->valignY = (gHtml->cellPen.y + cell->spanH - cell->textH) / 2;
            return;
        }
    }
}
