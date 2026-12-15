/* BOTH GAMES | online > lobby > web pages > drawing > shapes.c */
/* NETWK.BIN: draws the shapes pages are made of: rectangles, lines, triangles, frames and pieces of pictures.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_draw.c, src/lobby/browser_prims.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_dr.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gBrowserState D_0023C090

#include "capcom/common_9.h"
#include "capcom/net_mode.h"
#include "capcom/item_2.h"
#include "capcom/scene_2.h"
#include "capcom/em_2.h"
#include "capcom/player.h"
#include "capcom/save.h"
#include "capcom/pad_2.h"
#include "capcom/lobby_vobj.h"
#include "capcom/lobby_state.h"
#include "capcom/lobby_globals.h"
#include "capcom/nethttp.h"
#include "capcom/render_state.h"
#include "capcom/ee_stdarg.h"
#include "capcom/browser.h"
#include "capcom/window.h"
#include "capcom/text.h"
#include "capcom/texture.h"
#include "capcom/draw_helpers.h"
#include "capcom/font.h"
#include "netwk_browser.h"
#include "sprite2d.h"

void BsSetRenderState(s32 state, u32 value);
void net_flps0004(Rect2D *r);
void initialize_render_state_if_flag_clear(void);
void flSetRenderState(s32, s32);
extern s32 gDrawCallbackCount;
extern void (*gDrawCallbacks[])(void);
s32 chopLine(f32 *, f32 *, f32 *, f32 *);

/* Draws a filled rectangle, its corners cut down to whole dots. Neither game links this copy: theirs is Prim_DrawRect
   in rectangles_and_sprites.c, the same code. */
// src: MH1 0x005E5E20
void BsDrawRectangle(f32 x0, f32 y0, f32 x1, f32 y1, u32 color) {
    Rect2D r;

    BsSetRenderState(1, 0);
    r.x0 = x0;
    r.y0 = y0;
    r.x1 = x1;
    r.y1 = y1;
    r.color = color;
    net_flps0004(&r);
}

/* Draws a flat triangle in color, untextured. */
// src: MH2 0x00730030
// src: MH1 0x005E5D50
void BsDrawTriangle(u32 color, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2) {
    PrimTri tri;

    BsSetRenderState(1, 0);
    tri.color = color;
    tri.x0 = x0;
    tri.y0 = y0;
    tri.x1 = x1;
    tri.y1 = y1;
    tri.x2 = x2;
    tri.y2 = y2;
    Prim_Tri(&tri);
}

/* Sets the render state the browser draws with and runs each of its gDrawCallbackCount draw callbacks. */
void run_browser_draw_callbacks(void) {
    void (**fn)(void);
    s32 n;

    initialize_render_state_if_flag_clear();
    flSetRenderState(0xD, 0);
    flSetRenderState(0x5F, 4);
    flSetRenderState(0x60, 0);
    flSetRenderState(0x5E, 0x32);
    flSetRenderState(0x63, 0x10000);
    flSetRenderState(0x6C, 0);
    for (n = gDrawCallbackCount, fn = gDrawCallbacks; n != 0; n--, fn++) {
        (*fn)();
    }
    flSetRenderState(0x6C, 1);
}

/*
 * Draws a filled rectangle in color from its top left to its bottom right
 * corner, each corner first clamped to the 640 x 448 screen (the top edge
 * is clamped to 640, not 448, as in the game's code). The colour is the
 * first parameter, as in the line draws: only in this order do the callers
 * set up their arguments as the game's code does.
 */
// src: MH2 0x00725360
// src: MH1 0x005DBA80
void Draw_RectClipped(s32 color, f32 left, f32 top, f32 right, f32 bottom) {
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;

    x1 = left;
    y1 = top;
    x2 = right;
    y2 = bottom;
    if (x1 < 0.0f) {
        x1 = 0.0f;
    }
    if (y1 < 0.0f) {
        y1 = 0.0f;
    }
    if (!(x2 <= 640.0f)) {
        x2 = 640.0f;
    }
    if (!(y2 <= 448.0f)) {
        y2 = 448.0f;
    }
    if (!(x1 <= 640.0f)) {
        x1 = 640.0f;
    }
    if (!(y1 <= 640.0f)) {
        y1 = 640.0f;
    }
    if (x2 < 0.0f) {
        x2 = 0.0f;
    }
    if (y2 < 0.0f) {
        y2 = 0.0f;
    }
    Prim_DrawRect(color, x1, y1, x2, y2);
}

