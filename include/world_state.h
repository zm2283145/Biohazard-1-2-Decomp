#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > world_state.h */
/* The scenario's world state: one block of submain bss (File 1 0x0048AC10, 0x1254 bytes; File 2 0x0048FE70, 0x1324
   bytes) that clear_two_scene_state_blocks clears with gGame when a game starts. It holds the flag banks, the claims
   on routes, where each player is and starts, the rooms' variants and states, the enemy groups' areas, types and
   models, who set each event flag, the files found and (File 1) the script's timers. The first 0xC0 bytes (flag
   banks 0-2) go into the suspend save. Up to 0x9A0 both games lay it out the same; File 2 has three enemy groups to
   File 1's two, so everything after its group tables sits further on. */
#ifndef WORLD_STATE_H
#define WORLD_STATE_H

#include "common.h"
#include "ver.h"

/* Per player: timers the script starts (ops 0x05, 0x06). */
typedef struct {
    u8 on[4];
    u8 arg[4];
    u16 count[4];
} ScriptTimers;

/* A player's place in the world state (3 bytes). */
typedef struct {
    u8 placed;          /* 0: 0 until the player is put on its start point, then 1; 0xFF: no player */
    u8 room;            /* 1: the room the player is in */
    u8 point;           /* 2: its start point (D_00489C10) */
} WorldPlayer;

typedef struct {
    union {
        u32 flagBanks[8][0x10]; /* 0x000: eight banks of 512 flags: one per player first; 6 = gEventFlags, 7 =
                                   gGlobalFlags */
        u32 flags[0x80];        /* the same flags numbered on from bank 0 (flag n: bit n & 0x1F of word n >> 5) */
    };
    u32 unk200[4];          /* 0x200: a 128-flag bank */
    u8 claimHolder[0x10];   /* 0x210: per claim, the player holding it (0xFF: none) (gClaimHolders) */
    s16 claimTime[0x10];    /* 0x220: and the frames left (gClaimTimes) */
    s16 claimStamp[0x10];   /* 0x240: per claim, the gClaimCounts value it was taken at (-1: none); the holder's claim
                               holds while the two agree */
    s16 claimCount[0x10];   /* 0x260 (gClaimCounts) */
    WorldPlayer players[4]; /* 0x280 */
    s32 scriptGlobalMask;   /* 0x28C (gScriptGlobalMask) */
    u8 cameraSwitch[4];     /* 0x290: the four camera switches */
    u8 speechPlayed;        /* 0x294: 0xFF when a game starts or speechRow changes */
    u8 speechRow;           /* 0x295: the row of the room script's speech table (its +0x60) in use */
    u8 unk296;              /* 0x296 */
    u8 unk297;              /* 0x297 */
    u8 commandPending;      /* 0x298: set by Npc_MarkCommandPending, cleared when the command is cancelled */
    u8 fileCount;           /* 0x299: entries in files */
    u16 effectFlags;        /* 0x29A: bit 0: the room script has set effectTint (script_op_set_scaled_parameters) */
    u8 points[4];           /* 0x29C: per player (File 2): the results show them, each is worth 10 in the score */
    u8 roomVariant[0x80];   /* 0x2A0: by room (gRoomVariant) */
    s8 unk320[0x80];        /* 0x320: by room */
    u16 rooms[0x80][6];     /* 0x3A0: by room (gRoomState): [2] its zones' bits, [3] the targets (bits) whose damage
                               is divided */
    u16 area[4][0x80];      /* 0x9A0: by room, the area it is in for each enemy table (File 1: groups A and B are
                               [2] and [3]; File 2: group g is [g]) */
#ifdef VERSION_F2
    u16 type[3];            /* 0xDA0: each group's enemy type (0xFFFF: none) */
    u16 sub[3];             /* 0xDA6 */
    u16 playerMotions;      /* 0xDAC: the player motion set loaded */
    u16 prevArea[3];        /* 0xDAE: per group, the area its kinds were last collected for */
    u16 model[3][0x80];     /* 0xDB4: per group, by area */
#else
    u16 type[2];            /* 0xDA0: each group's enemy type (0xFFFF: none) */
    u16 sub[2];             /* 0xDA4 */
    u16 playerMotions;      /* 0xDA8: the player motion set loaded */
    u16 unkDAA;             /* 0xDAA */
    u16 prevArea[2];        /* 0xDAC: per group, the area its kinds were last collected for */
    u16 model[2][0x80];     /* 0xDB0: per group, by area */
#endif
    u32 setFlags[8];        /* 0xFB0 (File 2: 0x10B4): by EnemySet.flag; a set whose bit is clear is left out
                               (gEnemyGroupsGone) */
    u8 flagOwner[0x200];    /* 0xFD0 (0x10D4): per event flag, the player who set it + 1 (gEventFlagOwners) */
    u16 shownMapLevels;     /* 0x11D0 (0x12D4) (gShownMapLevels) */
    u8 bankIds[4][8];       /* 0x11D2 (0x12D6): per bank, eight resource ids */
#ifdef VERSION_F2
    u16 files[9];           /* 0x12F6: the files found, fileCount of them, by item id */
    f32 effectTint[4];      /* 0x1308: the colour ([0]-[2]) and size ([3]) the room script gives the per-player
                               effects (script_op_set_scaled_parameters; Effect_SetDefaultTint uses them) */
    u16 countedItemUses[4]; /* 0x1318: per player kind, how many of countedItem it used up */
    u16 countedItem;        /* 0x1320: the item whose use-ups are counted (Scr_SetLastPickedItem sets it; 0xFFFF:
                               none) */
    u8 goneSetBits;         /* 0x1322: one bit (EnemySet.unk5B[3]) per flagged enemy set that died */
    u8 unk1323;
#else
    u16 files[9];           /* 0x11F2: the files found, fileCount of them, by item id */
    f32 effectTint[4];      /* 0x1204: the colour ([0]-[2]) and size ([3]) the room script gives the per-player
                               effects (script_op_set_scaled_parameters; Effect_SetDefaultTint uses them) */
    ScriptTimers timers[4]; /* 0x1214: per player (gScriptTimers) */
#endif
} WorldState;
SIZE_CHECK(WorldState, VER(0x1254, 0x1324));

