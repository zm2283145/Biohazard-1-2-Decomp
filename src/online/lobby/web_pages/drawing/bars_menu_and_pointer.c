/* BOTH GAMES | online > lobby > web pages > drawing > bars_menu_and_pointer.c */
/* NETWK.BIN: makes and steps the dialog objects: the scroll bars, the status line, the menu, the soft keyboard, the
   pointer and the dialog box.
   Each has a _Create function that takes a work object and sets its _Update and _Draw steps. Start at
   DlgVScroll_Create; the draw steps of the scroll bars, status line and dialog box, and the box's _Update, are in
   windows_and_scroll_bars.c.

   BsDialogTrans and BsCursorTrans are from Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/browser_dialogs.c. */
#define gBrowserState D_0023C090

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "netwk_browser.h"

extern char gStrEmpty[];
extern s16 D_003064D8[];
extern u32 D_003064D0[];

u32 strlen(const char *);
char *strcpy(char *, const char *);
void SoftKeyboard_set(s32, u8, u16, char *);
void set_font_glyph_sizes(s32, s32);
s32 SoftKeyboard_move(u8 *, s32, s32);
void func_00554E60(s32);
void SoftKeyboard_exit(void);
void SoftKeyboard_pos_set(f32 x, s16 y);

/* Draws layer 2's objects: the scroll bars and the status line. */
void BsHScrlBarTrans(void) {
    PageObj_DrawLayer(BLAYER_BARS);
}

/* Makes the bar at the page's right edge (mode 1): 16 by 380, below the top margin. */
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
            D_0023C08C->unk68E80 = 2;
        }
        break;
    }
}

/* The right bar's step: its look follows the state unk68E80; 3 and 4, a press, go back to 2 on the fourth frame. */
void DlgVScroll_Update(BrowserObj *obj) {
    switch (D_0023C08C->unk68E80) {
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
            D_0023C08C->unk68E80 = 2;
        }
        break;
    case 4:
        obj->state = 3;
        if (obj->timer++ > 2) {
            obj->timer = 0;
            D_0023C08C->unk68E80 = 2;
        }
        break;
    case 5:
        obj->state = 0x63;
        break;
    }
}

/* Draws layer 2's objects, as BsHScrlBarTrans does. */
void BsVScrlBarTrans(void) {
    PageObj_DrawLayer(BLAYER_BARS);
}

/* Makes the bar at the page's bottom edge (mode 1): 584 by 16. */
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
            D_0023C08C->unk68E81 = 2;
        }
        break;
    }
}

/* The bottom bar's step, as DlgVScroll_Update with unk68E81. */
void DlgHScroll_Update(BrowserObj *obj) {
    switch (D_0023C08C->unk68E81) {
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
            D_0023C08C->unk68E81 = 2;
        }
        break;
    case 4:
        obj->state = 3;
        if (obj->timer++ > 2) {
            obj->timer = 0;
            D_0023C08C->unk68E81 = 2;
        }
        break;
    case 5:
        obj->state = 0x63;
        break;
    }
}

/* Draws layer 2's objects, as BsHScrlBarTrans does. */
void BsTitleBarTrans(void) {
    PageObj_DrawLayer(BLAYER_BARS);
}

/* Makes the line under the bottom bar (mode 1), as wide as the screen less its margins. */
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
            *((u8 *)D_0023C08C + 0x68E82) = 1;
        }
        break;
    }
}

/* The line's step: its look follows the state unk68E82. */
void DlgStatus_Update(BrowserObj *obj) {
    switch (D_0023C08C->unk68E82) {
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

/* Draws layer 3's objects: the menu. */
void BsToolMenuTrans(void) {
    PageObj_DrawLayer(BLAYER_MENU);
}

/* Makes the menu (mode 1): 200 by 150 at 200, 150. */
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
            D_0023C08C->unk68E83 = 0;
        }
        break;
    }
}

/* The menu's step: its look follows the state unk68E83. */
void DlgMenu_Update(BrowserObj *obj) {
    switch (D_0023C08C->unk68E83) {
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
   an empty one when msg is too long. */
void Browser_OpenKeyboard(char *msg, s16 len, s32 color) {
    if ((u32)len > 0xFF) {
        len = 0xFF;
    }
    if (strlen(msg) > 0xFF) {
        strcpy(D_0023C08C->kbdText, gStrEmpty);
    } else {
        strcpy(D_0023C08C->kbdText, msg);
    }
    SoftKeyboard_set(0, color, len, msg);
}

/* A frame of the soft keyboard, for whatever form text is being typed: draws and steps it, and on its answer ends
   it and returns the typed text (1 accepted; -1 cancelled: the first byte is then -1), else 0. */
char *Browser_RunKeyboard(void) {
    s8 r;

    set_font_glyph_sizes(0x16, 0x16);
    r = SoftKeyboard_move((u8 *)D_0023C08C->kbdText, D_003064D8[0], (s16)(D_003064D0[0] % 0xFFFF));
    switch (r) {
    case 1:
        SoftKeyboard_exit();
        return D_0023C08C->kbdText;
    case -1:
        SoftKeyboard_exit();
        D_0023C08C->kbdText[0] = -1;
        return D_0023C08C->kbdText;
    case 0:
        SoftKeyboard_pos_set(64.0f, 0x12C);
        func_00554E60(0);
        break;
    }
    return 0;
}

/* Draws layer 4's objects: the soft keyboard. */
void BsSoftKbdTrans(void) {
    PageObj_DrawLayer(BLAYER_KEYBOARD);
}

/* Makes the soft keyboard's object (mode 1). */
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
            D_0023C08C->unk68E84 = 2;
        }
        break;
    }
}

/* The soft keyboard's step: its look follows the state unk68E84. */
void DlgInput_Update(BrowserObj *obj) {
    switch (D_0023C08C->unk68E84) {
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

/* Draws layer 8's objects: the pointer. */
// src: MH2 0x0072ED80
// src: MH1 0x005E4C80
void BsCursorTrans(void) {
    PageObj_DrawLayer(BLAYER_POINTER);
}

/* Makes the pointer (mode 1): 20 by 20 at 150, 100. */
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
            D_0023C08C->unk68E86 = 1;
            D_0023C08C->unk68E88 = 0;
        }
        break;
    }
}

/* The pointer's step: its look follows the state unk68E86. */
void DlgPointer_Update(BrowserObj *obj) {
    switch (D_0023C08C->unk68E86) {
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

/* Draws layer 6's objects: the dialog box. */
// src: MH2 0x0072F660
// src: MH1 0x005E54A0
void BsDialogTrans(void) {
    PageObj_DrawLayer(BLAYER_BOX);
}

/* Makes the dialog box (mode 1): 213 by 128 at 213, 128. */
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
            D_0023C08C->unk68E85 = 1;
        }
        break;
    }
}
