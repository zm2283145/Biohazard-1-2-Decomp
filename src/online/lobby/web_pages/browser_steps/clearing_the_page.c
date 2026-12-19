/* BOTH GAMES | online > lobby > web pages > browser steps > clearing_the_page.c */
/* NETWK.BIN: the browser clears its page before a new one is loaded.

   Page_New is not in a step table: the steps call it before a new page loads. */
#define gBrowserState D_0023C090
#include "capcom/common_9.h"
#include "libc/string_3.h"
#include "capcom/browser.h"
#include "capcom/render_state.h"
#include "netwk_browser.h"


extern char D_005F2F80[];       /* "" */
void Page_FreeObjs(void);
void Page_AllocObjs(void);
int stockTitle(char *s);
int Render_ApplyState(u8 state, u32 value);

/* Empties the browser's page so a new one can be loaded (Capcom's name Page_New means "a new, empty page"): the
   keyboard text, the page's objects, textures and draw commands, the title, the scroll position and the focus; the
   page's view is set to full size and its kind to none. The browser's colours 2 to 15 are cleared as well. The four
   BsSetRenderState calls at the end do nothing: it passes on only states 1 and RS_BG_COLOR.
   Both games. */
// src: MH2 0x007330C0
void Page_New(void) {
    u16 i;

    memset(D_0023C08C->kbdText, 0, sizeof(D_0023C08C->kbdText));
    memset(D_0023C08C->urlWork, 0, 4);
    memset(D_0023C08C->texHandle, 0, sizeof(D_0023C08C->texHandle));
    Page_FreeObjs();
    Page_AllocObjs();
    memset(D_0023C08C->cmdBuf, 0, sizeof(D_0023C08C->cmdBuf));
    D_0023C08C->cmdPtr = D_0023C08C->cmdBuf;
    *D_0023C08C->cmdBuf = 0;
    D_0023C08C->cmdPtr++;
    for (i = 2; i < 16; i++) {
        memset(&D_0023C08C->colors[i], 0, sizeof(NetBsColor));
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
    D_0023C08C->focus = 0;
    D_0023C08C->texCount = 0;
    BsSetRenderState(RS_ALPHA_REF, 0xFF000000);
    BsSetRenderState(RS_ALPHA_TEST, 5);
    BsSetRenderState(RS_BLEND, 1);
    BsSetRenderState(RS_TEX_FILTER, 0x10000);
}

/* BsSetRenderState: lobby web browser, set render state.
   Passes the render states 1 and RS_BG_COLOR on to the graphics library (as a byte) and returns its result; it
   ignores any other state and answers 1. The browser's drawing asks for states the library may not have, and this
   keeps them out.
   Both games. */
int BsSetRenderState(s32 state, u32 value) {
    if (state != RS_BG_COLOR && state != 1) {
        return 1;
    }
    return Render_ApplyState(state, value);
}