extern WorldState gWorldState;

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > world_state.h */
/* The scenario's world state: one block of submain bss (File 1 0x0048AC10, 0x1254 bytes; File 2 0x0048FE70, 0x1324
   bytes) that clear_two_scene_state_blocks clears with gGame when a game starts. It holds the flag banks, the claims
   on routes, where each player is and starts, the rooms' variants and states, the enemy groups' areas, types and
   models, who set each event flag, the files found and (File 1) the script's timers. The first 0xC0 bytes (flag
   banks 0-2) go into the suspend save. Up to 0x9A0 both games lay it out the same; File 2 has three enemy groups to
   File 1's two, so everything after its group tables sits further on. */
#ifndef WORLD_STATE_H
#define WORLD_STATE_H

#include "common.h"
#include "ver.h"

/* Per player: timers the script starts (ops 0x05, 0x06). */
typedef struct {
    u8 on[4];
    u8 arg[4];
    u16 count[4];
} ScriptTimers;

/* A player's place in the world state (3 bytes). */
typedef struct {
    u8 placed;          /* 0: 0 until the player is put on its start point, then 1; 0xFF: no player */
    u8 room;            /* 1: the room the player is in */
    u8 point;           /* 2: its start point (D_00489C10) */
} WorldPlayer;

typedef struct {
    union {
        u32 flagBanks[8][0x10]; /* 0x000: eight banks of 512 flags: one per player first; 6 = gEventFlags, 7 =
                                   gGlobalFlags */
        u32 flags[0x80];        /* the same flags numbered on from bank 0 (flag n: bit n & 0x1F of word n >> 5) */
    };
    u32 unk200[4];          /* 0x200: a 128-flag bank */
    u8 claimHolder[0x10];   /* 0x210: per claim, the player holding it (0xFF: none) (gClaimHolders) */
    s16 claimTime[0x10];    /* 0x220: and the frames left (gClaimTimes) */
    s16 claimStamp[0x10];   /* 0x240: per claim, the gClaimCounts value it was taken at (-1: none); the holder's claim
                               holds while the two agree */
    s16 claimCount[0x10];   /* 0x260 (gClaimCounts) */
    WorldPlayer players[4]; /* 0x280 */
    s32 scriptGlobalMask;   /* 0x28C (gScriptGlobalMask) */
    u8 cameraSwitch[4];     /* 0x290: the four camera switches */
    u8 speechPlayed;        /* 0x294: 0xFF when a game starts or speechRow changes */
    u8 speechRow;           /* 0x295: the row of the room script's speech table (its +0x60) in use */
    u8 unk296;              /* 0x296 */
    u8 unk297;              /* 0x297 */
    u8 commandPending;      /* 0x298: set by set_actor_command_pending_flag_and_global_notification_byte, cleared when the command is cancelled */
    u8 fileCount;           /* 0x299: entries in files */
    u16 effectFlags;        /* 0x29A: bit 0: the room script has set effectTint (script_op_set_scaled_parameters) */
    u8 points[4];           /* 0x29C: per player (File 2): the results show them, each is worth 10 in the score */
    u8 roomVariant[0x80];   /* 0x2A0: by room (gRoomVariant) */
    s8 unk320[0x80];        /* 0x320: by room */
    u16 rooms[0x80][6];     /* 0x3A0: by room (gRoomState): [2] its zones' bits, [3] the targets (bits) whose damage
                               is divided */
    u16 area[4][0x80];      /* 0x9A0: by room, the area it is in for each enemy table (File 1: groups A and B are
                               [2] and [3]; File 2: group g is [g]) */
#ifdef VERSION_F2
    u16 type[3];            /* 0xDA0: each group's enemy type (0xFFFF: none) */
    u16 sub[3];             /* 0xDA6 */
    u16 playerMotions;      /* 0xDAC: the player motion set loaded */
    u16 prevArea[3];        /* 0xDAE: per group, the area its kinds were last collected for */
    u16 model[3][0x80];     /* 0xDB4: per group, by area */
#else
    u16 type[2];            /* 0xDA0: each group's enemy type (0xFFFF: none) */
    u16 sub[2];             /* 0xDA4 */
    u16 playerMotions;      /* 0xDA8: the player motion set loaded */
    u16 unkDAA;             /* 0xDAA */
    u16 prevArea[2];        /* 0xDAC: per group, the area its kinds were last collected for */
    u16 model[2][0x80];     /* 0xDB0: per group, by area */
#endif
    u32 setFlags[8];        /* 0xFB0 (File 2: 0x10B4): by EnemySet.flag; a set whose bit is clear is left out
                               (D_0048BBC0) */
    u8 flagOwner[0x200];    /* 0xFD0 (0x10D4): per event flag, the player who set it + 1 (gEventFlagOwners) */
    u16 shownMapLevels;     /* 0x11D0 (0x12D4) (D_0048BDE0) */
    u8 bankIds[4][8];       /* 0x11D2 (0x12D6): per bank, eight resource ids */
#ifdef VERSION_F2
    u16 files[9];           /* 0x12F6: the files found, fileCount of them, by item id */
    f32 effectTint[4];      /* 0x1308: the colour ([0]-[2]) and size ([3]) the room script gives the per-player
                               effects (script_op_set_scaled_parameters; Effect_SetDefaultTint uses them) */
    u16 countedItemUses[4]; /* 0x1318: per player kind, how many of countedItem it used up */
    u16 countedItem;        /* 0x1320: the item whose use-ups are counted (Scr_SetLastPickedItem sets it; 0xFFFF:
                               none) */
    u8 goneSetBits;         /* 0x1322: one bit (EnemySet.unk5B[3]) per flagged enemy set that died */
    u8 unk1323;
#else
    u16 files[9];           /* 0x11F2: the files found, fileCount of them, by item id */
    f32 effectTint[4];      /* 0x1204: the colour ([0]-[2]) and size ([3]) the room script gives the per-player
                               effects (script_op_set_scaled_parameters; Effect_SetDefaultTint uses them) */
    ScriptTimers timers[4]; /* 0x1214: per player (gScriptTimers) */
#endif
} WorldState;
SIZE_CHECK(WorldState, VER(0x1254, 0x1324));

