#if defined(UPSTREAM_F2_PORT_2)
#include "old_names/obj_fields.h"
#ifdef VERSION_F1_PAL
    OBJ_FIELDS_LAYOUT(Character, u8 palB1C[0x18];, 4)
#else
    OBJ_FIELDS(Character)
#endif
    u8 unkDA2;          /* 0xDA2: the item (unkD92) */
    u8 unkDA3;          /* 0xDA3: the other one, or its holder */
    u8 unkDA4;          /* 0xDA4: the holder */
    u8 o_unkDA5;
    u8 unkDA6;          /* 0xDA6: (online) the last request's number */
    u8 unkDA7;          /* 0xDA7: (online) the current request */
    s8 o_talk;            /* 0xDA8: (players) wants to ad-lib */
    s8 o_talkCmd;         /* 0xDA9: which (D_0023AFA8 / D_0023AFB0) */
    s16 o_unkDAA;         /* 0xDAA */
#ifdef VERSION_F2
    u16 o_others[4];      /* 0xDB0: (players) the other players' characters (0xFF: none) */
    u16 o_othersModel[4]; /* 0xDB8: and the NPC model + 1 each has (0: none) */
#else
    s8 o_others[4];       /* 0xDAC: (players) the other players' characters (-1: none) */
#endif
    s32 o_talkWait;       /* 0xDB0: frames before it may talk again */
    s32 unkDB4;         /* 0xDB4: the reply it talks with */
    u8 o_unkDB8[0xDBC - 0xDB8];
    s16 unkDBC;         /* 0xDBC: frames left of ... */
    s16 o_unkDBE;         /* 0xDBE */
    s8 unkDC0;          /* 0xDC0 */
    s8 o_unkDC1;          /* 0xDC1 */
    s16 unkDC2;         /* 0xDC2: who it talks to: a character, or an NPC's model + 1 (-1) */
    s8 o_unkDC4;
    s8 unkDC5;          /* 0xDC5: keep unkDC2 while within 300 */
    s8 o_unkDC6;
    s8 unkDC7;          /* 0xDC7: (an NPC) our player number, else -1 */
    s32 unkDC8;         /* 0xDC8: it has talked */
    s32 unkDCC;         /* 0xDCC: frames between its last two talks */
    s32 unkDD0;         /* 0xDD0: frames since it last talked */
    u8 o_unkDD4[0xE58 - 0xDD4];
    f32 unkE58[4][2][9];  /* 0xE58: the eyes' drift (Face_UpdateEyes; 3 used of each 9) */
    Ctrl o_ctrl;          /* 0xF78: (players) the controls */
    s16 unkFA8;         /* 0xFA8: (players) the stick's angle when the camera cut */
    s8 unkFAA;          /* 0xFAA: (players) keep the old direction since the cut */
    u8 o_unkFAB;
    s32 o_unkFAC;         /* 0xFAC: (players, online) */
#ifdef VERSION_F2
    u8 f2_unkFB0[8];    /* 0xC more here: from unkFB0 on File 2's fields sit 0x1C higher */
    s16 f2_unkFC8;      /* 0xFC8 (File 2): frames the aim step waits, set as the weapon comes up */
    u8 f2_unkFCA[2];
#endif
    u8 unkFB0[0xFB4 - 0xFB0];
    u8 o_held;            /* 0xFB4: (enemies) what they hold, 0xFF nothing */
    u8 o_unkFB5[2];
    u8 o_way;             /* 0xFB7: how it moves (Npc_StepWay) */
    u8 o_wayStep;         /* 0xFB8 */
    u8 o_unkFB9[0xFCC - 0xFB9];
    u8 o_unkFCC;          /* 0xFCC */
    u8 o_unkFCD[0xFDC - 0xFCD];
    f32 unkFDC[3];      /* 0xFDC: (way 1) where it walks to */
    u8 unkFE8[0xFF0 - 0xFE8];
#ifdef VERSION_F2
    u8 f2_unk100C;      /* (isNpc is at 0xBB4) */
#else
    u8 o_isNpc;           /* 0xFF0: (players) a computer-controlled partner */
