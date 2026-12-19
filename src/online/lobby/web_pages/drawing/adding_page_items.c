/* BOTH GAMES | online > lobby > web pages > drawing > adding_page_items.c */
/* NETWK.BIN: adds what the parser found to the page: texts, links, buttons, lists, pictures, tables and forms.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_draw_cmds.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z104.c, src/lobby/f/lb_z117.c, src/lobby/f/lb_z128.c,
   src/lobby/f/lb_dd10.c,
   src/lobby/f/lb_dr2.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
#define gBrowserState D_0023C090
#define Draw_Cmd AppendWork
#define Draw_Title stockTitle
#define Page_Extend grow_page_size
#define Draw_Submit stockSendButton
#define Draw_Reset stockResetButton
#define Draw_PageButton stockSpButton
#define Draw_TextInput stockTextField
#define Draw_PasswordInput stockPassField
#define Draw_SelectBegin stockStartPulldown
#define Draw_Option stockMiddlePulldown
#define Draw_Radio stockRadioButton
#define Draw_Checkbox stockCheckBox
#define Draw_Cell draw_table_cell
#define Draw_FormBegin stockActionURL
#define Draw_Hidden stockHiddenField
#define gHtml D_0023C0A8

#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/common_9.h"
#include "capcom/html.h"

void *memset(void *dst, s32 c, u32 n);
char *strcpy(char *dst, const char *src);
void BsUrlBaseSet(char *url);
#define PAGE_TITLE_MAX 60
extern u8 kEmptyString[];             /* "" */
u32 strlen(const void *s);
extern char D_005F3490[];           /* " " */
extern char D_005F3498[];           /* a double-byte space */
s32 strcmp(const void *a, const void *b);
void Page_Extend(s32 x, s32 y);
extern const char gAnchorNameFormat[8]; /* "#%s" */
s32 sprintf(char *dst, const char *fmt, ...);
extern BrowserState *D_0023C090;
void Page_SetMargins(u8 mode, s32 marginMode);
void stockStartPulldown(u8 *name);
void stockTitle(u8 *text);
void *memcpy(void *dst, const void *src, u32 n);
void draw_table_cell(u16 x, u16 y, u16 right, u16 bottom, u8 size, s32 color, u8 border, s32 borderColor,
                       u8 *background);

/* Starts a new page.
   Both games. */
// src: MH2 0x0072AC00
void Html_NewPage(void) {
    Page_New();
}

/* <META>'s refresh: goes to url after secs seconds, counted in 30 frames each; 0 waits one second.
   Both games. */
void stockMetaRefresh(s32 secs, char *url) {
    memset(gBrowserState->url, 0, sizeof(gBrowserState->url));
    strcpy(gBrowserState->url, url);
    if (secs == 0) {
        D_0023C08C->refreshTimer = 30;
    } else {
        D_0023C08C->refreshTimer = secs * 30;
    }
}

/* The page's background colour; black on a page shown plain.
   Both games. */
void stockBgColor(u32 color) {
    if (gBrowserState->plain != 0) {
        gBrowserState->bgColor = 0xFF000000;
    } else {
        gBrowserState->bgColor = color | 0xFF000000;
    }
}

/* <BASE HREF>'s address: keeps it and has relative links read against it.
   Both games. */
// src: MH1 0x005E10B0
void stockBaseURL(char *url) {
    memset(gBrowserState->baseUrl, 0, sizeof(gBrowserState->baseUrl));
    strcpy(gBrowserState->baseUrl, url);
    BsUrlBaseSet(gBrowserState->baseUrl);
}

/* The page's title, at the bottom left, cut to PAGE_TITLE_MAX characters
 * (its end replaced by " ...").
 * Both games. */
// src: MH2 0x0072AD50
// src: MH1 0x005E1100
void Draw_Title(u8 *text) {
    if (strlen(text) > PAGE_TITLE_MAX) {
        text[PAGE_TITLE_MAX - 4] = ' ';
        text[PAGE_TITLE_MAX - 3] = '.';
        text[PAGE_TITLE_MAX - 2] = '.';
        text[PAGE_TITLE_MAX - 1] = '.';
        text[PAGE_TITLE_MAX] = 0;
    }
    Draw_Cmd(PAGE_OBJ_TITLE, 1, 16, 428, 0, 0, BROWSER_BLACK, 20, 0, 0, text, kEmptyString, kEmptyString);
}

/* A run of text in the given colour and size (nothing for a lone space,
 * single- or double-byte).
 * Both games. */
