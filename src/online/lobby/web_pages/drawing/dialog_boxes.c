// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | online > lobby > web pages > drawing > dialog_boxes.c */
/* NETWK.BIN: the browser's small dialog boxes: their window, their texts and their buttons.

   DlgBox_Draw calls one of these each frame by the box's state (BDLG_BOX_*). Each draws the window, the button pieces,
   the texts from the string tables (kind 7: registration, kind 8: leaving) and the chosen button: File 1 draws it lit
   or dark as the box's glow pulses; File 2 draws it only while the glow rises, so it blinks.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_draw.c, whose BrowserDlg_DrawMsgBox, _DrawYesNo,
   _DrawOk and _DrawPortalTop have the same shape. File 1 centres some texts by the length of another text of the table;
   File 2 measures the text it draws. Page_TileImage, which tiles a page picture, sits here too, as in the game. */
#include "common.h"
#include "netwk_ver.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "online_lobby_web_pages_drawing_decls.h"
#include "dialog_boxes_decls.h"

#if defined(VERSION_F2) || defined(VERSION_F1_US)     /* US File 1 measures the texts it draws, too */
#define OK_MEASURED_TEXT 3
#define OK_MEASURED_LABEL 4
#else
/* @bug: File 1 centres the OK box's texts by the lengths of texts 0 and 1, not of the texts it draws */
#define OK_MEASURED_TEXT 0
#define OK_MEASURED_LABEL 1
#endif

#ifdef VERSION_F2
char gUrlPortalTop[48] = "https://www01.kddi-mmbb.jp/00000010/CRS-top.jsp";
#endif

/* The message box of the network save and of the kept login: it asks (dialog kind 4 or 6 in BDLG_MODE_CHOICE, with
   the chosen line lit), then shows the result or the error (BDLG_MODE_SAVE_LOGIN): a line of string table 5, or a
   whole message page for the errors that have one. Kind 5 asks yes or no. gDlgQuestion remembers which question kind 4
   asked last. An error kind it does not know draws nothing.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x00728EF0
void BrowserDlg_DrawMsgBox(BrowserObj *dlgObj) {
    s8 msg;
    s8 row = 8;
    s32 highlight = 0;
    s8 useMsgPage = 0;

    switch (gBrowserWork->dlgBoxKind) {
    case BDLG_KIND_YES_NO:
        msg = 3;
        highlight = 1;
        row = 10;
        break;
    case BDLG_KIND_MESSAGE:
        switch (gBrowserSub->dlgMode) {
        case BDLG_MODE_CHOICE:
            msg = 0;
            highlight = 1;
            gDlgQuestion = 1;
            row = 7;
            break;
        case BDLG_MODE_SAVE_LOGIN:
            switch (gDlgQuestion) {
            case 1:
                switch ((s8)gBrowserWork->errorKind) {
                case 0:
                case 1:
                case 2:
                case 10:
                case 20:
                case 21:
                case 22:
                case 23:
                case 30:
                    useMsgPage = 1;
                    msg = 29;
                    break;
                case 40:
                    useMsgPage = 1;
                    msg = 49;
                    break;
                case 41:
                    useMsgPage = 1;
                    msg = 50;
                    break;
                case -10:
                    useMsgPage = 1;
                    msg = 44;
                    break;
                case -21:
                    useMsgPage = 1;
                    msg = 35;
                    break;
                case -23:
                    useMsgPage = 1;
                    msg = 114;
                    break;
                default:
                    return;
                }
                highlight = 0;
                break;
            case 2:
                switch ((s8)gBrowserWork->errorKind) {
                case 0:
                case 1:
                case 2:
                case 10:
                case 20:
                case 21:
                case 22:
                case 23:
                case 30:
                    useMsgPage = 1;
                    msg = 29;
                    break;
                case 40:
                    msg = 7;
                    break;
                case 41:
                    msg = 9;
                    break;
                case -10:
                    useMsgPage = 1;
                    msg = 44;
                    break;
                case -21:
                    useMsgPage = 1;
                    msg = 35;
                    break;
                case -23:
                    useMsgPage = 1;
                    msg = 114;
                    break;
                default:
                    return;
                }
                highlight = 0;
                break;
            }
            break;
        }
        break;
    case BDLG_KIND_CLEAR_LOGIN:
        switch (gBrowserSub->dlgMode) {
        case BDLG_MODE_CHOICE:
            msg = 4;
            highlight = 1;
            gDlgQuestion = 2;
            break;
        case BDLG_MODE_SAVE_LOGIN:
            switch ((s8)gBrowserWork->errorKind) {
            case 0:
            case 1:
            case 2:
            case 10:
            case 20:
            case 21:
            case 22:
            case 23:
            case 30:
                useMsgPage = 1;
                msg = 29;
                break;
            }
            highlight = 0;
            break;
        }
        row = 11;
        break;
    default:
        return;
    }
    drawDialogMenu(dlgObj->x, dlgObj->y - 40.0f, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
    if (highlight != 0) {
        Draw_RectClipped(0x6000FF00, 90.0f + dlgObj->x, dlgObj->y + (f32)((row + gBrowserSub->dlgCursor - 2) * 20),
                         10.0f + (420.0f + dlgObj->x), dlgObj->y + (f32)((row + gBrowserSub->dlgCursor - 1) * 20));
    }
    if (!useMsgPage) {
#ifdef VERSION_F2
        /* File 2's message texts are lists of lines */
        MsgText_DrawCentred((char **)BsStrtblGet(5, msg), dlgObj->y);
