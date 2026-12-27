/* BOTH GAMES | online > lobby > web pages > drawing > page_objects_and_small_menu.c */
/* NETWK.BIN: two of the browser's draw tasks (BrowserObj.draw): the page's objects and a three-line menu.
   DlgPage_Draw draws the page: every item's background from the last to the first, then each item, shading the
   chosen one. DlgMenu_Draw draws the menu window. */
#include "common.h"
#include "netwk_ver.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "netwk_ext_decls.h"
#include "online_lobby_web_pages_drawing_decls.h"



/* match: the game's code for the functions below comes out at optimisation level 4 only. */
#pragma optimization_level 4

/* The page's draw task: draws the items' backgrounds from the last one, then the items in order, shading the chosen
   one.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgPage_Draw(BrowserObj *obj) {
    u16 i;
    BrowserObj *item;

    switch (obj->state) {
    case 0:
        return;
    case 1:
        break;
    case 99:
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        return;
    }
    if (gBrowserState->plain != 0) {
        return;
    }
    for (i = 499; i > 0; i--) {
        item = (BrowserObj *)gBrowserWork->pageObj[i];
        if (item != NULL && item->active != 0) {
            Page_DrawObjBack(item);
        }
    }
    for (i = 1; i < 500; i++) {
        item = (BrowserObj *)gBrowserWork->pageObj[i];
        if (item == NULL || item->active == 0) {
            break;
        }
        Page_DrawObj(item);
        if (gBrowserSub->activeObj == i) {
            f32 y = ((BrowserObj *)gBrowserWork->pageObj[i])->y - (f32)gBrowserState->y;
            f32 x = ((BrowserObj *)gBrowserWork->pageObj[i])->x - (f32)gBrowserState->x;

            Draw_RectClipped(0x400000FF, 1.0f + x, 1.0f + y,
                             ((BrowserObj *)gBrowserWork->pageObj[i])->w + (x - 2.0f),
                             ((BrowserObj *)gBrowserWork->pageObj[i])->h + (y - 1.0f));
        }
    }
    Page_DrawDropList(gBrowserSub->activeObj);
    Font_DoNothing();
}

/* The menu window's draw task: its frame, its three lines and a box around the chosen one.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgMenu_Draw(BrowserObj *obj) {
    u8 i;
    f32 y;

    switch (obj->state) {
    case 0:
    case 1:
        draw_page_frame_and_fade();
        if (obj->state == 0) {
            return;
        }
        break;
    case 99:
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        return;
    }
    obj->w = F1_US(200.0f, 210.0f);     /* US File 1's menu is wider, with its text further left */
    obj->h = 110.0f;
    drawDialogMenu(obj->x, obj->y - 20.0f, obj->x + obj->w, obj->y + obj->h);
    for (i = 0; i < 3; i++) {
        y = 20.0f + obj->y + (s32)i * 20;
        Page_DrawTextLine(0, -1, 0, 0x14, F1_US(40.0f, 20.0f) + obj->x, y, BsStrtblGet(3, i));
    }
    Font_DoNothing();
    y = obj->y + (gBrowserSub->dlgCursor * 20);
    Page_DrawThinFrame(-1, F1_US(40.0f, 20.0f) + obj->x - 2.0f, y - 2.0f, 2.0f + (F1_US(160.0f, 190.0f) + obj->x), 2.0f + (20.0f + y));
}
