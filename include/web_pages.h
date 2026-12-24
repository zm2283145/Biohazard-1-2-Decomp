/* BOTH GAMES | include > web_pages.h */
/* The lobby's web browser (the web_pages folders): the blocks of its work that most of its files reach. Their types are
   capcom/browser.h's BrowserState and BrowserSub. */
#ifndef WEB_PAGES_H
#define WEB_PAGES_H

#include "common.h"

extern struct BrowserState *gBrowserState; /* the browser's state, in its work (capcom/browser.h) */
extern struct BrowserSub *gBrowserSub;     /* the dialogs' state, in its work (capcom/browser.h) */
extern struct RegRecord *gPersonalDataEdit; /* the registration record being edited (capcom/browser.h) */

#endif
