/* BOTH GAMES | online > lobby > web pages > page layout > inputs_and_lists.c */
/* NETWK.BIN: lays out a form's inputs and drop-down lists on the page.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/layout_text.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define Layout_PenNewLine pos_cr
#define Layout_WrapBefore wrap_before_item
#define Draw_TextInput stockTextField
#define Draw_PasswordInput stockPassField
#define Draw_Submit stockSendButton
#define Draw_Reset stockResetButton
#define Draw_Radio stockRadioButton
#define Draw_Checkbox stockCheckBox
#define Draw_Hidden stockHiddenField
#define Layout_SelectEnd Disp_End_PullDown
#define Layout_Wrap wrap_to_next_line
#define Layout_CenterOffset get_center_data

#include "capcom/html.h"
#include "html_math.h"
#include "capcom/browser.h"
#include "sce.h"

void Layout_WrapBefore(u16 *xPtr, u16 *yPtr, u16 w, HtmlLine **linePtr);

/* match: these functions are built at -O4; the game's -O3 gives other code. */

#pragma push
#pragma optimization_level 4
/* Moves the pen to the start of the next line.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0074A520
// src: MH1 0x00602E40
void Layout_PenNewLine(HtmlPen *pen, HtmlLine **linePtr) {
    pen->x = 0;
    pen->y += (*linePtr)->h;
    pen->runX = pen->x;
    pen->runY = pen->y;
    pen->lineUsed = 0;
}

/* The key code (1-4 or 17) an access key gives a link, an input or a
 * map area (the key a page comment set, HtmlState.accessKey), which it
 * clears.
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x0074A720
// src: MH1 0x00603020
u8 Html_MapKeyCode(u8 *key) {
    u8 keyCode = 0;

    switch (*key) {
    case 8:
        keyCode = 3;
        break;
    case 11:
        keyCode = 2;
        break;
#if defined(VERSION_F1_US) || (defined(NETFRONT_REGIONAL) && defined(VERSION_F2))
    case 9:                         /* US File 1 and File 2's US and PAL discs give this key no code */
        break;
#else
    case 9:
#endif
    case 10:
        keyCode = 1;
        break;
    case 40:
        keyCode = 4;
        break;
    case 44:
        keyCode = 1;
        break;
    case 45:
        keyCode = 2;
        break;
    case 46:
        keyCode = 3;
        break;
    case 47:
        keyCode = 17;
        break;
    }
    *key = 0;
    return keyCode;
}

/* Lays out and draws an <INPUT> of w characters (w pixels for an image) at
 * x, y; the pen moves past it.
 * File 1 JP/US + File 2 only.
 * Both games. */
void Layout_Input(u16 x, u16 y, u16 *runX, u16 *penX, u16 w) {
    HtmlLine *line;
    u16 pw = 0;
    u8 key;

    line = &gHtml->lines[gHtml->lineNo];
    if (gHtml->measure == HTML_PASS_LAYOUT) {
        if (gHtml->input.type != HTML_INPUT_IMAGE) {
            if (line->h < 20) {
                line->h = 20;
            }
        } else if (line->h < gHtml->input.height) {
            line->h = gHtml->input.height;
        }
    }
    switch (gHtml->input.type) {
    case HTML_INPUT_TEXT:
        if (w < 2) {
            w = 2;
        }
        pw = w * 8 + 8;
        Layout_WrapBefore(&x, &y, pw, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            key = Html_MapKeyCode(&gHtml->accessKey);
            Draw_TextInput(x, y + line->h - 20, x + pw, y + line->h, (u8 *)gHtml->input.name,
                           (u8 *)gHtml->input.value, gHtml->input.maxLength, key);
        }
        break;
    case HTML_INPUT_PASSWORD:
        if (w < 2) {
            w = 2;
        }
        pw = w * 8 + 8;
        Layout_WrapBefore(&x, &y, pw, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            key = Html_MapKeyCode(&gHtml->accessKey);
            Draw_PasswordInput(x, y + line->h - 20, x + pw, y + line->h, (u8 *)gHtml->input.name,
                               (u8 *)gHtml->input.value, gHtml->input.maxLength, key);
        }
        break;
    case HTML_INPUT_SUBMIT:
        if (w < 2) {
            w = 2;
        }
        pw = w * 8 + 8;
        Layout_WrapBefore(&x, &y, pw, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_Submit(x, y + line->h - 20, x + pw, y + line->h, (u8 *)gHtml->input.value);
        }
        break;
    case HTML_INPUT_RESET:
        if (w < 2) {
            w = 2;
        }
        pw = w * 8 + 8;
        Layout_WrapBefore(&x, &y, pw, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_Reset(x, y + line->h - 20, x + pw, y + line->h, (u8 *)gHtml->input.value);
        }
        break;
    case HTML_INPUT_RADIO:
        pw = 20;
        Layout_WrapBefore(&x, &y, 20, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            key = Html_MapKeyCode(&gHtml->accessKey);
            Draw_Radio(x, y + line->h - 20, gHtml->input.checked, (u8 *)gHtml->input.name,
                          (u8 *)gHtml->input.value, key);
        }
        break;
    case HTML_INPUT_CHECKBOX:
        pw = 20;
        Layout_WrapBefore(&x, &y, 20, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            key = Html_MapKeyCode(&gHtml->accessKey);
            Draw_Checkbox(x, y + line->h - 20, gHtml->input.checked, (u8 *)gHtml->input.name,
                          (u8 *)gHtml->input.value, key);
        }
        break;
    case HTML_INPUT_HIDDEN:
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_Hidden((u8 *)gHtml->input.name, (u8 *)gHtml->input.value);
        }
        break;
    case HTML_INPUT_IMAGE:
        pw = w;
        Layout_WrapBefore(&x, &y, w, &line);
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_InputImage(x, y + line->h - gHtml->input.height, x + pw, y + line->h, (u8 *)gHtml->input.name,
                          (u8 *)gHtml->input.src, (u8 *)gHtml->input.alt);
        }
        break;
    }
    *runX = *penX = *runX + pw;
}

