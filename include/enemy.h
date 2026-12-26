#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > enemy.h */
#ifndef ENEMY_H
#define ENEMY_H

#include "actor.h"
#include "world_state.h"

/* Four line ends around an enemy, one on each side along x and z, for the wall probes. The u128 view copies them
   16 bytes at a time. */
typedef union {
    f32 p[4][3];
    u128 q[3];
} CardinalPts;

/* The models, textures and motions loaded for the room's enemies (and NPCs): 16 model slots,
   16 texture slots and 4 motion buffers, shared by every object of a kind and counted. A slot's
   flags say what holds it: 1 the room, 2 (flag 0x40000000), 4 the scenario (0x80000000). Group
   1 is the texture id range 0x1200.., group 2 0x1400... */

typedef struct {
    u8 refs;            /* 0x0 */
    s8 index;           /* 0x1 */
    u8 unk2;
    u8 flags;           /* 0x3 */
    Slot1468 *model;    /* 0x4 */
    u8 group;           /* 0x8 */
    u8 unk9;
    u16 id;             /* 0xA: model id (| 0x8000: the _N variant) */
} EnemyModel;           /* 0xC */

typedef struct {
    u8 refs;            /* 0x00 */
    u8 unk1;
    s16 tex[6];         /* 0x02: texture ids (-1 ends) */
    u8 index;           /* 0x0E */
    u8 flags;           /* 0x0F */
    u8 group;           /* 0x10 */
    u8 unk11;
    u16 id;             /* 0x12 */
} EnemyTex;             /* 0x14 */

typedef struct {
    u8 used;            /* 0x0 */
    s8 index;           /* 0x1 */
    s16 sub;            /* 0x2 */
    EnemyMotions *buf;  /* 0x4: 0x1000 bytes */
    u16 type;           /* 0x8: the enemy type */
    s16 unkA;           /* 0xA */
    u16 kind;           /* 0xC: its motion file */
    u16 unkE;
} EnemyMotionSlot;      /* 0x10 */

extern EnemyMotionSlot gMotionCache[4];
extern EnemyModel gModelCache[0x10];
extern EnemyTex gTextureSetCache[0x10];

/* An enemy type's variants: what they need (gThingKinds[type].defs[variant]). */
typedef struct {
    u8 model;           /* 0x0 */
    u8 tex;             /* 0x1 */
    u8 unk2;            /* 0x2: (0xFF: no motions) */
    u8 unk3;
    u8 shared;          /* 0x4 */
    u8 unk5;
    u8 unk6;            /* 0x6 */
    s8 variant;         /* 0x7 */
    f32 scale;          /* 0x8 */
    s8 unkC;            /* 0xC: passed to Zone_IsNearCamera */
    s8 hasData;         /* 0xD: has its own character data block */
    s16 data;           /* 0xE: which (D_00358310[0][data], block data + 5) */
} ThingDef;             /* 0x10 */

typedef struct {
    ThingDef *defs;
    u32 unk4;
} ThingKind;

extern ThingKind gThingKinds[];      /* (SUBMAIN.BIN) by enemy type */

/* The enemy kinds the room's enemy sets use, for the enemy groups (two in File 1, three in File 2; kinds and the
   motion file of each); prev* are the lists before. */
typedef struct {
    s32 kinds[VER(2, 3)][32];       /* 0x000 */
    s32 models[VER(2, 3)][32];      /* 0x100 (File 2: 0x180) */
    s32 prevKinds[VER(2, 3)][32];   /* 0x200 (File 2: 0x300) */
    s32 prevModels[VER(2, 3)][32];  /* 0x300 (File 2: 0x480) */
} RoomEnemyKinds;

/* A place an enemy can appear at, and what is remembered about that enemy while it is not in the room. The scenario's
   256 rows are gEnemySets; an Enemy points back at its row with Enemy.set. Online, every player keeps the same rows. */
typedef struct {
    u8 index;           /* 0x00: its row */
    u8 obj;             /* 0x01: its enemy now (0xFF: none) */
    u8 type;            /* 0x02: the enemy type */
    u8 variant;         /* 0x03: which of the type's variants (ThingKind.defs) */
    u8 flag;            /* 0x04: its group: scripts pick enemies by it (copied to Enemy.group) */
    u8 unk5;
    u8 unk6;
    union { u8 target; u8 unk7; };  /* 0x07: who it goes for: & 0xF the number, 0x80 an NPC */
    s32 rot[2];         /* 0x08 */
    s32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C: -1 dead */
    s16 maxHp;          /* 0x1E */
    union { u8 posture; u8 unk20; };  /* 0x20: Enemy.posture */
    s8 unk21;
    u8 room;            /* 0x22 */
    union {
        struct {
            u8 unk23a;
            s8 place;   /* 0x24: which of the room's places it comes in at */
            u8 unk25;
        };
        u8 unk23[3];
    };
    u8 always;          /* 0x26: placed whatever the scenario */
    u8 unk27[2];
    u8 unk29;
    union {
        u8 hiddenStep;  /* 0x2A: (hidden enemies) the step of action 5 + 1; 0 not hidden. Told to the other players */
        u8 owner;       /* 0x2A: (types 0x33 and 0x35) the id that owns it, as room scripts give it (Enemy.unkC2B) */
    };
    union { u8 scripted; u8 unk2B; };  /* 0x2B: Enemy.scripted */
    u8 unk2C;
    union { u8 groupNumber; u8 unk2D; };  /* 0x2D: its number among the rows that share flag */
    union { u8 released; u8 unk2E; };  /* 0x2E: a waiting enemy may start */
    union { u8 params[10]; u8 unk2F[10]; };  /* 0x2F: Enemy.params */
    union { u8 scriptStep; u8 unk39; };  /* 0x39: (zombies) how many script commands it has run; it runs them
                                           again to pick up where it left off (Enemy.unkD7B) */
    union { s8 routeGroup; u8 unk3A; };  /* 0x3A: Enemy.routeGroup */
    union {
        struct {
            u8 unk3Ba[5];    /* (0x3C and 0x3E: two s16 a message carries) */
            u8 routeNode; /* 0x40: the route node it was at (0xFF: off its route) */
        };
        u8 unk3B[0x41 - 0x3B];
    };
    union { u8 startDelay; u8 unk41; };  /* 0x41: seconds it waits once released */
    u8 unk42;           /* 0x42: D_006FB4E0 row */
    union {
        struct {
            u8 unk43a;
            u8 respawn;   /* 0x44: after it dies: 1 it fades out and later comes back at one of the room's respawn
                             points; 2 (two of File 2's respawn steps) it never comes back; 0 the body stays
                             where it fell and gets up again when its set's timer allows (the dog:
                             Dog_StartDown, Dog_LieDownAndTwitch) */
        };
        u8 unk43[2];
    };
    union { u8 dead; u8 unk45; };  /* 0x45: 1 dead, so not placed again (& 0x10 while its timer runs) */
    u8 unk46;           /* 0x46: Enemy.unk4 */
    u8 unk47;           /* 0x47: Enemy.unk5 */
    u8 unk48;
    u8 unk49;
    union { u8 sightRangeRow; u8 unk4A; };  /* 0x4A: rows of gEnemySightRanges (distances) */
    u8 unk4B;           /* 0x4B: (the same) Enemy.unkBD0 */
    union { u8 sightAngleRow; u8 unk4C; };  /* 0x4C: row of gEnemySightAngles (angles) */
    u8 unk4D;           /* 0x4D: row of gEnemySecondaryAngles (angles): Enemy.unkC90 */
    u8 unk4E;
    u8 unk4F;
    union { u8 waitRow; u8 unk50; };  /* 0x50: Enemy.waitRow */
    u8 unk51;
    u8 unk52;
    union { u8 speedRow; u8 unk53; };  /* 0x53: Enemy.speedRow */
    union { u8 turnRow; u8 unk54; };  /* 0x54: row of gEnemyTurnSpeeds and gEnemyRouteTurnSpeeds */
    u8 unk55;
    u8 unk56;
    u8 scale[3];        /* 0x57: % (0: the type's) */
    union { u8 targetChoice; u8 unk5A; };  /* 0x5A: Enemy.targetChoice */
    u8 unk5B[0x60 - 0x5B];
} EnemySet;             /* 0x60 */

/* The scenario's enemy sets, one row per place an enemy can appear at. */
extern EnemySet gEnemySets[0x100];

/* The NPC models a scenario loads (0xFFFF: none). */
typedef struct {
    u16 model;
    u16 unk2;
} NpcModel;

extern NpcModel D_0048A010[][4];    /* per scenario */

extern RoomEnemyKinds gRoomEnemyKinds;

/* A push on an enemy. */
#pragma pack(2)
typedef struct {
    s16 v;              /* 0x00 */
    union {
        u8 unk2[0x4];
        struct {
#ifdef VERSION_F2
            u8 unk_CFA[4];
#else
            u8 unkCFA;               /* 0xCFA */
            u8 unk_CFB[3];
#endif
        };
    };
    f32 unk6;           /* 0x06 */
    u8 unkA[2];
    f32 unkD04;                      /* 0xD04 / 0xD1C */
    u8 unkD08[1];
    u8 arg;             /* 0x11 */
} ThingPush;            /* 0x12 */
#pragma pack()

/* An enemy in the room, set up from its row of gEnemySets. The pool is gEnemyPool. From 0xCD8 (0xCF0) on each enemy
   type uses the bytes its own way, so a member there may mean something else for another type. */
