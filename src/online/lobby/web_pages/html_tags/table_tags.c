/* BOTH GAMES | online > lobby > web pages > html tags > table_tags.c */
/* NETWK.BIN: the tags of tables: <TABLE>, <TR>, <TH> and <TD>.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_table_tags.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_gz06.c, src/lobby/f/lb_gz07.c, src/lobby/f/lb_gz08.c,
   src/lobby/f/lb_s06.c,
   src/lobby/f/lb_s12.c, src/lobby/f/lb_s21.c, src/lobby/f/lb_z89.c, src/lobby/f/lb_z144.c, src/lobby/f/lb_z96.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_tag_handlers.h"
#include "html_math.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "lobby_web_pages_page_layout_decls.h"
#include "table_tags_decls.h"

void init_tr_data(void);
s32 finish_row_tag(u8 **cur, u8 *text);
void init_td_data(void);
s32 finish_cell_tag(u8 **cur, u8 *text);

#ifndef VERSION_F2
extern u8 D_005F42A0[];
extern u8 D_005F42A8[];
extern u8 D_005F42B8[];
#endif

#ifndef VERSION_F2
char D_005F42C0[] = "BOTTOM";

HtmlKeyword tr_valign_dat[4] = {
    {(const char *)D_005F42A8, 7, 1, {0, 0}},
    {(const char *)D_005F42A0, 7, 1, {0, 0}},
    {(const char *)D_005F42B8, 4, 2, {0, 0}},
    {(const char *)D_005F42C0, 7, 3, {0, 0}},
};
#endif

#ifndef VERSION_F2
extern u8 D_005F4298[];
extern u8 D_005F42B0[];
#endif

#ifndef VERSION_F2
HtmlKeyword tr_align_dat[4] = {
    {(const char *)D_005F4298, 5, 1, {0, 0}},
    {(const char *)D_005F42A0, 7, 2, {0, 0}},
    {(const char *)D_005F42A8, 7, 2, {0, 0}},
    {(const char *)D_005F42B0, 6, 3, {0, 0}},
};
#endif

#ifndef VERSION_F2
u8 D_005F42A0[16] = {
    0x43, 0x45, 0x4E, 0x54, 0x45, 0x52, 0, 0, 0x4D, 0x49, 0x44, 0x44, 0x4C, 0x45, 0, 0,
};

u8 D_005F42B0[16] = {
    0x52, 0x49, 0x47, 0x48, 0x54, 0, 0, 0, 0x54, 0x4F, 0x50, 0, 0, 0, 0, 0,
};
#endif

#ifdef VERSION_F2
extern u8 D_005F31B8[];
extern u8 D_005F31C8[];
extern u8 D_005F31D0[];
extern u8 D_005F31D8[];
extern u8 f2_D_005F31C0[];
#endif

#ifdef VERSION_F2
HtmlKeyword tr_align_dat[4] = {
    { (const char *)D_005F31B8, 5, 1, { 0, 0 } },
    { (const char *)f2_D_005F31C0, 7, 2, { 0, 0 } },
    { (const char *)D_005F31C8, 7, 2, { 0, 0 } },
    { (const char *)D_005F31D0, 6, 3, { 0, 0 } },
};

char f2_D_005F31E0[] = "BOTTOM";

HtmlKeyword tr_valign_dat[4] = {
    { (const char *)D_005F31C8, 7, 1, { 0, 0 } },
    { (const char *)f2_D_005F31C0, 7, 1, { 0, 0 } },
    { (const char *)D_005F31D8, 4, 2, { 0, 0 } },
    { (const char *)f2_D_005F31E0, 7, 3, { 0, 0 } },
};
#endif

#ifdef VERSION_F2
u8 f2_D_005F31C0[16] =
    "CENTER\0\0"
    "MIDDLE";

u8 D_005F31D0[16] =
    "RIGHT\0\0\0"
    "TOP";
#endif

#ifdef VERSION_F2
u8 D_005F31B8[8] = "LEFT";
#endif

/* <TABLE ...>
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00747480
// src: MH1 0x005FFFC0
s32 start_table_with_attributes_tag(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TABLE) < 0) {
        return -1;
    }
    tagoutprintf6(text);
    init_table_data();
    return -(SetTableData(HTML_CELL_TABLE) < 0);
}

/* <TABLE>
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x007474E0
// src: MH1 0x00600020
s32 start_table_tag(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TABLE) < 0) {
        return -1;
    }
    tagoutprintf6(text);
    init_table_data();
    if (SetTableData(HTML_CELL_TABLE) < 0) {
        return -1;
    }
    finish_table_tag(cur, text);
    return 0;
}

/* <TABLE ...>'s ">": sets the new table up from the attributes read and places it.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x006000A0
void finish_table_tag(u8 **cur, u8 *text) {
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

/* <TABLE BORDER=...>, read on the measuring pass: one dot wider than given, unless it is 0.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00600120
s32 read_table_border_attribute(u8 **cur, u8 *text) {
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

/* <TABLE BORDERCOLOR=...>, read on the measuring pass
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x006003D0
s32 read_table_bordercolor_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tableAttr.borderColor = get_numeric_parameter5(buf);
    return 0;
}

/* </TABLE>
   File 1 JP/US + File 2 only.
   Both games. */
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
            next_line();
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

