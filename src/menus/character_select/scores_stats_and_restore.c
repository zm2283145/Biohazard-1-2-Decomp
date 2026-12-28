/* BOTH GAMES | menus > character select > scores_stats_and_restore.c */
#include "common.h"
#ifdef VERSION_F1_PAL
#include "pal_save.h"
#endif
#include "world_state.h"
#include "object.h"
#include "syssave.h"
#ifdef VERSION_F1_PAL
/* The PAL disc's save has its own, shorter layout. */
#define SystemSave PalSave
#define DESCRIPTIONS unk20
#define MONEY money
#define SINGLE_FILE 0       /* the file with the records of single play: the only one here */
#define SLOT 0
#else
#define DESCRIPTIONS unk24
#define MONEY unk41B4
#define SINGLE_FILE 1
#define SLOT slot
#endif
#include "recordlog.h"
#include "game.h"

/* SUBMAIN: lookups for the select screen, the shares the record pages show, the scores, the documents
   found, the saved game state's restore and the record log's copy. */

/* The item records (gScoreRecords; record_log.c clears them), as far as the found bits. */
typedef struct {
    u32 unk0;
    u32 total;
    u32 unk8[4];
    u32 unk18[8];
    u16 unk38[6];
    u8 unk44;
    u8 unk45;
    u8 unk46;
    u8 unk47;
    s32 found[2];
    u8 unk50[5];
    s8 unk55;
    s8 unk56;
    u8 unk57;
    u16 unk58;
} ItemRecords;

extern ItemRecords gScoreRecords;
extern u8 D_00389696[];
extern u8 D_003896A4[];             /* (inside gScoreRecords) kinds of item in the scenario */
extern u8 D_002F88B6[];
extern u8 D_00358EE8[];             /* pairs, 0xFF-terminated */
extern u32 D_0023BE14;              /* players in the game */
extern DrawObjFull gPlayers[];
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);   /* (GAME.BIN; records.c reads its result as a byte) */
void *memset(void *p, s32 c, u32 n);

/* The status bits each kind of player keeps through a save. */
#ifdef VERSION_F2
#define OWN_STATUS 0x400003
#define OTHER_STATUS 0x1400DFB
#else
#define OWN_STATUS 0x1003
#define OTHER_STATUS 0x200057FB
#endif

/* Four angles, copied as one. */
typedef struct {
    s16 v[4];
} Angles;

/* A player as the saved game state keeps it. */
typedef struct {
    Vec3 pos;           /* 0x00: to o->unk38 */
    Angles unkC;        /* 0x0C: to o->unk90-96 */
    u16 unk14;          /* to o->unk1E2; player 0's is also gOptionsRoom */
    s16 unk16;          /* to o->unk544 */
    u8 unk18;           /* to o->unkB98 */
    u8 unk19;           /* to o->unkB9B */
    u16 unk1A;          /* to o->unkBB4 */
    u8 unk1C;           /* to o->costume */
    u8 unk1D;           /* to o->unk10A8 */
    u8 unk1E;           /* to o->mode, then select_single_actor_weight_profile_candidate */
    u8 unk1F;           /* to o->unkFF1 */
    u32 unk20;          /* bits for o->unkBA0 */
    u32 unk24;          /* bits for o->unkBA4 */
    s32 unk28;          /* to o->unkBAC */
    f32 unk2C;          /* to o->unkBB0 */
    u16 unk30;          /* to o->unkBB6 */
    u16 unk32;          /* to o->unkBB8 */
    u16 unk34;          /* to o->unkBBA */
    u16 unk36;          /* to o->unkC5A */
    u16 unk38;          /* to o->unkC62 */
    u8 unk3A;           /* to o->unkC7C */
    s8 unk3B;           /* to o->unk100C */
    u8 unk3C[4];        /* to o->unkC84 */
    u8 unk40[0x20];     /* to o->unkC88 */
    u16 unk60;          /* to o+0xD14 */
    u16 unk62;          /* to o+0xD16 */
    u8 unk64[0x10];     /* to o+0xD18 */
    s32 unk74;          /* to o->unkD28 */
    s32 unk78;          /* to o->unkD2C */
    u16 unk7C;          /* to o+0xD30 */
    u8 unk7E;           /* to o->unkD32 */
    u8 unk7F;           /* to o+0xD33 */
    u8 unk80[0x20];     /* to o+0xD34 */
    u8 unkA0[0x20];     /* to o+0xD54 */
    u8 unkC0[0x40];     /* to o->unkFB0 on */
    s32 unk100;         /* to o->unk109C */
    s32 unk104;         /* to o->unk10A0 */
    s32 unk108;         /* to o->unk1034 */
} SavedPlayer;          /* 0x10C */

/* The saved copies of D_003614F0's, gEnemySets's, gRoomItems's and gRoomObjects's entries. */
typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    Vec3 pos;           /* 0x04 */
    u16 unk10;
    u16 unk12;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
#ifdef VERSION_F2
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    u16 unk24;
    u8 unk26[2];
    u32 unk28;
#endif
} SavedThing;           /* 0x20 (File 2: 0x2C) */

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    s16 unkC;
    u8 unkE;
    s8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15[3];
} SavedEnemy;           /* 0x18 */

typedef struct {
    s8 unk0;
    u8 unk1;
    u8 unk2;
    s8 unk3;
    Vec3 pos;           /* 0x04 */
    u16 unk10;
    u16 unk12;
    u32 unk14;
    s16 unk18;
    u16 unk1A;
    s8 unk1C;
    s8 unk1D;
    u16 unk1E;
} SavedItem;            /* 0x20 */

typedef struct {
    s8 unk0;
    u8 unk1;
    s8 unk2;
    s8 unk3;
    u32 unk4;
} SavedDoor;            /* 0x8 */

/* D_003614F0's entries. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    Vec3 pos;           /* 0x08 */
    u16 unk14;
    u16 unk16;
    u8 unk18[8];
    u8 unk20;
    u8 unk21;
    u16 unk22;
    u8 unk24[4];
    u32 unk28;
    u8 unk2C[0x38 - 0x2C];
    u32 unk38;
    u32 unk3C;
    u32 unk40;
    u8 unk44[0x78 - 0x44];
} ThingView;            /* 0x78 */

typedef struct {
    u8 unk0[0x10];
    u32 unk10;
    u32 unk14;
    u32 unk18;
    s16 unk1C;
    u8 unk1E[2];
    u8 unk20;
    s8 unk21;
    u8 unk22;
    u8 unk23[0x2A - 0x23];
    u8 unk2A;
    u8 unk2B[3];
    u8 unk2E;
    u8 unk2F[0x40 - 0x2F];
    u8 unk40;
    u8 unk41[4];
    u8 unk45;
    u8 unk46[0x60 - 0x46];
} EnemyView;            /* 0x60 */

typedef struct {
    s8 active;
    u8 unk1;
    u8 unk2;
    s8 unk3;
    u16 unk4;
    u16 unk6;
    Vec3 pos;           /* 0x08 */
    u16 unk14;
    u16 unk16;
    u32 flags;          /* 0x18 */
    u8 unk1C[0x24 - 0x1C];
    s16 unk24;
    u8 unk26[2];
    u16 unk28;
    u8 unk2A;
    u8 unk2B;
    s8 unk2C;
    s8 unk2D;
    u8 unk2E[0x3C - 0x2E];
} ItemView;             /* 0x3C */

typedef struct {
    s8 unk0;
    u8 unk1[2];
    u8 unk3;
#ifdef VERSION_F2
    u8 unk4[0x16 - 4];
    s8 unk16;
    s8 unk17;
    u8 unk18[0x20 - 0x18];
    u32 unk20;
    u8 unk24[0x40 - 0x24];
} DoorView;             /* File 2: 0x40 */
#else
    u8 unk4[0x18 - 4];
    s8 unk18;
    s8 unk19;
    u8 unk1A[0x24 - 0x1A];
    u32 unk24;
    u8 unk28[0x3C - 0x28];
} DoorView;             /* 0x3C */
#endif

/* The saved copies of D_0048BF00 and the three blocks after it. */
typedef struct {
    u8 unk0[0x18];
    u8 unk18[0x10];
    u8 unk28[0x10];
#ifdef VERSION_F2
    u8 unk38[0x20];
} SavedTimes;           /* 0x58 */
#else
    u8 unk38[0x10];
} SavedTimes;           /* 0x48 */
#endif

