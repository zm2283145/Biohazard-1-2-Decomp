/* BOTH GAMES | online > lobby > web pages > input and focus > item_under_the_pointer.c */
/* NETWK.BIN: finds what the browser's pointer rests on.
   Page_PointAt leaves the scroll bars' strips alone, then looks for the item under the pointer and gives it the
   focus. */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"


/* A page item as the pointer test sees it. */
typedef struct {
    u8 used;                        /* 0x00 */
    u8 unk1;
    u8 type;                        /* 0x02 */
    u8 unk3[5 - 3];
    u8 enabled;                     /* 0x05 */
    u8 unk6[0x34 - 6];
    f32 x;                          /* 0x34 */
    f32 y;                          /* 0x38 */
    u8 unk3C[4];
    f32 width;                      /* 0x40 */
    f32 height;                     /* 0x44 */
    u8 unk48[0x60 - 0x48];
    u8 *text;                       /* 0x60 */
} NetBsSpot;

#define PAGE_STYLE (*(u16 *)(D_0023C090 + 0x18)) /* the page's style flags, PAGE_STYLE_* */
#define CURSOR_X (*(s16 *)(D_0023C094 + 0x10))
#define CURSOR_Y (*(s16 *)(D_0023C094 + 0x12))

#ifdef NON_MATCHING /* loop registers and strength reduction differ, 152 of 160 words; try level 2 */
/* Puts the focus on the page item under the pointer; over a scroll bar or over no item the focus stays as it was. Sets
   the status line's state to 1 when the page has a status bar, and when no item is under the pointer. */
void Page_PointAt(void) {
    s32 i;

    if ((PAGE_STYLE & 4) >> 2) {
        D_0023C08C->unk68E82 = 1;
    }
    if ((PAGE_STYLE & 2) >> 1) {
        if (CURSOR_X > 0x270 - *(s16 *)(D_0023C090 + 0x20)) {
            return;
        }
        if ((PAGE_STYLE & 4) >> 2) {
            if (CURSOR_Y > 0x19C - *(s16 *)(D_0023C090 + 0x1C) && CURSOR_Y < 0x1AC) {
                return;
            }
        } else if (CURSOR_Y > 0x1B0 - *(s16 *)(D_0023C090 + 0x1C)
                   && CURSOR_Y < 0x1C0 - *(s16 *)(D_0023C090 + 0x1C)) {
            return;
        }
    }
    for (i = 0; i < 500; i++) {
        NetBsSpot *item = (NetBsSpot *)D_0023C08C->unk5FFC0[i];
        f32 dx;
        f32 dy;

        if (item == NULL) {
            break;
        }
        if (item->used == 0) {
            continue;
        }
        dx = item->x - *(s32 *)(D_0023C090 + 4);
        if (CURSOR_X < dx) {
            continue;
        }
        if (!(CURSOR_X <= item->width + dx)) {
            continue;
        }
        dy = item->y - *(s32 *)(D_0023C090 + 8);
        if (CURSOR_Y <= dy) {
            continue;
        }
        if (!(CURSOR_Y < item->height + dy)) {
            continue;
        }
        switch (item->type) {
        case 2:
        case 0x11:
        case 0x12:
            if (*item->text != 0) {
                D_0023C08C->focus = i;
                return;
            }
            break;
        case 0xD:
            if ((item->used == 3 || item->used == 5) && item->enabled != 0) {
                D_0023C08C->focus = i;
                return;
            }
            break;
        case 6:
        case 7:
            D_0023C08C->focus = i;
            return;
        }
    }
    D_0023C08C->unk68E82 = 1;
}
#endif
