#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > person_fields.h */
/* What Character and Npc share after actor_fields.h (0xB1C to 0xDA1). Included inside those two structs only. */
#ifdef VERSION_F1_PAL
    u8 unk_B1C[0x30];
#elif defined(VERSION_F2)
    u8 unk_B1C_2;                    /* 0xB1C */
    u8 unkB1D[23];
#include "person_grab_fields.h"
    struct Character *unkB24;        /* 0xB3C */
    u8 unk_B40[12];
#else
#include "person_grab_fields.h"
    struct Character *unkB24;        /* 0xB24 */
    u8 unkB28[12];
#endif
    u8 serverAnswer;                 /* 0xB34 / 0xB4C: (online) to its request: 1 yes, 2 no */
    u8 serverAnswerTo;               /* 0xB35 / 0xB4D: (online) which request */
    u8 unkB36[0xA];
    s8 unkB40;                       /* 0xB40 / 0xB58: scripted motions run at half speed while it is set */
    u8 unkB41[0x7];
    s32 lookAtKind;                  /* 0xB48 / 0xB60: what look mode 4 looks at: 0 the point, 1 lookAtChar */
    struct Character *lookAtChar;    /* 0xB4C / 0xB64: (its bone 2, at bone 0's height + 0xB50) */
    s32 unkB50;                      /* 0xB50 / 0xB68 */
    f32 lookAtPos[3];                /* 0xB54 / 0xB6C */
    s32 lookFrames;                  /* 0xB60 / 0xB78: look mode 4's frames */
    u8 unkB64[16];
    void *unkB74;                    /* 0xB74 / 0xB8C */
    u8 unkB78[9];
    u8 unkB81;                       /* 0xB81 / 0xB99 */
    u8 unkB82[10];
    void *unkB8C;                    /* 0xB8C / 0xBA4 */
    f32 tilt;                        /* 0xB90 / 0xBA8: how far tilted to the ground (0 to 1) */
    f32 tiltStep;                    /* 0xB94 / 0xBAC: per frame */
    u8 character;                    /* 0xB98 / 0xBB0: which character it is (0 to 7 the players') */
    s8 motionGroup;                  /* 0xB99 / 0xBB1: which of the two shared motion sets */
#ifdef VERSION_F1
    u8 unkB9A;                       /* 0xB9A (File 1 only) */
#endif
    u8 condition;                    /* 0xB9B / 0xBB2: 0 fine, 1 caution, 2 danger, 3 zero */
    u8 prevCondition;                /* 0xB9C / 0xBB3 */
#ifdef VERSION_F2
    u8 isNpc;                        /* 0xBB4 (File 2 only): (players) a computer-controlled partner */
#endif
    u8 unkB9D[0x3];
    /* 0xBA0 / 0xBB8: 1 bleeding, 2 poisoned, 8 and 0x10 dying, 0x20 dead, 0x120 down, 0x800 cannot be hurt */
    s32 status;
    s32 flags;                       /* 0xBA4 / 0xBBC: 0x1000 infected for good */
    f32 motionSpeed;                 /* 0xBA8 / 0xBC0: frames its motion moves on a frame */
    s32 virus;                       /* 0xBAC / 0xBC4: the virus gauge */
#ifdef VERSION_F1
    f32 critChance;                  /* 0xBB0 (File 1 only): added to a weapon's chance of a critical hit */
#endif
    u16 npcModel;                    /* 0xBB4 / 0xBC8: (NPCs) their model + 1, 0 a player's character */
    u16 virusHold1;                  /* 0xBB6 / 0xBCA: (players) frames three medicines hold the virus back */
    u16 virusHold2;                  /* 0xBB8 / 0xBCC */
    u16 virusHold3;                  /* 0xBBA / 0xBCE */
    u8 costume;                      /* 0xBBC / 0xBD0 */
    union {
        u8 unkBBD;                       /* 0xBBD / 0xBD1 */
        u8 pushFrames;
    };
    u8 virusRate;                    /* 0xBBE / 0xBD2: (NPCs) low 3 bits: row of D_006E6BF0 */
#ifdef VERSION_F2
    u8 f2_unkBD3[0x1];
    f32 critChance;                  /* 0xBD4 (File 2 only): added to a weapon's chance of a critical hit */
#else
    u8 unk_BBF;
#endif
    f32 walkScale;                   /* 0xBC0 / 0xBD8: times the walking speed */
    f32 damageScale;                 /* 0xBC4 / 0xBDC: times the damage it does */
    s16 aimPitch;                    /* 0xBC8 / 0xBE0: (players) the gun's elevation: -0x2000 (down) to 0x2000 (up) */
    u8 unkBCA[3];                    /* 0xBCA / 0xBE2 */
    u8 aimHeight;                    /* 0xBCD / 0xBE5: where a shot goes: 0 up, 1 level, 2 down */
    s16 stickHeading;                /* 0xBCE / 0xBE6: (players) the stick's direction in the room */
    u8 unkBD0;                       /* 0xBD0 / 0xBE8: set when scripted reaction 0x2E starts */
    u8 lookMode;                     /* 0xBD1 / 0xBE9: the head's look (Char_UpdateHeadLook) */
    s16 lookTime;                    /* 0xBD2 / 0xBEA: frames left of its turn */
    s16 lookStep[2];                 /* 0xBD4 / 0xBEC: the turn per frame (x, y) */
    s16 headAngle[2];                /* 0xBD8 / 0xBF0: the head's angles (x, y) */
    s16 headAngleSet[2];             /* 0xBDC / 0xBF4: the same, as last set */
    struct Character *lookAt;        /* 0xBE0 / 0xBF8: who it looks at */
#ifdef VERSION_F1_PAL
    u8 unkBE4[4];