#endif
    /* the partner's AI (SINGLE.BIN) */
    u8 o_unkFF1;          /* 0xFF1 */
    u8 o_unkFF2[2];
    u16 unkFF4;         /* 0xFF4 */
    u16 unkFF6;         /* 0xFF6: unkFF4 before */
    u16 unkFF8;         /* 0xFF8 */
    u16 unkFFA;         /* 0xFFA: unkFF8 before */
    u8 unkFFC[4];       /* 0xFFC: (partners) the thinking step's state */
    u16 unk1000[4];     /* 0x1000: (partners) its timers */
    u8 unk1008[4];      /* 0x1008: (partners) the thinking step's sub-step */
    s8 unk100C;         /* 0x100C: (partners) the place they wait at */
    s8 unk100D;         /* 0x100D: (partners) the place it heads for */
    s8 unk100E;         /* 0x100E: (partners) the place it goes to next */
    s8 unk100F;         /* 0x100F: unk100E before */
    f32 unk1010[3];     /* 0x1010: (partners) where it heads */
    f32 unk101C[3];     /* 0x101C: unk100E's point */
    f32 unk1028[3];     /* 0x1028: unk100F's */
    s32 o_unk1034;        /* 0x1034 */
    u16 unk1038;        /* 0x1038: (partners) the heading it wants */
    u8 o_unk103A;         /* 0x103A: (partners) the moving step's state */
    u8 o_unk103B;         /* 0x103B: (partners) the thinking step's next state */
    u8 o_unk103C[2];
    u8 o_unk103E;         /* 0x103E: (partners) an index into D_0083952C */
    u8 o_unk103F;         /* 0x103F */
    u16 unk1040;        /* 0x1040: (partners) a step's frame limit */
    u16 o_unk1042;
    u16 unk1044;        /* 0x1044: (partners) a step's frame count */
    u8 o_unk1046[2];
    u32 unk1048;        /* 0x1048: (partners) flags (4, 0x10) */
    u8 unk104C[0x1054 - 0x104C];
    u16 unk1054;        /* 0x1054: (partners) how it moves (1, 2, 8, 9: climbing...) */
    u16 o_unk1056;        /* 0x1056 */
    u16 unk1058;        /* 0x1058: (partners) the room it heads for */
    s8 o_unk105A;         /* 0x105A */
    u8 o_unk105B;         /* 0x105B */
    u8 o_unk105C[4];
    s32 o_unk1060;        /* 0x1060: (partners) frames left */
    u8 o_unk1064;         /* 0x1064 */
    s8 unk1065;         /* 0x1065: (partners) the place it was at when it last looked for a way */
    s8 unk1066;         /* 0x1066: (partners) unk100C when it set out */
    s8 o_mode;            /* 0x1067: its D_00838860 entry */
    struct Character *unk1068; /* 0x1068: (partners) the character it watches */
    u8 unk106C;         /* 0x106C: (partners) how near the nearest dangerous enemy is (0-2, 3 none) */
    u8 unk106D;         /* 0x106D: unk106C last frame */
    s8 unk106E;         /* 0x106E: that enemy (gEnemyPool index; -1 none) */
    u8 unk106F;         /* 0x106F: unk54F last frame */
    u16 o_unk1070;        /* 0x1070 */
    u16 unk1072;        /* 0x1072: (partners) frames to the next idle remark */
    s8 o_unk1074;         /* 0x1074 */
    u8 o_unk1075;         /* 0x1075 */
    u8 o_unk1076;         /* 0x1076: unk1075 last frame */
    u8 unk1077;         /* 0x1077: in danger (by gDangerRules) */
#ifdef VERSION_F2
    u8 o_f2_unk1094[4];   /* File 2: from unk1078 on its fields sit 0x20 higher */
#endif
    u8 unk1078;         /* 0x1078: Player_GetHealthLevel's */
    u8 unk1079;         /* 0x1079: unk1078 last frame */
    u8 unk107A;         /* 0x107A: Player_GetVirusLevel's */
    u8 unk107B;         /* 0x107B: unk107A last frame */
    u16 o_unk107C;        /* 0x107C */
    u8 unk107E;         /* 0x107E: (partners) enemies in view */
    u8 unk107F;         /* 0x107F: unk107E last frame */
    u8 o_unk1080;         /* 0x1080 */
    u8 o_unk1081;         /* 0x1081: (partners) 1/2 when the other partner leads */
    u8 o_unk1082;         /* 0x1082: unk1075 changed */
    u8 o_unk1083;         /* 0x1083 */
    u16 o_unk1084;        /* 0x1084: frames unk10B8 holds */
    u16 o_unk1086;        /* 0x1086 */
    u16 o_unk1088;        /* 0x1088 */
    u16 o_unk108A;        /* 0x108A */