#define ACTOR Enemy
/* <old names> */
/* </old names> */
typedef struct Enemy {
#define ACTOR_MODEL Slot1468
    union {
        Actor actor;                 /* the members every actor has, as one type */
        struct {
#include "actor_fields.h"

#ifdef VERSION_F2
    u8 unk_B1C[2];
    s8 f2_unkB1E;                    /* 0xB1E */
    u8 f2_unkB1F;                    /* 0xB1F */
    u8 unk_B20[20];
#elif defined(VERSION_F1_PAL)
    u8 unk_B1C[0x18];                /* SLES_515.89 moves the File 1 fields after 0xB1C by 0x18 */
#endif
    u8 grabHeld;                    /* 0xB1C / 0xB34: 1 while it holds a character */
    u8 foundIndex;                  /* 0xB1D / 0xB35: a target it was offered this frame: number */
    u8 grabAnswer;                   /* 0xB1E / 0xB36: (holding a player) how the player's struggle goes */
    u8 hitWhere;                     /* 0xB1F / 0xB37: 8: where the hit landed (the name is a guess) */
    u8 grabKind;                    /* 0xB20 / 0xB38: (holding a player) which hold it is */
    u8 unkB21[3];
    void *found;                     /* 0xB24 / 0xB3C: the target it was offered */
    f32 carryMove[3];                /* 0xB28 / 0xB40: moved by this while moveFlags has 0x20 */
    u8 unkB34[3];
    u8 unkB37;                       /* 0xB37 / 0xB4F */
    u8 unkB38[80];
    s32 unkB88;                      /* 0xB88 / 0xBA0 */
    u8 unk_B8C[4];
    s32 unkB90;                      /* 0xB90 / 0xBA8 */
    u8 unkB94[4];
    u8 set;                          /* 0xB98 / 0xBB0: its row of gEnemySets */
    u8 unkB99;                       /* 0xB99 / 0xBB1: second key of its .epp respawn point (params[9] the first) */
    u8 always;                       /* 0xB9A / 0xBB2: from its set; set, it may walk any route group
                                        (Enemy_UpdateRouteGoal); at 1 it sends its scenario
                                        message once online (Enemy_SendScenarioMessageOnce) */
    u8 unkB9B;                       /* 0xB9B / 0xBB3 */
    u8 scripted;                     /* 0xB9C / 0xBB4: 1: it picks no target and tells nobody online */
    s8 routeGroup;                   /* 0xB9D / 0xBB5: which routes it walks */
    u8 unkB9E;                       /* 0xB9E / 0xBB6 */
    s8 unkB9F;                       /* 0xB9F / 0xBB7 */
    u8 nextStep;                     /* 0xBA0 / 0xBB8: the step its wait leads to */
    u8 speedRow;                     /* 0xBA1 / 0xBB9: row of its speeds (gEnemySpeeds) */
    u8 unkBA2;
    /* 0xBA3 / 0xBBB: how it is lined up: 0 on the floor; 1, 2, 3 on walls and ceilings, climbing ... */
    u8 posture;
    u8 targetChoice;                 /* 0xBA4 / 0xBBC: 0 players only, 1 players first, 2 NPCs first */
    u8 noFloor;                      /* 0xBA5 / 0xBBD: do not put it on the floor */
    s8 unkBA6;                       /* 0xBA6 / 0xBBE */
    u8 unkBA7;                       /* 0xBA7 / 0xBBF */
    u8 unkBA8;                       /* 0xBA8 / 0xBC0 */
    u8 group;                        /* 0xBA9 / 0xBC1: its group, from its set's flag byte: scripts pick enemies
                                        by it (enemy_zone.c); nothing raises it as a flag. Name: worked out from
                                        what it does (was sceneFlag) */
    u8 unkBAA;                       /* 0xBAA / 0xBC2 */
    u8 unkBAB;
    u8 params[10];                   /* 0xBAC / 0xBC4: from its set (unk2F): each type uses them its own way */
    u8 unkBB6[4];                    /* 0xBB6 / 0xBCE */
    u16 def;                         /* 0xBBA / 0xBD2: its gThingKinds[kind].defs entry */
    f32 chaseRange;                  /* 0xBBC / 0xBD4: the distance at which it stops chasing */
    s16 unk_BC0;                     /* 0xBC0 / 0xBD8 */
    s16 unkBC2;                      /* 0xBC2 / 0xBDA */
    u8 unkBC4[8];
    f32 sightRange;                  /* 0xBCC / 0xBE4: from its set's unk4A (gEnemySightRanges) */
    f32 unkBD0;                      /* 0xBD0 / 0xBE8: a second range (its set's unk4B), passed beside it */
    f32 targetDist;                  /* 0xBD4 / 0xBEC */
#ifdef VERSION_F2
    f32 f2_unkBF0;                   /* 0xBF0 (File 2 only): Enemy_SetUpFromSet starts it at 1.0 */
#endif
    s16 targetAngle;                 /* 0xBD8 / 0xBF4: its target's direction from its heading */
    s16 turnSpeed;                   /* 0xBDA / 0xBF6 */
    s16 turnSpeed2;                  /* 0xBDC / 0xBF8: while running away or on a route */
    u8 unkBDE[VER(0xA, 0x2)];
    u8 prevAct[4];                   /* 0xBE8 / 0xBFC: act before this action */
#ifdef VERSION_F1
    u8 unkBEC[0xC];
#endif
    s16 interest[2][10];             /* 0xBF8 / 0xC00: per player ([0]) and NPC ([1]): how much it wants them */
#ifdef VERSION_F2
    u8 f2_unkC28[0x15];
#endif
    s8 unkC20;                       /* 0xC20 / 0xC3D */
    s8 unkC21;                       /* 0xC21 / 0xC3E */
    s8 unkC22;                       /* 0xC22 / 0xC3F */
    s8 unkC23;                       /* 0xC23 / 0xC40 */
    u8 unkC24;                       /* 0xC24 / 0xC41 */
    u8 targetIsNpc;                  /* 0xC25 / 0xC42 */
    u8 targetIndex;                  /* 0xC26 / 0xC43 */
    u8 unkC27;                       /* 0xC27 / 0xC44 */
    u8 unkC28;                       /* 0xC28 / 0xC45 */
    u8 unkC29;                       /* 0xC29 / 0xC46 */
    u8 unkC2A;                       /* 0xC2A / 0xC47 */
    u8 unkC2B;                       /* 0xC2B / 0xC48 */
#ifdef VERSION_F2
    /* 0xC49 (File 2 only): Enemy_SendScenarioMessageOnce has told the others */
    u8 unkC49;
#endif
    u8 toldOthers;                   /* 0xC2C / 0xC4A: (online) */
    u8 unkC2D;
    s16 knockDown;                   /* 0xC2E / 0xC4C: builds up with hits; 1000 knocks it down */
    /* 0xC30 / 0xC4E: frames it keeps the target it has before it may pick another (Enemy_ForgetTargets clears it;
       Enemy_HoldTargetForRandomFrames rolls it) */
    s16 targetHoldFrames;
#ifdef VERSION_F1
    s16 unkC32;                      /* 0xC32 (File 1 only) */
#else
    f32 wayLeft;                     /* 0xC50 (File 2 only): the distance left, where File 1 counts down unkC40 */
#endif
#ifdef VERSION_F1
    u8 unkC34[0x2];
#endif
    s8 tellOthers;                   /* 0xC36 / 0xC54: event code to send (online; -1 none) */
    u8 unkC37;                       /* 0xC37 / 0xC55 */
    union {
        u8 pickup;                   /* 0xC38 / 0xC56: the pickup it is heading for */
        u8 underfoot;                /* (Gamma Hunter) the kind of surface it stands in: 0x81 water */
    };
    u8 hasGoal;                      /* 0xC39 / 0xC57: goalPos is set */
#ifdef VERSION_F1
    u8 unkC3A[0x2];
#endif
    f32 prevTargetDist;              /* 0xC3C / 0xC58: targetDist last frame */
    f32 unkC40;                      /* 0xC40 / 0xC5C: the start frame of the next motion 0x1A */
    union {
        f32 goalPos[3];              /* 0xC44 / 0xC60: where its route leads next (Nav_GetNodePos) */
        Vec3 goalPosVec;
    };
    s16 unk_C50;                     /* 0xC50 / 0xC6C */
    s16 unkC52;                      /* 0xC52 / 0xC6E */
    u8 unkC54[2];
    u8 unkC56;                       /* 0xC56 / 0xC72 */
    u8 unkC57[9];
    f32 unkC60;                      /* 0xC60 / 0xC7C */
    u8 unkC64[2];
    s8 unkC66;                       /* 0xC66 / 0xC82 */
    u8 unkC67[1];
    f32 unkC68;                      /* 0xC68 / 0xC84 */
    u8 unkC6C[4];
    ThingVec4 postureQuat;           /* 0xC70 / 0xC8C: a quaternion: how posture turns it */
    u8 unkC80;                       /* 0xC80 / 0xC9C */
    u8 unkC81;
    u8 skipRootMotion;               /* 0xC82 / 0xC9E: 1: no root-motion move this frame (the update clears it; steps
                                        that place it themselves, such as glides and hidden waits, set it) */
    u8 targetHidden;                 /* 0xC83 / 0xC9F: its target is out of view */
    s8 unkC84;                       /* 0xC84 / 0xCA0 */
    u8 unkC85;                       /* 0xC85 / 0xCA1 */
    u8 waitRow;                      /* 0xC86 / 0xCA2: row of its random waits (D_006F7840) */
    u8 unkC87;                       /* 0xC87 / 0xCA3 */
    u8 unkC88;                       /* 0xC88 / 0xCA4 */
    u8 unkC89;                       /* 0xC89 / 0xCA5 */
    u8 unkC8A;                       /* 0xC8A / 0xCA6 */
    u8 unkC8B;                       /* 0xC8B / 0xCA7 */
    s32 sightAngle;                  /* 0xC8C / 0xCA8: half the angle it sees (its set's unk4C, gEnemySightAngles) */
    s32 unkC90;                      /* 0xC90 / 0xCAC: a second angle (its set's unk4D) */
    /* 0xC94 / 0xCB0: 1 players' aim skips it, 0x800 it has a target, 0x400 it makes no sound, 0x200 partners
       ignore it, 0x40 measures distance directly, 0x20 it has turned on someone who hit it
       (Enemy_SwitchTargetToAttacker) */
    s32 enemyFlags;
    s8 unkC98;                       /* 0xC98 / 0xCB4 */
    u8 unkC99;
    u8 node;                         /* 0xC9A / 0xCB6: the route node it is at */
    u8 nextNode;                     /* 0xC9B / 0xCB7: and goes to (0xFF none) */
    union {
        u8 unkC9C;                       /* 0xC9C / 0xCB8 */
        u8 touchingPushObject;
    };
    s8 lookTimer;                    /* 0xC9D / 0xCB9: frames to the next look at its target */
#ifdef VERSION_F1
    u8 unkC9E[0x2];
#endif
    s8 unk_CA0;                      /* 0xCA0 / 0xCBA */
    u8 unk_CA1;                      /* 0xCA1 / 0xCBB: an opacity that some types fade */
#ifdef VERSION_F1
    u8 unk_CA2;                      /* 0xCA2 */
    u8 unkCA3[1];
#endif
    f32 slideEnd[3];                 /* 0xCA4 / 0xCBC: pos to restore when the slide ends */
    f32 slideStep[3];                /* 0xCB0 / 0xCC8: per frame */
    s16 slideTime;                   /* 0xCBC / 0xCD4: frames left */
    s16 slideHeading;                /* 0xCBE / 0xCD6: the heading to restore */
    s16 slideTurn;                   /* 0xCC0 / 0xCD8: per frame */
    u8 slideAct[4];                  /* 0xCC2 / 0xCDA: act to restore */
    s16 slideTimer0;                 /* 0xCC6 / 0xCDE */
    s16 slideTimer1;                 /* 0xCC8 / 0xCE0 */
    u8 slideRun;                     /* 0xCCA / 0xCE2: 1 when the slide is long (over 200 units): it runs, not walks */
    u8 slideBlock;                   /* 0xCCB / 0xCE3: nonzero blocks a slide for the giant spider and scissortail */
    u8 color[4];                     /* 0xCCC / 0xCE4: r, g, b, opacity */
    s8 unk_CD0;                      /* 0xCD0 / 0xCE8 */
    u8 unkCD1[6];
    s8 unkCD7;                       /* 0xCD7 / 0xCEF */
    union {
        u8 unkCD8[2];                /* 0xCD8 / 0xCF0 */
        struct {
            s8 crowdFirst;           /* 0xCD8 / 0xCF0 */
            s8 crowdCount;           /* 0xCD9 / 0xCF1 */
        };
    };
    u8 unkCDA;                       /* 0xCDA / 0xCF2 */
    u8 unkCDB[1];
    f32 unkCDC;                      /* 0xCDC / 0xCF4 */
    s16 unkCE0;                      /* 0xCE0 / 0xCF8 */
    s16 unkCE2;                      /* 0xCE2 / 0xCFA */
    s16 unkCE4;                      /* 0xCE4 / 0xCFC */
    u8 unkCE6;                       /* 0xCE6 / 0xCFE */
    u8 unk_CE7;                      /* 0xCE7 / 0xCFF */
    s16 unkCE8;                      /* 0xCE8 / 0xD00 */
    s16 unkCEA;                      /* 0xCEA / 0xD02 */
    u8 unkCEC;                       /* 0xCEC / 0xD04 */
    u8 unkCED[2];
    s8 unkCEF;                       /* 0xCEF / 0xD07 */
    f32 unkCF0;                      /* 0xCF0 / 0xD08 */
    u8 unkCF4[1];
    u8 randomAttack;                 /* 0xCF5 / 0xD0D: (Queen Leech) 1 while a randomly picked attack is under way */
    s16 unkCF6;                      /* 0xCF6 / 0xD0E */
    ThingPush pushA;                 /* 0xCF8 / 0xD10 */
    ThingPush pushB;                 /* 0xD0A / 0xD22 */
    /* 0xD1C / 0xD34 */
    union {
        u8 unkD1C[0x10];
        struct {
            f32 unk_D1C;             /* 0xD1C / 0xD34 */
            u8 unkD20[3];
            u8 unkD23;               /* 0xD23 / 0xD3B */
            u8 unkD24;               /* 0xD24 / 0xD3C */
            u8 unkD25[2];
            u8 unkD27;               /* 0xD27 / 0xD3F */
            f32 unkD28;              /* 0xD28 / 0xD40 */
        };
    };
    u8 unkD2C;                       /* 0xD2C / 0xD44 */
    s8 unk_D2D;                      /* 0xD2D / 0xD45 */
    s16 unkD2E;                      /* 0xD2E / 0xD46 */
    u8 unkD30[2];
    s8 unkD32;                       /* 0xD32 / 0xD4A */
    u8 unkD33;                       /* 0xD33 / 0xD4B */
    s16 unkD34;                      /* 0xD34 / 0xD4C */
    s16 unkD36;                      /* 0xD36 / 0xD4E */
    s16 unkD38;                      /* 0xD38 / 0xD50 */
    s16 unkD3A;                      /* 0xD3A / 0xD52 */
    s16 unkD3C;                      /* 0xD3C / 0xD54 */
    s16 unkD3E;                      /* 0xD3E / 0xD56 */
    u8 unkD40;                       /* 0xD40 / 0xD58 */
    u8 unkD41[0x4];
    s8 unkD45;                       /* 0xD45 / 0xD5D */
    s16 unk_D46;                     /* 0xD46 / 0xD5E */
    s16 unkD48;                      /* 0xD48 / 0xD60 */
    s16 unk_D4A;                     /* 0xD4A / 0xD62 */
    s16 unkD4C;                      /* 0xD4C / 0xD64 */
    s16 staggerHp;                   /* 0xD4E / 0xD66: hp at which it staggers next */
    s16 unk_D50;                     /* 0xD50 / 0xD68 */
    s16 unkD52;                      /* 0xD52 / 0xD6A */
    u8 unkD54;                       /* 0xD54 / 0xD6C */
    u8 unkD55;                       /* 0xD55 / 0xD6D */
    s16 unk_D56;                     /* 0xD56 / 0xD6E */
    s8 unkD58;                       /* 0xD58 / 0xD70 */
    u8 unkD59[0x2];
    s8 unkD5B;                       /* 0xD5B / 0xD73 */
#ifdef VERSION_F2
    u8 unkD5C[6];
    u8 unkD62;                       /* 0xD7A */
    u8 unkD63[1];
    u8 f2_unkD7C;                    /* 0xD7C */
    u8 f2_unkD7D;                    /* 0xD7D */
    u8 unk_D66[3];
#else
    u8 unkD5C[2];
    s16 unkD5E;                      /* 0xD5E */
    s16 unkD60;                      /* 0xD60 */
    u8 unkD62;                       /* 0xD62 */
    u8 unkD63[2];
#endif
    u8 unkD65;                       /* 0xD65 / 0xD81 */
    u8 unkD66[0x2];
    u8 unkD68;                       /* 0xD68 / 0xD84 */
#ifdef VERSION_F1
    s8 unk_D69;                      /* 0xD69 */
    u8 unkD6A[1];
    u8 unkD6B;                       /* 0xD6B */
    u8 unkD6C;                       /* 0xD6C */
    u8 unkD6D[3];
    f32 unkD70;                      /* 0xD70 */
    f32 unkD74;                      /* 0xD74 */
    u8 unkD78;                       /* 0xD78 (File 1 only) */
#endif
#ifdef VERSION_F2
    u8 unkD79[2];
    u8 f2_unkD87;                    /* 0xD87 */
    f32 f2_unkD88;                   /* 0xD88 */
    f32 f2_unkD8C;                   /* 0xD8C */
    u8 unkD84[2];
    u8 f2_unkD92;                    /* 0xD92 */
#else
    u8 unkD79[1];
    u8 unkD7A;                       /* 0xD7A */
#endif
    u8 unkD7B;                       /* 0xD7B / 0xD93: (Zombie_RunScriptCommand) tries */
#ifdef VERSION_F2
    u8 unkD78;                       /* 0xD94 (File 2 only) */
#else
    u8 unkD7C;
#endif
    u8 standsInWater;                /* 0xD7D / 0xD95: the floor under it is kind 0x81, water (zombie.c) */
#ifdef VERSION_F1_PAL
    u8 unkD7E[0x12 + 0x8];           /* SLES_515.89 steps through gEnemyPool by 0xDB0 */
#else
    u8 unkD7E[VER(0x12, 0x1A)];
#endif
        };
        /* <old names>: the old struct, until no file uses its names (old_names/thing.h) */
        struct {
#include "old_names/thing.h"
        };
        /* </old names> */
    };
} Enemy;                /* 0xD90 / 0xDB0 */
#undef ACTOR
#undef ACTOR_MODEL
/* <old names> */
/* </old names> */