/* The saved game state (gSuspendedGame), as far as this restores it. */
typedef struct {
    u32 time;           /* 0x0000: frames played */
    u8 unk4;
    u8 unk5;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 unkB;            /* players */
    u8 unkC[0xC0];      /* 0x000C: D_0048AC10 */
    u8 unkCC[0xC0];     /* 0x00CC: D_0048ACD0 */
    u8 unk18C[0x40];    /* 0x018C: gEventFlags */
    u8 unk1CC[0x40];    /* 0x01CC: gGlobalFlags */
#ifdef VERSION_F2
    u8 unk20C[0x10];    /* 0x020C: D_0048AE10 */
    u8 unk21C;
    u8 unk21D;
    u8 unk21E;          /* 0x021E: D_0048AEA9 */
    u8 unk21F[3];
    u16 unk222;         /* 0x0222: D_0048AEAA */
    u8 unk225[0x80];    /* File 2: 0x0224: gRoomVariant */
    u8 unk2A5[0x80];    /* File 2: 0x02A4: D_0048AF30 */
    u8 unk326[0x600];   /* File 2: 0x0324: gRoomState */
    u8 unk926[0x400];   /* File 2: 0x0924: D_0048B5B0 */
    u8 unkD26[0x200];   /* File 2: 0x0D24: D_0048B9C0 */
    u8 unkF24[0x100];
    u8 unkF28[0x20];    /* File 2: 0x1024: D_0048BBC0 */
    u16 unkF48;         /* File 2: 0x1044: D_0048BDE0 */
    u8 unk1046[2];
    u8 unkF4A[0x20];    /* File 2: 0x1048: D_0048BDE2 */
    u8 unkF6A[0x10];    /* File 2: 0x1068: D_0048BE02 */
    s8 unkF7A[0x80][4];         /* File 2: 0x1078 */
    u8 unk1278[0x200];  /* 0x1278: gEventFlagOwners */
    u16 unk117A[0x80];          /* File 2: 0x1478 */
    s8 unk127A[0x80][16];       /* File 2: 0x1578 */
    u8 unk1D78[4];      /* 0x1D78: D_0049010C */
    u8 unk1D7C[8];      /* 0x1D7C: D_00491188 */
    u16 unk1D84;        /* 0x1D84: D_00491190 */
    u8 unk1D86[2];
    u8 unk167C[0x5C];           /* File 2: 0x1D88: gScoreRecords */
    SavedPlayer player[3];      /* 0x1DE4 */
    SavedThing thing[0x40];     /* 0x2108 */
    SavedEnemy enemy[0x160];    /* 0x2C08 */
    SavedItem item[0x100];      /* 0x4D08 */
    SavedDoor door[0x10];       /* 0x6D08 */
    SavedTimes match;           /* 0x6D88 */
    u8 unk6548[0x800];          /* File 2: 0x6DE0: func_006AB0C0's */
    u8 unk75E0[0x80];           /* 0x75E0: D_0035D430, then D_0035D3F0 (written here) */
#else
    u8 unk20C[0x10];    /* 0x020C: D_0048AE10 */
    u8 unk21C;          /* 0x021C: D_0048AEA4 */
    u8 unk21D;
    u8 unk21E;          /* 0x021E: D_0048AEA9 */
    u8 unk21F;
    u16 unk220;         /* 0x0220: D_0048AEAA */
    u8 unk222[3];
    u8 unk225[0x80];    /* 0x0225: gRoomVariant */
    u8 unk2A5[0x80];    /* 0x02A5: D_0048AF30 */
    u8 unk325;
    u8 unk326[0x600];   /* 0x0326: gRoomState */
    u8 unk926[0x400];   /* 0x0926: D_0048B5B0 */
    u8 unkD26[0x200];   /* 0x0D26: D_0048B9C0 */
    u8 unkF26[2];
    u8 unkF28[0x20];    /* 0x0F28: D_0048BBC0 */
    u16 unkF48;         /* 0x0F48: D_0048BDE0 */
    u8 unkF4A[0x20];    /* 0x0F4A: D_0048BDE2 */
    u8 unkF6A[0x10];    /* 0x0F6A: D_0048BE02 */
    s8 unkF7A[0x80][4];         /* 0x0F7A: per room and entry: select_single_resource_variant's n (-1: leave) */
    u16 unk117A[0x80];          /* 0x117A: per room: a bit per RoomTimers.unk0 to set */
    s8 unk127A[0x80][8];        /* 0x127A: per room: RoomTimers.unk20, in 0x100s (0 as 1, negative as 0) */
    u8 unk167A[2];
    u8 unk167C[0xE8];           /* 0x167C: gScoreRecords */
    SavedPlayer player[3];      /* 0x1764 */
    SavedThing thing[0x40];     /* 0x1A88 */
    u8 unk2288[0x78];           /* 0x2288: thing kind 0x1D's, kept whole */
    SavedEnemy enemy[0x160];    /* 0x2300 */
    SavedItem item[0x100];      /* 0x4400 */
    SavedDoor door[0x20];       /* 0x6400 */
    SavedTimes match;           /* 0x6500 */
    u8 unk6548[4];              /* 0x6548: func_006AB0C0's */
#endif
} SavedGame;

extern SavedGame gSuspendedGame;
extern u8 gRoomVariant[];
extern u8 D_0048ACD0[];
extern u8 gEventFlags[];
extern u8 gGlobalFlags[];
extern u16 D_0023BBA0;
extern u8 D_0023BB28;
extern u16 gOptionsScenario[];
extern u16 gOptionsRoom[];
extern u16 D_003065AE[];
void *memcpy(void *to, const void *from, u32 n);

extern ThingView D_003614F0[0x40];
extern EnemyView gEnemySets[];
extern ItemView gRoomItems[0x100];
extern DoorView gRoomObjects[0x20];
extern u8 D_0048AE10[];
#ifdef VERSION_F2
extern u8 D_0049010C[];
extern u8 gEventFlagOwners[];
extern u8 D_00491188[];
extern u16 D_00491190[];
#endif
extern u8 D_0048AEA4[];
extern u8 D_0048AEA5[];
extern u16 D_0048AEAA[];
extern u8 D_0048AF30[];
extern u8 gRoomState[];
extern u8 D_0048B5B0[];
extern u8 D_0048B9C0[];
extern u8 D_0048BBC0[];
extern u16 D_0048BDE0[];
extern u8 D_0048BDE2[];
extern u8 D_0048BE02[];
u8 func_00583D60(s16 id);
void select_actor_attached_resource_candidate(DrawObjFull *o, u8 v);

extern SavedRecord D_008B4C40[];
extern s32 D_0023C28C;

/* per gGame.unkBA % 4 */
#ifdef VERSION_F2
extern f32 D_00359B60[];
#else
f32 D_00359B60[4] = { 0.80000001f, 1.0f, 1.2f, 1.5f };
#endif
extern u32 D_003896A0[];            /* (inside gScoreRecords) the points scored */
extern u8 D_0048AEA9[];             /* facts collected */
/* per flags: unk44 and unk45 still clear */
#ifdef VERSION_F2
extern f32 D_00359B40[];
#else
f32 D_00359B40[4] = { 1.0f, 2.0f, 2.0f, 3.0f };
#endif
f32 flFraction(f32 x);
f32 get_play_time_factor(u8 mode, u8 k);
/* per gGame.unkBA % 4 */
#ifdef VERSION_F2
extern f32 D_00359B50[];
#else
f32 D_00359B50[4] = { 0.5f, 1.0f, 1.2f, 1.75f };
#endif
/* per how many of players 1 and 2 are down (3 alone, 4 off) */
#ifdef VERSION_F2
extern f32 D_00359B70[];
#else
f32 D_00359B70[5] = { 0.80000001f, 1.2f, 1.5f, 1.0f, 0.80000001f };
#endif
extern f32 D_00239CF0;
extern u8 D_003896A7[];             /* the time band reached */
extern u8 gFilesFromHddOption[];
extern s32 *D_00359DB0[];           /* per k: the bands' times, falling (mode 1) */
extern s32 *D_00359DD0[];           /* (the other modes) */
extern s32 *D_00359DF0[];           /* (the other modes, while gFilesFromHddOption) */
extern f32 D_00359D70[];            /* per band, mode 1 */
extern f32 D_00359D90[];
extern u8 *gOptionsWorkMemory[];            /* (Options) work buffer */
extern u8 *D_00359EF0[];            /* per document: the items that show it (0xFF ends); NULL ends */
extern u8 D_0035D370[];             /* per item: got */
/* per document: its flag in D_003896A8 */
#ifdef VERSION_F2
extern u8 D_0035A1C0[];
#else
u8 D_0035A1C0[179] = {
    0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
    0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x09, 0x0A, 0x00, 0x00, 0x0E,
    0x0C, 0x01, 0x02,
};
#endif
extern u16 D_003896A8[];

#ifdef VERSION_F2
#define STATUS_BIT 0x20
#else
#define STATUS_BIT 0x80
#endif

/* Finds the pair in D_00358EE8 whose second byte is x and returns its first byte; -1 when there is none.
   Both games. */
s32 func_0034B080(s32 x) {
    u8 *p = D_00358EE8;
    s32 v;
    s32 c;

    while ((v = p[0]) != 0xFF) {
        c = p[1];
        p += 2;
        if (c == x) {
            return v;
        }
    }
    return -1;
}

/* Finds the pair in D_00358EE8 whose first byte is x and returns its second byte; -1 when there is none.
   Both games. */
s32 func_0034B0C0(s32 x) {
    u8 *p = D_00358EE8;
    s32 v;
    s32 c;

    while ((v = p[0]) != 0xFF) {
        c = p[1];
        p += 2;
        if ((u8)v == x) {
            return (u8)c;
        }
    }
    return -1;
}

#ifndef VERSION_F2
extern s8 D_008B90A3[];
extern u32 D_00359B20[];
s32 get_session_mode_byte(void);
void func_824360(s32 a);
s32 can_show_player(DrawObjFull *p);
void func_824290(u8 state, u8 id);
s32 random_number(s32 mode);
s32 calc_scenario_score(u8 k);
s32 func_0034CAD0(u8 k);
void func_822D40(s32 t);
void func_822D60(s32 t);
f32 func_636540(void);
void copy_record_log(void);
void func_0034D9C0(void);