#ifdef VERSION_F2
    u8 unk108C[1];      /* 0x10AC */
    u8 unk1090;         /* 0x10AD: (partners) an item */
    u8 unk1094;         /* 0x10AE: (partners) where the item is */
    u8 unk1095;         /* 0x10AF: (partners) an item was found */
    u16 o_unk1096;        /* 0x10B0 */
    u8 o_f2_unk10B2[2];
    u16 f2_unk10B4;     /* 0x10B4: (partners) set: busy (Partner_IsReadyToAct) */
    u8 o_f2_unk10B6[4];
    u16 f2_unk10BA;     /* 0x10BA: (partners) 0x100: no healing (Partner_PickHealingItem) */
    u8 o_unk1098;         /* 0x10BC */
    u8 o_unk1099;         /* 0x10BD */
    u16 o_unk109A;        /* 0x10BE */
    s32 o_unk109C;        /* 0x10C0 */
    s32 o_unk10A0;        /* 0x10C4 */
    u8 o_f2_unk10C8[4];   /* from unk10A4 on File 2's fields sit 0x28 higher */
#else
    u8 unk108C[4];
    s32 unk1090;        /* 0x1090: (partners) an item (Partner_PickHealingItem's, or ours in hand) */
    u8 unk1094;         /* 0x1094: (partners) where the item is */
    u8 unk1095;         /* 0x1095: (partners) an item was found */
    u16 o_unk1096;        /* 0x1096 */
    u8 o_unk1098;         /* 0x1098 */
    u8 o_unk1099;         /* 0x1099 */
    u16 o_unk109A;        /* 0x109A */
    s32 o_unk109C;        /* 0x109C */
    s32 o_unk10A0;        /* 0x10A0 */
#endif
    u32 unk10A4;        /* 0x10A4: (partners) frames stuck */
    s8 o_unk10A8;         /* 0x10A8 */
    u8 o_unk10A9;         /* 0x10A9 */
    s16 o_unk10AA;        /* 0x10AA */
    void *o_modeInfo;     /* 0x10AC: &D_00838860[mode] */
    u8 unk10B0[8];      /* 0x10B0: from modeInfo */
    u8 unk10B8[8];      /* 0x10B8 */
    u8 unk10C0[8];      /* 0x10C0 */
    u8 unk10C8[8];      /* 0x10C8: unk10B0 + unk10B8 + unk10C0 */
#ifdef VERSION_F2
    u8 o_unk10D0[0x10E0 - 0x10D0 - 8];
#else
    u8 o_unk10D0[0x10E0 - 0x10D0];
#endif
#elif defined(UPSTREAM_F2_PORT)
#include "old_names/obj_fields.h"
#ifdef VERSION_F1_PAL
    OBJ_FIELDS_LAYOUT(Character, u8 palB1C[0x18];, 4)
#else
    OBJ_FIELDS(Character)
#endif
    u8 unkDA2;          /* 0xDA2: the item (unkD92) */
    u8 unkDA3;          /* 0xDA3: the other one, or its holder */
    u8 unkDA4;          /* 0xDA4: the holder */
    u8 o_unkDA5;
    u8 unkDA6;          /* 0xDA6: (online) the last request's number */
    u8 unkDA7;          /* 0xDA7: (online) the current request */
    s8 o_talk;            /* 0xDA8: (players) wants to ad-lib */
    s8 o_talkCmd;         /* 0xDA9: which (D_0023AFA8 / D_0023AFB0) */
    s16 o_unkDAA;         /* 0xDAA */
#ifdef VERSION_F2
    u16 o_others[4];      /* 0xDB0: (players) the other players' characters (0xFF: none) */
    u16 o_othersModel[4]; /* 0xDB8: and the NPC model + 1 each has (0: none) */
#else
    s8 o_others[4];       /* 0xDAC: (players) the other players' characters (-1: none) */
