/* BOTH GAMES | online > lobby > web pages > drawing > windows_and_scroll_bars.c */
/* NETWK.BIN: draws the browser's dialog box, the status bar under the page, and the two scroll bars.

   Each is an object (BrowserObj) with an update that picks its state and a draw that follows it. The dialog box is one
   object: its state says what it shows. BDLG_BOX_LOADING and _LOADING_SMALL are not dialogs but the pulsing loading
   mark (a strip at the bottom right in the small case); the other states are the real dialog layouts, drawn by their
   own functions. The status bar shows the page's title, the page's address or the text of what the pointer is on. The
   scroll bars draw an arrow at each end, a track and, when the page is larger than the view, the thumb. */
#define gBrowserState D_0023C090
#define gBrowserSub D_0023C094

#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

void draw_browser_atlas_skin_piece_or_composite_by_selector(s32 piece, s32 mode, f32 x, f32 y, f32 w, f32 h);
void func_001B5F10(void);
void BrowserDlg_DrawMsgBox(BrowserObj *);
void BrowserDlg_DrawYesNo(BrowserObj *);
void BrowserDlg_DrawOk(BrowserObj *);
void func_0057BA60(BrowserObj *);
void BrowserDlg_DrawPortalTop(BrowserObj *);

/* The skin pieces of the scroll bars, as draw_browser_atlas_skin_piece_or_composite_by_selector takes them: the arrows
   (each with a pressed twin four on), the track and the thumb. */
#define SKIN_VSCROLL_UP 10
#define SKIN_VSCROLL_DOWN 11
#define SKIN_HSCROLL_LEFT 12
#define SKIN_HSCROLL_RIGHT 13
#define SKIN_VSCROLL_UP_PRESSED 14
#define SKIN_VSCROLL_DOWN_PRESSED 15
#define SKIN_HSCROLL_LEFT_PRESSED 16
#define SKIN_HSCROLL_RIGHT_PRESSED 17
#define SKIN_VSCROLL_TRACK 18
#define SKIN_VSCROLL_THUMB 19
#define SKIN_HSCROLL_TRACK 20
#define SKIN_HSCROLL_THUMB 21
#define SKIN_STATUS_BAR 6

#define SCROLL_BAR_WIDTH 16
#define VIEW_RIGHT 624              /* the right edge of the page view, where the vertical bar starts */

/* Picks the dialog box object's state and rectangle from the kind of box asked for (NetBrowserWork.dlgBoxKind,
   BDLG_KIND_*): the loading mark, in the middle or small at the bottom right, one of the dialog layouts, or the end of
   the box (BOBJ_STATE_FREE). Kinds 9 and 10 (no name yet) give box state 6;
   every other kind not listed gives the message box.
   Both games. */
void DlgBox_Update(BrowserObj *obj) {
    switch (D_0023C08C->dlgBoxKind) {
    case BDLG_KIND_NONE:
        if (gBrowserState->page == PAGE_LOAD_IMAGES) {
            obj->state = BDLG_BOX_LOADING;
        } else {
            obj->state = BDLG_BOX_HIDDEN;
        }
        break;
    case BDLG_KIND_LOADING:
        obj->state = BDLG_BOX_LOADING;
        obj->x = 213.0f;
        obj->y = 128.0f;
        obj->w = 213.0f;
        obj->h = 128.0f;
        break;
    case BDLG_KIND_LOADING_SMALL:
        obj->state = BDLG_BOX_LOADING_SMALL;
        obj->x = 496 - gBrowserState->marginLeft;
        obj->y = 364 - gBrowserState->marginBottom;
        obj->w = 128.0f;
        obj->h = 64.0f;
        break;
    default:
        obj->state = BDLG_BOX_MESSAGE;
        obj->x = 60.0f;
        obj->y = 60.0f;
        obj->w = 640.0f - 2.0f * obj->x;
        obj->h = 448.0f - 2.0f * obj->y;
        break;
    case BDLG_KIND_REGISTER_ASK:
        obj->state = BDLG_BOX_YES_NO;
        obj->x = 175.0f;
        obj->y = 102.0f;
        obj->w = 290.0f;
        obj->h = 244.0f;
        break;
    case BDLG_KIND_REGISTER_INCOMPLETE:
        obj->state = BDLG_BOX_OK;
        obj->x = 175.0f;
        obj->y = 102.0f;
        obj->w = 290.0f;
        obj->h = 244.0f;
        break;
    case 9:
    case 10:
        obj->state = 6;     /* BDLG_BOX_* 6 has no name yet */
        obj->x = 175.0f;
        obj->y = 102.0f;
        obj->w = 290.0f;
        obj->h = 244.0f;
        break;
    case BDLG_KIND_EXIT:
        obj->state = BDLG_BOX_EXIT;
        obj->x = 130.0f;
        obj->y = 82.0f;
        obj->w = 380.0f;
        obj->h = 284.0f;
        break;
    case BDLG_KIND_CLOSE:
        obj->state = BOBJ_STATE_FREE;
        break;
    }
}

