#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > character.h */
#ifndef CHARACTER_H
#define CHARACTER_H
#include "ver.h"

#include "actor.h"

/* What characters and NPCs both have (0x000 to 0xDA1): an actor's members, then a person's (person_fields.h). Code that
   works on either takes a Person * and is passed &c->person. */
#define ACTOR Person
#define ACTOR_MODEL ObjModel
typedef struct Person {
    union {
        Actor actor;                 /* the members every actor has, as one type */
        struct {
#include "actor_fields.h"
#include "person_fields.h"
        };
    };
} Person;
#undef ACTOR
#undef ACTOR_MODEL

/* A character someone plays: ours, the other players', and the partners the computer runs. Eight of them, four players
   and four spare, in gPlayers. The end of the struct is the computer partner's thinking (SINGLE.BIN). */
#define ACTOR Character
typedef struct Character {
#define ACTOR_MODEL ObjModel
    union {
        Actor actor;                 /* the members every actor has, as one type */
        Person person;               /* and every person (character or NPC) */
        struct {
#include "actor_fields.h"
#include "person_fields.h"
    u8 itemA;                        /* 0xDA2 / 0xDA6: the item of itemEvents */
    u8 itemB;                        /* 0xDA3 / 0xDA7: the other one, or its holder */
    u8 itemHolder;                   /* 0xDA4 / 0xDA8 */
    u8 unkDA5;                       /* 0xDA5 / 0xDA9 */
    u8 lastRequest;                  /* 0xDA6 / 0xDAA: (online) the last request's number */
    u8 requestId;                    /* 0xDA7 / 0xDAB: (online) the current request */
    s8 talk;                         /* 0xDA8 / 0xDAC: (players) wants to ad-lib */
    s8 talkCmd;                      /* 0xDA9 / 0xDAD: which (D_0023AFA8 / D_0023AFB0) */
    s16 unkDAA;                      /* 0xDAA / 0xDAE: 1 while picked talk waits for its time */
#ifdef VERSION_F1
    s8 others[4];                    /* 0xDAC (File 1 only): (players) the other players' characters (-1: none) */
#else
    u16 others[4];                   /* 0xDB0 (File 2 only): (players) the other players' characters (0xFF: none) */
    u16 othersModel[4];              /* 0xDB8 (File 2 only): and the NPC model + 1 each has (0: none) */
#endif
    s32 talkWait;                    /* 0xDB0 / 0xDC0: frames before it may talk again */
    s32 talkEntry;                   /* 0xDB4 / 0xDC4: the talk entry it says */
    union {
        u8 unkDB8[0x4];
        struct {
            s32 unk_DB8;             /* 0xDB8 / 0xDC8 */
        };
    };
    s16 talkTime;                    /* 0xDBC / 0xDCC: frames left of the speech */
    s16 unkDBE;                      /* 0xDBE / 0xDCE */
    s8 talkPicked;                   /* 0xDC0 / 0xDD0 */
    s8 unkDC1;                       /* 0xDC1 / 0xDD1 */
    s16 listener;                    /* 0xDC2 / 0xDD2: who it talks to: a character, or an NPC's model + 1 (-1) */
    s8 unkDC4;                       /* 0xDC4 / 0xDD4 */
    s8 keepListener;                 /* 0xDC5 / 0xDD5: while within 300 */
    s8 unkDC6;                       /* 0xDC6 / 0xDD6 */
    s8 listenerPlayer;               /* 0xDC7 / 0xDD7: the player number it talks to, else -1 (an NPC) */
    s32 hasTalked;                   /* 0xDC8 / 0xDD8 */
    s32 talkGap;                     /* 0xDCC / 0xDDC: frames between its last two talks */
    s32 sinceTalk;                   /* 0xDD0 / 0xDE0: frames since it last talked */
    s32 unkDD4;                      /* 0xDD4 / 0xDE4 */
    u8 unkDD8[0x80];
    f32 eyes[4][2][9];               /* 0xE58 / 0xE68: the eyes' drift (3 used of each 9) */
    Ctrl ctrl;                       /* 0xF78 / 0xF88: (players) the controls */
    s16 cutStick;                    /* 0xFA8 / 0xFB8: (players) the stick's angle when the camera cut */
    s8 keepDirection;                /* 0xFAA / 0xFBA: (players) keep walking the old way since the cut */
    u8 unkFAB;
    s32 unkFAC;                      /* 0xFAC / 0xFBC: (players, online) */
#ifdef VERSION_F2
    f32 aimBlendSpeed;               /* 0xFC0 (File 2 only): what aimBlend grows by a frame */
    f32 aimBlend;                    /* 0xFC4 (File 2 only): how far the aim's motion is blended in */
    u16 aimWait;                     /* 0xFC8 (File 2 only): frames the aim step waits, set as the weapon comes up */
#endif
    u8 unk_FB0[VER(0x4, 0x6)];
    u8 held;                         /* 0xFB4 / 0xFD0: what it holds for others, 0xFF nothing */
    u8 unkFB5[0x2];
    u8 way;                          /* 0xFB7 / 0xFD3: how it moves (Npc_StepWay) */
    u8 wayStep;                      /* 0xFB8 / 0xFD4 */
    u8 unkFB9[0x13];
    u8 unkFCC;                       /* 0xFCC / 0xFE8 */
    u8 unkFCD[7];
    s16 unkFD4;                      /* 0xFD4 / 0xFF0 */
    u8 unkFD6[6];
#ifdef VERSION_F2
    u8 followDistance[0x4];               /* File 2 reads the way point at 0xFFC */
#endif
    f32 walkGoal[3];                 /* 0xFDC / 0xFFC: (way 1) where it walks to */
#ifdef VERSION_F1
    u8 unk_FE8[0x8];
    u8 isNpc;                        /* 0xFF0 (File 1 only): (players) a computer-controlled partner */
#else
    u8 f2_unk1008[0x5];
#endif
    u8 unkFF1;                       /* 0xFF1 / 0x100D */
    u8 unkFF2[2];                    /* 0xFF2 / 0x100E */
    u16 goal;                        /* 0xFF4 / 0x1010: (partners) what it is about */
    u16 prevGoal;                    /* 0xFF6 / 0x1012 */
    u16 aiStep;                      /* 0xFF8 / 0x1014: (partners) the moving step it runs */
    u16 prevAiStep;                  /* 0xFFA / 0x1016 */
    u8 thinkStep[4];                 /* 0xFFC / 0x1018: (partners) the thinking step's state */
    u16 thinkTimer[4];               /* 0x1000 / 0x101C */
    u8 moveSubStep[4];               /* 0x1008 / 0x1024: (partners) the moving step's state */
    s8 waitPlace;                    /* 0x100C / 0x1028: (partners) the place they wait at */
    s8 goalPlace;                    /* 0x100D / 0x1029: the place it heads for */
    s8 nextPlace;                    /* 0x100E / 0x102A: the place it goes to next */
    s8 prevNextPlace;                /* 0x100F / 0x102B */
    f32 goalPos[3];                  /* 0x1010 / 0x102C: where it heads */
    f32 nextPos[3];                  /* 0x101C / 0x1038: nextPlace's point */
    f32 prevNextPos[3];              /* 0x1028 / 0x1044 */
    s32 unk1034;                     /* 0x1034 / 0x1050 */
    u16 wantHeading;                 /* 0x1038 / 0x1054 */
    u8 wayBusy;                      /* 0x103A / 0x1056: (partners) 1 while a way's move runs (set as it starts, cleared
                                        as it ends); dispatch_single_waypoint_action keeps the way until it is 0 */
    u8 moveReason;                   /* 0x103B / 0x1057: (partners) which table Partner_RunMoveReason takes
                                        moveEntry from: 2 dispatch_reason2_behavior, 3 dispatch_reason3_behavior,
                                        1 and 4-6 the control primitives */
    u8 unk103C[0x2];
    u8 unk103E;                      /* 0x103E / 0x105A: an index into D_0083952C */
    u8 moveEntry;                    /* 0x103F / 0x105B: (partners) the entry of that table, set by
                                        start_single_actor_action_three_behavior */
    u16 stepLimit;                   /* 0x1040 / 0x105C: a step's frame limit */
    u16 countdown;                   /* 0x1042 / 0x105E: (partners) counts down to 0: how many more times a sub-step
                                        repeats its table entry 2, or frames a thinking step waits */
    u16 stepFrames;                  /* 0x1044 / 0x1060: a step's frame count */
    u8 unk1046[0x2];
    u32 aiFlags;                     /* 0x1048 / 0x1064 */
    u8 unk_104C[6];
    u16 unk1052;                     /* 0x1052 / 0x106E */
    /* 0x1054 / 0x1070: how it moves (1, 2, 8, 9: climbing...); the zone in the high byte */
    u16 moveWay;
    u16 unk1056;                     /* 0x1056 / 0x1072 */
    u16 goalRoom;                    /* 0x1058 / 0x1074: the room it heads for */
    s8 navResult;                      /* 0x105A / 0x1076 */
    u8 unk105B;                      /* 0x105B / 0x1077 */
    u8 unk105C[0x4];
    s32 unk1060;                     /* 0x1060 / 0x107C: frames left */
    u8 unk1064;                      /* 0x1064 / 0x1080 */
    s8 searchPlace;                  /* 0x1065 / 0x1081: the place it was at when it last looked for a way */
    s8 startPlace;                   /* 0x1066 / 0x1082: waitPlace when it set out */
    s8 mode;                         /* 0x1067 / 0x1083: its D_00838860 entry */
    struct Character *watched;       /* 0x1068 / 0x1084: the character it watches */
    u8 dangerNear;                   /* 0x106C / 0x1088: how near the nearest dangerous enemy is (0 to 2, 3 none) */
    u8 prevDangerNear;               /* 0x106D / 0x1089 */
    s8 dangerEnemy;                  /* 0x106E / 0x108A: that enemy (gEnemyPool index, -1 none) */
    u8 prevMotionKind;               /* 0x106F / 0x108B: motionKind last frame */
    u16 holdTimer;                     /* 0x1070 / 0x108C */
    u16 remarkWait;                  /* 0x1072 / 0x108E: frames to the next idle remark */
    s8 unk1074;                      /* 0x1074 / 0x1090 */
    u8 unk1075;                      /* 0x1075 / 0x1091 */
    u8 unk1076;                      /* 0x1076 / 0x1092: unk1075 last frame */
    u8 inDanger;                     /* 0x1077 / 0x1093: (by gDangerRules) */
#ifdef VERSION_F2
    u8 f2_unk1094[0x4];
#endif
    u8 healthLevel;                  /* 0x1078 / 0x1098 */
    u8 prevHealthLevel;              /* 0x1079 / 0x1099 */
    u8 virusLevel;                   /* 0x107A / 0x109A */
    u8 prevVirusLevel;               /* 0x107B / 0x109B */
    u16 unk107C;                     /* 0x107C / 0x109C */
    u8 enemiesSeen;                  /* 0x107E / 0x109E: enemies in view */
    u8 prevEnemiesSeen;              /* 0x107F / 0x109F */
    u8 unk1080;                      /* 0x1080 / 0x10A0 */
    u8 unk1081;                      /* 0x1081 / 0x10A1: 1, 2 when the other partner leads */
    u8 unk1082;                      /* 0x1082 / 0x10A2: unk1075 changed */
    u8 unk1083;                      /* 0x1083 / 0x10A3 */
    u16 unk1084;                     /* 0x1084 / 0x10A4: frames weightsNow holds */
    u16 unk1086;                     /* 0x1086 / 0x10A6 */
    u16 unk1088;                     /* 0x1088 / 0x10A8 */
    u16 unk108A;                     /* 0x108A / 0x10AA */
#ifdef VERSION_F1
    u8 unk_108C[0x4];
    s32 wantItem;                    /* 0x1090 (File 1 only): (partners) an item it wants to give or use */
#else
    u8 f2_unk10AC[0x1];
    u8 wantItem;                     /* 0x10AD (File 2 only): (partners) an item it wants to give or use */
#endif
    u8 itemPlace;                    /* 0x1094 / 0x10AE: where the item is */
    u8 itemFound;                    /* 0x1095 / 0x10AF */
    u16 inventoryEvents;                     /* 0x1096 / 0x10B0 */
#ifdef VERSION_F2
    u16 f2_unk_10B2;                 /* 0x10B2 */
    u16 unk10B4;                     /* 0x10B4 (File 2 only): set: busy */
    u8 f2_unk10B6;                   /* 0x10B6 (File 2 only): (partners) the item of request 0x20 */
    u8 f2_unk10B7;
    u16 f2_unk10B8;                  /* 0x10B8 (File 2 only): (partners) frames, set when request 0x20 starts goal 8 */
    u16 unk10BA;                     /* 0x10BA (File 2 only): 0x100: no healing */
#endif
    u8 unk1098;                      /* 0x1098 / 0x10BC */
    u8 unk1099;                      /* 0x1099 / 0x10BD */
    u16 unk109A;                     /* 0x109A / 0x10BE */
    s32 unk109C;                     /* 0x109C / 0x10C0 */
    s32 unk10A0;                     /* 0x10A0 / 0x10C4 */
#ifdef VERSION_F2
    s32 f2_unk_10C8;                 /* 0x10C8 */
#endif
    u32 stuckTime;                   /* 0x10A4 / 0x10CC: frames stuck */
    s8 unk10A8;                      /* 0x10A8 / 0x10D0 */
    u8 unk10A9;                      /* 0x10A9 / 0x10D1 */
    s16 unk10AA;                     /* 0x10AA / 0x10D2 */
#ifdef VERSION_F2
    u16 f2_unk10D4;                  /* 0x10D4 (File 2 only): (partners) frames in which it does not roll to help */
    u16 f2_unk10D6;                  /* 0x10D6 (File 2 only) */
#endif
    void *modeInfo;                  /* 0x10AC / 0x10D8: &D_00838860[mode] */
    u8 weightsMode[8];               /* 0x10B0 / 0x10DC: how much each goal counts: from modeInfo, */
    u8 weightsNow[8];                /* 0x10B8 / 0x10E4: for the moment */
    u8 weightsItem[8];               /* 0x10C0 / 0x10EC: and a third set; (the name is a guess) */
    u8 weights[8];                   /* 0x10C8 / 0x10F4: their sum */
#ifdef VERSION_F2
    u8 unk10D0[4];
#else
    u8 unk10D0[4];
    u16 unk10D4;                     /* 0x10D4 */
    u8 unk10D6[10];
#endif
        };
        /* <old names>: the old struct, until no file uses its names (old_names/drawobjfull.h) */
        struct {
#include "old_names/drawobjfull.h"
        };
        /* </old names> */
    };
} Character;            /* 0x10E0 / 0x1100 */
#undef ACTOR
#undef ACTOR_MODEL