#else
        Page_DrawTextLine(0, -1, 0, 20, 20.0f + dlgObj->x, dlgObj->y, BsStrtblGet(5, msg));
#endif
    } else {
        Font_DoNothing();
        Font_SetHalfType(1);
#ifdef VERSION_F2
        MsgPage_DrawShifted(msg, -20);
#else
        draw_message_box_text(msg);
#endif
        Font_EndText();
    }
}

/* The yes/no box of the registration: its question (text 0) and the two buttons, Yes and No (texts 1 and 2).
   File 1 JP/US + File 2 only.
   Both games. */
void BrowserDlg_DrawYesNo(BrowserObj *dlgObj) {
    s16 buttonX;
    u32 color;
    f32 textX;

    drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
    Prim_DrawSprite(-1, PageTex_Get(0), 49.0f + dlgObj->x, 145.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
    Prim_DrawSprite(-1, PageTex_Get(0), 157.0f + dlgObj->x, 145.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
    textX = dlgObj->x + (dlgObj->w - (f32)(strlen(BsStrtblGet(7, 0)) * 20 / 2)) / 2.0f;
    Page_DrawTextLine(0, -1, 0, 20, textX, 85.0f + dlgObj->y, BsStrtblGet(7, 0));
    textX = 49.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(7, 1)) * 20 / 2) / 2);
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (145.0f + dlgObj->y), BsStrtblGet(7, 1));
    textX = 157.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(7, 2)) * 20 / 2) / 2);
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (145.0f + dlgObj->y), BsStrtblGet(7, 2));
    switch (gBrowserSub->dlgCursor) {
    case 1:
        buttonX = 49.0f + dlgObj->x;
        break;
    case 2:
        buttonX = 157.0f + dlgObj->x;
        break;
    }
#ifdef VERSION_F2
    if (dlgObj->glowDir == GLOW_RISING) {
        Prim_DrawSprite(0xFF808080, PageTex_Get(0), buttonX, 145.0f + dlgObj->y, 84, 32, 42, 32, 128, 64);
        Font_DoNothing();
    }
#else
    if (dlgObj->glowDir == GLOW_RISING) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
    Prim_DrawSprite(color, PageTex_Get(0), buttonX, 145.0f + dlgObj->y, 84, 32, 42, 32, 128, 64);
    Font_DoNothing();