// src: MH2 0x0072ADE0
// src: MH1 0x005E1190
void Draw_Text(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 bold) {
    if (strcmp(text, D_005F3490) == 0 || strcmp(text, D_005F3498) == 0) {
        return;
    }
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_TEXT, 1, x, y, right, bottom, color, size, bold, 0, text, kEmptyString, kEmptyString);
}

/* A link: its text, and href, where it goes.
   Both games. */
// src: MH2 0x0072AEE0
// src: MH1 0x005E1290
void Draw_LinkText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *href, u8 *text, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_LINK, 1, x, y, right, bottom, color, size, bold, 0, text, href, kEmptyString);
}

/* A form's submit button, with its label.
   Both games. */
// src: MH2 0x0072AFB0
// src: MH1 0x005E1360
void Draw_Submit(u16 x, u16 y, u16 right, u16 bottom, u8 *src) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_SUBMIT, 1, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, src, kEmptyString, kEmptyString);
}

/* A form's reset button, with its label.
   Both games. */
// src: MH2 0x0072B050
// src: MH1 0x005E1400
void Draw_Reset(u16 x, u16 y, u16 right, u16 bottom, u8 *src) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_RESET, 1, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, src, kEmptyString, kEmptyString);
}

/* A form's image button (name, image src, alt text); nothing for an
 * empty box or a hidden page.
 * Both games. */
// src: MH2 0x0072B0F0
void Draw_InputImage(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *src, u8 *alt) {
    if (right - x <= 0 || bottom - y <= 0) {
        return;
    }
    if (Page_IsDataPage() == 0) {
        Page_Extend(right, bottom);
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_INPUT, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, name, src, alt);
    }
}

/* A page button, with its label.
   Both games. */
// src: MH2 0x0072B1E0
// src: MH1 0x005E1590
void Draw_PageButton(u16 x, u16 y, u16 right, u16 bottom, u8 *label) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_BUTTON, 1, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, label, kEmptyString, kEmptyString);
}

/*
 * A text box: name, value and maxlen. key is its access key code, which
 * also marks the login fields (1 to 3: at most 16 characters); a value
 * longer than maxlen is dropped, and maxlen is at most 255.
 * Both games.
 */
// src: MH2 0x0072B280
// src: MH1 0x005E1630
void Draw_TextInput(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *value, u16 maxlen, u8 key) {
    Page_Extend(right, bottom);
    if (key > 0 && key < 4 && maxlen > 16) {
        maxlen = 16;
    }
    if (maxlen < strlen(value)) {
        value = kEmptyString;
    }
    if (maxlen > 255) {
        maxlen = 255;
    }
    Draw_Cmd(PAGE_OBJ_TEXT_INPUT, 1, x, y, right, bottom, BROWSER_BLACK, 16, key, maxlen, name, value, kEmptyString);
}

/* A password box, as the text box above.
   Both games. */
// src: MH2 0x0072B3B0
// src: MH1 0x005E1760
void Draw_PasswordInput(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *value, u16 maxlen, u8 key) {
    Page_Extend(right, bottom);
    if (key > 0 && key < 4 && maxlen > 16) {
        maxlen = 16;
    }
    if (maxlen < strlen(value)) {
        value = kEmptyString;
    }
    if (maxlen > 255) {
        maxlen = 255;
    }
    Draw_Cmd(PAGE_OBJ_PASSWORD, 1, x, y, right, bottom, BROWSER_BLACK, 16, key, maxlen, name, value, kEmptyString);
}

/* A drop-down list's start (its name).
   Both games. */
// src: MH2 0x0072B4E0
// src: MH1 0x005E1890
void Draw_SelectBegin(u8 *action) {
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_BEGIN, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, 0, kEmptyString, action,
            kEmptyString);
}

/* One option of the list: its text, its value and whether it is selected.
   Both games. */
// src: MH2 0x0072B540
// src: MH1 0x005E18F0
void Draw_Option(u8 *name, char *value, u8 selected) {
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_OPTION, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, selected, name, (u8 *)value,
             kEmptyString);
}

/* The list's end: its box on the page.
   Both games. */
// src: MH2 0x0072B5A0
// src: MH1 0x005E1950
void Draw_SelectEnd(u16 x, u16 y, u16 right, u16 bottom) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_END, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, kEmptyString, kEmptyString,
             kEmptyString);
}

/* A horizontal rule.
   Both games. */
// src: MH2 0x0072B640
// src: MH1 0x005E19F0
void Draw_Rule(u16 x, u16 y, u16 right, u16 bottom) {
    Draw_Cmd(PAGE_OBJ_RULE, 1, x, y, right, bottom, BROWSER_BLACK, 0, 0, 0, kEmptyString, kEmptyString, kEmptyString);
}

