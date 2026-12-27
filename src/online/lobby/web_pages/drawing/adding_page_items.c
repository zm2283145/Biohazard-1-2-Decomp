// cc: mwcps2-3.0b38-030307 -O4,s -str readonly
/* BOTH GAMES | online > lobby > web pages > drawing > adding_page_items.c */
/* NETWK.BIN: adds what the parser found to the page: texts, links, buttons, lists, pictures, tables and forms.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/page_draw_cmds.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_z104.c, src/lobby/f/lb_z117.c, src/lobby/f/lb_z128.c,
   src/lobby/f/lb_dd10.c,
   src/lobby/f/lb_dr2.c.

   The names are those projects'; a #define gives the one the game's symbol lists use. */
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

#include "capcom/browser.h"
#include "netwk_browser.h"
#include "capcom/common_9.h"
#include "capcom/html.h"
#include "collection_f2.h"
#include "capcom/lobby_net.h"
#include "adding_page_items_decls.h"
#include "web_pages.h"

/* page object number i (NetBrowserWork.pageObj holds them as words) */
#define PAGE_OBJ(i) ((BrowserObj *)gBrowserWork->pageObj[i])

char *strcpy(char *dst, const char *src);
#define PAGE_TITLE_MAX 60
s32 strcmp(const void *a, const void *b);
void Page_SetMargins(u8 mode, s32 marginMode);
void stockTitle(u8 *text);

/* Starts a new page.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072AC00
void Html_NewPage(void) {
    Page_New();
}

/* <META>'s refresh: goes to url after secs seconds, counted in 30 frames each; 0 waits one second.
   File 1 JP/US + File 2 only.
   Both games. */
void stockMetaRefresh(s32 secs, char *url) {
    memset(gBrowserState->url, 0, sizeof(gBrowserState->url));
    strcpy(gBrowserState->url, url);
    if (secs == 0) {
        gBrowserWork->refreshTimer = 30;
    } else {
        gBrowserWork->refreshTimer = secs * 30;
    }
}

/* The page's background colour; black on a page shown plain.
   File 1 JP/US + File 2 only.
   Both games. */
void stockBgColor(u32 color) {
    if (gBrowserState->plain != 0) {
        gBrowserState->bgColor = 0xFF000000;
    } else {
        gBrowserState->bgColor = color | 0xFF000000;
    }
}

/* <BASE HREF>'s address: keeps it and has relative links read against it.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x005E10B0
void stockBaseURL(char *url) {
    memset(gBrowserState->baseUrl, 0, sizeof(gBrowserState->baseUrl));
    strcpy(gBrowserState->baseUrl, url);
    BsUrlBaseSet(gBrowserState->baseUrl);
}

/* Draw_Cmd's form values (kinds 6 and 7): src copied to the command buffer as
 * the object's s2, in a maxlen + 1 byte field (the rest skipped); the whole
 * command is dropped when the buffer can't take it. */
