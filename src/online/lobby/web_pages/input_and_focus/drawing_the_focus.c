/* BOTH GAMES | online > lobby > web pages > input and focus > drawing_the_focus.c */
/* NETWK.BIN: the frame or marker round the page item that has the focus.
   Page_DrawFocus is where to start: a button is marked by its own picture, anything else by a blinking frame. */
#include "common.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "online_lobby_web_pages_drawing_decls.h"


/* Marks the focused item: a button gets its skin piece (by its shape, in the cursor's colour), anything else a
   blinking frame cut off at the foot.
   File 2 marks it only while the cursor's glow is above zero, always in the bright colour.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 src/lobby/browser_draw.c Page_DrawFocus (mh2-decomp, CC0): the piece's switch and the calls
void Page_DrawFocus(BrowserObj *cursor) {
    BrowserObj *item;
    s32 idx;
    const BrowserState *state;
    u32 color;
    s8 piece;
    f32 limit;
    f32 top;
    f32 bottom;

#ifdef VERSION_F2
    if (cursor->glow <= 0) {
        return;
    }
    color = 0xFF808080;
#else
    if (cursor->glow > 0) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
#endif
    /* match: integer address arithmetic, as the original's code shows (each member's offset built with lui/ori and
       added, then a load at 0): the focus member is read through its address taken as a number, and the focus number
       is scaled in its own step and added to the table's address as a number. A plain pageObj[focus], or the same
       sums on u8 pointers, folds the big offsets into the loads and is 1 to 2 instructions short */
    idx = *(u16 *)((u32)&gBrowserWork->focus);
    idx *= 4;
    item = *(BrowserObj **)((u32)gBrowserWork->pageObj + idx);
    switch (item->kind) {
    case PAGE_OBJ_IMAGE:
        if (!((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2)) {
            switch (item->field & 0xF) {
            case 1:
                if ((item->field & 0x10) == 0x10) {
                    piece = PAGE_WIDGET_IMGBTN_3;
                } else {
                    piece = PAGE_WIDGET_IMGBTN_1;
                }
                break;
            case 2:
                piece = PAGE_WIDGET_IMGBTN_2;
                break;
            case 3:
                piece = PAGE_WIDGET_IMGBTN_3;
                break;
            case 4:
                piece = PAGE_WIDGET_IMGBTN_4;
                break;
            default:
                piece = 0;
                break;
            }
            if (piece) {
                Page_DrawWidget(
                    piece, item->x - gBrowserState->x, item->y - gBrowserState->y, 0.0f, 0.0f, color);
                if (gBrowserState->styleMode != 0) {
                    draw_page_frame_and_fade();
                }
                return;
            }
        }
        /* a button without a skin piece gets the frame too */
    case PAGE_OBJ_STRUCK:
    case PAGE_OBJ_UNDERLINED:
    case PAGE_OBJ_SUBMIT:
    case PAGE_OBJ_RESET:
    case PAGE_OBJ_BUTTON:
    case PAGE_OBJ_TEXT_INPUT:
    case PAGE_OBJ_PASSWORD:
    case PAGE_OBJ_SELECT:
    case PAGE_OBJ_RADIO:
    case PAGE_OBJ_CHECKBOX:
    case PAGE_OBJ_LINK:
    default:
        state = gBrowserState;
        top = item->y - state->y - 1.0f;
        limit = 448 - state->marginBottom;
        if (top <= limit) {
            bottom = 3.0f + (item->y + item->h - state->y);
            if (!(bottom <= limit)) {
                bottom = limit;
            }
            Page_DrawFrame(color, 3, item->x - state->x - 1.0f, top,
                           3.0f + (item->x + item->w - state->x), bottom);
        }
        break;
    }
}
