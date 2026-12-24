/* BOTH GAMES | include > history_and_cache_decls.h */
#ifndef HISTORY_AND_CACHE_DECLS_H
#define HISTORY_AND_CACHE_DECLS_H

#include "common.h"
#include "capcom/browser.h"

extern u8 gPageLoadSerial[]; /* the load serial */
s32 load_png_texture(u8 *data, s32 size, s32 mode, u16 *w, u16 *h);
extern BrowserNode *BcRoute_cur; /* the history's current page */
extern u8 BcCurrentPage[]; /* the last navigation: enum BrowserNav */
s32 strlen(const char *s);

#endif