#else
    u8 unkBE4[VER(0xC, 0x4)];
#endif
    f32 headMtx[16];                 /* 0xBF0 / 0xC00: the head bone's matrix */
    s16 lookWait;                    /* 0xC30 / 0xC40: frames before it looks for someone else */
    u16 unk_C32;                     /* 0xC32 / 0xC42 */
    f32 moveStart[3];                /* 0xC34 / 0xC44: (going through a door) where it started */
    f32 moveSum[3];                  /* 0xC40 / 0xC50: its motion's moves since */
    s16 moveHeading;                 /* 0xC4C / 0xC5C: the heading it started on */
    union {
        u8 unkC4E[0x2];
        struct {
            s16 easeHeading;         /* 0xC4E / 0xC5E: the heading an ease began at, or its turn a frame */
        };
    };
    u16 breathTimer;                 /* 0xC50 / 0xC60 */
    u8 breathKey;                    /* 0xC52 / 0xC62 */
    u8 hasTarget;                    /* 0xC53 / 0xC63: (partners) */
    s32 targetId;                    /* 0xC54 / 0xC64: (partners) the watched character */
    u16 poisonTick;                  /* 0xC58 / 0xC68: (poison) frames to its next hurt */
    u16 poisonTime;                  /* 0xC5A / 0xC6A: (poison) frames left */
    u16 collapseWait;                /* 0xC5C / 0xC6C: frames before a dying player collapses of the virus */
    u16 deathWait;                   /* 0xC5E / 0xC6E: frames before a dying player falls */
    u16 bleedTick;                   /* 0xC60 / 0xC70: (bleeding) frames to its next hurt */
    u16 turnTime;                    /* 0xC62 / 0xC72: (infected for good) frames before it turns */
    u8 unkC64;                       /* 0xC64 / 0xC74: a joint action asked for (2 pending) */
    u8 unkC65;                       /* 0xC65 / 0xC75: which (1 to 4) */
    s16 unkC66;                      /* 0xC66 / 0xC76 */
    union {
        u8 unkC68[0xC];
        struct {
            u8 unk_C68;              /* 0xC68 / 0xC78 */
            u8 unkC69;               /* 0xC69 / 0xC79 */
            u8 unkC6A;               /* 0xC6A / 0xC7A */
            u8 unkC6B;               /* 0xC6B / 0xC7B */
            u8 unkC6C[3];
            u8 unkC6F;               /* 0xC6F / 0xC7F */
            u8 unkC70;               /* 0xC70 / 0xC80 */
            u8 unkC71[3];
        };
    };
    u8 actionAsked;                  /* 0xC74 / 0xC84: the action button asks for something */
    u8 actionAskedKind;              /* 0xC75 / 0xC85: what (1 a thing to open, 2 ...) */
    u8 actionAskedArg;               /* 0xC76 / 0xC86 */
    u8 unkC77;
    u8 pickUpAsked;                  /* 0xC78 / 0xC88: a pick-up is waiting (1; 3) */
    u8 pickUpHeight;                 /* 0xC79 / 0xC89: how it picks up (the height, 2 from someone) */
    u8 pickUpItem;                   /* 0xC7A / 0xC8A: the item it picks up */
    u8 unkC7B;
    u8 handItem;                     /* 0xC7C / 0xC8C: the item in hand (0xFF none) */
    u8 otherHandItem;                /* 0xC7D / 0xC8D: the item in the other hand */
    u8 unkC7E;                       /* 0xC7E / 0xC8E */
    u8 useItem;                      /* 0xC7F / 0xC8F: the item it uses or takes in hand */
    union {
        u8 unkC80[0x2];
        struct {
            u8 unk_C80;              /* 0xC80 / 0xC90 */
            u8 unkC81[1];
        };
    };
    u8 usedSlot;                     /* 0xC82 / 0xC92: the item used on someone this frame */
    u8 loadPlace;                    /* 0xC83 / 0xC93: where in items the thing to load the weapon with is */
    u8 items[4];                     /* 0xC84 / 0xC94: what it carries (item slots) */
    u8 extraItems[0x20];             /* 0xC88 / 0xC98: more (items 400 to 420) */
    s16 weaponKind;                  /* 0xCA8 / 0xCB8: the weapon in hand, 0 none */
    union {
        u8 unkCAA[0x6];
        struct {
            u8 loadItem;             /* 0xCAA / 0xCBA: (loading one item with another) the item */
            u8 loadWith;             /* 0xCAB / 0xCBB: and what goes in */
            u8 loadWay;              /* 0xCAC / 0xCBC: the way it is loaded: its parts start at 10 times this */
            u8 loadShown;            /* 0xCBD: (File 2) which gun's last motion plays (1, 2) */
        };
        struct {
            u8 unk_CAA;              /* 0xCAA / 0xCBA */
            u8 unkCAB;               /* 0xCAB / 0xCBB */
            u8 unkCAC[2];
            u16 unkCAE;              /* 0xCAE / 0xCBE */
        };
    };
    union {
        u8 unkCB0;                       /* 0xCB0 / 0xCC0: (Players_Update) its area; (pushing) the room object */
        u8 pushObject;
    };
    u8 unk_CB1;
    u8 sphereTime;                   /* 0xCB2 / 0xCC2: frames sphere takes to reach sphereGoal */
    u8 unkCB3[0x5];
    f32 *sphereGoal;                 /* 0xCB8 / 0xCC8 */
    f32 unk_CBC_2;                   /* 0xCBC / 0xCCC */
    f32 unkCC0;                      /* 0xCC0 / 0xCD0 */
    s16 unkCC4;                      /* 0xCC4 / 0xCD4 */
    u8 unkCC6[2];
    f32 sphereStep[3];               /* 0xCC8 / 0xCD8: per frame */