#endif
    s32 o_talkWait;       /* 0xDB0: frames before it may talk again */
    s32 unkDB4;         /* 0xDB4: the reply it talks with */
    u8 o_unkDB8[0xDBC - 0xDB8];
    s16 unkDBC;         /* 0xDBC: frames left of ... */
    s16 o_unkDBE;         /* 0xDBE */
    s8 unkDC0;          /* 0xDC0 */
    s8 o_unkDC1;          /* 0xDC1 */
    s16 unkDC2;         /* 0xDC2: who it talks to: a character, or an NPC's model + 1 (-1) */
    s8 o_unkDC4;
    s8 unkDC5;          /* 0xDC5: keep unkDC2 while within 300 */
    s8 o_unkDC6;
    s8 unkDC7;          /* 0xDC7: (an NPC) our player number, else -1 */
    s32 unkDC8;         /* 0xDC8: it has talked */
    s32 unkDCC;         /* 0xDCC: frames between its last two talks */
    s32 unkDD0;         /* 0xDD0: frames since it last talked */
    u8 o_unkDD4[0xE58 - 0xDD4];
    f32 unkE58[4][2][9];  /* 0xE58: the eyes' drift (Face_UpdateEyes; 3 used of each 9) */
    Ctrl o_ctrl;          /* 0xF78: (players) the controls */
    s16 unkFA8;         /* 0xFA8: (players) the stick's angle when the camera cut */
    s8 unkFAA;          /* 0xFAA: (players) keep the old direction since the cut */
    u8 o_unkFAB;
    s32 o_unkFAC;         /* 0xFAC: (players, online) */
#ifdef VERSION_F2
    u8 f2_unkFB0[8];    /* 0xC more here: from unkFB0 on File 2's fields sit 0x1C higher */
    s16 f2_unkFC8;      /* 0xFC8 (File 2): frames the aim step waits, set as the weapon comes up */
    u8 f2_unkFCA[2];
#endif
    u8 unkFB0[0xFB4 - 0xFB0];
    u8 o_held;            /* 0xFB4: (enemies) what they hold, 0xFF nothing */
    u8 o_unkFB5[2];
    u8 o_way;             /* 0xFB7: how it moves (Npc_StepWay) */
    u8 o_wayStep;         /* 0xFB8 */
    u8 o_unkFB9[0xFCC - 0xFB9];
    u8 o_unkFCC;          /* 0xFCC */
    u8 o_unkFCD[0xFDC - 0xFCD];
    f32 unkFDC[3];      /* 0xFDC: (way 1) where it walks to */
    u8 unkFE8[0xFF0 - 0xFE8];
#ifdef VERSION_F2
    u8 f2_unk100C;      /* (isNpc is at 0xBB4) */
#else
    u8 o_isNpc;           /* 0xFF0: (players) a computer-controlled partner */
