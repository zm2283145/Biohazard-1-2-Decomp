/* BOTH GAMES | online > lobby > web pages > drawing > border_and_fade.c */
/* NETWK.BIN: the browser's frame: its borders or title bar, and the fade over them.
   The frame has two looks, plain borders or a title bar with its buttons, and a fade is drawn over whichever is
   shown. */
#include "common.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "capcom/html.h"
#include "capcom/browser.h"

#define gBrowserState ((BrowserState *)D_0023C090)

void Prim_DrawSprite(u32 color, u32 tex, s16 x, s16 y, s16 w, s16 h, s16 u1, s16 v1, s16 u2, s16 v2);
void Draw_RectClipped(s32 color, f32 left, f32 top, f32 right, f32 bottom);
void drawScreenFilter(void);
int strlen(const char *);

/* The sprites of the title bar's picture and of the two page buttons. */
#define BAR(x, y, w, h, u, v, uw, vh) Prim_DrawSprite(-1, PageTex_Get(2), x, y, w, h, u, v, uw, vh)
#define BUTTON(x, y, w, h, u, v, uw, vh) Prim_DrawSprite(-1, PageTex_Get(0), x, y, w, h, u, v, uw, vh)

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Draws the frame around the page: plain borders, or the title bar and its buttons, then any fade.
   File 1 only. */
void draw_page_frame_and_fade(void) {
    BrowserState *state = gBrowserState;
    s16 bottom;
    s8 *fade;

    if (state->styleMode == 0) {
        if (state->plain != 0) {
            Draw_RectClipped(0xFF000000, 0.0f, 0.0f, 640.0f, state->marginTop);
            Draw_RectClipped(0xFF000000, 0.0f, gBrowserState->marginTop, gBrowserState->marginLeft,
                             448 - gBrowserState->marginBottom);
            Draw_RectClipped(0xFF000000, 0.0f, 448 - gBrowserState->marginBottom, 640.0f, 448.0f);
            Draw_RectClipped(0xFF000000, 640 - gBrowserState->marginRight, gBrowserState->marginTop, 640.0f,
                             448 - gBrowserState->marginBottom);
        } else {
            Draw_RectClipped(0xFF000001, 0.0f, 0.0f, 640.0f, state->marginTop);
            Draw_RectClipped(0xFF000001, 0.0f, 448 - gBrowserState->marginBottom, 640.0f, 448.0f);
            if (gBrowserState->initMode == 0) {
                Draw_RectClipped(0xFF000001, 0.0f, gBrowserState->marginTop, gBrowserState->marginLeft,
                                 448 - gBrowserState->marginBottom);
                Draw_RectClipped(0xFF000001, 640 - gBrowserState->marginRight, gBrowserState->marginTop, 640.0f,
                                 448 - gBrowserState->marginBottom);
            }
        }
    } else {
        BAR(0, 0, 640, state->marginTop, 224, 0, 240, 16);
        bottom = gBrowserState->marginBottom;
        BAR(0, (s16)(448 - bottom), 640, bottom, 224, 0, 240, 16);
        switch (gBrowserState->styleMode) {
        case 0:
            break;
        case 1:
            BAR(32, 23, 112, 24, 0, 48, 112, 72);
            break;
        case 2:
        case 3:
            BAR(32, 23, 144, 24, 0, 0, 144, 24);
            BAR(184, 23, 112, 24, 0, 48, 112, 72);
            switch (gBrowserState->styleMode) {
            case 2:
                BAR(304, 31, 136, 16, 0, 88, 136, 104);
                break;
            case 3:
                BAR(304, 31, 96, 16, 0, 72, 96, 88);
                break;
            }
            break;
        case 4:
        case 5:
            BAR(32, 23, 176, 24, 0, 24, 176, 48);
            BAR(212, 23, 112, 24, 0, 48, 112, 72);
            switch (gBrowserState->styleMode) {
            case 4:
                BAR(332, 31, 136, 16, 0, 88, 136, 104);
                break;
            case 5:
                BAR(332, 31, 96, 16, 0, 72, 96, 88);
                break;
            }
            break;
        case 6:
            BAR(32, 23, 112, 24, 120, 48, 248, 72);
            break;
        }
        if ((gBrowserState->style & PAGE_STYLE_MSG_ICON) >> 8) {
            if (strlen(gBrowserState->msg) != 0) {
                BUTTON(480, 30, 72, 24, 128, 128, 224, 160);
                BUTTON(552, 30, 24, 24, 160, 0, 192, 32);
            } else {
                BUTTON(480, 30, 72, 24, 128, 96, 224, 128);
                BUTTON(552, 30, 24, 24, 160, 0, 192, 32);
            }
        }
    }
    if (!(gBrowserState->style & PAGE_STYLE_POINTER)
        && (D_0023C08C->dlgMenuState != 0 || D_0023C08C->dlgInputState != 2 || D_0023C08C->dlgBoxKind != 1)) {
        drawScreenFilter();
    }
    if (gBrowserState->initMode != 0) {
        fade = &gBrowserState->fade;
        if (*fade > 0) {
            (*fade)--;
            Draw_RectClipped((gBrowserState->fade * 0xFF / 16) << 24, 0.0f, 0.0f, 640.0f, 448.0f);
        } else if (*fade < 0) {
            (*fade)++;
            Draw_RectClipped((gBrowserState->fade * 0xFF / 16 + 0xFF) << 24, 0.0f, 0.0f, 640.0f, 448.0f);
        }
    }
}
