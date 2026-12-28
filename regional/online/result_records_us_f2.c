/* US FILE 2 ONLY | online > result_records_us_f2.c */
/* NETAQ.BIN: the text of a result record on the US disc, whose English sentences are put together differently from the
   Japanese ones in src/online/game_session/stubs_f2.c. */
#include "common.h"
#include "online_game_session_decls.h"

int sprintf(char *, const char *, ...);
char *func_5947C0(u16 item);
char *func_1C1F40(int n);
char *func_007D66D0(u16 character);
void copy_record_label_one_line(char *out, u16 label);
s32 MatchPlayer_HasCode(u16 code);

extern char gRecordTimeText[];
extern char gRecordTimeTwoTextsStop[];
extern char gRecordPlaceLine[];
extern char gRecordEmptyLine[];
extern char gRecordTimeTwoTexts[];
extern char gRecordTimeThreeTexts[];
extern char gRecordTimeThreeTextsSpace[];
extern char gRecordTextLine[];
extern char gRecordTimeTextsComma[];
extern char gRecordTextLineStop[];

/* Writes the three lines of text of result record r: the time and what happened, then the place. The words come from
   the text table (func_1C1F40).
   US File 2 only. */
void Result_FormatRecordLinesFromTexts(AQRESULT *r, char *line1, char *line2, char *line3) {
    char label[64];
    u16 h;
    u16 min;
    u32 t = r->time;

    h = t / 108000;
    t -= h * 108000;
    if (h > 99) {
        h = 99;
    }
    min = t / 1800;
    switch (r->id) {
    case 1:
        sprintf(line1, gRecordTimeTwoTextsStop, h, min, func_1C1F40(0), func_5947C0(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 2:
        sprintf(line1, gRecordTimeTwoTextsStop, h, min, func_1C1F40(0), func_5947C0(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 3:
        sprintf(line1, gRecordTimeTwoTexts, h, min, func_5947C0(r->who), func_1C1F40(1));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 4:
        sprintf(line1, gRecordTimeTwoTexts, h, min, func_5947C0(r->who), func_1C1F40(2));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 5:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, gRecordTimeThreeTexts, h, min, func_1C1F40(3), func_1C1F40(5), func_1C1F40(4));
        } else {
            sprintf(line1, gRecordTimeThreeTextsSpace, h, min, func_1C1F40(3), func_007D66D0(r->who), func_1C1F40(4));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 6:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, gRecordTimeTwoTextsStop, h, min, func_1C1F40(6), func_1C1F40(5));
        } else {
            sprintf(line1, gRecordTimeTwoTextsStop, h, min, func_1C1F40(6), func_007D66D0(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 7:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, gRecordTimeThreeTexts, h, min, func_1C1F40(7), func_1C1F40(5), func_1C1F40(8));
        } else {
            sprintf(line1, gRecordTimeThreeTexts, h, min, func_1C1F40(7), func_007D66D0(r->who), func_1C1F40(8));
        }
        sprintf(line2, gRecordTextLine, func_1C1F40(9));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 8:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, gRecordTimeThreeTexts, h, min, func_1C1F40(10), func_1C1F40(5), func_1C1F40(11));
        } else {
            sprintf(line1, gRecordTimeThreeTexts, h, min, func_1C1F40(10), func_007D66D0(r->who), func_1C1F40(11));
        }
        sprintf(line2, gRecordTextLine, func_1C1F40(12));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 9:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, gRecordTimeTextsComma, h, min, func_1C1F40(7), func_1C1F40(5), func_1C1F40(13));
        } else {
            sprintf(line1, gRecordTimeTextsComma, h, min, func_1C1F40(7), func_007D66D0(r->who), func_1C1F40(13));
        }
        sprintf(line2, gRecordTextLine, func_1C1F40(14));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 10:
        sprintf(line1, gRecordTimeThreeTexts, h, min, func_1C1F40(15), func_5947C0(r->who), func_1C1F40(16));
        if (MatchPlayer_HasCode(r->other) != 0) {
            sprintf(line2, gRecordTextLineStop, func_1C1F40(5));
        } else {
            sprintf(line2, gRecordTextLineStop, func_007D66D0(r->other));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 11:
        sprintf(line1, gRecordTimeThreeTexts, h, min, func_1C1F40(17), func_5947C0(r->who), func_1C1F40(18));
        if (MatchPlayer_HasCode(r->other) != 0) {
            sprintf(line2, gRecordTextLineStop, func_1C1F40(5));
        } else {
            sprintf(line2, gRecordTextLineStop, func_007D66D0(r->other));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 12:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, gRecordTimeTwoTexts, h, min, func_1C1F40(5), func_1C1F40(19));
        } else {
            sprintf(line1, gRecordTimeTwoTexts, h, min, func_007D66D0(r->who), func_1C1F40(19));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 13:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(20));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 14:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, gRecordTimeThreeTexts, h, min, func_1C1F40(10), func_1C1F40(5), func_1C1F40(21));
        } else {
            sprintf(line1, gRecordTimeThreeTexts, h, min, func_1C1F40(10), func_007D66D0(r->who), func_1C1F40(21));
        }
        sprintf(line2, gRecordTextLine, func_1C1F40(22));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 15:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(23));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 16:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(24));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 17:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(25));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 18:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(26));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 19:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(27));
        sprintf(line2, gRecordTextLineStop, func_5947C0(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 20:
        sprintf(line1, gRecordTimeTwoTextsStop, h, min, func_1C1F40(28), func_5947C0(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 21:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(29));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 22:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(30));
        sprintf(line2, gRecordTextLineStop, func_1C1F40(31));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 23:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(32));
        sprintf(line2, gRecordTextLineStop, func_1C1F40(33));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 24:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(34));
        sprintf(line2, gRecordTextLineStop, func_1C1F40(35));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 25:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(36));
        sprintf(line2, gRecordTextLineStop, func_1C1F40(37));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 26:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(38));
        sprintf(line2, gRecordTextLineStop, func_1C1F40(39));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 27:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(40));
        sprintf(line2, gRecordTextLineStop, func_1C1F40(41));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 28:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(42));
        sprintf(line2, gRecordTextLineStop, func_1C1F40(43));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 29:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(44));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 30:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(45));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 31:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, gRecordTimeTwoTextsStop, h, min, func_1C1F40(46), func_1C1F40(5));
        } else {
            sprintf(line1, gRecordTimeTwoTextsStop, h, min, func_1C1F40(46), func_007D66D0(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 32:
        sprintf(line1, gRecordTimeTwoTextsStop, h, min, func_1C1F40(47), func_5947C0(r->who));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 33:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(48));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 34:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(49));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 35:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(50));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 36:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(51));
        sprintf(line2, gRecordTextLine, func_1C1F40(52));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
        break;
    case 37:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, gRecordTimeTwoTextsStop, h, min, func_1C1F40(53), func_1C1F40(5));
        } else {
            sprintf(line1, gRecordTimeTwoTextsStop, h, min, func_1C1F40(53), func_007D66D0(r->who));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 38:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(54));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, gRecordPlaceLine, label);
        sprintf(line3, gRecordEmptyLine);
        break;
    case 39:
        sprintf(line1, gRecordTimeText, h, min, func_1C1F40(55));
        sprintf(line2, gRecordTextLineStop, func_1C1F40(56));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, gRecordPlaceLine, label);
    }
}
