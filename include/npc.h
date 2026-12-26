#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > npc.h */
#ifndef NPC_H
#define NPC_H

#include "character.h"

/* The people no one plays: survivors, guards and so on. Ten of them, in gNpcPool; what each is and wants comes from
   its record in gNpcRecords. */
#define ACTOR Npc
typedef struct Npc {
#define ACTOR_MODEL ObjModel
    union {
        Actor actor;                 /* the members every actor has, as one type */
        Person person;               /* and every person (character or NPC) */
        struct {
#include "actor_fields.h"
#include "person_fields.h"
    u8 unk_DA2[6];
    u8 unkDA8;                       /* 0xDA8 / 0xDAC */
    u8 unkDA9[VER(0xAF, 0xBB)];
    f32 eyes[4][2][9];               /* 0xE58 / 0xE68: as Character's */
#ifdef VERSION_F2
    u8 unk_F78[68];
    s8 f2_unkFCC;                    /* 0xFCC */
    u8 unkFBD[3];
#else
    u8 unk_F78[60];
#endif
    u8 held;                         /* 0xFB4 / 0xFD0 */
    u8 slot;                         /* 0xFB5 / 0xFD1: its gNpcRecords record */
    u8 unkFB6;                       /* 0xFB6 / 0xFD2 */
    u8 way;                          /* 0xFB7 / 0xFD3: how it moves */
    s8 wayStep[4];                   /* 0xFB8 / 0xFD4 */
    union {
        u8 unkFBC[8];
        s16 followWait;              /* 0xFBC / 0xFD8 (File 2): frames before it goes after its player again */
    };
    s16 demoTimer;                   /* 0xFC4 / 0xFE0 */
    s16 demoStep;                    /* 0xFC6 / 0xFE2 */
    s16 demoCount;                   /* 0xFC8 / 0xFE4 */
    s16 lookWait2;                   /* 0xFCA / 0xFE6: frames before it looks for a player again */
    s8 scriptKind;                   /* 0xFCC / 0xFE8 (the name is a guess) */
    s8 findKind;                     /* 0xFCD / 0xFE9: how it looks for a player */
    u8 unkFCE;                       /* 0xFCE / 0xFEA */
    s8 state;                        /* 0xFCF / 0xFEB */
    u8 scriptStep[4];                /* 0xFD0 / 0xFEC: where its scripted action is */
    s16 scriptRequest;               /* 0xFD4 / 0xFF0 (the name is a guess) */
    u8 unkFD6;                       /* 0xFD6 / 0xFF2 */
    s8 unkFD7;                       /* 0xFD7 / 0xFF3 */
#ifdef VERSION_F2
    union {
        f32 f2_unkFF4;
        u8 f2_unkFF4Byte; /* 0xFF4: 0xFF for a new one */
    };
#endif
    f32 followDistance;              /* 0xFD8 / 0xFF8: how near it follows */
    f32 walkGoal[3];                 /* 0xFDC / 0xFFC: where it walks to */
    u8 unk_FE8[0xC];
    u16 walkHeading;                 /* 0xFF4 / 0x1014: the heading to end on */
    u8 findWho;                      /* 0xFF6 / 0x1016: who it looks for (a player number, character, NPC model...) */
    u8 unkFF7[VER(0x28, 0x24)];
    u8 unk101F;                      /* 0x101F / 0x103B */
    union {
        u8 followedPlayer;           /* 0x1020 / 0x103C: 1-based player index */
        u8 unk1020;
    };
    u8 unk1021[1];
    u8 unk1022;                      /* 0x1022 / 0x103E */
    u8 unk1023[1];
    struct Character *found;         /* 0x1024 / 0x1040: the player it found */
    u8 unk1028[0x4];
    s8 unk102C;                      /* 0x102C / 0x1048 */
    u8 nextDoorId;                   /* 0x102D / 0x1049: the door it goes through: its number on the other side */
    u8 unk102E[0x12];
    s32 unk1040[3];                  /* 0x1040 / 0x105C */
    u8 unk_104C[VER(0xD8, 0xD4)];
    f32 scriptGoal[3];               /* 0x1124 / 0x113C: where its scripted action ends */
    u8 unk1130[0x4];
    u8 unk1134[4];                   /* 0x1134 / 0x114C */
    /* 0x1138 / 0x1150: a Npc_SendActionToOthers
       request pending */
    s8 unk1138;
    u8 unk1139;                      /* 0x1139 / 0x1151: its argument */
    u8 unk113A[0x2];
    u8 unk113C;                      /* 0x113C / 0x1154 */
    u8 unk_113D[3];
    u8 unk1140;                      /* 0x1140 / 0x1158 */
    u8 unk1141[14];
    s8 unk114F;                      /* 0x114F / 0x1167 */
    s32 phase;                     /* 0x1150 / 0x1168 */
    union {
        u8 doorTarget;               /* 0x1154 / 0x116C: tracked door or pose id */
        u8 unk1154;
    };
    union {
        struct {
            u8 demoQueued;           /* 0x1155 / 0x116D */
#ifdef VERSION_F2
            u8 unk1156[2];
            u8 f2_doorTarget; /* 0x1170: the door it follows its player through */
#else
            u8 unk1156[6];
#endif
            u8 nextRoom;             /* 0x115C / 0x1171: the room behind the door it goes through */
            u8 unk_115D[VER(5, 8)];
        };
        u8 unk1155[0xD];
    };
    s8 unk1162;                      /* 0x1162 / 0x117A */
    u8 unk1163[VER(0xD, 0x5)];
        };
        /* <old names>: the old struct, until no file uses its names (old_names/npc.h) */
        struct {
#include "old_names/npc.h"
        };
        /* </old names> */
    };
} Npc;                  /* 0x1170 / 0x1180 */
#undef ACTOR
#undef ACTOR_MODEL