#ifdef VERSION_F1
    s16 aimPitchAdd;                 /* 0xCD4 (File 1 only): (players) added to aimPitch */
    u16 aimHeading;                  /* 0xCD6 (File 1 only): (players) the heading to the aim's target */
    s16 unkCD8;                      /* 0xCD8 (File 1 only) */
    u8 unkCDA[0x2];
#endif
    union {
        u8 aimedAt;                  /* 0xCDC / 0xCE4: the enemy set (File 2: the actor) the weapon goes
                                        up at; 0xFF for none and when an aim starts or ends */
        u8 unkCDC;
    };
    s8 struggle;                     /* 0xCDD / 0xCE5: (held) button presses still needed to get free */
    u16 wallPush;                    /* 0xCDE / 0xCE6: frames pushed against a wall */
    u8 motionSource;                 /* 0xCE0 / 0xCE8: whose motion set it plays (0xFF another character's) */
    u8 motionSourceArg;              /* 0xCE1 / 0xCE9: which set (or that character) */
    u8 motionPassed;                 /* 0xCE2 / 0xCEA: 0x80 past frame motionMark; 0x20, 0x40 ... */
    u8 motionMark;                   /* 0xCE3 / 0xCEB: a frame of the motion */
    s16 unk_CE4;                     /* 0xCE4 / 0xCEC */
    u8 unkCE6[2];
    u32 fadeColor;                   /* 0xCE8 / 0xCF0: colour it is drawn in (top byte: opacity) */
    s32 fadeStep;                    /* 0xCEC / 0xCF4 */
    s32 fadeTime;                    /* 0xCF0 / 0xCF8: frames left */
    f32 lastMove[3];                 /* 0xCF4 / 0xCFC: how far it went this frame */
#ifdef VERSION_F1
    u8 unkD00[0x4];
#endif
    void *motions2[3];               /* 0xD04 / 0xD08: (as motions) */
    u8 startingMotion;               /* 0xD10 / 0xD14: 1 while a special animation is being started */
    u8 unkD11[1];
    u16 unkD12;                      /* 0xD12 / 0xD16 */
    u16 unkD14;                      /* 0xD14 / 0xD18 */
    u16 unkD16;                      /* 0xD16 / 0xD1A */
    u16 unkD18;                      /* 0xD18 / 0xD1C */
    u8 unkD1A[14];
    s32 unkD28;                      /* 0xD28 / 0xD2C: a frame counter (-1: stopped) */
    s32 unkD2C;                      /* 0xD2C / 0xD30: another */
    union {
        u8 unkD30[0x2];
        struct {
            u16 unk_D30;             /* 0xD30 / 0xD34 */
        };
    };
    u8 fired;                        /* 0xD32 / 0xD36: it has fired since the room started */
    union {
        u8 unkD33[0x41];
        struct {
            u8 unk_D33;              /* 0xD33 / 0xD37 */
            u8 unk_D34[18];
            s8 unkD46;               /* 0xD46 / 0xD4A */
            u8 unkD47[45];
        };
    };
    f32 pushEnd[3];                  /* 0xD74 / 0xD78: where a push ends */
    f32 pushStep[3];                 /* 0xD80 / 0xD84: the push per frame */
    s16 pushEndHeading;              /* 0xD8C / 0xD90 */
    s16 pushTurn;                    /* 0xD8E / 0xD92: the turn per frame */
    u16 pushTime;                    /* 0xD90 / 0xD94: the push's frames left */
    /* 0xD92 / 0xD96: what it did with items this frame (1 took, 2 swapped, 4 combined, 0x40 used ...) */
    u16 itemEvents;
    f32 startPos[3];                 /* 0xD94 / 0xD98: where its action started */
    s16 startHeading;                /* 0xDA0 / 0xDA4 */
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > person_fields.h */
/* What Character and Npc share after actor_fields.h (0xB1C to 0xDA1). Included inside those two structs only. */
#ifdef VERSION_F1_PAL
    u8 unk_B1C[0x30];
#elif defined(VERSION_F2)
    u8 unk_B1C_2;                    /* 0xB1C */
    u8 unkB1D[23];
#include "person_grab_fields.h"
    struct Character *unkB24;        /* 0xB3C */
    u8 unk_B40[12];
#else
#include "person_grab_fields.h"
    struct Character *unkB24;        /* 0xB24 */
    u8 unkB28[12];
#endif
    u8 serverAnswer;                 /* 0xB34 / 0xB4C: (online) to its request: 1 yes, 2 no */
    u8 serverAnswerTo;               /* 0xB35 / 0xB4D: (online) which request */
    u8 unkB36[0xA];
    s8 unkB40;                       /* 0xB40 / 0xB58: scripted motions run at half speed while it is set */
    u8 unkB41[0x7];
    s32 lookAtKind;                  /* 0xB48 / 0xB60: what look mode 4 looks at: 0 the point, 1 lookAtChar */
    struct Character *lookAtChar;    /* 0xB4C / 0xB64: (its bone 2, at bone 0's height + 0xB50) */
    s32 unkB50;                      /* 0xB50 / 0xB68 */
    f32 lookAtPos[3];                /* 0xB54 / 0xB6C */
    s32 lookFrames;                  /* 0xB60 / 0xB78: look mode 4's frames */
    u8 unkB64[16];
    void *unkB74;                    /* 0xB74 / 0xB8C */
    u8 unkB78[9];
    u8 unkB81;                       /* 0xB81 / 0xB99 */
    u8 unkB82[10];
    void *unkB8C;                    /* 0xB8C / 0xBA4 */
    f32 tilt;                        /* 0xB90 / 0xBA8: how far tilted to the ground (0 to 1) */
    f32 tiltStep;                    /* 0xB94 / 0xBAC: per frame */
    u8 character;                    /* 0xB98 / 0xBB0: which character it is (0 to 7 the players') */
    s8 motionGroup;                  /* 0xB99 / 0xBB1: which of the two shared motion sets */
