/* BOTH GAMES | online > lobby > web pages > browser steps > clearing_the_page.c */
/* NETWK.BIN: the browser clears its page before a new one is loaded.

   Page_New is not in a step table: the steps call it before a new page loads. */
#include "capcom/common_9.h"
#include "libc/string_3.h"
#include "capcom/browser.h"
#include "capcom/render_state.h"
#include "netwk_browser.h"
#include "netwk_ext_decls.h"
#include "clearing_the_page_decls.h"
#include "clearing_the_page_externs.h"
int stockTitle(char *s);

char D_005F2F80[32] =
    "\0\0\0\0\0\0\0\0"
    "afs://02/0";

/* Empties the browser's page so a new one can be loaded (Capcom's name Page_New means "a new, empty page"): the
   keyboard text, the page's objects, textures and draw commands, the title, the scroll position and the focus; the
   page's view is set to full size and its kind to none. The browser's colours 2 to 15 are cleared as well. The four
   BsSetRenderState calls at the end do nothing: it passes on only states 1 and RS_BG_COLOR.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x007330C0
void Page_New(void) {
    u16 i;

    memset(gBrowserWork->kbdText, 0, sizeof(gBrowserWork->kbdText));
    memset(gBrowserWork->urlWork, 0, 4);
    memset(gBrowserWork->texHandle, 0, sizeof(gBrowserWork->texHandle));
    Page_FreeObjs();
    Page_AllocObjs();
    memset(gBrowserWork->cmdBuf, 0, sizeof(gBrowserWork->cmdBuf));
    gBrowserWork->cmdPtr = gBrowserWork->cmdBuf;
    *gBrowserWork->cmdBuf = 0;
    gBrowserWork->cmdPtr++;
    for (i = 2; i < 16; i++) {
        memset(&gBrowserWork->colors[i], 0, sizeof(NetBsColor));
    }
    stockTitle(D_005F2F80);
    gBrowserState->styleWait = 30;
    gBrowserState->imgCount = 0;
    gBrowserState->vScroll = 0;
    gBrowserState->hScroll = 0;
    gBrowserState->x = 0;
    gBrowserState->y = 0;
    gBrowserState->pageW = PAGE_VIEW_W;
    gBrowserState->pageH = PAGE_VIEW_H;
    gBrowserState->pageKind = PAGE_KIND_NONE;
    gBrowserWork->focus = 0;
    gBrowserWork->texCount = 0;
    BsSetRenderState(RS_ALPHA_REF, 0xFF000000);
    BsSetRenderState(RS_ALPHA_TEST, 5);
    BsSetRenderState(RS_BLEND, 1);
    BsSetRenderState(RS_TEX_FILTER, 0x10000);
}

/* BsSetRenderState: lobby web browser, set render state.
   Passes the render states 1 and RS_BG_COLOR on to the graphics library (as a byte) and returns its result; it
   ignores any other state and answers 1. The browser's drawing asks for states the library may not have, and this
   keeps them out.
   File 1 JP/US + File 2 only.
   Both games. */
int BsSetRenderState(s32 state, u32 value) {
    if (state != RS_BG_COLOR && state != 1) {
        return 1;
    }
    return Render_ApplyState(state, value);
}
