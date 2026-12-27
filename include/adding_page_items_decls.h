/* BOTH GAMES | include > adding_page_items_decls.h */
#ifndef ADDING_PAGE_ITEMS_DECLS_H
#define ADDING_PAGE_ITEMS_DECLS_H

#include "common.h"
#include "capcom/browser.h"

void BsUrlBaseSet(char *url);
/* match: AppendWork was built against this declaration: with the definition's (s32, s32) its call loads the flag
   through a spare register */
u8 Browser_ColorSlot(u32 color, u8 flag);
extern char *gBrowserAccount; /* the MMBB data (MmbbData) */
extern const u8 kEmptyString[]; /* "" */
extern char D_005F3490[]; /* " " */
extern char D_005F3498[]; /* a double-byte space */
extern const char gAnchorNameFormat[8]; /* "#%s" */
void stockStartPulldown(u8 *name);
void draw_table_cell(u16 x, u16 y, u16 right, u16 bottom, u8 size, s32 color, u8 border, s32 borderColor,
u8 *background);

extern u8 gAttrCharClass[]; /* the character classes: bit 1 is white space */
void stockMiddlePulldown(u8 *name, char *value, u8 selected);

#endif