#ifdef VERSION_F1_PAL
/* SLES_515.89 steps through the NPC pool by 0x1180 and reads held at 0xFC4. */
SIZE_CHECK(Npc, 0x1180);
OFFSET_CHECK(Npc, held, 0xFC4);
#else
SIZE_CHECK(Npc, VER(0x1170, 0x1180));
#endif

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > npc.h */
#ifndef NPC_H
#define NPC_H

#include "character.h"

/* The people no one plays: survivors, guards and so on. Ten of them, in gNpcPool; what each is and wants comes from
   its record in D_003614F0. */
#define ACTOR Npc
typedef struct Npc {
#define ACTOR_MODEL ObjModel
    union {
        Actor actor;                 /* the members every actor has, as one type */
        Person person;               /* and every person (character or NPC) */
        struct {
#include "actor_fields.h"
#include "person_fields.h"
    u8 unk_DA2[6];
    u8 unkDA8;                       /* 0xDA8 / 0xDAC */
    u8 unkDA9[VER(0xAF, 0xBB)];
    f32 eyes[4][2][9];               /* 0xE58 / 0xE68: as Character's */
#ifdef VERSION_F2
    u8 unk_F78[68];
    s8 f2_unkFCC;                    /* 0xFCC */
    u8 unkFBD[3];
#else
    u8 unk_F78[60];
#endif
    u8 held;                         /* 0xFB4 / 0xFD0 */
    u8 slot;                         /* 0xFB5 / 0xFD1: its D_003614F0 record */
    u8 unkFB6;                       /* 0xFB6 / 0xFD2 */
    u8 way;                          /* 0xFB7 / 0xFD3: how it moves */
    s8 wayStep[4];                   /* 0xFB8 / 0xFD4 */
    union {
        u8 unkFBC[8];
        s16 followWait;              /* 0xFBC / 0xFD8 (File 2): frames before it goes after its player again */
    };
    s16 demoTimer;                   /* 0xFC4 / 0xFE0 */
    s16 demoStep;                    /* 0xFC6 / 0xFE2 */
    s16 demoCount;                   /* 0xFC8 / 0xFE4 */
    s16 lookWait2;                   /* 0xFCA / 0xFE6: frames before it looks for a player again */
    s8 scriptKind;                   /* 0xFCC / 0xFE8 (the name is a guess) */
    s8 findKind;                     /* 0xFCD / 0xFE9: how it looks for a player */
    u8 unkFCE;                       /* 0xFCE / 0xFEA */
    s8 state;                        /* 0xFCF / 0xFEB */
    u8 scriptStep[4];                /* 0xFD0 / 0xFEC: where its scripted action is */
    s16 scriptRequest;               /* 0xFD4 / 0xFF0 (the name is a guess) */
    u8 unkFD6;                       /* 0xFD6 / 0xFF2 */
    s8 unkFD7;                       /* 0xFD7 / 0xFF3 */
#ifdef VERSION_F2
    union {
        f32 f2_unkFF4;
        u8 f2_unkFF4Byte; /* 0xFF4: 0xFF for a new one */
    };
#endif
    f32 followDistance;              /* 0xFD8 / 0xFF8: how near it follows */
    f32 walkGoal[3];                 /* 0xFDC / 0xFFC: where it walks to */
    u8 unk_FE8[0xC];
    u16 walkHeading;                 /* 0xFF4 / 0x1014: the heading to end on */
    u8 findWho;                      /* 0xFF6 / 0x1016: who it looks for (a player number, character, NPC model...) */
    u8 unkFF7[VER(0x28, 0x24)];
    u8 unk101F;                      /* 0x101F / 0x103B */
    union {
        u8 followedPlayer;           /* 0x1020 / 0x103C: 1-based player index */
        u8 unk1020;
    };
    u8 unk1021[1];
    u8 unk1022;                      /* 0x1022 / 0x103E */
    u8 unk1023[1];
    struct Character *found;         /* 0x1024 / 0x1040: the player it found */
    u8 unk1028[0x4];
    s8 unk102C;                      /* 0x102C / 0x1048 */
    u8 nextDoorId;                   /* 0x102D / 0x1049: the door it goes through: its number on the other side */
    u8 unk102E[0x12];
    s32 unk1040[3];                  /* 0x1040 / 0x105C */
    u8 unk_104C[VER(0xD8, 0xD4)];
    f32 scriptGoal[3];               /* 0x1124 / 0x113C: where its scripted action ends */
    u8 unk1130[0x4];
    u8 unk1134[4];                   /* 0x1134 / 0x114C */
    /* 0x1138 / 0x1150: a pack_actor_transition_selector_message_and_update_local_record_mirror_candidate
       request pending */
    s8 unk1138;
    u8 unk1139;                      /* 0x1139 / 0x1151: its argument */
    u8 unk113A[0x2];
    u8 unk113C;                      /* 0x113C / 0x1154 */
    u8 unk_113D[3];
    u8 unk1140;                      /* 0x1140 / 0x1158 */
    u8 unk1141[14];
    s8 unk114F;                      /* 0x114F / 0x1167 */
    s32 phase;                     /* 0x1150 / 0x1168 */
    union {
        u8 doorTarget;               /* 0x1154 / 0x116C: tracked door or pose id */
        u8 unk1154;
    };
    union {
        struct {
            u8 demoQueued;           /* 0x1155 / 0x116D */
#ifdef VERSION_F2
            u8 unk1156[2];
            u8 f2_doorTarget; /* 0x1170: the door it follows its player through */
#else
            u8 unk1156[6];
#endif
            u8 nextRoom;             /* 0x115C / 0x1171: the room behind the door it goes through */
            u8 unk_115D[VER(5, 8)];
        };
        u8 unk1155[0xD];
    };
    s8 unk1162;                      /* 0x1162 / 0x117A */
    u8 unk1163[VER(0xD, 0x5)];
        };
        /* <old names>: the old struct, until no file uses its names (old_names/npc.h) */
        struct {
#include "old_names/npc.h"
        };
        /* </old names> */
    };
} Npc;                  /* 0x1170 / 0x1180 */
#undef ACTOR
#undef ACTOR_MODEL

