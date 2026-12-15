/* BOTH GAMES | online > lobby > menus > message_markup.c */
/* NETWK.BIN: reading the markup tags of a page: the tags that follow one another, one tag's text and what it asks for
   (File 1 still links its own copies of the first two, in lobby_events_f1.c). */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"

typedef struct {
    char *str;      /* 0x0 */
    u32 flags;      /* 0x4 tag bits; 0x188 = END, BR, LF */
    u8 color;       /* 0x8 */
    u8 size;        /* 0x9 */
    u8 lf;          /* 0xA lines to feed */
} NetHtmlRun;

extern char *D_0064AF7C[];
extern char D_0064A9E0[];
extern char D_005F2A38[];
extern u8 D_0064AF81[];

void markup_tag_apply_attrs(NetHtmlRun *);
void extract_bounded_angle_bracket_markup_token_or_end_error(void);
void *memset(void *, int, u32);
char *strcpy(char *, const char *);

/* a lead byte of a two-byte Shift-JIS character */
static inline int is_kanji_lead(u8 c) {
    return (c >= 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0x100);
}

/* Reads the markup tags that follow one another at the text cursor, stopping after a tag that sets a line break, a feed
   or the end flag. */
/* match: the return in the taken arm leaves the branch delay slots empty */
void consume_adjacent_markup_tags_until_layout_or_end_flag(NetHtmlRun *run) {
    if (*D_0064AF7C[0] != '\\' && *D_0064AF7C[0] == '<') {
        do {
            u8 c = *D_0064AF7C[0];

            if (is_kanji_lead(c) || c != '<') {
                break;
            }
            D_0064AF7C[0]++;
            extract_bounded_angle_bracket_markup_token_or_end_error();
            markup_tag_apply_attrs(run);
        } while (!(run->flags & 0x188));
        return;
    }
}

/* Copies the text up to the next closing angle bracket into D_0064A9E0 and steps past the bracket; with no bracket
   within 0x19 bytes or at a two-byte character it stores the fixed text D_005F2A38 and sets error code 2 in D_0064AF81. */
void extract_bounded_angle_bracket_markup_token_or_end_error(void) {
    char *dst = D_0064A9E0;
    u16 n;
    s8 c;

    memset(D_0064A9E0, 0, 0x1E);
    n = 0;
    while (1) {
        c = *D_0064AF7C[0];
        *dst = c;
        if (c != 0x3E) {
            D_0064AF7C[0]++;
            n++;
            dst++;
            if (n < 0x19) {
                if (is_kanji_lead(*D_0064AF7C[0]) == 0) {
                    continue;
                }
            }
            memset(D_0064A9E0, 0, 0x1E);
            strcpy(D_0064A9E0, D_005F2A38);
            D_0064AF81[0] = 2;
        } else {
            D_0064AF7C[0]++;
        }
        break;
    }
}

extern char *D_005DE530[];      /* the tag names */
extern u8 D_0064AF80[], D_0064AF82[];
char *strstr(const char *, const char *);

/* the value of a hexadecimal digit */
#define TAG_DIGIT(to, c)                        \
    if ((c) >= '0' && (c) <= '9') {             \
        (to) = (c) - '0';                       \
    } else if ((c) >= 'a' && (c) <= 'f') {      \
        (to) = (c) - 'a' + 10;                  \
    } else {                                    \
        (to) = (c) - 'A' + 10;                  \
    }

/* Finds which tag the text in D_0064A9E0 is and records it in run: its flag bit and its colour, size or line count. */
// src: MH1 lobby/f/lb_cli.c Analysis_TagCode
void markup_tag_apply_attrs(NetHtmlRun *run) {
    char spare[8];      /* cleared for a colour tag and never read */
    s32 i;

    for (i = 0; i < 11; i++) {
        if (strstr(D_0064A9E0, D_005DE530[i]) != 0) {
            break;
        }
    }
    switch (i) {
    case 1:
        run->flags |= 1;
        D_0064AF80[0] = 1;
        break;
    case 4:
        run->flags |= 8;
        D_0064AF80[0] = 2;
        break;
    case 5:
        run->flags |= 0x10;
        break;
    case 6:
        run->flags |= 0x20;
        break;
    case 7:
        run->flags |= 0x40;
        break;
    case 8:
        run->flags |= 0x80;
        break;
    case 2:
        run->flags |= 2;
        TAG_DIGIT(run->size, D_0064A9E0[5]);
        if (run->size > 15) {
            run->size = 5;
        }
        break;
    case 3:
        memset(spare, 0, 8);
        run->flags |= 4;
        TAG_DIGIT(run->color, D_0064A9E0[6]);
        if (run->color > 15) {
            run->color = 7;
        }
        break;
    case 10:
        memset(spare, 0, 8);
        run->flags |= 4;
        TAG_DIGIT(run->color, D_0064A9E0[2]);
        if (run->color > 15) {
            run->color = 7;
        }
        break;
    case 9:
        run->flags |= 0x100;
        run->lf = D_0064A9E0[3] - '0';
        if (run->lf > 9) {
            run->lf = 9;
        }
        D_0064AF80[0] = 2;
        break;
    }
    D_0064AF82[0] = i;
}