/* <INPUT ...>'s ">": the control's width (characters, or pixels for an image) and its layout. A hidden field is
   handed to the page's form (Draw_Hidden) and then, as in the image case, takes the picture's width.
   File 1 JP/US + File 2 only.
   Both games. */
void Layout_InputEnd(void) {
    u16 w = 0;

    switch (gHtml->input.type) {
    case HTML_INPUT_TEXT:
    case HTML_INPUT_PASSWORD:
        if (gHtml->input.size) {
            w = gHtml->input.size;
        } else {
            w = 16;
        }
        break;
    case HTML_INPUT_SUBMIT:
    case HTML_INPUT_RESET:
    case HTML_INPUT_RADIO:
    case HTML_INPUT_CHECKBOX:
        if (gHtml->input.size) {
            w = gHtml->input.size;
        } else {
            w = strlen(gHtml->input.value);
        }
        break;
    case HTML_INPUT_HIDDEN:
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
            Draw_Hidden((u8 *)gHtml->input.name, (u8 *)gHtml->input.value);
        }
        /* falls through */
    case HTML_INPUT_IMAGE:
        w = gHtml->input.width;
        break;
    default:
        return;
    }
    if (gHtml->tableDepth != 0) {
        Layout_CellInput(w);
        return;
    }
    Layout_Input(gHtml->indent + gHtml->pen.runX, gHtml->pen.runY, &gHtml->pen.runX,
                  &gHtml->pen.x, w);
    if (gHtml->measure == HTML_PASS_MEASURE) {
        Html_MaxU16(&gHtml->pageWidth, gHtml->pen.left + gHtml->pen.x);
    }
}

/* </SELECT>: the list's box (8 pixels a character of the longest option,
 * plus 24) is laid out and drawn.
 * File 1 JP/US + File 2 only.
 * Both games. */
void Layout_SelectEnd(void) {
    HtmlLine *line;
    u16 x2;
    u16 x;
    u16 off;
    u16 rx;

    if (gHtml->tableDepth != 0) {
        Layout_CellSelectEnd();
        return;
    }
    line = &gHtml->lines[gHtml->lineNo];
    rx = gHtml->pen.runX;
    x = gHtml->indent + rx;
    if (rx != 0 && gHtml->width < x + (gHtml->selectWidth * 8 + 24)) {
        x = Layout_Wrap(&line, x);
    } else {
        x += gHtml->pen.left;
    }
    gHtml->pen.x += gHtml->selectWidth * 8 + 24;
    x2 = gHtml->pen.x + (gHtml->indent + gHtml->pen.left);
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        off = Layout_CenterOffset(line);
        Draw_SelectEnd(x + off, gHtml->pen.runY + line->h - 20, x2 + off, gHtml->pen.runY + line->h);
    }
    gHtml->pen.runX = gHtml->pen.x;
    gHtml->pen.lineUsed = 1;
    if (gHtml->measure == HTML_PASS_LAYOUT && line->h < 20) {
        line->h = 20;
    }
}

#pragma pop
