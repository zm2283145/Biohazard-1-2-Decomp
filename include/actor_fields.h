#if defined(UPSTREAM_F2_PORT_2)
/* BOTH GAMES | include > actor_fields.h */
/* What every actor starts with (0x000 to 0xB1B). Included inside struct Character, struct Npc and struct Enemy, with
   ACTOR set to the struct's own name; it is not a header to include anywhere else. */
    s8 active;                       /* 0x000: in use */
    s8 visible;                      /* 0x001 */
    /* 0x002: 0 player character, 1 NPC, 2 enemy, 6 and 7 effects, 9 the thing of an item */
    u8 type;
    u8 kind;                         /* 0x003: a player's number, an NPC's model type, an enemy's type (gThingKinds) */
    u8 unk_4;                        /* 0x004: (enemies) from its set's unk46; per type it picks a table of handlers */
    u8 unk5;                         /* 0x005: (enemies) from its set's unk47; as unk4 */
    u8 index;                        /* 0x006: its place in its pool */
    u8 unk7;                         /* 0x007 */
    u8 act[4];                       /* 0x008: action, its step and two sub-steps */
    s16 timer0;                      /* 0x00C: counters for the current action: each action decides what it counts */
    s16 timer1;                      /* 0x00E */
    s16 timer2;                      /* 0x010 */
    s16 timer3;                      /* 0x012 */
    void *update;                    /* 0x014: the function that runs it each frame (per kind) */
    void (*draw)(struct ACTOR *o);   /* 0x018 */
    struct ACTOR *next;              /* 0x01C: next in its pool's list */
    struct ACTOR *prev;              /* 0x020 */
    void *target;                    /* 0x024: who it goes for or aims at */
    void *unk_28;                    /* 0x028: (the thing of an item) who carries it */
    u8 unk2C[0x4];
    u8 unk30;                        /* 0x030: a character sets its character number here */
    u8 modelSlot;                    /* 0x031: (enemies) its model's slot (D_0042A2C0) */
    u8 noHitTimer;                   /* 0x032: frames before it can be hit again; 0xFF: it cannot be hit */
    u8 variant;                      /* 0x033: (enemies) its variant */
    ACTOR_MODEL *model;              /* 0x034: its loaded model (a Slot1468; characters still read it as ObjModel) */
    f32 pos[3];                      /* 0x038 */
    f32 prevPos[3];                  /* 0x044: pos when the frame began (characters: before the last move) */
    f32 mtx[16];                     /* 0x050: world matrix: rotation from rot; row 3 (0x80) is its position */
    s16 rot[3];                      /* 0x090: angles, 0x10000 a turn; rot[1] is the heading */
    s16 unk96;                       /* 0x096 */
    s16 spin[3];                     /* 0x098: turn per frame */
    u8 unk9E[0x2];
    s16 prevRot[4];                  /* 0x0A0: rot and unk96 when the frame began */
    /* 0x0A8: characters: unit vector ahead of it; enemies that jump keep their fall here ([1] the launch speed) */
    f32 forward[3];
    f32 scale[3];                    /* 0x0B4 */
    f32 vel[3];                      /* 0x0C0: speed per frame */
    f32 accel[3];                    /* 0x0CC: what vel gains a frame (some enemies keep a speed here) */
    f32 pushLocal[3];                /* 0x0D8: a move for this frame in its own directions, then cleared */
    f32 pushWorld[3];                /* 0x0E4: the same in the room's directions */
    f32 moveScale;                   /* 0x0F0: times its motion's own movement */
    u8 partShown[0x20];              /* 0x0F4: per model part: drawn */
    u8 unk114;                       /* 0x114 */
    u8 contactFlags;                 /* 0x115: 1: leave it out of hits and collision */
    u8 touched;                      /* 0x116: something touched it this frame (two pairs below) */
    u8 touch1Type;                   /* 0x117: the first one's type and number, 0xFF none */
    u8 touch1Index;                  /* 0x118 */
    u8 touch2Type;                   /* 0x119 */
    u8 touch2Index;                  /* 0x11A */
    u8 unk11B;                       /* 0x11B: cleared each frame with touched */
    void *partner;                   /* 0x11C: who it holds, or who did the last thing to it */
    f32 hitPos[3];                   /* 0x120: where the hit effect appears in File 2 */
    f32 hitDir[3];                   /* 0x12C: the direction of the hit */
    s32 damage;                      /* 0x138: this frame's damage */
    s8 hitStop;                      /* 0x13C: frames both stand still after the hit (the name is a guess) */
    /* 0x13D: which step of the hurt action (action 3) the hit starts: Char_TakePendingHit copies it to act[1]. 0x80
       and up: a strong hit, which starts action 5 instead */
    u8 hurtStep;
    u8 hitMotion;                    /* 0x13E: which reaction (the name is a guess) */
    u8 hitPending;                   /* 0x13F: it has a hit to answer */
    u8 hitStrength;                  /* 0x140: 0 to 2: row of the reaction motions */
    u8 hitKind;                      /* 0x141: row of gHitEffects */
    u8 hitWeapon;                    /* 0x142: the kind of weapon that hit it */
    u8 hitFlags;                     /* 0x143: 8: no damage; 1, 0x40 other */
    u8 unk144[0x4];
    u8 hitterType;                   /* 0x148: who hit it, as type and number (0xFF none) */
    u8 hitterIndex;                  /* 0x149 */
    u8 hitterOwnerType;              /* 0x14A: and on whose behalf */
    u8 hitterOwnerIndex;             /* 0x14B */
    u8 unk14C;                       /* 0x14C */
    u8 unk14D;
    s16 staggerDamage;               /* 0x14E (the name is a guess) */
    u8 unk150;                       /* 0x150 */
    u8 unk151[0x3];
    f32 wallNormal[3];               /* 0x154: the wall it touched */
    f32 wallPoint[3];                /* 0x160: and where */
    u8 wallFlags;                    /* 0x16C: 1: touched a wall this frame */
    u8 unk16D[0x3];
    f32 floorY;                      /* 0x170: the floor's height (characters: where a fall began) */
    u8 floorKind;                    /* 0x174: 0x81 water, 0xFF none */
    u8 floorSubKind;                 /* 0x175 */
    u16 floorId;                     /* 0x176 */
    f32 floorNormal[3];              /* 0x178 */
    f32 waterY;                      /* 0x184: the water's height */
    u8 inWater;                      /* 0x188 */
    u8 unk189[0x7];
    u32 collMask;                    /* 0x190: what it collides with (grid flags) */
    u32 collMask2;                   /* 0x194 */
    s8 drawn;                        /* 0x198: it was drawn this frame */
    s8 weight;                       /* 0x199: who pushes whom when two actors meet (the name is a guess) */
    u8 unk19A[0x2];
    f32 shadowX;                     /* 0x19C: where its shadow falls */
    f32 shadowZ;                     /* 0x1A0 */
    u16 shadowLength;                /* 0x1A4: (two-point shadows) */
    s16 shadowHeading;               /* 0x1A6 */
    void *shadowDef;                 /* 0x1A8: the shadow's definition (its points or size) */
    f32 sphere[4];                   /* 0x1AC: collision sphere: offset and radius */
    f32 prevSphere[4];               /* 0x1BC: sphere last frame */
    f32 sphereTurned[3];             /* 0x1CC: sphere's offset through the matrix */
    void *hitShape;                  /* 0x1D8: where it can be hit (spheres, ended by radius -1) */
    void *unk1DC;                    /* 0x1DC: -> unkAEC */
    u8 unk1E0[0x2];
    u16 room;                        /* 0x1E2: the room it is in (Options.unk1C is the one we see) */
    MotionTrack motionTracks[12];    /* 0x1E4: its motions, blended; [0] is the main one */
    MotionTrack motionTracks2[12];   /* 0x364: the second copy, for the motion being blended in */
    f32 rootMove[3];                 /* 0x4E4: its motion's own move this frame */
    u8 unk4F0[24];
    f32 unk508;                      /* 0x508 / 0x508 */
    u8 unk50C[8];
    /* 0x514: its motion sets (characters: shared, player's and own; enemies: [2] is the type's, EnemyMotions) */
    union {
        void *motions[3];
        struct { u8 old514K[0x8]; EnemyMotions *anims; };
    };
    s16 motion;                      /* 0x520: the motion it plays */