/*
 * Draws a filled triangle in color through the three points, unless it is
 * off the screen: nothing is drawn when the third point is left of or
 * above the screen, or the first point right of or below it. The points
 * are not clamped. Page_DrawObjBack draws a cell border's corners with it.
 */
// src: MH2 0x00725450
// src: MH1 0x005DBB70
void Draw_TriClipped(s32 color, f32 x0, f32 y0, f32 x1, f32 y1, f32 x2, f32 y2) {
    if (x2 < 0.0f) {
        return;
    }
    if (y2 < 0.0f) {
        return;
    }
    if (!(x0 <= 640.0f)) {
        return;
    }
    if (!(y0 <= 448.0f)) {
        return;
    }
    BsDrawTriangle(color, x0, y0, x1, y1, x2, y2);
}

/*
 * Draws one small mark from the browser's first texture at (x, y): the
 * pointer (PAGE_WIDGET_POINTER, or _POINTER_ACTIVE over something it can
 * act on; both 3 pixels up and left of the point), a radio button or a
 * check box, off or on. Other kinds draw nothing.
 */
// src: MH2 0x007254C0
void Page_DrawMark(u8 kind, f32 x, f32 y) {
    switch (kind) {
    case PAGE_WIDGET_POINTER:
        Prim_DrawSprite(-1, PageTex_Get(0), -3.0f + x, -3.0f + y, 32, 32, 193, 65, 224, 96);
        break;
    case PAGE_WIDGET_POINTER_ACTIVE:
        Prim_DrawSprite(-1, PageTex_Get(0), -3.0f + x, -3.0f + y, 32, 32, 161, 65, 192, 96);
        break;
    case PAGE_WIDGET_RADIO_OFF:
        Prim_DrawSprite(-1, PageTex_Get(0), x, y, 20, 20, 224, 192, 240, 208);
        break;
    case PAGE_WIDGET_RADIO_ON:
        Prim_DrawSprite(-1, PageTex_Get(0), x, y, 20, 20, 240, 192, 256, 208);
        break;
    case PAGE_WIDGET_CHECK_OFF:
        Prim_DrawSprite(-1, PageTex_Get(0), x, y, 20, 20, 224, 208, 240, 224);
        break;
    case PAGE_WIDGET_CHECK_ON:
        Prim_DrawSprite(-1, PageTex_Get(0), x, y, 20, 20, 240, 208, 256, 224);
        break;
    }
}

/* Draws page texture id whole at x, y, w by h. */
void draw_browser_dynamic_graphic_rectangle(u16 id, f32 x, f32 y, f32 w, f32 h) {
    Prim_DrawSprite(-1, D_0023C08C->texHandle[id], x, y, w, h, 0, 0, D_0023C08C->texWidth[id], D_0023C08C->texHeight[id]);
}

/* Draws the dialog frame: four 32 pixel corners and the stretched edges and middle between them. */
void drawDialogMenu(f32 x0, f32 y0, f32 x1, f32 y1) {
    f32 w = x1 - x0 - 64.0f;
    f32 h = y1 - y0 - 64.0f;
    f32 yt;

    Prim_DrawSprite(-1, PageTex_Get(0), x0, y0, 32, 32, 2, 2, 34, 34);
    Prim_DrawSprite(-1, PageTex_Get(0), 32.0f + x0, y0, w, 32, 34, 2, 40, 34);
    Prim_DrawSprite(-1, PageTex_Get(0), x1 - 32.0f, y0, 32, 32, 34, 2, 2, 34);
    yt = 32.0f + y0;
    Prim_DrawSprite(-1, PageTex_Get(0), x0, yt, 32, h, 2, 24, 34, 40);
    Prim_DrawSprite(-1, PageTex_Get(0), 32.0f + x0, yt, w, h, 24, 24, 32, 32);
    Prim_DrawSprite(-1, PageTex_Get(0), x1 - 32.0f, yt, 32, h, 34, 26, 2, 40);
    Prim_DrawSprite(-1, PageTex_Get(0), x0, y1 - 32.0f, 32, 32, 2, 34, 34, 2);
    Prim_DrawSprite(-1, PageTex_Get(0), 32.0f + x0, y1 - 32.0f, w, 32, 34, 34, 40, 2);
    Prim_DrawSprite(-1, PageTex_Get(0), x1 - 32.0f, y1 - 32.0f, 32, 32, 34, 34, 2, 2);
}

