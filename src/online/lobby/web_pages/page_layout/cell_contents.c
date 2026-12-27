/* BOTH GAMES | online > lobby > web pages > page layout > cell_contents.c */
/* NETWK.BIN: lays out what is in a table's cells, and opens and closes the cells.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_cells.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define Layout_RowSpanCell check_rowspan_sub
#define Layout_OpenCell SetTableData
#define Layout_BeforeOpen chack_TableTagClose
#define Html_TagTableEnd finish_table_tag
#define Html_ClearTableAttrs init_table_data
#define Html_ClearTrAttrs init_tr_data
#define Html_TagTrEnd finish_row_tag
#define Html_ClearTdAttrs init_td_data
#define Html_TagTdEnd finish_cell_tag
#define Layout_RowSpanCells open_cells_spanned_from_above
#define Layout_PopBackground pullTableImage
#define gCharClass D_005E4A10
#define Html_NoteBottom set_MAX_Y_SIZE
#define Layout_CellAlign set_align_data
#define Layout_NextLine next_line
#define Layout_CellWrap wrap_to_next_line_in_cell
#define Layout_CellWrapBefore tag_button_x_over_check_t
#define Layout_CellPlaceRun Disp_Text_t
#define Layout_NextLineEntry next_line_at
#define Layout_PenNewLine pos_cr
#define Layout_AddChar add_one_byte_char
#define Layout_AddNbsp add_nbsp_char
#define Layout_AddWideChar add_two_byte_char
#define Layout_CellText tagprintf_t

#include "capcom/html.h"
#include "html_math.h"
#include "capcom/browser.h"
#include "cell_contents_decls.h"

s32 Layout_RowSpanCells(HtmlCell *prev, HtmlCell *row);

u8 D_005E4A10[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 4, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 4, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
};

/* The first cell of a ROWSPAN chain (followed up its spanPrev links); its
 * index.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x0074D4F0
u8 Layout_CellChainEnd(HtmlCell *cell) {
    u16 i;

    while ((i = cell->spanPrev) != 0) {
        cell = &gHtml->cells[i];
    }
    return cell->index;
}

/* A cell of a row that a cell above spans into (ROWSPAN): it takes that
 * cell's place, width and span, and is closed at once.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x0074D540
s32 Layout_RowSpanCell(HtmlCell *cell, HtmlCell *row, HtmlCell *prev) {
    u8 end;
    HtmlCell *first;

    if (gHtml->measure == HTML_PASS_MEASURE) {
        cell->rowSpan = prev->rowSpan - 1;
        cell->colSpan = prev->colSpan;
        cell->spanFirst = prev->spanFirst;
        cell->spanLast = prev->spanLast;
        cell->spanPrev = prev->index;
        prev->spanNext = cell->index;
    }
    cell->spanH = prev->spanH;
    end = Layout_CellChainEnd(cell);
    cell->w = prev->w;
    if (gHtml->measure == HTML_PASS_MEASURE) {
        cell->h = 0;
        cell->innerH = 0;
        cell->cellCount = 0;
        cell->minW = prev->minW;
        cell->sizeFlags = prev->sizeFlags;
    } else if (gHtml->measure == HTML_PASS_LAYOUT) {
        if (cell->rowSpan == 1) {
            s32 cellBottom = cell->h + (cell->padding + (row->y + row->penY));
            s32 spanBottom = gHtml->cells[end].y + cell->spanH;
            if (cellBottom < spanBottom) {
                cell->h += (u16)(spanBottom - cellBottom);
            }
        }
        if (row->h < cell->h + cell->padding * 2) {
            row->h = cell->h + cell->padding * 2;
        } else {
            cell->h = row->h - cell->padding * 2;
        }
    } else if (gHtml->measure == HTML_PASS_DRAW) {
        if (row->h < cell->h + cell->padding * 2) {
            row->h = cell->h + cell->padding * 2;
        } else {
            cell->h = row->h - cell->padding * 2;
        }
    }
    cell->x = prev->x;
    cell->y = cell->padding + (row->y + row->penY);
    cell->penX = 0;
    cell->penY = 0;
    if (cell->colSpan == 0) {
        row->penX += (u16)(cell->spacing + (cell->w + cell->padding * 2));
        if (gHtml->measure == HTML_PASS_MEASURE) {
            row->minW += (u16)(cell->spacing + (cell->w + cell->padding * 2));
            row->cellCount++;
        }
    } else if (cell->spanLast != 0) {
        gHtml->spanCell = cell->spanFirst;
        first = &gHtml->cells[gHtml->spanCell];
        row->penX += (u16)(first->spacing + (first->w + first->padding * 2));
        if (gHtml->measure == HTML_PASS_MEASURE) {
            row->minW += (u16)(first->spacing + (first->w + first->padding * 2));
            row->cellCount++;
        }
    }
    cell->open = 0;
    if (gHtml->tableDepth != 0) {
        gHtml->tableDepth--;
    } else {
        return -1;
    }
    return 0;
}

/* After a cell with COLSPAN: the cells it covers (each continues it).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0074DC40
s32 Layout_CellColSpan(HtmlCell *cell) {
    HtmlCell *first;
    HtmlCell *row;
    s32 i;

    if (cell->colSpan != 0) {
        cell->spanFirst = gHtml->spanCell = gHtml->curCell;
        first = &gHtml->cells[gHtml->spanCell];
        for (i = 0; i < first->colSpan - 1; i++) {
            if (Layout_OpenCell(HTML_CELL_TD) < 0) {
                return -1;
            }
            cell = &gHtml->cells[gHtml->curCell];
            row = cell->parent;
            if (row == NULL) {
                return -1;
            }
            if (gHtml->measure == HTML_PASS_MEASURE) {
                cell->colNo = row->colNo;
                cell->rowNo = row->rowNo;
                cell->spanFirst = gHtml->spanCell;
                cell->colSpan = first->colSpan;
                cell->rowSpan = first->rowSpan;
                cell->border = row->border;
                cell->spacing = row->spacing;
                cell->padding = row->padding;
                cell->cellCount = 0;
                cell->minW = 0;
                cell->w = 0;
                cell->h = first->h;
                cell->innerH = first->innerH;
                cell->sizeFlags = first->sizeFlags;
            }
            row->colNo++;
            cell->x = cell->padding + (row->x + row->penX);
            cell->y = cell->padding + (row->y + row->penY);
            cell->penX = 0;
            cell->penY = 0;
            gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
            cell = &gHtml->cells[gHtml->curCell];
            row = cell->parent;
            if (row == NULL) {
                return -1;
            }
            if (gHtml->tableDepth != 0) {
                gHtml->tableDepth--;
            } else {
                return -1;
            }
        }
        if (gHtml->measure == HTML_PASS_MEASURE) {
            cell->spanLast = 1;
        }
        row->penX += (u16)(first->spacing + (first->w + first->padding * 2));
        if (gHtml->measure == HTML_PASS_MEASURE) {
            row->minW += (u16)(first->spacing + (first->w + first->padding * 2));
            row->cellCount++;
        }
    }
    return 0;
}

/* Before <TABLE>, <TR>, <TH> or <TD> (kind, HTML_CELL_*): closes what the new one
 * cannot be inside, and opens a missing <TABLE> or <TR>.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x0074DF60
s32 Layout_BeforeOpen(u8 **cur, u8 *text, u8 kind) {
    HtmlCell *cell;
    u16 i;

    gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
    i = gHtml->curCell;
    cell = &gHtml->cells[i];
    switch (kind) {
    case HTML_CELL_TABLE:
        if (i < 2) {
            return 0;
        }
        if (cell->kind == HTML_CELL_TABLE) {
            if (cell->open) {
                Html_TagEndTable(cur, text);
            }
        } else if (cell->kind == HTML_CELL_TR) {
            if (cell->open) {
                Html_TagEndTr(cur, text);
            }
            Html_TagEndTable(cur, text);
        }
        break;
    case HTML_CELL_TR:
        if (i == 0) {
            Html_ClearTableAttrs();
            if (Layout_OpenCell(HTML_CELL_TABLE) < 0) {
                return -1;
            }
            Html_TagTableEnd(cur, text);
        } else if (i < 2) {
            return 0;
        }
        if (cell->kind == HTML_CELL_TR) {
            if (cell->open) {
                Html_TagEndTr(cur, text);
            }
        } else if (cell->kind == HTML_CELL_TH || cell->kind == HTML_CELL_TD) {
            if (cell->open) {
                Html_TagEndTd(cur, text);
            }
            Html_TagEndTr(cur, text);
        }
        break;
    case HTML_CELL_TH:
    case HTML_CELL_TD:
        if (i == 0) {
            Html_ClearTableAttrs();
            if (Layout_OpenCell(HTML_CELL_TABLE) < 0) {
                return -1;
            }
            Html_TagTableEnd(cur, text);
        }
        if (cell->kind == HTML_CELL_TABLE) {
            Html_ClearTrAttrs();
            if (Layout_OpenCell(HTML_CELL_TR) < 0) {
                return -1;
            }
            Html_TagTrEnd(cur, text);
        } else if (cell->kind == HTML_CELL_TH || cell->kind == HTML_CELL_TD) {
            if (cell->open) {
                Html_TagEndTd(cur, text);
            }
        }
        break;
    }
    return 0;
}

/* Before </TABLE>, </TR>, </TH> or </TD> (kind, HTML_CELL_*): closes what is open
 * inside it, and opens a missing <TR> or <TD> (an empty table or row).
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x0074E230
s32 Layout_BeforeClose(u8 **cur, u8 *text, u8 kind) {
    HtmlCell *cell;
    HtmlCell *prev;

    gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
    cell = &gHtml->cells[gHtml->curCell];
    switch (kind) {
    case HTML_CELL_TABLE:
        if (cell->kind == HTML_CELL_TABLE && cell->first == NULL) {
            Html_ClearTrAttrs();
            if (Layout_OpenCell(HTML_CELL_TR) < 0) {
                return -1;
            }
            Html_TagTrEnd(cur, text);
            Html_ClearTdAttrs();
            if (Layout_OpenCell(HTML_CELL_TD) < 0) {
                return -1;
            }
            Html_TagTdEnd(cur, text);
        }
        if (cell->kind == HTML_CELL_TR && cell->first == NULL) {
            Html_ClearTdAttrs();
            if (Layout_OpenCell(HTML_CELL_TD) < 0) {
                return -1;
            }
            Html_TagTdEnd(cur, text);
            gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
            cell = &gHtml->cells[gHtml->curCell];
        }
        if (cell->kind == HTML_CELL_TH || cell->kind == HTML_CELL_TD) {
            Html_TagEndTd(cur, text);
            gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
            cell = &gHtml->cells[gHtml->curCell];
        }
        if (cell->kind == HTML_CELL_TR) {
            Html_TagEndTr(cur, text);
        }
        break;
    case HTML_CELL_TR:
        if (cell->kind == HTML_CELL_TABLE) {
            if (cell->first == NULL) {
                Html_ClearTrAttrs();
                if (Layout_OpenCell(HTML_CELL_TR) < 0) {
                    return -1;
                }
                Html_TagTrEnd(cur, text);
                gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
                cell = &gHtml->cells[gHtml->curCell];
            } else if (cell->open) {
                Html_TagEndTable(cur, text);
            }
        }
        if (cell->kind == HTML_CELL_TR && (prev = Layout_CellAbove(cell)) != NULL) {
            if (Layout_RowSpanCells(prev, cell) < 0) {
                return -1;
            }
            gHtml->curCell = gHtml->cellStack[gHtml->tableDepth];
            cell = &gHtml->cells[gHtml->curCell];
        }
        if (cell->kind == HTML_CELL_TH || cell->kind == HTML_CELL_TD) {
            Html_TagEndTd(cur, text);
        }
        break;
    case HTML_CELL_TH:
    case HTML_CELL_TD:
        if (cell->kind == HTML_CELL_TABLE) {
            if (cell->first == NULL) {
                Html_ClearTrAttrs();
                if (Layout_OpenCell(HTML_CELL_TR) < 0) {
                    return -1;
                }
                Html_TagTrEnd(cur, text);
                Html_ClearTdAttrs();
                if (Layout_OpenCell(HTML_CELL_TD) < 0) {
                    return -1;
                }
                Html_TagTdEnd(cur, text);
            } else if (cell->open) {
                Html_TagEndTable(cur, text);
            }
        } else if (cell->kind == HTML_CELL_TR) {
            Html_ClearTdAttrs();
            if (Layout_OpenCell(HTML_CELL_TD) < 0) {
                return -1;
            }
            Html_TagTdEnd(cur, text);
        }
        break;
    }
    return 0;
}

/* Closes every open table, row and cell.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0074E760
s32 Html_CloseTables(u8 **cur, u8 *text) {
    u8 depth;

    while ((depth = gHtml->tableDepth) != 0) {
        gHtml->curCell = gHtml->cellStack[depth];
        switch (gHtml->cells[gHtml->curCell].kind) {
        case HTML_CELL_TABLE:
            if (Html_TagEndTable(cur, text) < 0) {
                return -1;
            }
            break;
        case HTML_CELL_TR:
            if (Html_TagEndTr(cur, text) < 0) {
                return -1;
            }
            break;
        case HTML_CELL_TH:
        case HTML_CELL_TD:
            if (Html_TagEndTd(cur, text) < 0) {
                return -1;
            }
            break;
        default:
            return -1;
        }
    }
    return 0;
}

/* Draws a cell's box and background (from the background stack).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0074F6C0
void Layout_DrawCellBox(HtmlCell *cell) {
    HtmlCell *parent;
    u16 bottom;
    s32 color;
    u8 border;
    char *background;

    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        if (cell->w != 0 && cell->h != 0) {
            parent = cell->parent;
            if (parent != NULL && parent->parent != NULL) {
                border = parent->parent->border != 0;
                if (cell->rowSpan == 0) {
                    bottom = cell->padding + (cell->y + cell->h);
                } else {
                    bottom = cell->padding + (cell->y + cell->spanH);
                }
                color = cell->bgColor;
                if (color < 0) {
                    color = parent->bgColor;
                }
                background = Layout_PopBackground();
                Draw_Table(cell->x - cell->padding, cell->y - cell->padding,
                           cell->padding + (cell->x + cell->w), bottom, cell->depth, color, border,
                           (u8 *)background);
            }
        } else {
            Layout_PopBackground();
        }
    }
}

/* Skips spaces at text in a cell, but only while the cell's line is still empty and the cell is not PRE.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0074F800
u8 *Layout_CellSkipSpaces(u8 *text) {
    u8 byte;

    if (gHtml->cellPen.lineUsed == 0 && !(gHtml->cells[gHtml->curCell].flags & HTML_FLAG_PRE)) {
        while (!(byte = *text) == 0 && (gCharClass[byte] & HTML_CHAR_BLANK)) {
            text++;
        }
    }
    return text;
}

/* Layout_Rule in a cell: an <HR> (measuring: widens the cell).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0074F890
void Layout_CellRule(s32 center) {
    HtmlCell *cell;
    HtmlLine *line;
    u16 x;
    u16 *w;
    u16 y;
    u16 ind;

    line = &gHtml->lines[gHtml->lineNo];
    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure != HTML_PASS_MEASURE) {
        x = gHtml->cellPen.runX + (cell->indent + gHtml->cellPen.left);
        w = &gHtml->hrWidth;
        if (*w == 0) {
            if (gHtml->measure != HTML_PASS_DRAW) {
                *w = PAGE_VIEW_W;
            } else {
                *w = gHtml->cellPen.wrapW - cell->indent;
            }
        } else if (*w < 2) {
            *w = 2;
        }
        gHtml->cellPen.runY += 10;
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            if (center != 0) {
                x += cell->alignX;
            }
            y = gHtml->cellPen.runY + (cell->valignY + gHtml->cellPen.h);
            Draw_Rule(x, y, x + gHtml->hrWidth, y + gHtml->hrSize);
        }
        gHtml->cellPen.runY += gHtml->hrSize + 10;
        gHtml->cellPen.y = gHtml->cellPen.runY;
        Html_NoteBottom(&gHtml->cellPen);
        if (gHtml->measure == HTML_PASS_LAYOUT) {
            line->w = x + gHtml->hrWidth;
            line->h = gHtml->hrSize + 20;
            cell->textH = gHtml->cellPen.y;
        }
        gHtml->hrSize = 0;
        Layout_CellAlign(cell);
        Layout_NextLine();
        Layout_CellAlign(cell);
        return;
    }
    ind = cell->indent;
    Html_MaxU16(&cell->minW, ind + gHtml->hrWidth);
    Html_MaxU16(&cell->maxW, ind + gHtml->hrWidth);
}

/* Layout_WrapBefore in a cell: wraps before a thing of width w unless it fits
 * (or NOWRAP); moves *xPtr, *yPtr to where it goes (measuring: widens the
 * cell).
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x0074FB70
void Layout_CellWrapBefore(u16 *xPtr, u16 *yPtr, u16 w, HtmlLine **linePtr) {
    s32 width = w;
    u16 x;
    u16 end;
    HtmlCell *cell;
    u16 base = 0;

    x = *xPtr;
    end = x + width;
    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure != HTML_PASS_MEASURE) {
        if (gHtml->measure == HTML_PASS_DRAW) {
            *xPtr = x + cell->alignX;
            x = *xPtr;
            end = x + width;
        }
        if (!(cell->flags & HTML_FLAG_NOWRAP)) {
            if (gHtml->cellPen.x != 0 && gHtml->cellPen.wrapW < end) {
                *xPtr = Layout_CellWrap(cell, linePtr, x);
                if (gHtml->measure == HTML_PASS_DRAW) {
                    base = cell->valignY;
                }
                *yPtr = gHtml->cellPen.runY + (base + gHtml->cellPen.h);
            } else {
                *xPtr += gHtml->cellPen.left;
                *yPtr += gHtml->cellPen.h + cell->valignY;
            }
        } else {
            *xPtr += gHtml->cellPen.left;
            *yPtr += gHtml->cellPen.h + cell->valignY;
        }
        if (gHtml->measure == HTML_PASS_LAYOUT) {
            cell->textH = gHtml->cellPen.y;
        }
    } else if (!(cell->flags & HTML_FLAG_NOWRAP) && cell->minW < end) {
        cell->minW = end;
    }
}

/* Layout_SelectEnd in a cell: </SELECT>'s box (measuring: widens the cell).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0074FFA0
void Layout_CellSelectEnd(void) {
    HtmlLine *line;
    HtmlCell *cell;
    u16 x;
    u16 runStart;
    u16 off;
    u16 y;
    u16 ind;
    s32 bottom;

    line = &gHtml->lines[gHtml->lineNo];
    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure != HTML_PASS_MEASURE) {
        runStart = gHtml->cellPen.runX;
        x = cell->indent + runStart;
        if (!(cell->flags & HTML_FLAG_NOWRAP)) {
            if (runStart != 0 && gHtml->cellPen.wrapW < x + (gHtml->selectWidth * 8 + 24)) {
                x = Layout_CellWrap(cell, &line, x);
            } else {
                x += gHtml->cellPen.left;
            }
        } else {
            x += gHtml->cellPen.left;
        }
        gHtml->cellPen.x += gHtml->selectWidth * 8 + 24;
        gHtml->cellPenX += gHtml->selectWidth * 8 + 24;
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            off = cell->alignX;
            x += off;
            y = gHtml->cellPen.h + (cell->valignY + gHtml->cellPen.runY);
            bottom = y + line->h;
            Draw_SelectEnd(x, bottom - 20, off + (gHtml->cellPen.x + (cell->indent + gHtml->cellPen.left)), bottom);
        }
        gHtml->cellPen.runX = gHtml->cellPen.x;
        gHtml->cellPen.lineUsed = 1;
        if (gHtml->measure == HTML_PASS_LAYOUT) {
            if (line->h < 20) {
                line->h = 20;
            }
            cell->textH = gHtml->cellPen.y;
        }
    } else {
        ind = cell->indent;
        gHtml->cellPenX += gHtml->selectWidth * 8 + 24;
        gHtml->cellPen.lineUsed = 1;
        if (cell->maxW < ind + gHtml->cellPenX) {
            cell->maxW = ind + gHtml->cellPenX;
        }
        if (cell->flags & HTML_FLAG_NOWRAP) {
            if (cell->minW < cell->maxW) {
                cell->minW = cell->maxW;
            }
        } else if (cell->minW < ind + gHtml->selectWidth * 8 + 24) {
            cell->minW = ind + gHtml->selectWidth * 8 + 24;
        }
    }
}

/* Layout_Image in a cell: an <IMG> laid out (measuring: widens the cell)
 * and drawn.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x007502F0
void Layout_CellImage(void) {
    HtmlLine *line;
    HtmlCell *cell;
    u16 base = 0;
    u16 x;
    u16 ind;
    u16 runStart;

    line = &gHtml->lines[gHtml->lineNo];
    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure != HTML_PASS_MEASURE) {
        runStart = gHtml->cellPen.runX;
        x = cell->indent + runStart;
        if (!(cell->flags & HTML_FLAG_NOWRAP)) {
            if (runStart != 0 && gHtml->cellPen.wrapW < x + gHtml->imgWidth) {
                x = Layout_CellWrap(cell, &line, x);
            } else {
                x += gHtml->cellPen.left;
            }
        } else {
            x += gHtml->cellPen.left;
        }
        if (gHtml->measure == HTML_PASS_DRAW) {
            x += cell->alignX;
            base = cell->valignY;
        }
        Layout_DrawImage(x, gHtml->cellPen.runY + (base + gHtml->cellPen.h), line);
        gHtml->cellPen.runX = gHtml->cellPen.x = gHtml->cellPen.runX + gHtml->imgWidth;
        gHtml->cellPenX += gHtml->imgWidth;
        gHtml->cellPen.lineUsed += gHtml->imgWidth;
        if (gHtml->measure == HTML_PASS_LAYOUT) {
            Html_MaxU16(&line->w, gHtml->cellPen.x);
            if (line->h < gHtml->imgHeight) {
                line->h = gHtml->imgHeight;
            }
            cell->textH = gHtml->cellPen.y;
        }
    } else {
        ind = cell->indent;
        gHtml->cellPenX += gHtml->imgWidth;
        gHtml->cellPen.lineUsed += gHtml->imgWidth;
        if (cell->maxW < ind + gHtml->cellPenX) {
            cell->maxW = ind + gHtml->cellPenX;
        }
        if (cell->flags & HTML_FLAG_NOWRAP) {
            if (cell->minW < cell->maxW) {
                cell->minW = cell->maxW;
            }
        } else if (cell->minW < ind + gHtml->imgWidth) {
            cell->minW = ind + gHtml->imgWidth;
        }
    }
}

/* Layout_PlaceRun in a cell: lays out the run of text at the cell pen.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00750610
void Layout_CellPlaceRun(HtmlLine *line) {
    HtmlCell *cell;
    u16 x;

    if (gHtml->measure == HTML_PASS_DRAW) {
        cell = &gHtml->cells[gHtml->curCell];
        x = gHtml->cellPen.runX + (cell->indent + gHtml->cellPen.left);
        Layout_CellAlign(cell);
        x += cell->alignX;
        Layout_DrawRun(x, gHtml->cellPen.runY + (cell->valignY + gHtml->cellPen.h), line);
    }
}

/* Layout_BreakLine in a cell.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x007507D0
void Layout_CellBreakLine(HtmlLine **linePtr) {
    HtmlCell *cell;

    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        (*linePtr)->w = gHtml->cellPen.x;
    }
    gHtml->pen.runW = gHtml->cellPen.x - gHtml->cellPen.runX;
    gHtml->line[gHtml->lineLen] = 0;
    Layout_CellPlaceRun(*linePtr);
    gHtml->lineLen = 0;
    Layout_PenNewLine(&gHtml->cellPen, linePtr);
    Layout_NextLineEntry(linePtr);
    Html_NoteBottom(&gHtml->cellPen);
    Layout_CellAlign(cell);
}

/* Lays out text in a cell (Layout_Text's cell version, from the cell's
 * pen and wrapping at the cell's width); measuring a table, only the
 * cell's least and widest widths are noted. -1: nothing to lay out.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x007508E0
s32 Layout_CellText(u8 *text, HtmlLine **linePtr) {
    HtmlCell *cell;
    u8 *pos;
    u8 space;
    u16 indent;

    cell = &gHtml->cells[gHtml->curCell];
    pos = Layout_CellSkipSpaces(text);
    space = 0;
    indent = cell->indent;
    if (gHtml->measure != HTML_PASS_MEASURE) {
        if (*pos == 0) {
            return -1;
        }
        gHtml->paragraph = 0;
        for (; *pos != 0; pos++) {
            if (*pos == ' ' || *pos == '\t') {
                if (space != 0 && !(cell->flags & HTML_FLAG_PRE)) {
                    continue;
                }
            }
            if (*pos == ' ' || *pos == '\t') {
                space = 1;
            } else {
                space = 0;
            }
            if (gCharClass[*pos] & HTML_CHAR_SJIS_LEAD) {
                if (cell->flags == 0 && gHtml->cellPen.wrapW < gHtml->charW + (indent + gHtml->cellPen.x)) {
                    Layout_CellBreakLine(linePtr);
                }
                Layout_AddWideChar(&pos, &gHtml->cellPen);
                gHtml->cellPen.lineUsed += gHtml->charW;
            } else if (*pos == HTML_CHAR_NBSP) {
                if (gHtml->cellPen.wrapW < gHtml->halfW + (indent + gHtml->cellPen.x)) {
                    Layout_CellBreakLine(linePtr);
                }
                Layout_AddNbsp(&pos, &gHtml->cellPen);
                gHtml->cellPen.lineUsed += gHtml->halfW;
            } else {
                if (cell->flags == 0 && gHtml->cellPen.wrapW < gHtml->halfW + (indent + gHtml->cellPen.x)) {
                    Layout_CellBreakLine(linePtr);
                    pos = Layout_CellSkipSpaces(pos);
                    if (*pos == 0) {
                        break;
                    }
                }
                Layout_AddChar(&pos, &gHtml->cellPen);
                gHtml->cellPen.lineUsed += gHtml->halfW;
            }
            if (gHtml->measure == HTML_PASS_LAYOUT) {
                Html_MaxU16(&(*linePtr)->h, gHtml->charW);
            }
        }
    } else {
        for (; *pos != 0; pos++) {
            if (*pos == ' ' || *pos == '\t') {
                if (space != 0 && !(cell->flags & HTML_FLAG_PRE)) {
                    continue;
                }
            }
            if (*pos == ' ' || *pos == '\t') {
                space = 1;
            } else {
                space = 0;
            }
            if (gCharClass[*pos] & HTML_CHAR_SJIS_LEAD) {
                if (cell->flags == 0) {
                    Html_MaxU16(&cell->minW, indent + gHtml->charW);
                }
                gHtml->cellPenX += gHtml->charW;
                gHtml->cellPen.lineUsed += gHtml->charW;
                pos++;
            } else {
                if (cell->flags == 0) {
                    Html_MaxU16(&cell->minW, indent + gHtml->halfW);
                }
                gHtml->cellPenX += gHtml->halfW;
                gHtml->cellPen.lineUsed += gHtml->halfW;
            }
        }
        Html_MaxU16(&cell->maxW, indent + gHtml->cellPenX);
        if (cell->flags != 0) {
            Html_MaxU16(&cell->minW, cell->maxW);
        }
    }
    return 0;
}
