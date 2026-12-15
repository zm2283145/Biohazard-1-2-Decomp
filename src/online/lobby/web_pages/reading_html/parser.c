/* BOTH GAMES | online > lobby > web pages > reading html > parser.c */
/* NETWK.BIN: reads a page's HTML: finds each tag in the tag tables and runs what it does, on one pass that
   measures the tables and one that draws the page.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_parse.c.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/lobby/f/lb_s23.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gHtml D_0023C0A8

#define gCharClass gParserCharClass
#define gToUpper gParserToUpper

/* match: stockDrawEndpoint takes its two values as u16 here and as s32 where it is defined; only this gives the
   original's code. */
#define Page_ExtendU16 stockDrawEndpoint

#include "capcom/common_9.h"
#include "capcom/browser.h"
#include "capcom/html.h"
#include "netwk_browser.h"

s32 strncmp(const void *a, const void *b, u32 n);
u32 strlen(const void *s);
u8 *strstr(const void *s, const void *sub);
extern HtmlKeyword gGameStyleKeywords[12];

/* The exit number of the page (<GAME-STYLE> EXIT). */
#define PAGE_EXIT_NO (((u8 *)D_0023C08C)[0x4F8B9])
extern char gStrEquals[];   /* "=" */
extern char gStrOn[];   /* "ON" */
extern char gStrSemicolon[];   /* ";" */
extern HtmlKeyword gPageCommentKeywords[42];
char *strncpy(char *dst, const char *src, u32 n);
extern char gStrFlagPass[];   /* "MMBB-FLAG-PASS" */
extern char gStrFlagPassEnd[];   /* "<!--/MMBB-FLAG-PASS-->" */
extern char gStrCommentEnd[];   /* "-->" */
extern char gStrGameStyle[];   /* "<GAME-STYLE>" */
extern char gStrCsv[];   /* "<CSV>" */
extern char gStrBlack[];     /* "#000000" */
extern char gStrBlue[];     /* "#0000FF" */
extern char gStrWhite[];     /* "#FFFFFF" */
extern char gStrNoBackground[];     /* "" */
void *memset(void *dst, s32 c, u32 n);
char *strcpy(char *dst, const char *src);
s32 get_numeric_parameter5(char *str);
void DispFontSize(u8 bold);
extern HtmlTagSet gHtmlModeTags[];
void Page_SetStyle(u16 flags, char *msg, u8 mode, u8 scroll);
void Page_ExtendU16(u16 x, u16 y);
extern u8 gHtmlParseStep;

typedef struct HtmlLabel {
    char s[7];
} HtmlLabel;

void parsetag_init(s8 measure);
extern HtmlLabel gHtmlLabelInit;

/* match: these functions are built at -O4; the game's -O3 gives other code. */
#pragma push
#pragma optimization_level 4
/* The next quoted item into dst (at most max characters, CR and LF dropped), moving the parse position past its
   closing quote; 0 when read, 1 at a tag, -1 at the page's end. */
// src: MH2 html_parse.c Html_ReadQuoted
s32 Html_ReadQuotedText(char *dst, s32 max) {
    u8 *src;
    s32 state = 1;
    s32 count;
    s32 ch;

    src = gHtml->cur;
    count = 0;

    while ((ch = *src) != 0) {
        switch (state) {
        case 1:
            if (ch == '"') {
                state = 2;
            } else if (ch == '<') {
                return 1;
            }
            break;
        case 2:
            if (ch == '"') {
                *dst = 0;
                gHtml->cur = src + 1;
                return 0;
            }
            if (ch == '\r') {
                src++;
            }
            if (*src == '\n') {
                src++;
            }
            *dst++ = *src;
            count++;
            if (max < count + 1) {
                *dst = 0;
                state = 3;
            }
            break;
        case 3:
            if (ch == '"') {
                gHtml->cur = src + 1;
                return 0;
            }
            break;
        }
        src++;
    }
    return -1;
}

