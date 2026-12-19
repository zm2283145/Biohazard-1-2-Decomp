#ifndef SYSSAVE_H
#define SYSSAVE_H

#include "common.h"

/* The system save (gSystemSave), as far as the demo menus and SUBMAIN's record lookups read it. File 2
   lays it out differently: only the members its code here uses are declared. */

#ifdef VERSION_F2
/* A player's records for one stage. */
typedef struct {
    u16 shots[4];           /* 0x0 */
    u16 hits[4];            /* 0x8 */
    u8 unk10[0x90 - 0x10];
} StageRecords;             /* 0x90 */

/* A player's block. Where it starts is not proven: this view starts at the first stage's records. */
typedef struct {
    StageRecords stage[0x10];   /* 0x000 */
    u32 unk900[8];          /* 0x900 */
    u32 unk920;             /* 0x920 */
    u32 unk924[4];          /* 0x924 */
    u8 unk934[0x948 - 0x934];
    u16 unk948[9];          /* 0x948 */
    u8 unk95A[0x964 - 0x95A];
} PlayerBlock;              /* 0x964 */

typedef struct {
    u8 unk0[0x10];
    u32 unk10[0x10];        /* 0x10: a bit per D_0035A080 entry */
    s32 itemBits[0x10][2];  /* 0x50: per scenario, a bit per item found (func_0034D610); 0x10 is not proven */
    u8 itemCount[0x10];     /* 0xD0: per scenario, how many items it has */
    u8 unkE0[0xE8 - 0xE0];
    PlayerBlock player[2];  /* 0xE8: 2 is not proven */
} SystemSave;
#else
/* One of a file block's 48 records. */
typedef struct {
    u16 unk0;               /* 0x00 */
    u16 unk2;               /* 0x02 */
    u32 unk4[4][2];         /* 0x04: [0]s are the record pages' four times, in frames */
    u32 unk24[4][2];        /* 0x24: [0]s are its four amounts */
    u16 count[9][4];        /* 0x44 */
    u8 unk8C[0x94 - 0x8C];
    u8 unk94;               /* 0x94: two sets of four flags */
    u8 unk95[0x98 - 0x95];
} SaveRecord;               /* 0x98 */

/* A file's block (file 0, file 1). Where it starts is not proven: this view starts at the first word
   the record pages read. */
typedef struct {
    u32 unk0;               /* 0x0000: the record page's play time, in frames */
    s32 unk4;               /* 0x0004: the record page's distance */
    SaveRecord record[0x30];    /* 0x0008 */
    u32 unk1C88[8];         /* 0x1C88 */
    u32 unk1CA8;            /* 0x1CA8 */
    u32 unk1CAC[4];         /* 0x1CAC */
    u16 unk1CBC[6];         /* 0x1CBC */
    s32 unk1CC8[1];         /* 0x1CC8: a bit per record: the record pages list it */
    u8 unk1CCC[0x1CD0 - 0x1CCC];
    u16 unk1CD0[9];         /* 0x1CD0 */
    u8 unk1CE2[0x1CE4 - 0x1CE2];
} SaveBlock;                /* 0x1CE4 */

typedef struct {
    s32 value;              /* 0x0000: the points records are bought with */
    u8 unk4[0x24 - 4];
    s32 unk24[3][10];       /* 0x0024: per D_00306645, a bit per description (decode_description_name); 3 is not proven
                               */
    u8 unk9C[0x51C - 0x9C];
    s32 itemBits[5][2];     /* 0x051C: per scenario, a bit per item found (func_0034D610) */
    u8 unk544[0x69C - 0x544];
    u8 itemCount[5];        /* 0x069C: per scenario, how many items it has */
    u8 unk6A1[0x6CC - 0x6A1];
    SaveBlock file[2];      /* 0x06CC */
    u32 unk4094[8];         /* 0x4094: a bit per document found (add_found_documents_to_save) */
    u8 unk40B4[0x40F4 - 0x40B4];
    u32 seen[3][8];         /* 0x40F4: per character, a bit per record */
    u8 unk4154[0x41B4 - 0x4154];
    u32 unk41B4;            /* 0x41B4: the record page's money */
} SystemSave;
#endif

extern SystemSave gSystemSave;

/* v held between 0 and 100. */
#define PERCENT(v) ((v) < 0 ? 0 : (v) > 100 ? 100 : (v))

#endif
