// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | online > lobby > web pages > drawing > bars_menu_and_pointer.c */
/* NETWK.BIN: makes and steps the dialog objects: the scroll bars, the status line, the menu, the soft keyboard, the
   pointer and the dialog box.
   Each has a _Create function that takes a work object and sets its _Update and _Draw steps. Start at
   DlgVScroll_Create; the draw steps of the scroll bars, status line and dialog box, and the box's _Update, are in
   windows_and_scroll_bars.c.

   BsDialogTrans and BsCursorTrans are from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_dialogs.c. */

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"
#include "web_pages.h"
#include "netwk_ext_decls.h"
#include "cri/string_2.h"
#include "netwk_f2_screens.h"
#include "bars_menu_and_pointer_externs.h"
#include "netwk_ver.h"

u32 strlen(const char *);
s32 SoftKeyboard_move(u8 *, s32, s32);

/* Draws layer 2's objects: the scroll bars and the status line.
   File 1 JP/US + File 2 only.
   Both games. */
void BsHScrlBarTrans(void) {
    PageObj_DrawLayer(BLAYER_BARS);
}

/* Makes the bar at the page's right edge (mode 1): 16 by 380, below the top margin.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgVScroll_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_BARS, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgVScroll_Update;
            obj->draw = DlgVScroll_Draw;
            obj->x = 0x270 - gBrowserState->marginRight;
            obj->y = gBrowserState->marginTop;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 16.0f;
            obj->h = 380.0f;
            obj->state = 0;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            obj->timer = 0;
            gBrowserWork->dlgVScrollState = 2;
        }
        break;
    }
}

/* The right bar's step: its look follows the state dlgVScrollState; 3 and 4, a press, go back to 2 on the fourth frame.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgVScroll_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgVScrollState) {
    case 1:
        obj->state = 0;
        break;
    case 2:
        obj->state = 1;
        break;
    case 3:
        obj->state = 2;
        if (obj->timer++ > 2) {
            obj->timer = 0;
            gBrowserWork->dlgVScrollState = 2;
        }
        break;
    case 4:
        obj->state = 3;
        if (obj->timer++ > 2) {
            obj->timer = 0;
            gBrowserWork->dlgVScrollState = 2;
        }
        break;
    case 5:
        obj->state = 0x63;
        break;
    }
}

/* Draws layer 2's objects, as BsHScrlBarTrans does.
   File 1 JP/US + File 2 only.
   Both games. */
void BsVScrlBarTrans(void) {
    PageObj_DrawLayer(BLAYER_BARS);
}

/* Makes the bar at the page's bottom edge (mode 1): 584 by 16.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgHScroll_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_BARS, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgHScroll_Update;
            obj->draw = DlgHScroll_Draw;
            obj->x = gBrowserState->marginLeft;
            obj->y = 0x19C - gBrowserState->marginBottom;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 584.0f;
            obj->h = 16.0f;
            obj->state = 0;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            obj->timer = 0;
            gBrowserWork->dlgHScrollState = 2;
        }
        break;
    }
}

/* The bottom bar's step, as DlgVScroll_Update with dlgHScrollState.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgHScroll_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgHScrollState) {
    case 1:
        obj->state = 0;
        break;
    case 2:
        obj->state = 1;
        break;
    case 3:
        obj->state = 2;
        if (obj->timer++ > 2) {
            obj->timer = 0;
            gBrowserWork->dlgHScrollState = 2;
        }
        break;
    case 4:
        obj->state = 3;
        if (obj->timer++ > 2) {
            obj->timer = 0;
            gBrowserWork->dlgHScrollState = 2;
        }
        break;
    case 5:
        obj->state = 0x63;
        break;
    }
}

/* Draws layer 2's objects, as BsHScrlBarTrans does.
   File 1 JP/US + File 2 only.
   Both games. */
void BsTitleBarTrans(void) {
    PageObj_DrawLayer(BLAYER_BARS);
}