/* Clips the rectangle to the screen and, unless it is off it, draws it one pixel wider and taller: a vertical line. */
void Draw_VLineClipped(u32 color, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (chopLine(&x0, &y0, &x1, &y1) != 0) {
        Prim_DrawRect(color, x0, y0, 1.0f + x1, 1.0f + y1);
    }
}

/*
 * Clips the rectangle from (x0, y0) to (x1, y1) to the screen
 * (chopLine) and, unless it is off the screen, draws it in color
 * one pixel taller. Every caller passes the same y twice, so it draws a
 * horizontal line one pixel high.
 */
// src: MH2 0x00726550
// src: MH1 0x005DCEF0
void Draw_HLineClipped(s32 color, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (chopLine(&x0, &y0, &x1, &y1) != 0) {
        Prim_DrawRect(color, x0, y0, x1, 1.0f + y1);
    }
}

/*
 * Draws a frame thickness pixels thick in color around the rectangle from
 * (x0, y0) to (x1, y1), clipped to the page view: the corners are kept
 * inside the page's margins and its 584 by 380 view, and nothing is
 * drawn when the top left corner lies right of or below the view. The
 * focus draws frame the focused object with it. Both branches of the
 * style test are the same; the test stays as the game's code has it.
 */
// src: MH2 0x007265C0
void Page_DrawFrame(s32 color, s32 thickness, f32 x0, f32 y0, f32 x1, f32 y1) {
    BrowserState *pageState = gBrowserState;
    s16 left = pageState->marginLeft;
    s16 top;

    if (x0 < left) {
        x0 = left;
    }
    top = pageState->marginTop;
    if (y0 < top) {
        y0 = top;
    }
    if (x1 > 640 - pageState->marginRight) {
        x1 = (s16)(640 - pageState->marginRight);
    }
    if (y1 > 448 - pageState->marginBottom) {
        y1 = (s16)(448 - pageState->marginBottom);
    }
    if ((pageState->style & PAGE_STYLE_STATUS_BAR) >> 2 && (pageState->style & PAGE_STYLE_VSCROLL) >> 1) {
        if (x0 > left + PAGE_VIEW_W - 1) {
            return;
        }
        if (y0 > top + PAGE_VIEW_H - 1) {
            return;
        }
        if (x1 > left + PAGE_VIEW_W) {
            x1 = (s16)(left + PAGE_VIEW_W);
        }
        if (y1 > top + PAGE_VIEW_H) {
            y1 = (s16)(top + PAGE_VIEW_H);
        }
    } else {
        if (x0 > left + PAGE_VIEW_W - 1) {
            return;
        }
        if (y0 > top + PAGE_VIEW_H - 1) {
            return;
        }
        if (x1 > left + PAGE_VIEW_W) {
            x1 = (s16)(left + PAGE_VIEW_W);
        }
        if (y1 > top + PAGE_VIEW_H) {
            y1 = (s16)(top + PAGE_VIEW_H);
        }
    }
    Prim_DrawRect(color, x0, y0, x1, y0 + thickness);
    Prim_DrawRect(color, x1 - thickness, y0, x1, y1);
    Prim_DrawRect(color, x0, y1 - thickness, x1, y1);
    Prim_DrawRect(color, x0, y0, x0 + thickness, y1);
}

/*
 * Draws a one-pixel frame in color around the rectangle from (x0, y0) to
 * (x1, y1), its corners kept inside the page's margins. It frames the
 * drop-down list, an image not yet loaded and the choice in the browser's
 * menu box.
 */
