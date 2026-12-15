/* BOTH GAMES | libraries > access > ask kana kanji > synref.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): the dictionary's synonym references.
   Build: every finished function here compiles to the game's bytes; the draft under NON_MATCHING do not yet.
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

#ifdef NON_MATCHING   /* the saved registers are handed out in another order */
/* Collects the dictionary record's entries into the reference list, without repeats and at most 32, keeping the
   longest reading length in *longest. Returns the new count. */
s32 set_synref(u8 *record, SYN *list, s32 count, s32 *longest) {
    SYN *ref = list + count;
    u8 *end = record + ((record[0] + (record[1] << 8)) & 0xFFFF);
    u8 *p;

    for (p = record + record[2] + 3; p < end; p = next_wd(p, end)) {
        ref->x00 = *p++;
        ref->x04 = *p++;
        if (*longest < ref->x04) {
            *longest = ref->x04;
        }
        if (*p < 0xC) {
            ref->x01 = *p++;
        } else {
            ref->x01 = 0;
        }
        ref->x02 = 0;
        if (exist_synref(list, ref) == 0) {
            if (++count >= 0x20) {
                break;
            }
            ref++;
        }
    }
    return count;
}
#endif
