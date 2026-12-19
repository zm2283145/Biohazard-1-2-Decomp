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

#define gBrowserState ((BrowserState *)D_0023C090)
#define gBrowserWork D_0023C08C       /* the browser's work area (NetBrowserWork) */

extern u8 gBrowserTopMode;               /* set: the browser only resets its state */
extern u8 D_0023BD3C;               /* set: keep the account pages' texts */
extern u8 *D_0023C098;              /* the account pages' texts */
extern u8 gAccountTexts[];
extern u8 D_008B59E0[];
extern u8 gPathKanjiDictionary[];
extern s32 gDictionaryBuffer[];

void *memset(void *, int, u32);
void *memcpy(void *, const void *, u32);
s32 Net_LoadOverlay(s32 mode);
void TransReset(void);
void BrowserCache_Init(void);
void BsParseInitialize(void);
void HttpTaskInitialize(void);
void link_browser_free_node_pool(void);
void Browser_InitTextColors(void);
void Page_SetMargins(s32, s32);
void Lobby_InitKeyboard(void);
void Frame_RunSystemFrames(s32);
void func_0059A980(void);
s32 gfx_decode_image_dispatch(u8 *source, s32 to, s32 flags, s32);
void func_0059A740(s32, s32);
void load_font_file(s32);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Clears the browser's work and loads its first pictures. mode 1 starts it with the page view on.
   File 1 only. */
void Browser_Start(u8 mode) {
    s32 i;
    s32 size;

    Net_LoadOverlay(0);
    TransReset();
    BrowserCache_Init();
    BsParseInitialize();
    if (gBrowserTopMode == 1) {
        HttpTaskInitialize();
        memset(D_0023C090, 0, 0x5C8);
        gBrowserWork->tries = 0;
        gBrowserWork->endReason = 0;
        gBrowserWork->netError = 0;
        return;
    }
    link_browser_free_node_pool();
    HttpTaskInitialize();
    D_0023C098 = gAccountTexts;
    D_0023C090 = gBrowserWork->urlWork + 4;
    D_0023C094 = gBrowserWork->urlWork + 0x5CC;
    memset(D_0023C090, 0, 0x5C8);
    if (D_0023BD3C == 0) {
        memset(D_0023C098, 0, 0x332C);
    }
    memset(D_0023C094, 0, 0x24);
    memset(gBrowserWork->colors, 0, 0x80);
    Browser_InitTextColors();
    for (i = 0; i < PAGE_OBJ_COUNT; i++) {
        gBrowserWork->pageObj[i] = 0;
    }
    gBrowserWork->tries = 0;
    gBrowserWork->unk60DCE = 1;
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
    gBrowserWork->unk60DC8 = 0;
    gBrowserWork->unk60DC9 = 0;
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
    memcpy(gPersonalDataEdit, D_008B59E0, 0x1D0);
    gBrowserWork->memPage[0] = gBrowserWork->errorPage;
    gBrowserWork->memPage[1] = NULL;
    gBrowserWork->memPage[2] = NULL;
    Lobby_InitKeyboard();
    Frame_RunSystemFrames(3);
    func_0059A980();
    size = gfx_decode_image_dispatch(gPathKanjiDictionary, gDictionaryBuffer[0], 0x10001, 0);
    if (size != 0) {
        func_0059A740(gDictionaryBuffer[0], size);
    }
    load_font_file(7);
}
