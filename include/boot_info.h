#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > boot_info.h */
#ifndef BOOT_INFO_H
#define BOOT_INFO_H

#include "common.h"

/* How the game is started (gBootInfo): what the title and select screens (or the online lobby) chose, which
   Players_SetUpFromBootInfo turns into the players. The save keeps a copy (save_data.c, 0x30 bytes at 0x17000).
   File 1's is 0x30 bytes, File 2's 0x36; the first 0x20 are the same in both games. */
typedef struct BootInfo {
    u8 unk0;
    u8 flags;                   /* 0x01: copied to gGame.unkC6. File 1: bit 0, the title menu's second entry was
                                   taken. File 2: bits 0, 1 and 3 from the online option screen (apply_option_flags) */
    u8 difficulty;              /* 0x02 */
    u8 scenario;                /* 0x03 */
    u8 playerCount;             /* 0x04: players picked (1 offline) */
    u8 partnerCount;            /* 0x05: computer-played partners, 0 to 2 */
    u8 file;                    /* 0x06: the scenario file picked, 0 none */
    u8 pad7;
    u8 playerCharacter[4];      /* 0x08 */
    u8 playerCostume[4];        /* 0x0C */
    s16 playerModel[4];         /* 0x10: an NPC model played as (its id + 1), 0 none */
    u8 partnerCharacter[2];     /* 0x18 */
    u8 partnerCostume[2];       /* 0x1A */
    s16 partnerModel[2];        /* 0x1C */
#ifdef VERSION_F2
    u8 extraChoice[2];          /* 0x20: the two yes/no lists after the partner step, once unlocked (1: the top row) */
    u8 resume;                  /* 0x22: go on with the suspended game (GamePhase_Start goes to the return-to-room
                                   phase) */
    s8 unk23;                   /* 0x23 to 0x27: the online option screen's choices (apply_option_flags) */
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u8 unk28[0x36 - 0x28];
#else
    u8 resume;                  /* 0x20: go on with the suspended game (GamePhase_Start goes to the return-to-room
                                   phase) */
    u8 titleCursor;             /* 0x21: the title menu's cursor, kept across the select screens
                                   (gBootInfoTitleCursor) */
    u8 suspended;               /* 0x22: the save holds a suspended game: 1 asks whether to go on with it */
    u8 unk23[0x30 - 0x23];
#endif
} BootInfo;

extern BootInfo gBootInfo;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > boot_info.h */
#ifndef BOOT_INFO_H
#define BOOT_INFO_H

#include "common.h"

/* How the game is started (gBootInfo): what the title and select screens (or the online lobby) chose, which
   Players_SetUpFromBootInfo turns into the players. The save keeps a copy (save_data.c, 0x30 bytes at 0x17000).
   File 1's is 0x30 bytes, File 2's 0x36; the first 0x20 are the same in both games. */
typedef struct BootInfo {
    u8 unk0;
    u8 flags;                   /* 0x01: copied to gGame.unkC6. File 1: bit 0, the title menu's second entry was
                                   taken. File 2: bits 0, 1 and 3 from the online option screen (apply_option_flags) */
    u8 difficulty;              /* 0x02 */
    u8 scenario;                /* 0x03 */
    u8 playerCount;             /* 0x04: players picked (1 offline) */
    u8 partnerCount;            /* 0x05: computer-played partners, 0 to 2 */
    u8 file;                    /* 0x06: the scenario file picked, 0 none */
    u8 pad7;
    u8 playerCharacter[4];      /* 0x08 */
    u8 playerCostume[4];        /* 0x0C */
    s16 playerModel[4];         /* 0x10: an NPC model played as (its id + 1), 0 none */
    u8 partnerCharacter[2];     /* 0x18 */
    u8 partnerCostume[2];       /* 0x1A */
    s16 partnerModel[2];        /* 0x1C */
#ifdef VERSION_F2
    u8 extraChoice[2];          /* 0x20: the two yes/no lists after the partner step, once unlocked (1: the top row) */
    u8 resume;                  /* 0x22: go on with the suspended game (GamePhase_Start goes to the return-to-room
                                   phase) */
    s8 unk23;                   /* 0x23 to 0x27: the online option screen's choices (apply_option_flags) */
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u8 unk28[0x36 - 0x28];
#else
    u8 resume;                  /* 0x20: go on with the suspended game (GamePhase_Start goes to the return-to-room
                                   phase) */
    u8 titleCursor;             /* 0x21: the title menu's cursor, kept across the select screens
                                   (gBootInfoTitleCursor) */
    u8 suspended;               /* 0x22: the save holds a suspended game: 1 asks whether to go on with it */
    u8 unk23[0x30 - 0x23];
#endif
} BootInfo;

extern BootInfo gBootInfo;

#endif

#else
/* BOTH GAMES | include > boot_info.h */
#ifndef BOOT_INFO_H
#define BOOT_INFO_H

#include "common.h"

/* How the game is started (gBootInfo): what the title and select screens (or the online lobby) chose, which
   Players_SetUpFromBootInfo turns into the players. The save keeps a copy (save_data.c, 0x30 bytes at 0x17000).
   File 1's is 0x30 bytes, File 2's 0x36; the first 0x20 are the same in both games. */
typedef struct BootInfo {
    u8 unk0;
    u8 flags;                   /* 0x01 */
    u8 difficulty;              /* 0x02 */
    u8 scenario;                /* 0x03 */
    u8 playerCount;             /* 0x04: players picked (1 offline) */
    u8 partnerCount;            /* 0x05: computer-played partners, 0 to 2 */
    u8 file;                    /* 0x06: the scenario file picked, 0 none */
    u8 pad7;
    u8 playerCharacter[4];      /* 0x08 */
    u8 playerCostume[4];        /* 0x0C */
    s16 playerModel[4];         /* 0x10: an NPC model played as (its id + 1), 0 none */
    u8 partnerCharacter[2];     /* 0x18 */
    u8 partnerCostume[2];       /* 0x1A */
    s16 partnerModel[2];        /* 0x1C */
#ifdef VERSION_F2
    u8 extraChoice[2];          /* 0x20 */
    u8 resume;                  /* 0x22 */
    s8 unk23;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u8 unk28[0x36 - 0x28];
#else
    u8 resume;                  /* 0x20 */
    u8 titleCursor;             /* 0x21 */
    u8 suspended;               /* 0x22 */
    u8 unk23[0x30 - 0x23];
#endif
} BootInfo;

#endif

#endif