/* <TR ...>: opens a row. After the measuring pass its attributes are known, so it goes on from its first cell.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00600850
s32 start_row_with_attributes_tag(u8 **cur, u8 *text) {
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
            finish_row_tag(cur, text);
        }
    }
    return 0;
}

/* <TR>: the same without attributes.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00600930
s32 start_row_tag(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TR) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_tr_data();
    if (SetTableData(HTML_CELL_TR) < 0) {
        return -1;
    }
    finish_row_tag(cur, text);
    return 0;
}

/* <TR ...>'s ">": sets the new row up from its table and places it; while measuring, also keeps where its cells start
   in the page. -1 outside a table.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x006009B0
s32 finish_row_tag(u8 **cur, u8 *text) {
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
    start_row_layout(row, table);
    set_TR_position(row, table);
    return 0;
}

/* <TR BGCOLOR=...>
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00600AE0
s32 read_row_bgcolor_attribute(u8 **cur, u8 *text) {
    char buf[HTML_ATTR_MAX + 1];

    get_tag_in_parameter(cur, buf, HTML_ATTR_MAX);
    if ((u8)buf[0] == 0) {
        return 0;
    }
    gHtml->tdAttr.bgColor = get_numeric_parameter5(buf);
    return 0;
}

/* </TR>
   File 1 JP/US + File 2 only.
   Both games. */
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

/* tagAct_052: web page, handle HTML tag 052.
   <TH ...>: opens a heading cell, in bold.
   File 1 JP/US + File 2 only.
   Both games. */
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

/* <TH>: the same without attributes.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00600D80
s32 start_heading_cell_tag(u8 **cur, u8 *text) {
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
    finish_cell_tag(cur, text);
    return 0;
}

/* tagAct_053: web page, handle HTML tag 053.
   <TD ...>: opens a cell.
   File 1 JP/US + File 2 only.
   Both games. */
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

/* <TD>: the same without attributes.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00600EA0
s32 start_cell_tag(u8 **cur, u8 *text) {
    if (chack_TableTagClose(cur, text, HTML_CELL_TD) < 0) {
        return -1;
    }
    gHtml->textLen = 0;
    *text = 0;
    init_td_data();
    if (SetTableData(HTML_CELL_TD) < 0) {
        return -1;
    }
    finish_cell_tag(cur, text);
    return 0;
}

void set_cell_valign_offset(HtmlCell *cell);

/* <TD ...>/<TH ...>'s ">": lays the new cell out in its row (pushing its BACKGROUND image on the drawing pass),
   continues
   the ROWSPAN cells from above, then sizes and places it. A ROWSPAN cell's text height covers the cells below that
   continue it. -1 outside a row.
   File 1 JP/US + File 2 only.
   Both games. */