#pragma push
#pragma optimization_level 4
void func_0034BBC0(u8 file) {
    SystemSave *save = &gSystemSave;
#ifndef VERSION_F1_PAL
    DrawObjFull *me;
    DrawObjFull *p;
#endif
    GameState *g = &gGame;
#ifndef VERSION_F1_PAL
    s32 slot;
#endif
    SystemSave *sv = &gSystemSave;
    ItemRecords *rec = &gScoreRecords;
    SaveRecord *r;
    u16 scn;
    s32 i;
    s32 n;
    u32 *time;
#ifndef VERSION_F1_PAL
    ClearRun *run;
#endif

    gScoreRecords.unk55 = 0;
    gScoreRecords.unk56 = 0;
    gScoreRecords.unk58 = 0;
#ifndef VERSION_F1_PAL
    me = &gPlayers[gGame.playerNo];
#endif
    scn = D_002F88B6[0];
#ifdef VERSION_F1_PAL      /* no network play: one score, and no runs of cleared scenarios */
    rec->total = func_0034CAD0(scn);
#else
    if (file == 0) {
        slot = D_008B90A3[0];
    } else {
        slot = 0;
    }
    if (file == 0 && get_session_mode_byte() == 1) {
        func_824360(0);
        for (i = 0; i < D_0023BE14; i++) {
            p = &gPlayers[i];
            func_824290(can_show_player(p) & 0xFF, p->unkB98);
        }
    }
    if (file == 0 && slot == 0 && rec->unk46 != 0) {
        run = &save->runs[me->unkB98];
        run->list[run->count] = scn;
        if (rec->unk46 != 0) {
            run->count++;
            run->count = FROM_0_TO(run->count, 99);
        }
        if (run->target == 0) {
            run->costume = me->costume;
            run->count = 1;
            run->target = (random_number(1) & 0xFFFF) % 3 + 3;
        } else if (run->target <= run->count) {
            run->target = 0;
            run->count = 0;
            run->unk3++;
            run->unk3 = FROM_0_TO(run->unk3, 99);
            memset(run->list, 0, 8);
            if (get_session_mode_byte() == 1) {
                func_824360(1);
            }
        }
    }
    if (file == 0) {
        rec->total = calc_scenario_score(scn);
        if (get_session_mode_byte() == 1) {
            func_822D40(rec->total);
        }
    } else {
        rec->total = func_0034CAD0(scn);
    }
#endif
    save->file[file].unk0 += g->playFrames;
    save->file[file].unk0 = AT_MOST(save->file[file].unk0, 0x405F76F8);
    save->file[file].unk4 += rec->unk0;
    save->file[file].unk4 = AT_MOST((u32)save->file[file].unk4, 0x3B9AC99C);
    for (i = 0; i < 8; i++) {
        save->file[file].unk1C88[i] += rec->unk18[i];
        save->file[file].unk1C88[i] = AT_MOST(save->file[file].unk1C88[i], 0x405F76F8);
    }
    for (i = 0; i < 4; i++) {
        save->file[file].unk1CAC[i] += rec->unk8[i];
        save->file[file].unk1CAC[i] = AT_MOST(save->file[file].unk1CAC[i], 0x5F5E0FF);
    }
    save->file[file].unk1CA8 += (s32)func_636540();
    save->file[file].unk1CA8 = AT_MOST(save->file[file].unk1CA8, 0x3B9AC9FF);
    save->file[file].unk1CBC[0] += rec->unk38[0];
    save->file[file].unk1CBC[0] = FROM_0_TO(save->file[file].unk1CBC[0], 9999);
    save->file[file].unk1CBC[1] += rec->unk38[1];
    save->file[file].unk1CBC[1] = FROM_0_TO(save->file[file].unk1CBC[1], 9999);
    save->file[file].unk1CBC[2] += rec->unk38[2];
    save->file[file].unk1CBC[2] = FROM_0_TO(save->file[file].unk1CBC[2], 9999);
    save->file[file].unk1CBC[3] += rec->unk38[3];
    save->file[file].unk1CBC[3] = FROM_0_TO(save->file[file].unk1CBC[3], 9999);
    save->file[file].unk1CBC[4] += rec->unk38[4];
    save->file[file].unk1CBC[4] = FROM_0_TO(save->file[file].unk1CBC[4], 9999);
    save->file[file].unk1CBC[5] += rec->unk38[5];
    save->file[file].unk1CBC[5] = FROM_0_TO(save->file[file].unk1CBC[5], 9999);
    if (gPlayers[gGame.playerNo].unkBB4 != 0) {
        save->file[file].unk1CD0[8]++;
        save->file[file].unk1CD0[8] = FROM_0_TO(save->file[file].unk1CD0[8], 9999);
    } else {
        save->file[file].unk1CD0[gPlayers[gGame.playerNo].unkB98]++;
        save->file[file].unk1CD0[gPlayers[gGame.playerNo].unkB98] =
            FROM_0_TO(save->file[file].unk1CD0[gPlayers[gGame.playerNo].unkB98], 9999);
    }
    for (i = 0; i < D_0048AC10.fileCount; i++) {
        gSystemSave.DESCRIPTIONS[0][D_0048AC10.files[i] / 32] |= 1 << (D_0048AC10.files[i] % 32);
    }
    gSystemSave.itemBits[scn][0] |= rec->found[0];
    gSystemSave.itemBits[scn][1] |= rec->found[1];
    gSystemSave.itemCount[scn] = D_003896A4[0];
    gSystemSave.value += rec->total;
    gSystemSave.value = AT_MOST(gSystemSave.value, 0x3B9AC9FF);
    gSystemSave.MONEY += rec->total;
    gSystemSave.MONEY = AT_MOST(gSystemSave.MONEY, 0x3B9AC9FF);
    r = &save->file[file].record[scn];
    r->unk0++;
    r->unk0 = FROM_0_TO(r->unk0, 9999);
    if (file == SINGLE_FILE) {
        time = &sv->file[file].unk0;
        for (i = 1; i <= 4; i++) {
            if (*time >= D_00359B20[i]) {
                if (!(sv->file[file].unk1CC8[i >> 5] & (1 << (i % 32)))) {
                    rec->unk58 |= 1 << (i + 4);
                }
                sv->file[file].unk1CC8[i >> 5] |= 1 << (i % 32);
            }
        }
    }
#ifndef VERSION_F1_PAL
    if (file == 0 && get_session_mode_byte() == 1) {
        func_822D60(0);
    }
#endif
    if (rec->unk46 != 0) {
        if (file == SINGLE_FILE) {
            if (scn > 0) {
                save->file[file ^ 1].unk1CC8[scn >> 5] |= 1 << (scn % 32);
                save->file[file].unk1CC8[scn >> 5] |= 1 << (scn % 32);
            }
        } else {
            if (scn > 0) {
                save->file[file].unk1CC8[scn >> 5] |= 1 << (scn % 32);
                if (!(save->file[SINGLE_FILE].unk1CC8[scn >> 5] & (1 << (scn % 32)))) {
                    rec->unk58 |= 1 << (scn + 4);
                }
                save->file[file ^ 1].unk1CC8[scn >> 5] |= 1 << (scn % 32);
            }
        }
        if (file == SINGLE_FILE) {
            if (scn < 4) {
                n = scn + 1;
                if (!(save->file[file].unk1CC8[n >> 5] & (1 << (n % 32)))) {
                    rec->unk58 |= 1 << (scn + 5);
                }
                save->file[file].unk1CC8[n >> 5] |= 1 << (n % 32);
                if ((save->file[file].unk1CC8[0] & 0xF) == 0xF && (save->file[file ^ 1].unk1CC8[0] & 0xF) == 0xF) {
                    if (!(save->file[file].unk1CC8[0] & 0x10)) {
                        rec->unk58 |= 0x100;
                    }
                    save->file[file].unk1CC8[0] |= 0x10;
                }
            }
        }
        if (rec->unk44 == 0) {
            r->unk94 |= 1 << (gGame.difficulty % 4 + 4);
        }
        if (rec->unk45 == 0) {
            r->unk94 |= 1 << (gGame.difficulty % 4);
        }
        r->unk2++;
        r->unk2 = FROM_0_TO(r->unk2, 9999);
        if (r->unk4[gGame.difficulty % 4][SLOT] != 0) {
            if (g->playFrames < r->unk4[gGame.difficulty % 4][SLOT]) {
                r->unk4[gGame.difficulty % 4][SLOT] = g->playFrames;
                r->unk4[gGame.difficulty % 4][SLOT] = AT_MOST(r->unk4[gGame.difficulty % 4][SLOT], 0x405F76F8);
                rec->unk56 = 1;
            }
        } else {
            r->unk4[gGame.difficulty % 4][SLOT] = g->playFrames;
            r->unk4[gGame.difficulty % 4][SLOT] = AT_MOST(r->unk4[gGame.difficulty % 4][SLOT], 0x405F76F8);
            rec->unk56 = 1;
        }
#ifndef VERSION_F1_PAL
        if (file == 0 && get_session_mode_byte() == 1) {
            func_822D60(g->playFrames);
        }
#endif
        if (gPlayers[gGame.playerNo].unkBB4 != 0) {
            r->count[8][gGame.difficulty % 4]++;
            r->count[8][gGame.difficulty % 4] = FROM_0_TO(r->count[8][gGame.difficulty % 4], 9999);
        } else {
            r->count[gPlayers[gGame.playerNo].unkB98][gGame.difficulty % 4]++;
            r->count[gPlayers[gGame.playerNo].unkB98][gGame.difficulty % 4] =
                FROM_0_TO(r->count[gPlayers[gGame.playerNo].unkB98][gGame.difficulty % 4], 9999);
        }
    } else {
        rec->unk44 = rec->unk45 = 1;
    }
    if (r->unk24[gGame.difficulty % 4][SLOT] < rec->total) {
        r->unk24[gGame.difficulty % 4][SLOT] = rec->total;
        rec->unk55 = 1;
    }
    copy_record_log();
    func_0034D9C0();
}
#pragma pop

/* 0 only while D_00389696 is set, record 4 is chosen and file 1's second count for it is 1.
   File 1 only. */
s32 func_0034CA70(void) {
    if (D_00389696[0] == 0) {
        return 1;
    }
    if (D_002F88B6[0] != 4) {
        return 1;
    }
    return gSystemSave.file[1].record[D_002F88B6[0]].unk2 != 1;
}
#endif

#ifdef VERSION_F1_PAL
#define SCORE_NETWORK 0
#else
#define SCORE_NETWORK 1     /* get_play_time_factor's mode for this score */
#endif

/* The other score: calc_scenario_score's sum scaled by D_00359B50, D_00359B70, the flags, the time factor
   of k, and D_00239CF0 while gGame.unkC6 bit 0, rounded.
   File 1 only. */
s32 func_0034CAD0(u8 k) {
    ItemRecords *rec = &gScoreRecords;
    f32 share;      /* match: this declaration order. */
    f32 group;
    f32 scale;
    f32 points;
    f32 facts;
    f32 extra;
    u8 down;
    u8 flags;
    f32 time;
    f32 rate;
    f32 total;
    s32 score;

    points = D_003896A0[0];
    facts = D_0048AEA9[0] * 10;
    scale = D_00359B50[gGame.difficulty % 4];
    extra = 0.0f;
    flags = 0;
    if (D_00389696[0] != 0) {
        extra = 500.0f;
        if (D_0023BE14 == 1) {
            down = 3;
        } else {
            down = 0;
            if ((u8)Char_IsOutOfGame(&gPlayers[1], 0) == 0) {
                down++;
            }
            if ((u8)Char_IsOutOfGame(&gPlayers[2], 0) == 0) {
                down++;
            }
        }
        if (rec->unk44 == 0) {
            flags |= 1;
        }
        if (rec->unk45 == 0) {
            flags |= 2;
        }
    } else {
        down = 4;
    }
    group = D_00359B70[down];
    share = D_00359B40[flags];
    time = get_play_time_factor(SCORE_NETWORK, k);
    rate = (gGame.unkC6 & 1) ? D_00239CF0 : 1.0f;
    total = rate * (share * (time * (scale * (group * (extra + (points + facts))))));
    score = total;
    if (!(flFraction(total) < 0.5f)) {
        score++;
    }
    return score;
}

/* The scenario's score: points, 10 a fact (and 500 while D_00389696), scaled by D_00359B60, the time
   factor of k and a bonus, rounded.
   File 1 only. */
s32 calc_scenario_score(u8 k) {
    ItemRecords *rec = &gScoreRecords;
    f32 scale;     /* match: this declaration order. */
    f32 points;
    f32 facts;
    f32 extra;
    u8 flags;
    f32 time;
    f32 total;
    s32 score;

    points = D_003896A0[0];
    facts = D_0048AEA9[0] * 10;
    scale = D_00359B60[gGame.difficulty % 4];
    extra = 0.0f;
    flags = 0;
    if (D_00389696[0] != 0) {
        extra = 500.0f;
        if (rec->unk44 == 0) {
            flags |= 1;
        }
        if (rec->unk45 == 0) {
            flags |= 2;
        }
    }
    time = get_play_time_factor(0, k);
    total = D_00359B40[flags] * (time * (scale * (extra + (points + facts))));
    score = total;
    if (!(flFraction(total) < 0.5f)) {
        score++;
    }
    return score;
}

