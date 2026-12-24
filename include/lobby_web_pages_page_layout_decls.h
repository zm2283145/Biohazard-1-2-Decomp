/* BOTH GAMES | include > lobby_web_pages_page_layout_decls.h */
#ifndef LOBBY_WEB_PAGES_PAGE_LAYOUT_DECLS_H
#define LOBBY_WEB_PAGES_PAGE_LAYOUT_DECLS_H

#include "common.h"
#include "capcom/html.h"

u8 Html_MapKeyCode(u8 *key);
void Page_SetMargins(u8 frontLabel, u8 scroll);
s32 continue_rowspan_cells(void);
void start_row_layout(HtmlCell *row, HtmlCell *table);
void start_cell_layout(HtmlCell *cell, HtmlCell *row);
void position_cell_pen(HtmlCell *cell, HtmlCell *row);
extern const char gHtmlMapNoSrc[1];

#endif
