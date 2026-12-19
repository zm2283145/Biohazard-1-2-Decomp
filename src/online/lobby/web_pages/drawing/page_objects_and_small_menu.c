/* BOTH GAMES | online > lobby > web pages > drawing > page_objects_and_small_menu.c */
/* NETWK.BIN: two of the browser's draw tasks (BrowserObj.draw): the page's objects and a three-line menu.
   DlgPage_Draw draws the page: every item's background from the last to the first, then each item, shading the
   chosen one. DlgMenu_Draw draws the menu window. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "web_pages.h"

#define gBrowserState ((BrowserState *)D_0023C090)   /* the page on show and how the browser is running */
#define gBrowserSub ((BrowserSub *)D_0023C094)       /* the dialogs, the menu and the pointer */

void draw_page_frame_and_fade();
char *BsStrtblGet(s32 kind, s32 idx);
void drawDialogMenu(f32 x0, f32 y0, f32 x1, f32 y1);
void func_001B5F10(void);

/* match: the game's code for the functions below comes out at optimisation level 4 only. */
#pragma optimization_level 4

/* The page's draw task: draws the items' backgrounds from the last one, then the items in order, shading the chosen
   one.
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
        D_0023C08C->freedObjs++;
        return;
    }
    if (gBrowserState->plain != 0) {
        return;
    }
    for (i = 499; i > 0; i--) {
        item = (BrowserObj *)D_0023C08C->pageObj[i];
        if (item != NULL && item->active != 0) {
            Page_DrawObjBack(item);
        }
    }
    for (i = 1; i < 500; i++) {
        item = (BrowserObj *)D_0023C08C->pageObj[i];
        if (item == NULL || item->active == 0) {
            break;
        }
        Page_DrawObj(item);
        if (gBrowserSub->activeObj == i) {
            f32 y = ((BrowserObj *)D_0023C08C->pageObj[i])->y - (f32)gBrowserState->y;
            f32 x = ((BrowserObj *)D_0023C08C->pageObj[i])->x - (f32)gBrowserState->x;

            Draw_RectClipped(0x400000FF, 1.0f + x, 1.0f + y,
                             ((BrowserObj *)D_0023C08C->pageObj[i])->w + (x - 2.0f),
                             ((BrowserObj *)D_0023C08C->pageObj[i])->h + (y - 1.0f));
        }
    }
    Page_DrawDropList(gBrowserSub->activeObj);
    func_001B5F10();
}

#ifdef NON_MATCHING   /* the three lines' loop loads its constants in another order */
/* The menu window's draw task: its frame, its three lines and a box around the chosen one.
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
        D_0023C08C->freedObjs++;
        return;
    }
    obj->w = 200.0f;
    obj->h = 110.0f;
    drawDialogMenu(obj->x, obj->y - 20.0f, obj->x + obj->w, obj->y + obj->h);
    for (i = 0; i < 3; i++) {
        y = 20.0f + obj->y + (i * 20);
        Page_DrawTextLine(0, -1, 0, 0x14, 40.0f + obj->x, y, BsStrtblGet(3, i));
    }
    func_001B5F10();
    y = obj->y + (gBrowserSub->dlgCursor * 20);
    Page_DrawThinFrame(-1, 40.0f + obj->x - 2.0f, y - 2.0f, 2.0f + (160.0f + obj->x), 2.0f + (20.0f + y));
}
#endif