/* Each slot's share of gScoreRecords.unk18 in percent into out[1..7]; out[0] gets what is left of 100.
   Both games. */
void get_slot_share_percents(u8 *out) {
    ItemRecords *rec = &gScoreRecords;
    u32 total = 0;
    s16 i;
    s16 rest;

    memset(out, 0, 8);
    for (i = 0; i < 8; i++) {
        total += rec->unk18[i];
    }
    rest = 100;
    if (total != 0) {
        for (i = 1; i < 8; i++) {
            out[i] = rec->unk18[i] * 100 / total;
            rest -= out[i];
            if (rest < 0) {
                rest = 0;
            }
        }
    }
    out[0] = rest;
}

/* How many players are in play (none unless D_00389696 is set).
   Both games. */
s8 func_0034CF90(void) {
    u32 i;
    s8 n = 0;

    if (D_00389696[0] != 0) {
        for (i = 0; i < D_0023BE14; i++) {
            /* match: this caller masks the result to a byte; the s32 declaration alone drops the andi. */
            if ((u8)Char_IsOutOfGame(&gPlayers[i], 0) == 0) {
                n++;
            }
        }
    }
    return n;
}

#ifndef VERSION_F2
/* Save file n's ratio of its 48 records' second counts to their first ones, in percent.
   File 1 only. */
s8 func_0034D020(u8 n) {
    s8 r = 0;
    s32 a;
    s32 b;
    s32 i;

    for (b = 0, a = 0, i = 0; i < 48; i++) {
        a += gSystemSave.file[n].record[i].unk0;
        b += gSystemSave.file[n].record[i].unk2;
    }
    if (a != 0) {
        r = b * 100 / a;
    }
    return r;
}
#endif

/* Whether player p may be shown: not while Char_IsOutOfGame or status bit 0x80 (File 2: 0x20) holds, unless flag 0x20000000 is set.
   Both games. */
s32 can_show_player(DrawObjFull *p) {
    if (Char_IsOutOfGame(p, 0) != 0 || (p->status & STATUS_BIT)) {
        if (p->flags & 0x20000000) {
            return 1;
        }
        return 0;
    }
    return 1;
}

#ifndef VERSION_F2
/* The sum of file n's records' first counts.
   File 1 only. */
static inline u32 Plays(u8 n) {
    u32 plays = 0;
    s32 i;
    SystemSave *save = &gSystemSave;

    for (i = 0; i < 48; i++) {
        plays += save->file[n].record[i].unk0;
    }
    return plays;
}

/* match: Plays with a halfword counter and without the save pointer, as func_0034D120 counts.
   File 1 only. */
static inline u32 PlaysShort(u8 n) {
    u32 plays = 0;
    s16 i;

    for (i = 0; i < 48; i++) {
        plays += gSystemSave.file[n].record[i].unk0;
    }
    return plays;
}

/* File n's eight unk1C88 tallies as percentages into out[1..7]; out[0] gets what is left of 100. All
   stay 0 while the file's records have no first count.
   File 1 only. */
void func_0034D120(u8 n, u8 *out) {
    u32 total;
    s16 rest;
    s16 i;
    SystemSave *save = &gSystemSave;

    memset(out, 0, 8);
    if (PlaysShort(n) != 0) {
        total = 0;
        for (i = 0; i < 8; i++) {
            total += save->file[n].unk1C88[i];
        }
        rest = 100;
        if (total != 0) {
            for (i = 1; i < 8; i++) {
                out[i] = save->file[n].unk1C88[i] * 100 / total;
                rest -= out[i];
            }
            rest = PERCENT(rest);
        }
        out[0] = rest;
    }
}

/* File n's nine unk1CD0 counts, each in percent of the sum of its records' first counts.
   File 1 only. */
void func_0034D2B0(u8 n, u8 *out) {
    s32 plays = 0;
    s32 i;
    SystemSave *save = &gSystemSave;

    for (i = 0; i < 48; i++) {
        plays += save->file[n].record[i].unk0;
    }
    memset(out, 0, 9);
    if (plays != 0) {
        for (i = 0; i < 9; i++) {
            out[i] = save->file[n].unk1CD0[i] * 100 / plays;
            out[i] = PERCENT(out[i]);
        }
    }
}

/* File n's four unk1CAC tallies as percentages of their sum.
   File 1 only. */
void func_0034D3C0(u8 n, u8 *out) {
    u32 total = 0;
    s32 i;
    SystemSave *save = &gSystemSave;

    for (i = 0; i < 4; i++) {
        total += save->file[n].unk1CAC[i];
    }
    memset(out, 0, 4);
    if (total != 0) {
        for (i = 0; i < 4; i++) {
            out[i] = save->file[n].unk1CAC[i] * 100 / total;
            out[i] = PERCENT(out[i]);
        }
    }
}

/* File n's unk1CA8 over the sum of its records' first counts, at most 100.
   File 1 only. */
u8 func_0034D4C0(u8 n) {
    u32 plays = Plays(n);
    u8 r = 0;

    if (plays != 0) {
        r = gSystemSave.file[n].unk1CA8 / plays;
        r = PERCENT(r);
    }
    return r;
}
#endif

/* The percent of the scenario's events found (gScoreRecords.found); 100 when it has none.
   Both games. */
u8 func_0034D570(void) {
    s32 i;
    u8 n = 0;

    for (i = 0; i < 64; i++) {
        if (gScoreRecords.found[i >> 5] & (1 << (i & 0x1F))) {
            n++;
        }
    }
    if (D_003896A4[0]) {
        return n * 100 / D_003896A4[0];
    }
    return 100;
}

/* How much of scenario n's item list is found, in percent.
   Both games. */
u8 func_0034D610(u8 n) {
    u8 total = gSystemSave.itemCount[n];
    s32 i;
    u8 found;
    u8 pct;

    if (total == 0) {
        return 0;
    }
    found = 0;
    for (i = 0; i < gSystemSave.itemCount[n]; i++) {
        if (gSystemSave.itemBits[n][i >> 5] & (1 << (i & 0x1F))) {
            found++;
        }
    }
    pct = found * 100 / total;
    return PERCENT(pct);
}

#ifndef VERSION_F2
/* Whether every item of every scenario (five) is found.
   File 1 only. */
s32 are_all_items_found(void) {
    s32 i;
    s32 j;
    u16 total;
    u16 found;
    u8 n;

    found = total = 0;
    for (i = 0; i < 5; i++) {
        n = gSystemSave.itemCount[i];
        if (n == 0) {
            return 0;
        }
        total += n;
        for (j = 0; j < n; j++) {
            /* match: the word read on its own. */
            s32 w = gSystemSave.itemBits[i][j >> 5];

            if (w & (1 << (j & 0x1F))) {
                found++;
            }
        }
    }
    return found == total;
}
#endif

/* The factor of the time played (frames) for mode and k: the band is the first whose time it
   reaches.
   File 1 only. */
f32 get_play_time_factor(u8 mode, u8 k) {
    s32 *p;

    D_003896A7[0] = 0;
    if (D_00389696[0] != 0) {
        D_003896A7[0]++;
        if (mode == SCORE_NETWORK) {
            p = D_00359DB0[k];
        } else if (gFilesFromHddOption[0] != 0) {
            p = D_00359DF0[k];
        } else {
            p = D_00359DD0[k];
        }
        while (gGame.playFrames < *p) {
            p++;
            D_003896A7[0]++;
        }
    }
    return mode == SCORE_NETWORK ? D_00359D70[D_003896A7[0]] : D_00359D90[D_003896A7[0]];
}

#ifndef VERSION_F2
#ifndef VERSION_F2
typedef struct {
    u16 id;
    u16 scenario;
    u16 bit;
} FoundItemGoal;

extern u16 *D_00359E90[];
extern FoundItemGoal D_00359EC0[];
extern s32 D_00389654[];
extern u32 D_00389698[];
extern u8 gGamePlayerNo[];
extern u8 D_00477968[];
void add_found_documents_to_save(void);

/* Fills the got list (D_0035D370) at the end of a game from the system save: the descriptions seen in whole groups,
   which characters and record slots have results in each scenario, the items found, the points held and the
   character played; then adds the documents these show.
   File 1 only. */
