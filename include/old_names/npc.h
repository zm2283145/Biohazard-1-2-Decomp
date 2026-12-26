#if defined(UPSTREAM_F2_PORT_2)
    OBJ_FIELDS(Npc)
    u8 unkDA2[0xE58 - 0xDA2];
#ifdef VERSION_F2
    u8 f2_unkE5C[0xC];  /* File 2: from unkE58 on 0x10 higher (OBJ_FIELDS ends 4 higher) */
#endif
    s32 unkE58[4][2][9]; /* 0xE58 */
    u8 unkF78[0xFB4 - 0xF78];
#ifdef VERSION_F2
    u8 f2_unkFC4[0xC];  /* from held on 0x1C higher */
#endif
    u8 o_held;            /* 0xFB4 */
    u8 o_slot;            /* 0xFB5: its gNpcRecords record */
    u8 o_unkFB6;
    u8 unkFB7;          /* 0xFB7 */
    s8 unkFB8[4];       /* 0xFB8 */
    u8 o_unkFBC[0xFCA - 0xFBC];
    s16 unkFCA;         /* 0xFCA: frames before it looks for a player again */
    u8 unkFCC;
    s8 unkFCD;          /* 0xFCD: how it looks for a player (Npc_FindWantedTarget) */
    u8 o_unkFCE;
    s8 unkFCF;          /* 0xFCF: state */
    u8 unkFD0[4];       /* 0xFD0 */
    u8 unkFD4[2];
    u8 o_unkFD6;          /* 0xFD6 */
    s8 o_unkFD7;          /* 0xFD7 */
    f32 unkFD8;         /* 0xFD8: how near it follows */
    f32 unkFDC[3];      /* 0xFDC: where it walks to */
    u8 unkFE8[0xFF4 - 0xFE8];
    u16 unkFF4;         /* 0xFF4 */
    u8 unkFF6;          /* 0xFF6: what it looks for (a player number, character, NPC model...) */
    u8 o_unkFF7[0x101F - 0xFF7];
    u8 o_unk101F;         /* 0x101F */
    u8 o_unk1020;         /* 0x1020 */
    u8 o_unk1021[3];
    struct Character *unk1024; /* 0x1024: the player it found */
    u8 o_unk1028[0x102C - 0x1028];
    s8 o_unk102C;         /* 0x102C */
    u8 o_unk102D[0x1040 - 0x102D];
    s32 o_unk1040[3];     /* 0x1040 */
#ifdef VERSION_F2
    u8 unk104C[0x1134 - 0x104C - 4]; /* File 2: from unk1134 on 0x18 higher */
#else
    u8 unk104C[0x1134 - 0x104C];
#endif
    u8 o_unk1134[4];      /* 0x1134 */
    s8 o_unk1138;         /* 0x1138: a Npc_SendActionToOthers request pending */
    u8 o_unk1139;         /* 0x1139: its argument */
    u8 o_unk113A[2];
    u8 o_unk113C;         /* 0x113C */
    u8 unk113D[0x1150 - 0x113D];
    s32 o_unk1150;        /* 0x1150 */
    u8 o_unk1154;         /* 0x1154 */
    u8 o_unk1155[0x1162 - 0x1155];
    s8 o_unk1162;         /* 0x1162 */
#ifdef VERSION_F2
    u8 o_unk1163[0x1170 - 0x1163 - 8];
#else
    u8 o_unk1163[0x1170 - 0x1163];
#endif
#elif defined(UPSTREAM_F2_PORT)
    OBJ_FIELDS(Npc)
    u8 unkDA2[0xE58 - 0xDA2];
#ifdef VERSION_F2
    u8 f2_unkE5C[0xC];  /* File 2: from unkE58 on 0x10 higher (OBJ_FIELDS ends 4 higher) */
#endif
    s32 unkE58[4][2][9]; /* 0xE58 */
    u8 unkF78[0xFB4 - 0xF78];
#ifdef VERSION_F2
    u8 f2_unkFC4[0xC];  /* from held on 0x1C higher */
#endif
    u8 o_held;            /* 0xFB4 */
    u8 o_slot;            /* 0xFB5: its D_003614F0 record */
    u8 o_unkFB6;
    u8 unkFB7;          /* 0xFB7 */
    s8 unkFB8[4];       /* 0xFB8 */
    u8 o_unkFBC[0xFCA - 0xFBC];
    s16 unkFCA;         /* 0xFCA: frames before it looks for a player again */
    u8 unkFCC;
    s8 unkFCD;          /* 0xFCD: how it looks for a player (Npc_FindWantedTarget) */
    u8 o_unkFCE;
    s8 unkFCF;          /* 0xFCF: state */
    u8 unkFD0[4];       /* 0xFD0 */
    u8 unkFD4[2];
    u8 o_unkFD6;          /* 0xFD6 */
    s8 o_unkFD7;          /* 0xFD7 */
    f32 unkFD8;         /* 0xFD8: how near it follows */
    f32 unkFDC[3];      /* 0xFDC: where it walks to */
    u8 unkFE8[0xFF4 - 0xFE8];
    u16 unkFF4;         /* 0xFF4 */
    u8 unkFF6;          /* 0xFF6: what it looks for (a player number, character, NPC model...) */
    u8 o_unkFF7[0x101F - 0xFF7];
    u8 o_unk101F;         /* 0x101F */
    u8 o_unk1020;         /* 0x1020 */
    u8 o_unk1021[3];
    struct Character *unk1024; /* 0x1024: the player it found */
    u8 o_unk1028[0x102C - 0x1028];
    s8 o_unk102C;         /* 0x102C */
    u8 o_unk102D[0x1040 - 0x102D];
    s32 o_unk1040[3];     /* 0x1040 */
