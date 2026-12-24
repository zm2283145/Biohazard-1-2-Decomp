/* BOTH GAMES | include > tables_rows_and_cells_decls.h */
#ifndef TABLES_ROWS_AND_CELLS_DECLS_H
#define TABLES_ROWS_AND_CELLS_DECLS_H

#include "common.h"
#include "capcom/html.h"

void set_cell_valign_offset(HtmlCell *cell);
s32 check_rowspan_sub(HtmlCell *cell, HtmlCell *row, HtmlCell *above);
HtmlCell *Layout_CellAbove(HtmlCell *row);

#endif