void func_0034D9C0(void) {
    u16 scenariosAny;
    u16 scenariosC;
    u16 scenariosFull;
    u16 scenariosB;
    u16 scenariosD;
    u16 anyC;
    u16 anyD;
    u16 full;
    u16 anyB;
    s32 n;
    u16 *q;
    u8 ok;
    u8 all;
    s32 i;
    SaveRecord *r0;
#ifndef VERSION_F1_PAL
    SaveRecord *r1;
#endif
    s32 j;
    s32 w;
    u16 any;
    u16 id;
    FoundItemGoal *e;
    u16 perSlot[9];

    memset(D_0035D370, 0, 0x74);
    D_0035D370[0] = 1;
#ifdef VERSION_F1_PAL
    D_0035D370[1] = 0;
    D_0035D370[2] = 0;
#else
    D_0035D370[1] = gSystemSave.unk4[0x19];
    D_0035D370[2] = gSystemSave.unk4[0x1A];
#endif
    for (j = 0; j < 11; j++) {
        q = D_00359E90[j];
        ok = 1;
        for (; (w = *q) != 0xFFFF; q++) {
            if (!(gSystemSave.DESCRIPTIONS[0][(u16)w / 32] & (1 << (w % 32)))) {
                ok = 0;
                break;
            }
        }
        D_0035D370[3 + j] = ok;
    }
    all = 1;
    for (j = 0; j <= 12; j++) {
        ok = 1;
        for (i = 1; i <= 20; i++) {
            if (!(gSystemSave.DESCRIPTIONS[0][(i + j * 20 - 1) / 32] & (1 << ((i + j * 20 - 1) % 32)))) {
                ok = 0;
                all = 0;
                break;
            }
        }
        D_0035D370[0xE + j] = ok;
    }
    D_0035D370[0x73] = all;
    scenariosAny = scenariosC = scenariosFull = scenariosB = scenariosD = 0;
    memset(perSlot, 0, 0x10);
    n = 0;
    for (i = 0; i < 5; i++) {
        r0 = &gSystemSave.file[0].record[i];
        w = anyC = anyD = full = anyB = 0;
#ifndef VERSION_F1_PAL
        r1 = &gSystemSave.file[1].record[i];
#endif
        for (j = 0; j < 9; j++) {
#ifdef VERSION_F1_PAL
            any = r0->count[j][0] | r0->count[j][1] | r0->count[j][2] | r0->count[j][3];
#else
            any = r0->count[j][0] | r0->count[j][1] | r0->count[j][2] | r0->count[j][3] | r1->count[j][0] |
                  r1->count[j][1] | r1->count[j][2] | r1->count[j][3];
#endif
            if (any != 0 && j < 8) {
                D_0035D370[0x1B + n] = 1;
                full++;
                perSlot[j]++;
            }
            w = (u16)(w | any);
#ifdef VERSION_F1_PAL
            anyC |= r0->count[j][2];
            anyD |= r0->count[j][3];
            anyB |= r0->count[j][1];
#else
            anyC |= r0->count[j][2] | r1->count[j][2];
            anyD |= r0->count[j][3] | r1->count[j][3];
            anyB |= r0->count[j][1] | r1->count[j][1];
#endif
            if (j < 8) {
                n++;
            }
        }
        if (full >= 8) {
            scenariosFull++;
        }
        if (w) {
            D_0035D370[0x43 + i] = 1;
            scenariosAny++;
        }
        if (anyC) {
            D_0035D370[0x48 + i] = 1;
            scenariosC++;
        }
        if (anyD) {
            D_0035D370[0x4D + i] = 1;
            scenariosD++;
        }
        if (anyB) {
            scenariosB++;
        }
    }
    if (scenariosAny >= 5) {
        D_0035D370[0x52] = 1;
    }
    if (scenariosC >= 5) {
        D_0035D370[0x53] = 1;
    }
    if (scenariosB >= 5) {
        D_0035D370[0x5E] = 1;
    }
    if (scenariosD >= 5) {
        D_0035D370[0x72] = 1;
    }
    if (scenariosFull) {
        if (scenariosFull >= 5) {
            D_0035D370[0x55] = 1;
        } else {
            D_0035D370[0x54] = 1;
        }
    }
    for (i = 0; i < 8; i++) {
        if (perSlot[i] >= 3) {
            D_0035D370[0x56 + i] = 1;
        }
    }
    D_0035D370[0x60] = are_all_items_found();
    D_0035D370[0x5F] = 0;
    if ((u32)D_00389654[0] >= 3000) {
        D_0035D370[0x61] = 1;
    }
    if ((u32)D_00389654[0] >= 500) {
        D_0035D370[0x62] = 1;
    }
    for (e = D_00359EC0; (id = e->id) != 0xFFFF; e++) {
        if (gSystemSave.itemBits[e->scenario][e->bit >> 5] & (1 << (e->bit & 0x1F))) {
            D_0035D370[id] = 1;
        }
    }
    if (D_00389698[1] & 0x800) {
        D_0035D370[0x6A + D_00477968[gGamePlayerNo[0] * sizeof(DrawObjFull)]] = 1;
    }
    add_found_documents_to_save();
}
#endif

#ifdef VERSION_F1_PAL
#define FOUND found
#else
#define FOUND unk4094
#endif

/* Finds the documents the items got show, flags in D_003896A8 the ones new to the system save, and
   adds them to it.
   File 1 only. */