#endif
    /* the partner's AI (SINGLE.BIN) */
    u8 o_unkFF1;          /* 0xFF1 */
    u8 o_unkFF2[2];
    u16 unkFF4;         /* 0xFF4 */
    u16 unkFF6;         /* 0xFF6: unkFF4 before */
    u16 unkFF8;         /* 0xFF8 */
    u16 unkFFA;         /* 0xFFA: unkFF8 before */
    u8 unkFFC[4];       /* 0xFFC: (partners) the thinking step's state */
    u16 unk1000[4];     /* 0x1000: (partners) its timers */
    u8 unk1008[4];      /* 0x1008: (partners) the thinking step's sub-step */
    s8 unk100C;         /* 0x100C: (partners) the place they wait at */
    s8 unk100D;         /* 0x100D: (partners) the place it heads for */
    s8 unk100E;         /* 0x100E: (partners) the place it goes to next */
    s8 unk100F;         /* 0x100F: unk100E before */
    f32 unk1010[3];     /* 0x1010: (partners) where it heads */
    f32 unk101C[3];     /* 0x101C: unk100E's point */
    f32 unk1028[3];     /* 0x1028: unk100F's */
    s32 o_unk1034;        /* 0x1034 */
    u16 unk1038;        /* 0x1038: (partners) the heading it wants */
    u8 o_unk103A;         /* 0x103A: (partners) the moving step's state */
    u8 o_unk103B;         /* 0x103B: (partners) the thinking step's next state */
    u8 o_unk103C[2];
    u8 o_unk103E;         /* 0x103E: (partners) an index into D_0083952C */
    u8 o_unk103F;         /* 0x103F */
    u16 unk1040;        /* 0x1040: (partners) a step's frame limit */
    u16 o_unk1042;
    u16 unk1044;        /* 0x1044: (partners) a step's frame count */
    u8 o_unk1046[2];
    u32 unk1048;        /* 0x1048: (partners) flags (4, 0x10) */
    u8 unk104C[0x1054 - 0x104C];
    u16 unk1054;        /* 0x1054: (partners) how it moves (1, 2, 8, 9: climbing...) */
    u16 o_unk1056;        /* 0x1056 */
    u16 unk1058;        /* 0x1058: (partners) the room it heads for */
    s8 o_unk105A;         /* 0x105A */
    u8 o_unk105B;         /* 0x105B */
    u8 o_unk105C[4];
    s32 o_unk1060;        /* 0x1060: (partners) frames left */
    u8 o_unk1064;         /* 0x1064 */
    s8 unk1065;         /* 0x1065: (partners) the place it was at when it last looked for a way */
    s8 unk1066;         /* 0x1066: (partners) unk100C when it set out */
    s8 o_mode;            /* 0x1067: its D_00838860 entry */
    struct Character *unk1068; /* 0x1068: (partners) the character it watches */
    u8 unk106C;         /* 0x106C: (partners) how near the nearest dangerous enemy is (0-2, 3 none) */
    u8 unk106D;         /* 0x106D: unk106C last frame */
    s8 unk106E;         /* 0x106E: that enemy (gEnemyPool index; -1 none) */
    u8 unk106F;         /* 0x106F: unk54F last frame */
    u16 o_unk1070;        /* 0x1070 */
    u16 unk1072;        /* 0x1072: (partners) frames to the next idle remark */
    s8 o_unk1074;         /* 0x1074 */
    u8 o_unk1075;         /* 0x1075 */
    u8 o_unk1076;         /* 0x1076: unk1075 last frame */
    u8 unk1077;         /* 0x1077: in danger (by gDangerRules) */
#ifdef VERSION_F2
    u8 o_f2_unk1094[4];   /* File 2: from unk1078 on its fields sit 0x20 higher */
#endif
    u8 unk1078;         /* 0x1078: Player_GetHealthLevel's */
    u8 unk1079;         /* 0x1079: unk1078 last frame */
    u8 unk107A;         /* 0x107A: Player_GetVirusLevel's */
    u8 unk107B;         /* 0x107B: unk107A last frame */
    u16 o_unk107C;        /* 0x107C */
    u8 unk107E;         /* 0x107E: (partners) enemies in view */
    u8 unk107F;         /* 0x107F: unk107E last frame */
    u8 o_unk1080;         /* 0x1080 */
    u8 o_unk1081;         /* 0x1081: (partners) 1/2 when the other partner leads */
    u8 o_unk1082;         /* 0x1082: unk1075 changed */
    u8 o_unk1083;         /* 0x1083 */
    u16 o_unk1084;        /* 0x1084: frames unk10B8 holds */
    u16 o_unk1086;        /* 0x1086 */
    u16 o_unk1088;        /* 0x1088 */
    u16 o_unk108A;        /* 0x108A */
#ifdef VERSION_F2
    u8 unk108C[1];      /* 0x10AC */
    u8 unk1090;         /* 0x10AD: (partners) an item */
    u8 unk1094;         /* 0x10AE: (partners) where the item is */
    u8 unk1095;         /* 0x10AF: (partners) an item was found */
    u16 o_unk1096;        /* 0x10B0 */
    u8 o_f2_unk10B2[2];
    u16 f2_unk10B4;     /* 0x10B4: (partners) set: busy (Partner_IsReadyToAct) */
    u8 o_f2_unk10B6[4];
    u16 f2_unk10BA;     /* 0x10BA: (partners) 0x100: no healing (Partner_PickHealingItem) */
    u8 o_unk1098;         /* 0x10BC */
    u8 o_unk1099;         /* 0x10BD */
    u16 o_unk109A;        /* 0x10BE */
    s32 o_unk109C;        /* 0x10C0 */
    s32 o_unk10A0;        /* 0x10C4 */
    u8 o_f2_unk10C8[4];   /* from unk10A4 on File 2's fields sit 0x28 higher */