#define DRAW_VALUE(src)                                                                        \
    if (maxlen + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {      \
        return;                                                                                \
    }                                                                                          \
    PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;                                            \
    len = strlen((char *)(src));                                                               \
    for (j = 0; j < len; j++) {                                                                \
        *gBrowserWork->cmdPtr++ = (src)[j];                                                    \
    }                                                                                          \
    *gBrowserWork->cmdPtr++ = 0;                                                               \
    gBrowserWork->cmdPtr += maxlen - len;

/* The field of the registration record named by the object's name ("00" ..
 * "08"), cut to maxlen; the value given (DRAW_VALUE) when it is empty. */
#define DRAW_FIELD(f)                                                                          \
    len = strlen((char *)gPersonalDataEdit->f);                                                \
    if (len > 0) {                                                                             \
        PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;                                        \
        if (maxlen < len) {                                                                    \
            len = maxlen;                                                                      \
        }                                                                                      \
        for (j = 0; j < len; j++) {                                                            \
            *gBrowserWork->cmdPtr++ = gPersonalDataEdit->f[j];                                 \
        }                                                                                      \
        *gBrowserWork->cmdPtr++ = 0;                                                           \
        gBrowserWork->cmdPtr += maxlen - len;                                                  \
        break;                                                                                 \
    }                                                                                          \
    goto dflt;

/* Makes a page object of kind `kind` (enum PageObjKind) from one of the
 * HTML layout's draw commands: the first free slot of gBrowserWork->obj
 * (none free: the command is dropped), from (x, y) to (x2, y2) inside the
 * page's margins, its strings s1 .. s3 copied to the command buffer. By kind:
 * - a text or password box takes its value (its second string) from the
 *   kept login (field 1 the login id, also copied to the MMBB data's
 *   user-id; 2 the password) or from the registration record (field 4: the
 *   field the object's two-digit name gives), in a maxlen + 1 byte field;
 * - a drop-down list (sub PAGE_SELECT_*): its start takes the next list
 *   number; each option its list's number and its index (tex); the end
 *   closes the list's object (PAGE_SELECT_CLOSED, in place of a new
 *   object), gives it the chosen option's index and name (the first
 *   option's when none is chosen) and closes its options;
 * - an image's text (its third string) is cut to the image's width.
 * A string that doesn't fit in the buffer leaves the object's strings
 * empty. Then the page's objects are chosen again (PageObj_Activate), and
 * the focus is dropped when its object lies below the view.
 * File 1 JP/US + File 2 only.
 * Both games. */
void Draw_Cmd(u8 kind, u8 sub, u16 x, u16 y, u16 x2, u16 y2, u32 color, u8 size, u8 field,
              u8 maxlen, const u8 *s1, const u8 *s2, const u8 *s3) {
    u8 buf[256];
    u16 n;
    u16 len3;
    u8 ok;
    u8 grp;
    u8 cnt;
    u32 i;
    u32 j;
    u8 len;
    u8 num;
    BrowserObj *o;

    grp = 0;
    cnt = 1;
    ok = 1;
    switch (gBrowserTopMode) {
    case BROWSER_TOP_PORTAL:
        break;
    case 1:
        return;
    case 2:
        return;
    case 3:
        return;
    case 4:
        return;
    default:
        return;
    }
    i = 0;
    x += gBrowserState->marginLeft;
    y += gBrowserState->marginTop;
    x2 += gBrowserState->marginLeft;
    y2 += gBrowserState->marginTop;
    for (;;) {
        if (kind == 0) {
            break;
        }
        if (i == PAGE_OBJ_COUNT) {
            return;
        }
        if (PAGE_OBJ(i)->active == 0) {
            break;
        }
        i++;
    }
    switch (kind) {
    case PAGE_OBJ_TEXT_INPUT:
    case PAGE_OBJ_PASSWORD:
        if (field > 0 && field < 4 && strlen((char *)s2) > 16) {
            return;
        }
        break;
    case PAGE_OBJ_IMAGE:
        if (sub == PAGE_IMG_IMAGE || sub == PAGE_IMG_MAP || sub == PAGE_IMG_INPUT) {
            len3 = strlen((char *)s3);
            memset(buf, 0, 255);
            if (y2 - y <= 16 || len3 <= 0) {
                buf[0] = 0;
                len3 = 0;
            } else if ((len3 + 1) * 16 / 2 >= x2 - x) {
                n = (x2 - x) / 8 - 1;
                if (n >= 255) {
                    n = 255;
                }
                memcpy(buf, s3, n);
                buf[n] = 0;
                len3 = strlen((char *)buf);
            } else {
                memcpy(buf, s3, len3 + 1);
            }
        }
        break;
    case PAGE_OBJ_SELECT:
        switch (sub) {
        case PAGE_SELECT_BEGIN:
            for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0) {
                    break;
                }
                if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT) {
                    grp = PAGE_OBJ(j)->group;
                }
            }
            if (!grp) {
                PAGE_OBJ(i)->group = 1;
            } else {
                PAGE_OBJ(i)->group = grp + 1;
            }
            PAGE_OBJ(i)->tex = 0;
            PAGE_OBJ(i)->active = PAGE_SELECT_CLOSED;
            break;
        case PAGE_SELECT_OPTION:
            for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0) {
                    break;
                }
                if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT) {
                    grp = PAGE_OBJ(j)->group;
                }
            }
            for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0) {
                    break;
                }
                if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT && PAGE_OBJ(j)->group == grp &&
                    (PAGE_OBJ(j)->active & 0xFF) == PAGE_SELECT_OPTION_OPEN) {
                    cnt++;
                }
            }
            sub++;
            PAGE_OBJ(i)->group = grp;
            PAGE_OBJ(i)->tex = cnt;
            break;
        case PAGE_SELECT_END:
            for (i = 0; i < PAGE_OBJ_COUNT; i++) {
                if (PAGE_OBJ(i)->kind == PAGE_OBJ_SELECT && PAGE_OBJ(i)->active == PAGE_SELECT_BEGIN) {
                    sub = PAGE_SELECT_CLOSED;
                    ok = 0;
                    break;
                }
            }
            if (i == PAGE_OBJ_COUNT) {
                return;
            }
            for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0) {
                    break;
                }
                if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT &&
                    (PAGE_OBJ(j)->active & 0xFF) == PAGE_SELECT_OPTION_OPEN && PAGE_OBJ(j)->sub != 0) {
                    maxlen = PAGE_OBJ(j)->tex;
                    break;
                }
            }
            if (maxlen > 0) {
                PAGE_OBJ(i)->s1 = PAGE_OBJ(j)->s1;
            } else {
                for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                    if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT && PAGE_OBJ(j)->active == PAGE_SELECT_OPTION_OPEN &&
                        PAGE_OBJ(j)->tex == 1) {
                        PAGE_OBJ(i)->s1 = PAGE_OBJ(j)->s1;
                        maxlen = 1;
                        break;
                    }
                }
            }
            for (j = 0; j < PAGE_OBJ_COUNT; j++) {
                if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0) {
                    break;
                }
                if (PAGE_OBJ(j)->kind == PAGE_OBJ_SELECT && (PAGE_OBJ(j)->active & 0xFF) == PAGE_SELECT_OPTION_OPEN) {
                    PAGE_OBJ(j)->active = PAGE_SELECT_OPTION_DONE;
                }
            }
            break;
        }
        break;
    }
    if (ok) {
        if ((gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) == BROWSER_CMD_BUF_SIZE) {
            PAGE_OBJ(i)->s1 = (char *)gBrowserWork->cmdPtr - 1;
            PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr - 1;
            PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr - 1;
            return;
        }
        len = strlen((char *)s1);
        if (len + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {
            PAGE_OBJ(i)->s1 = (char *)gBrowserWork->cmdPtr - 1;
            PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr - 1;
            PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr - 1;
            return;
        }
        if (len == 0) {
            PAGE_OBJ(i)->s1 = (char *)gBrowserWork->cmdPtr - 1;
        } else {
            PAGE_OBJ(i)->s1 = (char *)gBrowserWork->cmdPtr;
            for (j = 0; j < len; j++) {
                *gBrowserWork->cmdPtr++ = s1[j];
            }
            *gBrowserWork->cmdPtr++ = 0;
        }
        switch (kind) {
        case PAGE_OBJ_TEXT_INPUT:
        case PAGE_OBJ_PASSWORD:
            switch (field) {
            case 0:
                DRAW_VALUE(s2)
                break;
            case 1:
                if (strlen((char *)gBrowserState->loginId) != 0) {
                    if (maxlen + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {
                        return;
                    }
                    PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;
                    len = strlen((char *)gBrowserState->loginId);
                    for (j = 0; j < len; j++) {
                        *gBrowserWork->cmdPtr++ = gBrowserState->loginId[j];
                    }
                    *gBrowserWork->cmdPtr++ = 0;
                    gBrowserWork->cmdPtr += maxlen - len;
                } else {
                    DRAW_VALUE(s2)
                }
                num = strlen((char *)s2);
                if (num > 14) {
                    num = 14;
                }
                /* the MMBB data's user id */
                memset(((MmbbData *)gBrowserAccount)->userId, 0, sizeof(((MmbbData *)gBrowserAccount)->userId));
                memcpy(((MmbbData *)gBrowserAccount)->userId, s2, num);
                break;
            case 2:
                len = strlen((char *)gBrowserState->password);
                if (len > 0) {
                    if (maxlen + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {
                        return;
                    }
                    PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;
                    for (j = 0; j < len; j++) {
                        *gBrowserWork->cmdPtr++ = gBrowserState->password[j];
                    }
                    *gBrowserWork->cmdPtr++ = 0;
                    gBrowserWork->cmdPtr += maxlen - len;
                } else {
                    DRAW_VALUE(s2)
                }
                break;
            case 3:
                DRAW_VALUE(s2)
                break;
            case 4:
                o = PAGE_OBJ(i);
                switch ((((u8 *)o->s1)[0] - '0') * 10 + (((u8 *)o->s1)[1] - '0')) {
                case 0:
                    DRAW_FIELD(box00)
                case 1:
                    DRAW_FIELD(box01)
                case 2:
                    PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;
                    if (gPersonalDataEdit->box02 / 10 != 0) {
                        num = 2;
                        *gBrowserWork->cmdPtr++ = gPersonalDataEdit->box02 / 10 + '0';
                        *gBrowserWork->cmdPtr++ = gPersonalDataEdit->box02 % 10 + '0';
                    } else if (gPersonalDataEdit->box02 != 0) {
                        num = 1;
                        *gBrowserWork->cmdPtr++ = gPersonalDataEdit->box02 % 10 + '0';
                    } else {
                        num = 0;
                    }
                    *gBrowserWork->cmdPtr++ = 0;
                    gBrowserWork->cmdPtr += maxlen - num;
                    break;
                case 3:
                    DRAW_FIELD(box03)
                case 8:
                    DRAW_FIELD(box00)
                case 5:
                    DRAW_FIELD(box05)
                case 7:
                    DRAW_FIELD(box07)
                default:
                dflt:
                    DRAW_VALUE(s2)
                    break;
                }
                break;
            }
            break;
        default:
            len = strlen((char *)s2);
            if (len + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {
                PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr - 1;
                PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr - 1;
                return;
            }
            if (len == 0) {
                PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr - 1;
            } else {
                PAGE_OBJ(i)->s2 = (char *)gBrowserWork->cmdPtr;
                for (j = 0; j < len; j++) {
                    *gBrowserWork->cmdPtr++ = s2[j];
                }
                *gBrowserWork->cmdPtr++ = 0;
            }
            len = strlen((char *)s3);
            if (kind == PAGE_OBJ_IMAGE && (sub == PAGE_IMG_IMAGE || sub == PAGE_IMG_MAP || sub == PAGE_IMG_INPUT)) {
                len = len3;
            }
            if (len + (gBrowserWork->cmdPtr - gBrowserWork->cmdBuf) >= BROWSER_CMD_BUF_SIZE) {
                PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr - 1;
                return;
            }
            if (len == 0) {
                PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr - 1;
            } else {
                PAGE_OBJ(i)->s3 = (char *)gBrowserWork->cmdPtr;
                if (kind == PAGE_OBJ_IMAGE && (sub == PAGE_IMG_IMAGE || sub == PAGE_IMG_MAP || sub == PAGE_IMG_INPUT)) {
                    for (j = 0; j < len; j++) {
                        *gBrowserWork->cmdPtr++ = buf[j];
                    }
                } else {
                    for (j = 0; j < len; j++) {
                        *gBrowserWork->cmdPtr++ = s3[j];
                    }
                }
                *gBrowserWork->cmdPtr++ = 0;
            }
        }
    }
    PAGE_OBJ(i)->active = sub;
    PAGE_OBJ(i)->kind = kind;
    PAGE_OBJ(i)->x = x;
    PAGE_OBJ(i)->y = y;
    PAGE_OBJ(i)->w = x2 - x;
    PAGE_OBJ(i)->h = y2 - y;
    PAGE_OBJ(i)->color = color;
    switch (kind) {
    case PAGE_OBJ_TEXT:
    case PAGE_OBJ_LINK:
    case PAGE_OBJ_STRUCK:
    case PAGE_OBJ_UNDERLINED:
        PAGE_OBJ(i)->palette = Browser_ColorSlot(color, field) + 13;
        break;
    default:
        PAGE_OBJ(i)->palette = 13;
        break;
    }
    PAGE_OBJ(i)->size = size;
    PAGE_OBJ(i)->field = field;
    PAGE_OBJ(i)->sub = maxlen;
    for (j = 0; j < PAGE_OBJ_COUNT; j++) {
        if (PAGE_OBJ(j) == NULL || PAGE_OBJ(j)->active == 0 || PageObj_Activate(j, 0)) {
            break;
        }
    }
    gBrowserState->itemsReady = 1;
    if (gBrowserWork->focus == 0) {
        gBrowserState->itemsReady = 1;
        return;
    }
    if (gBrowserWork->focus > 0 &&
        PAGE_OBJ(gBrowserWork->focus)->y > (f32)(412 - gBrowserState->marginBottom)) {
        gBrowserWork->focus = 0;
        gBrowserState->y = 0;
    }
}

/* The page's title, at the bottom left, cut to PAGE_TITLE_MAX characters
 * (its end replaced by " ...").
 * File 1 JP/US + File 2 only.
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
 * File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072AEE0
// src: MH1 0x005E1290
void Draw_LinkText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *href, u8 *text, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_LINK, 1, x, y, right, bottom, color, size, bold, 0, text, href, kEmptyString);
}

/* A form's submit button, with its label.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072AFB0
// src: MH1 0x005E1360
void Draw_Submit(u16 x, u16 y, u16 right, u16 bottom, u8 *src) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_SUBMIT, 1, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, src, kEmptyString, kEmptyString);
}

/* A form's reset button, with its label.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072B050
// src: MH1 0x005E1400
void Draw_Reset(u16 x, u16 y, u16 right, u16 bottom, u8 *src) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_RESET, 1, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, src, kEmptyString, kEmptyString);
}

/* A form's image button (name, image src, alt text); nothing for an
 * empty box or a hidden page.
 * File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
 * File 1 JP/US + File 2 only.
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
        value = (u8 *)kEmptyString;
    }
    if (maxlen > 255) {
        maxlen = 255;
    }
    Draw_Cmd(PAGE_OBJ_TEXT_INPUT, 1, x, y, right, bottom, BROWSER_BLACK, 16, key, maxlen, name, value, kEmptyString);
}

/* A password box, as the text box above.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072B3B0
// src: MH1 0x005E1760
void Draw_PasswordInput(u16 x, u16 y, u16 right, u16 bottom, u8 *name, u8 *value, u16 maxlen, u8 key) {
    Page_Extend(right, bottom);
    if (key > 0 && key < 4 && maxlen > 16) {
        maxlen = 16;
    }
    if (maxlen < strlen(value)) {
        value = (u8 *)kEmptyString;
    }
    if (maxlen > 255) {
        maxlen = 255;
    }
    Draw_Cmd(PAGE_OBJ_PASSWORD, 1, x, y, right, bottom, BROWSER_BLACK, 16, key, maxlen, name, value, kEmptyString);
}

/* A drop-down list's start (its name).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072B4E0
// src: MH1 0x005E1890
void Draw_SelectBegin(u8 *action) {
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_BEGIN, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, 0, kEmptyString, action,
            kEmptyString);
}

/* One option of the list: its text, its value and whether it is selected.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072B540
// src: MH1 0x005E18F0
void Draw_Option(u8 *name, char *value, u8 selected) {
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_OPTION, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, selected, name, (u8 *)value,
             kEmptyString);
}

/* The list's end: its box on the page.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072B5A0
// src: MH1 0x005E1950
void Draw_SelectEnd(u16 x, u16 y, u16 right, u16 bottom) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_SELECT, PAGE_SELECT_END, x, y, right, bottom, BROWSER_BLACK, 16, 0, 0, kEmptyString, kEmptyString,
             kEmptyString);
}

/* A horizontal rule.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072B640
// src: MH1 0x005E19F0
void Draw_Rule(u16 x, u16 y, u16 right, u16 bottom) {
    Draw_Cmd(PAGE_OBJ_RULE, 1, x, y, right, bottom, BROWSER_BLACK, 0, 0, 0, kEmptyString, kEmptyString, kEmptyString);
}

/* A radio button, 20 by 20 pixels: checked, name, value, access key.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072B6A0
// src: MH1 0x005E1A50
void Draw_Radio(u16 x, u16 y, u8 checked, u8 *name, u8 *value, u8 key) {
    Page_Extend(x + 20, y + 20);
    Draw_Cmd(PAGE_OBJ_RADIO, 1, x, y, x + 20, y + 20, BROWSER_BLACK, 0, key, checked, name, value, kEmptyString);
}

/* A check box, 20 by 20 pixels: checked, name, value, access key.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072B770
// src: MH1 0x005E1B20
void Draw_Checkbox(u16 x, u16 y, u8 checked, u8 *name, u8 *value, u8 key) {
    Page_Extend(x + 20, y + 20);
    Draw_Cmd(PAGE_OBJ_CHECKBOX, 1, x, y, x + 20, y + 20, BROWSER_BLACK, 0, key, checked, name, value, kEmptyString);
}

/* The page's background image; none for an empty name, and nothing at all on a hidden page.
   File 1 JP/US + File 2 only.
   Both games. */
void stockBgImage(u8 *name) {
    if (Page_IsDataPage() == 0) {
        if (*name == 0) {
            gBrowserWork->dlgBackImgState = 3;
        } else {
            gBrowserWork->dlgBackImgState = 1;
            Draw_Cmd(PAGE_OBJ_IMAGE, PAGE_IMG_BODY_BACK, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, 0, kEmptyString, name,
                     kEmptyString);
        }
    }
}

/* An image (src, alt text); nothing for an empty box or a hidden page.
   File 1 JP/US + File 2 only.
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
 * File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
 * File 1 JP/US + File 2 only.
 * Both games. */
// src: MH2 0x0072BB90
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072BE40
// src: MH1 0x005E21D0
void Draw_StruckText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 *href, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_STRUCK, 1, x, y, right, bottom, color, size, bold, 0, href, text, kEmptyString);
}

/* Underlined text (with href when it is a link).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072BF10
// src: MH1 0x005E22A0
void Draw_UnderlinedText(u16 x, u16 y, s32 color, u8 size, u16 right, u16 bottom, u8 *text, u8 *href, u8 bold) {
    Page_Extend(right, bottom);
    Draw_Cmd(PAGE_OBJ_UNDERLINED, 1, x, y, right, bottom, color, size, bold, 0, href, text, kEmptyString);
}

/* A form's start: its action and whether it posts.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072BFE0
// src: MH1 0x005E2370
void Draw_FormBegin(u8 *action, u8 post) {
    Draw_Cmd(PAGE_OBJ_FORM, 1, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, post, action, kEmptyString, kEmptyString);
}

/* A form's hidden value (name, value).
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH2 0x0072C040
// src: MH1 0x005E23D0
void Draw_Hidden(u8 *name, u8 *value) {
    Draw_Cmd(PAGE_OBJ_HIDDEN, 1, 0, 0, 0, 0, BROWSER_BLACK, 16, 0, 0, name, value, kEmptyString);
}

/* Sets the kind of the page's <CSV> block, keeping the one before; kinds 1, 2, 4 and 5 show the page plain.
   File 1 JP/US + File 2 only.
   Both games. */
void set_csv_block_kind(u8 kind) {
    switch (kind) {
    case 1:
    case 2:
    case 4:
    case 5:
        gBrowserState->plain = 1;
        break;
    case 0:
    case 3:
    case 6:
    case 7:
    default:
        gBrowserState->plain = 0;
        break;
    }
    gBrowserState->prevPageMode = gBrowserState->pageMode;
    gBrowserState->pageMode = kind;
}

/* Sets the page's style flags (PAGE_STYLE_*), its message and its mode, then its margins; no reload for 30 frames.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00603780
void Disp_Start_PullDown(void) {
    gHtml->selectWidth = 0;
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockStartPulldown((u8 *)gHtml->select.name);
    }
}

/* Tells whether c is white space, by the character class table: bit 1 of a character's class.
   File 1 JP/US + File 2 only.
   Both games. */
static inline s32 IsSpace(u8 c) {
    return gAttrCharClass[c] & 2;
}

/* Skips the white space at the start of an option's text and cuts it off at the end, remembers the longest text
   of the list and, when this is the drawing pass outside a frame, adds the option with its value and its selected flag,
   then clears the flag.
   File 1 JP/US + File 2 only.
   Both games. */
void add_dropdown_option_text(u8 *text) {
    u8 *end;
    u16 len;
    u8 c;

    /* match: the end test is built as a value and flipped before the branch; `*text != 0` branches on the byte */
    while (!(((c = *text) != 0) ^ 1) && IsSpace(c)) {
        text++;
    }
    len = strlen((char *)text);
    if (len != 0) {
        /* match: the mask makes the second 16-bit truncation the original has */
        end = text + ((len & 0xFFFF) - 1);
        while (*end == 0x20 || *end == 9) {
            *end = 0;
            end--;
        }
    }
    len = strlen((char *)text);
    if (gHtml->selectWidth < len) {
        gHtml->selectWidth = len;
    }
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        stockMiddlePulldown(text, gHtml->option.value, gHtml->option.selected);
        gHtml->option.selected = 0;
    }
}