#ifdef VERSION_F1_PAL
/* SLES_515.89 indexes gPlayers by 0x10F0 in Scr_IfPlayerCountInRoom. The room
   stays at 0x1E2. Scr_IfOurKind reads the character at 0xBB0 and func_00682750
   reads the item in hand at 0xC8C. The NPC array is separate. */
SIZE_CHECK(Character, 0x10F0);
OFFSET_CHECK(Character, room, 0x1E2);
OFFSET_CHECK(Character, character, 0xBB0);
OFFSET_CHECK(Character, unkB98, 0xBB0);
OFFSET_CHECK(Character, unkBA0, 0xBB8);
OFFSET_CHECK(Character, handItem, 0xC8C);
OFFSET_CHECK(Character, unkC7C, 0xC8C);
#else
SIZE_CHECK(Character, CHARACTER_SIZE);
#endif

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > character.h */
#ifndef CHARACTER_H
#define CHARACTER_H

#include "actor.h"

/* What characters and NPCs both have (0x000 to 0xDA1): an actor's members, then a person's (person_fields.h). Code that
   works on either takes a Person * and is passed &c->person. */
#define ACTOR Person
#define ACTOR_MODEL ObjModel
typedef struct Person {
    union {
        Actor actor;                 /* the members every actor has, as one type */
        struct {
#include "actor_fields.h"
#include "person_fields.h"
        };
    };
} Person;
#undef ACTOR
#undef ACTOR_MODEL