SIZE_CHECK(EnemySet, 0x60);
#ifdef VERSION_F1_PAL
SIZE_CHECK(Enemy, 0xDB0);
OFFSET_CHECK(Enemy, group, 0xBC1);
#else
SIZE_CHECK(Enemy, VER(0xD90, 0xDB0));
#endif

typedef struct {
    u8 pad0[VER(0xC32, 0xC50)];
    s16 holdTimer;
} TargetHoldView;

/* match: empty parameter list preserves u8 caller promotion in zombie files while matching s32 flag in definition. */
s32 Enemy_TakeNoticedTarget();

#endif
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > enemy.h */
#ifndef ENEMY_H
#define ENEMY_H

#include "actor.h"
#include "world_state.h"

/* Four line ends around an enemy, one on each side along x and z, for the wall probes. The u128 view copies them
   16 bytes at a time. */
typedef union {
    f32 p[4][3];
    u128 q[3];
} CardinalPts;

/* The models, textures and motions loaded for the room's enemies (and NPCs): 16 model slots,
   16 texture slots and 4 motion buffers, shared by every object of a kind and counted. A slot's
   flags say what holds it: 1 the room, 2 (flag 0x40000000), 4 the scenario (0x80000000). Group
   1 is the texture id range 0x1200.., group 2 0x1400... */

typedef struct {
    u8 refs;            /* 0x0 */
    s8 index;           /* 0x1 */
    u8 unk2;
    u8 flags;           /* 0x3 */
    Slot1468 *model;    /* 0x4 */
    u8 group;           /* 0x8 */
    u8 unk9;
    u16 id;             /* 0xA: model id (| 0x8000: the _N variant) */
} EnemyModel;           /* 0xC */

typedef struct {
    u8 refs;            /* 0x00 */
    u8 unk1;
    s16 tex[6];         /* 0x02: texture ids (-1 ends) */
    u8 index;           /* 0x0E */
    u8 flags;           /* 0x0F */
    u8 group;           /* 0x10 */
    u8 unk11;
    u16 id;             /* 0x12 */
} EnemyTex;             /* 0x14 */

typedef struct {
    u8 used;            /* 0x0 */
    s8 index;           /* 0x1 */
    s16 sub;            /* 0x2 */
    EnemyMotions *buf;  /* 0x4: 0x1000 bytes */
    u16 type;           /* 0x8: the enemy type */
    s16 unkA;           /* 0xA */
    u16 kind;           /* 0xC: its motion file */
    u16 unkE;
} EnemyMotionSlot;      /* 0x10 */

extern EnemyMotionSlot gMotionCache[4];
extern EnemyModel gModelCache[0x10];
extern EnemyTex gTextureSetCache[0x10];

/* An enemy type's variants: what they need (gThingKinds[type].defs[variant]). */
typedef struct {
    u8 model;           /* 0x0 */
    u8 tex;             /* 0x1 */
    u8 unk2;            /* 0x2: (0xFF: no motions) */
    u8 unk3;
    u8 shared;          /* 0x4 */
    u8 unk5;
    u8 unk6;            /* 0x6 */
    s8 variant;         /* 0x7 */
    f32 scale;          /* 0x8 */
    s8 unkC;            /* 0xC: passed to func_005902F0 */
    s8 hasData;         /* 0xD: has its own character data block */
    s16 data;           /* 0xE: which (D_00358310[0][data], block data + 5) */
} ThingDef;             /* 0x10 */

typedef struct {
    ThingDef *defs;
    u32 unk4;
} ThingKind;

extern ThingKind gThingKinds[];      /* (SUBMAIN.BIN) by enemy type */

/* The enemy kinds the room's enemy sets use, for the enemy groups (two in File 1, three in File 2; kinds and the
   motion file of each); prev* are the lists before. */
typedef struct {
    s32 kinds[VER(2, 3)][32];       /* 0x000 */
    s32 models[VER(2, 3)][32];      /* 0x100 (File 2: 0x180) */
    s32 prevKinds[VER(2, 3)][32];   /* 0x200 (File 2: 0x300) */
    s32 prevModels[VER(2, 3)][32];  /* 0x300 (File 2: 0x480) */
} RoomEnemyKinds;

