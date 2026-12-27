/* BOTH GAMES | online > lobby > web pages > pictures > page_textures.c */
/* NETWK.BIN: the textures of a page, and the browser's own pictures.

   Mostly from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_urls.c.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_parse.c. */
#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "netwk_browser.h"
#include "capcom/html.h"
#include "netwk_ext_decls.h"
#include "netwk_lobby_screens.h"
#include "ui_page_cb.h"
#include "page_textures_decls.h"

s32 gfx_decode_image_dispatch(char *name, s32 work, s32 format, s32 d);
void rescache_alloc_load_variantA(s32 id, s32 work);
void rescache_alloc_load_variantB(s32 id, s32 work);

#pragma push
/* match: the function below comes out at optimisation level 4 only. */
#pragma optimization_level 4

#ifdef VERSION_F2
char gPathNowConnecting[32] = "DATA\\ROM\\NETWK\\NOW_CON.BMP";

char gPathNowConnectingB[32] = "DATA\\ROM\\NETWK\\NOW_CONB.BMP";

char gPathBrowserSkin[32] = "DATA\\ROM\\NETWK\\BS_SKIN.TM2";

char gPathBrowserFocus[32] = "DATA\\ROM\\NETWK\\BS_FOCUS.TM2";

char gPathBrowserFrame[32] = "DATA\\ROM\\NETWK\\BS_FRAME.TM2";
#else
char gPathNowConnecting[48] = "DATA\\ROM\\NETWK\\HTML\\IMG\\NOW_CON.BMP";

char gPathNowConnectingB[48] = "DATA\\ROM\\NETWK\\HTML\\IMG\\NOW_CONB.BMP";

char gPathBrowserSkin[48] = "DATA\\ROM\\NETWK\\HTML\\IMG\\BS_SKIN.TM2";

char gPathBrowserFocus[48] = "DATA\\ROM\\NETWK\\HTML\\IMG\\BS_FOCUS.TM2";

char gPathBrowserFrame[48] = "DATA\\ROM\\NETWK\\HTML\\IMG\\BS_FRAME.TM2";
#endif

/* Releases the cached textures the page holds.
   File 1 JP/US + File 2 only.
   Both games. */
void release_page_textures(void) {
    s32 i;

    for (i = 0; i < gBrowserWork->pageTexCount; i++) {
        if (gBrowserWork->pageTex[i] != 0) {
            rescache2_release_by_handle(gBrowserWork->pageTex[i]);
            gBrowserWork->pageTex[i] = 0;
        }
    }
    gBrowserWork->pageTexCount = 0;
}

#pragma pop

/* Page texture i, or -1 when there is no such one.
   File 1 JP/US + File 2 only.
   Both games. */
u32 PageTex_Get(s8 i) {
    if (i < 0 || gBrowserWork->pageTexCount <= i) {
        return -1;
    }
    return gBrowserWork->pageTex[i];
}

/* Decodes the picture name into the work buffer and files it as the next page texture (up to 0x80), kind 0 or 1.
   File 1 JP/US + File 2 only.
   Both games. */
void PageTex_Add(char *name, s32 kind) {
    s32 work;
    u32 tex;

    if (gBrowserWork->pageTexCount != 0x80) {
        work = gOptionsWorkMemory[0];
        gfx_decode_image_dispatch(name, work, 0x10001, 0);
        switch (kind) {
        case 0:
            rescache_alloc_load_variantA(gBrowserWork->pageTexCount + 0x5000, work);
            break;
        case 1:
            rescache_alloc_load_variantB(gBrowserWork->pageTexCount + 0x5000, work);
            break;
        }
        tex = rescache_lookup_current(gBrowserWork->pageTexCount + 0x5000);
        gBrowserWork->pageTex[gBrowserWork->pageTexCount] = tex;
        gBrowserWork->pageTexCount++;
    }
}

/* Loads the browser's own pictures: the pair every page needs (mode 1 or 2), or one of the two further sets.
   File 1 JP/US + File 2 only.
   Both games. */
void load_browser_static_graphics(s32 mode) {
    switch (mode) {
    case 1:
        PageTex_Add(gPathNowConnecting, 1);
        PageTex_Add(gPathNowConnectingB, 1);
        break;
    case 2:
        PageTex_Add(gPathNowConnecting, 1);
        PageTex_Add(gPathNowConnectingB, 1);
        break;
    case 3:
        PageTex_Add(gPathBrowserSkin, 0);
        break;
    case 4:
        PageTex_Add(gPathBrowserFocus, 0);
        PageTex_Add(gPathBrowserFrame, 0);
        break;
    }
}