void add_found_documents_to_save(void) {
    u8 *q;
    s32 i = 0;
    u8 **p = D_00359EF0;
#ifdef VERSION_F1_PAL
    u32 now[8];
    u32 fresh[8];
#else
    u32 *now;
    u32 *fresh;
#endif
    u8 found;
    s32 j;

#ifdef VERSION_F1_PAL
    memset(now, 0, sizeof(now));
    memset(fresh, 0, sizeof(fresh));
#else
    now = (u32 *)gOptionsWorkMemory[0];
    fresh = (u32 *)(gOptionsWorkMemory[0] + 0x2000);
    memset(now, 0, 0x100);
    memset(fresh, 0, 0x100);
#endif
    while ((q = *p) != NULL) {
        if (gSystemSave.FOUND[i >> 5] & (1 << (i & 0x1F))) {
            p++;
            i++;
            continue;
        }
        found = 0;
        for (; *q != 0xFF; q++) {
            if (D_0035D370[*q] != 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            now[i >> 5] |= 1 << (i & 0x1F);
        }
        p++;
        i++;
    }
#ifdef VERSION_F1_PAL
    for (j = 7; j >= 0; j--) {
#else
    for (j = 0; j < 8; j++) {
#endif
#ifdef VERSION_F1_PAL
        u32 bits = now[j];

        fresh[j] = bits & (gSystemSave.FOUND[j] ^ bits);
#else
        fresh[j] = now[j] & (gSystemSave.FOUND[j] ^ now[j]);
#endif
    }
    for (i = 0; i < 256; i++) {
        if (fresh[i >> 5] & (1 << (i & 0x1F))) {
            D_003896A8[0] |= (u16)(1 << D_0035A1C0[i]);
        }
    }
#ifdef VERSION_F1_PAL
    for (i = 7; i >= 0; i--) {
#else
    for (i = 0; i < 8; i++) {
#endif
        gSystemSave.FOUND[i] |= now[i];
    }
}
#endif

/* Takes the first three players and the scene flags back from the saved game state.
   Both games. */
void restore_saved_players(void) {
    s32 i;
    DrawObjFull *o;
    SavedPlayer *p;

    gOptionsScenario[0] = gSuspendedGame.unk4;
    gGame.difficulty = gSuspendedGame.unk5;
    D_0023BBA0 = gSuspendedGame.unk6;
    D_0023BB28 = gSuspendedGame.unk8;
    gOptionsRoom[0] = gSuspendedGame.player[0].unk14;
    memcpy(gRoomVariant, gSuspendedGame.unk225, 0x80);
    D_003065AE[0] = gRoomVariant[gOptionsRoom[0]];
    gGame.playFrames = gSuspendedGame.time;
    gGame.unkC6 = gSuspendedGame.unkA;
    gGame.unkBF = gSuspendedGame.unkB;
    D_0023BE14 = (u8)gGame.unkBF;
    memcpy(&D_0048AC10, gSuspendedGame.unkC, 0xC0);
    memcpy(D_0048ACD0, gSuspendedGame.unkCC, 0xC0);
    memcpy(gEventFlags, gSuspendedGame.unk18C, 0x40);
    memcpy(gGlobalFlags, gSuspendedGame.unk1CC, 0x40);
    for (o = gPlayers, p = gSuspendedGame.player, i = 0; i < 3; i++, p++, o++) {
        if (i == 0) {
            o->isNpc = 0;
        } else {
            o->isNpc = 1;
        }
        o->room = p->unk14;
        o->character = p->unk18;
        o->costume = p->unk1C;
        o->npcModel = p->unk1A;
        if (i == 0) {
            o->status |= p->unk20 & OWN_STATUS;
        } else {
            o->status |= p->unk20 & OTHER_STATUS;
        }
        o->flags |= p->unk24 & 0x1038;
    }
}

/* Takes the rest of the saved game state back: the flags, the room's things, enemies, items, doors
   and the three players' unk3A.
   Both games. */
void restore_saved_world(void) {
    ItemView *it;       /* match: this declaration order. */
    s32 i;
    EnemyView *e;
    ThingView *t;
    SavedEnemy *se;
    SavedThing *st;
    DoorView *d;
    SavedItem *si;
    SavedDoor *sd;

    memcpy(&D_0048AC10, gSuspendedGame.unkC, 0xC0);
    memcpy(D_0048ACD0, gSuspendedGame.unkCC, 0xC0);
    memcpy(gEventFlags, gSuspendedGame.unk18C, 0x40);
    memcpy(gGlobalFlags, gSuspendedGame.unk1CC, 0x40);
    memcpy(D_0048AE10, gSuspendedGame.unk20C, 0x10);
#ifdef VERSION_F2
    D_0048AEA9[0] = gSuspendedGame.unk21E;
    D_0048AEAA[0] = gSuspendedGame.unk222;
#else
    D_0048AEA4[0] = gSuspendedGame.unk21C;
    D_0048AEA5[0] = gSuspendedGame.unk21D;
    D_0048AEA9[0] = gSuspendedGame.unk21E;
    D_0048AEAA[0] = gSuspendedGame.unk220;
#endif
    memcpy(D_0048AF30, gSuspendedGame.unk2A5, 0x80);
    memcpy(gRoomState, gSuspendedGame.unk326, 0x600);
    memcpy(D_0048B5B0, gSuspendedGame.unk926, 0x400);
    memcpy(D_0048B9C0, gSuspendedGame.unkD26, 0x200);
#ifdef VERSION_F2
    memcpy(D_0048BBC0, gSuspendedGame.unkF28, 0x20);
    memcpy(gEventFlagOwners, gSuspendedGame.unk1278, 0x200);
#else
#ifdef VERSION_F1_PAL
    memcpy(D_0048BBC0, gSuspendedGame.unkF28, 0x20);
#else
    memcpy(D_0048BBC0, gSuspendedGame.unkF28, 0x40);
#endif
#endif
    D_0048BDE0[0] = gSuspendedGame.unkF48;
    memcpy(D_0048BDE2, gSuspendedGame.unkF4A, 0x20);
    memcpy(D_0048BE02, gSuspendedGame.unkF6A, 0x10);
#ifdef VERSION_F2
    memcpy(D_0049010C, gSuspendedGame.unk1D78, 4);
    memcpy(D_00491188, gSuspendedGame.unk1D7C, 8);
    D_00491190[0] = gSuspendedGame.unk1D84;
#endif
    for (t = D_003614F0, st = gSuspendedGame.thing, i = 0; i < 64; i++, t++, st++) {
        if (t->unk0 != 0) {
#ifndef VERSION_F2
            if (gOptionsScenario[0] == 1 && t->unk4 == 0x1D) {
                memcpy(t, gSuspendedGame.unk2288, 0x78);
                continue;
            }
#endif
            t->unk4 = st->unk0;
            t->unk7 = st->unk2;
            t->unk1 = st->unk3;
            t->pos = st->pos;
            t->unk14 = st->unk10;
            t->unk22 = st->unk12;
            t->unk38 = st->unk14;
            t->unk3C = st->unk18;
            t->unk40 = st->unk1C;
#ifdef VERSION_F2
            t->unk0 = st->unk20;
            t->unk3 = st->unk21;
            t->unk20 = st->unk22;
            t->unk6 = st->unk23;
            t->unk16 = st->unk24;
            t->unk28 = st->unk28;
#endif
        }
    }
    for (e = gEnemySets, se = gSuspendedGame.enemy, i = 0; i < gGame.enemySetCount; i++, se++, e++) {
        e->unk10 = se->unk0;
        e->unk14 = se->unk4;
        e->unk18 = se->unk8;
        e->unk1C = se->unkC;
        e->unk20 = se->unkE;
        e->unk21 = se->unkF;
        e->unk22 = se->unk10;
        e->unk2A = se->unk11;
        e->unk2E = se->unk12;
        e->unk40 = se->unk13;
        e->unk45 = se->unk14;
    }
    for (it = gRoomItems, si = gSuspendedGame.item, i = 0; i < 256; i++, it++, si++) {
        it->active = si->unk0;
        it->unk1 = si->unk1;
        it->unk2 = si->unk2;
        it->unk3 = si->unk3;
        it->pos = si->pos;
        it->unk4 = si->unk10;
        it->unk6 = si->unk12;
        it->unk2B = func_00583D60(it->unk6);
        it->flags = (it->flags & 0xDFD5F3FE) | (si->unk14 & 0x202A0C01);
        it->unk24 = si->unk18;
        it->unk28 = si->unk1A;
        it->unk2C = si->unk1C;
        it->unk2D = si->unk1D;
        if (it->unk3 == 0) {
            it->unk14 = 0;
            it->unk16 = si->unk1E;
        }
    }
    for (i = 0; i < 3; i++) {
        select_actor_attached_resource_candidate(&gPlayers[i], gSuspendedGame.player[i].unk3A);
    }
#ifdef VERSION_F2
    for (d = gRoomObjects, sd = gSuspendedGame.door, i = 0; i < 16; i++, sd++, d++) {
        d->unk0 = sd->unk0;
        d->unk3 = sd->unk1;
        d->unk16 = sd->unk2;
        d->unk17 = sd->unk3;
        d->unk20 = (d->unk20 & ~0x407D) | (sd->unk4 & 0x407D);
    }
#else
    for (d = gRoomObjects, sd = gSuspendedGame.door, i = 0; i < 32; i++, sd++, d++) {
        d->unk0 = sd->unk0;
        d->unk3 = sd->unk1;
        d->unk18 = sd->unk2;
        d->unk19 = sd->unk3;
        d->unk24 = (d->unk24 & ~0x403D) | (sd->unk4 & 0x403D);
    }
#endif
}

#ifdef VERSION_F2
#define ROOM_WAITS 16
#define LATE(x) ((x) + 4)       /* File 2's fields past unkD00 sit 4 higher */
extern u8 D_0035D3F0[];
extern u8 D_0035D430[];
#else
#define ROOM_WAITS 8
#ifdef VERSION_F1_PAL
#define LATE(x) ((x) + 0x10)    /* PAL File 1's sit 0x10 higher */
#else
#define LATE(x) (x)
#endif
#endif

/* Per room (0x80 of them) in GAME.BIN's room data, 0x2F00 in. */
typedef struct {
    s16 unk0[16];
    s16 unk20[ROOM_WAITS];
} RoomTimers;           /* 0x30 (File 2: 0x40) */

typedef struct {
    u8 unk0[0x2F00];
    RoomTimers room[0x80];      /* 0x2F00 */
} RoomTimersView;

extern RoomTimersView D_00470090;
extern u8 D_0048BF00[];
extern u8 D_0048BF18[];
extern u8 D_0048BF28[];
extern u8 gScriptCounters[];
s32 Char_GetHeldWeaponKind(DrawObjFull *o);
void select_single_actor_weight_profile_candidate(DrawObjFull *o, s32 mode);
void select_single_resource_variant(s32 room, s32 entry, s32 n);  /* SINGLE.BIN */
void copy_entire_room_entity_registry_state(void *saved, s32 a);
void func_006AB0C0(void *saved);

/* Takes the records, the first three players, D_0048BF00's blocks and the rooms' entry states and timers
   back from the saved game state. File 2 also takes D_0035D430 from it, and puts D_0035D3F0 into it.
   Both games. */
#pragma push
#pragma optimization_level 4
/* match: level 4; at the file's level the saved-state address is formed anew in each loop */
void func_0034F050(void) {
    SavedTimes *m;
    s32 i;
    DrawObjFull *o;
    SavedPlayer *p;
    s32 j;
    SavedGame *g;
#ifdef VERSION_F2
    u8 *last;
#endif

    memcpy(&gScoreRecords, gSuspendedGame.unk167C, sizeof(gSuspendedGame.unk167C));
    for (o = gPlayers, p = gSuspendedGame.player, i = 0; i < 3; i++, p++, o++) {
        *(Vec3 *)o->pos = p->pos;
        *(Angles *)&o->unk90 = p->unkC;
        o->room = p->unk14;
        o->hp = p->unk16;
        o->condition = p->unk19;
        o->virus = p->unk28;
        o->critChance = p->unk2C;
        o->virusHold1 = p->unk30;
        o->virusHold2 = p->unk32;
        o->virusHold3 = p->unk34;
        o->poisonTime = p->unk36;
#ifndef VERSION_F2
        o->turnTime = p->unk38;
#endif
        o->handItem = p->unk3A;
        o->weaponKind = Char_GetHeldWeaponKind(o);
        memcpy(o->items, p->unk3C, 4);
        memcpy(o->extraItems, p->unk40, 0x20);
        FIELD(o, u16, LATE(0xD14)) = p->unk60;
        FIELD(o, u16, LATE(0xD16)) = p->unk62;
        memcpy((u8 *)o + LATE(0xD18), p->unk64, 0x10);
        o->unkD28 = p->unk74;
        o->unkD2C = p->unk78;
        FIELD(o, u16, LATE(0xD30)) = p->unk7C;
        o->fired = p->unk7E;
        FIELD(o, u8, LATE(0xD33)) = p->unk7F;
        memcpy((u8 *)o + LATE(0xD34), p->unk80, 0x20);
        memcpy((u8 *)o + LATE(0xD54), p->unkA0, 0x20);
        memcpy(o->unkFB0, p->unkC0, 0x40);
        o->waitPlace = p->unk3B;
        o->unk10A8 = p->unk1D;
        o->mode = p->unk1E;
        select_single_actor_weight_profile_candidate(o, (u8)o->mode);
        o->unkFF1 = p->unk1F;
#ifdef VERSION_F2   /* File 2 puts these two 4 bytes further on */
        o->unk10A0 = p->unk100;
        o->f2_unk_10C8 = p->unk104;
#else
        o->unk109C = p->unk100;
        o->unk10A0 = p->unk104;
#endif
        o->unk1034 = p->unk108;
    }
    m = &gSuspendedGame.match;
    memcpy(D_0048BF00, m->unk0, 0x18);
    memcpy(D_0048BF18, m->unk18, 0x10);
    memcpy(D_0048BF28, m->unk28, 0x10);
    memcpy(gScriptCounters, m->unk38, sizeof(m->unk38));
    copy_entire_room_entity_registry_state(&gSuspendedGame.enemy[256], 1);
    func_006AB0C0(gSuspendedGame.unk6548);
    g = &gSuspendedGame;
    for (i = 0; i < 128; i++) {
        for (j = 0; j < 4; j++) {
            if (g->unkF7A[i][j] != -1) {
                select_single_resource_variant(i, j, g->unkF7A[i][j]);
            }
        }
    }
    for (i = 0; i < 128; i++) {
#ifndef VERSION_F2_PAL
        u16 *bits = &g->unk117A[i];      /* match: indexed in the loop, the address isn't kept */
#endif

        for (j = 0; j < 16; j++) {
#ifdef VERSION_F2_PAL
            if (g->unk117A[i] & (1 << j)) {
#else
            if (*bits & (1 << j)) {
#endif
                D_00470090.room[i].unk0[j] = 500;
            }
        }
        for (j = 0; j < ROOM_WAITS; j++) {
            if (g->unk127A[i][j] < 0) {
                D_00470090.room[i].unk20[j] = 0;
            } else if (g->unk127A[i][j] == 0) {
                D_00470090.room[i].unk20[j] = 1;
            } else {
                D_00470090.room[i].unk20[j] = (s16)g->unk127A[i][j] << 8;
            }
        }
    }
#ifdef VERSION_F2
    last = gSuspendedGame.unk75E0;
    memcpy(D_0035D430, last, 0x40);
    memcpy(last + 0x40, D_0035D3F0, 0x40);
#endif
}
#pragma pop

s32 get_single_resource_variant_or_minus_one(s32 room, s32 entry);     /* SINGLE.BIN */
void func_006AB010(void *saved);

/* Puts the whole game state into gSuspendedGame: the flags, the rooms' entry states and timers, the records, the
   first three players, the room's things, the enemies, the items, the doors and D_0048BF00's blocks.
   Both games. */
void capture_game_state(void) {
    s32 i;
    s32 j;
    SavedGame *g;
    DrawObjFull *o;
    SavedPlayer *p;
    ThingView *t;
    SavedThing *st;
    EnemyView *e;
    SavedEnemy *se;
    ItemView *it;
    SavedItem *si;
    DoorView *d;
    SavedDoor *sd;
    SavedTimes *m;
#ifdef VERSION_F2
    u8 *last;
#endif

    memset(&gSuspendedGame, 0, VER(0x7000, 0x7800));
    g = &gSuspendedGame;
    gSuspendedGame.unk4 = gOptionsScenario[0];
    gSuspendedGame.unk5 = gGame.difficulty;
    gSuspendedGame.unk6 = D_0023BBA0;
    gSuspendedGame.unk8 = D_0023BB28;
    gSuspendedGame.time = gGame.playFrames;
    gSuspendedGame.unkA = gGame.unkC6;
    gSuspendedGame.unkB = *(u8 *)&gGame.unkBF;      /* match: read unsigned */
    memcpy(gSuspendedGame.unkC, &D_0048AC10, 0xC0);
    memcpy(gSuspendedGame.unkCC, D_0048ACD0, 0xC0);
    memcpy(gSuspendedGame.unk18C, gEventFlags, 0x40);
    memcpy(gSuspendedGame.unk1CC, gGlobalFlags, 0x40);
    memcpy(gSuspendedGame.unk20C, D_0048AE10, 0x10);
    gSuspendedGame.unk21C = D_0048AEA4[0];
    gSuspendedGame.unk21D = D_0048AEA5[0];
    gSuspendedGame.unk21E = D_0048AEA9[0];
#ifdef VERSION_F2
    gSuspendedGame.unk222 = D_0048AEAA[0];
#else
    gSuspendedGame.unk220 = D_0048AEAA[0];
#endif
    memcpy(gSuspendedGame.unk225, gRoomVariant, 0x80);
    memcpy(gSuspendedGame.unk2A5, D_0048AF30, 0x80);
    memcpy(gSuspendedGame.unk326, gRoomState, 0x600);
    memcpy(gSuspendedGame.unk926, D_0048B5B0, 0x400);
    memcpy(gSuspendedGame.unkD26, D_0048B9C0, 0x200);
    memcpy(gSuspendedGame.unkF28, D_0048BBC0, 0x20);
#ifdef VERSION_F2
    memcpy(gSuspendedGame.unk1278, gEventFlagOwners, 0x200);
#endif
    gSuspendedGame.unkF48 = D_0048BDE0[0];
    memcpy(gSuspendedGame.unkF4A, D_0048BDE2, 0x20);
    memcpy(gSuspendedGame.unkF6A, D_0048BE02, 0x10);
#ifdef VERSION_F2
    memcpy(gSuspendedGame.unk1D78, D_0049010C, 4);
    memcpy(gSuspendedGame.unk1D7C, D_00491188, 8);
    gSuspendedGame.unk1D84 = D_00491190[0];
#endif
    for (i = 0; i < 128; i++) {
        for (j = 0; j < 4; j++) {
            s32 n = get_single_resource_variant_or_minus_one(i, j);

            if (n == -1) {
                g->unkF7A[i][j] = -1;
            } else {
                g->unkF7A[i][j] = n;
            }
        }
    }
    for (i = 0; i < 128; i++) {
        for (j = 0; j < 16; j++) {
            if (D_00470090.room[i].unk0[j] <= 500) {
                /* match: the bit word's address goes through a number, so it is worked out once per room, after
                   the room's timers' address */
#ifdef VERSION_F2_PAL
                g->unk117A[i] |= (u16)(1 << j);
#else
                *(u16 *)(u32)&g->unk117A[i] |= (u16)(1 << j);
#endif
            }
        }
        for (j = 0; j < ROOM_WAITS; j++) {
            s16 wait = D_00470090.room[i].unk20[j];

            if (wait == 0) {
                g->unk127A[i][j] = -1;
            } else {
                g->unk127A[i][j] = wait >> 8;
            }
        }
    }
    memcpy(gSuspendedGame.unk167C, &gScoreRecords, sizeof(gSuspendedGame.unk167C));
#ifdef VERSION_F2_PAL
    for (o = gPlayers, p = gSuspendedGame.player, i = 0; i < 3; i++, p++, o++) {
#else
    o = gPlayers;
    p = gSuspendedGame.player;
    i = 0;
    goto next;
again:
#endif
        p->pos = *(Vec3 *)o->pos;
        p->unkC = *(Angles *)&o->unk90;
        p->unk14 = o->room;
        p->unk16 = o->hp;
        p->unk18 = o->character;
        p->unk19 = o->condition;
        p->unk1C = o->costume;
        p->unk1A = o->npcModel;
        if (i == 0) {
            p->unk20 = o->status & OWN_STATUS;
        } else {
            p->unk20 = o->status & OTHER_STATUS;
        }
        p->unk24 = o->flags & 0x1038;
        p->unk28 = o->virus;
        p->unk2C = o->critChance;
        p->unk30 = o->virusHold1;
        p->unk32 = o->virusHold2;
        p->unk34 = o->virusHold3;
        p->unk36 = o->poisonTime;
#ifndef VERSION_F2
        p->unk38 = o->turnTime;
#endif
        p->unk3A = o->handItem;
        memcpy(p->unk3C, o->items, 4);
        memcpy(p->unk40, o->extraItems, 0x20);
        p->unk60 = FIELD(o, u16, LATE(0xD14));
        p->unk62 = FIELD(o, u16, LATE(0xD16));
        memcpy(p->unk64, (u8 *)o + LATE(0xD18), 0x10);
        p->unk74 = o->unkD28;
        p->unk78 = o->unkD2C;
        p->unk7C = FIELD(o, u16, LATE(0xD30));
        p->unk7E = o->fired;
        p->unk7F = FIELD(o, u8, LATE(0xD33));
        memcpy(p->unk80, (u8 *)o + LATE(0xD34), 0x20);
        memcpy(p->unkA0, (u8 *)o + LATE(0xD54), 0x20);
        memcpy(p->unkC0, o->unkFB0, 0x40);
        p->unk3B = o->waitPlace;
        p->unk1D = *(u8 *)&o->unk10A8;           /* (read unsigned) */
        p->unk1E = *(u8 *)&o->mode;
        p->unk1F = o->unkFF1;
#ifdef VERSION_F2   /* File 2 puts these two 4 bytes further on */
        p->unk100 = o->unk10A0;
        p->unk104 = o->f2_unk_10C8;
#else
        p->unk100 = o->unk109C;
        p->unk104 = o->unk10A0;
#endif
        p->unk108 = o->unk1034;
#ifdef VERSION_F2_PAL
    }
#else
    i++;
    p++;
    o++;
next:
    if (i < 3) {
        goto again;
    }
#endif
    for (t = D_003614F0, st = gSuspendedGame.thing, i = 0; i < 64; i++, t++, st++) {
        if (t->unk0 != 0) {
            st->unk0 = t->unk4;
            st->unk2 = t->unk7;
            st->unk3 = t->unk1;
            st->pos = t->pos;
            st->unk10 = t->unk14;
            st->unk12 = t->unk22;
            st->unk14 = t->unk38;
            st->unk18 = t->unk3C;
            st->unk1C = t->unk40;
#ifdef VERSION_F2
            st->unk20 = t->unk0;
            st->unk21 = t->unk3;
            st->unk22 = t->unk20;
            st->unk23 = t->unk6;
            st->unk24 = t->unk16;
            st->unk28 = t->unk28;
#else
            if (gOptionsScenario[0] == 1 && t->unk4 == 0x1D) {
                memcpy(gSuspendedGame.unk2288, t, 0x78);
            }
#endif
        }
    }
    for (e = gEnemySets, se = gSuspendedGame.enemy, i = 0; i < gGame.enemySetCount; i++, se++, e++) {
        se->unk0 = e->unk10;
        se->unk4 = e->unk14;
        se->unk8 = e->unk18;
        se->unkC = e->unk1C;
        se->unkE = e->unk20;
        se->unkF = e->unk21;
        se->unk10 = e->unk22;
        se->unk11 = e->unk2A;
        se->unk12 = e->unk2E;
        se->unk13 = e->unk40;
        se->unk14 = e->unk45 & 7;
    }
    copy_entire_room_entity_registry_state(&gSuspendedGame.enemy[256], 0);
    for (it = gRoomItems, si = gSuspendedGame.item, i = 0; i < 256; i++, it++, si++) {
        si->unk0 = it->active;
        si->unk1 = it->unk1;
        si->unk2 = it->unk2;
        si->unk3 = it->unk3;
        si->pos = it->pos;
        si->unk10 = it->unk4;
        si->unk12 = it->unk6;
        si->unk14 = it->flags & 0x202A0C01;
        si->unk18 = it->unk24;
        si->unk1A = it->unk28;
        si->unk1C = it->unk2C;
        si->unk1D = it->unk2D;
        si->unk1E = it->unk16;
    }
#ifdef VERSION_F2
    for (d = gRoomObjects, sd = gSuspendedGame.door, i = 0; i < 16; i++, sd++, d++) {
        sd->unk0 = d->unk0;
        sd->unk1 = d->unk3;
        sd->unk2 = d->unk16;
        sd->unk3 = d->unk17;
        sd->unk4 = d->unk20 & 0x407D;
    }
#else
    for (d = gRoomObjects, sd = gSuspendedGame.door, i = 0; i < 32; i++, sd++, d++) {
        sd->unk0 = d->unk0;
        sd->unk1 = d->unk3;
        sd->unk2 = d->unk18;
        sd->unk3 = d->unk19;
        sd->unk4 = d->unk24 & 0x403D;
    }
#endif
    m = &gSuspendedGame.match;
    memcpy(m->unk0, D_0048BF00, 0x18);
    memcpy(m->unk18, D_0048BF18, 0x10);
    memcpy(m->unk28, D_0048BF28, 0x10);
    memcpy(m->unk38, gScriptCounters, sizeof(m->unk38));
    func_006AB010(gSuspendedGame.unk6548);
#ifdef VERSION_F2
    last = gSuspendedGame.unk75E0;
    memcpy(last, D_0035D430, 0x40);
    memcpy(last + 0x40, D_0035D3F0, 0x40);
#endif
}

/* Copies the record log into D_008B4C40 (D_0023C28C entries); of its entries with id 0x26 only the
   last, put at the end.
   File 1 only. */
void copy_record_log(void) {
    RecordNode *n;
    RecordNode *last;
    SavedRecord *s = D_008B4C40;
    u8 found;

    memset(s, 0, 0x800);
    D_0023C28C = 0;
    found = 0;
    if (gRecordFreeCount != 0x80) {
        n = gRecordFirst;
        while (n != NULL) {
            if (n->id == 0x26) {
                last = n;
                n = n->next;
                found = 1;
            } else {
                SaveRecordNode(s, n);
                s++;
                n = n->next;
                D_0023C28C++;
            }
        }
        if (found) {
            SaveRecordNode(s, last);
            D_0023C28C++;
        }
    }
}

#ifndef VERSION_F2
extern u8 D_00350034[];
extern u8 D_00359E08[];
extern u8 D_00359E18[];
extern u8 D_00359E28[];
extern u8 D_00359E38[];
extern u8 D_00359E48[];
extern u8 D_00359E58[];
extern u8 D_00359E68[];
extern u8 D_00359E78[];
extern u8 D_00460045[];
extern u8 D_00480047[];
extern u8 D_00510050[];
extern u8 D_00530052[];
#endif

#ifdef VERSION_F2
u8 D_00358EE8[32] = {
    0, 0x14, 1, 0x28, 2, 0xA, 3, 0x1A, 4, 0xF, 5, 6, 6, 0x1D, 7, 0x1E, 8, 0x1B, 9, 0x15, 0xA, 0x16, 0xB,
    0x17, 0xF, 0, 0xFF, 0xFF, 0, 0, 0, 0,
};
#else
u8 D_00358EE8[12] = {
    0, 1, 1, 0x23, 2, 0x1C, 3, 2, 4, 0x29, 0xFF, 0xFF,
};

u32 D_00359B20[8] = {
    0x00000000U, 0x0001A5E0U, 0x00069780U, 0x00107AC0U, 0x002932E0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359B90[8] = {
    0x00013C68U, 0x0000D2F0U, 0x00008CA0U, 0x00006978U, 0x00004650U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359BB0[8] = {
    0x000182B8U, 0x00011940U, 0x0000D2F0U, 0x0000AFC8U, 0x00008CA0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359BD0[8] = {
    0x00015F90U, 0x0000F618U, 0x0000AFC8U, 0x00006978U, 0x00004650U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359BF0[8] = {
    0x00029BF8U, 0x0001EC30U, 0x00013C68U, 0x0000AFC8U, 0x00003F48U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359C10[8] = {
    0x00034BC0U, 0x000278D0U, 0x0001C908U, 0x00013C68U, 0x0000C4E0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359C30[8] = {
    0x00015F90U, 0x00010B30U, 0x0000BDD8U, 0x00008CA0U, 0x00005B68U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359C50[8] = {
    0x0001DE20U, 0x00014A78U, 0x0000E808U, 0x0000AFC8U, 0x00007E90U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359C70[8] = {
    0x00015F90U, 0x00010B30U, 0x0000BDD8U, 0x00007E90U, 0x00004D58U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359C90[8] = {
    0x000278D0U, 0x0001BAF8U, 0x00012750U, 0x00008CA0U, 0x00004D58U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359CB0[8] = {
    0x00030570U, 0x00023280U, 0x0001A5E0U, 0x00011940U, 0x0000C4E0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359CD0[8] = {
    0x00014370U, 0x0000EF10U, 0x0000A1B8U, 0x00007788U, 0x00004D58U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359CF0[8] = {
    0x000197D0U, 0x00011940U, 0x0000CBE8U, 0x00009AB0U, 0x00007080U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359D10[8] = {
    0x00014370U, 0x0000EF10U, 0x0000A1B8U, 0x00007080U, 0x00003F48U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359D30[8] = {
    0x00020F58U, 0x00016DA0U, 0x0000F618U, 0x00007788U, 0x00003F48U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00359D50[8] = {
    0x000278D0U, 0x0001EC30U, 0x00015F90U, 0x0000F618U, 0x0000AFC8U, 0x00000000U, 0x00000000U, 0x00000000U,
};

f32 D_00359D70[8] = {
    1.0f, 1.5f, 1.7f, 1.8f, 2.0f, 2.2f, 2.5f, 0.0f,
};

f32 D_00359D90[8] = {
    1.6f, 2.0f, 2.5f, 3.0f, 4.5f, 7.5f, 10.0f, 0.0f,
};

s32 *D_00359DB0[8] = {
    (s32 *)D_00359B90, (s32 *)D_00359BB0, (s32 *)D_00359BD0, (s32 *)D_00359BF0, (s32 *)D_00359C10, NULL, NULL, NULL,
};

s32 *D_00359DD0[8] = {
    (s32 *)D_00359C30, (s32 *)D_00359C50, (s32 *)D_00359C70, (s32 *)D_00359C90, (s32 *)D_00359CB0, NULL, NULL, NULL,
};

s32 *D_00359DF0[40] = {
    (s32 *)D_00359CD0, (s32 *)D_00359CF0, (s32 *)D_00359D10, (s32 *)D_00359D30, (s32 *)D_00359D50, NULL,
    (s32 *)0x80007, (s32 *)0xa0009, (s32 *)0xc000b, (s32 *)0xffff, (s32 *)0x190018, (s32 *)0x1b001a, (s32 *)0xffff,
    NULL, (s32 *)0x330032, (s32 *)D_00350034, (s32 *)0xffff0036, NULL, (s32 *)D_00460045, (s32 *)D_00480047,
    (s32 *)0xffff0049, NULL, (s32 *)D_00510050, (s32 *)D_00530052, (s32 *)0xffff0054, NULL, (s32 *)0x680067,
    (s32 *)0x6a0069, (s32 *)0xffff, NULL, (s32 *)0x940093, (s32 *)0x970095, (s32 *)0xffff, NULL, (s32 *)0x990098,
    (s32 *)0x9b009a, (s32 *)0x9d009c, (s32 *)0xffff, NULL, NULL,
};

u16 *D_00359E90[12] = {
    (u16 *)D_00359E08, (u16 *)D_00359E18, (u16 *)D_00359E28, (u16 *)D_00359E38, (u16 *)D_00359E48, (u16 *)D_00359E58,
    (u16 *)0x23a150, (u16 *)D_00359E68, (u16 *)0x23a158, (u16 *)0x23a160, (u16 *)D_00359E78, NULL,
};

FoundItemGoal D_00359EC0[8] = {
    { 99, 3, 5 },
    { 100, 3, 6 },
    { 101, 4, 10 },
    { 102, 4, 38 },
    { 103, 4, 39 },
    { 104, 4, 40 },
    { 105, 4, 41 },
    { 0xFFFF, 0xFFFF, 0xFFFF },
};

u8 *D_00359EF0[180] = {
    (u8 *)0x23a168, (u8 *)0x23a16c, (u8 *)0x23a170, (u8 *)0x23a174, (u8 *)0x23a178, (u8 *)0x23a17c, (u8 *)0x23a180,
    (u8 *)0x23a184, (u8 *)0x23a188, (u8 *)0x23a18c, (u8 *)0x23a190, (u8 *)0x23a194, (u8 *)0x23a198, (u8 *)0x23a19c,
    (u8 *)0x23a1a0, (u8 *)0x23a1a4, (u8 *)0x23a1a8, (u8 *)0x23a1ac, (u8 *)0x23a1b0, (u8 *)0x23a1b4, (u8 *)0x23a1b8,
    (u8 *)0x23a1bc, (u8 *)0x23a1c0, (u8 *)0x23a1c4, (u8 *)0x23a1c8, (u8 *)0x23a1cc, (u8 *)0x23a1d0, (u8 *)0x23a1d4,
    (u8 *)0x23a1d8, (u8 *)0x23a1dc, (u8 *)0x23a1e0, (u8 *)0x23a1e4, (u8 *)0x23a1e8, (u8 *)0x23a1ec, (u8 *)0x23a1f0,
    (u8 *)0x23a1f4, (u8 *)0x23a1f8, (u8 *)0x23a1fc, (u8 *)0x23a200, (u8 *)0x23a204, (u8 *)0x23a208, (u8 *)0x23a20c,
    (u8 *)0x23a210, (u8 *)0x23a214, (u8 *)0x23a218, (u8 *)0x23a21c, (u8 *)0x23a220, (u8 *)0x23a224, (u8 *)0x23a228,
    (u8 *)0x23a22c, (u8 *)0x23a230, (u8 *)0x23a234, (u8 *)0x23a238, (u8 *)0x23a23c, (u8 *)0x23a240, (u8 *)0x23a244,
    (u8 *)0x23a248, (u8 *)0x23a24c, (u8 *)0x23a250, (u8 *)0x23a254, (u8 *)0x23a258, (u8 *)0x23a25c, (u8 *)0x23a260,
    (u8 *)0x23a264, (u8 *)0x23a268, (u8 *)0x23a26c, (u8 *)0x23a270, (u8 *)0x23a274, (u8 *)0x23a278, (u8 *)0x23a27c,
    (u8 *)0x23a280, (u8 *)0x23a284, (u8 *)0x23a288, (u8 *)0x23a28c, (u8 *)0x23a290, (u8 *)0x23a294, (u8 *)0x23a298,
    (u8 *)0x23a29c, (u8 *)0x23a2a0, (u8 *)0x23a2a4, (u8 *)0x23a2a8, (u8 *)0x23a2ac, (u8 *)0x23a2b0, (u8 *)0x23a2b4,
    (u8 *)0x23a2b8, (u8 *)0x23a2bc, (u8 *)0x23a2c0, (u8 *)0x23a2c4, (u8 *)0x23a2c8, (u8 *)0x23a2cc, (u8 *)0x23a2d0,
    (u8 *)0x23a2d4, (u8 *)0x23a2d8, (u8 *)0x23a2dc, (u8 *)0x23a2e0, (u8 *)0x23a2e4, (u8 *)0x23a2e8, (u8 *)0x23a2ec,
    (u8 *)0x23a2f0, (u8 *)0x23a2f4, (u8 *)0x23a2f8, (u8 *)0x23a2fc, (u8 *)0x23a300, (u8 *)0x23a304, (u8 *)0x23a308,
    (u8 *)0x23a30c, (u8 *)0x23a310, (u8 *)0x23a314, (u8 *)0x23a318, (u8 *)0x23a31c, (u8 *)0x23a320, (u8 *)0x23a324,
    (u8 *)0x23a328, (u8 *)0x23a32c, (u8 *)0x23a330, (u8 *)0x23a334, (u8 *)0x23a338, (u8 *)0x23a33c, (u8 *)0x23a340,
    (u8 *)0x23a344, (u8 *)0x23a348, (u8 *)0x23a34c, (u8 *)0x23a350, (u8 *)0x23a354, (u8 *)0x23a358, (u8 *)0x23a35c,
    (u8 *)0x23a360, (u8 *)0x23a364, (u8 *)0x23a368, (u8 *)0x23a36c, (u8 *)0x23a370, (u8 *)0x23a374, (u8 *)0x23a378,
    (u8 *)0x23a37c, (u8 *)0x23a380, (u8 *)0x23a384, (u8 *)0x23a388, (u8 *)0x23a38c, (u8 *)0x23a390, (u8 *)0x23a394,
    (u8 *)0x23a398, (u8 *)0x23a39c, (u8 *)0x23a3a0, (u8 *)0x23a3a4, (u8 *)0x23a3a8, (u8 *)0x23a3ac, (u8 *)0x23a3b0,
    (u8 *)0x23a3b4, (u8 *)0x23a3b8, (u8 *)0x23a3bc, (u8 *)0x23a3c0, (u8 *)0x23a3c4, (u8 *)0x23a3c8, (u8 *)0x23a3cc,
    (u8 *)0x23a3d0, (u8 *)0x23a3d4, (u8 *)0x23a3d8, (u8 *)0x23a3dc, (u8 *)0x23a3e0, (u8 *)0x23a3e4, (u8 *)0x23a3e8,
    (u8 *)0x23a3ec, (u8 *)0x23a3f0, (u8 *)0x23a3f4, (u8 *)0x23a3f8, (u8 *)0x23a3fc, (u8 *)0x23a400, (u8 *)0x23a404,
    (u8 *)0x23a408, (u8 *)0x23a40c, (u8 *)0x23a410, (u8 *)0x23a414, (u8 *)0x23a418, (u8 *)0x23a41c, (u8 *)0x23a420,
    (u8 *)0x23a424, (u8 *)0x23a428, (u8 *)0x23a42c, (u8 *)0x23a430, NULL,
};
#endif