#else
    u8 unk108C[4];
    s32 unk1090;        /* 0x1090: (partners) an item (Partner_PickHealingItem's, or ours in hand) */
    u8 unk1094;         /* 0x1094: (partners) where the item is */
    u8 unk1095;         /* 0x1095: (partners) an item was found */
    u16 o_unk1096;        /* 0x1096 */
    u8 o_unk1098;         /* 0x1098 */
    u8 o_unk1099;         /* 0x1099 */
    u16 o_unk109A;        /* 0x109A */
    s32 o_unk109C;        /* 0x109C */
    s32 o_unk10A0;        /* 0x10A0 */
#endif
    u32 unk10A4;        /* 0x10A4: (partners) frames stuck */
    s8 o_unk10A8;         /* 0x10A8 */
    u8 o_unk10A9;         /* 0x10A9 */
    s16 o_unk10AA;        /* 0x10AA */
    void *o_modeInfo;     /* 0x10AC: &D_00838860[mode] */
    u8 unk10B0[8];      /* 0x10B0: from modeInfo */
    u8 unk10B8[8];      /* 0x10B8 */
    u8 unk10C0[8];      /* 0x10C0 */
    u8 unk10C8[8];      /* 0x10C8: unk10B0 + unk10B8 + unk10C0 */
#ifdef VERSION_F2
    u8 o_unk10D0[0x10E0 - 0x10D0 - 8];
#else
    u8 o_unk10D0[0x10E0 - 0x10D0];
#endif

#else
#include "old_names/obj_fields.h"
#ifdef VERSION_F1_PAL
    OBJ_FIELDS_LAYOUT(Character, u8 palB1C[0x18];, 4)
#else
    OBJ_FIELDS(Character)
#endif
    u8 unkDA2;          /* 0xDA2: the item (unkD92) */
    u8 unkDA3;          /* 0xDA3: the other one, or its holder */
    u8 unkDA4;          /* 0xDA4: the holder */
    u8 o_unkDA5;
    u8 unkDA6;          /* 0xDA6: (online) the last request's number */
    u8 unkDA7;          /* 0xDA7: (online) the current request */
    s8 o_talk;            /* 0xDA8: (players) wants to ad-lib */
    s8 o_talkCmd;         /* 0xDA9: which (D_0023AFA8 / D_0023AFB0) */
    s16 o_unkDAA;         /* 0xDAA */
#ifdef VERSION_F2
    u16 o_others[4];      /* 0xDB0: (players) the other players' characters (0xFF: none) */
    u16 o_othersModel[4]; /* 0xDB8: and the NPC model + 1 each has (0: none) */
#else
    s8 o_others[4];       /* 0xDAC: (players) the other players' characters (-1: none) */
#endif
    s32 o_talkWait;       /* 0xDB0: frames before it may talk again */
    s32 unkDB4;         /* 0xDB4: the reply it talks with */
    u8 o_unkDB8[0xDBC - 0xDB8];
    s16 unkDBC;         /* 0xDBC: frames left of ... */
    s16 o_unkDBE;         /* 0xDBE */
    s8 unkDC0;          /* 0xDC0 */
    s8 o_unkDC1;          /* 0xDC1 */
    s16 unkDC2;         /* 0xDC2: who it talks to: a character, or an NPC's model + 1 (-1) */
    s8 o_unkDC4;
    s8 unkDC5;          /* 0xDC5: keep unkDC2 while within 300 */
    s8 o_unkDC6;
    s8 unkDC7;          /* 0xDC7: (an NPC) our player number, else -1 */
    s32 unkDC8;         /* 0xDC8: it has talked */
    s32 unkDCC;         /* 0xDCC: frames between its last two talks */
    s32 unkDD0;         /* 0xDD0: frames since it last talked */
    u8 o_unkDD4[0xE58 - 0xDD4];
    f32 unkE58[4][2][9];  /* 0xE58: the eyes' drift (Face_UpdateEyes; 3 used of each 9) */
    Ctrl o_ctrl;          /* 0xF78: (players) the controls */
    s16 unkFA8;         /* 0xFA8: (players) the stick's angle when the camera cut */
    s8 unkFAA;          /* 0xFAA: (players) keep the old direction since the cut */
    u8 o_unkFAB;
    s32 o_unkFAC;         /* 0xFAC: (players, online) */
