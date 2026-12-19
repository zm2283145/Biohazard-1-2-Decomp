/* BOTH GAMES | online > lobby > web pages > loading and cache > setting_up_the_lists.c */
/* NETWK.BIN: sets up the browser's node lists.
   One function, BrowserCache_Init, run when the browser opens: it clears the four arrays of nodes in the browser's
   work (pages, pictures, history, requests), links each array into a chain of free nodes and hands every page node one
   of the three page buffers. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

#define gBrowserWork D_0023C08C       /* the browser's work area (NetBrowserWork) */

/* The node arrays in the browser's work, as BrowserCache_Init points them out. */
extern BrowserPageNode *D_0023C074;
extern BrowserImgNode *D_0023C070;
extern BrowserNode *D_0023C06C;
extern u8 *D_0023C068;
extern u8 *D_0023C064;
extern BrowserNode *BcRoute_cur;     /* the history's current page */
extern u8 BcCurrentPage[0x14];

void *memset(void *, int, u32);
void clear_browser_base_url_scratch_buffer(void);
void clear_form_query(void);

/* Empties the browser's page, image, history and request lists and links their free nodes.
   Both games. */
void BrowserCache_Init(void) {
    s32 i;

    D_0023C074 = (BrowserPageNode *)gBrowserWork->pageNodes;
    D_0023C070 = (BrowserImgNode *)gBrowserWork->imgNodes;
    D_0023C06C = (BrowserNode *)gBrowserWork->histNodes;
    D_0023C068 = (u8 *)gBrowserWork->reqNodes;
    D_0023C064 = gBrowserWork->connBuf;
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
    clear_browser_base_url_scratch_buffer();
    clear_form_query();
}
