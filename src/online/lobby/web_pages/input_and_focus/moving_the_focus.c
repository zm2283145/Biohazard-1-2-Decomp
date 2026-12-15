/* BOTH GAMES | online > lobby > web pages > input and focus > moving_the_focus.c */
/* NETWK.BIN: moves the focus to a page item and scrolls to show it.
   Page_ScrollToItem keeps the pointer's place on the screen and the page's scroll position together. */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"


/* The position part of a page item. */
typedef struct {
    u8 unk0[0x34];
    f32 x;                          /* 0x34 */
    f32 y;                          /* 0x38 */
} NetBsItemPos;

typedef struct { u8 unk0[0x5FFC0]; NetBsItemPos *items[0x1F4]; } NetBsItems;
#define ITEM(i) (((NetBsItems *)((i) * 4 + (u8 *)D_0023C08C))->items[0])
#define SCROLL_X (*(s32 *)(D_0023C090 + 4))
#define SCROLL_Y (*(s32 *)(D_0023C090 + 8))
#define EDGE (*(s16 *)(D_0023C090 + 0x1A))
#define CURSOR_X (*(s16 *)(D_0023C094 + 0x10))
#define CURSOR_Y (*(s16 *)(D_0023C094 + 0x12))

#ifdef NON_MATCHING /* two instructions long, 167 of 244 words differ; the float to int scroll steps are written differently */
/* Moves the focus to a page item, scrolling the page until the item shows, and returns 1. With scrollToIt 0 it
   refuses an item below or right of the unscrolled view (the scroll position is not counted): it clears the focus
   and returns 0. */
s32 Page_ScrollToItem(u16 index, s8 scrollToIt) {
    if (scrollToIt == 0) {
        NetBsItemPos *item = ITEM(index);

        if (!(item->y <= 0x19C - *(s16 *)(D_0023C090 + 0x1C))) {
            D_0023C08C->focus = 0;
            return 0;
        }
        if (!(item->x <= 0x270 - *(s16 *)(D_0023C090 + 0x20))) {
            D_0023C08C->focus = 0;
            return 0;
        }
    }
    CURSOR_Y = 10.0f + (ITEM(index)->y - SCROLL_Y);
    if (CURSOR_Y > 0x17C) {
        CURSOR_Y = 0x17C;
        SCROLL_Y += 10.0f + (ITEM(index)->y - (SCROLL_Y + 0x17C));
    }
    if (CURSOR_Y < EDGE) {
        CURSOR_Y = EDGE + 10;
        SCROLL_Y -= 10.0f + (SCROLL_Y - ITEM(index)->y);
        if (ITEM(index)->y - SCROLL_Y < EDGE) {
            SCROLL_Y -= EDGE - (ITEM(index)->y - SCROLL_Y);
        }
    }
    CURSOR_X = 10.0f + (ITEM(index)->x - SCROLL_X);
    if (CURSOR_X > 0x248) {
        CURSOR_X = 0x248;
        SCROLL_X += 10.0f + (ITEM(index)->x - (SCROLL_X + 0x248));
    }
    if (CURSOR_X < EDGE) {
        CURSOR_X = EDGE + 10;
        SCROLL_X -= 10.0f + (SCROLL_X - ITEM(index)->x);
        if (ITEM(index)->x - SCROLL_X < *(s16 *)(D_0023C090 + 0x1E)) {
            SCROLL_X -= *(s16 *)(D_0023C090 + 0x1E) - (ITEM(index)->x - SCROLL_X);
        }
    }
    D_0023C08C->focus = index;
    return 1;
}
#endif