#ifdef VERSION_F1
    s16 unk_522;                     /* 0x522 */
#endif
    s8 layerCount;                   /* 0x524 / 0x522: how many of layers it uses */
    u8 unk525[VER(0x3, 0x1)];
    f32 probeHit[3];                 /* 0x528 / 0x524: (players) where the probe ahead hit */
    f32 probeNormal[3];              /* 0x534 / 0x530: (players) the normal there */
    u8 probeHitSomething;            /* 0x540 / 0x53C: (players) */
    u8 unk541[0x3];
    s16 hp;                          /* 0x544 / 0x540: health */
    s16 maxHp;                       /* 0x546 / 0x542 */
    /* 0x548 / 0x544: set during an action, and each action clears bit 0 as it starts. 1: tilting to the ground
       (Char_TiltToGround runs tilt on by tiltStep); 2 (File 2): the hold style 0xC weapon is up */
    s16 actionFlags;
    /* 0x54A / 0x546: for this frame: 1 no wall collision, 2 keep the floor, 4 cannot be hit, 8 its motion's
       move unscaled, 0x20 carried by carryMove */
    u16 moveFlags;
    u8 unk54C;
    /* 0x54D / 0x549: enemies: variant in ThingKind.defs; characters: which of its models */
    u8 form;
    u8 unk54E;                       /* 0x54E / 0x54A */
    u8 motionKind;                   /* 0x54F / 0x54B: (characters) what its action is, for others to see */
    u8 unk_550;                      /* 0x550 / 0x54C */
    u8 unk551;                       /* 0x551 / 0x54D */
    u8 lookBone;                     /* 0x552 / 0x54E: the bone others look at */
    u8 castsShadow;                  /* 0x553 / 0x54F */
    u8 unk_554;                      /* 0x554 / 0x550 */
    u8 unk555[VER(0xB, 0xF)];
    IkChain ik[7];                   /* 0x560: (characters) legs (0, 1), arms, ... */
    f32 leftFootY;                   /* 0xAA0: the floor under the left foot */
    f32 rightFootY;                  /* 0xAA4 */
    f32 gravity;                     /* 0xAA8 */
    u8 unkAAC[0x4];
    s32 unkAB0;                      /* 0xAB0 */
    u8 unkAB4[0x4];
    u8 doorPending;                  /* 0xAB8: (characters) a door or the like wants it to go through */
    u8 doorAction;                   /* 0xAB9: which action */
    u8 atDoor;                       /* 0xABA */
    s8 doorModel;                    /* 0xABB */
    f32 standPos[3];                 /* 0xABC: where to stand for it */
    s32 standHeading;                /* 0xAC8 */
    f32 walkOn;                      /* 0xACC: how far to walk on from there */
    s8 doorId;                       /* 0xAD0 */
    union {
        u8 doorSide;                 /* 0xAD1: door or pose side id */
        u8 unkAD1;
    };
    u8 unkAD2[0x2];
    u8 reactionPending;              /* 0xAD4 */
    u8 reaction;                     /* 0xAD5: which (D_006DDA80) */
    u8 unkAD6[20];
    s16 unkAEA;                      /* 0xAEA / 0xAEA */
    u8 unk_AEC[0x30];                /* 0xAEC */