/* The value of the keyword at text (upper-cased, up to '>') in tbl (size bytes); 0 when none. */
// src: MH2 0x00742450
u8 Html_PageKeyword(u8 *text, HtmlKeyword *tbl, u32 size) {
    u8 buf[32];
    u16 k;
    u16 count;
    u8 ch;

    for (k = 0; k < 30; k++) {
        ch = text[k];
        if (ch == 0) {
            break;
        }
        if (gCharClass[ch] & HTML_CHAR_SJIS_LEAD) {
            buf[k] = ch;
            k++;
            buf[k] = text[k];
        } else {
            if (ch == '>') {
                break;
            }
            buf[k] = gToUpper[ch];
        }
    }
    buf[k] = 0;
    count = size / HTML_KEYWORD_SIZE;
    for (k = 0; k < count; k++) {
        if (strncmp(buf, tbl[k].name, tbl[k].size - 1) == 0) {
            return tbl[k].value;
        }
    }
    return 0;
}

/* Reads a <GAME-STYLE> list, "KEYWORD=ON" ... (enum GameStyleKeyword):
 * what the page lets the player do (HtmlState.pageStyle, a PAGE_STYLE_*
 * bit per keyword), the page's exit number (EXIT=..:n), the back link
 * (BACK=ON:url, or BACK=ON;url;url... chosen by the exit number), the
 * scroll and front label settings. */
void Html_GameStyle(void) {
    char buf[272];
    u8 kind;
    u8 *eq;
    u8 turnOn;
    u8 *url;
    s32 i;
    u8 ch;

    gHtml->cur += 12;   /* past "<GAME-STYLE>" */
    for (;;) {
        memset(buf, 0, sizeof(buf));
        if (Html_ReadQuotedText(buf, sizeof(buf)) != 0) {
            return;
        }
        kind = Html_LookupKeyword(buf, gGameStyleKeywords, sizeof(gGameStyleKeywords));
        eq = strstr(buf, gStrEquals);
        if (eq == NULL) {
            continue;
        }
        turnOn = 0;
        eq[1] = gToUpper[eq[1]];
        eq[2] = gToUpper[eq[2]];
        if (strncmp(eq + 1, gStrOn, strlen(gStrOn)) == 0) {
            turnOn = 1;
        }
        switch (kind) {
        case GAME_STYLE_MOUSE:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_POINTER) | turnOn;
            break;
        case GAME_STYLE_SCROLL:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_VSCROLL) | (turnOn << 1);
            gHtml->scroll = 0;
            if (turnOn == 1 && eq[3] == ':') {
                ch = eq[4];
                if (ch >= '0' && ch <= '9') {
                    gHtml->scroll = ch - '0';
                }
            } else if (turnOn == 0 && eq[4] == ':') {
                ch = eq[5];
                if (ch >= '0' && ch <= '9') {
                    gHtml->scroll = ch - '0';
                }
            }
            break;
        case GAME_STYLE_TITLE:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_STATUS_BAR) | (turnOn << 2);
            break;
        case GAME_STYLE_BACK:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_BACK) | (turnOn << 3);
            memset(gHtml->backUrl, 0, sizeof(gHtml->backUrl));
            if (turnOn != 0) {
                if (eq[3] == ':') {
                    memcpy(gHtml->backUrl, eq + 4, 255);
                } else if (eq[3] == ';') {
                    url = eq + 4;
                    for (i = 0; i < PAGE_EXIT_NO; i++) {
                        eq = strstr(url, gStrSemicolon);
                        if (eq == NULL) {
                            return;
                        }
                        url = eq + 1;
                    }
                    for (i = 0; i < 255; i++) {
                        ch = url[i];
                        if (ch == ';' || ch == 0) {
                            break;
                        }
                        gHtml->backUrl[i] = ch;
                    }
                }
            } else if (eq[4] == ':') {
                memcpy(gHtml->backUrl, eq + 5, 255);
            }
            break;
        case GAME_STYLE_FORWARD:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_FORWARD) | (turnOn << 4);
            break;
        case GAME_STYLE_CANCEL:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_CANCEL) | (turnOn << 5);
            break;
        case GAME_STYLE_RELOAD:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_RELOAD) | (turnOn << 6);
            break;
        case GAME_STYLE_LINK_U:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_UNDERLINE_LINKS) | (turnOn << 7);
            break;
        case GAME_STYLE_X_SHOW:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_MSG_ICON) | (turnOn << 8);
            break;
        case GAME_STYLE_CHOICE_MV:
            gHtml->pageStyle = (gHtml->pageStyle & ~PAGE_STYLE_NO_MSG_ICON) | (turnOn << 9);
            break;
        case GAME_STYLE_EXIT:
            PAGE_EXIT_NO = 0;
            if (eq[3] == ':') {
                ch = eq[4];
                if (ch >= '0' && ch <= '9') {
                    PAGE_EXIT_NO = ch - '0';
                }
            }
            break;
        case GAME_STYLE_FRONT_LABEL:
            gHtml->frontLabel = 0;
            if (eq[3] == ':') {
                ch = eq[4];
                if (ch >= '0' && ch <= '9') {
                    gHtml->frontLabel = ch - '0';
                }
            }
            break;
        }
    }
}