#ifdef VERSION_F1_PAL
/* SLES_515.89 steps through the NPC pool by 0x1180 and reads held at 0xFC4. */
SIZE_CHECK(Npc, 0x1180);
OFFSET_CHECK(Npc, held, 0xFC4);
#else
SIZE_CHECK(Npc, VER(0x1170, 0x1180));
#endif

#endif

#else
#ifndef NPC_H
#define NPC_H

#include "character.h"

/* The people no one plays: survivors, guards and so on. Ten of them, in gNpcPool; what each is and wants comes from
   its record in D_003614F0. */
#define ACTOR Npc
typedef struct Npc {
#define ACTOR_MODEL ObjModel
    union {
        struct {
#include "actor_fields.h"
#ifdef VERSION_F1_PAL
#define PAL_CHARACTER
#endif
#include "person_fields.h"
#undef PAL_CHARACTER
    u8 unk_DA2[6];
    u8 unkDA8;                       /* 0xDA8 / 0xDAC */
    u8 unkDA9[VER(0xAF, 0xBB)];
    f32 eyes[4][2][9];               /* 0xE58 / 0xE68: as Character's */
#ifdef VERSION_F2
    u8 unk_F78[68];
    s8 f2_unkFCC;                    /* 0xFCC */
    u8 unkFBD[3];
#else
    u8 unk_F78[60];
#endif
    u8 held;                         /* 0xFB4 / 0xFD0 */
    u8 slot;                         /* 0xFB5 / 0xFD1: its D_003614F0 record */
    u8 unkFB6;                       /* 0xFB6 / 0xFD2 */
    u8 way;                          /* 0xFB7 / 0xFD3: how it moves */
    s8 wayStep[4];                   /* 0xFB8 / 0xFD4 */
    u8 unkFBC[8];
    s16 demoTimer;                   /* 0xFC4 / 0xFE0 */
    s16 demoStep;                    /* 0xFC6 / 0xFE2 */
    s16 demoCount;                   /* 0xFC8 / 0xFE4 */
    s16 lookWait2;                   /* 0xFCA / 0xFE6: frames before it looks for a player again */
    s8 scriptKind;                   /* 0xFCC / 0xFE8 (the name is a guess) */
    s8 findKind;                     /* 0xFCD / 0xFE9: how it looks for a player */
    u8 unkFCE;                       /* 0xFCE / 0xFEA */
    s8 state;                        /* 0xFCF / 0xFEB */
    u8 scriptStep[4];                /* 0xFD0 / 0xFEC: where its scripted action is */
    s16 scriptRequest;               /* 0xFD4 / 0xFF0 (the name is a guess) */
    u8 unkFD6;                       /* 0xFD6 / 0xFF2 */
    s8 unkFD7;                       /* 0xFD7 / 0xFF3 */
    f32 followDistance;              /* 0xFD8 / 0xFF4: how near it follows */
    f32 walkGoal[3];                 /* 0xFDC / 0xFF8: where it walks to */
    u8 unk_FE8[0xC];
    u16 walkHeading;                 /* 0xFF4 / 0x1010: the heading to end on */
    u8 findWho;                      /* 0xFF6 / 0x1012: who it looks for (a player number, character, NPC model...) */
    u8 unkFF7[0x28];
    u8 unk101F;                      /* 0x101F / 0x103B */
    union {
        u8 followedPlayer;           /* 0x1020 / 0x103C: 1-based player index */
        u8 unk1020;
    };
    u8 unk1021[1];
    u8 unk1022;                      /* 0x1022 / 0x103E */
    u8 unk1023[1];
    struct Character *found;         /* 0x1024 / 0x1040: the player it found */
    u8 unk1028[0x4];
    s8 unk102C;                      /* 0x102C / 0x1048 */
    union { struct { u8 nextDoorId; u8 unk102E[0x12]; }; u8 unk102D[0x13]; };
    s32 unk1040[3];                  /* 0x1040 / 0x105C */
    u8 unk_104C[VER(0xD8, 0xD4)];
    f32 scriptGoal[3];               /* 0x1124 / 0x113C: where its scripted action ends */
    u8 unk1130[0x4];
    u8 unk1134[4];                   /* 0x1134 / 0x114C */
    /* 0x1138 / 0x1150: a pack_actor_transition_selector_message_and_update_local_record_mirror_candidate
       request pending */
    s8 unk1138;
    u8 unk1139;                      /* 0x1139 / 0x1151: its argument */
    u8 unk113A[0x2];
    u8 unk113C;                      /* 0x113C / 0x1154 */
    u8 unk_113D[3];
    u8 unk1140;                      /* 0x1140 / 0x1158 */
    u8 unk1141[14];
    s8 unk114F;                      /* 0x114F / 0x1167 */
    union { s32 phase; s32 unk1150; };                     /* 0x1150 / 0x1168 */
    union {
        u8 doorTarget;               /* 0x1154 / 0x116C: tracked door or pose id */
        u8 unk1154;
    };
    union {
        struct {
            u8 demoQueued;           /* 0x1155 / 0x116D */
            union { struct { u8 unk_1156_pad[VER(6, 3)]; u8 nextRoom; u8 unk_115D[VER(5, 8)]; }; u8 unk1156[12]; };
        };
        u8 unk1155[0xD];
    };
    s8 unk1162;                      /* 0x1162 / 0x117A */
    u8 unk1163[VER(0xD, 0x5)];
        };
        /* <old names>: the old struct, until no file uses its names (old_names/npc.h) */
        struct {
#include "old_names/npc.h"
        };
        /* </old names> */
    };
} Npc;                  /* 0x1170 / 0x1180 */
#undef ACTOR
#undef ACTOR_MODEL

#ifdef VERSION_F1_PAL
/* SLES_515.89 steps through the NPC pool by 0x1180 and reads held at 0xFC4. */
SIZE_CHECK(Npc, 0x1180);
OFFSET_CHECK(Npc, held, 0xFC4);
#else
SIZE_CHECK(Npc, VER(0x1170, 0x1180));
#endif

#endif

#endif