/* A place an enemy can appear at, and what is remembered about that enemy while it is not in the room. The scenario's
   256 rows are gEnemySets; an Enemy points back at its row with Enemy.set. Online, every player keeps the same rows. */
typedef struct {
    u8 index;           /* 0x00: its row */
    u8 obj;             /* 0x01: its enemy now (0xFF: none) */
    u8 type;            /* 0x02: the enemy type */
    u8 variant;         /* 0x03: which of the type's variants (ThingKind.defs) */
    u8 flag;            /* 0x04: its group: scripts pick enemies by it (copied to Enemy.group) */
    u8 unk5;
    u8 unk6;
    union { u8 target; u8 unk7; };  /* 0x07: who it goes for: & 0xF the number, 0x80 an NPC */
    s32 rot[2];         /* 0x08 */
    s32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C: -1 dead */
    s16 maxHp;          /* 0x1E */
    union { u8 posture; u8 unk20; };  /* 0x20: Enemy.posture */
    s8 unk21;
    u8 room;            /* 0x22 */
    union {
        struct {
            u8 unk23a;
            s8 place;   /* 0x24: which of the room's places it comes in at */
            u8 unk25;
        };
        u8 unk23[3];
    };
    u8 always;          /* 0x26: placed whatever the scenario */
    u8 unk27[2];
    u8 unk29;
    union {
        u8 hiddenStep;  /* 0x2A: (hidden enemies) the step of action 5 + 1; 0 not hidden. Told to the other players */
        u8 owner;       /* 0x2A: (types 0x33 and 0x35) the id that owns it, as room scripts give it (Enemy.unkC2B) */
    };
    union { u8 scripted; u8 unk2B; };  /* 0x2B: Enemy.scripted */
    u8 unk2C;
    union { u8 groupNumber; u8 unk2D; };  /* 0x2D: its number among the rows that share flag */
    union { u8 released; u8 unk2E; };  /* 0x2E: a waiting enemy may start */
    union { u8 params[10]; u8 unk2F[10]; };  /* 0x2F: Enemy.params */
    union { u8 scriptStep; u8 unk39; };  /* 0x39: (zombies) how many script commands it has run; it runs them
                                           again to pick up where it left off (Enemy.unkD7B) */
    union { s8 routeGroup; u8 unk3A; };  /* 0x3A: Enemy.routeGroup */
    union {
        struct {
            u8 unk3Ba[5];    /* (0x3C and 0x3E: two s16 a message carries) */
            u8 routeNode; /* 0x40: the route node it was at (0xFF: off its route) */
        };
        u8 unk3B[0x41 - 0x3B];
    };
    union { u8 startDelay; u8 unk41; };  /* 0x41: seconds it waits once released */
    u8 unk42;           /* 0x42: D_006FB4E0 row */
    union {
        struct {
            u8 unk43a;
            u8 respawn;   /* 0x44: after it dies: 1 it fades out and later comes back at one of the room's respawn
                             points; 2 (two of File 2's respawn steps) it never comes back; 0 the body stays
                             where it fell and gets up again when its set's timer allows (the dog:
                             Dog_StartDown, Dog_LieDownAndTwitch) */
        };
        u8 unk43[2];
    };
    union { u8 dead; u8 unk45; };  /* 0x45: 1 dead, so not placed again (& 0x10 while its timer runs) */
    u8 unk46;           /* 0x46: Enemy.unk4 */
    u8 unk47;           /* 0x47: Enemy.unk5 */
    u8 unk48;
    u8 unk49;
    union { u8 sightRangeRow; u8 unk4A; };  /* 0x4A: rows of gEnemySightRanges (distances) */
    u8 unk4B;           /* 0x4B: (the same) Enemy.unkBD0 */
    union { u8 sightAngleRow; u8 unk4C; };  /* 0x4C: row of gEnemySightAngles (angles) */
    u8 unk4D;           /* 0x4D: row of gEnemySecondaryAngles (angles): Enemy.unkC90 */
    u8 unk4E;
    u8 unk4F;
    union { u8 waitRow; u8 unk50; };  /* 0x50: Enemy.waitRow */
    u8 unk51;
    u8 unk52;
    union { u8 speedRow; u8 unk53; };  /* 0x53: Enemy.speedRow */
    union { u8 turnRow; u8 unk54; };  /* 0x54: row of gEnemyTurnSpeeds and gEnemyRouteTurnSpeeds */
    u8 unk55;
    u8 unk56;
    u8 scale[3];        /* 0x57: % (0: the type's) */
    union { u8 targetChoice; u8 unk5A; };  /* 0x5A: Enemy.targetChoice */
    u8 unk5B[0x60 - 0x5B];
} EnemySet;             /* 0x60 */

/* The scenario's enemy sets, one row per place an enemy can appear at. */
extern EnemySet gEnemySets[0x100];

/* The NPC models a scenario loads (0xFFFF: none). */
typedef struct {
    u16 model;
    u16 unk2;
} NpcModel;

extern NpcModel D_0048A010[][4];    /* per scenario */

extern RoomEnemyKinds D_0048A810;

/* A push on an enemy. */
#pragma pack(2)
typedef struct {
    s16 v;              /* 0x00 */
    union {
        u8 unk2[0x4];
        struct {
#ifdef VERSION_F2
            u8 unk_CFA[4];
#else
            u8 unkCFA;               /* 0xCFA */
            u8 unk_CFB[3];
#endif
        };
    };
    f32 unk6;           /* 0x06 */
    u8 unkA[2];
    f32 unkD04;                      /* 0xD04 / 0xD1C */
    u8 unkD08[1];
    u8 arg;             /* 0x11 */
} ThingPush;            /* 0x12 */
#pragma pack()

/* An enemy in the room, set up from its row of gEnemySets. The pool is gEnemyPool. From 0xCD8 (0xCF0) on each enemy
   type uses the bytes its own way, so a member there may mean something else for another type. */