#elif defined(UPSTREAM_F2_PORT)
/* BOTH GAMES | include > actor_fields.h */
/* What every actor starts with (0x000 to 0xB1B). Included inside struct Character, struct Npc and struct Enemy, with
   ACTOR set to the struct's own name; it is not a header to include anywhere else. */
    s8 active;                       /* 0x000: in use */
    s8 visible;                      /* 0x001 */
    /* 0x002: 0 player character, 1 NPC, 2 enemy, 6 and 7 effects, 9 the thing of an item */
    u8 type;
    u8 kind;                         /* 0x003: a player's number, an NPC's model type, an enemy's type (gThingKinds) */
    u8 unk_4;                        /* 0x004: (enemies) from its set's unk46; per type it picks a table of handlers */
    u8 unk5;                         /* 0x005: (enemies) from its set's unk47; as unk4 */
    u8 index;                        /* 0x006: its place in its pool */
    u8 unk7;                         /* 0x007 */
    u8 act[4];                       /* 0x008: action, its step and two sub-steps */
    s16 timer0;                      /* 0x00C: counters for the current action: each action decides what it counts */
    s16 timer1;                      /* 0x00E */
    s16 timer2;                      /* 0x010 */
    s16 timer3;                      /* 0x012 */
    void *update;                    /* 0x014: the function that runs it each frame (per kind) */
    void (*draw)(struct ACTOR *o);   /* 0x018 */
    struct ACTOR *next;              /* 0x01C: next in its pool's list */
    struct ACTOR *prev;              /* 0x020 */
    void *target;                    /* 0x024: who it goes for or aims at */
    void *unk_28;                    /* 0x028: (the thing of an item) who carries it */
    u8 unk2C[0x4];
    u8 unk30;                        /* 0x030: a character sets its character number here */
    u8 modelSlot;                    /* 0x031: (enemies) its model's slot (D_0042A2C0) */
    u8 noHitTimer;                   /* 0x032: frames before it can be hit again; 0xFF: it cannot be hit */
    u8 variant;                      /* 0x033: (enemies) its variant */
    ACTOR_MODEL *model;              /* 0x034: its loaded model (a Slot1468; characters still read it as ObjModel) */
    f32 pos[3];                      /* 0x038 */
    f32 prevPos[3];                  /* 0x044: pos when the frame began (characters: before the last move) */
    f32 mtx[16];                     /* 0x050: world matrix: rotation from rot; row 3 (0x80) is its position */
    s16 rot[3];                      /* 0x090: angles, 0x10000 a turn; rot[1] is the heading */
    s16 unk96;                       /* 0x096 */
    s16 spin[3];                     /* 0x098: turn per frame */
    u8 unk9E[0x2];
    s16 prevRot[4];                  /* 0x0A0: rot and unk96 when the frame began */
    /* 0x0A8: characters: unit vector ahead of it; enemies that jump keep their fall here ([1] the launch speed) */
    f32 forward[3];
    f32 scale[3];                    /* 0x0B4 */
    f32 vel[3];                      /* 0x0C0: speed per frame */
    f32 accel[3];                    /* 0x0CC: what vel gains a frame (some enemies keep a speed here) */
    f32 pushLocal[3];                /* 0x0D8: a move for this frame in its own directions, then cleared */
    f32 pushWorld[3];                /* 0x0E4: the same in the room's directions */
    f32 moveScale;                   /* 0x0F0: times its motion's own movement */
    u8 partShown[0x20];              /* 0x0F4: per model part: drawn */
    u8 unk114;                       /* 0x114 */
    u8 contactFlags;                 /* 0x115: 1: leave it out of hits and collision */
    u8 touched;                      /* 0x116: something touched it this frame (two pairs below) */
    u8 touch1Type;                   /* 0x117: the first one's type and number, 0xFF none */
    u8 touch1Index;                  /* 0x118 */
    u8 touch2Type;                   /* 0x119 */
    u8 touch2Index;                  /* 0x11A */
    u8 unk11B;                       /* 0x11B: cleared each frame with touched */
    void *partner;                   /* 0x11C: who it holds, or who did the last thing to it */
    f32 hitPos[3];                   /* 0x120: where the hit effect appears in File 2 */
    f32 hitDir[3];                   /* 0x12C: the direction of the hit */
    s32 damage;                      /* 0x138: this frame's damage */
    s8 hitStop;                      /* 0x13C: frames both stand still after the hit (the name is a guess) */
    /* 0x13D: which step of the hurt action (action 3) the hit starts: Char_TakePendingHit copies it to act[1]. 0x80
       and up: a strong hit, which starts action 5 instead */
    u8 hurtStep;
    u8 hitMotion;                    /* 0x13E: which reaction (the name is a guess) */
    u8 hitPending;                   /* 0x13F: it has a hit to answer */
    u8 hitStrength;                  /* 0x140: 0 to 2: row of the reaction motions */
    u8 hitKind;                      /* 0x141: row of gHitEffects */
    u8 hitWeapon;                    /* 0x142: the kind of weapon that hit it */
    u8 hitFlags;                     /* 0x143: 8: no damage; 1, 0x40 other */
    u8 unk144[0x4];
    u8 hitterType;                   /* 0x148: who hit it, as type and number (0xFF none) */
    u8 hitterIndex;                  /* 0x149 */
    u8 hitterOwnerType;              /* 0x14A: and on whose behalf */
    u8 hitterOwnerIndex;             /* 0x14B */
    u8 unk14C;                       /* 0x14C */
    u8 unk14D;
    s16 staggerDamage;               /* 0x14E (the name is a guess) */
    u8 unk150;                       /* 0x150 */
    u8 unk151[0x3];
    f32 wallNormal[3];               /* 0x154: the wall it touched */
    f32 wallPoint[3];                /* 0x160: and where */
    u8 wallFlags;                    /* 0x16C: 1: touched a wall this frame */
    u8 unk16D[0x3];
    f32 floorY;                      /* 0x170: the floor's height (characters: where a fall began) */
    u8 floorKind;                    /* 0x174: 0x81 water, 0xFF none */
    u8 floorSubKind;                 /* 0x175 */
    u16 floorId;                     /* 0x176 */
    f32 floorNormal[3];              /* 0x178 */
    f32 waterY;                      /* 0x184: the water's height */
    u8 inWater;                      /* 0x188 */
    u8 unk189[0x7];
    u32 collMask;                    /* 0x190: what it collides with (grid flags) */
    u32 collMask2;                   /* 0x194 */
    s8 drawn;                        /* 0x198: it was drawn this frame */
    s8 weight;                       /* 0x199: who pushes whom when two actors meet (the name is a guess) */
    u8 unk19A[0x2];
    f32 shadowX;                     /* 0x19C: where its shadow falls */
    f32 shadowZ;                     /* 0x1A0 */
    u16 shadowLength;                /* 0x1A4: (two-point shadows) */
    s16 shadowHeading;               /* 0x1A6 */
    void *shadowDef;                 /* 0x1A8: the shadow's definition (its points or size) */
    f32 sphere[4];                   /* 0x1AC: collision sphere: offset and radius */
    f32 prevSphere[4];               /* 0x1BC: sphere last frame */
    f32 sphereTurned[3];             /* 0x1CC: sphere's offset through the matrix */
    void *hitShape;                  /* 0x1D8: where it can be hit (spheres, ended by radius -1) */
    void *unk1DC;                    /* 0x1DC: -> unkAEC */
    u8 unk1E0[0x2];
    u16 room;                        /* 0x1E2: the room it is in (Options.unk1C is the one we see) */
    MotionTrack motionTracks[12];    /* 0x1E4: its motions, blended; [0] is the main one */
    MotionTrack motionTracks2[12];   /* 0x364: the second copy, for the motion being blended in */
    f32 rootMove[3];                 /* 0x4E4: its motion's own move this frame */
    u8 unk4F0[24];
    f32 unk508;                      /* 0x508 / 0x508 */
    u8 unk50C[8];
    /* 0x514: its motion sets (characters: shared, player's and own; enemies: [2] is the type's, EnemyMotions) */
    union {
        void *motions[3];
        struct { u8 old514K[0x8]; EnemyMotions *anims; };
    };
    s16 motion;                      /* 0x520: the motion it plays */
