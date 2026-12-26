/* BOTH GAMES | online > lobby > web pages > page layout > cell_widths.c */
/* NETWK.BIN: the widths of a table's columns: measuring what is in the cells and sharing out the room.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_cells.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "html_math.h"
#include "capcom/arena.h"
#include "capcom/browser.h"
#include "capcom/libc.h"

void Layout_SpreadColumns(HtmlCell *table, HtmlCol *minCols, HtmlCol *maxCols, s32 n);

/* match: built at optimization level 4; without the pragma this function compiles differently. */
#pragma push
#pragma optimization_level 4
/* The cell of the row above in the same column that spans down into this
 * row (ROWSPAN >= 2), or NULL.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x0074D9C0
// src: MH1 0x00606000
HtmlCell *Layout_CellAbove(HtmlCell *cell) {
    HtmlCell *walk;
    u8 col;

    if (cell->above == NULL) {
        return NULL;
    }
    walk = cell->above->first;
    if (walk == NULL) {
        return NULL;
    }
    col = cell->colNo;
    do {
        if (walk->colNo == col) {
            return (walk->rowSpan > 1) ? walk : NULL;
        }
        walk = walk->next;
    } while (walk != NULL);
    return NULL;
}

/* Merges a row's column edges into the table's (both n long): a fixed
 * (WIDTH) edge wins, and the columns after a moved edge move with it.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x0074EDD0
void Layout_MergeColumns(HtmlCol *acc, HtmlCol *row, s32 n) {
    s32 i;
    s32 j;
    u16 shift;

    for (i = 0; i < n; i++) {
        if (acc[i].flags & HTML_SIZE_WIDTH) {
            if (row[i].flags & HTML_SIZE_WIDTH) {
                if (acc[i].x < row[i].x) {
                    shift = row[i].x - acc[i].x;
                    for (j = i; j < n; j++) {
                        acc[j].x += shift;
                    }
                } else if (row[i].x < acc[i].x && !(row[i].flags & HTML_SIZE_SPANNED)) {
                    shift = acc[i].x - row[i].x;
                    for (j = i; j < n; j++) {
                        row[j].x += shift;
                    }
                }
            } else {
                if (acc[i].x < row[i].x) {
                    shift = row[i].x - acc[i].x;
                    for (j = i; j < n; j++) {
                        if (row[j].flags & HTML_SIZE_WIDTH) {
                            break;
                        }
                        row[j].x -= shift;
                    }
                } else if (row[i].x < acc[i].x && !(row[i].flags & HTML_SIZE_SPANNED)) {
                    shift = acc[i].x - row[i].x;
                    for (j = i; j < n; j++) {
                        row[j].x += shift;
                    }
                }
            }
        } else {
            if (row[i].flags & HTML_SIZE_WIDTH) {
                if (acc[i].x < row[i].x) {
                    acc[i].x += (u16)(row[i].x - acc[i].x);
                    for (j = i + 1; j < n; j++) {
                        if (acc[j].x >= acc[j - 1].x) {
                            break;
                        }
                        if (acc[j].flags & HTML_SIZE_WIDTH) {
                            shift = acc[j - 1].x - acc[j].x;
                            for (; j < n; j++) {
                                acc[j].x += shift;
                            }
                            break;
                        }
                        acc[j].x = acc[j - 1].x;
                    }
                    acc[i].flags = row[i].flags;
                } else if (row[i].x < acc[i].x) {
                    shift = acc[i].x - row[i].x;
                    for (j = i; j < n; j++) {
                        if (acc[j].flags & HTML_SIZE_WIDTH) {
                            break;
                        }
                        acc[j].x -= shift;
                    }
                    acc[i].flags = row[i].flags;
                }
            } else {
                if (acc[i].x < row[i].x) {
                    shift = row[i].x - acc[i].x;
                    for (j = i; j < n; j++) {
                        acc[j].x += shift;
                    }
                } else if (row[i].x < acc[i].x && !(row[i].flags & HTML_SIZE_SPANNED)) {
                    shift = acc[i].x - row[i].x;
                    for (j = i; j < n; j++) {
                        row[j].x += shift;
                    }
                }
            }
        }
    }
}

/* From a table's first row, on the pass given by measure: works out the column widths from what is in the cells, sets
   each cell's place and width, and returns the columns' total width; else returns 0.
   File 1 JP/US + File 2 only.
   Both games. */
