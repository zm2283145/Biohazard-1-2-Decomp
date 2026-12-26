#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > syssave.h */
#ifndef SYSSAVE_H
#define SYSSAVE_H

#include "common.h"

/* The system save (gSystemSave), as far as the demo menus and SUBMAIN's record lookups read it. File 2
   lays it out differently: only the members its code here uses are declared. */

#ifdef VERSION_F2
/* A block's records for one stage; the arrays of four are by difficulty (func_0034F0B0 fills them). */
typedef struct {
    u16 plays[4];           /* 0x00: games played (one more each game) */
    u16 clears[4];          /* 0x08: games cleared (one more each clear) */
    u32 bestTime[4];        /* 0x10: the fewest frames a clear took (0: none yet) */
    u32 bestScore[4];       /* 0x20: the highest score */
    u16 clearsAs[8][4];     /* 0x30: clears by the player's character */
    u16 unk70[4];           /* 0x70: clears by a player whose unkBB4 is set */
    u8 unk78[8];
    u16 unk80[4];           /* 0x80: clears with the records' unk44 clear */
    u16 unk88[4];           /* 0x88: clears with the records' unk45 clear */
} StageRecords;             /* 0x90 */

/* A results block: func_0034F0B0 adds a finished game to block 0 (results_f2.c) or 1
   (offline_screens_f2.c). */
typedef struct {
    u32 time;               /* 0x000: frames, gGame.unkC8 added each game */
    u32 unk4;               /* 0x004: the records' first word added each game */
    StageRecords stage[0x10];   /* 0x008 */
    u32 unk908[8];          /* 0x908: the records' slot tallies added each game */
    u32 virusPercentSum;    /* 0x928: the player's virus percent added each game */
    u32 unk92C[4];          /* 0x92C */
    u16 unk93C[6];          /* 0x93C */
    s32 cleared[2];         /* 0x948: a bit per stage cleared */
    u16 gamesAs[9];         /* 0x950: games by the player's character; [8] by a player whose unkBB4 is set */
    u8 unk962[0x964 - 0x962];
} PlayerBlock;              /* 0x964 */

typedef struct {
    u32 unk0;               /* 0x00: each game's score added */
    u32 unk4;               /* 0x04: the same */
    u8 unk8[0x10 - 8];
    u32 unk10[6];           /* 0x10: a bit per D_0035A080 entry; 6 is the room up to facts, not proven */
    s32 facts[10];          /* 0x28: a bit per fact collected; 10 is the room up to itemBits, not proven */
    s32 itemBits[0x10][2];  /* 0x50: per scenario, a bit per item found (Stats_GetItemsFoundPercent); 0x10 unproven */
    u8 itemCount[0x10];     /* 0xD0: per scenario, how many items it has */
    PlayerBlock player[2];  /* 0xE0 */
    u32 fresh[5][5];        /* 0x13A8: by kind, a bit per collection entry got and not yet shown */
    u32 got[5][5];          /* 0x140C: by kind, a bit per collection entry got (unlock_collection_entry) */
} SystemSave;
#endif

/* File 1's layout. Every File 1 file reads it as SystemSave; a step File 2 compiles but never runs (title.c's
   run_character_step) reads it as SystemSaveF1. */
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
    s32 unk4;               /* 0x0004: the record page's distance; each game adds the records' first word */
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

/* A character's run of cleared scenarios (File 1's func_0034F0B0 keeps it). */
typedef struct {
    u8 costume;             /* 0x0: the costume the run began in */
    u8 target;              /* 0x1: clears the run needs, 3 to 5; 0: no run yet */
    u8 count;               /* 0x2: clears so far */
    u8 unk3;                /* 0x3: runs finished, up to 99 */
    u8 list[8];             /* 0x4: the scenarios cleared, in order */
} ClearRun;                 /* 0xC */

