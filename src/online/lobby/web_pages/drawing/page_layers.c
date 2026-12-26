/* BOTH GAMES | online > lobby > web pages > drawing > page_layers.c */
/* NETWK.BIN: the page's two layers: the background picture, and the page's objects.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_ak.c. */
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"

/* Draws layer 0, the page's background picture.
   File 1 JP/US + File 2 only.
   Both games. */
void BsBgImgTrans(void) {
    PageObj_DrawLayer(0);
}

/* Makes the object that shows the page's background picture (mode 1).
   File 1 JP/US + File 2 only.
   Both games. */
void DlgBackImg_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = (BrowserObj *)PageObj_Alloc(0, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgBackImg_Update;
            obj->draw = DlgBackImg_Draw;
            obj->x = 0.0f;
            obj->y = 0.0f;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 0.0f;
            obj->h = 0.0f;
            obj->state = 0;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            obj->field = 0;
            gBrowserWork->dlgBackImgState = BDLG_BACK_FIND;
        }
        break;
    }
}

/* Draws layer 1, the page's objects.
   File 1 JP/US + File 2 only.
   Both games. */
void BsPageObjTrans(void) {
    PageObj_DrawLayer(1);
}

/* Makes the object that draws the page itself (mode 1).
   File 1 JP/US + File 2 only.
   Both games. */
void DlgPage_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = (BrowserObj *)PageObj_Alloc(1, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgPage_Update;
            obj->draw = DlgPage_Draw;
            obj->x = 0.0f;
            obj->y = 0.0f;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 0.0f;
            obj->h = 0.0f;
            obj->state = 1;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgPageState = BDLG_PAGE_SHOWN;
        }
        break;
    }
}

/* Keeps the page's drawing object shown, or closes it when the browser asks for it to go.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgPage_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgPageState) {
    case BDLG_PAGE_SHOWN:
        obj->state = 1;
        break;
    case BDLG_PAGE_CLOSE:
        obj->state = 0x63;
        break;
    }
}