/* At a '<' or '&' (or inside a tag), looks the upper-cased
 * text up in the tag set: moves *cur past the tag's name, sets the mode
 * (or the comment flag) and calls the tag's handler. 0 when a tag was
 * handled (or an unknown tag skipped), 1 when the text is not a tag, -1
 * on an error. */
s32 Html_ParseTag(u8 **cur, HtmlTagSet *set, u8 *text) {
    u8 name[16];
    HtmlTag *tag;
    s32 i;
    s32 k;
    u8 *end;

    switch (gHtml->parseState) {
    case 0:
        if (**cur != '<' && **cur != '&') {
            break;
        }
        gHtml->parseState = 1;
    case 1:
        tag = set->tags;
        for (k = 0; k < 13 && (*cur)[k] != 0; k++) {
            name[k] = gToUpper[(*cur)[k]];
        }
        for (i = 0; i < set->count; i++, tag++) {
            if (strncmp(name, tag->name, tag->size - 1) == 0) {
                gHtml->tagCount++;
                if (tag->next != 0) {
                    gHtml->mode = tag->next;
                } else {
                    gHtml->inComment = 1;
                }
                *cur += tag->size - 1;
                if (tag->handler(cur, text) < 0) {
                    return -1;
                }
                if (gHtml->mode == 2 || gHtml->mode == 18) {  /* the body, and mode 18 */
                    gHtml->parseState = 0;
                } else {
                    gHtml->parseState = 2;
                }
                return 0;
            }
        }
        gHtml->parseState = 0;
        if (i == set->count && **cur != '&') {
            end = strstr(*cur, ">");
            if (end != NULL) {
                *cur = end + 1;
                return 0;
            }
            *cur += strlen((char *)*cur);
        }
        break;
    default:
        tag = set->tags;
        for (k = 0; k < 13 && (*cur)[k] != 0; k++) {
            name[k] = gToUpper[(*cur)[k]];
        }
        for (i = 0; i < set->count; i++, tag++) {
            if (strncmp(name, tag->name, tag->size - 1) == 0) {
                if (tag->next != 0) {
                    gHtml->mode = tag->next;
                } else {
                    gHtml->inComment = 1;
                }
                *cur += tag->size - 1;
                if (tag->handler(cur, text) < 0) {
                    return -1;
                }
                if (gHtml->mode == 2) {
                    gHtml->parseState = 0;
                }
                return 0;
            }
        }
        break;
    }
    return 1;
}

/* Reads a comment of the page. <!--MMBB-FLAG-PASS-n-->: with 2 or 3
 * the page skips to <!--/MMBB-FLAG-PASS-->. On the second measuring pass (measure 1), a
 * <GAME-STYLE> before the comment's end; on the drawing pass, the page
 * keyword at the comment's start (PAGE_KW_*: the page's kind in pageKind,
 * an access key in accessKey, the <CSV> kind in csvKind) and, with a
 * <CSV> kind, a <CSV> block before the comment's end. */