#ifdef VERSION_F1
    s16 unk_522;                     /* 0x522 */
#endif
    s8 layerCount;                   /* 0x524 / 0x522: how many of layers it uses */
    u8 unk525[VER(0x3, 0x1)];
    f32 probeHit[3];                 /* 0x528 / 0x524: (players) where the probe ahead hit */
    f32 probeNormal[3];              /* 0x534 / 0x530: (players) the normal there */
    u8 probeHitSomething;            /* 0x540 / 0x53C: (players) */
    u8 unk541[0x3];
    s16 hp;                          /* 0x544 / 0x540: health */
    s16 maxHp;                       /* 0x546 / 0x542 */
    /* 0x548 / 0x544: set during an action, and each action clears bit 0 as it starts. 1: tilting to the ground
       (Char_TiltToGround runs tilt on by tiltStep); 2 (File 2): the hold style 0xC weapon is up */
    s16 actionFlags;
    /* 0x54A / 0x546: for this frame: 1 no wall collision, 2 keep the floor, 4 cannot be hit, 8 its motion's
       move unscaled, 0x20 carried by carryMove */
    u16 moveFlags;
    u8 unk54C;
    /* 0x54D / 0x549: enemies: variant in ThingKind.defs; characters: which of its models */
    u8 form;
    u8 unk54E;                       /* 0x54E / 0x54A */
    u8 motionKind;                   /* 0x54F / 0x54B: (characters) what its action is, for others to see */
    u8 unk_550;                      /* 0x550 / 0x54C */
    u8 unk551;                       /* 0x551 / 0x54D */
    u8 lookBone;                     /* 0x552 / 0x54E: the bone others look at */
    u8 castsShadow;                  /* 0x553 / 0x54F */
    u8 unk_554;                      /* 0x554 / 0x550 */
    u8 unk555[VER(0xB, 0xF)];
    IkChain ik[7];                   /* 0x560: (characters) legs (0, 1), arms, ... */
    f32 leftFootY;                   /* 0xAA0: the floor under the left foot */
    f32 rightFootY;                  /* 0xAA4 */
    f32 gravity;                     /* 0xAA8 */
    u8 unkAAC[0x4];
    s32 unkAB0;                      /* 0xAB0 */
    u8 unkAB4[0x4];
    u8 doorPending;                  /* 0xAB8: (characters) a door or the like wants it to go through */
    u8 doorAction;                   /* 0xAB9: which action */
    u8 atDoor;                       /* 0xABA */
    s8 doorModel;                    /* 0xABB */
    f32 standPos[3];                 /* 0xABC: where to stand for it */
    s32 standHeading;                /* 0xAC8 */
    f32 walkOn;                      /* 0xACC: how far to walk on from there */
    s8 doorId;                       /* 0xAD0 */
    union {
        u8 doorSide;                 /* 0xAD1: door or pose side id */
        u8 unkAD1;
    };
    u8 unkAD2[0x2];
    u8 reactionPending;              /* 0xAD4 */
    u8 reaction;                     /* 0xAD5: which (D_006DDA80) */
    u8 unkAD6[20];
    s16 unkAEA;                      /* 0xAEA / 0xAEA */
    u8 unk_AEC[0x30];                /* 0xAEC */