/* Makes the line under the bottom bar (mode 1), as wide as the screen less its margins.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgStatus_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_BARS, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgStatus_Update;
            obj->draw = DlgStatus_Draw;
            obj->x = gBrowserState->marginLeft;
            obj->y = 0x1AC - gBrowserState->marginBottom;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 0x280 - gBrowserState->marginLeft - gBrowserState->marginRight;
            obj->h = 20.0f;
            obj->state = 0;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgStatusState = BDLG_STATUS_TITLE;
        }
        break;
    }
}

/* The line's step: its look follows the state dlgStatusState.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgStatus_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgStatusState) {
    case 4:
        obj->state = 0;
        break;
    case 1:
        obj->state = 1;
        break;
    case 2:
        obj->state = 2;
        break;
    case 3:
        obj->state = 3;
        break;
    case 5:
        obj->state = 0x63;
        break;
    }
}

/* Draws layer 3's objects: the menu.
   File 1 JP/US + File 2 only.
   Both games. */
void BsToolMenuTrans(void) {
    PageObj_DrawLayer(BLAYER_MENU);
}

/* Makes the menu (mode 1): 200 by 150 at 200, 150.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgMenu_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_MENU, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgMenu_Update;
            obj->draw = DlgMenu_Draw;
            obj->x = 200.0f;
            obj->y = 150.0f;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 200.0f;
            obj->h = 150.0f;
            obj->state = 0;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgMenuState = 0;
        }
        break;
    }
}

/* The menu's step: its look follows the state dlgMenuState.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgMenu_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgMenuState) {
    case 0:
        obj->state = 0;
        break;
    case 1:
        obj->state = 1;
        break;
    case 2:
        obj->state = 0x63;
        break;
    }
}

/* Starts typing on msg with room for len characters (at most 255), and keeps a copy of it as the soft keyboard's text:
   an empty one when msg is too long.
   File 1 JP/US + File 2 only.
   Both games. */
void Browser_OpenKeyboard(char *msg, s16 len, s32 color) {
    if ((u32)len > 0xFF) {
        len = 0xFF;
    }
    if (strlen(msg) > 0xFF) {
        strcpy(gBrowserWork->kbdText, gStrEmpty);
    } else {
        strcpy(gBrowserWork->kbdText, msg);
    }
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    SoftKeyboard_pos_set(66.0f, 0x12C);
#endif
    SoftKeyboard_set(0, color, len, msg);
}

/* A frame of the soft keyboard, for whatever form text is being typed: draws and steps it, and on its answer ends
   it and returns the typed text (1 accepted; -1 cancelled: the first byte is then -1), else 0.
   File 1 JP/US + File 2 only.
   Both games. */
char *Browser_RunKeyboard(void) {
    s8 r;

    set_font_glyph_sizes(0x16, 0x16);
#if defined(NETFRONT_REGIONAL) && defined(VERSION_F2)
    {
        /* the US and PAL discs pass two words of the main program's pad state as they are */
        extern s32 D_us_00300888, D_us_00300880;

        r = SoftKeyboard_move((u8 *)gBrowserWork->kbdText, D_us_00300888, D_us_00300880);
    }
#else
    r = SoftKeyboard_move((u8 *)gBrowserWork->kbdText, gCtrlCur[0], (s16)(gCtrl[0] % 0xFFFF));
#endif
    switch (r) {
    case 1:
        SoftKeyboard_exit();
        return gBrowserWork->kbdText;
    case -1:
        SoftKeyboard_exit();
        gBrowserWork->kbdText[0] = -1;
        return gBrowserWork->kbdText;
    case 0:
        SoftKeyboard_pos_set(F2_WEST(64.0f, 66.0f), 0x12C);
        DispSoftkeyboard(0);
        break;
    }
    return 0;
}

/* Draws layer 4's objects: the soft keyboard.
   File 1 JP/US + File 2 only.
   Both games. */
void BsSoftKbdTrans(void) {
    PageObj_DrawLayer(BLAYER_KEYBOARD);
}

/* Makes the soft keyboard's object (mode 1).
   File 1 JP/US + File 2 only.
   Both games. */
void DlgInput_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_KEYBOARD, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgInput_Update;
            obj->draw = DlgInput_Draw;
            obj->x = 0.0f;
            obj->y = 0.0f;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 0.0f;
            obj->h = 0.0f;
            obj->state = 1;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgInputState = 2;
        }
        break;
    }
}

