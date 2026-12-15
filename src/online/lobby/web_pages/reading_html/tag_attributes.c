/* BOTH GAMES | online > lobby > web pages > reading html > tag_attributes.c */
/* NETWK.BIN: reads a tag's attributes: the text after the '=', numbers, lengths, colours, font sizes and keywords.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/lobby/html_attr_readers.c.

   Some names are still listed by address or under another name; a #define gives each the name used here. */
#define gHtml D_0023C0A8

#define gCharClass gAttrCharClass
#define gToUpper gAttrToUpper
#define gHtmlHash gStrHash

#include "capcom/common_9.h"
#include "capcom/html.h"
#include "capcom/browser.h"

s32 strlen(const char *s);
s32 strncmp(const char *a, const char *b, s32 n);
extern char gHtmlHash[];
extern HtmlColor gHtmlColorNames[148];

#pragma push
/* match: the attribute readers below come out at optimisation level 4 only. */
#pragma optimization_level 4
/* Reads the attribute value at *cur into buf (size bytes), Shift-JIS pairs whole; leaves *cur at the quote or
   delimiter that ends it. */
// src: MH2 src/lobby/html_attr_readers.c get_tag_in_parameter
void get_tag_in_parameter(u8 **cur, char *buf, s32 size) {
    u8 *pos;
    s32 state;
    s32 n;
    s32 ch;
    u8 charClass;

    pos = *cur;
    state = 0;
    n = 0;
    while ((ch = *pos) != 0) {
        if (n > size - 3) {
            break;
        }
        switch (state) {
        case 0:
            if (ch == '=') {
                state = 1;
            } else {
                state = 1;
                goto end;   /* no '=': the attribute has no value */
            }
            break;
        case 1:
            if (ch == '"') {
                state = 2;
            } else {
                state = 3;
                continue;
            }
            break;
        case 2:
            if (gCharClass[(u8)ch] & HTML_CHAR_SJIS_LEAD) {
                *buf = ch;
                pos++;
                n += 2;
                buf[1] = *pos;
                buf += 2;
                break;
            }
            if (ch == '"') {
                *buf = 0;
                *cur = pos;
                return;
            }
            *buf++ = ch;
            n++;
            break;
        case 3:
            charClass = gCharClass[(u8)ch];
            if (charClass & HTML_CHAR_SJIS_LEAD) {
                *buf = ch;
                pos++;
                n += 2;
                buf[1] = *pos;
                buf += 2;
                break;
            }
            if (charClass & HTML_CHAR_VALUE_END) {
                *buf = 0;
                *cur = pos;
                return;
            }
            *buf++ = ch;
            n++;
            break;
        }
        pos++;
    }
end:
    *buf = 0;
    *cur = pos;
}

/* Reads the attribute value at *cur into buf (size bytes) upper-cased, for keywords; leaves *cur at the quote or
   delimiter that ends it. */
// src: MH2 0x007490E0 (the code of Html_ReadAttrKeyword)
void get_tag_in_parameter2(u8 **cur, char *buf, s32 size) {
    u8 *pos;
    s32 state;
    s32 n;
    s32 ch;
    u8 charClass;

    pos = *cur;
    state = 0;
    n = 0;
    while ((ch = *pos) != 0) {
        if (n > size - 2) {
            break;
        }
        switch (state) {
        case 0:
            if (ch == '=') {
                state = 1;
            } else {
                state = 1;
                goto end;   /* no '=': the attribute has no value */
            }
            break;
        case 1:
            if (ch == '"') {
                state = 2;
            } else {
                state = 3;
                continue;
            }
            break;
        case 2:
            if (ch == '"') {
                *buf = 0;
                *cur = pos;
                return;
            }
            *buf++ = gToUpper[(u8)ch];
            n++;
            break;
        case 3:
            charClass = gCharClass[(u8)ch];
            if (charClass & HTML_CHAR_VALUE_END) {
                *buf = 0;
                *cur = pos;
                return;
            }
            *buf++ = gToUpper[(u8)ch];
            n++;
            break;
        }
        pos++;
    }
end:
    *buf = 0;
    *cur = pos;
}

/* Reads the value of <META CONTENT=...> into buf (size bytes): it ends at `"` or `;`; leaves *cur at the quote or
   delimiter that ends it. */
// src: MH2 0x00749220
// src: MH1-SYM lobby 0x00601BC0
void get_tag_in_parameter3(u8 **cur, char *buf, s32 size) {
    u8 *pos;
    s32 state;
    s32 n;
    s32 ch;

    pos = *cur;
    state = 0;
    n = 0;
    while ((ch = *pos) != 0) {
        if (n > size - 2) {
            break;
        }
        switch (state) {
        case 0:
            if (ch == '=') {
                state = 1;
            } else {
                state = 1;
                goto end;   /* no '=': the attribute has no value */
            }
            break;
        case 1:
            state = 2;
            if (ch != '"') {
                continue;
            }
            break;
        case 2:
            if (ch == '"' || ch == ';') {
                *buf = 0;
                *cur = pos;
                return;
            }
            *buf++ = ch;
            n++;
            break;
        }
        pos++;
    }
end:
    *buf = 0;
    *cur = pos;
}