#else
/* What every actor starts with (0x000 to 0xB1B). Included inside struct Character, struct Npc and struct Enemy, with
   ACTOR set to the struct's own name; it is not a header to include anywhere else. */
    s8 active;                       /* 0x000: in use */
    s8 visible;                      /* 0x001 */
    /* 0x002: 0 player character, 1 NPC, 2 enemy, 6 and 7 effects, 9 the thing of an item */
    u8 type;
    u8 kind;                         /* 0x003: a player's number, an NPC's model type, an enemy's type (gThingKinds) */
    u8 unk_4;                        /* 0x004: (enemies) from its set's unk46; per type it picks a table of handlers */
    u8 unk5;                         /* 0x005: (enemies) from its set's unk47; as unk4 */
    u8 index;                        /* 0x006: its place in its pool */
    u8 unk7;                         /* 0x007 */
    u8 act[4];                       /* 0x008: action, its step and two sub-steps */
    s16 timer0;                      /* 0x00C: counters for the current action: each action decides what it counts */
    s16 timer1;                      /* 0x00E */
    s16 timer2;                      /* 0x010 */
    s16 timer3;                      /* 0x012 */
    void *update;                    /* 0x014: the function that runs it each frame (per kind) */
    void (*draw)(struct ACTOR *o);   /* 0x018 */
    struct ACTOR *next;              /* 0x01C: next in its pool's list */
    struct ACTOR *prev;              /* 0x020 */
    void *target;                    /* 0x024: who it goes for or aims at */
    void *unk_28;                    /* 0x028: (the thing of an item) who carries it */
    u8 unk2C[0x4];
    u8 unk30;                        /* 0x030: a character sets its character number here */
    u8 modelSlot;                    /* 0x031: (enemies) its model's slot (D_0042A2C0) */
    u8 noHitTimer;                   /* 0x032: frames before it can be hit again; 0xFF: it cannot be hit */
    u8 variant;                      /* 0x033: (enemies) its variant */
    ACTOR_MODEL *model;              /* 0x034: its loaded model (a Slot1468; characters still read it as ObjModel) */
    f32 pos[3];                      /* 0x038 */
    f32 prevPos[3];                  /* 0x044: pos when the frame began (characters: before the last move) */
    f32 mtx[16];                     /* 0x050: world matrix: rotation from rot; row 3 (0x80) is its position */
    s16 rot[3];                      /* 0x090: angles, 0x10000 a turn; rot[1] is the heading */
    s16 unk96;                       /* 0x096 */
    s16 spin[3];                     /* 0x098: turn per frame */
    u8 unk9E[0x2];
    s16 prevRot[4];                  /* 0x0A0: rot and unk96 when the frame began */
    /* 0x0A8: characters: unit vector ahead of it; enemies that jump keep their fall here ([1] the launch speed) */
    f32 forward[3];
    f32 scale[3];                    /* 0x0B4 */
    f32 vel[3];                      /* 0x0C0: speed per frame */
    f32 accel[3];                    /* 0x0CC: what vel gains a frame (some enemies keep a speed here) */
    f32 pushLocal[3];                /* 0x0D8: a move for this frame in its own directions, then cleared */
    f32 pushWorld[3];                /* 0x0E4: the same in the room's directions */
    f32 moveScale;                   /* 0x0F0: times its motion's own movement */
    u8 partShown[0x20];              /* 0x0F4: per model part: drawn */
    u8 unk114;                       /* 0x114 */
    u8 contactFlags;                 /* 0x115: 1: leave it out of hits and collision */
    u8 touched;                      /* 0x116: something touched it this frame (two pairs below) */
    u8 touch1Type;                   /* 0x117: the first one's type and number, 0xFF none */
    u8 touch1Index;                  /* 0x118 */
    u8 touch2Type;                   /* 0x119 */
    u8 touch2Index;                  /* 0x11A */
    u8 unk11B;                       /* 0x11B: cleared each frame with touched */
    void *partner;                   /* 0x11C: who it holds, or who did the last thing to it */
    f32 hitPos[3];                   /* 0x120: where the hit effect appears in File 2 */
    f32 hitDir[3];                   /* 0x12C: the direction of the hit */
    s32 damage;                      /* 0x138: this frame's damage */
    s8 hitStop;                      /* 0x13C: frames both stand still after the hit (the name is a guess) */
    union {
        u8 unk13D;                   /* 0x13D: 0x80 and up: a strong hit (Char_TakePendingHit) */
        u8 hurtStep;
    };
    u8 hitMotion;                    /* 0x13E: which reaction (the name is a guess) */
    u8 hitPending;                   /* 0x13F: it has a hit to answer */
    u8 hitStrength;                  /* 0x140: 0 to 2: row of the reaction motions */
    u8 hitKind;                      /* 0x141: row of gHitEffects */
    u8 hitWeapon;                    /* 0x142: the kind of weapon that hit it */
    u8 hitFlags;                     /* 0x143: 8: no damage; 1, 0x40 other */
    u8 unk144[0x4];
    u8 hitterType;                   /* 0x148: who hit it, as type and number (0xFF none) */
    u8 hitterIndex;                  /* 0x149 */
    u8 hitterOwnerType;              /* 0x14A: and on whose behalf */
    u8 hitterOwnerIndex;             /* 0x14B */
    u8 unk14C;                       /* 0x14C */
    u8 unk14D;
    s16 staggerDamage;               /* 0x14E (the name is a guess) */
    u8 unk150;                       /* 0x150 */
    u8 unk151[0x3];
    f32 wallNormal[3];               /* 0x154: the wall it touched */
    f32 wallPoint[3];                /* 0x160: and where */
    u8 wallFlags;                    /* 0x16C: 1: touched a wall this frame */
    u8 unk16D[0x3];
    f32 floorY;                      /* 0x170: the floor's height (characters: where a fall began) */
    u8 floorKind;                    /* 0x174: 0x81 water, 0xFF none */
    u8 floorSubKind;                 /* 0x175 */
    u16 floorId;                     /* 0x176 */
    f32 floorNormal[3];              /* 0x178 */
    f32 waterY;                      /* 0x184: the water's height */
    u8 inWater;                      /* 0x188 */
    u8 unk189[0x7];
    u32 collMask;                    /* 0x190: what it collides with (grid flags) */
    u32 collMask2;                   /* 0x194 */
    s8 drawn;                        /* 0x198: it was drawn this frame */
    s8 weight;                       /* 0x199: who pushes whom when two actors meet (the name is a guess) */
    u8 unk19A[0x2];
    f32 shadowX;                     /* 0x19C: where its shadow falls */
    f32 shadowZ;                     /* 0x1A0 */
    u16 shadowLength;                /* 0x1A4: (two-point shadows) */
    s16 shadowHeading;               /* 0x1A6 */
    void *shadowDef;                 /* 0x1A8: the shadow's definition (its points or size) */
    f32 sphere[4];                   /* 0x1AC: collision sphere: offset and radius */
    f32 prevSphere[4];               /* 0x1BC: sphere last frame */
    f32 sphereTurned[3];             /* 0x1CC: sphere's offset through the matrix */
    void *hitShape;                  /* 0x1D8: where it can be hit (spheres, ended by radius -1) */
    void *unk1DC;                    /* 0x1DC: -> unkAEC */
    u8 unk1E0[0x2];
    u16 room;                        /* 0x1E2: the room it is in (Options.unk1C is the one we see) */
    MotionTrack motionTracks[12];    /* 0x1E4: its motions, blended; [0] is the main one */
    MotionTrack motionTracks2[12];   /* 0x364: the second copy, for the motion being blended in */
    f32 rootMove[3];                 /* 0x4E4: its motion's own move this frame */
    u8 unk4F0[24];
    f32 unk508;                      /* 0x508 / 0x508 */
    u8 unk50C[8];
    /* 0x514: its motion sets (characters: shared, player's and own; enemies: [2] is the type's, EnemyMotions) */
    union {
        void *motions[3];
        struct { u8 old514K[0x8]; EnemyMotions *anims; };
    };
    s16 motion;                      /* 0x520: the motion it plays */