/* The dialog box's pulse: glow runs up to 255 and back down in steps of 15, glowDir giving the direction.
   match: it must be inline; as a plain function DlgBox_Draw no longer matches.
   File 1 only. */
static inline void PulseWindow(BrowserObj *obj) {
    switch (obj->glowDir) {
    default:
        return;
    case GLOW_RISING:
        if (obj->glow < 0xFF) {
            obj->glow += 15;
        } else {
            obj->glowDir = GLOW_FALLING;
        }
        break;
    case GLOW_FALLING:
        if (obj->glow > 0) {
            obj->glow -= 15;
        } else {
            obj->glowDir = GLOW_RISING;
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* File 2 has a different copy of this function that is not matched yet.
   Draws the dialog box by its state (BDLG_BOX_*): nothing when hidden; the pulsing loading mark (states 1 and 2, a
   texture strip, shown in 600-frame rounds); the five dialog layouts (states 3 to 7), each drawn by its own function
   while the box's glow pulses; or, in state BOBJ_STATE_FREE, frees the box and counts it in freedObjs.
   File 1 only. */
void DlgBox_Draw(BrowserObj *obj) {
    switch (obj->state) {
    default:
        break;
    case BDLG_BOX_MESSAGE:
    case BDLG_BOX_YES_NO:
    case BDLG_BOX_OK:
    case 6:
    case BDLG_BOX_EXIT:
        PulseWindow(obj);
        break;
    }
    switch (obj->state) {
    default:
        return;
    case BDLG_BOX_HIDDEN:
        obj->blink = 0;
        break;
    case BDLG_BOX_LOADING:
    case BDLG_BOX_LOADING_SMALL:
        if (obj->blink++ > 600) {
            obj->blink = 0;
        }
        if (obj->blink >= 0) {
            s32 shade;

            PulseWindow(obj);
            shade = obj->glow;
            Prim_DrawSprite(shade << 16 | 0xFF000000 | shade << 8 | shade, PageTex_Get(0), 336, 362, 224, 32,
                            0, 224, 256, 256);
        }
        break;
    case BDLG_BOX_MESSAGE:
        BrowserDlg_DrawMsgBox(obj);
        break;
    case BDLG_BOX_YES_NO:
        BrowserDlg_DrawYesNo(obj);
        break;
    case BDLG_BOX_OK:
        BrowserDlg_DrawOk(obj);
        break;
    case 6:
        func_0057BA60(obj);
        break;
    case BDLG_BOX_EXIT:
        BrowserDlg_DrawPortalTop(obj);
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        D_0023C08C->freedObjs++;
        break;
    }
}

/* Draws the vertical scroll bar: its two arrows, its track and, when the page can scroll, its thumb. It draws only when
   the page has scroll bars and is not a plain page.
   Draft: 37 of 231 words differ: the switch value and the state pointer swap registers; the natural form was tried.
   Both games. */
#ifdef NON_MATCHING
void DlgVScroll_Draw(BrowserObj *obj) {
    s16 x;
    s16 length;

    switch (obj->state) {
    case BOBJ_STATE_HIDDEN:
        return;
    case BOBJ_STATE_SHOWN:
    case BOBJ_STATE_FIRST_PRESSED:
    case BOBJ_STATE_SECOND_PRESSED:
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        D_0023C08C->freedObjs++;
        return;
    }
    if (gBrowserState->plain == 0 && (gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1) {
        x = VIEW_RIGHT - gBrowserState->marginRight;
        if (obj->state != BOBJ_STATE_FIRST_PRESSED) {
            draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_VSCROLL_UP, 0, x, gBrowserState->marginTop,
                                                                   16.0f, 16.0f);
        } else {
            draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_VSCROLL_UP_PRESSED, 0, x,
                                                                   gBrowserState->marginTop, 16.0f, 16.0f);
        }
        draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_VSCROLL_TRACK, 0, x,
                                                               gBrowserState->marginTop + SCROLL_BAR_WIDTH, 16.0f,
                                                               380.0f);
        if (gBrowserState->vScroll != 0) {
            if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
                length = PAGE_VIEW_H - gBrowserState->marginTop - gBrowserState->marginBottom;
            } else {
                length = 416 - gBrowserState->marginTop - gBrowserState->marginBottom;
            }
            gBrowserState->vThumbY = gBrowserState->marginTop + gBrowserState->y * length / gBrowserState->pageH + 14;
            draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_VSCROLL_THUMB, 0, obj->x,
                                                                   gBrowserState->vThumbY, 16.0f,
                                                                   gBrowserState->vThumbLen);
        } else {
            length = PAGE_VIEW_H - gBrowserState->marginTop - gBrowserState->marginBottom;
        }
        if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
            if (obj->state != BOBJ_STATE_SECOND_PRESSED) {
                draw_browser_atlas_skin_piece_or_composite_by_selector(
                    SKIN_VSCROLL_DOWN, 0, x, gBrowserState->marginTop + length + SCROLL_BAR_WIDTH, 16.0f, 16.0f);
            } else {
                draw_browser_atlas_skin_piece_or_composite_by_selector(
                    SKIN_VSCROLL_DOWN_PRESSED, 0, x, gBrowserState->marginTop + length + SCROLL_BAR_WIDTH, 16.0f,
                    16.0f);
            }
        } else {
            if (obj->state != BOBJ_STATE_SECOND_PRESSED) {
                draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_VSCROLL_DOWN, 0, x,
                                                                       432 - gBrowserState->marginBottom, 16.0f,
                                                                       16.0f);
            } else {
                draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_VSCROLL_DOWN_PRESSED, 0, x,
                                                                       432 - gBrowserState->marginBottom, 16.0f,
                                                                       16.0f);
            }
        }
    }
}
#endif

