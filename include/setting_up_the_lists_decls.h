/* BOTH GAMES | include > setting_up_the_lists_decls.h */
#ifndef SETTING_UP_THE_LISTS_DECLS_H
#define SETTING_UP_THE_LISTS_DECLS_H

#include "common.h"
#include "capcom/browser.h"

/* The node arrays in the browser's work, as BrowserCache_Init points them out. */
extern BrowserPageNode *D_0023C074;
extern BrowserImgNode *D_0023C070;
extern BrowserNode *D_0023C06C;
extern u8 *D_0023C068;
extern u8 *BcImageBuf;
extern BrowserNode *BcRoute_cur; /* the history's current page */
extern u8 BcCurrentPage[0x14];
void Url_ClearBase(void);
void clear_form_query(void);

#endif
