/* BOTH GAMES | online > lobby > web pages > input and focus > drawing_the_focus.c */
/* NETWK.BIN: the frame or marker round the page item that has the focus.
   Page_DrawFocus is where to start: a button is marked by its own picture, anything else by a blinking frame. */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"


/* A page item as this pass sees it. */
typedef struct {
    u8 unk0[2];
    u8 type;                        /* 0x02 */
    u8 unk3[0x34 - 3];
    f32 x;                          /* 0x34 */
    f32 y;                          /* 0x38 */
    u8 unk3C[4];
    f32 width;                      /* 0x40 */
    f32 height;                     /* 0x44 */
    u8 unk48[0x5D - 0x48];
    u8 shape;                       /* 0x5D: the button's kind; bit 4 picks the wide first one */
} NetBsFocusItem;

typedef struct {
    u8 unk0[0xC];
    s16 timer;                      /* 0x0C */
} NetBsFocusWork;

void draw_browser_atlas_skin_piece_or_composite_by_selector(u8 piece, f32 x, f32 y, f32 width, f32 height);
void Page_DrawFrame(u32 color, s32 width, f32 left, f32 top, f32 right, f32 bottom);
void func_005783D0(void);

#define SCROLL_X (*(s32 *)(D_0023C090 + 4))
#define SCROLL_Y (*(s32 *)(D_0023C090 + 8))

#ifdef NON_MATCHING /* 15 instructions short, 159 of 169 words differ; the switch compiles to another shape */
/* The skin piece that marks a button of this kind, 0 for none. */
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

/* Marks the focused item: a button gets its skin piece, anything else a blinking frame cut off at the foot. */
void Page_DrawFocus(NetBsFocusWork *work) {
    NetBsFocusItem *item;
    u32 color;
    s32 piece;
    f32 limit;
    f32 top;
    f32 bottom;

    if (work->timer > 0) {
        color = 0xFF808080;
    } else {
        color = 0xFF0A0A0A;
    }
    item = (NetBsFocusItem *)D_0023C08C->unk5FFC0[D_0023C08C->focus];
    switch (item->type) {
    case 0xD:
        if (!((*(u16 *)(D_0023C090 + 0x18) & 4) >> 2)) {
            piece = FocusPiece(item->shape);
            if (piece != 0) {
                draw_browser_atlas_skin_piece_or_composite_by_selector(piece, item->x - SCROLL_X, item->y - SCROLL_Y,
                                                                       0.0f, 0.0f);
                if (*(s8 *)(D_0023C090 + 0x5C3) != 0) {
                    func_005783D0();
                }
                break;
            }
        }
        /* a button without a skin piece gets the frame too */
    case 0x11:
    case 0x12:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 0xB:
    case 0xC:
    case 2:
    default:
        top = item->y - SCROLL_Y - 1.0f;
        limit = 448 - *(s16 *)(D_0023C090 + 0x1C);
        if (top <= limit) {
            bottom = 3.0f + (item->y + item->height - SCROLL_Y);
            if (!(bottom <= limit)) {
                bottom = limit;
            }
            Page_DrawFrame(color, 3, item->x - SCROLL_X - 1.0f, top, 3.0f + (item->x + item->width - SCROLL_X),
                           bottom);
        }
        break;
    }
}
#endif