s32 finish_cell_tag(u8 **cur, u8 *text) {
    HtmlCell *cell;
    HtmlCell *row;
    HtmlCell *c;
    u16 k;

    cell = &gHtml->cells[gHtml->curCell];
    row = cell->parent;
    if (row == NULL) {
        return -1;
    }
    gHtml->paragraph = 1;
    start_cell_layout(cell, row);
    if (gHtml->measure == 0) {
        pushTableImage(gHtml->tdAttr.background);
    }
    if (continue_rowspan_cells() < 0) {
        return -1;
    }
    cell = &gHtml->cells[gHtml->curCell];
    row = cell->parent;
    if (row == NULL) {
        return -1;
    }
    cell->innerH = 0;
    Layout_CellSize(cell, row);
    set_TH_TD_position(cell, row);
    position_cell_pen(cell, row);
    if (cell->rowSpan != 0) {
        c = cell;
        cell->spanH = cell->parent->h - cell->padding * 2;
        while ((k = c->spanNext) != 0) {
            c = &gHtml->cells[k];
            cell->spanH += cell->spacing + cell->padding * 2;
            cell->spanH += c->parent->h - cell->padding * 2;
        }
        set_cell_valign_offset(cell);
    }
    set_align_data(cell);
    return 0;
}

/* <TD NOWRAP>, <TH NOWRAP>, read on the measuring pass
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00601420
s32 read_cell_nowrap_attribute(u8 **cur, u8 *text) {
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->nowrap = HTML_FLAG_NOWRAP;
    return 0;
}

/* </TD>, </TH>
   File 1 JP/US + File 2 only.
   Both games. */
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
    next_line();
    set_align_data(cell);
    return 0;
}