/* A radio button, 20 by 20 pixels: checked, name, value, access key.
   Both games. */
// src: MH2 0x0072B6A0
// src: MH1 0x005E1A50
void Draw_Radio(u16 x, u16 y, u8 checked, u8 *name, u8 *value, u8 key) {
    Page_Extend(x + 20, y + 20);
    Draw_Cmd(PAGE_OBJ_RADIO, 1, x, y, x + 20, y + 20, BROWSER_BLACK, 0, key, checked, name, value, kEmptyString);
}

/* A check box, 20 by 20 pixels: checked, name, value, access key.
   Both games. */
// src: MH2 0x0072B770
// src: MH1 0x005E1B20
void Draw_Checkbox(u16 x, u16 y, u8 checked, u8 *name, u8 *value, u8 key) {
    Page_Extend(x + 20, y + 20);
    Draw_Cmd(PAGE_OBJ_CHECKBOX, 1, x, y, x + 20, y + 20, BROWSER_BLACK, 0, key, checked, name, value, kEmptyString);
}

/* The page's background image; none for an empty name, and nothing at all on a hidden page.
   Both games. */
void stockBgImage(u8 *name) {
    if (Page_IsDataPage() == 0) {
        if (*name == 0) {
            D_0023C08C->dlgBackImgState = 3;
        } else {
            D_0023C08C->dlgBackImgState = 1;
            Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_BODY_BACK, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, 0, kEmptyString, name,
                     kEmptyString);
        }
    }
}

/* An image (src, alt text); nothing for an empty box or a hidden page.
   Both games. */
// src: MH2 0x0072B8F0
void Draw_Image(u16 x, u16 y, u16 right, u16 bottom, u8 *src, u8 *alt) {
    if (right - x <= 0 || bottom - y <= 0) {
        return;
    }
    if (Page_IsDataPage() == 0) {
        Page_Extend(right, bottom);
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_IMAGE, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, kEmptyString, src,
                 (u8 *) alt);
    }
}

/* An image map, or one area of it (src, href, alt text; key is the access
 * key code, with the bit 0x80 for a map's area).
 * Both games. */
// src: MH2 0x0072B9E0
void Draw_ImageMap(u16 x, u16 y, u16 right, u16 bottom, u8 *src, u8 *href, u8 *alt, u8 key) {
    if (right - x <= 0 || bottom - y <= 0) {
        return;
    }
    if (Page_IsDataPage() == 0) {
        Page_Extend(right, bottom);
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_MAP, x, y, right, bottom, BROWSER_BLACK, 16, key, 0, href, src, alt);
    }
}

/* A named place in the page, kept as "#name".
   Both games. */
// src: MH2 0x0072BAE0
// src: MH1 0x005E1E70
void Draw_Anchor(u16 x, u16 y, u8 *name) {
    char buf[256];

    memset(buf, 0, sizeof(buf));
    sprintf(buf, gAnchorNameFormat, name);
    Draw_Cmd(PAGE_OBJ_ANCHOR, 1, x, y, 0, 0, BROWSER_BLACK, 0, 0, 0, (u8 *)buf, kEmptyString, kEmptyString);
}

/* A table cell: its background image, then its fill inside the border and
 * the border itself (bcolor).
 * Both games. */
// src: MH2 0x0072BB90
// src: MH1-SYM lobby 0x005E1F20
void Draw_Cell(u16 x, u16 y, u16 right, u16 bottom, u8 size, s32 color, u8 border, s32 bcolor, u8 *background) {
    Page_Extend(right, bottom);
    if (*background != 0) {
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_CELL_BACK, x, y, right, bottom, BROWSER_BLACK, size, 0, 0, kEmptyString,
                 background, kEmptyString);
    }
    Draw_Cmd(PAGE_OBJ_CELL, 1, x + border, y + border, right - border, bottom - border, color, size, border,
             PAGE_CELL_FILL, kEmptyString, kEmptyString, kEmptyString);
    Draw_Cmd(PAGE_OBJ_CELL, 1, x, y, right, bottom, bcolor, size, border, PAGE_CELL_BORDER, kEmptyString, kEmptyString,
             kEmptyString);
}

/* A table: its background image, then the table itself.
   Both games. */
// src: MH2 0x0072BD20
// src: MH1 0x005E20B0
void Draw_Table(u16 x, u16 y, u16 right, u16 bottom, u8 size, u32 color, u8 border, u8 *background) {
    Page_Extend(right, bottom);
    if (*background != 0) {
        Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_CELL_BACK, x, y, right, bottom, BROWSER_BLACK, size, 0, 0, kEmptyString,
                 background, kEmptyString);
    }
    Draw_Cmd(PAGE_OBJ_TABLE, 1, x, y, right, bottom, color, size, border, 0, kEmptyString, kEmptyString, kEmptyString);
}