extern WorldState D_0048AC10;

#endif

#else
/* BOTH GAMES | include > world_state.h */
/* The scenario's world state: one block of submain bss (File 1 0x0048AC10, 0x1254 bytes; File 2 0x0048FE70, 0x1324
   bytes) that clear_two_scene_state_blocks clears with gGame when a game starts. It holds the flag banks, the claims
   on routes, where each player is and starts, the rooms' variants and states, the enemy groups' areas, types and
   models, who set each event flag, the files found and (File 1) the script's timers. The first 0xC0 bytes (flag
   banks 0-2) go into the suspend save. Up to 0x9A0 both games lay it out the same; File 2 has three enemy groups to
   File 1's two, so everything after its group tables sits further on. */
#ifndef WORLD_STATE_H
#define WORLD_STATE_H

#include "common.h"
#include "ver.h"

/* Per player: timers the script starts (ops 0x05, 0x06). */
typedef struct {
    u8 on[4];
    u8 arg[4];
    u16 count[4];
} ScriptTimers;

/* A player's place in the world state (3 bytes). */
typedef struct {
    u8 placed;          /* 0: 0 until the player is put on its start point, then 1; 0xFF: no player */
    u8 room;            /* 1: the room the player is in */
    u8 point;           /* 2: its start point (D_00489C10) */
} WorldPlayer;