#endif
}

/* The one-button box of the registration: its text (3) and the OK button (4).
   File 1 JP/US + File 2 only.
   Both games. */
void BrowserDlg_DrawOk(BrowserObj *dlgObj) {
    s16 buttonX;
    u32 color;
    f32 textX;

    drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
    Prim_DrawSprite(-1, PageTex_Get(0), dlgObj->x + (dlgObj->w - 84.0f) / 2.0f, 145.0f + dlgObj->y, 84, 32, 42, 0, 128,
                    32);
    textX = dlgObj->x + (dlgObj->w - (f32)(strlen(BsStrtblGet(7, OK_MEASURED_TEXT)) * 20 / 2)) / 2.0f;
    Page_DrawTextLine(0, -1, 0, 20, textX, 85.0f + dlgObj->y, BsStrtblGet(7, 3));
    textX = dlgObj->x + (dlgObj->w - (f32)(strlen(BsStrtblGet(7, OK_MEASURED_LABEL)) * 20 / 2)) / 2.0f;
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (145.0f + dlgObj->y), BsStrtblGet(7, 4));
    switch (gBrowserSub->dlgCursor) {
    case 1:
        buttonX = dlgObj->x + (dlgObj->w - 84.0f) / 2.0f;
        break;
    }
#ifdef VERSION_F2
    if (dlgObj->glowDir == GLOW_RISING) {
        Prim_DrawSprite(0xFF808080, PageTex_Get(0), buttonX, 145.0f + dlgObj->y, 84, 32, 42, 32, 128, 64);
        Font_DoNothing();
    }
#else
    if (dlgObj->glowDir == GLOW_RISING) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
    Prim_DrawSprite(color, PageTex_Get(0), buttonX, 145.0f + dlgObj->y, 84, 32, 42, 32, 128, 64);
    Font_DoNothing();
#endif
}

/* A yes/no box of the registration that asks text 5 (dialog kind 9) or text 6 (kind 10), with the buttons of texts 1
   and 2.
   File 1 JP/US + File 2 only.
   Both games. */
void BrowserDlg_DrawQuestion(BrowserObj *dlgObj) {
    s16 buttonX;
    u32 color;
    f32 textX;

    drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
    Prim_DrawSprite(-1, PageTex_Get(0), 49.0f + dlgObj->x, 165.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
    Prim_DrawSprite(-1, PageTex_Get(0), 157.0f + dlgObj->x, 165.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
    switch (gBrowserWork->dlgBoxKind) {
    case 9:
        Page_DrawTextLine(0, -1, 0, 20, dlgObj->x + (dlgObj->w - 240.0f) / 2.0f, 65.0f + dlgObj->y, BsStrtblGet(7, 5));
        break;
    case 10:
        Page_DrawTextLine(0, -1, 0, 20, dlgObj->x + (dlgObj->w - 240.0f) / 2.0f, 35.0f + dlgObj->y, BsStrtblGet(7, 6));
        break;
    }
    textX = 49.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(7, 1)) * 20 / 2) / 2);
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (165.0f + dlgObj->y), BsStrtblGet(7, 1));
    textX = 157.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(7, 2)) * 20 / 2) / 2);
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (165.0f + dlgObj->y), BsStrtblGet(7, 2));
    switch (gBrowserSub->dlgCursor) {
    case 1:
        buttonX = 49.0f + dlgObj->x;
        break;
    case 2:
        buttonX = 157.0f + dlgObj->x;
        break;
    }
#ifdef VERSION_F2
    if (dlgObj->glowDir == GLOW_RISING) {
        Prim_DrawSprite(0xFF808080, PageTex_Get(0), buttonX, 165.0f + dlgObj->y, 84, 31, 42, 32, 128, 64);
        Font_DoNothing();
    }
