/* BOTH GAMES | engine > text > tagged_text.c */
/* Tagged text. */
#include "common.h"
#include "sce.h"
#include "options.h"
#include "cri.h"
#include "mcjob.h"
#include "src/engine/memory_cards/save_work.h"

/* The memory card: the save-data screens (SaveScreenWork, one step a frame), their messages in tagged text,
   and the card job (McJob over libmc2) that checks the card and reads or writes the save. */



extern char gTagSaveSize[], gTagColour2[], gNumberFmt[], gTagColour7[], gTagRetry[];
void Text_WidenToDoubleByte();
void set_active_font_palette_index(s32 clut);

s32 classify_font_char_span(char *s);
void set_active_font_draw_order(s32 z);
void draw_text_no_shadow(char *s);
extern u32 gTagColours[];    /* text colours */
extern char gFullWidthDigits[];   /* "０１２...９" */
typedef struct {
    s32 offset;
    s32 count;
} PackEntry;

extern u8 *D_0030660C[];        /* a message pack: {u32, then {offset, count} entries} */
extern s32 gPowerOffModes[2];
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 c, s32 d, void *s);

#ifdef VERSION_F2
#define SAVE_KB 0x480
#else
#define SAVE_KB 0x400
#endif

#ifdef VERSION_F2   /* File 2 keeps the save's directory name in the job */
#define SAVE_DIR_NAME mc->f2_unk50
#else
#define SAVE_DIR_NAME d->files[0].name
#endif

char *copy_angle_tag_contents(char *s, char *tag);
char *copy_font_char_run(char *s, char *out);
void apply_color_tag_palette(u8 *tag);

/* Draws the lines of entry id of the message pack D_0030660C; returns its table of lines.
   Both games. */
s32 *create_resource_message_lines(s32 id) {
    u8 *pack = D_0030660C[0];
    /* match: integer arithmetic; (PackEntry *)(pack + 4) + id folds the 4 into the loads */
    PackEntry *e = (PackEntry *)((s32)(pack + 4) + id * 8);
    s32 *lines = (s32 *)(pack + e->offset);
    s32 i = 0;
    s32 n = e->count;

    for (; i < n; i++) {
        create_text_message_unless_suppressed(0, 0x50, 0x17C + i * 28, 1, 0x18, pack + lines[i]);
    }
    return lines;
}

/* An entry of the two-entry table gPowerOffModes.
   File 1 only. */
s32 get_item_use_rejection_text_unchecked(s32 i) {
    return gPowerOffModes[i];
}

/* Returns the group of message lines with the given id for the card screens.
   File 1 only. */
char **get_card_message_group(s32 id) {
    return gCardMessages[id];
}

#ifdef VERSION_F2
extern u8 D_003065CD[];         /* (Options) the language */

/* Returns the status message lines with the given id, in the current language in File 2.
   File 2 only. */
u32 *get_hdd_status_msg_group(s32 id) {
    return gCardMessagesByLanguage[D_003065CD[0]][id];
}
#else
/* Returns the status message lines with the given id, in the current language in File 2.
   File 1 only. */
u32 *get_hdd_status_msg_group(s32 id) {
    return gHddStatusMessages[id];
}
#endif

/* Draws a line of tagged text at (x, y); with max > 0 only its first max characters.
   Returns how many characters were drawn when it stopped early, else 0.
   Both games. */
s32 draw_color_tagged_text(s32 x, s32 y, char *s, s32 max) {
    char text[0x8C];
    char one[4];
    s32 i;
    s32 n;
    char *p;
    s32 count;
    char *q;

    count = 0;
    set_active_font_cursor_xy(x, y);
    while (*s != 0) {
        if ((p = copy_angle_tag_contents(s, text)) == NULL) {
            s = copy_font_char_run(s, text);
            if (max == 0) {
                draw_text_at_cursor(text);
            } else {
                p = text;
                q = one;
                while ((u8)*p != 0) {
                    n = classify_font_char_span(p) & 3;
                    for (i = 0; i < n; i++) {
                        *q++ = *p++;
                    }
                    *q = 0;
                    draw_text_at_cursor(one);
                    count++;
                    q = one;
                    if (count >= max) {
                        return count;
                    }
                }
            }
        } else {
            apply_color_tag_palette((u8 *)text);
            s = p;
        }
    }
    return 0;
}

