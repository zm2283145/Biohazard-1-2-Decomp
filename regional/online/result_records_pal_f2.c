/* PAL FILE 2 ONLY | online > result_records_pal_f2.c */
/* NETAQ.BIN: the text of a result record on the PAL disc. Each language has its own sentences, with marks where the
   time, the names and the place go, so no sentence is put together in the code. */
#include "common.h"
#include "online_game_session_decls.h"

#define RECORD_KINDS 40         /* the entry after the last kind of record: the word for any other player */

int sprintf(char *, const char *, ...);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
char *strstr(const char *, const char *);
char **get_record_sentences(u16 kind);
char *func_5947C0(u16 item);
char *func_007D66D0(u16 character);
void copy_record_label_one_line(char *out, u16 label);
s32 MatchPlayer_HasCode(u16 code);

extern char gRecordTimeMark[];
extern char gRecordTimeFormat[];
extern char gRecordFirstItemMark[];
extern char gRecordTextFormat[];
extern char gRecordSecondItemMark[];
extern char gRecordFirstPlayerMark[];
extern char gRecordSecondPlayerMark[];
extern char gRecordPlaceMark[];

/* Writes up to three lines of text of result record r, filling in the marks of its sentences.
   PAL File 2 only. */
void Result_FormatRecordLinesFromTexts(AQRESULT *r, char *line1, char *line2, char *line3) {
    char *lines[3];
    char done[0x50];
    char text[0x50];
    char part[0x30];
    char **sentence;
    char *next;
    char *other;
    char *s;
    char *p;
    u16 h;
    u16 min;
    u16 i;
    u32 t = r->time;

    h = t / 108000;
    t -= h * 108000;
    if (h > 99) {
        h = 99;
    }
    min = t / 1800;
    if (r->id == 0 || r->id >= RECORD_KINDS) {
        return;
    }
    lines[0] = line1;
    lines[1] = line2;
    lines[2] = line3;
    i = 0;
    sentence = get_record_sentences(r->id);
    other = *get_record_sentences(RECORD_KINDS);
    while ((next = *sentence++) != 0) {
        s = text;
        done[0] = 0;
        strcpy(s, next);
        for (;;) {
            if ((p = strstr(s, gRecordTimeMark)) != 0) {
                *p = 0;
                strcat(done, s);
                sprintf(part, gRecordTimeFormat, h, min);
                s = p + 2;
                strcat(done, part);
                continue;
            }
            if ((p = strstr(s, gRecordFirstItemMark)) != 0) {
                *p = 0;
                strcat(done, s);
                sprintf(part, gRecordTextFormat, func_5947C0(r->who));
                s = p + 3;
                strcat(done, part);
                continue;
            }
            if ((p = strstr(s, gRecordSecondItemMark)) != 0) {
                *p = 0;
                strcat(done, s);
                sprintf(part, gRecordTextFormat, func_5947C0(r->other));
                s = p + 3;
                strcat(done, part);
                continue;
            }
            if ((p = strstr(s, gRecordFirstPlayerMark)) != 0) {
                *p = 0;
                strcat(done, s);
                if (MatchPlayer_HasCode(r->who) != 0) {
                    strcpy(part, other);
                } else {
                    sprintf(part, gRecordTextFormat, func_007D66D0(r->who));
                }
                s = p + 3;
                strcat(done, part);
                continue;
            }
            if ((p = strstr(s, gRecordSecondPlayerMark)) != 0) {
                *p = 0;
                strcat(done, s);
                if (MatchPlayer_HasCode(r->other) != 0) {
                    strcpy(part, other);
                } else {
                    sprintf(part, gRecordTextFormat, func_007D66D0(r->other));
                }
                s = p + 3;
                strcat(done, part);
                continue;
            }
            if ((p = strstr(s, gRecordPlaceMark)) != 0) {
                *p = 0;
                strcat(done, s);
                copy_record_label_one_line(part, r->label);
                s = p + 2;
                strcat(done, part);
                continue;
            }
            strcat(done, s);
            break;
        }
        strcpy(lines[i], done);
        i++;
        if (i >= 3) {
            break;
        }
    }
}