#ifdef VERSION_F1
    u8 unkB9A;                       /* 0xB9A (File 1 only) */
#endif
    u8 condition;                    /* 0xB9B / 0xBB2: 0 fine, 1 caution, 2 danger, 3 zero */
    u8 prevCondition;                /* 0xB9C / 0xBB3 */
#ifdef VERSION_F2
    u8 isNpc;                        /* 0xBB4 (File 2 only): (players) a computer-controlled partner */
#endif
    u8 unkB9D[0x3];
    /* 0xBA0 / 0xBB8: 1 bleeding, 2 poisoned, 8 and 0x10 dying, 0x20 dead, 0x120 down, 0x800 cannot be hurt */
    s32 status;
    s32 flags;                       /* 0xBA4 / 0xBBC: 0x1000 infected for good */
    f32 motionSpeed;                 /* 0xBA8 / 0xBC0: frames its motion moves on a frame */
    s32 virus;                       /* 0xBAC / 0xBC4: the virus gauge */
#ifdef VERSION_F1
    f32 critChance;                  /* 0xBB0 (File 1 only): added to a weapon's chance of a critical hit */
#endif
    u16 npcModel;                    /* 0xBB4 / 0xBC8: (NPCs) their model + 1, 0 a player's character */
    u16 virusHold1;                  /* 0xBB6 / 0xBCA: (players) frames three medicines hold the virus back */
    u16 virusHold2;                  /* 0xBB8 / 0xBCC */
    u16 virusHold3;                  /* 0xBBA / 0xBCE */
    u8 costume;                      /* 0xBBC / 0xBD0 */
    union {
        u8 unkBBD;                       /* 0xBBD / 0xBD1 */
        u8 pushFrames;
    };
    u8 virusRate;                    /* 0xBBE / 0xBD2: (NPCs) low 3 bits: row of D_006E6BF0 */
#ifdef VERSION_F2
    u8 f2_unkBD3[0x1];
    f32 critChance;                  /* 0xBD4 (File 2 only): added to a weapon's chance of a critical hit */
#else
    u8 unk_BBF;
#endif
    f32 walkScale;                   /* 0xBC0 / 0xBD8: times the walking speed */
    f32 damageScale;                 /* 0xBC4 / 0xBDC: times the damage it does */
    s16 aimPitch;                    /* 0xBC8 / 0xBE0: (players) the gun's elevation: -0x2000 (down) to 0x2000 (up) */
    u8 unkBCA[3];                    /* 0xBCA / 0xBE2 */
    u8 aimHeight;                    /* 0xBCD / 0xBE5: where a shot goes: 0 up, 1 level, 2 down */
    s16 stickHeading;                /* 0xBCE / 0xBE6: (players) the stick's direction in the room */
    u8 unkBD0;                       /* 0xBD0 / 0xBE8: set when scripted reaction 0x2E starts */
    u8 lookMode;                     /* 0xBD1 / 0xBE9: the head's look (Char_UpdateHeadLook) */
    s16 lookTime;                    /* 0xBD2 / 0xBEA: frames left of its turn */
    s16 lookStep[2];                 /* 0xBD4 / 0xBEC: the turn per frame (x, y) */
    s16 headAngle[2];                /* 0xBD8 / 0xBF0: the head's angles (x, y) */
    s16 headAngleSet[2];             /* 0xBDC / 0xBF4: the same, as last set */
    struct Character *lookAt;        /* 0xBE0 / 0xBF8: who it looks at */
#ifdef VERSION_F1_PAL
    u8 unkBE4[4];
#else
    u8 unkBE4[VER(0xC, 0x4)];