/* A colour: "#RRGGBB" or a colour name (gHtmlColorNames); -1 when unknown. */
s32 get_numeric_parameter5(char *str) {
    char buf[256];
    s32 j;
    s32 rgb = 0;
    s32 len;
    s32 i;
    u8 digit;
    HtmlColor *names;
    HtmlColor *entry;

    len = strlen(str);
    if (strncmp(str, gHtmlHash, 1) == 0) {
        str++;
        for (i = 1; i < len; str++, i++) {
            digit = gHexDigitValues[(u8)*str];
            if (digit) {
                rgb *= 16;
                rgb += digit - 1;
            }
        }
        return rgb;
    }
    len = strlen(str);
    for (j = 0; j < len; j++) {
        buf[j] = gToUpper[(u8)str[j]];
    }
    buf[j] = 0;
    names = gHtmlColorNames;
    for (i = 0; i < HTML_COLOR_NAMES; i++) {
        if (strncmp(buf, names[i].name, names[i].size) == 0) {
            return (names[i].r << 16) + (names[i].g << 8) + names[i].b;
        }
    }
    return -1;
}

/* A number: the decimal digits of str (other characters are skipped). */
s32 get_numeric_parameter2(char *str) {
    u8 *pos = (u8 *)str;
    s32 len;
    s32 i;
    s32 n;

    len = strlen(str);
    n = 0;
    for (i = 0; i < len; pos++, i++) {
        if (*pos <= '9' && *pos >= '0') {
            n *= 10;
            n += *pos - '0';
        }
    }
    return n;
}

/* A length: "N" pixels, or "N%" of whole (of the page's 584 when whole is
 * 0). */
s32 Html_ParseLength(char *str, s32 whole) {
    s32 len;
    s32 i;
    s32 n;

    len = strlen(str);
    n = 0;
    if ((u8)str[len - 1] != '%') {
        for (i = 0; i < len; str++, i++) {
            if (*(u8 *)str <= '9' && *(u8 *)str >= '0') {
                n *= 10;
                n += *(u8 *)str - '0';
            }
        }
    } else {
        for (i = 0; i < len - 1; str++, i++) {
            if (*(u8 *)str <= '9' && *(u8 *)str >= '0') {
                n *= 10;
                n += *(u8 *)str - '0';
            }
        }
        if (whole != 0) {
            n = whole * n / 100;
        } else {
            n = n * PAGE_VIEW_W / 100;
        }
    }
    return n;
}

/* <FONT SIZE=...>: "+N" or "-N" counts from 3, held to 7 and to 1; a bare digit is taken as it is (0, 8 and 9 too);
   anything else keeps the current size. */
// src: MH2 0x00749710
s32 Html_ParseFontSize(char *str) {
    u8 *chars = (u8 *)str;
    s32 size;

    size = gHtml->fontSize[gHtml->fontDepth];
    if (chars[0] == '-') {
        if (chars[1] <= '9' && chars[1] >= '0') {
            size = HTML_FONT_SIZE_BASE - (chars[1] - '0');
            if (size <= 0) {
                size = 1;
            }
        }
    } else if (chars[0] == '+') {
        if (chars[1] <= '9' && chars[1] >= '0') {
            size = (chars[1] - '0') + HTML_FONT_SIZE_BASE;
            if (size > HTML_FONT_SIZE_MAX) {
                size = HTML_FONT_SIZE_MAX;
            }
        }
    } else if (chars[0] <= '9' && chars[0] >= '0') {
        size = chars[0] - '0';
    }
    return size;
}

/* Skips spaces and tabs at pos, but only while the line is still empty and no text flag (such as PRE) is set. */
// src: MH2 0x007497D0
u8 *Html_SkipSpaces(u8 *pos) {
    u8 ch;

    if (gHtml->pen.lineUsed == 0 && gHtml->flags == 0) {
        while ((ch = *pos) && (gCharClass[ch] & HTML_CHAR_BLANK)) {
            pos++;
        }
    }
    return pos;
}

/* The value of a keyword: word upper-cased and looked up in table (size bytes of HtmlKeyword), or 0. */
// src: MH2 0x00749840
// src: MH1-SYM lobby 0x006021D0
u8 Html_LookupKeyword(char *word, HtmlKeyword *table, u32 size) {
    char buf[256];
    u16 len;
    u16 i;
    u16 n;

    len = strlen(word);
    for (i = 0; i < len; i++) {
        buf[i] = gToUpper[(u8)word[i]];
    }
    buf[i] = 0;
    n = size / HTML_KEYWORD_SIZE;
    for (i = 0; i < n; i++) {
        if (strncmp(buf, table[i].name, table[i].size) == 0) {
            return table[i].value;
        }
    }
    return 0;
}

#pragma pop