/* A character someone plays: ours, the other players', and the partners the computer runs. Eight of them, four players
   and four spare, in gPlayers. The end of the struct is the computer partner's thinking (SINGLE.BIN). */
#define ACTOR Character
typedef struct Character {
#define ACTOR_MODEL ObjModel
    union {
        Actor actor;                 /* the members every actor has, as one type */
        Person person;               /* and every person (character or NPC) */
        struct {
#include "actor_fields.h"
#include "person_fields.h"
    u8 itemA;                        /* 0xDA2 / 0xDA6: the item of itemEvents */
    u8 itemB;                        /* 0xDA3 / 0xDA7: the other one, or its holder */
    u8 itemHolder;                   /* 0xDA4 / 0xDA8 */
    u8 unkDA5;                       /* 0xDA5 / 0xDA9 */
    u8 lastRequest;                  /* 0xDA6 / 0xDAA: (online) the last request's number */
    u8 requestId;                    /* 0xDA7 / 0xDAB: (online) the current request */
    s8 talk;                         /* 0xDA8 / 0xDAC: (players) wants to ad-lib */
    s8 talkCmd;                      /* 0xDA9 / 0xDAD: which (D_0023AFA8 / D_0023AFB0) */
    s16 unkDAA;                      /* 0xDAA / 0xDAE: 1 while picked talk waits for its time */
#ifdef VERSION_F1
    s8 others[4];                    /* 0xDAC (File 1 only): (players) the other players' characters (-1: none) */
#else
    u16 others[4];                   /* 0xDB0 (File 2 only): (players) the other players' characters (0xFF: none) */
    u16 othersModel[4];              /* 0xDB8 (File 2 only): and the NPC model + 1 each has (0: none) */
#endif
    s32 talkWait;                    /* 0xDB0 / 0xDC0: frames before it may talk again */
    s32 talkEntry;                   /* 0xDB4 / 0xDC4: the talk entry it says */
    union {
        u8 unkDB8[0x4];
        struct {
            s32 unk_DB8;             /* 0xDB8 / 0xDC8 */
        };
    };
    s16 talkTime;                    /* 0xDBC / 0xDCC: frames left of the speech */
    s16 unkDBE;                      /* 0xDBE / 0xDCE */
    s8 talkPicked;                   /* 0xDC0 / 0xDD0 */
    s8 unkDC1;                       /* 0xDC1 / 0xDD1 */
    s16 listener;                    /* 0xDC2 / 0xDD2: who it talks to: a character, or an NPC's model + 1 (-1) */
    s8 unkDC4;                       /* 0xDC4 / 0xDD4 */
    s8 keepListener;                 /* 0xDC5 / 0xDD5: while within 300 */
    s8 unkDC6;                       /* 0xDC6 / 0xDD6 */
    s8 listenerPlayer;               /* 0xDC7 / 0xDD7: the player number it talks to, else -1 (an NPC) */
    s32 hasTalked;                   /* 0xDC8 / 0xDD8 */
    s32 talkGap;                     /* 0xDCC / 0xDDC: frames between its last two talks */
    s32 sinceTalk;                   /* 0xDD0 / 0xDE0: frames since it last talked */
    s32 unkDD4;                      /* 0xDD4 / 0xDE4 */
    u8 unkDD8[0x80];
    f32 eyes[4][2][9];               /* 0xE58 / 0xE68: the eyes' drift (3 used of each 9) */
    Ctrl ctrl;                       /* 0xF78 / 0xF88: (players) the controls */
    s16 cutStick;                    /* 0xFA8 / 0xFB8: (players) the stick's angle when the camera cut */
    s8 keepDirection;                /* 0xFAA / 0xFBA: (players) keep walking the old way since the cut */
    u8 unkFAB;
    s32 unkFAC;                      /* 0xFAC / 0xFBC: (players, online) */
#ifdef VERSION_F2
    f32 aimBlendSpeed;               /* 0xFC0 (File 2 only): what aimBlend grows by a frame */
    f32 aimBlend;                    /* 0xFC4 (File 2 only): how far the aim's motion is blended in */
    u16 aimWait;                     /* 0xFC8 (File 2 only): frames the aim step waits, set as the weapon comes up */
#endif
    u8 unk_FB0[VER(0x4, 0x6)];
    u8 held;                         /* 0xFB4 / 0xFD0: what it holds for others, 0xFF nothing */
    u8 unkFB5[0x2];
    u8 way;                          /* 0xFB7 / 0xFD3: how it moves (Npc_StepWay) */
    u8 wayStep;                      /* 0xFB8 / 0xFD4 */
    u8 unkFB9[0x13];
    u8 unkFCC;                       /* 0xFCC / 0xFE8 */
    u8 unkFCD[7];
    s16 unkFD4;                      /* 0xFD4 / 0xFF0 */
    u8 unkFD6[6];
#ifdef VERSION_F2
    u8 followDistance[0x4];               /* File 2 reads the way point at 0xFFC */
#endif
    f32 walkGoal[3];                 /* 0xFDC / 0xFFC: (way 1) where it walks to */
#ifdef VERSION_F1
    u8 unk_FE8[0x8];
    u8 isNpc;                        /* 0xFF0 (File 1 only): (players) a computer-controlled partner */
#else
    u8 f2_unk1008[0x5];
#endif
    u8 unkFF1;                       /* 0xFF1 / 0x100D */
    u8 unkFF2[2];                    /* 0xFF2 / 0x100E */
    u16 goal;                        /* 0xFF4 / 0x1010: (partners) what it is about */
    u16 prevGoal;                    /* 0xFF6 / 0x1012 */
    u16 aiStep;                      /* 0xFF8 / 0x1014: (partners) the moving step it runs */
    u16 prevAiStep;                  /* 0xFFA / 0x1016 */
    u8 thinkStep[4];                 /* 0xFFC / 0x1018: (partners) the thinking step's state */
    u16 thinkTimer[4];               /* 0x1000 / 0x101C */
    u8 moveSubStep[4];               /* 0x1008 / 0x1024: (partners) the moving step's state */
    s8 waitPlace;                    /* 0x100C / 0x1028: (partners) the place they wait at */
    s8 goalPlace;                    /* 0x100D / 0x1029: the place it heads for */
    s8 nextPlace;                    /* 0x100E / 0x102A: the place it goes to next */
    s8 prevNextPlace;                /* 0x100F / 0x102B */
    f32 goalPos[3];                  /* 0x1010 / 0x102C: where it heads */
    f32 nextPos[3];                  /* 0x101C / 0x1038: nextPlace's point */
    f32 prevNextPos[3];              /* 0x1028 / 0x1044 */
    s32 unk1034;                     /* 0x1034 / 0x1050 */
    u16 wantHeading;                 /* 0x1038 / 0x1054 */
    u8 wayBusy;                      /* 0x103A / 0x1056: (partners) 1 while a way's move runs (set as it starts, cleared
                                        as it ends); dispatch_single_waypoint_action keeps the way until it is 0 */
    u8 moveReason;                   /* 0x103B / 0x1057: (partners) which table Partner_RunMoveReason takes
                                        moveEntry from: 2 dispatch_reason2_behavior, 3 dispatch_reason3_behavior,
                                        1 and 4-6 the control primitives */
    u8 unk103C[0x2];
    u8 unk103E;                      /* 0x103E / 0x105A: an index into D_0083952C */
    u8 moveEntry;                    /* 0x103F / 0x105B: (partners) the entry of that table, set by
                                        start_single_actor_action_three_behavior */
    u16 stepLimit;                   /* 0x1040 / 0x105C: a step's frame limit */
    u16 countdown;                   /* 0x1042 / 0x105E: (partners) counts down to 0: how many more times a sub-step
                                        repeats its table entry 2, or frames a thinking step waits */
    u16 stepFrames;                  /* 0x1044 / 0x1060: a step's frame count */
    u8 unk1046[0x2];
    u32 aiFlags;                     /* 0x1048 / 0x1064 */
    u8 unk_104C[6];
    u16 unk1052;                     /* 0x1052 / 0x106E */
    /* 0x1054 / 0x1070: how it moves (1, 2, 8, 9: climbing...); the zone in the high byte */
    u16 moveWay;
    u16 unk1056;                     /* 0x1056 / 0x1072 */
    u16 goalRoom;                    /* 0x1058 / 0x1074: the room it heads for */
    s8 navResult;                      /* 0x105A / 0x1076 */
    u8 unk105B;                      /* 0x105B / 0x1077 */
    u8 unk105C[0x4];
    s32 unk1060;                     /* 0x1060 / 0x107C: frames left */
    u8 unk1064;                      /* 0x1064 / 0x1080 */
    s8 searchPlace;                  /* 0x1065 / 0x1081: the place it was at when it last looked for a way */
    s8 startPlace;                   /* 0x1066 / 0x1082: waitPlace when it set out */
    s8 mode;                         /* 0x1067 / 0x1083: its D_00838860 entry */
    struct Character *watched;       /* 0x1068 / 0x1084: the character it watches */
    u8 dangerNear;                   /* 0x106C / 0x1088: how near the nearest dangerous enemy is (0 to 2, 3 none) */
    u8 prevDangerNear;               /* 0x106D / 0x1089 */
    s8 dangerEnemy;                  /* 0x106E / 0x108A: that enemy (gEnemyPool index, -1 none) */
    u8 prevMotionKind;               /* 0x106F / 0x108B: motionKind last frame */
    u16 holdTimer;                     /* 0x1070 / 0x108C */
    u16 remarkWait;                  /* 0x1072 / 0x108E: frames to the next idle remark */
    s8 unk1074;                      /* 0x1074 / 0x1090 */
    u8 unk1075;                      /* 0x1075 / 0x1091 */
    u8 unk1076;                      /* 0x1076 / 0x1092: unk1075 last frame */
    u8 inDanger;                     /* 0x1077 / 0x1093: (by gDangerRules) */
#ifdef VERSION_F2
    u8 f2_unk1094[0x4];
#endif
    u8 healthLevel;                  /* 0x1078 / 0x1098 */
    u8 prevHealthLevel;              /* 0x1079 / 0x1099 */
    u8 virusLevel;                   /* 0x107A / 0x109A */
    u8 prevVirusLevel;               /* 0x107B / 0x109B */
    u16 unk107C;                     /* 0x107C / 0x109C */
    u8 enemiesSeen;                  /* 0x107E / 0x109E: enemies in view */
    u8 prevEnemiesSeen;              /* 0x107F / 0x109F */
    u8 unk1080;                      /* 0x1080 / 0x10A0 */
    u8 unk1081;                      /* 0x1081 / 0x10A1: 1, 2 when the other partner leads */
    u8 unk1082;                      /* 0x1082 / 0x10A2: unk1075 changed */
    u8 unk1083;                      /* 0x1083 / 0x10A3 */
    u16 unk1084;                     /* 0x1084 / 0x10A4: frames weightsNow holds */
    u16 unk1086;                     /* 0x1086 / 0x10A6 */
    u16 unk1088;                     /* 0x1088 / 0x10A8 */
    u16 unk108A;                     /* 0x108A / 0x10AA */
#ifdef VERSION_F1
    u8 unk_108C[0x4];
    s32 wantItem;                    /* 0x1090 (File 1 only): (partners) an item it wants to give or use */
#else
    u8 f2_unk10AC[0x1];
    u8 wantItem;                     /* 0x10AD (File 2 only): (partners) an item it wants to give or use */
#endif
    u8 itemPlace;                    /* 0x1094 / 0x10AE: where the item is */
    u8 itemFound;                    /* 0x1095 / 0x10AF */
    u16 inventoryEvents;                     /* 0x1096 / 0x10B0 */
#ifdef VERSION_F2
    u16 f2_unk_10B2;                 /* 0x10B2 */
    u16 unk10B4;                     /* 0x10B4 (File 2 only): set: busy */
    u8 f2_unk10B6;                   /* 0x10B6 (File 2 only): (partners) the item of request 0x20 */
    u8 f2_unk10B7;
    u16 f2_unk10B8;                  /* 0x10B8 (File 2 only): (partners) frames, set when request 0x20 starts goal 8 */
    u16 unk10BA;                     /* 0x10BA (File 2 only): 0x100: no healing */
#endif
    u8 unk1098;                      /* 0x1098 / 0x10BC */
    u8 unk1099;                      /* 0x1099 / 0x10BD */
    u16 unk109A;                     /* 0x109A / 0x10BE */
    s32 unk109C;                     /* 0x109C / 0x10C0 */
    s32 unk10A0;                     /* 0x10A0 / 0x10C4 */
#ifdef VERSION_F2
    s32 f2_unk_10C8;                 /* 0x10C8 */
#endif
    u32 stuckTime;                   /* 0x10A4 / 0x10CC: frames stuck */
    s8 unk10A8;                      /* 0x10A8 / 0x10D0 */
    u8 unk10A9;                      /* 0x10A9 / 0x10D1 */
    s16 unk10AA;                     /* 0x10AA / 0x10D2 */
#ifdef VERSION_F2
    u16 f2_unk10D4;                  /* 0x10D4 (File 2 only): (partners) frames in which it does not roll to help */
    u16 f2_unk10D6;                  /* 0x10D6 (File 2 only) */
#endif
    void *modeInfo;                  /* 0x10AC / 0x10D8: &D_00838860[mode] */
    u8 weightsMode[8];               /* 0x10B0 / 0x10DC: how much each goal counts: from modeInfo, */
    u8 weightsNow[8];                /* 0x10B8 / 0x10E4: for the moment */
    u8 weightsItem[8];               /* 0x10C0 / 0x10EC: and a third set; (the name is a guess) */
    u8 weights[8];                   /* 0x10C8 / 0x10F4: their sum */
#ifdef VERSION_F2
    u8 unk10D0[4];
#else
    u8 unk10D0[4];
    u16 unk10D4;                     /* 0x10D4 */
    u8 unk10D6[10];
#endif
        };
        /* <old names>: the old struct, until no file uses its names (old_names/drawobjfull.h) */
        struct {
#include "old_names/drawobjfull.h"
        };
        /* </old names> */
    };
} Character;            /* 0x10E0 / 0x1100 */
#undef ACTOR
#undef ACTOR_MODEL