#ifdef VERSION_F2
    u8 f2_unkFB0[8];    /* 0xC more here: from unkFB0 on File 2's fields sit 0x1C higher */
    s16 f2_unkFC8;      /* 0xFC8 (File 2): frames the aim step waits, set as the weapon comes up */
    u8 f2_unkFCA[2];
#endif
    u8 unkFB0[0xFB4 - 0xFB0];
    u8 o_held;            /* 0xFB4: (enemies) what they hold, 0xFF nothing */
    u8 o_unkFB5[2];
    u8 o_way;             /* 0xFB7: how it moves (Npc_StepWay) */
    u8 o_wayStep;         /* 0xFB8 */
    u8 o_unkFB9[0xFCC - 0xFB9];
    u8 o_unkFCC;          /* 0xFCC */
    u8 o_unkFCD[0xFDC - 0xFCD];
    f32 unkFDC[3];      /* 0xFDC: (way 1) where it walks to */
    u8 unkFE8[0xFF0 - 0xFE8];
#ifdef VERSION_F2
    u8 f2_unk100C;      /* (isNpc is at 0xBB4) */
#else
    u8 o_isNpc;           /* 0xFF0: (players) a computer-controlled partner */
#endif
    /* the partner's AI (SINGLE.BIN) */
    u8 o_unkFF1;          /* 0xFF1 */
    u8 o_unkFF2[2];
    u16 unkFF4;         /* 0xFF4 */
    u16 unkFF6;         /* 0xFF6: unkFF4 before */
    u16 unkFF8;         /* 0xFF8 */
    u16 unkFFA;         /* 0xFFA: unkFF8 before */
    u8 unkFFC[4];       /* 0xFFC: (partners) the thinking step's state */
    u16 unk1000[4];     /* 0x1000: (partners) its timers */
    u8 unk1008[4];      /* 0x1008: (partners) the thinking step's sub-step */
    s8 unk100C;         /* 0x100C: (partners) the place they wait at */
    s8 unk100D;         /* 0x100D: (partners) the place it heads for */
    s8 unk100E;         /* 0x100E: (partners) the place it goes to next */
    s8 unk100F;         /* 0x100F: unk100E before */
    f32 unk1010[3];     /* 0x1010: (partners) where it heads */
    f32 unk101C[3];     /* 0x101C: unk100E's point */
    f32 unk1028[3];     /* 0x1028: unk100F's */
    s32 o_unk1034;        /* 0x1034 */
    u16 unk1038;        /* 0x1038: (partners) the heading it wants */
    u8 o_unk103A;         /* 0x103A: (partners) the moving step's state */
    u8 o_unk103B;         /* 0x103B: (partners) the thinking step's next state */
    u8 o_unk103C[2];
    u8 o_unk103E;         /* 0x103E: (partners) an index into D_0083952C */
    u8 o_unk103F;         /* 0x103F */
    u16 unk1040;        /* 0x1040: (partners) a step's frame limit */
    u16 o_unk1042;
    u16 unk1044;        /* 0x1044: (partners) a step's frame count */
    u8 o_unk1046[2];
    u32 unk1048;        /* 0x1048: (partners) flags (4, 0x10) */
    u8 unk104C[0x1054 - 0x104C];
    u16 unk1054;        /* 0x1054: (partners) how it moves (1, 2, 8, 9: climbing...) */
    u16 o_unk1056;        /* 0x1056 */
    u16 unk1058;        /* 0x1058: (partners) the room it heads for */
    s8 o_unk105A;         /* 0x105A */
    u8 o_unk105B;         /* 0x105B */
    u8 o_unk105C[4];
    s32 o_unk1060;        /* 0x1060: (partners) frames left */
    u8 o_unk1064;         /* 0x1064 */
    s8 unk1065;         /* 0x1065: (partners) the place it was at when it last looked for a way */
    s8 unk1066;         /* 0x1066: (partners) unk100C when it set out */
    s8 o_mode;            /* 0x1067: its D_00838860 entry */
    struct Character *unk1068; /* 0x1068: (partners) the character it watches */
    u8 unk106C;         /* 0x106C: (partners) how near the nearest dangerous enemy is (0-2, 3 none) */
    u8 unk106D;         /* 0x106D: unk106C last frame */
    s8 unk106E;         /* 0x106E: that enemy (gEnemyPool index; -1 none) */
    u8 unk106F;         /* 0x106F: unk54F last frame */
    u16 o_unk1070;        /* 0x1070 */
    u16 unk1072;        /* 0x1072: (partners) frames to the next idle remark */
    s8 o_unk1074;         /* 0x1074 */
    u8 o_unk1075;         /* 0x1075 */
    u8 o_unk1076;         /* 0x1076: unk1075 last frame */
    u8 unk1077;         /* 0x1077: in danger (by gDangerRules) */