#endif
    f32 headMtx[16];                 /* 0xBF0 / 0xC00: the head bone's matrix */
    s16 lookWait;                    /* 0xC30 / 0xC40: frames before it looks for someone else */
    u16 unk_C32;                     /* 0xC32 / 0xC42 */
    f32 moveStart[3];                /* 0xC34 / 0xC44: (going through a door) where it started */
    f32 moveSum[3];                  /* 0xC40 / 0xC50: its motion's moves since */
    s16 moveHeading;                 /* 0xC4C / 0xC5C: the heading it started on */
    union {
        u8 unkC4E[0x2];
        struct {
            s16 easeHeading;         /* 0xC4E / 0xC5E: the heading an ease began at, or its turn a frame */
        };
    };
    u16 breathTimer;                 /* 0xC50 / 0xC60 */
    u8 breathKey;                    /* 0xC52 / 0xC62 */
    u8 hasTarget;                    /* 0xC53 / 0xC63: (partners) */
    s32 targetId;                    /* 0xC54 / 0xC64: (partners) the watched character */
    u16 poisonTick;                  /* 0xC58 / 0xC68: (poison) frames to its next hurt */
    u16 poisonTime;                  /* 0xC5A / 0xC6A: (poison) frames left */
    u16 collapseWait;                /* 0xC5C / 0xC6C: frames before a dying player collapses of the virus */
    u16 deathWait;                   /* 0xC5E / 0xC6E: frames before a dying player falls */
    u16 bleedTick;                   /* 0xC60 / 0xC70: (bleeding) frames to its next hurt */
    u16 turnTime;                    /* 0xC62 / 0xC72: (infected for good) frames before it turns */
    u8 unkC64;                       /* 0xC64 / 0xC74: a joint action asked for (2 pending) */
    u8 unkC65;                       /* 0xC65 / 0xC75: which (1 to 4) */
    s16 unkC66;                      /* 0xC66 / 0xC76 */
    union {
        u8 unkC68[0xC];
        struct {
            u8 unk_C68;              /* 0xC68 / 0xC78 */
            u8 unkC69;               /* 0xC69 / 0xC79 */
            u8 unkC6A;               /* 0xC6A / 0xC7A */
            u8 unkC6B;               /* 0xC6B / 0xC7B */
            u8 unkC6C[3];
            u8 unkC6F;               /* 0xC6F / 0xC7F */
            u8 unkC70;               /* 0xC70 / 0xC80 */
            u8 unkC71[3];
        };
    };
    u8 actionAsked;                  /* 0xC74 / 0xC84: the action button asks for something */
    u8 actionAskedKind;              /* 0xC75 / 0xC85: what (1 a thing to open, 2 ...) */
    u8 actionAskedArg;               /* 0xC76 / 0xC86 */
    u8 unkC77;
    u8 pickUpAsked;                  /* 0xC78 / 0xC88: a pick-up is waiting (1; 3) */
    u8 pickUpHeight;                 /* 0xC79 / 0xC89: how it picks up (the height, 2 from someone) */
    u8 pickUpItem;                   /* 0xC7A / 0xC8A: the item it picks up */
    u8 unkC7B;
    u8 handItem;                     /* 0xC7C / 0xC8C: the item in hand (0xFF none) */
    u8 otherHandItem;                /* 0xC7D / 0xC8D: the item in the other hand */
    u8 unkC7E;                       /* 0xC7E / 0xC8E */
    u8 useItem;                      /* 0xC7F / 0xC8F: the item it uses or takes in hand */
    union {
        u8 unkC80[0x2];
        struct {
            u8 unk_C80;              /* 0xC80 / 0xC90 */
            u8 unkC81[1];
        };
    };
    u8 usedSlot;                     /* 0xC82 / 0xC92: the item used on someone this frame */
    u8 loadPlace;                    /* 0xC83 / 0xC93: where in items the thing to load the weapon with is */
    u8 items[4];                     /* 0xC84 / 0xC94: what it carries (item slots) */
    u8 extraItems[0x20];             /* 0xC88 / 0xC98: more (items 400 to 420) */
    s16 weaponKind;                  /* 0xCA8 / 0xCB8: the weapon in hand, 0 none */
    union {
        u8 unkCAA[0x6];
        struct {
            u8 loadItem;             /* 0xCAA / 0xCBA: (loading one item with another) the item */
            u8 loadWith;             /* 0xCAB / 0xCBB: and what goes in */
            u8 loadWay;              /* 0xCAC / 0xCBC: the way it is loaded: its parts start at 10 times this */
            u8 loadShown;            /* 0xCBD: (File 2) which gun's last motion plays (1, 2) */
        };
        struct {
            u8 unk_CAA;              /* 0xCAA / 0xCBA */
            u8 unkCAB;               /* 0xCAB / 0xCBB */
            u8 unkCAC[2];
            u16 unkCAE;              /* 0xCAE / 0xCBE */
        };
    };
    union {
        u8 unkCB0;                       /* 0xCB0 / 0xCC0: (Players_Update) its area; (pushing) the room object */
        u8 pushObject;
    };
    u8 unk_CB1;
    u8 sphereTime;                   /* 0xCB2 / 0xCC2: frames sphere takes to reach sphereGoal */
    u8 unkCB3[0x5];
    f32 *sphereGoal;                 /* 0xCB8 / 0xCC8 */
    f32 unk_CBC_2;                   /* 0xCBC / 0xCCC */
    f32 unkCC0;                      /* 0xCC0 / 0xCD0 */
    s16 unkCC4;                      /* 0xCC4 / 0xCD4 */
    u8 unkCC6[2];
    f32 sphereStep[3];               /* 0xCC8 / 0xCD8: per frame */
#ifdef VERSION_F1
    s16 aimPitchAdd;                 /* 0xCD4 (File 1 only): (players) added to aimPitch */
    u16 aimHeading;                  /* 0xCD6 (File 1 only): (players) the heading to the aim's target */
    s16 unkCD8;                      /* 0xCD8 (File 1 only) */
    u8 unkCDA[0x2];
#endif
    union {
        u8 aimedAt;                  /* 0xCDC / 0xCE4: the enemy set (File 2: the actor) the weapon goes
                                        up at; 0xFF for none and when an aim starts or ends */
        u8 unkCDC;
    };
    s8 struggle;                     /* 0xCDD / 0xCE5: (held) button presses still needed to get free */
    u16 wallPush;                    /* 0xCDE / 0xCE6: frames pushed against a wall */
    u8 motionSource;                 /* 0xCE0 / 0xCE8: whose motion set it plays (0xFF another character's) */
    u8 motionSourceArg;              /* 0xCE1 / 0xCE9: which set (or that character) */
    u8 motionPassed;                 /* 0xCE2 / 0xCEA: 0x80 past frame motionMark; 0x20, 0x40 ... */
    u8 motionMark;                   /* 0xCE3 / 0xCEB: a frame of the motion */
    s16 unk_CE4;                     /* 0xCE4 / 0xCEC */
    u8 unkCE6[2];
    u32 fadeColor;                   /* 0xCE8 / 0xCF0: colour it is drawn in (top byte: opacity) */
    s32 fadeStep;                    /* 0xCEC / 0xCF4 */
    s32 fadeTime;                    /* 0xCF0 / 0xCF8: frames left */
    f32 lastMove[3];                 /* 0xCF4 / 0xCFC: how far it went this frame */
#ifdef VERSION_F1
    u8 unkD00[0x4];