void Html_Comment(void) {
    char id[16];
    s32 skip = 0;
    u8 *pos;
    u8 keyword;
    s32 ch;

    pos = gHtml->cur;
    if (*pos == 'M' && strncmp(pos, gStrFlagPass, 14) == 0) {
        gHtml->cur += 14;   /* past "MMBB-FLAG-PASS" */
        pos = gHtml->cur;
        switch (pos[1]) {
        case '1':
            skip = 0;
            break;
        case '2':
            skip = 1;
            break;
        case '3':
            skip = 1;
            break;
        }
        if (skip) {
            pos = strstr(pos, gStrFlagPassEnd);
            if (pos != NULL) {
                gHtml->cur = pos + 19;  /* at the "-->" that ends the comment */
            }
        }
    } else if (gHtml->measure == HTML_PASS_LAYOUT) {
        while ((ch = *(pos = gHtml->cur)) != 0) {
            if (ch == '-') {
                if (strncmp(pos, gStrCommentEnd, 3) == 0) {
                    return;
                }
            } else if (ch == '<') {
                if (strncmp(pos, gStrGameStyle, 12) == 0) {
                    Html_GameStyle();
                }
                break;
            }
            gHtml->cur++;
        }
    } else if (gHtml->measure == HTML_PASS_DRAW) {
        keyword = Html_PageKeyword(gHtml->cur, gPageCommentKeywords, sizeof(gPageCommentKeywords));
        switch (keyword) {
        case PAGE_KW_TOP_SIGNUP:
        case 2:
        case PAGE_KW_COMP_SIGNUP:
            gHtml->pageButton = 1;
        case PAGE_KW_INP_SIGNUP:
        case 5:
        case PAGE_KW_INP_PWCHANGE:
        case PAGE_KW_CMP_PWCHANGE:
        case PAGE_KW_CRS_TOP:
        case PAGE_KW_COMP_LOGIN:
        case PAGE_KW_KEICAN_MMBB:
        case PAGE_KW_CANCAN_MMBB:
            gHtml->pageKind = keyword;
            break;
        case 8:     /* the access keys */
        case 10:
        case 11:
        case 40:
        case 44:
        case 45:
        case 46:
        case 47:
            gHtml->accessKey = keyword;
            break;
        case PAGE_KW_LOGIN_ID:
            if (gHtml->pageKind == PAGE_KW_COMP_SIGNUP) {
                gHtml->accessKey = keyword;
                strncpy(id, (char *)gHtml->cur + gPageCommentKeywords[8].size + 2, 10);
                id[10] = 0;
                Form_SetLoginId((u8 *) id);
            }
            break;
        case PAGE_KW_PAGE_BUTTON:
            gHtml->pageButton = 1;
            break;
        case PAGE_KW_CSV_SESSION:
        case PAGE_KW_CSV_ACCOUNT:
        case PAGE_KW_CSV_SERVERS:
        case PAGE_KW_CSV_RESULT:
            gHtml->csvKind = keyword - (PAGE_KW_CSV_SESSION - CSV_KIND_SESSION);
            break;
        case PAGE_KW_CRS_MENU:
            gHtml->csvKind = CSV_KIND_MENU;
            gHtml->pageKind = keyword;
            break;
        case 20:  /* 20-32: nothing */
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
            break;
        case PAGE_KW_CSV_PORTAL:
            gHtml->csvKind = CSV_KIND_PORTAL;
            gHtml->pageKind = keyword;
            break;
        case PAGE_KW_CSV_ADD_USER:
            if (gHtml->csvKind == CSV_KIND_SESSION) {
                gHtml->csvKind = CSV_KIND_ACCOUNT;
            }
            break;
        case PAGE_KW_CSV_ARM:
            gHtml->csvArmed = 1;
            break;
        case PAGE_KW_NONE:
            if (gHtml->csvKind == CSV_KIND_NONE) {
                break;
            }
            while ((ch = *(pos = gHtml->cur)) != 0) {
                if (ch == '-') {
                    if (strncmp(pos, gStrCommentEnd, 3) == 0) {
                        return;
                    }
                } else if (ch == '<') {
                    if (strncmp(pos, gStrCsv, 5) == 0) {
                        Html_Csv(gHtml->csvKind);
                    }
                    break;
                }
                gHtml->cur++;
            }
            break;
        }
    }
}

#pragma pop

/* Sets the parser and the layout up for a pass over the page (HTML_PASS_*), with black text and blue links on
   white. */
