/* FILE 2 ONLY | include > enemy_head_spot_and_entry_f2.h */
#ifndef ENEMY_HEAD_SPOT_AND_ENTRY_F2_H
#define ENEMY_HEAD_SPOT_AND_ENTRY_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "actord.h"
#include "row_views_f2.h"
#include "effect.h"

/* A model, as far as its neck and head. */
typedef struct {
    u8 unk0[0x84C];
    Mat44 *neck;        /* 0x84C */
    u8 unk850[0x20];
    Mat44 *head;        /* 0x870 */
} NeckModel;

/* The caterpillar or its target, as far as the head. */
typedef struct LookingActor {
    u8 unk0[0x24];
    struct LookingActor *target;/* 0x24 */
    u8 unk28[0xC];
    NeckModel *model;   /* 0x34 */
    u8 unk38[0x58];
    s16 rot[3];         /* 0x90 */
    u8 unk96[0x15C];
    u16 motion;         /* 0x1F2 */
    u8 unk1F4[0xAFC];
    s16 look[3];        /* 0xCF0 */
} LookingActor;

/* A row of a motion table, as far as the motion. */
typedef struct {
    u8 unk0[4];
    s16 motion;
} MotionOfRow;

/* Enemy type 32, as far as the way it goes. */
typedef struct {
    u8 unk0[8];
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    s16 timer1;         /* 0x0E */
    u8 unk10[0x28];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x4C];
    s16 rot[3];         /* 0x90 */
    u8 unk96[0xB23];
    u8 speed;           /* 0xBB9 */
    u8 unkBBA[0x1E];
    f32 near;           /* 0xBD8 */
    u8 unkBDC[0x79];
    u8 side;            /* 0xC55 */
    u8 unkC56[0xC2];
    Vec3 goal;          /* 0xD18 */
} Walker32;

extern u8 gFrameStep;
extern u16 gOptionsScenario[];
extern u32 gEventFlags[];
extern SpeedRow gEnemySpeeds[];
extern EnemyRowByte D_0071A054[];
extern Vec3 D_0071C4B0[];    /* the two spots */
extern LookingActor *D_0024B1F4;
extern s16 D_0024B200;
extern u16 D_0073C910[];    /* the rows of the motions in which it looks straight ahead; 0xFFFF ends them */
extern MotionOfRow D_0073C520[];

f32 Enemy32_SteerAlongNav();
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410();
void PlayerFlag_Put(u32 n, s32 on, u8 player);
void Enemy_ForgetTargets();
void Actor_ChangeMotionSlow(ActorD *a, s32 motion, f32 start);
void Enemy32_ChooseNextAction();
s16 func_00346C50(const f32 *a, const f32 *b);
void Actor_SetAction();
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
s32 Caterpillar_CanGoForPlayer();
void apply_three_signed_angles_to_selected_model_node_matrix40(Actor *o, u8 node, s16 *ang);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate(s32 id);
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate(u8 a, s32 b, DrawObjFull *player);
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate();
s32 Thanatos_PlaceAtRoomEntry();

void Caterpillar_TurnHeadToTarget(LookingActor *o, u8 fixed);
void Enemy32_StepGoToOpenSpot(Walker32 *o);
void Thanatos_StepDoorBreakthrough();

#endif