/* The soft keyboard's step: its look follows the state dlgInputState.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgInput_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgInputState) {
    case 2:
        obj->state = 0;
        break;
    case 1:
        obj->state = 1;
        break;
    case 3:
        obj->state = 0x63;
        break;
    }
}

/* Draws layer 8's objects: the pointer.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072ED80
// src: MH1 0x005E4C80
void BsCursorTrans(void) {
    PageObj_DrawLayer(BLAYER_POINTER);
}

/* Makes the pointer (mode 1): 20 by 20 at 150, 100.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgPointer_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_POINTER, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgPointer_Update;
            obj->draw = DlgPointer_Draw;
            obj->x = 150.0f;
            obj->y = 100.0f;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 20.0f;
            obj->h = 20.0f;
            obj->state = 0;
            obj->glowDir = 0;
            obj->blink = 0;
            obj->glow = 5;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgPointerState = 1;
            gBrowserWork->cursorOnLink = 0;
        }
        break;
    }
}

/* The pointer's step: its look follows the state dlgPointerState.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgPointer_Update(BrowserObj *obj) {
    switch (gBrowserWork->dlgPointerState) {
    case 2:
        obj->state = 0;
        break;
    case 1:
        obj->state = 1;
        break;
    case 3:
        obj->state = 0x63;
        break;
    }
}

/* Draws layer 6's objects: the dialog box.
   File 1 JP/US + File 2 only. */
