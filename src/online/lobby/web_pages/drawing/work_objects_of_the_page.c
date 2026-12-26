/* BOTH GAMES | online > lobby > web pages > drawing > work_objects_of_the_page.c */
/* NETWK.BIN: the work objects for the items of the browser's page.
   Each item of a page (text, picture, link or form field) is a work object. Page_AllocObjs takes up to 500 of them
   when a page is cleared and hides them until the parser fills them in. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "lobby_talking_to_the_server_decls.h"


/* match: Page_AllocObjs comes out at optimisation level 4 only. */
#pragma optimization_level 4

/* Empties the page's texture list and takes up to 500 work objects for the page's items.
   File 1 JP/US + File 2 only.
   Both games. */
void Page_AllocObjs(void) {
    u16 i;

    memset(gBrowserWork->texHandle, 0, sizeof(gBrowserWork->texHandle));
    memset(gBrowserWork->texWidth, 0, sizeof(gBrowserWork->texWidth));
    memset(gBrowserWork->texHeight, 0, sizeof(gBrowserWork->texHeight));
    for (i = 0; i < 500; i++) {
        if ((gBrowserWork->pageObj[i] = (s32)PageObj_Alloc(1, 0)) == 0) {
            break;
        }
        ((BrowserObj *)gBrowserWork->pageObj[i])->active = 0;
        ((BrowserObj *)gBrowserWork->pageObj[i])->tex = 0;
        ((BrowserObj *)gBrowserWork->pageObj[i])->update = (BrowserObjFunc)func_00560F80;
        ((BrowserObj *)gBrowserWork->pageObj[i])->draw = (BrowserObjFunc)func_00560F80;
        ((BrowserObj *)gBrowserWork->pageObj[i])->visible = 0;
        ((BrowserObj *)gBrowserWork->pageObj[i])->tex = 0;
        ((BrowserObj *)gBrowserWork->pageObj[i])->sub = 0;
    }
}