typedef struct {
    union {
        u32 flagBanks[8][0x10]; /* 0x000: eight banks of 512 flags: one per player first; 6 = gEventFlags, 7 =
                                   gGlobalFlags */
        u32 flags[0x80];        /* the same flags numbered on from bank 0 (flag n: bit n & 0x1F of word n >> 5) */
    };
    u32 unk200[4];          /* 0x200: a 128-flag bank */
    u8 claimHolder[0x10];   /* 0x210: per claim, the player holding it (0xFF: none) (gClaimHolders) */
    s16 claimTime[0x10];    /* 0x220: and the frames left (gClaimTimes) */
    s16 claimStamp[0x10];   /* 0x240: per claim, the gClaimCounts value it was taken at (-1: none); the holder's claim
                               holds while the two agree */
    s16 claimCount[0x10];   /* 0x260 (gClaimCounts) */
    WorldPlayer players[4]; /* 0x280 */
    s32 scriptGlobalMask;   /* 0x28C (gScriptGlobalMask) */
    u8 cameraSwitch[4];     /* 0x290: the four camera switches */
    u8 speechPlayed;        /* 0x294: 0xFF when a game starts or speechRow changes */
    u8 speechRow;           /* 0x295: the row of the room script's speech table (its +0x60) in use */
    u8 unk296;              /* 0x296 */
    u8 unk297;              /* 0x297 */
    u8 commandPending;      /* 0x298: set by Npc_MarkCommandPending, cleared when the command is cancelled */
    u8 fileCount;           /* 0x299: entries in files */
    u16 unk29A;             /* 0x29A */
    u8 points[4];           /* 0x29C: per player (File 2): the results show them, each is worth 10 in the score */
    u8 roomVariant[0x80];   /* 0x2A0: by room (gRoomVariant) */
    s8 unk320[0x80];        /* 0x320: by room */
    u16 rooms[0x80][6];     /* 0x3A0: by room (gRoomState): [2] its zones' bits, [3] the targets (bits) whose damage
                               is divided */
    u16 area[4][0x80];      /* 0x9A0: by room, the area it is in for each enemy table (File 1: groups A and B are
                               [2] and [3]; File 2: group g is [g]) */
#ifdef VERSION_F2
    u16 type[3];            /* 0xDA0: each group's enemy type (0xFFFF: none) */
    u16 sub[3];             /* 0xDA6 */
    u16 playerMotions;      /* 0xDAC: the player motion set loaded */
    u16 prevArea[3];        /* 0xDAE: per group, the area its kinds were last collected for */
    u16 model[3][0x80];     /* 0xDB4: per group, by area */
#else
    u16 type[2];            /* 0xDA0: each group's enemy type (0xFFFF: none) */
    u16 sub[2];             /* 0xDA4 */
    u16 playerMotions;      /* 0xDA8: the player motion set loaded */
    u16 unkDAA;             /* 0xDAA */
    u16 prevArea[2];        /* 0xDAC: per group, the area its kinds were last collected for */
    u16 model[2][0x80];     /* 0xDB0: per group, by area */
#endif
    u32 setFlags[8];        /* 0xFB0 (File 2: 0x10B4): by EnemySet.flag; a set whose bit is clear is left out
                               (gEnemyGroupsGone) */
    u8 flagOwner[0x200];    /* 0xFD0 (0x10D4): per event flag, the player who set it + 1 (gEventFlagOwners) */
    u16 shownMapLevels;     /* 0x11D0 (0x12D4) (gShownMapLevels) */
    u8 bankIds[4][8];       /* 0x11D2 (0x12D6): per bank, eight resource ids */
#ifdef VERSION_F2
    u16 files[9];           /* 0x12F6: the files found, fileCount of them, by item id */
    s32 unk1308[4];         /* 0x1308: per player */
    u16 countedItemUses[4]; /* 0x1318: per player kind, how many of countedItem it used up */
    u16 countedItem;        /* 0x1320: the item whose use-ups are counted (Scr_SetLastPickedItem sets it; 0xFFFF:
                               none) */
    u8 goneSetBits;         /* 0x1322: one bit (EnemySet.unk5B[3]) per flagged enemy set that died */
    u8 unk1323;
#else
    u16 files[17];          /* 0x11F2: the files found, fileCount of them, by item id */
    ScriptTimers timers[4]; /* 0x1214: per player (gScriptTimers) */
#endif
} WorldState;
SIZE_CHECK(WorldState, VER(0x1254, 0x1324));

extern WorldState D_0048AC10;

#endif

#endif