#include "netwk_ver.h"
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])
/* object i again, through the address of its slot taken as a number (see DlgPointer_Draw's match: note) */
#define PAGE_OBJ_BY_SLOT(i) (*(BrowserObj **)((u32)&gBrowserWork->pageObj[i]))
#define POINTER_GLOW_STEP BY_GAME(15, F2_REG(40, 40, 15))   /* how fast the frame's glow pulses (File 2's is faster) */
/* Draws the pointer, or the focus. Nothing on a plain page, nor while the browser's first page is requested, parsed
   or fading in. Without a free pointer the focused object's frame pulses. With one, the pointer is tested against
   the page's links and form fields: the one under it is framed and becomes the focus, and the pointer is drawn
   active.
   match: between the x test and the width test the object is read again through the address of its slot, taken as
   a number, into `target`, and the width test spells that read out once more (the compiler joins the two); the
   height is read through `target`, x and y through the plain list. The original works this one address out apart
   from the list's other reads (lui/ori, then a load at offset 0), as it does in Page_Click and Page_PointAt, which
   have the same form. The glow's step is 40 in File 2.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 src/lobby/browser_dialogs.c DlgPointer_Draw (mh2-decomp, CC0), with Outbreak's status bar test
void DlgPointer_Draw(BrowserObj *obj) {
    u16 i;
    s8 onTarget;
    s32 color;
    f32 x;
    f32 y;
    f32 pointerX;
    f32 pointerY;
    BrowserObj *target;

    switch (obj->state) {
    case BOBJ_STATE_HIDDEN:
        return;
    case BOBJ_STATE_SHOWN:
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        return;
    }
    if (gBrowserState->plain != 0) {
        return;
    }
    if (gBrowserState->initMode != 0) {
        switch (gBrowserState->page) {
        case PAGE_LOAD_REQUESTED:
        case PAGE_LOAD_PARSING:
            return;
        }
        if (gBrowserState->fade != 0) {
            return;
        }
    }
    if ((gBrowserState->style & PAGE_STYLE_POINTER) == 0) {
        if (gBrowserWork->focus == 0) {
            gBrowserSub->cursorX = gBrowserState->marginLeft * 2;
            gBrowserSub->cursorY = 414;
        } else {
            if ((s8)gBrowserWork->cursorOnLink != 0) {
                obj->blink = 0;
                gBrowserWork->cursorOnLink = 0;
            }
            if (obj->blink <= 0) {
                obj->glow = POINTER_GLOW_STEP;
            }
            if (obj->blink >= 255) {
                obj->glow = -POINTER_GLOW_STEP;
            }
            obj->blink += obj->glow;
            if (gBrowserWork->dlgBoxKind != BDLG_KIND_NONE) {
                return;
            }
            Page_DrawFocus(obj);
        }
        return;
    }
    switch (gBrowserWork->dlgStatusState) {
    case BDLG_STATUS_TARGET:
        onTarget = 1;
        break;
    default:
        onTarget = 0;
        break;
    }
    if (gBrowserSub->cursorX > gBrowserState->marginLeft + PAGE_VIEW_W) {
        onTarget = 0;
    }
    if (gBrowserSub->cursorY > gBrowserState->marginTop + PAGE_VIEW_H) {
        onTarget = 0;
    }
    switch (gBrowserWork->dlgBoxKind) {
    case BDLG_KIND_NONE:
    case BDLG_KIND_LOADING:
        if (gBrowserWork->dlgMenuState == BDLG_MENU_HIDDEN && PAGE_OBJ(gBrowserSub->activeObj) != NULL
            && PAGE_OBJ(gBrowserSub->activeObj)->kind != PAGE_OBJ_SELECT
) {
            if ((gBrowserState->style & PAGE_STYLE_STATUS_BAR) >> 2) {
                if (!(gBrowserSub->cursorY < 412 - gBrowserState->marginBottom)) {
                    break;
                }
            } else if (!(gBrowserSub->cursorY < 432 - gBrowserState->marginBottom)) {
                break;
            }
            for (i = 0; i < PAGE_OBJ_COUNT; i++) {
                if (PAGE_OBJ(i) == NULL) {
                    break;
                }
                if (!PAGE_OBJ(i)->active) {
                    continue;
                }
                switch (PAGE_OBJ(i)->kind) {
                case PAGE_OBJ_STRUCK:
                case PAGE_OBJ_UNDERLINED:
                    if ((u8)*PAGE_OBJ(i)->s1 == 0) {
                        continue;
                    }
                    goto check;
                case PAGE_OBJ_IMAGE:
                    if (PAGE_OBJ(i)->active == PAGE_IMG_MAP) {
                        goto check;
                    }
                    if (PAGE_OBJ(i)->active != PAGE_IMG_INPUT) {
                        continue;
                    }
                case PAGE_OBJ_LINK:
                case PAGE_OBJ_TEXT_INPUT:
                case PAGE_OBJ_PASSWORD:
                case PAGE_OBJ_SELECT:
                case PAGE_OBJ_SUBMIT:
                case PAGE_OBJ_RESET:
                case PAGE_OBJ_BUTTON:
                case PAGE_OBJ_RADIO:
                case PAGE_OBJ_CHECKBOX:
                check:
                    x = PAGE_OBJ(i)->x - (f32)gBrowserState->x;
                    pointerX = gBrowserSub->cursorX;
                    if (pointerX < x) {
                        continue;
                    }
                    target = PAGE_OBJ_BY_SLOT(i);
                    if (!(pointerX <= PAGE_OBJ_BY_SLOT(i)->w + x)) {
                        continue;
                    }
                    y = PAGE_OBJ(i)->y - (f32)gBrowserState->y;
                    pointerY = gBrowserSub->cursorY;
                    if (pointerY <= y) {
                        continue;
                    }
                    if (!(pointerY < target->h + y)) {
                        continue;
                    }
                    if ((s8)gBrowserWork->cursorOnLink != 0) {
                        obj->blink = 0;
                        gBrowserWork->cursorOnLink = 0;
                    }
                    if (obj->blink <= 0) {
                        obj->glow = POINTER_GLOW_STEP;
                    }
                    if (obj->blink >= 255) {
                        obj->glow = -POINTER_GLOW_STEP;
                    }
                    obj->blink += obj->glow;
                    color = obj->glow > 0 ? 0xFF808080 : 0xFF0A0A0A;
                    Page_DrawFrame(color, 3, PAGE_OBJ(i)->x - (f32)gBrowserState->x - 2.0f,
                                   PAGE_OBJ(i)->y - (f32)gBrowserState->y - 2.0f,
                                   2.0f + (PAGE_OBJ(i)->x + PAGE_OBJ(i)->w - (f32)gBrowserState->x),
                                   2.0f + (PAGE_OBJ(i)->y + PAGE_OBJ(i)->h - (f32)gBrowserState->y));
                    if (PAGE_OBJ(i)->kind == PAGE_OBJ_LINK) {
                        if (PAGE_OBJ(i - 1) != NULL && PAGE_OBJ(i - 1)->active &&
                            strcmp(PAGE_OBJ(i - 1)->s1, PAGE_OBJ(i)->s1) == 0) {
                            Page_DrawFrame(color, 3, PAGE_OBJ(i - 1)->x - (f32)gBrowserState->x - 2.0f,
                                           PAGE_OBJ(i - 1)->y - (f32)gBrowserState->y - 2.0f,
                                           2.0f + (PAGE_OBJ(i - 1)->x + PAGE_OBJ(i - 1)->w - (f32)gBrowserState->x),
                                           2.0f + (PAGE_OBJ(i - 1)->y + PAGE_OBJ(i - 1)->h - (f32)gBrowserState->y));
                        }
                        if (PAGE_OBJ(i + 1) != NULL && PAGE_OBJ(i + 1)->active &&
                            strcmp(PAGE_OBJ(i + 1)->s1, PAGE_OBJ(i)->s1) == 0) {
                            Page_DrawFrame(color, 3, PAGE_OBJ(i + 1)->x - (f32)gBrowserState->x - 2.0f,
                                           PAGE_OBJ(i + 1)->y - (f32)gBrowserState->y - 2.0f,
                                           2.0f + (PAGE_OBJ(i + 1)->x + PAGE_OBJ(i + 1)->w - (f32)gBrowserState->x),
                                           2.0f + (PAGE_OBJ(i + 1)->y + PAGE_OBJ(i + 1)->h - (f32)gBrowserState->y));
                        }
                    }
                    onTarget = 1;
                    gBrowserWork->focus = i;
                    goto done;
                default:
                    continue;
                }
            }
        }
        break;
    }
done:
    switch (onTarget) {
    case 0:
        Page_DrawMark(PAGE_WIDGET_POINTER, gBrowserSub->cursorX, gBrowserSub->cursorY);
        break;
    case 1:
        Page_DrawMark(PAGE_WIDGET_POINTER_ACTIVE, gBrowserSub->cursorX, gBrowserSub->cursorY);
        break;
    }
}

/* Draws the dialog box's layer of page objects.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072F660
// src: MH1 0x005E54A0
void BsDialogTrans(void) {
    PageObj_DrawLayer(BLAYER_BOX);
}

/* Makes the dialog box (mode 1): 213 by 128 at 213, 128.
   File 1 JP/US + File 2 only.
   Both games. */
