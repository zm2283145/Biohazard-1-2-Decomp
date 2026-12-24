/* BOTH GAMES | include > list_cursor_and_entries_decls.h */
#ifndef LIST_CURSOR_AND_ENTRIES_DECLS_H
#define LIST_CURSOR_AND_ENTRIES_DECLS_H

#include "common.h"

extern u8 gParserCharClass[];
typedef struct ListName {
char name[0xD];
char text[0xF7];
} ListName;
typedef struct ListState {
s32 state;
u8 _pad04[0x100];
} ListState;
extern ListName gAccountList[];
extern ListState D_0068BB70[];
extern u8 gAccountCount;
extern char gStrOk[];  /* "OK" */
extern char gStr00[];  /* "00" */
void set_csv_block_kind(u8 kind);
s32 Html_ReadQuotedText(char *dst, s32 max);
/* match: Html_Csv passes the entry's number as a signed byte; the function itself takes it unsigned */
void AccountForm_SetText(s8 kind, s8 index, const char *text);

#endif