// src: MH1 0x005F1760
void parsetag_init(s8 pass) {
    gHtml->parseState = 0;
    gHtml->measure = pass;
    gHtml->lineNo = 0;
    gHtml->link = 0;
    gHtml->mode = 0;
    gHtml->inComment = 0;
    gHtml->textLen = 0;
    gHtml->text[0] = 0;
    gHtml->pen.x = 0;
    gHtml->pen.runX = 0;
    gHtml->pen.y = 0;
    gHtml->pen.runY = 0;
    gHtml->selectWidth = 0;
    gHtml->pen.runW = 0;
    gHtml->pen.lineUsed = 0;
    gHtml->lineLen = 0;
    gHtml->cellCount = 0;
    gHtml->tableDepth = 0;
    gHtml->curCell = 0;
    gHtml->unkD896 = 0;
    gHtml->flags = 0;
    gHtml->pre = 0;
    gHtml->paragraph = 0;
    gHtml->center = 0;
    gHtml->bold = 0;
    gHtml->underline = 0;
    gHtml->strike = 0;
    gHtml->indent = 0;
    strcpy(gHtml->textColor, gStrBlack);
    strcpy(gHtml->linkColor, gStrBlue);
    strcpy(gHtml->bgColor, gStrWhite);
    strcpy(gHtml->background, gStrNoBackground);
    gHtml->fontDepth = 0;
    gHtml->fontSize[gHtml->fontDepth] = HTML_FONT_SIZE_BASE;
    gHtml->fontColor[gHtml->fontDepth] = get_numeric_parameter5(gHtml->textColor);
    gHtml->bgColorValue = get_numeric_parameter5(gHtml->bgColor);
    gHtml->linkColorValue = get_numeric_parameter5(gHtml->linkColor);
    DispFontSize(gHtml->bold);
    memset(&gHtml->meta, 0, sizeof(gHtml->meta));
    gHtml->pageKind = 0;
    gHtml->accessKey = 0;
    gHtml->pageButton = 0;
    gHtml->csvKind = 0;
    gHtml->csvArmed = 0;
    memset(gHtml->mapName, 0, sizeof(gHtml->mapName));
}

#pragma push
#pragma optimization_level 4
/* Runs the parser from cur until the page's end (returns 0) or until
 * maxTags tags were handled (1); -1 on an error. Text between tags (in
 * <PRE> with its tabs and newlines) collects in text[], which is laid out
 * when it nears its 128 bytes. */
// src: MH2 0x00744490
s32 Html_ParseSome(u16 maxTags) {
    HtmlTagSet *set;
    s32 kind;
    s32 result;
    u8 ch;

    gHtml->tagCount = 0;
    while (*gHtml->cur != 0) {
        if (gHtml->inComment) {
            Html_Comment();
            gHtml->commentEnd = (char *)strstr(gHtml->cur, gStrCommentEnd /* "-->" */);
            if (gHtml->commentEnd != NULL) {
                gHtml->inComment = 0;
                gHtml->cur = (u8 *)gHtml->commentEnd + 3;
            } else {
                gHtml->cur += strlen((char *)gHtml->cur);
            }
        } else {
            set = &gHtmlModeTags[gHtml->mode];
            kind = set->collectText;
            result = Html_ParseTag(&gHtml->cur, set, gHtml->text);
            if (result != 0) {
                if (result < 0) {
                    Html_CloseTables(&gHtml->cur, gHtml->text);
                    return -1;
                }
                if (kind == 1) {
                    ch = *gHtml->cur;
                    if (ch != '\r') {
                        if (gHtml->pre) {
                            if (ch == '\n') {
                                tagoutprintf4(gHtml->text);
                            } else if (ch == '\t') {
                                /* a tab: four HTML_CHAR_NBSP spaces, if text[] has room */
                                if (gHtml->textLen > HTML_TEXT_FULL - 3) {
                                    tagoutprintf2(gHtml->text);
                                }
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen++] = HTML_CHAR_NBSP;
                                gHtml->text[gHtml->textLen] = 0;
                            } else {
                                if (gHtml->textLen > HTML_TEXT_FULL) {
                                    tagoutprintf2(gHtml->text);
                                }
                                gHtml->text[gHtml->textLen++] = *gHtml->cur;
                                gHtml->text[gHtml->textLen] = 0;
                            }
                        } else if (ch != '\n') {
                            if (gHtml->textLen > HTML_TEXT_FULL) {
                                tagoutprintf2(gHtml->text);
                            }
                            gHtml->text[gHtml->textLen++] = *gHtml->cur;
                            gHtml->text[gHtml->textLen] = 0;
                        }
                    }
                }
                gHtml->cur++;
            }
        }
        if (gHtml->tagCount >= maxTags) {
            return 1;
        }
    }
    Html_CloseTables(&gHtml->cur, gHtml->text);
    return 0;
}

/* Lays out and draws the page in steps (gHtmlParseStep: 0 start, 1 the measuring pass, 2 the second pass, 3 the page's
   frame, 4 the drawing pass), at most maxTags tags per call. Returns 0 while measuring, 1 while drawing, 2 when done
   (or with no page). At the end of the drawing pass it draws the page button and gives the page's kind
   (Page_SetKind). */