u16 Layout_MeasureColumns(HtmlCell *row, s32 measure) {
    HtmlCol minCols[HTML_COLS];
    HtmlCol maxCols[HTML_COLS];
    HtmlCol rowMin[HTML_COLS];
    HtmlCol rowMax[HTML_COLS];
    HtmlCell *curRow;
    s32 n;
    u16 xmin;
    u16 spanMin;
    u16 xmax;
    u16 spanMax;
    HtmlCell *cell;
    s32 i;
    s32 k;
    u16 wmin;
    u16 wmax;
    u16 x;

    if (gHtml->measure != measure) {
        return 0;
    }
    if (row->rowNo != 0) {
        return 0;
    }
    memset(minCols, 0, sizeof(minCols));
    memset(maxCols, 0, sizeof(maxCols));
    curRow = row;
    n = 0;
    do {
        memset(rowMin, 0, sizeof(rowMin));
        memset(rowMax, 0, sizeof(rowMax));
        i = 0;
        xmin = xmax = 0;
        cell = curRow->first;
        if (cell != NULL) {
            do {
                if (cell->colSpan > 1) {
                    wmin = wmax = 0;
                    spanMin = cell->minW;
                    spanMax = cell->maxW;
                    if (spanMin) {
                        wmin = (cell->minW - (cell->colSpan - 1) * (cell->spacing + cell->padding * 2)) / cell->colSpan;
                    }
                    if (spanMax) {
                        wmax = (spanMax - (cell->colSpan - 1) * (cell->spacing + cell->padding * 2)) / cell->colSpan;
                    }
                    if (wmin > wmax || (cell->sizeFlags & HTML_SIZE_WIDTH)) {
                        wmax = wmin;
                        spanMax = spanMin;
                    }
                    spanMin += xmin;
                    spanMax += xmax;
                    for (k = 0; k < cell->colSpan - 1; k++) {
                        xmin += (u16)(wmin + (row->spacing + row->padding * 2));
                        xmax += (u16)(wmax + (row->spacing + row->padding * 2));
                        rowMin[i].x = xmin;
                        rowMin[i].flags = HTML_SIZE_SPANNED;
                        rowMax[i].x = xmax;
                        rowMax[i].flags = cell->sizeFlags | HTML_SIZE_SPANNED;
                        cell = cell->next;
                        if (cell == NULL) {
                            return 0;
                        }
                        if (++i >= HTML_COLS) {
                            return 0;
                        }
                    }
                    xmin = spanMin + (row->spacing + row->padding * 2);
                    rowMin[i].x = xmin;
                    rowMin[i].flags = cell->sizeFlags;
                    xmax = spanMax + (row->spacing + row->padding * 2);
                    rowMax[i].x = xmax;
                    rowMax[i].flags = cell->sizeFlags;
                } else {
                    wmin = cell->minW + (row->spacing + row->padding * 2);
                    wmax = cell->maxW + (row->spacing + row->padding * 2);
                    if (wmin > wmax || (cell->sizeFlags & HTML_SIZE_WIDTH)) {
                        wmax = wmin;
                    }
                    xmin += wmin;
                    xmax += wmax;
                    rowMin[i].x = xmin;
                    rowMin[i].flags = HTML_SIZE_WIDTH;
                    rowMax[i].x = xmax;
                    rowMax[i].flags = cell->sizeFlags;
                }
                if (++i >= HTML_COLS) {
                    return 0;
                }
                cell = cell->next;
            } while (cell != NULL);
        }
        if (n < i) {
            n = i;
        }
        Layout_MergeColumns(minCols, rowMin, n);
        Layout_MergeColumns(maxCols, rowMax, n);
        curRow = curRow->next;
    } while (curRow != NULL);
    Layout_SpreadColumns(row->parent, minCols, maxCols, n);
    curRow = row;
    do {
        i = 0;
        x = 0;
        cell = curRow->first;
        if (cell != NULL) {
            xmin = cell->x;
            do {
                if (cell->colSpan) {
                    i += cell->colSpan - 1;
                }
                cell->x = xmin;
                cell->w = minCols[i].x - x - (row->spacing + row->padding * 2);
                xmin += (u16)(minCols[i].x - x);
                x = minCols[i].x;
                if (cell->colSpan) {
                    for (k = 0; k < cell->colSpan - 1; k++) {
                        if (cell->next == NULL) {
                            break;
                        }
                        cell = cell->next;
                    }
                }
                cell = cell->next;
                i++;
            } while (cell != NULL);
        }
        curRow = curRow->next;
    } while (curRow != NULL);
    return minCols[n - 1].x;
}

/* Places a form field w wide in the current table cell: while the page is measured, adds the field's box to the cell's
   widest and narrowest widths; after that, lays the field out.
   File 1 JP/US + File 2 only.
   Both games. */
