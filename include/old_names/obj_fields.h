/* File 2 keeps unk524 where File 1 has unk522, so its 0x528-0x553 sit 4 bytes lower (unk544 at 0x540, ...) and
   unk554 is 4 bytes longer: from 0x560 on the two agree again. Measured from the two games' identical functions
   (their load and store offsets). From 0xB1C on they differ again (comments give File 1's offsets):
   - 0x18 more bytes before unkB1C (0xB1C-0xBAF sit 0x18 higher);
   - unkB98-unkBBF are reordered: no unkB9A, isNpc (File 1's 0xFF0) at 0xBB4, unkBB0 after unkBBF (0xBD4),
     unkBB4-unkBBF 0x14 higher;
   - 0xBC0-0xBE3 0x18 higher, the pad before unkBF0 8 bytes shorter (0xBF0-0xCCF 0x10 higher), the pad at
     0xCD4 8 bytes shorter (0xCDC-0xCFF 8 higher) and no unkD00 (0xD04-0xDAB 4 higher);
   - after OBJ_FIELDS, DrawObjFull's others are u16 and have a second u16[4] beside them (0xDAC-0xDB0 take 0x10
     bytes), so from talkWait on its fields sit 0x10 higher, from unkFB0 0x1C, and the partner's tail differs
     again (its size is 0x1100). Npc is 0x1180 bytes. */
#ifdef VERSION_F2
#define OBJ_FIELDS_522 s8 unk524; /* 0x522 */ u8 unk523;
#define OBJ_UNK554 0x550
#define OBJ_F2_B1C u8 f2_unkB1C[0x18];
#define OBJ_FIELDS_B98 \
    u8 unkB98;          /* 0xBB0: the character */ \
    s8 unkB99;          /* 0xBB1: uses the shared motions */ \
    u8 unkB9B;          /* 0xBB2: condition */ \
    u8 unkB9C;          /* 0xBB3 */ \
    u8 o_isNpc;           /* 0xBB4: (players) a computer-controlled partner */ \
    u8 unkBB5[3]; \
    s32 unkBA0;         /* 0xBB8: status */ \
    s32 unkBA4;         /* 0xBBC: flags */ \
    f32 unkBA8;         /* 0xBC0: its motion's speed */ \
    s32 unkBAC;         /* 0xBC4 */ \
    u16 unkBB4;         /* 0xBC8: (NPCs) their model + 1 */ \
    u16 unkBB6;         /* 0xBCA */ \
    u16 unkBB8;         /* 0xBCC */ \
    u16 unkBBA;         /* 0xBCE */ \
    u8 o_costume;         /* 0xBD0 */ \
    u8 o_unkBBD; \
    u8 unkBBE;          /* 0xBD2 */ \
    u8 unkBBF; \
    f32 unkBB0;         /* 0xBD4: D_00712280[kind] */
#define OBJ_PAD_BE4 4
#define OBJ_FIELDS_CD0 u8 unkCD0[4];
#define OBJ_FIELDS_D00
#else
#define OBJ_FIELDS_522 u8 o_unk522[2]; s8 unk524; /* 0x524 */ u8 o_unk525[0x528 - 0x525];
#define OBJ_UNK554 0x554
#define OBJ_F2_B1C
#define OBJ_FIELDS_B98 \
    u8 unkB98;          /* 0xB98: the character */ \
    s8 unkB99;          /* 0xB99: uses the shared motions */ \
    u8 o_unkB9A;          /* 0xB9A */ \
    u8 unkB9B;          /* 0xB9B: condition (0 fine, 1 caution, 2 danger, 3 ...) */ \
    u8 unkB9C;          /* 0xB9C */ \
    u8 o_unkB9D[0xBA0 - 0xB9D]; \
    s32 unkBA0;         /* 0xBA0: status (2: danger, 8: poisoned...) */ \
    s32 unkBA4;         /* 0xBA4: flags */ \
    f32 unkBA8;         /* 0xBA8: its motion's speed */ \
    s32 unkBAC;         /* 0xBAC */ \
    f32 unkBB0;         /* 0xBB0: D_00712280[kind] */ \
    u16 unkBB4;         /* 0xBB4: (NPCs) their model + 1 */ \
    u16 unkBB6;         /* 0xBB6: (players) the virus held back: 1 */ \
    u16 unkBB8;         /* 0xBB8: 2 */ \
    u16 unkBBA;         /* 0xBBA */ \
    u8 o_costume;         /* 0xBBC */ \
    u8 o_unkBBD; \
    u8 unkBBE;          /* 0xBBE: (NPCs) the model's virus rate (D_006E6BF0, by its low 3 bits) */ \
    u8 unkBBF;
