/* BOTH GAMES | online > lobby > web pages > drawing > windows_and_scroll_bars.c */
/* NETWK.BIN: draws the dialog box, the status line and the two scroll bars. */
#include "common.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "web_pages.h"


#define STATE_S16(o) (*(s16 *)(D_0023C090 + (o)))
#define STATE_S32(o) (*(s32 *)(D_0023C090 + (o)))

void draw_browser_atlas_skin_piece_or_composite_by_selector(s32 piece, s32 mode, f32 x, f32 y, f32 w, f32 h);
char *BsStrtblGet(s32 kind, s32 idx);
u8 *BsRouteCurrent(void);
void func_001B5F10(void);
void func_0057AE80(BrowserObj *);
void func_0057B340(BrowserObj *);
void func_0057B760(BrowserObj *);
void func_0057BA60(BrowserObj *);
void func_0057BEC0(BrowserObj *);

/* Picks the dialog box's frame: its layout and, where it has one, its rectangle. */
void DlgBox_Update(BrowserObj *obj) {
    switch (D_0023C08C->unk68E85) {
    case 1:
        if (D_0023C090[0x2E] == 8) {
            obj->state = 1;
        } else {
            obj->state = 0;
        }
        break;
    case 2:
        obj->state = 1;
        obj->x = 213.0f;
        obj->y = 128.0f;
        obj->w = 213.0f;
        obj->h = 128.0f;
        break;
    case 3:
        obj->state = 2;
        obj->x = 0x1F0 - *(s16 *)(D_0023C090 + 0x1E);
        obj->y = 0x16C - *(s16 *)(D_0023C090 + 0x1C);
        obj->w = 128.0f;
        obj->h = 64.0f;
        break;
    default:
        obj->state = 3;
        obj->x = 60.0f;
        obj->y = 60.0f;
        obj->w = 640.0f - 2.0f * obj->x;
        obj->h = 448.0f - 2.0f * obj->y;
        break;
    case 7:
        obj->state = 4;
        obj->x = 175.0f;
        obj->y = 102.0f;
        obj->w = 290.0f;
        obj->h = 244.0f;
        break;
    case 8:
        obj->state = 5;
        obj->x = 175.0f;
        obj->y = 102.0f;
        obj->w = 290.0f;
        obj->h = 244.0f;
        break;
    case 9:
    case 10:
        obj->state = 6;
        obj->x = 175.0f;
        obj->y = 102.0f;
        obj->w = 290.0f;
        obj->h = 244.0f;
        break;
    case 11:
        obj->state = 7;
        obj->x = 130.0f;
        obj->y = 82.0f;
        obj->w = 380.0f;
        obj->h = 284.0f;
        break;
    case 12:
        obj->state = 0x63;
        break;
    }
}