#define ACTOR Enemy
/* <old names> */
/* </old names> */
typedef struct Enemy {
#define ACTOR_MODEL Slot1468
    union {
        Actor actor;                 /* the members every actor has, as one type */
        struct {
#include "actor_fields.h"

#ifdef VERSION_F2
    u8 unk_B1C[2];
    s8 f2_unkB1E;                    /* 0xB1E */
    u8 f2_unkB1F;                    /* 0xB1F */
    u8 unk_B20[20];
#elif defined(VERSION_F1_PAL)
    u8 unk_B1C[0x18];                /* SLES_515.89 moves the File 1 fields after 0xB1C by 0x18 */
#endif
    u8 grabHeld;                    /* 0xB1C / 0xB34: 1 while it holds a character */
    u8 foundIndex;                  /* 0xB1D / 0xB35: a target it was offered this frame: number */
    u8 grabAnswer;                   /* 0xB1E / 0xB36: (holding a player) how the player's struggle goes */
    u8 hitWhere;                     /* 0xB1F / 0xB37: 8: where the hit landed (the name is a guess) */
    u8 grabKind;                    /* 0xB20 / 0xB38: (holding a player) which hold it is */
    u8 unkB21[3];
    void *found;                     /* 0xB24 / 0xB3C: the target it was offered */
    f32 carryMove[3];                /* 0xB28 / 0xB40: moved by this while moveFlags has 0x20 */
    u8 unkB34[3];
    u8 unkB37;                       /* 0xB37 / 0xB4F */
    u8 unkB38[80];
    s32 unkB88;                      /* 0xB88 / 0xBA0 */
    u8 unk_B8C[4];
    s32 unkB90;                      /* 0xB90 / 0xBA8 */
    u8 unkB94[4];
    u8 set;                          /* 0xB98 / 0xBB0: its row of gEnemySets */
    u8 unkB99;                       /* 0xB99 / 0xBB1: second key of its .epp respawn point (params[9] the first) */
    u8 always;                       /* 0xB9A / 0xBB2: from its set; set, it may walk any route group
                                        (Enemy_UpdateRouteGoal); at 1 it sends its scenario
                                        message once online (send_once_actor_event_from_four_scenario_tables_candidate) */
    u8 unkB9B;                       /* 0xB9B / 0xBB3 */
    u8 scripted;                     /* 0xB9C / 0xBB4: 1: it picks no target and tells nobody online */
    s8 routeGroup;                   /* 0xB9D / 0xBB5: which routes it walks */
    u8 unkB9E;                       /* 0xB9E / 0xBB6 */
    s8 unkB9F;                       /* 0xB9F / 0xBB7 */
    u8 nextStep;                     /* 0xBA0 / 0xBB8: the step its wait leads to */
    u8 speedRow;                     /* 0xBA1 / 0xBB9: row of its speeds (gEnemySpeeds) */
    u8 unkBA2;
    /* 0xBA3 / 0xBBB: how it is lined up: 0 on the floor; 1, 2, 3 on walls and ceilings, climbing ... */
    u8 posture;
    u8 targetChoice;                 /* 0xBA4 / 0xBBC: 0 players only, 1 players first, 2 NPCs first */
    u8 noFloor;                      /* 0xBA5 / 0xBBD: do not put it on the floor */
    s8 unkBA6;                       /* 0xBA6 / 0xBBE */
    u8 unkBA7;                       /* 0xBA7 / 0xBBF */
    u8 unkBA8;                       /* 0xBA8 / 0xBC0 */
    u8 group;                        /* 0xBA9 / 0xBC1: its group, from its set's flag byte: scripts pick enemies
                                        by it (enemy_zone.c); nothing raises it as a flag. Name: worked out from
                                        what it does (was sceneFlag) */
    u8 unkBAA;                       /* 0xBAA / 0xBC2 */
    u8 unkBAB;
    u8 params[10];                   /* 0xBAC / 0xBC4: from its set (unk2F): each type uses them its own way */
    u8 unkBB6[4];                    /* 0xBB6 / 0xBCE */
    u16 def;                         /* 0xBBA / 0xBD2: its gThingKinds[kind].defs entry */
    f32 chaseRange;                  /* 0xBBC / 0xBD4: the distance at which it stops chasing */
    s16 unk_BC0;                     /* 0xBC0 / 0xBD8 */
    s16 unkBC2;                      /* 0xBC2 / 0xBDA */
    u8 unkBC4[8];
    f32 sightRange;                  /* 0xBCC / 0xBE4: from its set's unk4A (gEnemySightRanges) */
    f32 unkBD0;                      /* 0xBD0 / 0xBE8: a second range (its set's unk4B), passed beside it */
    f32 targetDist;                  /* 0xBD4 / 0xBEC */
#ifdef VERSION_F2
    f32 f2_unkBF0;                   /* 0xBF0 (File 2 only): Enemy_SetUpFromSet starts it at 1.0 */
#endif
    s16 targetAngle;                 /* 0xBD8 / 0xBF4: its target's direction from its heading */
    s16 turnSpeed;                   /* 0xBDA / 0xBF6 */
    s16 turnSpeed2;                  /* 0xBDC / 0xBF8: while running away or on a route */
    u8 unkBDE[VER(0xA, 0x2)];
    u8 prevAct[4];                   /* 0xBE8 / 0xBFC: act before this action */
#ifdef VERSION_F1
    u8 unkBEC[0xC];
#endif
    s16 interest[2][10];             /* 0xBF8 / 0xC00: per player ([0]) and NPC ([1]): how much it wants them */
#ifdef VERSION_F2
    u8 f2_unkC28[0x15];
#endif
    s8 unkC20;                       /* 0xC20 / 0xC3D */
    s8 unkC21;                       /* 0xC21 / 0xC3E */
    s8 unkC22;                       /* 0xC22 / 0xC3F */
    s8 unkC23;                       /* 0xC23 / 0xC40 */
    u8 unkC24;                       /* 0xC24 / 0xC41 */
    u8 targetIsNpc;                  /* 0xC25 / 0xC42 */
    u8 targetIndex;                  /* 0xC26 / 0xC43 */
    u8 unkC27;                       /* 0xC27 / 0xC44 */
    u8 unkC28;                       /* 0xC28 / 0xC45 */
    u8 unkC29;                       /* 0xC29 / 0xC46 */
    u8 unkC2A;                       /* 0xC2A / 0xC47 */
    u8 unkC2B;                       /* 0xC2B / 0xC48 */
#ifdef VERSION_F2
    /* 0xC49 (File 2 only): send_once_actor_event_from_four_scenario_tables_candidate has told the others */
    u8 unkC49;
#endif
    u8 toldOthers;                   /* 0xC2C / 0xC4A: (online) */
    u8 unkC2D;
    s16 knockDown;                   /* 0xC2E / 0xC4C: builds up with hits; 1000 knocks it down */
    /* 0xC30 / 0xC4E: frames it keeps the target it has before it may pick another (Enemy_ForgetTargets clears it;
       Enemy_HoldTargetForRandomFrames rolls it) */
    s16 targetHoldFrames;
#ifdef VERSION_F1
    s16 unkC32;                      /* 0xC32 (File 1 only) */
#else
    f32 wayLeft;                     /* 0xC50 (File 2 only): the distance left, where File 1 counts down unkC40 */
#endif
#ifdef VERSION_F1
    u8 unkC34[0x2];
#endif
    s8 tellOthers;                   /* 0xC36 / 0xC54: event code to send (online; -1 none) */
    u8 unkC37;                       /* 0xC37 / 0xC55 */
    union {
        u8 pickup;                   /* 0xC38 / 0xC56: the pickup it is heading for */
        u8 underfoot;                /* (Gamma Hunter) the kind of surface it stands in: 0x81 water */
    };
    u8 hasGoal;                      /* 0xC39 / 0xC57: goalPos is set */
#ifdef VERSION_F1
    u8 unkC3A[0x2];
#endif
    f32 prevTargetDist;              /* 0xC3C / 0xC58: targetDist last frame */
    f32 unkC40;                      /* 0xC40 / 0xC5C: the start frame of the next motion 0x1A */
    union {
        f32 goalPos[3];              /* 0xC44 / 0xC60: where its route leads next (Nav_GetNodePos) */
        Vec3 goalPosVec;
    };
    s16 unk_C50;                     /* 0xC50 / 0xC6C */
    s16 unkC52;                      /* 0xC52 / 0xC6E */
    u8 unkC54[2];
    u8 unkC56;                       /* 0xC56 / 0xC72 */
    u8 unkC57[9];
    f32 unkC60;                      /* 0xC60 / 0xC7C */
    u8 unkC64[2];
    s8 unkC66;                       /* 0xC66 / 0xC82 */
    u8 unkC67[1];
    f32 unkC68;                      /* 0xC68 / 0xC84 */
    u8 unkC6C[4];
    ThingVec4 postureQuat;           /* 0xC70 / 0xC8C: a quaternion: how posture turns it */
    u8 unkC80;                       /* 0xC80 / 0xC9C */
    u8 unkC81;
    u8 skipRootMotion;               /* 0xC82 / 0xC9E: 1: no root-motion move this frame (the update clears it; steps
                                        that place it themselves, such as glides and hidden waits, set it) */
    u8 targetHidden;                 /* 0xC83 / 0xC9F: its target is out of view */
    s8 unkC84;                       /* 0xC84 / 0xCA0 */
    u8 unkC85;                       /* 0xC85 / 0xCA1 */
    u8 waitRow;                      /* 0xC86 / 0xCA2: row of its random waits (D_006F7840) */
    u8 unkC87;                       /* 0xC87 / 0xCA3 */
    u8 unkC88;                       /* 0xC88 / 0xCA4 */
    u8 unkC89;                       /* 0xC89 / 0xCA5 */
    u8 unkC8A;                       /* 0xC8A / 0xCA6 */
    u8 unkC8B;                       /* 0xC8B / 0xCA7 */
    s32 sightAngle;                  /* 0xC8C / 0xCA8: half the angle it sees (its set's unk4C, gEnemySightAngles) */
    s32 unkC90;                      /* 0xC90 / 0xCAC: a second angle (its set's unk4D) */
    /* 0xC94 / 0xCB0: 1 players' aim skips it, 0x800 it has a target, 0x400 it makes no sound, 0x200 partners
       ignore it, 0x40 measures distance directly, 0x20 it has turned on someone who hit it
       (Enemy_SwitchTargetToAttacker) */
    s32 enemyFlags;
    s8 unkC98;                       /* 0xC98 / 0xCB4 */
    u8 unkC99;
    u8 node;                         /* 0xC9A / 0xCB6: the route node it is at */
    u8 nextNode;                     /* 0xC9B / 0xCB7: and goes to (0xFF none) */
    union {
        u8 unkC9C;                       /* 0xC9C / 0xCB8 */
        u8 touchingPushObject;
    };
    s8 lookTimer;                    /* 0xC9D / 0xCB9: frames to the next look at its target */
#ifdef VERSION_F1
    u8 unkC9E[0x2];
#endif
    s8 unk_CA0;                      /* 0xCA0 / 0xCBA */
    u8 unk_CA1;                      /* 0xCA1 / 0xCBB: an opacity that some types fade */
#ifdef VERSION_F1
    u8 unk_CA2;                      /* 0xCA2 */
    u8 unkCA3[1];
#endif
    f32 slideEnd[3];                 /* 0xCA4 / 0xCBC: pos to restore when the slide ends */
    f32 slideStep[3];                /* 0xCB0 / 0xCC8: per frame */
    s16 slideTime;                   /* 0xCBC / 0xCD4: frames left */
    s16 slideHeading;                /* 0xCBE / 0xCD6: the heading to restore */
    s16 slideTurn;                   /* 0xCC0 / 0xCD8: per frame */
    u8 slideAct[4];                  /* 0xCC2 / 0xCDA: act to restore */
    s16 slideTimer0;                 /* 0xCC6 / 0xCDE */
    s16 slideTimer1;                 /* 0xCC8 / 0xCE0 */
    u8 slideRun;                     /* 0xCCA / 0xCE2: 1 when the slide is long (over 200 units): it runs, not walks */
    u8 slideBlock;                   /* 0xCCB / 0xCE3: nonzero blocks a slide for the giant spider and scissortail */
    u8 color[4];                     /* 0xCCC / 0xCE4: r, g, b, opacity */
    s8 unk_CD0;                      /* 0xCD0 / 0xCE8 */
    u8 unkCD1[6];
    s8 unkCD7;                       /* 0xCD7 / 0xCEF */
    union {
        u8 unkCD8[2];                /* 0xCD8 / 0xCF0 */
        struct {
            s8 crowdFirst;           /* 0xCD8 / 0xCF0 */
            s8 crowdCount;           /* 0xCD9 / 0xCF1 */
        };
    };
    u8 unkCDA;                       /* 0xCDA / 0xCF2 */
    u8 unkCDB[1];
    f32 unkCDC;                      /* 0xCDC / 0xCF4 */
    s16 unkCE0;                      /* 0xCE0 / 0xCF8 */
    s16 unkCE2;                      /* 0xCE2 / 0xCFA */
    s16 unkCE4;                      /* 0xCE4 / 0xCFC */
    u8 unkCE6;                       /* 0xCE6 / 0xCFE */
    u8 unk_CE7;                      /* 0xCE7 / 0xCFF */
    s16 unkCE8;                      /* 0xCE8 / 0xD00 */
    s16 unkCEA;                      /* 0xCEA / 0xD02 */
    u8 unkCEC;                       /* 0xCEC / 0xD04 */
    u8 unkCED[2];
    s8 unkCEF;                       /* 0xCEF / 0xD07 */
    f32 unkCF0;                      /* 0xCF0 / 0xD08 */
    u8 unkCF4[1];
    u8 randomAttack;                 /* 0xCF5 / 0xD0D: (Queen Leech) 1 while a randomly picked attack is under way */
    s16 unkCF6;                      /* 0xCF6 / 0xD0E */
    ThingPush pushA;                 /* 0xCF8 / 0xD10 */
    ThingPush pushB;                 /* 0xD0A / 0xD22 */
    /* 0xD1C / 0xD34 */
    union {
        u8 unkD1C[0x10];
        struct {
            f32 unk_D1C;             /* 0xD1C / 0xD34 */
            u8 unkD20[3];
            u8 unkD23;               /* 0xD23 / 0xD3B */
            u8 unkD24;               /* 0xD24 / 0xD3C */
            u8 unkD25[2];
            u8 unkD27;               /* 0xD27 / 0xD3F */
            f32 unkD28;              /* 0xD28 / 0xD40 */
        };
    };
    u8 unkD2C;                       /* 0xD2C / 0xD44 */
    s8 unk_D2D;                      /* 0xD2D / 0xD45 */
    s16 unkD2E;                      /* 0xD2E / 0xD46 */
    u8 unkD30[2];
    s8 unkD32;                       /* 0xD32 / 0xD4A */
    u8 unkD33;                       /* 0xD33 / 0xD4B */
    s16 unkD34;                      /* 0xD34 / 0xD4C */
    s16 unkD36;                      /* 0xD36 / 0xD4E */
    s16 unkD38;                      /* 0xD38 / 0xD50 */
    s16 unkD3A;                      /* 0xD3A / 0xD52 */
    s16 unkD3C;                      /* 0xD3C / 0xD54 */
    s16 unkD3E;                      /* 0xD3E / 0xD56 */
    u8 unkD40;                       /* 0xD40 / 0xD58 */
    u8 unkD41[0x4];
    s8 unkD45;                       /* 0xD45 / 0xD5D */
    s16 unk_D46;                     /* 0xD46 / 0xD5E */
    s16 unkD48;                      /* 0xD48 / 0xD60 */
    s16 unk_D4A;                     /* 0xD4A / 0xD62 */
    s16 unkD4C;                      /* 0xD4C / 0xD64 */
    s16 staggerHp;                   /* 0xD4E / 0xD66: hp at which it staggers next */
    s16 unk_D50;                     /* 0xD50 / 0xD68 */
    s16 unkD52;                      /* 0xD52 / 0xD6A */
    u8 unkD54;                       /* 0xD54 / 0xD6C */
    u8 unkD55;                       /* 0xD55 / 0xD6D */
    s16 unk_D56;                     /* 0xD56 / 0xD6E */
    s8 unkD58;                       /* 0xD58 / 0xD70 */
    u8 unkD59[0x2];
    s8 unkD5B;                       /* 0xD5B / 0xD73 */
#ifdef VERSION_F2
    u8 unkD5C[6];
    u8 unkD62;                       /* 0xD7A */
    u8 unkD63[1];
    u8 f2_unkD7C;                    /* 0xD7C */
    u8 f2_unkD7D;                    /* 0xD7D */
    u8 unk_D66[3];
#else
    u8 unkD5C[2];
    s16 unkD5E;                      /* 0xD5E */
    s16 unkD60;                      /* 0xD60 */
    u8 unkD62;                       /* 0xD62 */
    u8 unkD63[2];
#endif
    u8 unkD65;                       /* 0xD65 / 0xD81 */
    u8 unkD66[0x2];
    u8 unkD68;                       /* 0xD68 / 0xD84 */
#ifdef VERSION_F1
    s8 unk_D69;                      /* 0xD69 */
    u8 unkD6A[1];
    u8 unkD6B;                       /* 0xD6B */
    u8 unkD6C;                       /* 0xD6C */
    u8 unkD6D[3];
    f32 unkD70;                      /* 0xD70 */
    f32 unkD74;                      /* 0xD74 */
    u8 unkD78;                       /* 0xD78 (File 1 only) */
#endif
#ifdef VERSION_F2
    u8 unkD79[2];
    u8 f2_unkD87;                    /* 0xD87 */
    f32 f2_unkD88;                   /* 0xD88 */
    f32 f2_unkD8C;                   /* 0xD8C */
    u8 unkD84[2];
    u8 f2_unkD92;                    /* 0xD92 */
#else
    u8 unkD79[1];
    u8 unkD7A;                       /* 0xD7A */
#endif
    u8 unkD7B;                       /* 0xD7B / 0xD93: (Zombie_RunScriptCommand) tries */
#ifdef VERSION_F2
    u8 unkD78;                       /* 0xD94 (File 2 only) */
#else
    u8 unkD7C;
#endif
    u8 standsInWater;                /* 0xD7D / 0xD95: the floor under it is kind 0x81, water (zombie.c) */
#ifdef VERSION_F1_PAL
    u8 unkD7E[0x12 + 0x8];           /* SLES_515.89 steps through gEnemyPool by 0xDB0 */
#else
    u8 unkD7E[VER(0x12, 0x1A)];
#endif
        };
        /* <old names>: the old struct, until no file uses its names (old_names/thing.h) */
        struct {
#include "old_names/thing.h"
        };
        /* </old names> */
    };
} Enemy;                /* 0xD90 / 0xDB0 */
#undef ACTOR
#undef ACTOR_MODEL
/* <old names> */
/* </old names> */