#endif
    void *motions2[3];               /* 0xD04 / 0xD08: (as motions) */
    u8 startingMotion;               /* 0xD10 / 0xD14: 1 while a special animation is being started */
    u8 unkD11[1];
    u16 unkD12;                      /* 0xD12 / 0xD16 */
    u16 unkD14;                      /* 0xD14 / 0xD18 */
    u16 unkD16;                      /* 0xD16 / 0xD1A */
    u16 unkD18;                      /* 0xD18 / 0xD1C */
    u8 unkD1A[14];
    s32 unkD28;                      /* 0xD28 / 0xD2C: a frame counter (-1: stopped) */
    s32 unkD2C;                      /* 0xD2C / 0xD30: another */
    union {
        u8 unkD30[0x2];
        struct {
            u16 unk_D30;             /* 0xD30 / 0xD34 */
        };
    };
    u8 fired;                        /* 0xD32 / 0xD36: it has fired since the room started */
    union {
        u8 unkD33[0x41];
        struct {
            u8 unk_D33;              /* 0xD33 / 0xD37 */
            u8 unk_D34[18];
            s8 unkD46;               /* 0xD46 / 0xD4A */
            u8 unkD47[45];
        };
    };
    f32 pushEnd[3];                  /* 0xD74 / 0xD78: where a push ends */
    f32 pushStep[3];                 /* 0xD80 / 0xD84: the push per frame */
    s16 pushEndHeading;              /* 0xD8C / 0xD90 */
    s16 pushTurn;                    /* 0xD8E / 0xD92: the turn per frame */
    u16 pushTime;                    /* 0xD90 / 0xD94: the push's frames left */
    /* 0xD92 / 0xD96: what it did with items this frame (1 took, 2 swapped, 4 combined, 0x40 used ...) */
    u16 itemEvents;
    f32 startPos[3];                 /* 0xD94 / 0xD98: where its action started */
    s16 startHeading;                /* 0xDA0 / 0xDA4 */

#else
/* What Character and Npc share after actor_fields.h (0xB1C to 0xDA1). Included inside those two structs only. */
#if defined(PAL_CHARACTER)
    union {
        struct {
#include "person_grab_fields.h"
        };
        struct {
            u8 unk_B1C_2;            /* 0xB1C */
            u8 unkB1D[7];
        };
    };
    u8 pad_pal_B24[0x18];            /* 0xB24..0xB3B */
    struct Character *unkB24;        /* 0xB3C */
    u8 unk_B40[12];
#elif defined(VERSION_F2)
    u8 unk_B1C_2;                    /* 0xB1C */
    u8 unkB1D[23];
    union {
        struct {
#include "person_grab_fields.h"
        };
        struct {
            u8 pad_grab[2];
            u8 f2_unkB36;
            u8 unk_B37[5];
        };
    };
    struct Character *unkB24;        /* 0xB3C */
    u8 unk_B40[12];
#else
    union {
        struct {
#include "person_grab_fields.h"
        };
        struct {
            u8 unk_B1C_2;            /* 0xB1C */
            u8 unkB1D[7];
        };
    };
    struct Character *unkB24;        /* 0xB24 */
    u8 unkB28[12];
#endif
    u8 serverAnswer;                 /* 0xB34 / 0xB4C: (online) to its request: 1 yes, 2 no */
    u8 serverAnswerTo;               /* 0xB35 / 0xB4D: (online) which request */
    u8 unkB36[0xA];
    s8 unkB40;                       /* 0xB40 / 0xB58: scripted motions run at half speed while it is set */
    u8 unkB41[0x7];
    s32 lookAtKind;                  /* 0xB48 / 0xB60: what look mode 4 looks at: 0 the point, 1 lookAtChar */
    struct Character *lookAtChar;    /* 0xB4C / 0xB64: (its bone 2, at bone 0's height + 0xB50) */
    s32 unkB50;                      /* 0xB50 / 0xB68 */
    f32 lookAtPos[3];                /* 0xB54 / 0xB6C */
    s32 lookFrames;                  /* 0xB60 / 0xB78: look mode 4's frames */
    u8 unkB64[16];
    void *unkB74;                    /* 0xB74 / 0xB8C */
    u8 unkB78[9];
    u8 unkB81;                       /* 0xB81 / 0xB99 */
    u8 unkB82[10];
    void *unkB8C;                    /* 0xB8C / 0xBA4 */
    f32 tilt;                        /* 0xB90 / 0xBA8: how far tilted to the ground (0 to 1) */
    f32 tiltStep;                    /* 0xB94 / 0xBAC: per frame */
    u8 character;                    /* 0xB98 / 0xBB0: which character it is (0 to 7 the players') */
    s8 motionGroup;                  /* 0xB99 / 0xBB1: which of the two shared motion sets */
#ifdef VERSION_F1
    u8 unkB9A;                       /* 0xB9A (File 1 only) */
#endif
    u8 condition;                    /* 0xB9B / 0xBB2: 0 fine, 1 caution, 2 danger, 3 zero */
    u8 prevCondition;                /* 0xB9C / 0xBB3 */
#ifdef VERSION_F2
    u8 isNpc;                        /* 0xBB4 (File 2 only): (players) a computer-controlled partner */
#endif
    u8 unkB9D[0x3];
    /* 0xBA0 / 0xBB8: 1 bleeding, 2 poisoned, 8 and 0x10 dying, 0x20 dead, 0x120 down, 0x800 cannot be hurt */
    s32 status;
    s32 flags;                       /* 0xBA4 / 0xBBC: 0x1000 infected for good */
    f32 motionSpeed;                 /* 0xBA8 / 0xBC0: frames its motion moves on a frame */
    s32 virus;                       /* 0xBAC / 0xBC4: the virus gauge */
#ifdef VERSION_F1
    f32 critChance;                  /* 0xBB0 (File 1 only): added to a weapon's chance of a critical hit */