#ifdef VERSION_F1_PAL
/* SLES_515.89 indexes gPlayers by 0x10F0 in Scr_IfPlayerCountInRoom. The room
   stays at 0x1E2. Scr_IfOurKind reads the character at 0xBB0 and func_00682750
   reads the item in hand at 0xC8C. The NPC array is separate. */
SIZE_CHECK(Character, 0x10F0);
OFFSET_CHECK(Character, room, 0x1E2);
OFFSET_CHECK(Character, character, 0xBB0);
OFFSET_CHECK(Character, unkB98, 0xBB0);
OFFSET_CHECK(Character, unkBA0, 0xBB8);
OFFSET_CHECK(Character, handItem, 0xC8C);
OFFSET_CHECK(Character, unkC7C, 0xC8C);
#else
SIZE_CHECK(Character, CHARACTER_SIZE);
#endif

#endif

#else
#ifndef CHARACTER_H
#define CHARACTER_H

#include "actor.h"

/* A character someone plays: ours, the other players', and the partners the computer runs. Eight of them, four players
   and four spare, in gPlayers. The end of the struct is the computer partner's thinking (SINGLE.BIN). */
#define ACTOR Character
typedef struct Character {
#define ACTOR_MODEL ObjModel
    union {
        struct {
#include "actor_fields.h"
#ifdef VERSION_F1_PAL
#define PAL_CHARACTER
#endif
#include "person_fields.h"
#undef PAL_CHARACTER
    u8 itemA;                        /* 0xDA2 / 0xDA6: the item of itemEvents */
    u8 itemB;                        /* 0xDA3 / 0xDA7: the other one, or its holder */
    u8 itemHolder;                   /* 0xDA4 / 0xDA8 */
    u8 unkDA5;                       /* 0xDA5 / 0xDA9 */
    u8 lastRequest;                  /* 0xDA6 / 0xDAA: (online) the last request's number */
    u8 requestId;                    /* 0xDA7 / 0xDAB: (online) the current request */
    s8 talk;                         /* 0xDA8 / 0xDAC: (players) wants to ad-lib */
    s8 talkCmd;                      /* 0xDA9 / 0xDAD: which (D_0023AFA8 / D_0023AFB0) */
    s16 unkDAA;                      /* 0xDAA / 0xDAE: 1 while picked talk waits for its time */
#ifdef VERSION_F1
    s8 others[4];                    /* 0xDAC (File 1 only): (players) the other players' characters (-1: none) */
#else
    u16 others[4];                   /* 0xDB0 (File 2 only): (players) the other players' characters (0xFF: none) */
    u16 othersModel[4];              /* 0xDB8 (File 2 only): and the NPC model + 1 each has (0: none) */
#endif
    s32 talkWait;                    /* 0xDB0 / 0xDC0: frames before it may talk again */
    s32 talkEntry;                   /* 0xDB4 / 0xDC4: the talk entry it says */
    union {
        u8 unkDB8[0x4];
        struct {
            s32 unk_DB8;             /* 0xDB8 / 0xDC8 */
        };
    };
    s16 talkTime;                    /* 0xDBC / 0xDCC: frames left of the speech */
    s16 unkDBE;                      /* 0xDBE / 0xDCE */
    s8 talkPicked;                   /* 0xDC0 / 0xDD0 */
    s8 unkDC1;                       /* 0xDC1 / 0xDD1 */
    s16 listener;                    /* 0xDC2 / 0xDD2: who it talks to: a character, or an NPC's model + 1 (-1) */
    s8 unkDC4;                       /* 0xDC4 / 0xDD4 */
    s8 keepListener;                 /* 0xDC5 / 0xDD5: while within 300 */
    s8 unkDC6;                       /* 0xDC6 / 0xDD6 */
    s8 listenerPlayer;               /* 0xDC7 / 0xDD7: the player number it talks to, else -1 (an NPC) */
    s32 hasTalked;                   /* 0xDC8 / 0xDD8 */
    s32 talkGap;                     /* 0xDCC / 0xDDC: frames between its last two talks */
    s32 sinceTalk;                   /* 0xDD0 / 0xDE0: frames since it last talked */
    u8 unkDD4[0x84];
    f32 eyes[4][2][9];               /* 0xE58 / 0xE68: the eyes' drift (3 used of each 9) */
    Ctrl ctrl;                       /* 0xF78 / 0xF88: (players) the controls */
    s16 cutStick;                    /* 0xFA8 / 0xFB8: (players) the stick's angle when the camera cut */
    s8 keepDirection;                /* 0xFAA / 0xFBA: (players) keep walking the old way since the cut */
    u8 unkFAB;
    s32 unkFAC;                      /* 0xFAC / 0xFBC: (players, online) */
#ifdef VERSION_F2
    u8 f2_unkFC0[0x8];
    s16 aimWait;                     /* 0xFC8 (File 2 only): frames the aim step waits, set as the weapon comes up */
#endif
    u8 unk_FB0[VER(0x4, 0x6)];
    u8 held;                         /* 0xFB4 / 0xFD0: what it holds for others, 0xFF nothing */
    u8 unkFB5[0x2];
    u8 way;                          /* 0xFB7 / 0xFD3: how it moves (Npc_StepWay) */
    u8 wayStep;                      /* 0xFB8 / 0xFD4 */
    u8 unkFB9[0x13];
    u8 unkFCC;                       /* 0xFCC / 0xFE8 */
    u8 unkFCD[7];
    s16 unkFD4;                      /* 0xFD4 / 0xFF0 */
    u8 unkFD6[6];
    f32 walkGoal[3];                 /* 0xFDC / 0xFF8: (way 1) where it walks to */
#ifdef VERSION_F1
    u8 unk_FE8[0x8];
    u8 isNpc;                        /* 0xFF0 (File 1 only): (players) a computer-controlled partner */
#else
    u8 f2_unk1004[0x9];
#endif
    u8 unkFF1;                       /* 0xFF1 / 0x100D */
    u8 unkFF2[2];                    /* 0xFF2 / 0x100E */
    u16 goal;                        /* 0xFF4 / 0x1010: (partners) what it is about */
    u16 prevGoal;                    /* 0xFF6 / 0x1012 */
    u16 aiStep;                      /* 0xFF8 / 0x1014: (partners) the moving step it runs */
    u16 prevAiStep;                  /* 0xFFA / 0x1016 */
    u8 thinkStep[4];                 /* 0xFFC / 0x1018: (partners) the thinking step's state */
    u16 thinkTimer[4];               /* 0x1000 / 0x101C */
    u8 moveSubStep[4];               /* 0x1008 / 0x1024: (partners) the moving step's state */
    s8 waitPlace;                    /* 0x100C / 0x1028: (partners) the place they wait at */
    s8 goalPlace;                    /* 0x100D / 0x1029: the place it heads for */
    s8 nextPlace;                    /* 0x100E / 0x102A: the place it goes to next */
    s8 prevNextPlace;                /* 0x100F / 0x102B */
    f32 goalPos[3];                  /* 0x1010 / 0x102C: where it heads */
    f32 nextPos[3];                  /* 0x101C / 0x1038: nextPlace's point */
    f32 prevNextPos[3];              /* 0x1028 / 0x1044 */
    s32 unk1034;                     /* 0x1034 / 0x1050 */
    u16 wantHeading;                 /* 0x1038 / 0x1054 */
    u8 unk103A;                      /* 0x103A / 0x1056: the moving step's state */
    u8 unk103B;                      /* 0x103B / 0x1057: the thinking step's next state */
    u8 unk103C[0x2];
    u8 unk103E;                      /* 0x103E / 0x105A: an index into D_0083952C */
    u8 unk103F;                      /* 0x103F / 0x105B */
    u16 stepLimit;                   /* 0x1040 / 0x105C: a step's frame limit */
    u16 unk1042;                     /* 0x1042 / 0x105E */
    u16 stepFrames;                  /* 0x1044 / 0x1060: a step's frame count */
    u8 unk1046[0x2];
    u32 aiFlags;                     /* 0x1048 / 0x1064 */
    u8 unk_104C[6];
    u16 unk1052;                     /* 0x1052 / 0x106E */
    /* 0x1054 / 0x1070: how it moves (1, 2, 8, 9: climbing...); the zone in the high byte */
    u16 moveWay;
    u16 unk1056;                     /* 0x1056 / 0x1072 */
    u16 goalRoom;                    /* 0x1058 / 0x1074: the room it heads for */
    s8 navResult;                      /* 0x105A / 0x1076 */
    u8 unk105B;                      /* 0x105B / 0x1077 */
    u8 unk105C[0x4];
    s32 unk1060;                     /* 0x1060 / 0x107C: frames left */
    u8 unk1064;                      /* 0x1064 / 0x1080 */
    s8 searchPlace;                  /* 0x1065 / 0x1081: the place it was at when it last looked for a way */
    s8 startPlace;                   /* 0x1066 / 0x1082: waitPlace when it set out */
    s8 mode;                         /* 0x1067 / 0x1083: its D_00838860 entry */
    struct Character *watched;       /* 0x1068 / 0x1084: the character it watches */
    u8 dangerNear;                   /* 0x106C / 0x1088: how near the nearest dangerous enemy is (0 to 2, 3 none) */
    u8 prevDangerNear;               /* 0x106D / 0x1089 */
    s8 dangerEnemy;                  /* 0x106E / 0x108A: that enemy (gEnemyPool index, -1 none) */
    u8 prevMotionKind;               /* 0x106F / 0x108B: motionKind last frame */
    u16 holdTimer;                     /* 0x1070 / 0x108C */
    u16 remarkWait;                  /* 0x1072 / 0x108E: frames to the next idle remark */
    s8 unk1074;                      /* 0x1074 / 0x1090 */
    u8 unk1075;                      /* 0x1075 / 0x1091 */
    u8 unk1076;                      /* 0x1076 / 0x1092: unk1075 last frame */
    u8 inDanger;                     /* 0x1077 / 0x1093: (by gDangerRules) */
#ifdef VERSION_F2
    u8 f2_unk1094[0x4];
#endif
    u8 healthLevel;                  /* 0x1078 / 0x1098 */
    u8 prevHealthLevel;              /* 0x1079 / 0x1099 */
    u8 virusLevel;                   /* 0x107A / 0x109A */
    u8 prevVirusLevel;               /* 0x107B / 0x109B */
    u16 unk107C;                     /* 0x107C / 0x109C */
    u8 enemiesSeen;                  /* 0x107E / 0x109E: enemies in view */
    u8 prevEnemiesSeen;              /* 0x107F / 0x109F */
    u8 unk1080;                      /* 0x1080 / 0x10A0 */
    u8 unk1081;                      /* 0x1081 / 0x10A1: 1, 2 when the other partner leads */
    u8 unk1082;                      /* 0x1082 / 0x10A2: unk1075 changed */
    u8 unk1083;                      /* 0x1083 / 0x10A3 */
    u16 unk1084;                     /* 0x1084 / 0x10A4: frames weightsNow holds */
    u16 unk1086;                     /* 0x1086 / 0x10A6 */
    u16 unk1088;                     /* 0x1088 / 0x10A8 */
    u16 unk108A;                     /* 0x108A / 0x10AA */
#ifdef VERSION_F1
    u8 unk_108C[0x4];
    s32 wantItem;                    /* 0x1090 (File 1 only): (partners) an item it wants to give or use */
#else
    u8 f2_unk10AC[0x1];
    u8 wantItem;                     /* 0x10AD (File 2 only): (partners) an item it wants to give or use */
#endif
    u8 itemPlace;                    /* 0x1094 / 0x10AE: where the item is */
    u8 itemFound;                    /* 0x1095 / 0x10AF */
    u16 inventoryEvents;                     /* 0x1096 / 0x10B0 */
#ifdef VERSION_F2
    u16 f2_unk_10B2;                 /* 0x10B2 */
    u16 unk10B4;                     /* 0x10B4 (File 2 only): set: busy */
    u8 f2_unk10B6;                   /* 0x10B6 (File 2 only): (partners) the item of request 0x20 */
    u8 f2_unk10B7;
    u16 f2_unk10B8;                  /* 0x10B8 (File 2 only): (partners) frames, set when request 0x20 starts goal 8 */
    u16 unk10BA;                     /* 0x10BA (File 2 only): 0x100: no healing */
#endif
    u8 unk1098;                      /* 0x1098 / 0x10BC */
    u8 unk1099;                      /* 0x1099 / 0x10BD */
    u16 unk109A;                     /* 0x109A / 0x10BE */
    s32 unk109C;                     /* 0x109C / 0x10C0 */
    s32 unk10A0;                     /* 0x10A0 / 0x10C4 */
#ifdef VERSION_F2
    s32 f2_unk_10C8;                 /* 0x10C8 */
#endif
    u32 stuckTime;                   /* 0x10A4 / 0x10CC: frames stuck */
    s8 unk10A8;                      /* 0x10A8 / 0x10D0 */
    u8 unk10A9;                      /* 0x10A9 / 0x10D1 */
    s16 unk10AA;                     /* 0x10AA / 0x10D2 */
#ifdef VERSION_F2
    u16 f2_unk10D4;                  /* 0x10D4 (File 2 only): (partners) frames in which it does not roll to help */
    u16 f2_unk10D6;                  /* 0x10D6 (File 2 only) */
#endif
    void *modeInfo;                  /* 0x10AC / 0x10D8: &D_00838860[mode] */
    u8 weightsMode[8];               /* 0x10B0 / 0x10DC: how much each goal counts: from modeInfo, */
    u8 weightsNow[8];                /* 0x10B8 / 0x10E4: for the moment */
    u8 weightsItem[8];               /* 0x10C0 / 0x10EC: and a third set; (the name is a guess) */
    u8 weights[8];                   /* 0x10C8 / 0x10F4: their sum */
#ifdef VERSION_F2
    u8 unk10D0[4];
#else
    u8 unk10D0[4];
    u16 unk10D4;                     /* 0x10D4 */
    u8 unk10D6[10];
#endif
        };
        /* <old names>: the old struct, until no file uses its names (old_names/drawobjfull.h) */
        struct {
#include "old_names/drawobjfull.h"
        };
        /* </old names> */
    };
} Character;            /* 0x10E0 / 0x1100 */
#undef ACTOR
#undef ACTOR_MODEL

#ifdef VERSION_F1_PAL
/* SLES_515.89 indexes D_00476DD0 by 0x10F0 in Scr_IfPlayerCountInRoom. The room
   stays at 0x1E2. Scr_IfOurKind reads the character at 0xBB0 and func_00682750
   reads the item in hand at 0xC8C. The NPC array is separate. */
SIZE_CHECK(Character, 0x10F0);
OFFSET_CHECK(Character, room, 0x1E2);
OFFSET_CHECK(Character, character, 0xBB0);
OFFSET_CHECK(Character, unkB98, 0xBB0);
OFFSET_CHECK(Character, unkBA0, 0xBB8);
OFFSET_CHECK(Character, handItem, 0xC8C);
OFFSET_CHECK(Character, unkC7C, 0xC8C);
#else
SIZE_CHECK(Character, CHARACTER_SIZE);
#endif

#endif

#endif
