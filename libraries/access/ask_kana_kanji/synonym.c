/* BOTH GAMES | libraries > access > ask kana kanji > synonym.c */
/* ACCESS's ASK kana-kanji engine (the game's Japanese typing): looking a reading up in both synonym dictionaries.
   Build: every finished function here compiles to the game's bytes; the draft under NON_MATCHING do not yet.
   Library: not Capcom's code; the game's data holds ACCESS's notice "ASK Copyright (C) ACCESS CO.,LTD.". */
#include "common.h"

/* A synonym reference of the result. */
typedef struct SYN {
    u8 x00;
    u8 x01;
    u8 x02;
    u8 x03;
    u16 x04;
} SYN;

/* The result: the matching record's place and id, then its synonym references. */
typedef struct SYNR {
    s16 x00;                        /* how much of the reading it covers */
    s16 x02;
    s16 x04;
    s16 x06;
    s64 id;                         /* 0x08 */
    s16 x10;
    s16 x12;
    s16 x14;                        /* 0x14 the number of references */
    SYN syn[32];                    /* 0x16 */
} SYNR;

/* Where one dictionary's search ended. */
typedef struct SRCH {
    s16 page;                       /* 0x00 */
    s16 off;                        /* 0x02 */
    s16 x04;                        /* 0x04 how much of the reading it covers */
    s16 x06;
    s32 x08;
    u8 *ent;                        /* 0x0C the record */
} SRCH;

extern s32 D_0023B798;              /* the dictionary file, -1 when closed */

char *strncpy(char *, const char *, u32);
int main_snssyn(u8 *key, int len, SRCH *r);
int tmp_snssyn(u8 *key, int len, SRCH *r);
s32 set_synref(u8 *record, SYN *list, s32 count, s32 *longest);
int set_entid_tab(int page, int main_off, int tmp_off, int longest);

static inline int larger(int a, int b) {
    return b < a ? a : b;
}

#pragma push
#pragma optimization_level 4
/* Fills result with the synonyms of the first len bytes of key: 1 when there are some, 0 when there are none, 2 on a
   read error and -3 with no dictionary.
   match: built at optimization level 4 (the 16-bit length is worked out once and shared); the id is compared as an
   unsigned 64-bit value. */
int func_0059BD30(u8 *key, int len, SYNR *result) {
    char buf[0x50];
    SRCH found;
    SRCH temp;
    s32 longest;
    int status;
    int other;
    s32 count;

    if (D_0023B798 == -1) {
        return -3;
    }
    strncpy(buf, (char *)key, (s16)len);
    buf[(s16)len] = 0;
    if ((status = main_snssyn((u8 *)buf, len, &found)) == 2) {
        return 2;
    }
    strncpy(buf, (char *)key, (s16)len);
    buf[(s16)len] = 0;
    other = tmp_snssyn((u8 *)buf, len, &temp);
    if (other == 2) {
        return 2;
    }
    if (status == 0 && other == 0) {
        return 0;
    }
    result->x12 = 1;
    longest = 0;
    result->x10 = larger(found.x06, temp.x06);
    if (found.x04 > temp.x04) {
        result->x00 = found.x04;
        result->x14 = set_synref(found.ent, result->syn, 0, &longest);
        temp.off = -1;
    } else if (temp.x04 > found.x04) {
        result->x00 = temp.x04;
        result->x14 = set_synref(temp.ent, result->syn, 0, &longest);
        found.off = -1;
    } else {
        result->x00 = found.x04;
        count = set_synref(found.ent, result->syn, 0, &longest);
        result->x14 = set_synref(temp.ent, result->syn, count, &longest);
    }
    return (result->id = set_entid_tab(found.page, found.off, temp.off, longest)) != (u64)-1;
}
#pragma pop
