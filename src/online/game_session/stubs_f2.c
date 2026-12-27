/* FILE 2 ONLY | online > game session > stubs_f2.c */
/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */
#include "common.h"
#include "online_game_session_f2_decls.h"
#include "online_game_session_decls.h"

char D_007D7580[16] = "%2d:%02d %s%s%s";

char D_007D7590[16] = "      %s";

char D_007D75A0[16] = "      %s%s";

/* Passes its four arguments on to Result_FormatRecordLinesFromTexts.
   File 2 only. */
void Result_FormatRecordLines(AQRESULT *r, char *a, char *b, char *c) {
    Result_FormatRecordLinesFromTexts(r, a, b, c);
}

/* Writes the three lines of text of result record r, as File 1's Result_FormatRecordLines does, but File 2 takes
   the words from the current language's text table (func_1C1F40) and the item names from lookup_item_label
   (func_5947C0 here): the time (hours, at most 99, and minutes) and what happened, by its id, with the names and
   map label it carries. Id 0 and ids over 39 write nothing.
   File 2 only. */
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
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(0));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 2:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(0));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 3:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(1));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 4:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(2));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 5:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_007D7558, h, min, func_1C1F40(3), func_1C1F40(4));
        } else {
            sprintf(line1, D_007D7558, h, min, func_007D66D0(r->who), func_1C1F40(4));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 6:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_007D7558, h, min, func_1C1F40(3), func_1C1F40(6));
        } else {
            sprintf(line1, D_007D7558, h, min, func_007D66D0(r->who), func_1C1F40(6));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 7:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_00824BC8, h, min, func_1C1F40(7));
        } else {
            sprintf(line1, D_007D7580, h, min, func_1C1F40(8), func_007D66D0(r->who), func_1C1F40(9));
        }
        sprintf(line2, D_007D7590, func_1C1F40(10));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 8:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(11));
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line2, D_007D75A0, func_1C1F40(3), func_1C1F40(12));
        } else {
            sprintf(line2, D_007D75A0, func_007D66D0(r->who), func_1C1F40(12));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 9:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_00824BC8, h, min, func_1C1F40(13));
        } else {
            sprintf(line1, D_007D7580, h, min, func_1C1F40(14), func_007D66D0(r->who), func_1C1F40(9));
        }
        sprintf(line2, D_007D7590, func_1C1F40(10));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 10:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(9));
        if (MatchPlayer_HasCode(r->other) != 0) {
            sprintf(line2, D_007D75A0, func_1C1F40(3), func_1C1F40(16));
        } else {
            sprintf(line2, D_007D75A0, func_007D66D0(r->other), func_1C1F40(16));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 11:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(9));
        if (MatchPlayer_HasCode(r->other) != 0) {
            sprintf(line2, D_007D75A0, func_1C1F40(3), func_1C1F40(17));
        } else {
            sprintf(line2, D_007D75A0, func_007D66D0(r->other), func_1C1F40(17));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 12:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_007D7558, h, min, func_1C1F40(3), func_1C1F40(18));
        } else {
            sprintf(line1, D_007D7558, h, min, func_007D66D0(r->who), func_1C1F40(18));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 13:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(15));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 14:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(19));
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line2, D_007D75A0, func_1C1F40(3), func_1C1F40(12));
        } else {
            sprintf(line2, D_007D75A0, func_007D66D0(r->who), func_1C1F40(12));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 15:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(20));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 16:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(21));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 17:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(22));
        sprintf(line2, D_007D7590, func_1C1F40(23));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 18:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(24));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 19:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(25));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 20:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(26));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 21:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(27));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 22:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(28));
        sprintf(line2, D_007D7590, func_1C1F40(29));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 23:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(30));
        sprintf(line2, D_007D7590, func_1C1F40(31));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 24:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(32));
        sprintf(line2, D_007D7590, func_1C1F40(33));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 25:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(34));
        sprintf(line2, D_007D7590, func_1C1F40(35));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 26:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(36));
        sprintf(line2, D_007D7590, func_1C1F40(37));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 27:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(38));
        sprintf(line2, D_007D7590, func_1C1F40(39));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 28:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(40));
        sprintf(line2, D_007D7590, func_1C1F40(41));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 29:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(42));
        sprintf(line2, D_007D7590, func_1C1F40(43));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 30:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(42));
        sprintf(line2, D_007D7590, func_1C1F40(44));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 31:
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line1, D_007D7558, h, min, func_1C1F40(3), func_1C1F40(45));
        } else {
            sprintf(line1, D_007D7558, h, min, func_007D66D0(r->who), func_1C1F40(45));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 32:
        sprintf(line1, D_007D7558, h, min, func_5947C0(r->who), func_1C1F40(9));
        sprintf(line2, D_007D7590, func_1C1F40(46));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 33:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(47));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 34:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(48));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 35:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(49));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 36:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(50));
        sprintf(line2, D_007D7590, func_1C1F40(51));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 37:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(51));
        if (MatchPlayer_HasCode(r->who) != 0) {
            sprintf(line2, D_007D75A0, func_1C1F40(3), func_1C1F40(52));
        } else {
            sprintf(line2, D_007D75A0, func_007D66D0(r->who), func_1C1F40(52));
        }
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        break;
    case 38:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(53));
        copy_record_label_one_line(label, r->label);
        sprintf(line2, D_007D7568, label);
        sprintf(line3, D_007D7578);
        break;
    case 39:
        sprintf(line1, D_00824BC8, h, min, func_1C1F40(54));
        sprintf(line2, D_007D7590, func_1C1F40(55));
        copy_record_label_one_line(label, r->label);
        sprintf(line3, D_007D7568, label);
        /* FAILED: ?lq $s7, 0x70($sp) */
        break;
    }
}

/* File 2's get_network_auxiliary_flag_byte: always 0 (File 1's returns the byte its setter stored).
   File 2 only. */
s32 NetAuxFlag_GetF2(void) {
    return 0;
}