#ifdef VERSION_F2
    u8 o_f2_unk1094[4];   /* File 2: from unk1078 on its fields sit 0x20 higher */
#endif
    u8 unk1078;         /* 0x1078: Player_GetHealthLevel's */
    u8 unk1079;         /* 0x1079: unk1078 last frame */
    u8 unk107A;         /* 0x107A: Player_GetVirusLevel's */
    u8 unk107B;         /* 0x107B: unk107A last frame */
    u16 o_unk107C;        /* 0x107C */
    u8 unk107E;         /* 0x107E: (partners) enemies in view */
    u8 unk107F;         /* 0x107F: unk107E last frame */
    u8 o_unk1080;         /* 0x1080 */
    u8 o_unk1081;         /* 0x1081: (partners) 1/2 when the other partner leads */
    u8 o_unk1082;         /* 0x1082: unk1075 changed */
    u8 o_unk1083;         /* 0x1083 */
    u16 o_unk1084;        /* 0x1084: frames unk10B8 holds */
    u16 o_unk1086;        /* 0x1086 */
    u16 o_unk1088;        /* 0x1088 */
    u16 o_unk108A;        /* 0x108A */
#ifdef VERSION_F2
    u8 unk108C[1];      /* 0x10AC */
    u8 unk1090;         /* 0x10AD: (partners) an item */
    u8 unk1094;         /* 0x10AE: (partners) where the item is */
    u8 unk1095;         /* 0x10AF: (partners) an item was found */
    u16 o_unk1096;        /* 0x10B0 */
    u8 o_f2_unk10B2[2];
    u16 f2_unk10B4;     /* 0x10B4: (partners) set: busy (single_actor_ready_for_policy_action_candidate) */
    u8 o_f2_unk10B6[4];
    u16 f2_unk10BA;     /* 0x10BA: (partners) 0x100: no healing (select_single_character_seven_item_for_other_actor_candidate) */
    u8 o_unk1098;         /* 0x10BC */
    u8 o_unk1099;         /* 0x10BD */
    u16 o_unk109A;        /* 0x10BE */
    s32 o_unk109C;        /* 0x10C0 */
    s32 o_unk10A0;        /* 0x10C4 */
    u8 o_f2_unk10C8[4];   /* from unk10A4 on File 2's fields sit 0x28 higher */
#else
    u8 unk108C[4];
    s32 unk1090;        /* 0x1090: (partners) an item (select_single_character_seven_item_for_other_actor_candidate's, or ours in hand) */
    u8 unk1094;         /* 0x1094: (partners) where the item is */
    u8 unk1095;         /* 0x1095: (partners) an item was found */
    u16 o_unk1096;        /* 0x1096 */
    u8 o_unk1098;         /* 0x1098 */
    u8 o_unk1099;         /* 0x1099 */
    u16 o_unk109A;        /* 0x109A */
    s32 o_unk109C;        /* 0x109C */
    s32 o_unk10A0;        /* 0x10A0 */
#endif
    u32 unk10A4;        /* 0x10A4: (partners) frames stuck */
    s8 o_unk10A8;         /* 0x10A8 */
    u8 o_unk10A9;         /* 0x10A9 */
    s16 o_unk10AA;        /* 0x10AA */
    void *o_modeInfo;     /* 0x10AC: &D_00838860[mode] */
    u8 unk10B0[8];      /* 0x10B0: from modeInfo */
    u8 unk10B8[8];      /* 0x10B8 */
    u8 unk10C0[8];      /* 0x10C0 */
    u8 unk10C8[8];      /* 0x10C8: unk10B0 + unk10B8 + unk10C0 */
#ifdef VERSION_F2
    u8 o_unk10D0[0x10E0 - 0x10D0 - 8];
#else
    u8 o_unk10D0[0x10E0 - 0x10D0];
#endif

#endif
