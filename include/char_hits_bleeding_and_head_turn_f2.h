/* FILE 2 ONLY | include > char_hits_bleeding_and_head_turn_f2.h */
#ifndef CHAR_HITS_BLEEDING_AND_HEAD_TURN_F2_H
#define CHAR_HITS_BLEEDING_AND_HEAD_TURN_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "effect.h"

/* A character, as far as its bleeding and poison. */
typedef struct {
    u8 unk0[0x1E2];
    u16 room;           /* 0x1E2 */
    u8 unk1E4[0x35C];
    s16 hp;             /* 0x540 */
    u8 unk542[0x676];
    u32 status;         /* 0xBB8 */
    u32 flags;          /* 0xBBC */
    u8 unkBC0[0xA8];
    u16 poisonTick;     /* 0xC68 */
    u16 poisonTime;     /* 0xC6A */
    u8 unkC6C[4];
    u16 bleedTick;      /* 0xC70 */
} BleedingChar;

/* A bone: its matrices, its place and its angles. */
typedef struct {
    f32 unk0[16];
    Mat44 local;        /* 0x40 */
    u8 unk80[0x84];
    f32 trans[3];       /* 0x104 */
    f32 angle[3];       /* 0x110 */
} BoneAngles;

/* A model, as far as the bones of its head. */
typedef struct {
    u8 unk0[0x820];
    BoneAngles *bones[0x16];
} HeadBones;

/* A character, as far as its head's turn. */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02 */
    u8 unk3[0x31];
    HeadBones *model;          /* 0x34 */
    u8 unk38[0xB78];
    u8 character;       /* 0xBB0 */
    u8 unkBB1[0x39];
    s16 lookTime;       /* 0xBEA */
    s16 step[2];        /* 0xBEC */
    s16 look[2];        /* 0xBF0 */
    s16 set[2];         /* 0xBF4 */
    u8 unkBF8[8];
    Mat44 headMtx;      /* 0xC00 */
} HeadBoneTurner;

/* A character, as far as the hit it takes. */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02 */
    u8 unk3[0x35];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x4C];
    s16 rot[3];         /* 0x90 */
    u8 unk96[0x12];
    f32 forward[3];     /* 0xA8 */
    u8 unkB4[0x68];
    void *hitter;       /* 0x11C */
    u8 unk120[0xC];
    f32 hitDir[3];      /* 0x12C */
    s32 damage;         /* 0x138 */
    u8 unk13C;
    u8 hitWay;          /* 0x13D */
    u8 unk13E[2];
    u8 strength;        /* 0x140 */
    u8 unk141[2];
    u8 hitFlags;        /* 0x143 */
    u8 unk144[4];
    u8 hitterType;      /* 0x148 */
    u8 hitterIndex;     /* 0x149 */
    u8 hitterOwnerType; /* 0x14A */
    u8 hitterOwnerIndex;/* 0x14B */
    u8 hitTurn;         /* 0x14C */
    u8 unk14D[0x3D3];
    s16 motion;         /* 0x520 */
    u8 unk522[0x1E];
    s16 hp;             /* 0x540 */
    u8 unk542[9];
    u8 motionKind;      /* 0x54B */
    u8 unk54C[0x664];
    u8 character;       /* 0xBB0 */
} GuardingChar;

/* An angle in radians as a turn of 0x10000, rounded. */
#define BONE_ANGLE(rad) ((s32)(65536.0f * (rad) / kTwoPi + 0.5f))

extern f32 kTwoPi;
extern u8 gOptionsHalfRate[];
extern u16 gOptionsScenario[];
extern u8 D_491366[];
extern f32 D_00239CB0;
extern u8 gGameDifficulty[];
extern u8 gGamePlayerNo[];
extern s8 D_0048BF88[];
extern s32 D_4912B8[];
extern u8 gGameTimeS[];
extern u8 D_0048BF93[];
extern u8 gRoomVariant[];
extern WorldState D_0048AC10;
extern u8 D_0073C110[][4];
extern u16 D_0073A710[][4][8];
extern u16 D_0073B410[][4][8];
extern Vec3 gGuardAheadDir;

u16 random_number(s32 n);
s32 is_session_submode_1_or_2();
void f2_func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void restore_actor_by_mode();
s32 is_locally_controlled_actor();
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate();
void *Char_Get(u8 type, u8 n);
s32 func_00633B30();
void request_authority_actor_controller_vibration_pattern_from_selector_or_resource_candidate();
void set_actor_ba0_state_bit_and_initialize_mode_two_random_counters_candidate();
void flCalcTransSISub(FlBone *b, f32 *parent, f32 sx, f32 sy, f32 sz);
void show_virus_meter();
s32 test_first_room_owner_by_session_mode();
s32 Char_ChangeVirusGauge(DrawObjFull *o, s32 amount, s8 mode);

void Char_GuardBlockFrontHit(GuardingChar *o);
void Char_TakeHitByKind(ActorF2 *o, u8 kind);
void Char_UpdateBleedPoison(BleedingChar *o);
void Char_TurnHead(HeadBoneTurner *o, s16 *ang);
s32 classify_actor_action_A2(ActorF2 *o, u8 *req);

#endif
