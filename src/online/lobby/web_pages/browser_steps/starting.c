/* BOTH GAMES | online > lobby > web pages > browser steps > starting.c */
/* NETWK.BIN: starting the browser.
   One function, run once when the browser opens: it clears the work area and the lists, points the browser's state
   blocks into it, sets the default page style and loads the dictionary and the first picture. */

#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/html.h"
#include "capcom/browser.h"

#define gBrowserState ((BrowserState *)D_0023C090)

#define BROWSER_BYTES ((u8 *)D_0023C08C)

extern u8 D_0023C0C8;               /* set: the browser only resets its state */
extern u8 D_0023BD3C;               /* set: keep the account pages' texts */
extern u8 *D_0023C098;              /* the account pages' texts */
extern u8 gAccountTexts[];
extern u8 D_008B59E0[];
extern u8 gPathKanjiDictionary[];
extern s32 gDictionaryBuffer[];

void *memset(void *, int, u32);
void *memcpy(void *, const void *, u32);
void Net_LoadOverlay(s32);
void TransReset(void);
void BrowserCache_Init(void);
void BsParseInitialize(void);
void HttpTaskInitialize(void);
void link_browser_free_node_pool(void);
void Browser_InitTextColors(void);
void Page_SetMargins(s32, s32);
void func_00553450(void);
void func_001B9140(s32);
void func_0059A980(void);
s32 gfx_decode_image_dispatch(u8 *source, s32 to, s32 flags, s32);
void func_0059A740(s32, s32);
void show_picture_from_list(s32);

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Clears the browser's work and loads its first pictures. mode 1 starts it with the page view on. */
void func_00560F90(u8 mode) {
    s32 i;
    s32 size;

    Net_LoadOverlay(0);
    TransReset();
    BrowserCache_Init();
    BsParseInitialize();
    if (D_0023C0C8 == 1) {
        HttpTaskInitialize();
        memset(D_0023C090, 0, 0x5C8);
        *(BROWSER_BYTES + 0x60DCC) = 0;
        D_0023C08C->unk60DCA = 0;
        *(s32 *)(BROWSER_BYTES + 0x68F90) = 0;
        return;
    }
    link_browser_free_node_pool();
    HttpTaskInitialize();
    D_0023C098 = gAccountTexts;
    D_0023C090 = D_0023C08C->unk4F97C + 4;
    D_0023C094 = D_0023C08C->unk4F97C + 0x5CC;
    memset(D_0023C090, 0, 0x5C8);
    if (D_0023BD3C == 0) {
        memset(D_0023C098, 0, 0x332C);
    }
    memset(D_0023C094, 0, 0x24);
    memset(D_0023C08C->colors, 0, 0x80);
    Browser_InitTextColors();
    for (i = 0; i < 500; i++) {
        D_0023C08C->unk5FFC0[i] = 0;
    }
    *(BROWSER_BYTES + 0x60DCC) = 0;
    *(BROWSER_BYTES + 0x60DCE) = 1;
    D_0023C08C->unk60DCD = 0;
    *(BROWSER_BYTES + 0x60DCB) = 1;
    gBrowserState->style = HTML_PAGE_STYLE_DEFAULT;
    if (mode == 1) {
        gBrowserState->initMode = 1;
        gBrowserState->bgColor = 0xFF000000;
    } else {
        gBrowserState->initMode = 0;
        gBrowserState->bgColor = 0xFF000000;
    }
    Page_SetMargins(0, 0);
    *(BROWSER_BYTES + 0x60DC8) = 0;
    *(BROWSER_BYTES + 0x60DC9) = 0;
    D_0023C08C->focus = 0;
    D_0023C08C->unk60DCA = 0;
    *(s32 *)(BROWSER_BYTES + 0x68F90) = 0;
    D_0023C08C->unk60DC5 = 0;
    D_0023C08C->unk68DD0 = NULL;
    D_0023C08C->texCount = 0;
    D_0023C08C->unk60DC4 = 0;
    memset(D_0023C08C->texHandle, 0, sizeof(D_0023C08C->texHandle));
    memset(D_0023C08C->texWidth, 0, sizeof(D_0023C08C->texWidth));
    memset(D_0023C08C->texHeight, 0, sizeof(D_0023C08C->texHeight));
    memset(D_0023C08C->cmdBuf, 0, sizeof(D_0023C08C->cmdBuf));
    D_0023C08C->cmdPtr = D_0023C08C->cmdBuf;
    memcpy(gPersonalDataEdit, D_008B59E0, 0x1D0);
    *(u8 **)(BROWSER_BYTES + 0x4DB5C) = BROWSER_BYTES + 0x4D35C;
    *(s32 *)(BROWSER_BYTES + 0x4DB60) = 0;
    *(s32 *)(BROWSER_BYTES + 0x4DB64) = 0;
    func_00553450();
    func_001B9140(3);
    func_0059A980();
    size = gfx_decode_image_dispatch(gPathKanjiDictionary, gDictionaryBuffer[0], 0x10001, 0);
    if (size != 0) {
        func_0059A740(gDictionaryBuffer[0], size);
    }
    show_picture_from_list(7);
}