#endif
    u16 npcModel;                    /* 0xBB4 / 0xBC8: (NPCs) their model + 1, 0 a player's character */
    u16 virusHold1;                  /* 0xBB6 / 0xBCA: (players) frames three medicines hold the virus back */
    u16 virusHold2;                  /* 0xBB8 / 0xBCC */
    u16 virusHold3;                  /* 0xBBA / 0xBCE */
    u8 costume;                      /* 0xBBC / 0xBD0 */
    union {
        u8 unkBBD;                       /* 0xBBD / 0xBD1 */
        u8 pushFrames;
    };
    u8 virusRate;                    /* 0xBBE / 0xBD2: (NPCs) low 3 bits: row of D_006E6BF0 */
#ifdef VERSION_F2
    u8 f2_unkBD3[0x1];
    f32 critChance;                  /* 0xBD4 (File 2 only): added to a weapon's chance of a critical hit */
#else
    u8 unk_BBF;
#endif
    f32 walkScale;                   /* 0xBC0 / 0xBD8: times the walking speed */
    f32 damageScale;                 /* 0xBC4 / 0xBDC: times the damage it does */
    s16 aimPitch;                    /* 0xBC8 / 0xBE0: (players) the gun's elevation: -0x2000 (down) to 0x2000 (up) */
    u8 unkBCA[4];                    /* 0xBCA / 0xBE2: [3]: 1 from when a shot's height is picked */
    s16 stickHeading;                /* 0xBCE / 0xBE6: (players) the stick's direction in the room */
    u8 unkBD0;                       /* 0xBD0 / 0xBE8: set when scripted reaction 0x2E starts */
    u8 lookMode;                     /* 0xBD1 / 0xBE9: the head's look (Char_UpdateHeadLook) */
    s16 lookTime;                    /* 0xBD2 / 0xBEA: frames left of its turn */
    s16 lookStep[2];                 /* 0xBD4 / 0xBEC: the turn per frame (x, y) */
    s16 headAngle[2];                /* 0xBD8 / 0xBF0: the head's angles (x, y) */
    s16 headAngleSet[2];             /* 0xBDC / 0xBF4: the same, as last set */
    struct Character *lookAt;        /* 0xBE0 / 0xBF8: who it looks at */
#ifdef PAL_CHARACTER
    u8 unkBE4[4];
#else
    u8 unkBE4[VER(0xC, 0x4)];
#endif
    f32 headMtx[16];                 /* 0xBF0 / 0xC00: the head bone's matrix */
    s16 lookWait;                    /* 0xC30 / 0xC40: frames before it looks for someone else */
    u16 unk_C32;                     /* 0xC32 / 0xC42 */
    f32 moveStart[3];                /* 0xC34 / 0xC44: (going through a door) where it started */
    f32 moveSum[3];                  /* 0xC40 / 0xC50: its motion's moves since */
    s16 moveHeading;                 /* 0xC4C / 0xC5C: the heading it started on */
    union {
        u8 unkC4E[0x2];
        struct {
            s16 unk_C4E;             /* 0xC4E / 0xC5E */
        };
    };
    u16 breathTimer;                 /* 0xC50 / 0xC60 */
    u8 breathKey;                    /* 0xC52 / 0xC62 */
    u8 hasTarget;                    /* 0xC53 / 0xC63: (partners) */
    s32 targetId;                    /* 0xC54 / 0xC64: (partners) the watched character */
    u16 poisonTick;                  /* 0xC58 / 0xC68: (poison) frames to its next hurt */
    u16 poisonTime;                  /* 0xC5A / 0xC6A: (poison) frames left */
    union {
        u8 unkC5C[0x2];
        u16 crawlTimer;              /* 0xC5C / 0xC6C: frames left of crawling at zero health */
    };
    u16 deathWait;                   /* 0xC5E / 0xC6E: frames before a dying player falls */
    u16 bleedTick;                   /* 0xC60 / 0xC70: (bleeding) frames to its next hurt */
    u16 turnTime;                    /* 0xC62 / 0xC72: (infected for good) frames before it turns */
    u8 unkC64;                       /* 0xC64 / 0xC74: a joint action asked for (2 pending) */
    u8 unkC65;                       /* 0xC65 / 0xC75: which (1 to 4) */
    s16 unkC66;                      /* 0xC66 / 0xC76 */
    union {
        u8 unkC68[0xC];
        struct {
            u8 unk_C68;              /* 0xC68 / 0xC78 */
            u8 unkC69;               /* 0xC69 / 0xC79 */
            u8 unkC6A;               /* 0xC6A / 0xC7A */
            u8 unkC6B;               /* 0xC6B / 0xC7B */
            u8 unkC6C[3];
            u8 unkC6F;               /* 0xC6F / 0xC7F */
            u8 unkC70;               /* 0xC70 / 0xC80 */
            u8 unkC71[3];
        };
    };
    u8 actionAsked;                  /* 0xC74 / 0xC84: the action button asks for something */
    u8 actionAskedKind;              /* 0xC75 / 0xC85: what (1 a thing to open, 2 ...) */
    u8 actionAskedArg;               /* 0xC76 / 0xC86 */
    u8 unkC77;
    u8 pickUpAsked;                  /* 0xC78 / 0xC88: a pick-up is waiting (1; 3) */
    u8 pickUpHeight;                 /* 0xC79 / 0xC89: how it picks up (the height, 2 from someone) */
    u8 pickUpItem;                   /* 0xC7A / 0xC8A: the item it picks up */
    u8 unkC7B;
    u8 handItem;                     /* 0xC7C / 0xC8C: the item in hand (0xFF none) */
    u8 otherHandItem;                /* 0xC7D / 0xC8D: the item in the other hand */
    u8 unkC7E;                       /* 0xC7E / 0xC8E */
    u8 useItem;                      /* 0xC7F / 0xC8F: the item it uses or takes in hand */
    union {
        u8 unkC80[0x2];
        struct {
            u8 unk_C80;              /* 0xC80 / 0xC90 */
            u8 unkC81[1];
        };
    };
    u8 usedSlot;                     /* 0xC82 / 0xC92: the item used on someone this frame */
    union { u8 unkC83; u8 loadPlace; };
    u8 items[4];                     /* 0xC84 / 0xC94: what it carries (item slots) */
    u8 extraItems[0x20];             /* 0xC88 / 0xC98: more (items 400 to 420) */
    s16 weaponKind;                  /* 0xCA8 / 0xCB8: the weapon in hand, 0 none */
    union {
        u8 unkCAA[0x6];
        struct {
            u8 loadItem;
            u8 loadWith;
            u8 loadWay;
            u8 loadShown;
        };
        struct {
            u8 unk_CAA;              /* 0xCAA / 0xCBA */
            u8 unkCAB;               /* 0xCAB / 0xCBB */
            u8 unkCAC[2];
            u16 unkCAE;              /* 0xCAE / 0xCBE */
        };
    };
    union {
        u8 unkCB0;                       /* 0xCB0 / 0xCC0: (Players_Update) its area; (pushing) the room object */
        u8 pushObject;
    };
    u8 unk_CB1;
    u8 sphereTime;                   /* 0xCB2 / 0xCC2: frames sphere takes to reach sphereGoal */
    u8 unkCB3[0x5];
    f32 *sphereGoal;                 /* 0xCB8 / 0xCC8 */
    f32 unk_CBC_2;                   /* 0xCBC / 0xCCC */
    f32 unkCC0;                      /* 0xCC0 / 0xCD0 */
    s16 unkCC4;                      /* 0xCC4 / 0xCD4 */
    u8 unkCC6[2];
    f32 sphereStep[3];               /* 0xCC8 / 0xCD8: per frame */