SIZE_CHECK(EnemySet, 0x60);
#ifdef VERSION_F1_PAL
SIZE_CHECK(Enemy, 0xDB0);
OFFSET_CHECK(Enemy, group, 0xBC1);
#else
SIZE_CHECK(Enemy, VER(0xD90, 0xDB0));
#endif

typedef struct {
    u8 pad0[VER(0xC32, 0xC50)];
    s16 holdTimer;
} TargetHoldView;

/* match: empty parameter list preserves u8 caller promotion in zombie files while matching s32 flag in definition. */
s32 Enemy_TakeNoticedTarget();

#endif

#else
#ifndef ENEMY_H
#define ENEMY_H

#include "actor.h"

/* Four line ends around an enemy, one on each side along x and z, for the wall probes. The u128 view copies them
   16 bytes at a time. */
typedef union {
    f32 p[4][3];
    u128 q[3];
} CardinalPts;

/* The models, textures and motions loaded for the room's enemies (and NPCs): 16 model slots,
   16 texture slots and 4 motion buffers, shared by every object of a kind and counted. A slot's
   flags say what holds it: 1 the room, 2 (flag 0x40000000), 4 the scenario (0x80000000). Group
   1 is the texture id range 0x1200.., group 2 0x1400... */

typedef struct {
    u8 refs;            /* 0x0 */
    s8 index;           /* 0x1 */
    u8 unk2;
    u8 flags;           /* 0x3 */
    Slot1468 *model;    /* 0x4 */
    u8 group;           /* 0x8 */
    u8 unk9;
    u16 id;             /* 0xA: model id (| 0x8000: the _N variant) */
} EnemyModel;           /* 0xC */

typedef struct {
    u8 refs;            /* 0x00 */
    u8 unk1;
    s16 tex[6];         /* 0x02: texture ids (-1 ends) */
    u8 index;           /* 0x0E */
    u8 flags;           /* 0x0F */
    u8 group;           /* 0x10 */
    u8 unk11;
    u16 id;             /* 0x12 */
} EnemyTex;             /* 0x14 */

typedef struct {
    u8 used;            /* 0x0 */
    s8 index;           /* 0x1 */
    s16 sub;            /* 0x2 */
    EnemyMotions *buf;  /* 0x4: 0x1000 bytes */
    u16 type;           /* 0x8: the enemy type */
    s16 unkA;           /* 0xA */
    u16 kind;           /* 0xC: its motion file */
    u16 unkE;
} EnemyMotionSlot;      /* 0x10 */

extern EnemyMotionSlot gMotionCache[4];
extern EnemyModel gModelCache[0x10];
extern EnemyTex gTextureSetCache[0x10];

/* An enemy type's variants: what they need (gThingKinds[type].defs[variant]). */
typedef struct {
    u8 model;           /* 0x0 */
    u8 tex;             /* 0x1 */
    u8 unk2;            /* 0x2: (0xFF: no motions) */
    u8 unk3;
    u8 shared;          /* 0x4 */
    u8 unk5;
    u8 unk6;            /* 0x6 */
    s8 variant;         /* 0x7 */
    f32 scale;          /* 0x8 */
    s8 unkC;            /* 0xC: passed to func_005902F0 */
    s8 hasData;         /* 0xD: has its own character data block */
    s16 data;           /* 0xE: which (D_00358310[0][data], block data + 5) */
} ThingDef;             /* 0x10 */

typedef struct {
    ThingDef *defs;
    u32 unk4;
} ThingKind;

extern ThingKind gThingKinds[];      /* (SUBMAIN.BIN) by enemy type */

/* The enemy kinds the room's enemy sets use, for the two enemy groups (kinds and the motion
   file of each); prev* are the lists before. */
typedef struct {
    s32 kinds[2][32];   /* 0x000 */
    s32 models[2][32];  /* 0x100 */
    s32 prevKinds[2][32]; /* 0x200 */
    s32 prevModels[2][32]; /* 0x300 */
} RoomEnemyKinds;

/* A place an enemy can appear at, and what is remembered about that enemy while it is not in the room. The scenario's
   256 rows are gEnemySets; an Enemy points back at its row with Enemy.set. Online, every player keeps the same rows. */
typedef struct {
    u8 index;           /* 0x00: its row */
    u8 obj;             /* 0x01: its enemy now (0xFF: none) */
    u8 type;            /* 0x02: the enemy type */
    u8 variant;         /* 0x03: which of the type's variants (ThingKind.defs) */
    u8 flag;            /* 0x04: the scene flag it needs */
    u8 unk5;
    u8 unk6;
    union { u8 target; u8 unk7; };  /* 0x07: who it goes for: & 0xF the number, 0x80 an NPC */
    s32 rot[2];         /* 0x08 */
    s32 pos[3];         /* 0x10 */
    s16 hp;             /* 0x1C: -1 dead */
    s16 maxHp;          /* 0x1E */
    union { u8 posture; u8 unk20; };  /* 0x20: Enemy.posture */
    s8 unk21;
    u8 room;            /* 0x22 */
    union {
        struct {
            u8 unk23a;
            s8 place;   /* 0x24: which of the room's places it comes in at */
            u8 unk25;
        };
        u8 unk23[3];
    };
    u8 always;          /* 0x26: placed whatever the scenario */
    u8 unk27[2];
    u8 unk29;
    union { u8 hiddenStep; u8 owner; }; /* 0x2A */
    union { u8 scripted; u8 unk2B; };  /* 0x2B: Enemy.scripted */
    u8 unk2C;
    union { u8 groupNumber; u8 unk2D; };  /* 0x2D: its number among the rows that share flag */
    union { u8 released; u8 unk2E; };  /* 0x2E: a waiting enemy may start */
    union { u8 params[10]; u8 unk2F[10]; };  /* 0x2F: Enemy.params */
    union { u8 scriptStep; u8 unk39; };
    union { s8 routeGroup; u8 unk3A; };  /* 0x3A: Enemy.routeGroup */
    union {
        struct {
            u8 unk3Ba[5];    /* (0x3C and 0x3E: two s16 a message carries) */
            u8 routeNode; /* 0x40: the route node it was at (0xFF: off its route) */
        };
        u8 unk3B[0x41 - 0x3B];
    };
    union { u8 startDelay; u8 unk41; };  /* 0x41: seconds it waits once released */
    u8 unk42;           /* 0x42: D_006FB4E0 row */
    union {
        struct {
            u8 unk43a;
            u8 staysDead; /* 0x44: 1: once dead it stays dead */
        };
        u8 unk43[2];
    };
    union { u8 dead; u8 unk45; };  /* 0x45: 1 dead, so not placed again (& 0x10 while its timer runs) */
    u8 unk46;           /* 0x46: Enemy.unk4 */
    u8 unk47;           /* 0x47: Enemy.unk5 */
    u8 unk48;
    u8 unk49;
    union { u8 sightRangeRow; u8 unk4A; };  /* 0x4A: rows of gEnemySightRanges (distances) */
    u8 unk4B;           /* 0x4B: (the same) Enemy.unkBD0 */
    union { u8 sightAngleRow; u8 unk4C; };  /* 0x4C: row of gEnemySightAngles (angles) */
    u8 unk4D;           /* 0x4D: row of gEnemySecondaryAngles (angles): Enemy.unkC90 */
    u8 unk4E;
    u8 unk4F;
    union { u8 waitRow; u8 unk50; };  /* 0x50: Enemy.waitRow */
    u8 unk51;
    u8 unk52;
    union { u8 speedRow; u8 unk53; };  /* 0x53: Enemy.speedRow */
    union { u8 turnRow; u8 unk54; };  /* 0x54: row of gEnemyTurnSpeeds and gEnemyRouteTurnSpeeds */
    u8 unk55;
    u8 unk56;
    u8 scale[3];        /* 0x57: % (0: the type's) */
    union { u8 targetChoice; u8 unk5A; };  /* 0x5A: Enemy.targetChoice */
    u8 unk5B[0x60 - 0x5B];
} EnemySet;             /* 0x60 */

