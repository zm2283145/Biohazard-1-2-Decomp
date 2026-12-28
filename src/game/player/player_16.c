/* BOTH GAMES | game > player > player_16.c */
/* The characters' models: D_0070E4D0's slots say which kind (and detail) each slot has. */

#define D_0023AE88_IS_ARRAY
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "gamedecl.h"
#include "thing.h"
#include "hit_shapes.h"

typedef struct {
    f32 v[3];
} Vec3w;

#ifdef VERSION_F2
extern f32 D_00728450[];            /* File 2: the health scale by difficulty */
s32 get_session_mode_byte(void);
/* File 2's twins of these two keep their address names */
#define initialize_custom_actor func_0063D860
#endif

/* A character's setup: model, parts, motions and the per-character tables; when the characters
   are set up already only the start position (unless Options.unk18). */
typedef struct {
    u8 unk0[0x10];
    u32 hidden;         /* 0x10: parts the NPC model doesn't draw */
} NpcModelInfo;

typedef struct {
    u8 unk0[0xA];
    s16 unkA;           /* 0x0A */
    u8 unkC;
    u8 unkD;            /* 0x0D */
    u8 unkE[0x2E - 0xE];
    u8 unk2E;           /* 0x2E */
    u8 unk2F[0x10C - 0x2F];
} SavedChar;
extern Slot1468 gCharacterModelSlots[];
#ifdef VERSION_F2
extern u8 gCharacterMotionSets[][0x1F48];
#else
extern u8 gCharacterMotionSets[][0x1F44];
#endif
extern f32 D_00712280[];
extern NpcModelInfo gNpcModelTable[];
extern s8 D_0023AE78[];
extern u8 D_0023AE80[];
extern f32 D_006E6D10[];
extern SavedChar D_002FC4D0[];

/* The condition from the health percentage (D_006E6EE0: the two thresholds) and the status. */
extern f32 D_006E6EE0[];
void initialize_or_restore_actor_slot_models(DrawObjFull *obj, u8 kind);
void reset_single_actor_ai_session_state_candidate(DrawObjFull *obj);
void Player_Step(DrawObjFull *obj);
void func_00341EB0(DrawObjFull *obj);
void initialize_custom_actor(DrawObjFull *obj);
s16 Char_GetHeldWeaponKind(DrawObjFull *obj);
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *obj);
void func_005A5FC0(DrawObjFull *obj);

#ifdef VERSION_F2
extern char D_0071AA10[];
extern u8 D_0071AAB0[];
#endif

