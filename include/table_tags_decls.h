/* BOTH GAMES | include > table_tags_decls.h */
#ifndef TABLE_TAGS_DECLS_H
#define TABLE_TAGS_DECLS_H

#include "common.h"
#include "capcom/html.h"

void set_TABLE_data_1st(HtmlCell *table);
s32 set_TABLE_position(HtmlCell *table);
void set_TR_position(HtmlCell *row, HtmlCell *table);
void set_TH_TD_position(HtmlCell *cell, HtmlCell *row);
extern HtmlKeyword tr_align_dat[];
extern HtmlKeyword tr_valign_dat[];

#endif