/* The dialog box's pulse: glow runs up to 0xFF and back in steps of 15, glowDir giving the direction. */
static inline void PulseWindow(BrowserObj *obj) {
    switch (obj->glowDir) {
    default:
        return;
    case 1:
        if (obj->glow < 0xFF) {
            obj->glow += 0xF;
        } else {
            obj->glowDir = 2;
        }
        break;
    case 2:
        if (obj->glow > 0) {
            obj->glow -= 0xF;
        } else {
            obj->glowDir = 1;
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is not finished yet. */
/* Draws the dialog box by the layout its state gives. */
void DlgBox_Draw(BrowserObj *obj) {
    switch (obj->state) {
    default:
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        PulseWindow(obj);
        break;
    }
    switch (obj->state) {
    default:
        return;
    case 0:
        obj->blink = 0;
        break;
    case 1:
    case 2:
        if (obj->blink++ > 600) {
            obj->blink = 0;
        }
        if (obj->blink >= 0) {
            s32 shade;

            PulseWindow(obj);
            shade = obj->glow;
            Prim_DrawSprite(shade << 16 | 0xFF000000 | shade << 8 | shade, PageTex_Get(0), 0x150, 0x16A, 0xE0, 0x20,
                            0, 0xE0, 0x100, 0x100);
        }
        break;
    case 3:
        func_0057AE80(obj);
        break;
    case 4:
        func_0057B340(obj);
        break;
    case 5:
        func_0057B760(obj);
        break;
    case 6:
        func_0057BA60(obj);
        break;
    case 7:
        func_0057BEC0(obj);
        break;
    case 0x63:
        PageObj_Free(obj);
        D_0023C08C->unk60DC4++;
        break;
    }
}

/* The vertical scroll bar: its two arrows, its track and, when the page can scroll, its thumb. */
#ifdef NON_MATCHING   /* 43 words: the switch value and the state pointer swap registers */
void DlgVScroll_Draw(BrowserObj *obj) {
    s16 x;
    s16 length;

    switch (obj->state) {
    case 0:
        return;
    case 1:
    case 2:
    case 3:
        break;
    case 0x63:
        PageObj_Free(obj);
        D_0023C08C->unk60DC4++;
        return;
    }
    if (D_0023C090[0x34] == 0 && (*(u16 *)(D_0023C090 + 0x18) & 2) >> 1) {
        x = 0x270 - STATE_S16(0x20);
        if (obj->state != 2) {
            draw_browser_atlas_skin_piece_or_composite_by_selector(0xA, 0, x, STATE_S16(0x1A), 16.0f, 16.0f);
        } else {
            draw_browser_atlas_skin_piece_or_composite_by_selector(0xE, 0, x, STATE_S16(0x1A), 16.0f, 16.0f);
        }
        draw_browser_atlas_skin_piece_or_composite_by_selector(0x12, 0, x, STATE_S16(0x1A) + 0x10, 16.0f, 380.0f);
        if (D_0023C090[0x2A] != 0) {
            if ((*(u16 *)(D_0023C090 + 0x18) & 4) >> 2) {
                length = 0x17C - STATE_S16(0x1A) - STATE_S16(0x1C);
            } else {
                length = 0x1A0 - STATE_S16(0x1A) - STATE_S16(0x1C);
            }
            STATE_S16(0x24) = STATE_S16(0x1A) + STATE_S32(8) * length / STATE_S32(0x10) + 0xE;
            draw_browser_atlas_skin_piece_or_composite_by_selector(0x13, 0, obj->x, STATE_S16(0x24), 16.0f,
                                                                   STATE_S16(0x22));
        } else {
            length = 0x17C - STATE_S16(0x1A) - STATE_S16(0x1C);
        }
        if ((*(u16 *)(D_0023C090 + 0x18) & 4) >> 2) {
            if (obj->state != 3) {
                draw_browser_atlas_skin_piece_or_composite_by_selector(0xB, 0, x, STATE_S16(0x1A) + length + 0x10,
                                                                       16.0f, 16.0f);
            } else {
                draw_browser_atlas_skin_piece_or_composite_by_selector(0xF, 0, x, STATE_S16(0x1A) + length + 0x10,
                                                                       16.0f, 16.0f);
            }
        } else {
            if (obj->state != 3) {
                draw_browser_atlas_skin_piece_or_composite_by_selector(0xB, 0, x, 0x1B0 - STATE_S16(0x1C), 16.0f,
                                                                       16.0f);
            } else {
                draw_browser_atlas_skin_piece_or_composite_by_selector(0xF, 0, x, 0x1B0 - STATE_S16(0x1C), 16.0f,
                                                                       16.0f);
            }
        }
    }
}
#endif

/* The bar under the page: the title, the address or the status line of what the first page item holds. */
void DlgStatus_Draw(BrowserObj *obj) {
    switch (obj->state) {
    case 0:
        return;
    case 1:
    case 2:
    case 3:
        break;
    case 0x63:
        PageObj_Free(obj);
        D_0023C08C->unk60DC4++;
        return;
    }
    if (D_0023C090[0x34] == 0 && (*(u16 *)(D_0023C090 + 0x18) & 4) >> 2) {
        draw_browser_atlas_skin_piece_or_composite_by_selector(6, 0, obj->x, obj->y, obj->w,
                                                               obj->h);
        if (D_0023C08C->unk68E84 != 1) {
            u8 *item = (u8 *)D_0023C08C->unk5FFC0[0];

            if (item != NULL) {
                switch (obj->state) {
                case 1:
                    if (*(u8 **)(item + 0x60) != NULL) {
                        Page_DrawTextLine(0xE, 0xFF000001, 0, 0x14, obj->x, obj->y, *(char **)(item + 0x60));
                    }
                    break;
                case 2:
                    Page_DrawTextLine(0xE, 0xFF000001, 0, 0x10, 2.0f + obj->x, 2.0f + obj->y, BsStrtblGet(4, 0));
                    Page_DrawTextLine(0xE, 0xFF000001, 0, 0x10,
                                      72.0f + (2.0f + obj->x), 2.0f + obj->y, (char *)BsRouteCurrent());
                    break;
                case 3:
                    Page_DrawTextLine(0xE, 0xFF000001, 0, 0x10,
                                      2.0f + obj->x, 2.0f + obj->y, *(char **)(item + 0x64));
                    break;
                }
            }
            if (D_0023C094[1] == 0) {
                func_001B5F10();
            }
        }
    }

}

/* The horizontal scroll bar: its two arrows, its track and, when the page can scroll, its thumb. */
void DlgHScroll_Draw(BrowserObj *obj) {
    s16 y;

    switch (obj->state) {
    case 0:
        return;
    case 1:
    case 2:
    case 3:
        break;
    case 0x63:
        PageObj_Free(obj);
        D_0023C08C->unk60DC4++;
        return;
    }
    if (D_0023C090[0x34] == 0 && (*(u16 *)(D_0023C090 + 0x18) & 2) >> 1) {
        y = STATE_S16(0x1A) + 0x17C;
        if (obj->state != 2) {
            draw_browser_atlas_skin_piece_or_composite_by_selector(0xC, 0, obj->x, y, 16.0f, 16.0f);
        } else {
            draw_browser_atlas_skin_piece_or_composite_by_selector(0x10, 0, obj->x, y, 16.0f, 16.0f);
        }
        draw_browser_atlas_skin_piece_or_composite_by_selector(0x14, 0, 16.0f + obj->x, y, 584.0f, 16.0f);
        if (D_0023C090[0x2B] != 0) {
            STATE_S16(0x28) = STATE_S16(0x20) + (STATE_S32(4) * 0x228 / STATE_S32(0xC) + 0x10);
            draw_browser_atlas_skin_piece_or_composite_by_selector(0x15, 0, STATE_S16(0x28), y, STATE_S16(0x26),
                                                                   16.0f);
        }
        if (obj->state != 3) {
            draw_browser_atlas_skin_piece_or_composite_by_selector(0xD, 0, 588.0f, y, 16.0f, 16.0f);
        } else {
            draw_browser_atlas_skin_piece_or_composite_by_selector(0x11, 0, 588.0f, y, 16.0f, 16.0f);
        }
    }
}