void DlgBox_Create(s32 mode) {
    BrowserObj *obj;

    switch (mode) {
    case 1:
        obj = PageObj_Alloc(BLAYER_BOX, 0);
        if (obj != 0) {
            obj->visible = 1;
            obj->active = 1;
            obj->update = DlgBox_Update;
            obj->draw = DlgBox_Draw;
            obj->x = 213.0f;
            obj->y = 128.0f;
            obj->unk4C = 0;
            obj->unk50 = 0;
            obj->w = 213.0f;
            obj->h = 128.0f;
            obj->state = 0;
            obj->glowDir = 1;
            obj->blink = 0;
            obj->glow = 0;
            obj->unkE = 0;
            obj->unk10 = 0;
            gBrowserWork->dlgBoxKind = 1;
        }
        break;
    }
}

/* the object the dialog is open for */
#define ACTIVE ((BrowserObj *)gBrowserWork->pageObj[gBrowserSub->activeObj])

/* Draws the text box of the keyboard dialog and, when the keyboard closes, takes what was typed: into the page's text
   or password box, or, for a registration field, into the record being edited (gPersonalDataEdit).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 src/lobby/browser_draw.c DlgInput_Draw (mh2-decomp, CC0), with Outbreak's registration fields
void DlgInput_Draw(BrowserObj *obj) {
    char *text;
    s16 maxLen;
    s16 len;
    u16 i;

    switch (obj->state) {
    case BOBJ_STATE_HIDDEN:
        return;
    case BOBJ_STATE_SHOWN:
        break;
    case BOBJ_STATE_FREE:
        PageObj_Free(obj);
        gBrowserWork->freedObjs++;
        return;
    }
    Font_SetHalfType(1);
    text = Browser_RunKeyboard();
    Font_EndText();
    if (text == NULL) {
        return;
    }
    if (gBrowserWork->kbdText[0] == -1) {
        gBrowserSub->activeObj = 0;
        gBrowserSub->dlgMode = BDLG_MODE_PAGE;
        gBrowserWork->dlgInputState = BDLG_INPUT_IDLE;
        gBrowserWork->dlgPointerState = BDLG_POINTER_SHOWN;
        gBrowserWork->dlgMenuState = BDLG_MENU_HIDDEN;
        gBrowserState->page = PAGE_LOAD_IMAGES;
        return;
    }
    if (gBrowserSub->activeObj == 0) {
        SetNextURL(gBrowserWork->kbdText);
        gBrowserSub->activeObj = 0;
        gBrowserWork->dlgPointerState = BDLG_POINTER_SHOWN;
        gBrowserWork->dlgMenuState = BDLG_MENU_HIDDEN;
        if (gBrowserState->page == PAGE_LOAD_IMAGES) {
            gBrowserWork->dlgInputState = BDLG_INPUT_IDLE;
            To_ReqCancelWait(PAGE_LOAD_IMAGES);
            return;
        }
        Browser_ResetToModeOne();
    } else {
        maxLen = ACTIVE->sub;
        len = strlen(gBrowserWork->kbdText);
        if (ACTIVE->sub < len) {
            len = maxLen;
        }
        for (i = 0; i < len; i++) {
            *ACTIVE->s2 = gBrowserWork->kbdText[i];
            ACTIVE->s2++;
        }
        *ACTIVE->s2 = 0;
        ACTIVE->s2 -= len;
        if (ACTIVE->field == 4) {
            switch ((((u8 *)ACTIVE->s1)[1] - '0') + (((u8 *)ACTIVE->s1)[0] - '0') * 10) {
            case 0:
                memcpy(gPersonalDataEdit->box00, gBrowserWork->kbdText, len + 1);
                break;
            case 1:
                memcpy(gPersonalDataEdit->box01, gBrowserWork->kbdText, len + 1);
                break;
            case 2:
                switch (strlen(gBrowserWork->kbdText)) {
                case 1:
                    if (gBrowserWork->kbdText[0] == '0') {
                        *ACTIVE->s2 = 0;
                    } else {
                        gPersonalDataEdit->box02 = gBrowserWork->kbdText[0] - '0';
                    }
                    break;
                case 2:
                    gPersonalDataEdit->box02 = (gBrowserWork->kbdText[0] - '0') * 10 + (gBrowserWork->kbdText[1] - '0');
                    if (gPersonalDataEdit->box02 == 0) {
                        *ACTIVE->s2 = 0;
                    }
                    break;
                case 0:
                default:
                    gPersonalDataEdit->box02 = 0;
                    break;
                }
                break;
            case 3:
                memcpy(gPersonalDataEdit->box03, gBrowserWork->kbdText, 8);
                break;
            case 8:
                memcpy(gPersonalDataEdit->box00, gBrowserWork->kbdText, len + 1);
                break;
            case 5:
                memcpy(gPersonalDataEdit->box05, gBrowserWork->kbdText, len + 1);
                break;
            case 7:
                memcpy(gPersonalDataEdit->box07, gBrowserWork->kbdText, len + 1);
                break;
            }
        }
    }
    gBrowserSub->activeObj = 0;
    gBrowserSub->dlgMode = BDLG_MODE_PAGE;
    gBrowserWork->dlgPointerState = BDLG_POINTER_SHOWN;
    gBrowserWork->dlgInputState = BDLG_INPUT_IDLE;
    gBrowserState->page = PAGE_LOAD_IMAGES;
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

/* Clears the keyboard's text. */
const char gStrEmpty[] = "";