typedef struct {
    u8 unk0[0x280];
    u8 players[4][3];     /* 0x280: per player (byte 1) the room it is in */
    u8 unk28C[0x2A0 - 0x28C];
    u8 roomVariant[0x80]; /* 0x2A0: by room (gRoomVariant) */
    u8 unk320[0x3A0 - 0x320];
    struct {
        u8 unk0[6];
        u16 damageDivided;  /* 0x3A6 + 0xC * scenario: the targets (bits) whose damage is divided */
        u8 unk8[4];
    } scenario[170];    /* 0x3A0 */
    u8 unkB98[8];
    u16 areaA[0x80];    /* 0xBA0: by room */
    u16 areaB[0x80];    /* 0xCA0 */
    u16 type[2];        /* 0xDA0: each group's enemy type now (0xFFFF: none) */
    u16 sub[2];         /* 0xDA4 */
    u16 playerMotions;  /* 0xDA8: the player motion set loaded */
    u16 unkDAA;
    u16 prevType[2];    /* 0xDAC */
    u16 modelA[0x80];   /* 0xDB0: by area */
    u16 modelB[0x80];   /* 0xEB0 */
    u32 flags[0x10];    /* 0xFB0 */
} SceneEnemies;

/* The NPC models a scenario loads (0xFFFF: none). */
typedef struct {
    u16 model;
    u16 unk2;
} NpcModel;

extern NpcModel D_0048A010[][4];    /* per scenario */

extern RoomEnemyKinds D_0048A810;
extern SceneEnemies D_0048AC10;

/* A push on an enemy. */
#pragma pack(2)
typedef struct {
    s16 v;              /* 0x00 */
    union {
        u8 unk2[0x4];
        struct {
#ifdef VERSION_F2
            u8 unk_CFA[4];
#else
            u8 unkCFA;               /* 0xCFA */
            u8 unk_CFB[3];
#endif
        };
    };
    f32 unk6;           /* 0x06 */
    u8 unkA[2];
    f32 unkD04;                      /* 0xD04 / 0xD1C */
    u8 unkD08[1];
    u8 arg;             /* 0x11 */
} ThingPush;            /* 0x12 */
#pragma pack()

/* An enemy in the room, set up from its row of gEnemySets. The pool is gEnemyPool. From 0xCD8 (0xCF0) on each enemy
   type uses the bytes its own way, so a member there may mean something else for another type. */