#ifndef VERSION_F2
u32 D_006D6850[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D68C0[4] = {
    (u32)D_006D6850, (u32)D_006D6850, (u32)D_006D6850, (u32)D_006D6850,
};

u32 D_006D68D0[16] = {
    0x001E0001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6910[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6980[4] = {
    (u32)D_006D6910, (u32)D_006D6910, (u32)D_006D6910, (u32)D_006D6910,
};

u32 D_006D6990[16] = {
    0x000F0001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D69D0[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6A40[4] = {
    (u32)D_006D69D0, (u32)D_006D69D0, (u32)D_006D69D0, (u32)D_006D69D0,
};

u32 D_006D6A50[16] = {
    0x000F0001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6A90[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6B00[4] = {
    (u32)D_006D6A90, (u32)D_006D6A90, (u32)D_006D6A90, (u32)D_006D6A90,
};

u32 D_006D6B10[16] = {
    0x00140001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6B50[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6BC0[4] = {
    (u32)D_006D6B50, (u32)D_006D6B50, (u32)D_006D6B50, (u32)D_006D6B50,
};

u32 D_006D6BD0[16] = {
    0x000A0001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6C10[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6C80[4] = {
    (u32)D_006D6C10, (u32)D_006D6C10, (u32)D_006D6C10, (u32)D_006D6C10,
};

u32 D_006D6C90[16] = {
    0x00140001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8650[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D86C0[4] = {
    (u32)D_006D8650, (u32)D_006D8650, (u32)D_006D8650, (u32)D_006D8650,
};

u32 D_006D86D0[8] = {
    0x00000000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D86F0[8] = {
    0x00000000U, 0x41200000U, 0x41A00000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8710[8] = {
    0x00000000U, 0x41200000U, 0xC1A00000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8730[8] = {
    0x00000000U, 0x41200000U, 0x41C80000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8750[8] = {
    0x00000000U, 0x41200000U, 0x42340000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8770[8] = {
    0x00000000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8790[8] = {
    0x00000000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D87B0[8] = {
    0x41200000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D87D0[8] = {
    0x00000000U, 0x41200000U, 0xC1A00000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D87F0[12] = {
    (u32)D_006D86D0, (u32)D_006D86F0, (u32)D_006D8710, (u32)D_006D8730, (u32)D_006D8750, (u32)D_006D8770,
    (u32)D_006D8790, (u32)D_006D87B0, (u32)D_006D87D0, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8820[16] = {
    0x00140001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8860[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D88D0[4] = {
    (u32)D_006D8860, (u32)D_006D8860, (u32)D_006D8860, (u32)D_006D8860,
};

u32 D_006D88E0[8] = {
    0x00000000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8900[8] = {
    0x00000000U, 0x41200000U, 0x41A00000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8920[8] = {
    0x00000000U, 0x41200000U, 0xC1A00000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8940[8] = {
    0x00000000U, 0x41200000U, 0x41C80000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8960[8] = {
    0x00000000U, 0x41200000U, 0x42340000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8980[8] = {
    0x00000000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D89A0[8] = {
    0x00000000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D89C0[8] = {
    0x41200000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D89E0[8] = {
    0x00000000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8A00[12] = {
    (u32)D_006D88E0, (u32)D_006D8900, (u32)D_006D8920, (u32)D_006D8940, (u32)D_006D8960, (u32)D_006D8980,
    (u32)D_006D89A0, (u32)D_006D89C0, (u32)D_006D89E0, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8A30[16] = {
    0x000F0001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};
#endif

s16 D_006E6ED0[8] = {
    2300, 3000, 1800, 2100, 2200, 2000, 1300, 1500,
};

f32 D_006E6EE0[4] = {
    50.0f, 25.0f, 0.0f, 0.0f,
};

#ifdef VERSION_F2
u32 D_006D68D0[16] = {
    0x001E0001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6990[16] = {
    0x000F0001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6A50[16] = {
    0x000F0001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6B10[16] = {
    0x00140001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6BD0[16] = {
    0x000A0001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D6C90[16] = {
    0x00140001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8820[16] = {
    0x00140001U, 0x0906FF15U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_006D8A30[64] = {
    1, 0, 15, 0, 21, -1, 6, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
#endif

u8 *D_006E7C30[8] = {
    (u8 *)D_006D8820, (u8 *)D_006D68D0, (u8 *)D_006D6990, (u8 *)D_006D6A50, (u8 *)D_006D6B10, (u8 *)D_006D8A30,
    (u8 *)D_006D6BD0, (u8 *)D_006D6C90,
};

#ifdef VERSION_F2
u32 D_0071A880[8] = {
    0x00000000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0071A8A0[8] = {
    0x00000000U, 0x41200000U, 0x41A00000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0071A8C0[8] = {
    0x00000000U, 0x41200000U, 0xC1A00000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0071A8E0[32] = {
    0, 0, 0, 0, 0, 0, 32, 65, 0, 0, 32, -63, 0, 0, 72, 66, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

char D_0071A900[32] = {
    0, 0, 0, 0, 0, 0, 32, 65, 0, 0, 52, 66, 0, 0, 72, 66, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

u32 D_0071A920[8] = {
    0x00000000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0071A940[32] = {
    0, 0, 0, 0, 0, 0, 32, 65, 0, 0, 0, 0, 0, 0, 72, 66, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

u32 D_0071A960[8] = {
    0x41200000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0071A980[8] = {
    0x00000000U, 0x41200000U, 0xC1A00000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

void *D_006D87F0[9] = {
    D_0071A880, D_0071A8A0, D_0071A8C0, D_0071A8E0, D_0071A900, D_0071A920, D_0071A940, D_0071A960, D_0071A980,
};

u32 D_0071AA90[8] = {
    0x00000000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0071AAD0[8] = {
    0x00000000U, 0x41200000U, 0xC1A00000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0071AAF0[32] = {
    0, 0, 0, 0, 0, 0, 32, 65, 0, 0, -56, 65, 0, 0, 72, 66, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

u32 D_0071AB10[8] = {
    0x00000000U, 0x41200000U, 0x42340000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0071AB30[8] = {
    0x00000000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0071AB50[32] = {
    0, 0, 0, 0, 0, 0, 32, 65, 0, 0, 0, 0, 0, 0, 72, 66, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

u32 D_0071AB70[8] = {
    0x41200000U, 0x41200000U, 0x00000000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

char D_0071AB90[32] = {
    0, 0, 0, 0, 0, 0, 32, 65, 0, 0, 0, 0, 0, 0, 72, 66, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

u32 D_006D8A00[12] = {
    (u32)D_0071AA90, (u32)D_0071AAB0, (u32)D_0071AAD0, (u32)D_0071AAF0, (u32)D_0071AB10, (u32)D_0071AB30,
    (u32)D_0071AB50, (u32)D_0071AB70, (u32)D_0071AB90, 0x00000000U, 0x00000000U, 0x00000000U,
};
#endif

f32 **D_006E7C50[8] = {
    (f32 **)D_006D87F0, (f32 **)D_006D87F0, (f32 **)D_006D87F0, (f32 **)D_006D87F0, (f32 **)D_006D87F0,
    (f32 **)D_006D8A00, (f32 **)D_006D8A00, (f32 **)D_006D8A00,
};

#ifdef VERSION_F2
u32 D_00718910[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00718980[4] = {
    (u32)D_00718910, (u32)D_00718910, (u32)D_00718910, (u32)D_00718910,
};

u32 D_007189D0[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00718A40[4] = {
    (u32)D_007189D0, (u32)D_007189D0, (u32)D_007189D0, (u32)D_007189D0,
};

u32 D_00718B50[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00718BC0[4] = {
    (u32)D_00718B50, (u32)D_00718B50, (u32)D_00718B50, (u32)D_00718B50,
};

u32 D_00718C10[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00718C80[4] = {
    (u32)D_00718C10, (u32)D_00718C10, (u32)D_00718C10, (u32)D_00718C10,
};

u32 D_00718CD0[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00718D40[4] = {
    (u32)D_00718CD0, (u32)D_00718CD0, (u32)D_00718CD0, (u32)D_00718CD0,
};

u32 D_0071A800[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

void *D_0071A870[4] = {
    D_0071A800, D_0071A800, D_0071A800, D_0071A800,
};

void *D_0071AA80[4] = {
    D_0071AA10, D_0071AA10, D_0071AA10, D_0071AA10,
};

u32 D_00718A90[28] = {
    0x00000000U, 0xC0A00000U, 0x00000000U, 0x41C80000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42000000U, 0x0000000BU, 0x00000000U, 0xC1A00000U, 0x00000000U, 0x42000000U, 0x00000003U, 0x00000000U,
    0xC2900000U, 0x00000000U, 0x42180000U, 0x00000003U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 f2_D_00718B00[4] = {
    (u32)D_00718A90, (u32)D_00718A90, (u32)D_00718A90, (u32)D_00718A90,
};

s32 *D_006E7C70[8] = {
    (s32 *)D_0071A870, (s32 *)D_00718980, (s32 *)D_00718A40, (s32 *)f2_D_00718B00, (s32 *)D_00718BC0,
    (s32 *)D_0071AA80, (s32 *)D_00718C80, (s32 *)D_00718D40,
};

f32 gCharacterScales[8][3] = {
    { 1.05f, 1.05f, 1.05f },
    { 1.1f, 1.1f, 1.1f },
    { 1.01f, 1.01f, 1.01f },
    { 1.02f, 1.02f, 1.02f },
    { 1.06f, 1.06f, 1.06f },
    { 1.02f, 1.02f, 1.02f },
    { 0.95f, 0.95f, 0.95f },
    { 1.01f, 1.01f, 1.01f },
};

f32 D_006E6D10[8] = {
    0.0f, -5.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f,
};
#else
s32 *D_006E7C70[8] = {
    (s32 *)D_006D86C0, (s32 *)D_006D68C0, (s32 *)D_006D6980, (s32 *)D_006D6A40, (s32 *)D_006D6B00, (s32 *)D_006D88D0,
    (s32 *)D_006D6BC0, (s32 *)D_006D6C80,
};
#endif

#ifdef VERSION_F2
char D_0071AA10[100] = {
    0, 0, 0, 0, 0, 0, -96, -64, 0, 0, 0, 0, 0, 0, -56, 65, 21, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    66, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, -96, -63, 0, 0, 0, 0, 0, 0, 0, 66, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, -112, -62, 0,
    0, 0, 0, 0, 0, 24, 66, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -128, -65, 0, 0, 0, 0,
};

u8 D_0071AAB0[20] = {
    0, 0, 0, 0, 0, 0, 0x20, 0x41, 0, 0, 0xA0, 0x41, 0, 0, 0x48, 0x42, 8, 0, 0, 0,
};
#endif

#ifndef VERSION_F2
f32 gCharacterScales[8][3] = {
    { 1.05f, 1.05f, 1.05f },
    { 1.1f, 1.1f, 1.1f },
    { 1.01f, 1.01f, 1.01f },
    { 1.02f, 1.02f, 1.02f },
    { 1.06f, 1.06f, 1.06f },
    { 1.02f, 1.02f, 1.02f },
    { 0.95f, 0.95f, 0.95f },
    { 1.01f, 1.01f, 1.01f },
};

f32 D_006E6D10[8] = {
    0.0f, -5.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f,
};
#endif

/* Resets an active actor's progress and temporary modifiers from its category table and, offline, its AI state.
   File 1 only. */
void reset_active_actor_progression_and_temporary_modifiers_from_runtime_category_table_candidate(DrawObjFull *obj) {
    if (obj->active != 0) {
        obj->unkD2C = -1;
        obj->unkD28 = -1;
        obj->critChance = D_00712280[obj->character];
        obj->virus = 0;
        obj->virusHold1 = 0;
        obj->virusHold2 = 0;
        if (is_session_offline() == 1) {
            reset_single_actor_ai_session_state_candidate(obj);
        }
    }
}

/* Sets up actor obj as a character of the given type: its slot's model and parts, health, size, speeds and motions.
   Once the room's actors are set up, only its saved start position is restored.
   match: the head's part mask loop counts unsigned, and three-float and four-float groups are copied as blocks.
   Both games. */
void initialize_or_restore_actor_slot_models(DrawObjFull *obj, u8 kind) {
    u8 slot = obj->kind;
    f32 *p;
    u32 i;
    u32 k;

    if (gGame.unk2B == 0 || gGame.unk28 != 0) {
        obj->active = 1;
        obj->kind = slot;
        obj->index = slot;
        obj->character = kind;
        obj->type = 0;
        obj->update = Player_Step;
        obj->draw = (void (*)(DrawObjFull *))func_00341EB0;
        obj->model = (ObjModel *)&gCharacterModelSlots[obj->kind];
        obj->unk30 = obj->character;
        for (i = 0; i < ((Slot1468 *)obj->model)->nparts; i++) {
            obj->unkF4[i] = 1;
        }
        if (obj->form != 1) {
            obj->unkF4[1] = 0;
            if (obj->npcModel != 0) {
                for (k = 0; k < 32; k++) {
                    if ((1 << k) & gNpcModelTable[obj->npcModel - 1].hidden) {
                        obj->unkF4[k] = 0;
                    }
                }
            }
        }
        if (obj->npcModel != 0) {
            initialize_custom_actor(obj);
        } else {
            obj->motionGroup = D_0023AE78[obj->character];
#ifdef VERSION_F2 /* File 2 has no unkB9A, and its difficulty scales the health */
            obj->maxHp = D_006E6ED0[obj->character];
            if (get_session_mode_byte() == 1) {
                obj->maxHp = obj->maxHp * D_00728450[D_002F88D0[1] & 3];
            }
            obj->hp = obj->maxHp;
#else
            obj->unkB9A = D_0023AE80[obj->character];
            obj->hp = D_006E6ED0[obj->character];
            obj->maxHp = D_006E6ED0[obj->character];
#endif
            *(Vec3w *)obj->scale = *(Vec3w *)gCharacterScales[obj->character];
            obj->gravity = D_006E6D10[obj->character];
            obj->damageScale = 1.0f;
            obj->walkScale = 1.0f;
        }
        if (D_002F88D0[0] != 0) {
            obj->hp = D_002FC4D0[obj->kind].unkA;
            obj->condition = D_002FC4D0[obj->kind].unkD;
            obj->handItem = D_002FC4D0[obj->kind].unk2E;
            obj->weaponKind = Char_GetHeldWeaponKind(obj);
        }
#ifdef VERSION_F2
        obj->unk550[1] = 0xB;
        obj->lookBone = 0x15;
#endif
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(obj);
        obj->prevCondition = obj->condition;
        obj->unkA8 = 0;
        obj->unkAC = 0;
        obj->unkB0 = 0;
        obj->motions[0] = D_004BBA40;
        obj->motions[1] = (u8)obj->motionGroup != 0 ? D_004B7BA0 : D_004B9AF0;
        obj->motions[2] = gCharacterMotionSets[obj->character];
        obj->motions2[0] = D_004BBA40;
        obj->motions2[1] = (u8)obj->motionGroup != 0 ? D_004B7BA0 : D_004B9AF0;
        obj->motions2[2] = gCharacterMotionSets[obj->character];
        obj->layerCount = 5;
        obj->pushLocal[2] = 0;
        obj->pushLocal[1] = 0;
        obj->pushLocal[0] = 0;
        obj->pushWorld[2] = 0;
        obj->pushWorld[1] = 0;
        obj->pushWorld[0] = 0;
        obj->moveScale = 1.0f;
        obj->unk1A8 = (s32)D_006E7C30[obj->character];
        p = *D_006E7C50[obj->character];
        *(Vec4f *)obj->unk1AC = *(Vec4f *)p;
        *(Vec4f *)obj->unk1BC = *(Vec4f *)obj->unk1AC;
        obj->unkCB8 = (s32)*D_006E7C50[obj->character];
        obj->unkAB0 = D_0023AE88[0];
        obj->unk1D8 = *D_006E7C70[obj->character];
        obj->unk1DC = obj->unkAEC;
        obj->pushTime = 0;
#ifdef VERSION_F2
        obj->pushStep[0] = 0.0f;
        obj->pushStep[1] = 0.0f;
        obj->pushStep[2] = 0.0f;
        obj->pushTurn = 0;
#endif
        func_005A5FC0(obj);
        obj->weight = get_actor_weight(obj);
    } else if (gOptions.unk18 == 0) {
        func_005A5FC0(obj);
        if (obj->startPos[0] != 0.0f || obj->startPos[1] != 0.0f || obj->startPos[2] != 0.0f
                || obj->startHeading != 0) {
            *(Vec3w *)obj->pos = *(Vec3w *)obj->startPos;
            obj->unk92 = obj->startHeading;
        }
#ifdef VERSION_F2
        obj->pushTime = 0;
        obj->pushStep[0] = 0.0f;
        obj->pushStep[1] = 0.0f;
        obj->pushStep[2] = 0.0f;
        obj->pushTurn = 0;
#endif
    }
    obj->flags |= 2;
    obj->flags &= ~0xC000;
    obj->fadeStep = 0;
    obj->fadeTime = 0;
    obj->fadeColor = -1;
}

/* Sets the actor's health class (0 to 3) from its flags and its health percentage; returns 0.
   Both games. */
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate(DrawObjFull *obj) {
    u8 i;
    f32 r;

    if (obj->type > 1) {
        return 0;
    }
    if (obj->status & 8) {
        obj->condition = 3;
        return 0;
    }
    if (obj->status & 2) {
        obj->condition = 2;
        return 0;
    }
    r = 100.0f * obj->hp / obj->maxHp;
    for (i = 0; i < 2; i++) {
        if (!(r < D_006E6EE0[i])) {
            obj->condition = i;
            return 0;
        }
    }
    obj->condition = 2;
    return 0;
}