/* Draws the bar under the page (when the page has a status bar): the page item's title, or the word for "address"
   and the page's current address, or the item's status text (the text of what the pointer is on), by the object's
   state (BDLG_STATUS_TITLE, _URL, _TARGET). Draws nothing while the pointer is hidden by a dialog.
   Both games. */
void DlgStatus_Draw(BrowserObj *obj) {
    switch (obj->state) {
    case BOBJ_STATE_HIDDEN:
        return;
    case BOBJ_STATE_SHOWN:
    case BOBJ_STATE_FIRST_PRESSED:
    case BOBJ_STATE_SECOND_PRESSED:
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        D_0023C08C->freedObjs++;
        return;
    }
    if (gBrowserState->plain == 0 && (gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
        draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_STATUS_BAR, 0, obj->x, obj->y, obj->w,
                                                               obj->h);
        if (D_0023C08C->dlgInputState != 1) {
            NetBsItem *item = (NetBsItem *)D_0023C08C->pageObj[0];

            if (item != NULL) {
                switch (obj->state) {
                case BDLG_STATUS_TITLE:
                    if (item->title != NULL) {
                        Page_DrawTextLine(0xE, 0xFF000001, 0, 20, obj->x, obj->y, (char *)item->title);
                    }
                    break;
                case BDLG_STATUS_URL:
                    Page_DrawTextLine(0xE, 0xFF000001, 0, 16, 2.0f + obj->x, 2.0f + obj->y, BsStrtblGet(4, 0));
                    Page_DrawTextLine(0xE, 0xFF000001, 0, 16,
                                      72.0f + (2.0f + obj->x), 2.0f + obj->y, BsRouteCurrent());
                    break;
                case BDLG_STATUS_TARGET:
                    Page_DrawTextLine(0xE, 0xFF000001, 0, 16,
                                      2.0f + obj->x, 2.0f + obj->y, (char *)item->text);
                    break;
                }
            }
            if (gBrowserSub->dlgMode == BDLG_MODE_PAGE) {
                func_001B5F10();
            }
        }
    }

}

/* Draws the horizontal scroll bar: its two arrows, its track and, when the page can scroll, its thumb. It draws only
   when the page has scroll bars and is not a plain page.
   Both games. */
void DlgHScroll_Draw(BrowserObj *obj) {
    s16 y;

    switch (obj->state) {
    case BOBJ_STATE_HIDDEN:
        return;
    case BOBJ_STATE_SHOWN:
    case BOBJ_STATE_FIRST_PRESSED:
    case BOBJ_STATE_SECOND_PRESSED:
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        D_0023C08C->freedObjs++;
        return;
    }
    if (gBrowserState->plain == 0 && (gBrowserState->style & PAGE_STYLE_VSCROLL) >> 1) {
        y = gBrowserState->marginTop + PAGE_VIEW_H;
        if (obj->state != BOBJ_STATE_FIRST_PRESSED) {
            draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_HSCROLL_LEFT, 0, obj->x, y, 16.0f, 16.0f);
        } else {
            draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_HSCROLL_LEFT_PRESSED, 0, obj->x, y, 16.0f,
                                                                   16.0f);
        }
        draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_HSCROLL_TRACK, 0, 16.0f + obj->x, y, 584.0f,
                                                               16.0f);
        if (gBrowserState->hScroll != 0) {
            gBrowserState->hThumbX = gBrowserState->marginRight
                                     + (gBrowserState->x * 552 / gBrowserState->pageW + SCROLL_BAR_WIDTH);
            draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_HSCROLL_THUMB, 0, gBrowserState->hThumbX, y,
                                                                   gBrowserState->hThumbLen, 16.0f);
        }
        if (obj->state != BOBJ_STATE_SECOND_PRESSED) {
            draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_HSCROLL_RIGHT, 0, 588.0f, y, 16.0f, 16.0f);
        } else {
            draw_browser_atlas_skin_piece_or_composite_by_selector(SKIN_HSCROLL_RIGHT_PRESSED, 0, 588.0f, y, 16.0f,
                                                                   16.0f);
        }
    }
}