#define ACTOR Enemy
/* <old names> */
/* </old names> */
typedef struct Enemy {
#define ACTOR_MODEL Slot1468
    union {
        struct {
#include "actor_fields.h"

#ifdef VERSION_F2
    u8 unk_B1C[2];
    s8 f2_unkB1E;                    /* 0xB1E */
    u8 f2_unkB1F;                    /* 0xB1F */
    u8 unk_B20[20];
#elif defined(VERSION_F1_PAL)
    u8 unk_B1C[0x18];                /* SLES_515.89 moves the File 1 fields after 0xB1C by 0x18 */
#endif
    u8 grabHeld;                     /* 0xB1C / 0xB34: 1 while it holds a character */
    u8 foundIndex;                   /* 0xB1D / 0xB35: a target it was offered this frame: number */
    u8 grabAnswer;                   /* 0xB1E / 0xB36: (holding a player) how the player's struggle goes */
    u8 hitWhere;                     /* 0xB1F / 0xB37: 8: where the hit landed (the name is a guess) */
    u8 grabKind;                     /* 0xB20 / 0xB38: (holding a player) which hold it is */
    u8 unkB21[3];
    void *found;                     /* 0xB24 / 0xB3C: the target it was offered */
    f32 carryMove[3];                /* 0xB28 / 0xB40: moved by this while moveFlags has 0x20 */
    u8 unkB34[3];
    u8 unkB37;                       /* 0xB37 / 0xB4F */
    u8 unkB38[80];
    s32 unkB88;                      /* 0xB88 / 0xBA0 */
    u8 unk_B8C[4];
    s32 unkB90;                      /* 0xB90 / 0xBA8 */
    u8 unkB94[4];
    u8 set;                          /* 0xB98 / 0xBB0: its row of gEnemySets */
    u8 unkB99;                       /* 0xB99 / 0xBB1: second key of its .epp respawn point (params[9] the first) */
    u8 always;                       /* 0xB9A / 0xBB2: placed whatever the room's owner; from its set */
    u8 unkB9B;                       /* 0xB9B / 0xBB3 */
    u8 scripted;                     /* 0xB9C / 0xBB4: 1: it picks no target and tells nobody online */
    s8 routeGroup;                   /* 0xB9D / 0xBB5: which routes it walks */
    u8 unkB9E;                       /* 0xB9E / 0xBB6 */
    s8 unkB9F;                       /* 0xB9F / 0xBB7 */
    u8 nextStep;                     /* 0xBA0 / 0xBB8: the step its wait leads to */
    u8 speedRow;                     /* 0xBA1 / 0xBB9: row of its speeds (gEnemySpeeds) */
    u8 unkBA2;
    /* 0xBA3 / 0xBBB: how it is lined up: 0 on the floor; 1, 2, 3 on walls and ceilings, climbing ... */
    u8 posture;
    u8 targetChoice;                 /* 0xBA4 / 0xBBC: 0 players only, 1 players first, 2 NPCs first */
    u8 noFloor;                      /* 0xBA5 / 0xBBD: do not put it on the floor */
    s8 unkBA6;                       /* 0xBA6 / 0xBBE */
    u8 unkBA7;                       /* 0xBA7 / 0xBBF */
    u8 unkBA8;                       /* 0xBA8 / 0xBC0 */
    u8 sceneFlag;                    /* 0xBA9 / 0xBC1: the scene flag it raises */
    u8 unkBAA;                       /* 0xBAA / 0xBC2 */
    u8 unkBAB;
    u8 params[10];                   /* 0xBAC / 0xBC4: from its set (unk2F): each type reads its own meaning */
    u8 unkBB6[4];                    /* 0xBB6 / 0xBCE */
    u16 def;                         /* 0xBBA / 0xBD2: its gThingKinds[kind].defs entry */
    f32 chaseRange;                  /* 0xBBC / 0xBD4: the distance at which it stops chasing */
    s16 unk_BC0;                     /* 0xBC0 / 0xBD8 */
    s16 unkBC2;                      /* 0xBC2 / 0xBDA */
    u8 unkBC4[8];
    f32 sightRange;                  /* 0xBCC / 0xBE4: from its set's unk4A (gEnemySightRanges) */
    f32 unkBD0;                      /* 0xBD0 / 0xBE8: a second range (its set's unk4B), passed beside it */
    f32 targetDist;                  /* 0xBD4 / 0xBEC */
#ifdef VERSION_F2
    f32 f2_unkBF0;                   /* 0xBF0 (File 2 only): Enemy_SetUpFromSet starts it at 1.0 */
#endif
    s16 targetAngle;                 /* 0xBD8 / 0xBF4: its target's direction from its heading */
    s16 turnSpeed;                   /* 0xBDA / 0xBF6 */
    s16 turnSpeed2;                  /* 0xBDC / 0xBF8: while running away or on a route */
    u8 unkBDE[VER(0xA, 0x2)];
    u8 prevAct[4];                   /* 0xBE8 / 0xBFC: act before this action */
#ifdef VERSION_F1
    u8 unkBEC[0xC];
#endif
    s16 interest[2][10];             /* 0xBF8 / 0xC00: per player ([0]) and NPC ([1]): how much it wants them */
#ifdef VERSION_F2
    u8 f2_unkC28[0x15];
#endif
    s8 unkC20;                       /* 0xC20 / 0xC3D */
    s8 unkC21;                       /* 0xC21 / 0xC3E */
    s8 unkC22;                       /* 0xC22 / 0xC3F */
    s8 unkC23;                       /* 0xC23 / 0xC40 */
    u8 unkC24;                       /* 0xC24 / 0xC41 */
    u8 targetIsNpc;                  /* 0xC25 / 0xC42 */
    u8 targetIndex;                  /* 0xC26 / 0xC43 */
    u8 unkC27;                       /* 0xC27 / 0xC44 */
    u8 unkC28;                       /* 0xC28 / 0xC45 */
    u8 unkC29;                       /* 0xC29 / 0xC46 */
    u8 unkC2A;                       /* 0xC2A / 0xC47 */
    u8 unkC2B;                       /* 0xC2B / 0xC48 */
#ifdef VERSION_F2
    /* 0xC49 (File 2 only): send_once_actor_event_from_four_scenario_tables_candidate has told the others */
    u8 unkC49;
#endif
    u8 toldOthers;                   /* 0xC2C / 0xC4A: (online) */
    u8 unkC2D;
    s16 knockDown;                   /* 0xC2E / 0xC4C: builds up with hits; 1000 knocks it down */
    s16 unkC30;                      /* 0xC30 / 0xC4E */
#ifdef VERSION_F1
    s16 unkC32;                      /* 0xC32 (File 1 only) */
#else
    f32 wayLeft;                     /* 0xC50 (File 2 only): the distance left, where File 1 counts down unkC40 */
#endif
#ifdef VERSION_F1
    u8 unkC34[0x2];
#endif
    s8 tellOthers;                   /* 0xC36 / 0xC54: event code to send (online; -1 none) */
    u8 unkC37;                       /* 0xC37 / 0xC55 */
    union {
        u8 pickup;                   /* 0xC38 / 0xC56: the item it is heading for */
        u8 underfoot;                /* 0xC38 / 0xC56: surface kind under it (0x81 water) */
    };
    u8 hasGoal;                      /* 0xC39 / 0xC57: goalPos is set */
#ifdef VERSION_F1
    u8 unkC3A[0x2];
#endif
    f32 prevTargetDist;              /* 0xC3C / 0xC58: targetDist last frame */
    f32 unkC40;                      /* 0xC40 / 0xC5C: the start frame of the next motion 0x1A */
    union {
        f32 goalPos[3];              /* 0xC44 / 0xC60: where its route leads next (Nav_GetNodePos) */
        Vec3 goalPosVec;
    };
    s16 unk_C50;                     /* 0xC50 / 0xC6C */
    s16 unkC52;                      /* 0xC52 / 0xC6E */
    u8 unkC54[2];
    u8 unkC56;                       /* 0xC56 / 0xC72 */
    u8 unkC57[9];
    f32 unkC60;                      /* 0xC60 / 0xC7C */
    u8 unkC64[2];
    s8 unkC66;                       /* 0xC66 / 0xC82 */
    u8 unkC67[1];
    f32 unkC68;                      /* 0xC68 / 0xC84 */
    u8 unkC6C[4];
    union { ThingVec4 postureQuat; ThingVec4 unkC70; }; /* 0xC70 / 0xC8C */
    u8 unkC80;                       /* 0xC80 / 0xC9C */
    u8 unkC81;
    union { u8 skipRootMotion; u8 unkC82; }; /* 0xC82 / 0xC9E */
    u8 targetHidden;                 /* 0xC83 / 0xC9F: its target is out of view */
    s8 unkC84;                       /* 0xC84 / 0xCA0 */
    u8 unkC85;                       /* 0xC85 / 0xCA1 */
    u8 waitRow;                      /* 0xC86 / 0xCA2: row of its random waits (D_006F7840) */
    u8 unkC87;                       /* 0xC87 / 0xCA3 */
    u8 unkC88;                       /* 0xC88 / 0xCA4 */
    u8 unkC89;                       /* 0xC89 / 0xCA5 */
    u8 unkC8A;                       /* 0xC8A / 0xCA6 */
    u8 unkC8B;                       /* 0xC8B / 0xCA7 */
    s32 sightAngle;                  /* 0xC8C / 0xCA8: half the angle it sees (its set's unk4C, gEnemySightAngles) */
    s32 unkC90;                      /* 0xC90 / 0xCAC: a second angle (its set's unk4D) */
    /* 0xC94 / 0xCB0: 0x800 it has a target, 0x400 it makes no sound, 0x200 partners ignore it, 0x40 measures
       distance directly */
    s32 enemyFlags;
    s8 unkC98;                       /* 0xC98 / 0xCB4 */
    u8 unkC99;
    u8 node;                         /* 0xC9A / 0xCB6: the route node it is at */
    u8 nextNode;                     /* 0xC9B / 0xCB7: and goes to (0xFF none) */
    union {
        u8 unkC9C;                       /* 0xC9C / 0xCB8 */
        u8 touchingPushObject;
    };
    s8 lookTimer;                    /* 0xC9D / 0xCB9: frames to the next look at its target */
#ifdef VERSION_F1
    u8 unkC9E[0x2];
#endif
    s8 unk_CA0;                      /* 0xCA0 / 0xCBA */
    u8 unk_CA1;                      /* 0xCA1 / 0xCBB: an opacity that some types fade */
#ifdef VERSION_F1
    u8 unk_CA2;                      /* 0xCA2 */
    u8 unkCA3[1];
#endif
    f32 slideEnd[3];                 /* 0xCA4 / 0xCBC: pos to restore when the slide ends */
    f32 slideStep[3];                /* 0xCB0 / 0xCC8: per frame */
    s16 slideTime;                   /* 0xCBC / 0xCD4: frames left */
    s16 slideHeading;                /* 0xCBE / 0xCD6: the heading to restore */
    s16 slideTurn;                   /* 0xCC0 / 0xCD8: per frame */
    u8 slideAct[4];                  /* 0xCC2 / 0xCDA: act to restore */
    union { s16 slideTimer0; s16 unkCC6; }; /* 0xCC6 / 0xCDE */
    union { s16 slideTimer1; s16 unkCC8; }; /* 0xCC8 / 0xCE0 */
    u8 unkCCA[1];
    u8 slideBlock;                   /* 0xCCB / 0xCE3: nonzero blocks a slide for the giant spider and scissortail */
    u8 color[4];                     /* 0xCCC / 0xCE4: r, g, b, opacity */
    s8 unk_CD0;                      /* 0xCD0 / 0xCE8 */
    u8 unkCD1[6];
    s8 unkCD7;                       /* 0xCD7 / 0xCEF */
    /* 0xCD8 / 0xCF0 */
    union {
        u8 unkCD8[2];
        struct {
            s8 crowdFirst;
            s8 crowdCount;
        };
    };
    u8 unkCDA;                       /* 0xCDA / 0xCF2 */
    u8 unkCDB[1];
    f32 unkCDC;                      /* 0xCDC / 0xCF4 */
    s16 unkCE0;                      /* 0xCE0 / 0xCF8 */
    s16 unkCE2;                      /* 0xCE2 / 0xCFA */
    s16 unkCE4;                      /* 0xCE4 / 0xCFC */
    u8 unkCE6;                       /* 0xCE6 / 0xCFE */
    u8 unk_CE7;                      /* 0xCE7 / 0xCFF */
    s16 unkCE8;                      /* 0xCE8 / 0xD00 */
    s16 unkCEA;                      /* 0xCEA / 0xD02 */
    u8 unkCEC;                       /* 0xCEC / 0xD04 */
    u8 unkCED[2];
    s8 unkCEF;                       /* 0xCEF / 0xD07 */
    f32 unkCF0;                      /* 0xCF0 / 0xD08 */
    u8 unkCF4[1];
    u8 unkCF5;                       /* 0xCF5 / 0xD0D */
    s16 unkCF6;                      /* 0xCF6 / 0xD0E */
    ThingPush pushA;                 /* 0xCF8 / 0xD10 */
    ThingPush pushB;                 /* 0xD0A / 0xD22 */
    /* 0xD1C / 0xD34 */
    union {
        u8 unkD1C[0x10];
        struct {
            f32 unk_D1C;             /* 0xD1C / 0xD34 */
            u8 unkD20[3];
            u8 unkD23;               /* 0xD23 / 0xD3B */
            u8 unkD24;               /* 0xD24 / 0xD3C */
            u8 unkD25[2];
            u8 unkD27;               /* 0xD27 / 0xD3F */
            f32 unkD28;              /* 0xD28 / 0xD40 */
        };
    };
    u8 unkD2C;                       /* 0xD2C / 0xD44 */
    s8 unk_D2D;                      /* 0xD2D / 0xD45 */
    s16 unkD2E;                      /* 0xD2E / 0xD46 */
    u8 unkD30[2];
    s8 unkD32;                       /* 0xD32 / 0xD4A */
    u8 unkD33;                       /* 0xD33 / 0xD4B */
    s16 unkD34;                      /* 0xD34 / 0xD4C */
    s16 unkD36;                      /* 0xD36 / 0xD4E */
    s16 unkD38;                      /* 0xD38 / 0xD50 */
    s16 unkD3A;                      /* 0xD3A / 0xD52 */
    s16 unkD3C;                      /* 0xD3C / 0xD54 */
    s16 unkD3E;                      /* 0xD3E / 0xD56 */
    u8 unkD40;                       /* 0xD40 / 0xD58 */
    u8 unkD41[0x4];
    s8 unkD45;                       /* 0xD45 / 0xD5D */
    s16 unk_D46;                     /* 0xD46 / 0xD5E */
    s16 unkD48;                      /* 0xD48 / 0xD60 */
    s16 unk_D4A;                     /* 0xD4A / 0xD62 */
    s16 unkD4C;                      /* 0xD4C / 0xD64 */
    s16 staggerHp;                   /* 0xD4E / 0xD66: hp at which it staggers next */
    s16 unk_D50;                     /* 0xD50 / 0xD68 */
    s16 unkD52;                      /* 0xD52 / 0xD6A */
    u8 unkD54;                       /* 0xD54 / 0xD6C */
    u8 unkD55;                       /* 0xD55 / 0xD6D */
    s16 unk_D56;                     /* 0xD56 / 0xD6E */
    s8 unkD58;                       /* 0xD58 / 0xD70 */
    u8 unkD59[0x2];
    s8 unkD5B;                       /* 0xD5B / 0xD73 */
#ifdef VERSION_F2
    u8 unkD5C[6];
    u8 unkD62;                       /* 0xD7A */
    u8 unkD63[1];
    u8 f2_unkD7C;                    /* 0xD7C */
    u8 f2_unkD7D;                    /* 0xD7D */
    u8 unk_D66[3];
#else
    u8 unkD5C[2];
    s16 unkD5E;                      /* 0xD5E */
    s16 unkD60;                      /* 0xD60 */
    u8 unkD62;                       /* 0xD62 */
    u8 unkD63[2];
#endif
    u8 unkD65;                       /* 0xD65 / 0xD81 */
    u8 unkD66[0x2];
    u8 unkD68;                       /* 0xD68 / 0xD84 */
#ifdef VERSION_F1
    s8 unk_D69;                      /* 0xD69 */
    u8 unkD6A[1];
    u8 unkD6B;                       /* 0xD6B */
    u8 unkD6C;                       /* 0xD6C */
    u8 unkD6D[3];
    f32 unkD70;                      /* 0xD70 */
    f32 unkD74;                      /* 0xD74 */
    u8 unkD78;                       /* 0xD78 (File 1 only) */
#endif
#ifdef VERSION_F2
    u8 unkD79[2];
    u8 f2_unkD87;                    /* 0xD87 */
    f32 f2_unkD88;                   /* 0xD88 */
    f32 f2_unkD8C;                   /* 0xD8C */
    u8 unkD84[2];
    u8 f2_unkD92;                    /* 0xD92 */
#else
    u8 unkD79[1];
    u8 unkD7A;                       /* 0xD7A */
#endif
    u8 unkD7B;                       /* 0xD7B / 0xD93: (Zombie_RunScriptCommand) tries */
#ifdef VERSION_F2
    u8 unkD78;                       /* 0xD94 (File 2 only) */
#else
    u8 unkD7C;
#endif
    union {
        u8 unkD7D;
        u8 standsInWater;            /* 0xD7D / 0xD95: the floor under it is kind 0x81, water */
    };
#ifdef VERSION_F1_PAL
    u8 unkD7E[0x12 + 0x8];           /* SLES_515.89 steps through gEnemyPool by 0xDB0 */
#else
    u8 unkD7E[VER(0x12, 0x1A)];
#endif
        };
        /* <old names>: the old struct, until no file uses its names (old_names/thing.h) */
        struct {
#include "old_names/thing.h"
        };
        /* </old names> */
    };
} Enemy;                /* 0xD90 / 0xDB0 */
#undef ACTOR
#undef ACTOR_MODEL
/* <old names> */
/* </old names> */

SIZE_CHECK(EnemySet, 0x60);
#ifdef VERSION_F1_PAL
SIZE_CHECK(Enemy, 0xDB0);
OFFSET_CHECK(Enemy, sceneFlag, 0xBC1);
#else
SIZE_CHECK(Enemy, VER(0xD90, 0xDB0));
#endif

typedef struct {
    u8 pad0[VER(0xC32, 0xC50)];
    s16 holdTimer;
} TargetHoldView;

/* match: empty parameter list preserves u8 caller promotion in zombie files while matching s32 flag in definition. */
s32 Enemy_TakeNoticedTarget();

#endif

#endif
