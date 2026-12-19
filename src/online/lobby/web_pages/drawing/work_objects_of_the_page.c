/* BOTH GAMES | online > lobby > web pages > drawing > work_objects_of_the_page.c */
/* NETWK.BIN: the work objects for the items of the browser's page.
   Each item of a page (text, picture, link or form field) is a work object. Page_AllocObjs takes up to 500 of them
   when a page is cleared and hides them until the parser fills them in. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

void *memset(void *dst, s32 c, u32 n);
void func_00560F80(void);

/* match: Page_AllocObjs comes out at optimisation level 4 only. */
#pragma optimization_level 4

/* Empties the page's texture list and takes up to 500 work objects for the page's items.
   Both games. */
void Page_AllocObjs(void) {
    u16 i;

    memset(D_0023C08C->texHandle, 0, sizeof(D_0023C08C->texHandle));
    memset(D_0023C08C->texWidth, 0, sizeof(D_0023C08C->texWidth));
    memset(D_0023C08C->texHeight, 0, sizeof(D_0023C08C->texHeight));
    for (i = 0; i < 500; i++) {
        if ((D_0023C08C->pageObj[i] = (s32)PageObj_Alloc(1, 0)) == 0) {
            break;
        }
        ((BrowserObj *)D_0023C08C->pageObj[i])->active = 0;
        ((BrowserObj *)D_0023C08C->pageObj[i])->tex = 0;
        ((BrowserObj *)D_0023C08C->pageObj[i])->update = (BrowserObjFunc)func_00560F80;
        ((BrowserObj *)D_0023C08C->pageObj[i])->draw = (BrowserObjFunc)func_00560F80;
        ((BrowserObj *)D_0023C08C->pageObj[i])->visible = 0;
        ((BrowserObj *)D_0023C08C->pageObj[i])->tex = 0;
        ((BrowserObj *)D_0023C08C->pageObj[i])->sub = 0;
    }
}
