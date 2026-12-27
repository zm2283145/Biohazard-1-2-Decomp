/* BOTH GAMES | online > lobby > web pages > browser steps > starting.c */
/* NETWK.BIN: starting the browser.
   One function, run once when the browser opens: it clears the work area and the lists, points the browser's state
   blocks into it, sets the default page style and loads the dictionary and the first picture.

   Browser_Start is not in a step table: the lobby calls it once, when the browser opens. */

#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/html.h"
#include "capcom/browser.h"
#include "online_lobby_menus_decls.h"
#include "netwk_ext_decls.h"
#include "netwk_ext_decls.h"
#include "lobby_web_pages_browser_steps_decls.h"
#include "online_lobby_web_pages_decls.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "lobby_web_pages_page_layout_decls.h"
#include "lobby_web_pages_reading_html_decls.h"
#include "online_secure_web_decls.h"
#include "starting_decls.h"
#include "watching_the_connection_decls.h"


void *memset(void *, int, u32);
s32 gfx_decode_image_dispatch(u8 *source, s32 to, s32 flags, s32);
#ifdef VERSION_F1_US
extern s32 us_D_002B8480;   /* US File 1 only (SLUS_207.65 0x2B8480, in the main program): set to 1 when the browser
                               starts in any mode but 1 */
#endif

#ifdef VERSION_F2
u8 gPathKanjiDictionary[32] = {
    0x64, 0x61, 0x74, 0x61, 0x2F, 0x72, 0x6F, 0x6D, 0x2F, 0x6E, 0x65, 0x74, 0x77, 0x6B, 0x2F, 0x62, 0x69, 0x6F, 0x64,
    0x69, 0x63, 0x2E, 0x64, 0x69, 0x63, 0, 0, 0, 0, 0, 0, 0,
};
#else
u8 gPathKanjiDictionary[32] = {
    100, 97, 116, 97, 47, 114, 111, 109, 47, 110, 101, 116,
    119, 107, 47, 98, 105, 111, 100, 105, 99, 46, 100, 105,
    99, 0, 0, 0, 0, 0, 0, 0,
};
#endif

/* Clears the browser's work and loads its first pictures. mode 1 starts it with the page view on.
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_Start(u8 mode) {
    s32 i;
    s32 size;

#ifdef VERSION_F2
    Net_ScreensStartStop(0);
#else
    Net_LoadOverlay(0);
#endif
    TransReset();
    BrowserCache_Init();
    BsParseInitialize();
#ifdef VERSION_F2
    gBrowserAwaitingAnswer = 0;
    f2_D_0024B324 = 0;
#endif
    if (gBrowserTopMode == 1) {
        HttpTaskInitialize();
        memset(gBrowserState, 0, 0x5C8);
        gBrowserWork->tries = 0;
        gBrowserWork->endReason = 0;
        gBrowserWork->netError = 0;
        return;
    }
#ifdef VERSION_F1_US
    us_D_002B8480 = 1;
#endif
    BrowserWork_InitFreeList();
    HttpTaskInitialize();
    gBrowserAccount = gAccountTexts;
    gBrowserState = (BrowserState *)(gBrowserWork->urlWork + 4);
    gBrowserSub = (BrowserSub *)&gBrowserWork->urlWork[0x5CC];
    memset(gBrowserState, 0, 0x5C8);
    if (gBrowserKeepAccount == 0) {
        memset(gBrowserAccount, 0, 0x332C);
    }
    memset(gBrowserSub, 0, 0x24);
    memset(gBrowserWork->colors, 0, 0x80);
    Browser_InitTextColors();
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        gBrowserWork->pageObj[i] = 0;
    }
    gBrowserWork->tries = 0;
    gBrowserWork->texFailOnce = 1;
    gBrowserWork->startPosts = 0;
    gBrowserWork->firstPage = 1;
    gBrowserState->style = HTML_PAGE_STYLE_DEFAULT;
    if (mode == 1) {
        gBrowserState->initMode = 1;
        gBrowserState->bgColor = 0xFF000000;
    } else {
        gBrowserState->initMode = 0;
        gBrowserState->bgColor = 0xFF000000;
    }
    Page_SetMargins(0, 0);
    gBrowserWork->loginPosted = 0;
    gBrowserWork->gameMenuNo = 0;
    gBrowserWork->focus = 0;
    gBrowserWork->endReason = 0;
    gBrowserWork->netError = 0;
    gBrowserWork->fixedRoute = 0;
    gBrowserWork->pageData = NULL;
    gBrowserWork->texCount = 0;
    gBrowserWork->freedObjs = 0;
    memset(gBrowserWork->texHandle, 0, sizeof(gBrowserWork->texHandle));
    memset(gBrowserWork->texWidth, 0, sizeof(gBrowserWork->texWidth));
    memset(gBrowserWork->texHeight, 0, sizeof(gBrowserWork->texHeight));
    memset(gBrowserWork->cmdBuf, 0, sizeof(gBrowserWork->cmdBuf));
    gBrowserWork->cmdPtr = gBrowserWork->cmdBuf;
    memcpy(gPersonalDataEdit, gPersonalData, 0x1D0);
    gBrowserWork->memPage[0] = gBrowserWork->errorPage;
    gBrowserWork->memPage[1] = NULL;
    gBrowserWork->memPage[2] = NULL;
    Lobby_InitKeyboard();
    Frame_RunSystemFrames(3);
    func_0059A980();
    size = gfx_decode_image_dispatch(gPathKanjiDictionary, gDictionaryBuffer[0], 0x10001, 0);
    if (size != 0) {
        AskRom_SetDictionary(gDictionaryBuffer[0], size);
    }
    load_font_file(7);
}
