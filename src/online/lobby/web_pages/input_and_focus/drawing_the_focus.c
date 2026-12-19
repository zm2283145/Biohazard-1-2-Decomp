/* BOTH GAMES | online > lobby > web pages > input and focus > drawing_the_focus.c */
/* NETWK.BIN: the frame or marker round the page item that has the focus.
   Page_DrawFocus is where to start: a button is marked by its own picture, anything else by a blinking frame. */
#include "common.h"
#include "web_pages.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

#define gBrowserState ((BrowserState *)D_0023C090)

void draw_browser_atlas_skin_piece_or_composite_by_selector(u8 piece, f32 x, f32 y, f32 width, f32 height);
void draw_page_frame_and_fade(void);

#ifdef NON_MATCHING /* 15 instructions short, 159 of 169 words differ; the switch compiles to another shape */
/* The skin piece that marks a button of this kind, 0 for none.
   Both games. */
static inline s8 FocusPiece(u8 shape) {
    switch (shape & 0xF) {
    case 1:
        if ((shape & 0x10) == 0x10) {
            return 4;
        }
        return 2;
    case 2:
        return 3;
    case 3:
        return 4;
    case 4:
        return 5;
    }
    return 0;
}

/* Marks the focused item: a button gets its skin piece, anything else a blinking frame cut off at the foot.
   Both games. */
void Page_DrawFocus(BrowserObj *work) {
    BrowserObj *item;
    u32 color;
    s32 piece;
    f32 limit;
    f32 top;
    f32 bottom;

    if (work->glow > 0) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
    item = (BrowserObj *)D_0023C08C->pageObj[D_0023C08C->focus];
    switch (item->kind) {
    case PAGE_OBJ_IMAGE:
        if (!((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2)) {
            piece = FocusPiece(item->field);
            if (piece != 0) {
                draw_browser_atlas_skin_piece_or_composite_by_selector(
                    piece, item->x - gBrowserState->x, item->y - gBrowserState->y, 0.0f, 0.0f);
                if (gBrowserState->styleMode != 0) {
                    draw_page_frame_and_fade();
                }
                break;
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
        top = item->y - gBrowserState->y - 1.0f;
        limit = 448 - gBrowserState->marginBottom;
        if (top <= limit) {
            bottom = 3.0f + (item->y + item->h - gBrowserState->y);
            if (!(bottom <= limit)) {
                bottom = limit;
            }
            Page_DrawFrame(color, 3, item->x - gBrowserState->x - 1.0f, top,
                           3.0f + (item->x + item->w - gBrowserState->x), bottom);
        }
        break;
    }
}
#endif
