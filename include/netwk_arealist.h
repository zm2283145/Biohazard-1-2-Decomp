/* BOTH GAMES | include > netwk_arealist.h */
#ifndef NETWK_AREALIST_H
#define NETWK_AREALIST_H
/* NETWK.BIN: the room search screen's area lists. */
#include "common.h"

/* One list of the table gNetAreaList (0x14A8 bytes each, 0x20 of them; D_005FFF94 says how many are in use).
   The table's first byte (in list 0's unk0) is the first byte of the area data the server sent. */
typedef struct {
    u8 row;                         /* 0x0: the list it narrows */
    u8 lo;                          /* 0x1 */
    u8 hi;                          /* 0x2 */
} NetAreaLink;

typedef struct {
    u8 unk0[0x56];
    char name[0x41];                /* 0x56: the list's name, shown on its row */
    u8 count;                       /* 0x97: how many entries */
    u8 enabled;                     /* 0x98: the cursor can move */
    u8 unk99;
    u8 cur;                         /* 0x9A: the cursor */
    u8 lo;                          /* 0x9B: the first entry it may take */
    u8 hi;                          /* 0x9C: the last */
    u8 unk9D[0xBD - 0x9D];
    char member[0x20][0x41];        /* 0xBD: the entries' names */
    u8 linkCount[0x20];             /* 0x8DD: per cursor place, how many links */
    NetAreaLink link[0x1F][0x20];   /* 0x8FD: per cursor place, its links */
    u8 unk14AD[0x14A8 - 0x8FD - 0x1F * 0x60];
} NetAreaList;

extern NetAreaList gNetAreaList[];
extern u8 D_005FFF94[];

#endif