/* The same in front of everything (z -2), for mode 4.
   Both games. */
s32 draw_tagged_text_front(s32 x, s32 y, char *s, s32 max) {
    char text[0x8C];
    char one[4];
    s32 i;
    s32 n;
    char *p;
    s32 count;
    char *q;

    count = 0;
    set_active_font_draw_order(-2);
    set_active_font_cursor_xy(x, y);
    while (*s != 0) {
        if ((p = copy_angle_tag_contents(s, text)) == NULL) {
            s = copy_font_char_run(s, text);
            if (max == 0) {
                draw_text_no_shadow(text);
            } else {
                p = text;
                q = one;
                while ((u8)*p != 0) {
                    n = classify_font_char_span(p) & 3;
                    for (i = 0; i < n; i++) {
                        *q++ = *p++;
                    }
                    *q = 0;
                    draw_text_no_shadow(one);
                    count++;
                    q = one;
                    if (count >= max) {
                        return count;
                    }
                }
            }
        } else {
            apply_color_tag_palette((u8 *)text);
            s = p;
        }
    }
    return 0;
}

/* Text with <tags> ("<Cn>" sets colour n). If s starts with a tag, copies its name to tag and returns what follows it.
   Both games.
   */
char *copy_angle_tag_contents(char *s, char *tag) {
    u8 c;

    if (*s != '<') {
        return NULL;
    }
    s++;
    for (;;) {
        c = *s++;
        if (c == 0) {
            return NULL;
        }
        if (c == '>') {
            break;
        }
        *tag++ = c;
    }
    *tag = 0;
    return s;
}

/* Copies text up to the next tag (whole characters) and returns where it stopped.
   Both games. */
char *copy_font_char_run(char *s, char *out) {
    s32 n, i;
    u8 c;

    while (*s != 0) {
        c = *s;
        n = classify_font_char_span(s) & 3;
        if (n == 1 && c == '<') {
            break;
        }
        for (i = 0; i < n; i++) {
            *out++ = *s++;
        }
    }
    *out = 0;
    return s;
}

/* Reads a colour tag (C followed by a digit 0 to 7) in a message and switches the font to that palette colour.
   Both games. */
void apply_color_tag_palette(u8 *tag) {
    s32 i;

    switch (*tag++) {
    case 'C':
        if (*tag != 0) {
            i = (u8)(*tag - '0');
            if (i < 8) {
                set_active_font_packed_rgba(gTagColours[i] | 0x80000000);
            }
        }
        break;
    }
}

/* Writes n (0-999) as three full-width digits.
   Both games. */
void copy_three_digit_glyphs(char *buf, s32 n) {
    s32 i;
    s32 div;

    i = 0;
    div = 1000;
    do {
        n %= div;
        div /= 10;
        strncpy(buf, &gFullWidthDigits[(n / div) * 2], 2);
        i++;
        buf += 2;
    } while (i < 3);
}

/* Draws the lines of a message at x, y, replacing "%a" with the number SAVE_KB (in the full-width digits of
   language 0) and cutting each line at "%r".
   Both games. */
void draw_message_line_list(char **line, s32 x, s32 y) {
    char digits[0x10];
    char out[0x50];
    char src[0x50];
    char num[0x30];
    char *q;
    char *p;
    Options *opt = &gOptions;
    char *s;

    set_font_square_size(0x14);
    set_active_font_palette_index(0);
    set_active_font_packed_rgba(0x80808080);
    while ((s = *line++) != NULL) {
        p = src;
        out[0] = 0;
        strcpy(p, s);
        for (;;) {
            if ((q = strstr(p, gTagSaveSize)) != NULL) {
                *q = 0;
                strcat(out, p);
                strcat(out, gTagColour2);
                p = q + 2;
                if (opt->unk3 == 0) {
                    sprintf(num, gNumberFmt, SAVE_KB);
                    Text_WidenToDoubleByte(num, digits);
                } else {
                    sprintf(digits, gNumberFmt, SAVE_KB);
                }
                strcat(out, digits);
                strcat(out, gTagColour7);
            } else if ((q = strstr(p, gTagRetry)) != NULL) {
                *q = 0;
            } else {
                break;
            }
        }
        strcat(out, p);
        draw_color_tagged_text(x, y, out, 0);
        y += 0x14;
    }
}