/* Clears <TABLE>'s attributes: no colours, 2 dots between cells.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00604D20
void init_table_data(void) {
    memset(&gHtml->tableAttr, 0, sizeof(gHtml->tableAttr));
    gHtml->tableAttr.borderColor = gHtml->tableAttr.bgColor = -1;
    gHtml->tableAttr.cellSpacing = 2;
}

/* Clears <TR>'s attributes: no alignment, no colour.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00604D70
void init_tr_data(void) {
    gHtml->tdAttr.align = 0;
    gHtml->tdAttr.valign = 0;
    gHtml->tdAttr.bgColor = -1;
}

/* Clears <TD>'s and <TH>'s attributes: no colour, wrapping on.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00604D90
void init_td_data(void) {
    memset(&gHtml->tdAttr, 0, sizeof(gHtml->tdAttr));
    gHtml->tdAttr.bgColor = -1;
    gHtml->nowrap = 0;
    gHtml->pre = 0;
}

/* Sets the y offset of the cell's text: 0 for VALIGN=TOP (2) and in a <PRE> cell, at the bottom for BOTTOM (3), else in
   the middle (1). A ROWSPAN cell has its height in spanH.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00604DE0
void set_cell_valign_offset(HtmlCell *cell) {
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

/* <TABLE CELLPADDING=...>, read on the measuring pass: the space inside each cell.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_table_cellpadding_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tableAttr.cellPadding = get_numeric_parameter2(value);
    return 0;
}

/* <TABLE CELLSPACING=...>, read on the measuring pass: the space between cells.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_table_cellspacing_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tableAttr.cellSpacing = get_numeric_parameter2(value);
    return 0;
}

/* <TABLE WIDTH=...>, read on the measuring pass: a number of dots, or a percentage of the enclosing cell's width.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_table_width_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];
    HtmlCell *parent;
    int parentWidth = 0;

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    parent = gHtml->cells[gHtml->curCell].parent;
    if (parent != NULL) {
        parentWidth = parent->w;
    }
    gHtml->tableAttr.width = Html_ParseLength(value, parentWidth);
    return 0;
}

/* <TABLE HEIGHT=...>, read on the measuring pass.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_table_height_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tableAttr.height = get_numeric_parameter2(value);
    return 0;
}

/* <TABLE BGCOLOR=...>, read on the measuring pass; an empty value keeps the colour as it was.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_table_bgcolor_attribute(u8 **cur, u8 *text) {
    u8 value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, (char *)value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    if (value[0] == 0) {
        return 0;
    }
    gHtml->tableAttr.bgColor = get_numeric_parameter5((char *)value);
    return 0;
}

/* tagAct_321: web page, handle HTML tag 321.
   <TR ALIGN=...>: looks the horizontal alignment up in the table of alignments.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_321(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->tdAttr.align = Html_LookupKeyword(value, tr_align_dat, 32);
    return 0;
}

/* tagAct_322: web page, handle HTML tag 322.
   <TR VALIGN=...>: looks the vertical alignment up in the table of alignments.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_322(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    gHtml->tdAttr.valign = Html_LookupKeyword(value, tr_valign_dat, 32);
    return 0;
}

/* <TD WIDTH=...>, read on the measuring pass: a number of dots, or a percentage of the enclosing table's width.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_cell_width_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];
    HtmlCell *parent;
    int parentWidth = 0;

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    parent = gHtml->cells[gHtml->curCell].parent;
    if (parent != NULL) {
        parentWidth = parent->w;
    }
    gHtml->tdAttr.width = Html_ParseLength(value, parentWidth);
    return 0;
}

/* <TD HEIGHT=...>, read on the measuring pass.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_cell_height_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tdAttr.height = get_numeric_parameter2(value);
    return 0;
}

/* <TD ROWSPAN=...>, read on the measuring pass: 1 counts as no span.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_cell_rowspan_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tdAttr.rowSpan = get_numeric_parameter2(value);
    if (gHtml->tdAttr.rowSpan == 1) {
        gHtml->tdAttr.rowSpan = 0;
    }
    return 0;
}

/* <TD BGCOLOR=...>, read on the measuring pass; an empty value keeps the colour as it was.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_cell_bgcolor_attribute(u8 **cur, u8 *text) {
    u8 value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, (char *)value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    if (value[0] == 0) {
        return 0;
    }
    gHtml->tdAttr.bgColor = get_numeric_parameter5((char *)value);
    return 0;
}

/* tagAct_319: web page, handle HTML tag 319.
   <TABLE BACKGROUND=...>: keeps the name of the table's background picture.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_319(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->tableAttr.background, sizeof(gHtml->tableAttr.background));
    return 0;
}

/* <TD COLSPAN=...>, read on the measuring pass: 1 counts as no span.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_cell_colspan_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != -0xA) {
        return 0;
    }
    gHtml->tdAttr.colSpan = get_numeric_parameter2(value);
    if (gHtml->tdAttr.colSpan == 1) {
        gHtml->tdAttr.colSpan = 0;
    }
    return 0;
}

/* tagAct_3401: web page, handle HTML tag 3401.
   <TD BACKGROUND=...>: keeps the name of the cell's background picture.
   File 1 JP/US + File 2 only.
   Both games. */
s32 tagAct_3401(u8 **cur, u8 *text) {
    get_tag_in_parameter(cur, gHtml->tdAttr.background, sizeof(gHtml->tdAttr.background));
    return 0;
}

/* <TD ALIGN=...> and <TH ALIGN=...>, read on the measuring pass.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_cell_align_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tdAttr.align = Html_LookupKeyword(value, tr_align_dat, 32);
    return 0;
}

/* <TD VALIGN=...> and <TH VALIGN=...>, read on the measuring pass.
   File 1 JP/US + File 2 only.
   Both games. */
s32 read_cell_valign_attribute(u8 **cur, u8 *text) {
    char value[HTML_ATTR_MAX + 8];

    get_tag_in_parameter(cur, value, HTML_ATTR_MAX);
    if (gHtml->measure != HTML_PASS_MEASURE) {
        return 0;
    }
    gHtml->tdAttr.valign = Html_LookupKeyword(value, tr_valign_dat, 32);
    return 0;
}