void Layout_CellInput(u16 w) {
    u16 base = 0;
    u16 x;
    HtmlCell *cell;
    u16 boxW = 0;
    u16 ind;

    cell = &gHtml->cells[gHtml->curCell];
    if (gHtml->measure != HTML_PASS_MEASURE) {
        x = cell->indent + gHtml->cellPen.runX;
        /* FAKEMATCH: base is already 0, so this test and its store change
         * nothing, and the compiler drops them. The branch they leave makes
         * it keep base in a register instead of folding the 0, and read
         * gHtml again for runY and &cellPen.x, as the game's code does. The
         * other cell functions set base from the cell's valignY here; this
         * one's real value isn't known. */
        if (gHtml->measure == HTML_PASS_DRAW) {
            base = 0;
        }
        Layout_Input(x, base + gHtml->cellPen.runY, &gHtml->cellPen.runX, &gHtml->cellPen.x, w);
        return;
    }
    ind = cell->indent;
    switch (gHtml->input.type) {
    case HTML_INPUT_TEXT:
    case HTML_INPUT_PASSWORD:
        if (w < 8) {
            w = 8;
        }
        boxW = w * 8 + 8;
        break;
    case HTML_INPUT_SUBMIT:
    case HTML_INPUT_RESET:
        if (w < 2) {
            w = 2;
        }
        boxW = w * 8 + 8;
        break;
    case HTML_INPUT_RADIO:
    case HTML_INPUT_CHECKBOX:
        boxW = 20;
        break;
    case HTML_INPUT_IMAGE:
        boxW = w;
        break;
    }
    gHtml->cellPenX += boxW;
    gHtml->cellPen.lineUsed = 1;
    if (cell->maxW < ind + gHtml->cellPenX) {
        cell->maxW = ind + gHtml->cellPenX;
    }
    if (cell->flags & HTML_FLAG_NOWRAP) {
        if (cell->minW < cell->maxW) {
            cell->minW = cell->maxW;
        }
    } else if (cell->minW < ind + boxW) {
        cell->minW = ind + boxW;
    }
}

/* MH2's Layout_SpreadColumns: gives a table's spare width to its columns by their widest and narrowest content.
   File 1 JP/US + File 2 only.
   Both games. */
void Layout_SpreadColumns(HtmlCell *table, HtmlCol *minCols, HtmlCol *maxCols, s32 n) {
    u16 widest;
    u16 least;
    u8 cnt;
    u16 room;
    u16 minW[HTML_COLS];
    u16 share;
    u16 used;
    u16 prevMax;
    u16 given;
    u16 maxW[HTML_COLS];
    u16 total;
    u16 prevMin;
    s32 i;

    total = 0;
    if (!(table->sizeFlags & HTML_SIZE_WIDTH)) {
        table->w = maxCols[n - 1].x + (table->border + table->spacing) * 2;
    }
    room = table->w - (table->border + table->spacing) * 2;
    if (minCols[n - 1].x == 0) {
        return;
    }
    least = minCols[n - 1].x - table->spacing;
    if (room <= least) {
        return;
    }
    share = room - least;
    room = share;
    prevMin = prevMax = 0;
    for (i = 0; i < n; i++) {
        if (prevMin < minCols[i].x) {
            minW[i] = minCols[i].x - prevMin;
        } else {
            minW[i] = 0;
        }
        prevMin = minCols[i].x;
        if (prevMax < maxCols[i].x) {
            maxW[i] = maxCols[i].x - prevMax;
        } else {
            maxW[i] = 0;
        }
        prevMax = maxCols[i].x;
    }
    for (i = 0; i < n; i++) {
        if (minW[i] <= maxW[i]) {
            total += maxW[i];
        }
    }
    if (total == 0) {
        total = n;
    }
    cnt = 0;
    used = given = 0;
    for (i = 0; i < n; i++) {
        widest = maxW[i];
        if (minW[i] <= widest) {
            share = room - (total - widest) * room / total;
            /* match: the new width is written out each time; kept in a local, the two stores to minW[i] take the
               same address register (here and in the loop below) */
            if (widest <= share + minW[i]) {
                used += (u16)(share + minW[i] - widest);
                minW[i] = widest;
            } else if (share != 0) {
                minW[i] += share;
                cnt++;
                given += widest;
            }
        }
    }
    while (used != 0 && cnt != 0) {
        total = given;
        room = used;
        if (total == 0) {
            total = cnt;
        }
        cnt = 0;
        used = 0;
        given = 0;
        for (i = 0; i < n; i++) {
            widest = maxW[i];
            if (minW[i] < widest) {
                share = room - (total - widest) * room / total;
                if (widest <= share + minW[i]) {
                    used += (u16)(share + minW[i] - widest);
                    minW[i] = widest;
                } else if (share != 0) {
                    minW[i] += share;
                    cnt++;
                    given += widest;
                }
            }
        }
    }
    if (used != 0) {
        total = 0;
        for (i = 0; i < n; i++) {
            if (!(maxCols[i].flags & HTML_SIZE_NO_GROW)) {
                total += maxW[i];
            }
        }
        if (total == 0) {
            total = n;
        }
        for (i = 0; i < n; i++) {
            if (!(maxCols[i].flags & HTML_SIZE_NO_GROW)) {
                minW[i] += (u16)(used - (total - maxW[i]) * used / total);
            }
        }
    }
    for (i = 0, total = 0; i < n; i++) {
        total += minW[i];
        minCols[i].x = total;
    }
}

#pragma pop