// src: MH2 0x007268C0
void Page_DrawThinFrame(s32 color, f32 x0, f32 y0, f32 x1, f32 y1) {
    BrowserState *pageState = gBrowserState;

    if (x0 < pageState->marginLeft) {
        x0 = pageState->marginLeft;
    }
    if (y0 < pageState->marginTop) {
        y0 = pageState->marginTop;
    }
    if (x1 > 640 - pageState->marginRight) {
        x1 = (s16)(640 - pageState->marginRight);
    }
    if (y1 > 448 - pageState->marginBottom) {
        y1 = (s16)(448 - pageState->marginBottom);
    }
    Prim_DrawRect(color, x0, y0, x1, 1.0f + y0);
    Prim_DrawRect(color, x1 - 1.0f, y0, x1, y1);
    Prim_DrawRect(color, x0, y1 - 1.0f, x1, y1);
    Prim_DrawRect(color, x0, y0, 1.0f + x0, y1);
}

/*
 * Clips the rectangle with corners (*x0, *y0) and (*x1, *y1) to the 640 x 448
 * screen in place and returns 1, or returns 0 when it lies wholly off the
 * screen (its left edge right of the screen, its right edge left of it,
 * and so for the top and bottom). The left and top edges are clamped to
 * 0, the right to 640 and the bottom to 448. The line draws call it.
 */
// src: MH2 0x0072AAF0
// src: MH1 0x005E0ED0
s32 chopLine(f32 *x0, f32 *y0, f32 *x1, f32 *y1) {
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;

    left = *x0;
    if (left < 0.0f) {
        *x0 = 0.0f;
    } else if (!(left <= 640.0f)) {
        return 0;
    }
    right = *x1;
    if (right < 0.0f) {
        return 0;
    }
    if (!(right <= 640.0f)) {
        *x1 = 640.0f;
    }
    top = *y0;
    if (top < 0.0f) {
        *y0 = 0.0f;
    } else if (!(top <= 448.0f)) {
        return 0;
    }
    bottom = *y1;
    if (bottom < 0.0f) {
        return 0;
    }
    if (!(bottom <= 448.0f)) {
        *y1 = 448.0f;
    }
    return 1;
}

/*
 * Darkens the whole screen with a half-transparent black rectangle.
 * func_005783D0, which draws the frame, calls it to dim the page behind a dialog.
 */
// src: MH2 0x0072A590
// src: MH1 0x005E09D0
void drawScreenFilter(void) {
    Draw_RectClipped(BROWSER_DIM, 0.0f, 0.0f, 640.0f, 448.0f);
}

/*
 * Draws a page object's background, before the objects themselves
 * (DlgPage_Draw calls it for each object, last to first), when it lies on
 * the page view: a table's colour and, with a border, a one-pixel bevel;
 * a cell's fill, or its border (a bevel of light and dark edges, or one
 * colour); a loaded table or cell background image, tiled. The light
 * edges are grey on a white page. The scroll x is declared before the
 * kind, and the colour local serves only the test and the first
 * rectangle: only so does the compiler assign registers as the game did.
 */