typedef struct {
    u32 value;              /* 0x0000: the points records are bought with; each game adds its score */
    u8 costumeBits[8];      /* 0x0004: per character, a bit per extra costume unlocked (bits 0 and 1) */
    u32 extraCharacters[4]; /* 0x000C: a bit per extra character unlocked (128 bits) */
    u8 unlockBytes[8];      /* 0x001C: unlock bytes. A new game sets [0] to 1, [7] |= 3 and [4] to how many names
                               it filled (init_new_game_state). The COLLECTION's extras set bits 1 and 4 of [3] and
                               bits 4 and 8 of [7]. The title screen reads bit 0 of [3] (the game start sub-menu's
                               second choice), bit 2 of [3] (the partner question) and bits 4 and 8 of [7] (HARD and
                               VERY HARD); gSaveUnlockFlags is [3] by its own name. */
    s32 unk24[3][10];       /* 0x0024: per D_00306645, a bit per description (decode_description_name); 3 is not proven
                               */
    char names[48][24];     /* 0x009C: a new game prints gScenarioNamesJapanese[n] into names[D_00239F58[n]]
                               (init_new_game_state);
                               24 bytes each (its stride); 48 is the room up to itemBits, not proven */
    s32 itemBits[5][2];     /* 0x051C: per scenario, a bit per item found (Stats_GetItemsFoundPercent); 0x10 unproven */
    u8 unk544[0x69C - 0x544];
    u8 itemCount[5];        /* 0x069C: per scenario, how many items it has */
    u8 unk6A1[0x6CC - 0x6A1];
    SaveBlock file[2];      /* 0x06CC */
    u32 unk4094[8];         /* 0x4094: a bit per document found (add_found_documents_to_save) */
    u8 unk40B4[0x40F4 - 0x40B4];
    u32 seen[3][8];         /* 0x40F4: per character, a bit per record */
    ClearRun runs[8];       /* 0x4154: per character */
    u32 unk41B4;            /* 0x41B4: the record page's money */
    u8 unk41B8[0x4234 - 0x41B8];
} SystemSaveF1;             /* 0x4234: what a new game clears (init_new_game_state) */
#ifndef VERSION_F2
typedef SystemSaveF1 SystemSave;
#endif

extern SystemSave gSystemSave;
#ifdef VERSION_F2
void Unlocks_CheckAll(SystemSave *save);  /* (SUBMAIN) called with the save after a game's results are added */
#endif

/* v held between 0 and 100. */
#define PERCENT(v) ((v) < 0 ? 0 : (v) > 100 ? 100 : (v))

/* v, or max when it is over: how the saved counters are capped. */
#define AT_MOST(v, max) ((v) > (max) ? (max) : (v))
/* v held between 0 and max. */
#define FROM_0_TO(v, max) ((v) < 0 ? 0 : (v) > (max) ? (max) : (v))

#endif

#else
/* BOTH GAMES | include > syssave.h */
#ifndef SYSSAVE_H
#define SYSSAVE_H

#include "common.h"

/* The system save (gSystemSave), as far as the demo menus and SUBMAIN's record lookups read it. File 2
   lays it out differently: only the members its code here uses are declared. */

#ifdef VERSION_F2
/* A block's records for one stage; the arrays of four are by difficulty (Results_AddToSystemSave fills them). */
typedef struct {
    u16 shots[4];           /* 0x00: one more each game */
    u16 hits[4];            /* 0x08: one more each game cleared */
    u32 bestTime[4];        /* 0x10: the fewest frames a clear took (0: none yet) */
    u32 bestScore[4];       /* 0x20 */
    u16 clearsAs[8][4];     /* 0x30: clears by the player's character */
    u16 unk70[4];           /* 0x70: clears by a player whose unkBB4 is set */
    u8 unk78[8];
    u16 unk80[4];           /* 0x80: clears with the records' unk44 clear */
    u16 unk88[4];           /* 0x88: clears with the records' unk45 clear */
} StageRecords;             /* 0x90 */

/* A results block: Results_AddToSystemSave adds a finished game to block 0 (results_f2.c) or 1
   (offline_screens_f2.c). */
typedef struct {
    u32 time;               /* 0x000: frames, gGame.unkC8 added each game */
    u32 unk4;               /* 0x004: the records' first word added each game */
    StageRecords stage[0x10];   /* 0x008 */
    u32 unk908[8];          /* 0x908: the records' slot tallies added each game */
    u32 unk928;             /* 0x928: the player's virus percent added each game */
    u32 unk92C[4];          /* 0x92C */
    u16 unk93C[6];          /* 0x93C */
    s32 cleared[2];         /* 0x948: a bit per stage cleared */
    u16 unk950[9];          /* 0x950: games by the player's character; [8] by a player whose unkBB4 is set */
    u8 unk962[0x964 - 0x962];
} PlayerBlock;              /* 0x964 */