s32 Html_Parse(u8 *page, u16 maxTags, u8 inFrame) {
    HtmlLabel label;
    u16 extra;
    u16 labelWidth;

    if (page == NULL) {
        return 2;
    }
    switch (gHtmlParseStep) {
    case 0:
        gHtml = (HtmlState *)((u8 *)D_0023C08C + 0x1A000);
        memset(gHtml, 0, sizeof(HtmlState));
        gHtml->pageWidth = PAGE_VIEW_W;   /* the narrowest page */
        gHtml->width = PAGE_VIEW_W;
        gHtml->cur = page;
        parsetag_init(HTML_PASS_MEASURE);
        gHtml->inFrame = inFrame;
        gHtml->pageStyle = HTML_PAGE_STYLE_DEFAULT;
        gHtmlParseStep = 1;
    case 1:
        if (Html_ParseSome(maxTags) > 0) {
            return 0;
        }
        if (gHtml->pageWidth < PAGE_VIEW_W) {
            gHtml->pageWidth = PAGE_VIEW_W;
        }
        memset(gHtml->lines, 0, sizeof(gHtml->lines));
        gHtml->bottom = 380;      /* 380: the page's least height */
        gHtml->width = gHtml->pageWidth;
        gHtmlParseStep = 2;
        gHtml->cur = page;
        parsetag_init(HTML_PASS_LAYOUT);
    case 2:
        if (Html_ParseSome(maxTags) > 0) {
            return 0;
        }
        gHtmlParseStep = 3;
        gHtml->cur = page;
        parsetag_init(HTML_PASS_DRAW);
        return 1;
    case 3:
        if (gHtml->inFrame == 0) {
            Html_NewPage();
            Page_SetStyle(gHtml->pageStyle, (char *)gHtml->backUrl, gHtml->frontLabel, gHtml->scroll);
        }
        gHtmlParseStep = 4;
    case 4:
        label = gHtmlLabelInit;
        extra = 0;
        if (Html_ParseSome(maxTags) > 0) {
            return 1;
        }
        if (gHtml->measure == HTML_PASS_DRAW && gHtml->pageButton != 0 && gHtml->inFrame == 0) {
            labelWidth = strlen(label.s) * 8 + 8;
            stockSpButton(16, gHtml->bottom, labelWidth + 16, gHtml->bottom + 20, (u8 *)label.s);
            extra = 40;
        }
        if (gHtml->inFrame == 0) {
            Page_ExtendU16(gHtml->width, gHtml->bottom + extra);
        }
        if (gHtml->measure == HTML_PASS_DRAW) {
            switch (gHtml->pageKind) {
            case PAGE_KW_CRS_TOP:
                Page_SetKind(PAGE_KIND_TOP);
                break;
            case PAGE_KW_CRS_MENU:
                Page_SetKind(PAGE_KIND_MENU);
                break;
            case PAGE_KW_INP_SIGNUP:
                Page_SetKind(PAGE_KIND_SIGNUP_FORM);
                break;
            case PAGE_KW_COMP_SIGNUP:
                Page_SetKind(PAGE_KIND_SIGNUP_DONE);
                break;
            case PAGE_KW_INP_PWCHANGE:
                Page_SetKind(PAGE_KIND_PASSWORD_FORM);
                break;
            case PAGE_KW_CMP_PWCHANGE:
                Page_SetKind(PAGE_KIND_PASSWORD_DONE);
                break;
            case PAGE_KW_TOP_SIGNUP:
                Page_SetKind(PAGE_KIND_SIGNUP_TOP);
                break;
            case PAGE_KW_COMP_LOGIN:
                Page_SetKind(PAGE_KIND_LOGIN_DONE);
                break;
            case PAGE_KW_KEICAN_MMBB:
                Page_SetKind(PAGE_KIND_MMBB_KEICAN);
                break;
            case PAGE_KW_CANCAN_MMBB:
                Page_SetKind(PAGE_KIND_MMBB_CANCAN);
                break;
            }
        }
        break;
    }
    return 2;
}

/* Sends Html_Parse back to its first step for the next page. */
// src: MH2 0x00744D70
void parsetag_ready(void) {
    gHtmlParseStep = 0;
}

#pragma pop