#ifdef VERSION_F1
    s16 aimPitchAdd;                 /* 0xCD4 (File 1 only): (players) added to aimPitch */
    u16 aimHeading;                  /* 0xCD6 (File 1 only): (players) the heading to the aim's target */
    s16 unkCD8;                      /* 0xCD8 (File 1 only) */
    u8 unkCDA[0x2];
#endif
    u8 unkCDC;                       /* 0xCDC / 0xCE4: 0xFF when an aim starts or ends */
    s8 struggle;                     /* 0xCDD / 0xCE5: (held) button presses still needed to get free */
    u16 wallPush;                    /* 0xCDE / 0xCE6: frames pushed against a wall */
    u8 motionSource;                 /* 0xCE0 / 0xCE8: whose motion set it plays (0xFF another character's) */
    u8 motionSourceArg;              /* 0xCE1 / 0xCE9: which set (or that character) */
    u8 motionPassed;                 /* 0xCE2 / 0xCEA: 0x80 past frame motionMark; 0x20, 0x40 ... */
    u8 motionMark;                   /* 0xCE3 / 0xCEB: a frame of the motion */
    s16 unk_CE4;                     /* 0xCE4 / 0xCEC */
    u8 unkCE6[2];
    u32 fadeColor;                   /* 0xCE8 / 0xCF0: colour it is drawn in (top byte: opacity) */
    s32 fadeStep;                    /* 0xCEC / 0xCF4 */
    s32 fadeTime;                    /* 0xCF0 / 0xCF8: frames left */
    f32 lastMove[3];                 /* 0xCF4 / 0xCFC: how far it went this frame */
#ifdef VERSION_F1
    u8 unkD00[0x4];
#endif
    void *motions2[3];               /* 0xD04 / 0xD08: (as motions) */
    union {
        u8 unk_D10;                  /* 0xD10 / 0xD14: 1 while a special motion is started */
        u8 startingMotion;
    };
    u8 unkD11[1];
    u16 unkD12;                      /* 0xD12 / 0xD16 */
    u16 unkD14;                      /* 0xD14 / 0xD18 */
    u16 unkD16;                      /* 0xD16 / 0xD1A */
    u16 unkD18;                      /* 0xD18 / 0xD1C */
    u8 unkD1A[14];
    s32 unkD28;                      /* 0xD28 / 0xD2C: a frame counter (-1: stopped) */
    s32 unkD2C;                      /* 0xD2C / 0xD30: another */
    union {
        u8 unkD30[0x2];
        struct {
            u16 unk_D30;             /* 0xD30 / 0xD34 */
        };
    };
    u8 fired;                        /* 0xD32 / 0xD36: it has fired since the room started */
    union {
        u8 unkD33[0x41];
        struct {
            u8 unk_D33;              /* 0xD33 / 0xD37 */
            u8 unk_D34[18];
            s8 unkD46;               /* 0xD46 / 0xD4A */
            u8 unkD47[45];
        };
    };
    f32 pushEnd[3];                  /* 0xD74 / 0xD78: where a push ends */
    f32 pushStep[3];                 /* 0xD80 / 0xD84: the push per frame */
    s16 pushEndHeading;              /* 0xD8C / 0xD90 */
    s16 pushTurn;                    /* 0xD8E / 0xD92: the turn per frame */
    u16 pushTime;                    /* 0xD90 / 0xD94: the push's frames left */
    /* 0xD92 / 0xD96: what it did with items this frame (1 took, 2 swapped, 4 combined, 0x40 used ...) */
    u16 itemEvents;
    f32 startPos[3];                 /* 0xD94 / 0xD98: where its action started */
    s16 startHeading;                /* 0xDA0 / 0xDA4 */

#endif
