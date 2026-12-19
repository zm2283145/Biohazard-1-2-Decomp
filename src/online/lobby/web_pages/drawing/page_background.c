/* BOTH GAMES | online > lobby > web pages > drawing > page_background.c */
/* NETWK.BIN: a page's tiled background: picking it up from the page, and drawing it.

   A page's <BODY> background image is one of the page's objects. Each frame DlgBackImg_Update looks for it until the
   image has loaded (or failed), then copies its texture slot and size into the background's own work object, which
   DlgBackImg_Draw draws: the browser's plain picture first, then the image tiled over the screen. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "web_pages.h"

#define gBrowserState ((BrowserState *)D_0023C090)

/* The sizes of the loaded page textures, by slot. */
#define IMAGE_W(n) (D_0023C08C->texWidth[n])
#define IMAGE_H(n) (D_0023C08C->texHeight[n])

/* Looks through the page's objects for its background image and takes its size once it has loaded.
   Both games. */
void DlgBackImg_Update(BrowserObj *back) {
    u16 i;
    u8 used;
    NetBrowserWork *work;

    switch (D_0023C08C->dlgBackImgState) {
    case BDLG_BACK_FIND:
        back->state = 0;
        work = D_0023C08C;
        for (i = 0; i < PAGE_OBJ_COUNT; i++) {
            BrowserObj *item = (BrowserObj *)work->pageObj[i];

            if (item == NULL || (used = item->active) == 0) {
                break;
            }
            if (item->kind == PAGE_OBJ_IMAGE && used == PAGE_IMG_BODY_BACK) {
                switch (item->sub) {
                case 0:
                case PAGE_IMG_REQUESTED:
                    return;
                case PAGE_IMG_LOADED:
                    back->tex = item->tex;
                    back->field = ((BrowserObj *)D_0023C08C->pageObj[i])->field;
                    back->w = IMAGE_W(back->tex);
                    back->h = IMAGE_H(back->tex);
                    D_0023C08C->dlgBackImgState = BDLG_BACK_SHOWN;
                    return;
                case PAGE_IMG_FAILED:
                    D_0023C08C->dlgBackImgState = BDLG_BACK_NONE;
                    return;
                }
            }
        }
        break;
    case BDLG_BACK_NONE:
        back->state = 0;
        break;
    case BDLG_BACK_SHOWN:
        back->state = 1;
        break;
    case BDLG_BACK_CLOSE:
        back->state = 99;
        break;
    }
}

/* match: two unused zeros sit between the floats, as this caller passes them */
void draw_page_image(u8 image, s32, f32 x, s32, f32 y, f32 width, f32 height);

/* Draws the page's background: the plain picture first, unless the page's style has none, then the image tiled over
   the screen. A background that stays put (its field set) does not move with the page's scroll.
   Both games. */
void DlgBackImg_Draw(BrowserObj *back) {
    f32 x;
    f32 y;
    u16 count;

    if (!((gBrowserState->style & 0x200) >> 9) && D_0023C08C->dlgBackImgState != BDLG_BACK_CLOSE) {
        Prim_DrawSprite(-1, PageTex_Get(1), 0, 0, 640, 448, 0, 0, 256, 224);
    }
    switch (back->state) {
    case 0:
        return;
    case 1:
        break;
    case 99:
        PageObj_Free(back);
        D_0023C08C->freedObjs++;
        return;
    }
    if (D_0023C08C->texHandle[back->tex] == 0) {
        return;
    }
    count = 0;
    if (back->field != 0) {
        y = gBrowserState->marginTop;
    } else {
        y = gBrowserState->marginTop - (s16)gBrowserState->y % (s16)(back->y + back->h);
    }
    for (; y < 448.0f; y += back->h) {
        if (back->field != 0) {
            x = gBrowserState->marginLeft;
        } else {
            x = gBrowserState->marginLeft - (s16)gBrowserState->x % (s16)(back->x + back->w);
        }
        for (; x < 640.0f; x += back->w) {
            if (++count > 512) {
                return;
            }
            draw_page_image(back->tex, 0, x, 0, y, back->w, back->h);
        }
    }
}
