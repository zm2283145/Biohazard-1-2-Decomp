/* BOTH GAMES | online > lobby > web pages > loading and cache > setting_up_the_lists.c */
/* NETWK.BIN: sets up the browser's node lists.
   One function, BrowserCache_Init, run when the browser opens: it clears the four arrays of nodes in the browser's
   work (pages, pictures, history, requests), links each array into a chain of free nodes and hands every page node one
   of the three page buffers. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "collection_f2.h"
#include "setting_up_the_lists_decls.h"


/* Empties the browser's page, image, history and request lists and links their free nodes.
   File 1 JP/US + File 2 only.
   Both games. */
#ifdef VERSION_F1_US
extern s8 D_us_0067C230;
#endif
void BrowserCache_Init(void) {
    s32 i;

    D_0023C074 = (BrowserPageNode *)gBrowserWork->pageNodes;
    D_0023C070 = (BrowserImgNode *)gBrowserWork->imgNodes;
    D_0023C06C = (BrowserNode *)gBrowserWork->histNodes;
    D_0023C068 = (u8 *)gBrowserWork->reqNodes;
    BcImageBuf = gBrowserWork->connBuf;
    memset(D_0023C074, 0, sizeof(gBrowserWork->pageNodes));
    *(BrowserPageNode **)gBrowserWork->pageList = D_0023C074;
    for (i = 0; i < 2; i++) {
        D_0023C074[i].node.next = &D_0023C074[i + 1].node;
    }
    for (i = 0; i < 3; i++) {
        D_0023C074[i].buf = gBrowserWork->pageBuf[i];
    }
    memset(D_0023C070, 0, sizeof(gBrowserWork->imgNodes));
    *(BrowserImgNode **)gBrowserWork->imgList = D_0023C070;
    for (i = 0; i < 31; i++) {
        D_0023C070[i].node.next = &D_0023C070[i + 1].node;
    }
    memset(D_0023C06C, 0, sizeof(gBrowserWork->histNodes));
    *(BrowserNode **)gBrowserWork->histList = D_0023C06C;
    BcRoute_cur = D_0023C06C;
    for (i = 0; i < 31; i++) {
        D_0023C06C[i].next = &D_0023C06C[i + 1];
    }
    memset(gBrowserWork->reqNodes, 0, sizeof(gBrowserWork->reqNodes));
    *(u8 **)gBrowserWork->reqList = (u8 *)gBrowserWork->reqNodes;
    for (i = 0; i < 19; i++) {
        gBrowserWork->reqNodes[i].next = &gBrowserWork->reqNodes[i + 1];
    }
    memset(BcCurrentPage, 0, sizeof(BcCurrentPage));
    Url_ClearBase();
    clear_form_query();
#ifdef VERSION_F1_US
    D_us_0067C230 = 0;
#endif
}