// src: MH2 0x00726C30
void Page_DrawObjBack(BrowserObj *pageObj) {
    f32 innerY;
    f32 x0;
    f32 innerX;
    f32 y0;
    f32 x;
    f32 y;
    f32 x1;
    f32 y1;
    s32 scrollX;
    s32 kind;
    s32 color; /* the test and the first rectangle; the others read pageObj->color again, as the game does */
    BrowserState *pageState;

    kind = pageObj->kind;
    switch (kind) {
    case PAGE_OBJ_CELL:
    case PAGE_OBJ_TABLE:
        break;
    case PAGE_OBJ_IMAGE:
        if (pageObj->sub == PAGE_IMG_LOADED && pageObj->active == PAGE_IMG_CELL_BACK) {
            break;
        }
    default:
        return;
    }
    pageState = gBrowserState;
    scrollX = pageState->x;
    x = pageObj->x;
    if (!(x <= (f32)(scrollX + 640 - pageState->marginRight))) {
        return;
    }
    if (x < (f32)scrollX - pageObj->w) {
        return;
    }
    y = pageObj->y;
    if (y < (f32)pageState->y - pageObj->h) {
        return;
    }
    if (!(y <= (f32)(pageState->y + 428))) {
        return;
    }
    x0 = x - (f32)scrollX;
    y0 = y - (f32)pageState->y;
    x1 = x0 + pageObj->w;
    y1 = y0 + pageObj->h;
    switch (kind) {
    case PAGE_OBJ_IMAGE:
        Page_TileImage(pageObj, pageObj->tex);
        return;
    case PAGE_OBJ_CELL:
        switch (pageObj->sub) {
        case PAGE_CELL_BORDER:
            if (pageObj->field == 0) {
                return;
            }
            color = pageObj->color;
            if (color <= 0) {
                if (pageState->bgColor == -1) {
                    Draw_RectClipped(BROWSER_BEVEL_LIGHT, x0, y0, x0 + (f32)(u32)pageObj->field, y1);
                    Draw_RectClipped(BROWSER_BEVEL_LIGHT, x0, y0, x1, y0 + (f32)(u32)pageObj->field);
                } else {
                    Draw_RectClipped(-1, x0, y0, x0 + (f32)(u32)pageObj->field, y1);
                    Draw_RectClipped(-1, x0, y0, x1, y0 + (f32)(u32)pageObj->field);
                }
                Draw_RectClipped(BROWSER_BEVEL_DARK, x1 - (f32)(u32)pageObj->field, y0 + (f32)(u32)pageObj->field, x1,
                                 y1);
                Draw_RectClipped(BROWSER_BEVEL_DARK, x0 + (f32)(u32)pageObj->field, y1 - (f32)(u32)pageObj->field, x1,
                                 y1);
                Draw_TriClipped(BROWSER_BEVEL_DARK, x0, y1, x0 + (f32)(u32)pageObj->field, y1,
                                x0 + (f32)(u32)pageObj->field, y1 - (f32)(u32)pageObj->field);
                Draw_TriClipped(BROWSER_BEVEL_DARK, x1, y0, x1, y0 + (f32)(u32)pageObj->field,
                                x1 - (f32)(u32)pageObj->field, y0 + (f32)(u32)pageObj->field);
                return;
            } else {
                Draw_RectClipped(color | 0xFF000000, x0, y0, x0 + (f32)(u32)pageObj->field, y1);
                Draw_RectClipped(pageObj->color | 0xFF000000, x0, y0, x1, y0 + (f32)(u32)pageObj->field);
                Draw_RectClipped(pageObj->color | 0xFF000000, x1 - (f32)(u32)pageObj->field - 1.0f,
                                 y0 + (f32)(u32)pageObj->field, x1, y1);
                Draw_RectClipped(pageObj->color | 0xFF000000, x0 + (f32)(u32)pageObj->field,
                                 y1 - (f32)(u32)pageObj->field - 1.0f, x1, y1);
            }
            return;
        case PAGE_CELL_FILL:
            if (pageObj->color >= 0) {
                Draw_RectClipped(pageObj->color | 0xFF000000, x0, y0, x1, y1);
                return;
            }
            break;
        }
        break;
    case PAGE_OBJ_TABLE:
        if (pageObj->color >= 0) {
            Draw_RectClipped(pageObj->color | 0xFF000000, x0, y0, x1, y1);
        }
        if (pageObj->field != 0) {
            innerY = 1.0f + y0;
            innerX = 1.0f + x0;
            Draw_HLineClipped(BROWSER_BEVEL_DARK, innerX, innerY, x0 - 1.0f + pageObj->w, innerY);
            Draw_VLineClipped(BROWSER_BEVEL_DARK, innerX, innerY, innerX, y0 - 1.0f + pageObj->h);
            if (gBrowserState->bgColor == -1) {
                Draw_VLineClipped(BROWSER_BEVEL_LIGHT, x1, y0, x1, y1);
                Draw_HLineClipped(BROWSER_BEVEL_LIGHT, x0, y1, x1, y1);
            } else {
                {
                    f32 rightX = x0 - 1.0f + pageObj->w;
                    Draw_VLineClipped(-1, rightX, y0 - 1.0f, rightX, y0 - 1.0f + pageObj->h);
                }
                {
                    f32 bottomY = y0 - 1.0f + pageObj->h;
                    Draw_HLineClipped(-1, x0 - 1.0f, bottomY, x0 - 1.0f + pageObj->w, bottomY);
                }
            }
        }
        break;
    }
}