/* Struck-out text (with href when it is a link).
   Both games. */
// src: MH2 0x0072BE40
// src: MH1 0x005E21D0
void Draw_StruckText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 *href, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_STRUCK, 1, x, y, right, bottom, color, size, bold, 0, href, text, kEmptyString);
}

/* Underlined text (with href when it is a link).
   Both games. */
// src: MH2 0x0072BF10
// src: MH1 0x005E22A0
void Draw_UnderlinedText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 *href, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_UNDERLINED, 1, x, y, right, bottom, color, size, bold, 0, href, text, kEmptyString);
}

/* A form's start: its action and whether it posts.
   Both games. */
// src: MH2 0x0072BFE0
// src: MH1 0x005E2370
void Draw_FormBegin(u8 *action, u8 post) {
    Draw_Cmd(PAGE_OBJ_FORM, 1, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, post, action, kEmptyString, kEmptyString);
}

/* A form's hidden value (name, value).
   Both games. */
// src: MH2 0x0072C040
// src: MH1 0x005E23D0
void Draw_Hidden(u8 *name, u8 *value) {
    Draw_Cmd(PAGE_OBJ_HIDDEN, 1, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, 0, name, value, kEmptyString);
}

/* Sets the kind of the page's <CSV> block, keeping the one before; kinds 1, 2, 4 and 5 show the page plain.
   Both games. */
void set_csv_block_kind(u8 kind) {
    switch (kind) {
    case 1:
    case 2:
    case 4:
    case 5:
        D_0023C090->plain = 1;
        break;
    case 0:
    case 3:
    case 6:
    case 7:
    default:
        D_0023C090->plain = 0;
        break;
    }
    D_0023C090->prevPageMode = D_0023C090->pageMode;
    D_0023C090->pageMode = kind;
}

/* Sets the page's style flags (PAGE_STYLE_*), its message and its mode, then its margins; no reload for 30 frames.
   Both games. */
// src: MH2 0x0072C630
void Page_SetStyle(u16 flags, char *msg, u8 mode, s32 marginMode) {
    gBrowserState->style = flags;
    if (gBrowserState->forceStyle8 != 0) {
        if (((gBrowserState->style & PAGE_STYLE_BACK) >> 3) == 0) {
            gBrowserState->style += PAGE_STYLE_BACK;
        }
    }
    strcpy(gBrowserState->msg, msg);
    gBrowserState->styleMode = mode;
    gBrowserState->styleWait = 30;
    gBrowserState->styled = 1;
    Page_SetMargins(mode, marginMode);
}

/* Disp_Start_PullDown: draw start pull down.
   Starts a <SELECT>'s list, with no option measured yet; drawn on the drawing pass outside a frame.
   Both games. */
// src: MH1 0x00603780
void Disp_Start_PullDown(void) {
    gHtml->selectWidth = 0;
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockStartPulldown((u8 *)gHtml->select.name);
    }
}

/* Disp_Title: draw title.
   </TITLE>: the text read so far is the page's title; shown on the drawing pass outside a frame.
   Both games. */
// src: MH1 0x00604CC0
void Disp_Title(u8 *text) {
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockTitle(text);
    }
    gHtml->textLen = 0;
    *text = 0;
}

/* Puts a background on the stack of the open tables and cells, on the drawing pass; the 16th and later ones share the
   last entry.
   Both games. */
// src: MH1 0x006051F0
void pushTableImage(char *background) {
    if (gHtml->measure == HTML_PASS_DRAW) {
        memcpy(gHtml->bgStack[gHtml->bgDepth], background, sizeof(gHtml->bgStack[0]));
        if (gHtml->bgDepth < HTML_TABLE_DEPTH - 1) {
            gHtml->bgDepth++;
        }
    }
}

/* Takes a background off the stack of the open tables and cells.
   Both games. */
// src: MH1 0x00605260
u8 *pullTableImage(void) {
    if (gHtml->bgDepth != 0) {
        gHtml->bgDepth--;
    }
    return (u8 *)gHtml->bgStack[gHtml->bgDepth];
}

/* Draws the box of a table or cell with the background on top of the stack; only on the drawing pass and outside a
   frame.
   Both games. */
// src: MH1 0x00607C20
void draw_cell_box_from_stack(HtmlCell *cell) {
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        u8 *background = pullTableImage();

        draw_table_cell(cell->x, cell->y, cell->x + cell->w, cell->y + cell->h, cell->depth, cell->bgColor,
                          cell->border, cell->borderColor, background);
    }
}