#ifdef VERSION_F2
    u8 unk104C[0x1134 - 0x104C - 4]; /* File 2: from unk1134 on 0x18 higher */
#else
    u8 unk104C[0x1134 - 0x104C];
#endif
    u8 o_unk1134[4];      /* 0x1134 */
    s8 o_unk1138;         /* 0x1138: a pack_actor_transition_selector_message_and_update_local_record_mirror_candidate request pending */
    u8 o_unk1139;         /* 0x1139: its argument */
    u8 o_unk113A[2];
    u8 o_unk113C;         /* 0x113C */
    u8 unk113D[0x1150 - 0x113D];
    s32 o_unk1150;        /* 0x1150 */
    u8 o_unk1154;         /* 0x1154 */
    u8 o_unk1155[0x1162 - 0x1155];
    s8 o_unk1162;         /* 0x1162 */
#ifdef VERSION_F2
    u8 o_unk1163[0x1170 - 0x1163 - 8];
#else
    u8 o_unk1163[0x1170 - 0x1163];
#endif

#else
    OBJ_FIELDS(Npc)
    u8 unkDA2[0xE58 - 0xDA2];
#ifdef VERSION_F2
    u8 f2_unkE5C[0xC];  /* File 2: from unkE58 on 0x10 higher (OBJ_FIELDS ends 4 higher) */
#endif
    s32 unkE58[4][2][9]; /* 0xE58 */
    u8 unkF78[0xFB4 - 0xF78];
#ifdef VERSION_F2
    u8 f2_unkFC4[0xC];  /* from held on 0x1C higher */
#endif
    u8 o_held;            /* 0xFB4 */
    u8 o_slot;            /* 0xFB5: its D_003614F0 record */
    u8 o_unkFB6;
    u8 unkFB7;          /* 0xFB7 */
    s8 unkFB8[4];       /* 0xFB8 */
    u8 o_unkFBC[0xFCA - 0xFBC];
    s16 unkFCA;         /* 0xFCA: frames before it looks for a player again */
    u8 unkFCC;
    s8 unkFCD;          /* 0xFCD: how it looks for a player (Npc_FindWantedTarget) */
    u8 o_unkFCE;
    s8 unkFCF;          /* 0xFCF: state */
    u8 unkFD0[4];       /* 0xFD0 */
    u8 unkFD4[2];
    u8 o_unkFD6;          /* 0xFD6 */
    s8 o_unkFD7;          /* 0xFD7 */
    f32 unkFD8;         /* 0xFD8: how near it follows */
    f32 unkFDC[3];      /* 0xFDC: where it walks to */
    u8 unkFE8[0xFF4 - 0xFE8];
    u16 unkFF4;         /* 0xFF4 */
    u8 unkFF6;          /* 0xFF6: what it looks for (a player number, character, NPC model...) */
    u8 o_unkFF7[0x101F - 0xFF7];
    u8 o_unk101F;         /* 0x101F */
    u8 o_unk1020;         /* 0x1020 */
    u8 o_unk1021[3];
    struct Character *unk1024; /* 0x1024: the player it found */
    u8 o_unk1028[0x102C - 0x1028];
    s8 o_unk102C;         /* 0x102C */
    u8 o_unk102D[0x1040 - 0x102D];
    s32 o_unk1040[3];     /* 0x1040 */
#ifdef VERSION_F2
    u8 unk104C[0x1134 - 0x104C - 4]; /* File 2: from unk1134 on 0x18 higher */
#else
    u8 unk104C[0x1134 - 0x104C];
#endif
    u8 o_unk1134[4];      /* 0x1134 */
    s8 o_unk1138;         /* 0x1138: a pack_actor_transition_selector_message_and_update_local_record_mirror_candidate request pending */
    u8 o_unk1139;         /* 0x1139: its argument */
    u8 o_unk113A[2];
    u8 o_unk113C;         /* 0x113C */
    u8 unk113D[0x1150 - 0x113D];
    s32 o_unk1150;        /* 0x1150 */
    u8 o_unk1154;         /* 0x1154 */
    u8 o_unk1155[0x1162 - 0x1155];
    s8 o_unk1162;         /* 0x1162 */
#ifdef VERSION_F2
    u8 o_unk1163[0x1170 - 0x1163 - 8];
#else
    u8 o_unk1163[0x1170 - 0x1163];
#endif

#endif