#define OBJ_PAD_BE4 (0xBF0 - 0xBE4)
#define OBJ_FIELDS_CD0 \
    u8 unkCD0[4]; \
    s16 unkCD4;         /* 0xCD4: (players) added to the gun's elevation (File 1 only) */ \
    u16 unkCD6;         /* 0xCD6: (players) the heading to the aim's target (File 1 only) */ \
    s16 o_unkCD8;         /* 0xCD8 */ \
    u8 o_unkCDA[2];
#define OBJ_FIELDS_D00 u8 o_unkD00[4];
#endif

/* The fields every character shares (up to 0xDA2); T is the struct's own tag. */
#define OBJ_FIELDS(T) OBJ_FIELDS_LAYOUT(T, OBJ_F2_B1C, OBJ_PAD_BE4)
#define OBJ_FIELDS_LAYOUT(T, extra, pad) \
    s8 o_active;          /* 0x000 */ \
    s8 o_visible; \
    u8 o_type;            /* 0x002 */ \
    u8 o_kind;            /* 0x003 */ \
    u8 unk4[2]; \
    u8 unk6;            /* 0x006 */ \
    u8 o_unk7; \
    u8 o_act[4];          /* 0x008: action, its step and sub-steps */ \
    s16 unkC;           /* 0x00C: (players) frames of a status left */ \
    s16 unkE;           /* 0x00E: (players) frames of an action left */ \
    u8 unk10[0x14 - 0x10]; \
    void *o_update;       /* 0x014 */ \
    void (*o_draw)(struct T *o); /* 0x018 */ \
    struct T *o_next; /* 0x01C: next in its pool's list */ \
    struct T *o_prev;     /* 0x020 */ \
    s32 unk24;          /* 0x024: (players) the aim's target */ \
    u8 unk28[0x30 - 0x28]; \
    u8 o_unk30;           /* 0x030 */ \
    u8 unk31[3];        /* 0x031: [1] 0xFF while picking up */ \
    ObjModel *o_model;    /* 0x034 */ \
    f32 unk38[3];       /* 0x038: position */ \
    f32 unk44[3];       /* 0x044: the position before the last move */ \
    u8 unk50[0x80 - 0x50]; \
    f32 unk80[3];       /* 0x080: the position last frame */ \
    u8 unk8C[0x90 - 0x8C]; \
    s16 unk90;          /* 0x090 */ \
    s16 unk92;          /* 0x092: heading */ \
    s16 unk94;          /* 0x094 */ \
    s16 o_unk96; \
    u8 unk98[8]; \
    s16 unkA0[4];       /* 0x0A0: unk90-96 before the last move */ \
    s32 unkA8;          /* 0x0A8 */ \
    s32 unkAC; \
    s32 unkB0; \
    f32 unkB4[3];       /* 0x0B4 */ \
    f32 unkC0[3];       /* 0x0C0: (a speed) */ \
    f32 unkCC[3];       /* 0x0CC */ \
    f32 unkD8[3];       /* 0x0D8 */ \
    f32 unkE4[3];       /* 0x0E4 */ \
    f32 unkF0;          /* 0x0F0 */ \
    u8 unkF4[0x170 - 0xF4]; /* 0x0F4: per model part, drawn */ \
    f32 unk170;         /* 0x170: the height it falls from */ \
    u8 unk174;          /* 0x174: the floor's kind */ \
    u8 unk175; \
    u16 unk176;         /* 0x176: the floor's id */ \
    f32 unk178[3];      /* 0x178: the floor's normal */ \
    f32 unk184;         /* 0x184 */ \
    u8 unk188;          /* 0x188 */ \
    u8 o_unk189[0x190 - 0x189]; \
    u32 unk190;         /* 0x190: (draw flags) */ \
    u8 unk194[0x198 - 0x194]; \
    s8 o_drawn;           /* 0x198 */ \
    s8 unk199;          /* 0x199 */ \
    u8 o_unk19A[2]; \
    f32 unk19C;         /* 0x19C: where the shadow falls (x, z) */ \
    f32 unk1A0;         /* 0x1A0 */ \
    u16 unk1A4;         /* 0x1A4: the shadow's length (two-point shadows) */ \
    s16 unk1A6;         /* 0x1A6: and its direction */ \
    s32 unk1A8;         /* 0x1A8: the blob shadow (s16 [1]: its size) */ \
    f32 unk1AC[2];      /* 0x1AC */ \
    f32 unk1B4[2]; \
    f32 unk1BC[2]; \
    f32 unk1C4[2]; \
    f32 unk1CC[3];      /* 0x1CC: the collision sphere's offset last frame */ \
    s32 unk1D8;         /* 0x1D8 */ \
    void *o_unk1DC;       /* 0x1DC: -> unkAEC */ \
    u8 o_unk1E0[2]; \
    u16 unk1E2;         /* 0x1E2: the room it is in (Options.unk1C is the one we see) */ \
    f32 unk1E4;         /* 0x1E4: the motion's frame */ \
    f32 unk1E8;         /* 0x1E8: the motion's last frame */ \
    u8 unk1EC[0x1F2 - 0x1EC]; \
    u16 unk1F2;         /* 0x1F2: the second motion's id */ \
    u8 unk1F4[0x1F8 - 0x1F4]; \
    f32 unk1F8;         /* 0x1F8: weight of the first motion channel */ \
    u8 unk1FC[0x200 - 0x1FC]; \
    u8 unk200[4];       /* 0x200 */ \
    u8 unk204[0xE];     /* 0x204: the motion's state */ \
    u16 unk212;         /* 0x212: the motion's id */ \
    u8 unk214[0x218 - 0x214]; \
    f32 unk218;         /* 0x218: weight of the second motion channel */ \
    u8 unk21C[0x224 - 0x21C]; \
    u8 unk224[0x241 - 0x224]; \
    u8 unk241; \
    u8 unk242[0x4E4 - 0x242]; \
    s32 unk4E4[3];      /* 0x4E4 */ \
    u8 o_unk4F0[0x514 - 0x4F0]; \
    void *o_motions[3];   /* 0x514: shared, player and own MotionSets */ \
    s16 unk520;         /* 0x520 */ \
    OBJ_FIELDS_522 \
    f32 unk528[3];      /* 0x528: (players) where the probe hit */ \
    f32 unk534[3];      /* 0x534: (players) the direction pushed against */ \
    u8 unk540;          /* 0x540: (players) the probe hit something */ \
    u8 o_unk541[3]; \
    s16 unk544;         /* 0x544: health */ \
    s16 unk546;         /* 0x546: maximum health */ \
    s16 o_unk548;         /* 0x548 */ \
    u16 unk54A;         /* 0x54A */ \
    u8 o_unk54C; \
    u8 unk54D;          /* 0x54D */ \
    u8 o_unk54E;          /* 0x54E */ \
    u8 unk54F;          /* 0x54F */ \
    u8 unk550[2]; \
    u8 unk552;          /* 0x552: the bone others look at */ \
    u8 unk553;          /* 0x553: casts a shadow */ \
    u8 unk554[0x560 - OBJ_UNK554]; \
    IkChain o_ik[7];      /* 0x560: (players) legs (0, 1), arms, ... */ \
    f32 unkAA0;         /* 0xAA0: (feet) the floor under the left foot */ \
    f32 unkAA4;         /* 0xAA4: under the right */ \
    f32 unkAA8;         /* 0xAA8 */ \
    u8 o_unkAAC[4]; \
    s32 o_unkAB0;         /* 0xAB0 */ \
    u8 o_unkAB4[4]; \
    u8 unkAB8;          /* 0xAB8 */ \
    u8 unkAB9;          /* 0xAB9 */ \
    u8 unkABA;          /* 0xABA */ \
    s8 unkABB;          /* 0xABB: (a door's) model */ \
    f32 unkABC[3];      /* 0xABC: where to stand to go through */ \
    s32 unkAC8;         /* 0xAC8: the heading for it */ \
    f32 unkACC;         /* 0xACC */ \
    s8 unkAD0;          /* 0xAD0: the door's switch */ \
    u8 o_unkAD1;          /* 0xAD1 */ \
    u8 o_unkAD2[2]; \
    u8 unkAD4;          /* 0xAD4: a reaction pending */ \
    u8 unkAD5;          /* 0xAD5: which (D_006DDA80) */ \
    u8 o_unkAD6[0xAEC - 0xAD6]; \
    u8 unkAEC[0xB1C - 0xAEC]; \
    extra \
    u8 unkB1C[0xB34 - 0xB1C]; \
    u8 unkB34;          /* 0xB34: (online) the server's answer to picking up (1 yes, 2 no) */ \
    u8 unkB35;          /* 0xB35: (online) for which request (cf. 0xDA7) */ \
    u8 o_unkB36[0xB40 - 0xB36]; \
    s8 o_unkB40;          /* 0xB40 */ \
    u8 o_unkB41[0xB48 - 0xB41]; \
    s32 unkB48;         /* 0xB48: what look mode 4 looks at: 0 the point 0xB54, 1 0xB4C */ \
    struct Character *unkB4C; /* 0xB4C: the character (its bone 2, at bone 0's height + 0xB50) */ \
    s32 o_unkB50;         /* 0xB50 */ \
    f32 unkB54[3];      /* 0xB54 */ \
    s32 unkB60;         /* 0xB60: look mode 4's frames */ \
    u8 o_unkB64[0xB90 - 0xB64]; \
    f32 unkB90;         /* 0xB90: how far tilted to the ground (0-1) */ \
    f32 unkB94;         /* 0xB94: its speed */ \
    OBJ_FIELDS_B98 \
    f32 unkBC0;         /* 0xBC0 */ \
    f32 unkBC4;         /* 0xBC4 */ \
    s16 unkBC8;         /* 0xBC8: (players) the gun's elevation: -0x2000 (down) to 0x2000 (up) */ \
    u8 o_unkBCA[4]; \
    s16 unkBCE;         /* 0xBCE: (players) the stick's heading in the world */ \
    u8 o_unkBD0;          /* 0xBD0 */ \
    u8 unkBD1;          /* 0xBD1: the head's look mode (Char_UpdateHeadLook) */ \
    s16 unkBD2;         /* 0xBD2: frames left of its turn */ \
    s16 unkBD4[2];      /* 0xBD4: the turn per frame (x, y) */ \
    s16 unkBD8[2];      /* 0xBD8: the head's angles (x, y; 0x10000 a turn) */ \
    s16 unkBDC[2];      /* 0xBDC: the same, as last set */ \
    struct Character *unkBE0; /* 0xBE0: who it looks at */ \
    u8 o_unkBE4[pad]; \
    f32 unkBF0[16];     /* 0xBF0: the head bone's matrix */ \
    s16 unkC30;         /* 0xC30: frames before it looks for someone else */ \
    u8 o_unkC32[2]; \
    f32 unkC34[3];      /* 0xC34: (going through a door) where it started */ \
    f32 unkC40[3];      /* 0xC40: the motion's root moves meanwhile */ \
    s16 unkC4C;         /* 0xC4C: the heading */ \
    u8 o_unkC4E[2]; \
    u16 unkC50;         /* 0xC50: the breathing timer */ \
    u8 unkC52;          /* 0xC52: its key */ \
    u8 unkC53;          /* 0xC53: (partners) it has a target ... */ \
    s32 unkC54;         /* 0xC54: ... this character (unk1068) */ \
    u16 unkC58;         /* 0xC58: (poison) frames to its next hurt */ \
    u16 unkC5A;         /* 0xC5A: (poison) frames left */ \
    u8 o_unkC5C[2]; \
    u16 unkC5E;         /* 0xC5E: frames before a dying player falls */ \
    u16 unkC60;         /* 0xC60: (bleeding) frames to its next hurt */ \
    u16 unkC62;         /* 0xC62: (0xBA4 & 0x1000) frames before it turns */ \
    u8 o_unkC64;          /* 0xC64 */ \
    u8 o_unkC65;          /* 0xC65: what hit it (1-4) */ \
    s16 o_unkC66;         /* 0xC66 */ \
    u8 o_unkC68[0xC74 - 0xC68]; \
    u8 unkC74;          /* 0xC74: (1) the action button asks for something */ \
    u8 unkC75;          /* 0xC75: what (1 a thing to open, 2 ...) */ \
    u8 unkC76;          /* 0xC76 */ \
    u8 o_unkC77; \
    u8 unkC78;          /* 0xC78: a pending pick-up (1) or 3 */ \
    u8 unkC79;          /* 0xC79: how it picks up an item (0-3 the height, 2 a carried one) */ \
    u8 unkC7A;          /* 0xC7A: the item it picks up */ \
    u8 o_unkC7B; \
    u8 unkC7C;          /* 0xC7C: the item in hand (0xFF: none) */ \
    u8 unkC7D;          /* 0xC7D */ \
    u8 o_unkC7E;          /* 0xC7E */ \
    u8 unkC7F;          /* 0xC7F */ \
    u8 o_unkC80[2]; \
    u8 unkC82;          /* 0xC82: the item slot in hand */ \
    u8 o_unkC83; \
    u8 unkC84[4];       /* 0xC84: extra items (item slot indices; script ops 0x38, 0x39) */ \
    u8 unkC88[0x20];    /* 0xC88: (items 400-420) */ \
    s16 unkCA8;         /* 0xCA8 */ \
    u8 o_unkCAA[0xCB0 - 0xCAA]; \
    u8 o_unkCB0;          /* 0xCB0 */ \
    u8 unkCB1[0xCB8 - 0xCB1]; \
    s32 unkCB8;         /* 0xCB8 */ \
    u8 unkCBC[0xCCC - 0xCBC]; \
    u8 color[4];        /* 0xCCC: r, g, b, a */ \
    OBJ_FIELDS_CD0 \
    u8 o_unkCDC;          /* 0xCDC */ \
    u8 unkCDD; \
    u16 unkCDE;         /* 0xCDE: frames pushed against a wall */ \
    u8 unkCE0;          /* 0xCE0: (0xFF) its motion set is another character's */ \
    u8 unkCE1;          /* 0xCE1: which set (or that character's kind) */ \
    u8 unkCE2;          /* 0xCE2: 0x80 past frame unkCE3, 0x40 ... */ \
    u8 unkCE3;          /* 0xCE3 */ \
    u8 o_unkCE4[4]; \
    u32 unkCE8;         /* 0xCE8 */ \
    s32 unkCEC;         /* 0xCEC */ \
    s32 unkCF0;         /* 0xCF0 */ \
    f32 unkCF4[3];      /* 0xCF4: the last move */ \
    OBJ_FIELDS_D00 \
    void *o_motions2[3];  /* 0xD04: (as motions) */ \
    u8 unkD10[0xD28 - 0xD10]; \
    s32 o_unkD28;         /* 0xD28 */ \
    s32 o_unkD2C;         /* 0xD2C */ \
    u8 o_unkD30[2]; \
    u8 unkD32;          /* 0xD32 */ \
    u8 o_unkD33[0xD74 - 0xD33]; \
    f32 unkD74[3];      /* 0xD74: where a push ends */ \
    f32 unkD80[3];      /* 0xD80: the push per frame */ \
    s16 unkD8C;         /* 0xD8C: the heading a push ends on */ \
    s16 unkD8E;         /* 0xD8E: the turn per frame */ \
    u16 unkD90;         /* 0xD90: the push's frames left */ \
    u16 unkD92;         /* 0xD92: what it did with items this frame (1 took, 4 combined) */ \
    f32 unkD94[3];      /* 0xD94: the start position */ \
    s16 unkDA0;         /* 0xDA0: the start heading */
