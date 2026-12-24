/* BOTH GAMES | libraries > access > ask kana kanji > synref.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the dictionary's synonym references.
   Build: every finished function here compiles to the game's bytes.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "common.h"

typedef struct SYN {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u16 x04;
} SYN;

s32 exist_synref(SYN *list, SYN *ref);
u8 *next_wd(u8 *p, u8 *end);

/* Collects the dictionary record's entries into the reference list, without repeats and at most 32, keeping the
   longest reading length in *longest. Returns the new count.
   match: the parameter is the pointer that walks the entries, and the record's start is kept in a local of its own
   for the header reads; with one variable for both, the header bytes are read into other registers. */
s32 set_synref(u8 *p, SYN *list, s32 count, s32 *longest) {
    SYN *base;
    u8 *end;
    u8 *record;

    record = p;
    base = list;
    end = record + ((record[0] + (record[1] << 8)) & 0xFFFF);
    p = record + record[2] + 3;
    list += count;
    for (; p < end; p = next_wd(p, end)) {
        list->x00 = *p++;
        if ((list->x04 = *p++) > *longest) {
            *longest = list->x04;
        }
        if (*p < 0xC) {
            list->x01 = *p++;
        } else {
            list->x01 = 0;
        }
        list->x02 = 0;
        if (exist_synref(base, list) == 0) {
            list++;
            if (++count >= 0x20) {
                break;
            }
        }
    }
    return count;
}