#ifdef VERSION_F1
    s16 unk_522;                     /* 0x522 */
#endif
    s8 layerCount;                   /* 0x524 / 0x522: how many of layers it uses */
    u8 unk525[VER(0x3, 0x1)];
    f32 probeHit[3];                 /* 0x528 / 0x524: (players) where the probe ahead hit */
    f32 probeNormal[3];              /* 0x534 / 0x530: (players) the normal there */
    u8 probeHitSomething;            /* 0x540 / 0x53C: (players) */
    u8 unk541[0x3];
    s16 hp;                          /* 0x544 / 0x540: health */
    s16 maxHp;                       /* 0x546 / 0x542 */
    union {
        s16 unk548;
        s16 hurtFlags;
        s16 actionFlags;
    };                      /* 0x548 / 0x544: flags; actions clear bit 0 when they start */
    /* 0x54A / 0x546: for this frame: 1 no wall collision, 2 keep the floor, 4 cannot be hit, 8 its motion's
       move unscaled, 0x20 carried by carryMove */
    u16 moveFlags;
    u8 unk54C;
    /* 0x54D / 0x549: enemies: variant in ThingKind.defs; characters: which of its models */
    u8 form;
    u8 unk54E;                       /* 0x54E / 0x54A */
    u8 motionKind;                   /* 0x54F / 0x54B: (characters) what its action is, for others to see */
    u8 unk_550;                      /* 0x550 / 0x54C */
    u8 unk551;                       /* 0x551 / 0x54D */
    u8 lookBone;                     /* 0x552 / 0x54E: the bone others look at */
    u8 castsShadow;                  /* 0x553 / 0x54F */
    u8 unk_554;                      /* 0x554 / 0x550 */
    u8 unk555[VER(0xB, 0xF)];
    IkChain ik[7];                   /* 0x560: (characters) legs (0, 1), arms, ... */
    f32 leftFootY;                   /* 0xAA0: the floor under the left foot */
    f32 rightFootY;                  /* 0xAA4 */
    f32 gravity;                     /* 0xAA8 */
    u8 unkAAC[0x4];
    s32 unkAB0;                      /* 0xAB0 */
    u8 unkAB4[0x4];
    u8 doorPending;                  /* 0xAB8: (characters) a door or the like wants it to go through */
    u8 doorAction;                   /* 0xAB9: which action */
    u8 atDoor;                       /* 0xABA */
    s8 doorModel;                    /* 0xABB */
    f32 standPos[3];                 /* 0xABC: where to stand for it */
    s32 standHeading;                /* 0xAC8 */
    f32 walkOn;                      /* 0xACC: how far to walk on from there */
    s8 doorId;                       /* 0xAD0 */
    union {
        u8 doorSide;                 /* 0xAD1: door or pose side id */
        u8 unkAD1;
    };
    u8 unkAD2[0x2];
    u8 reactionPending;              /* 0xAD4 */
    u8 reaction;                     /* 0xAD5: which (D_006DDA80) */
    u8 unkAD6[20];
    s16 unkAEA;                      /* 0xAEA / 0xAEA */
    u8 unk_AEC[0x30];                /* 0xAEC */

#endif