#else
    if (dlgObj->glowDir == GLOW_RISING) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
    Prim_DrawSprite(color, PageTex_Get(0), buttonX, 165.0f + dlgObj->y, 84, 31, 42, 32, 128, 64);
    Font_DoNothing();
#endif
}

#ifdef VERSION_F2
/* The leave dialog. On the portal's top page, after the browser has ended its session without a network error, it asks
   with two buttons (texts 2 to 4); otherwise it is File 1's box with one button.
   File 2 only. */
void BrowserDlg_DrawPortalTop(BrowserObj *dlgObj) {
    s16 buttonX;
    f32 textX;

    if ((s8)gBrowserWork->endReason > 0 && gBrowserWork->netError == 0
        && strcmp(gBrowserState->url, gUrlPortalTop) == 0) {
        drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
        Prim_DrawSprite(-1, PageTex_Get(0), 80.0f + dlgObj->x, 165.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
        Prim_DrawSprite(-1, PageTex_Get(0), 216.0f + dlgObj->x, 165.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
        Page_DrawTextLine(0, -1, 0, 20, 40.0f + dlgObj->x, 80.0f + dlgObj->y, BsStrtblGet(8, 2));
        textX = 80.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(8, 3)) * 20 / 2) / 2);
        Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (165.0f + dlgObj->y), BsStrtblGet(8, 3));
        textX = 216.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(8, 4)) * 20 / 2) / 2);
        Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (165.0f + dlgObj->y), BsStrtblGet(8, 4));
        switch (gBrowserSub->dlgCursor) {
        case 1:
            buttonX = 80.0f + dlgObj->x;
            break;
        case 2:
            buttonX = 216.0f + dlgObj->x;
            break;
        }
        if (dlgObj->glowDir == GLOW_RISING) {
            Prim_DrawSprite(0xFF808080, PageTex_Get(0), buttonX, 165.0f + dlgObj->y, 84, 32, 42, 32, 128, 64);
            Font_DoNothing();
        }
    } else {
        drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
        Prim_DrawSprite(-1, PageTex_Get(0), 138.0f + dlgObj->x, 185.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
        Page_DrawTextLine(0, -1, 0, 20, 40.0f + dlgObj->x, 85.0f + dlgObj->y, BsStrtblGet(8, 0));
        textX = 138.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(8, 1)) * 20 / 2) / 2);
        Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (185.0f + dlgObj->y), BsStrtblGet(8, 1));
        switch (gBrowserSub->dlgCursor) {
        case 1:
            buttonX = 138.0f + dlgObj->x;
            break;
        }
        if (dlgObj->glowDir == GLOW_RISING) {
            Prim_DrawSprite(0xFF808080, PageTex_Get(0), buttonX, 185.0f + dlgObj->y, 84, 31, 42, 32, 128, 64);
            Font_DoNothing();
        }
    }
}
#else
/* The leave dialog: the leaving text (kind 8, text 0) and one button (text 1).
   @bug: the button's label is centred by the length of registration text 1, not of its own text.
   File 1 JP/US only.
   File 1 only. */
void BrowserDlg_DrawPortalTop(BrowserObj *dlgObj) {
    s16 buttonX;
    u32 color;
    f32 textX;

    drawDialogMenu(dlgObj->x, dlgObj->y, dlgObj->x + dlgObj->w, dlgObj->y + dlgObj->h);
    Prim_DrawSprite(-1, PageTex_Get(0), 138.0f + dlgObj->x, 185.0f + dlgObj->y, 84, 32, 42, 0, 128, 32);
    Page_DrawTextLine(0, -1, 0, 20, 40.0f + dlgObj->x, 85.0f + dlgObj->y, BsStrtblGet(8, 0));
    /* US File 1 measures the button's own text, and its lit button is 31 high as in File 2. */
    textX = 138.0f + dlgObj->x + (f32)((84 - strlen(BsStrtblGet(F1_US(7, 8), 1)) * 20 / 2) / 2);
    Page_DrawTextLine(13, -1, 1, 20, textX, 6.0f + (185.0f + dlgObj->y), BsStrtblGet(8, 1));
    switch (gBrowserSub->dlgCursor) {
    case 1:
        buttonX = 138.0f + dlgObj->x;
        break;
    }
    if (dlgObj->glowDir == GLOW_RISING) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
    Prim_DrawSprite(color, PageTex_Get(0), buttonX, 185.0f + dlgObj->y, 84, F1_US(32, 31), 42, 32, 128, 64);
    Font_DoNothing();
}
#endif