typedef struct {
    u32 unk0;               /* 0x00: each game's score added */
    u32 unk4;               /* 0x04: the same */
    u8 unk8[0x10 - 8];
    u32 unk10[6];           /* 0x10: a bit per D_0035A080 entry; 6 is the room up to facts, not proven */
    s32 facts[10];          /* 0x28: a bit per fact collected; 10 is the room up to itemBits, not proven */
    s32 itemBits[0x10][2];  /* 0x50: per scenario, a bit per item found (Stats_GetItemsFoundPercent); 0x10 unproven */
    u8 itemCount[0x10];     /* 0xD0: per scenario, how many items it has */
    PlayerBlock player[2];  /* 0xE0 */
    u32 fresh[5][5];        /* 0x13A8: by kind, a bit per collection entry got and not yet shown */
    u32 got[5][5];          /* 0x140C: by kind, a bit per collection entry got (unlock_collection_entry) */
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
    s32 unk4;               /* 0x0004: the record page's distance; each game adds the records' first word */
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

/* A character's run of cleared scenarios (File 1's Results_AddToSystemSave keeps it). */
typedef struct {
    u8 costume;             /* 0x0: the costume the run began in */
    u8 target;              /* 0x1: clears the run needs, 3 to 5; 0: no run yet */
    u8 count;               /* 0x2: clears so far */
    u8 unk3;                /* 0x3: runs finished, up to 99 */
    u8 list[8];             /* 0x4: the scenarios cleared, in order */
} ClearRun;                 /* 0xC */

typedef struct {
    u32 value;              /* 0x0000: the points records are bought with; each game adds its score */
    u8 unk4[0x24 - 4];      /* 0x0004: bytes of flag bits (collection_f1.c sets bits of [0x1B] and [0x1F]); a new
                               game sets [0x18] to 1, [0x1F] |= 3 and [0x1C] to how many names it filled
                               (init_new_game_state) */
    s32 unk24[3][10];       /* 0x0024: per D_00306645, a bit per description (decode_description_name); 3 is not proven
                               */
    char names[48][24];     /* 0x009C: a new game prints D_002167B0[n] into names[D_00239F58[n]] (init_new_game_state);
                               24 bytes each (its stride); 48 is the room up to itemBits, not proven */
    s32 itemBits[5][2];     /* 0x051C: per scenario, a bit per item found (Stats_GetItemsFoundPercent); 0x10 unproven */
    u8 unk544[0x69C - 0x544];
    u8 itemCount[5];        /* 0x069C: per scenario, how many items it has */
    u8 unk6A1[0x6CC - 0x6A1];
    SaveBlock file[2];      /* 0x06CC */
    u32 unk4094[8];         /* 0x4094: a bit per document found (add_found_documents_to_save) */
    u8 unk40B4[0x40F4 - 0x40B4];
    u32 seen[3][8];         /* 0x40F4: per character, a bit per record */
    ClearRun runs[8];       /* 0x4154: per character */
    u32 unk41B4;            /* 0x41B4: the record page's money */
    u8 unk41B8[0x4234 - 0x41B8];
} SystemSave;               /* 0x4234: what a new game clears (init_new_game_state) */
#endif

extern SystemSave gSystemSave;
#ifdef VERSION_F2
void func_003512D0(SystemSave *save);  /* (SUBMAIN) called with the save after a game's results are added */
#endif

/* v held between 0 and 100. */
#define PERCENT(v) ((v) < 0 ? 0 : (v) > 100 ? 100 : (v))

/* v, or max when it is over: how the saved counters are capped. */
#define AT_MOST(v, max) ((v) > (max) ? (max) : (v))
/* v held between 0 and max. */
#define FROM_0_TO(v, max) ((v) < 0 ? 0 : (v) > (max) ? (max) : (v))

#endif

#endif