/* Disp_Title: draw title.
   </TITLE>: the text read so far is the page's title; shown on the drawing pass outside a frame.
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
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
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00605260
u8 *pullTableImage(void) {
    if (gHtml->bgDepth != 0) {
        gHtml->bgDepth--;
    }
    return (u8 *)gHtml->bgStack[gHtml->bgDepth];
}

/* Disp_TABLE_Line: draw table line.
   Draws the box of a table or cell with the background on top of the stack; only on the drawing pass and outside a
   frame.
   File 1 JP/US + File 2 only.
   Both games. */
// src: MH1 0x00607C20
void Disp_TABLE_Line(HtmlCell *cell) {
    if (gHtml->measure == HTML_PASS_DRAW && gHtml->inFrame == 0) {
        u8 *background = pullTableImage();

        draw_table_cell(cell->x, cell->y, cell->x + cell->w, cell->y + cell->h, cell->depth, cell->bgColor,
                          cell->border, cell->borderColor, background);
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

/* No link, picture or value for a page item. */
const u8 kEmptyString[1] = { 0 };

char D_005F3490[16] = {
    32, 0, 0, 0, 0, 0, 0, 0, -127, 64, 0, 0, 0, 0, 0, 0,
};

const char gAnchorNameFormat[8] = {
    35, 37, 115, 0, 10, 0, 0, 0,
};
