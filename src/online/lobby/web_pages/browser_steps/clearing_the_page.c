/* BOTH GAMES | online > lobby > web pages > browser steps > clearing_the_page.c */
/* NETWK.BIN: the browser clears its page before a new one is loaded. */
#define gBrowserState D_0023C090
#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

extern char D_005F2F80[];       /* "" */
void *memset(void *dst, s32 c, u32 n);
void Page_FreeObjs(void);
void Page_AllocObjs(void);
int stockTitle(char *s);
int BsSetRenderState(s32 state, u32 value);

/* Clears the keyboard text, the page's objects, textures and draw commands (an empty title first), the page's view
 * (at 0, 0, 0x248 by 0x17C), its kind and the focus. Same steps and order as
 * MH2's Page_New (mh2-decomp src/lobby/portal_steps.c), with the browser's palettes 2 to 15 cleared as well. The
 * four BsSetRenderState calls at the end do nothing: it passes on only states 1 and 0x14. */
// src: MH2 0x007330C0
void Page_New(void) {
    u16 i;

    memset(D_0023C08C->kbdText, 0, sizeof(D_0023C08C->kbdText));
    memset(D_0023C08C->unk4F97C, 0, 4);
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
    BsSetRenderState(0x60, 0xFF000000);
    BsSetRenderState(0x5F, 5);
    BsSetRenderState(0x5E, 1);
    BsSetRenderState(0x63, 0x10000);
}

int func_00195970(u8 state, u32 value);

/* Passes the render states 1 and 0x14 on to the graphics library (as its byte) and returns its result; any other
 * state is left alone and answers 1. */
int BsSetRenderState(s32 state, u32 value) {
    if (state != 0x14 && state != 1) {
        return 1;
    }
    return func_00195970(state, value);
}