/* A page texture's width and height, as Page_TileImage reads them.
   match: converted to float as unsigned ints */
#define TEX_W(n) ((f32)(u32)gBrowserWork->texWidth[n])
#define TEX_H(n) ((f32)(u32)gBrowserWork->texHeight[n])
/* match: Page_TileImage compiles to the game's code only at the compiler's optimization level 4 */
#pragma optimization_level 4
/* Tiles the page texture in slot texSlot over the object's rectangle, from its top left corner, row by row; the tiles
   of the last column and row are cut to the rectangle. Each tile reads one texel more than it draws, at its right and
   bottom edges. It stops after 512 tiles. Page_DrawObjBack draws a table's or cell's background image with it.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072A0E0
void Page_TileImage(BrowserObj *pageObj, u8 texSlot) {
    f32 overhang;
    f32 x;
    u8 tileCount;
    f32 y;
    f32 w;
    f32 h;
    f32 cutRight;
    f32 srcW;
    f32 cutBottom;
    f32 srcH;

    tileCount = 0;
    cutBottom = 0.0f;
    y = pageObj->y - gBrowserState->y;
    for (;;) {
        overhang = (y + TEX_H(texSlot)) - (pageObj->h + (pageObj->y - gBrowserState->y));
        if (overhang > 0.0f) {
            cutBottom = overhang;
            if (cutBottom == 0.0f) {
                return;
            }
        }
        cutRight = 0.0f;
        x = pageObj->x - gBrowserState->x;
        for (;;) {
            overhang = (x + TEX_W(texSlot)) - (pageObj->w + (pageObj->x - gBrowserState->x));
            if (overhang > 0.0f) {
                cutRight = overhang;
                if (cutRight == 0.0f) {
                    break;
                }
            }
            w = TEX_W(texSlot);
            h = TEX_H(texSlot);
            srcW = TEX_W(texSlot);
            srcH = TEX_H(texSlot);
            if ((cutRight == 0.0f || cutRight == 1.0f) && (cutBottom == 0.0f || cutBottom == 1.0f)) {
                srcW += 1.0f;
                srcH += 1.0f;
            } else if ((cutRight != 0.0f || cutRight == 1.0f) && (cutBottom == 0.0f || cutBottom == 1.0f)) {
                w -= cutRight;
                srcW += 1.0f - cutRight;
                srcH += 1.0f;
            } else if ((cutRight == 0.0f || cutRight == 1.0f) && cutBottom != 0.0f && cutBottom != 1.0f) {
                srcW += 1.0f;
                h -= cutBottom;
                srcH += 1.0f - cutBottom;
            } else {
                w -= cutRight;
                h -= cutBottom;
                srcW += 1.0f - cutRight;
                srcH += 1.0f - cutBottom;
            }
            Prim_DrawSprite(-1, gBrowserWork->texHandle[texSlot], x, y, w, h, 0, 0, srcW, srcH);
            tileCount++;
            if (tileCount > 512) {
                return;
            }
            if (cutRight > 0.0f) {
                break;
            }
            x += TEX_W(texSlot);
        }
        if (cutBottom > 0.0f) {
            return;
        }
        y += TEX_H(texSlot);
    }
}
#pragma optimization_level reset
