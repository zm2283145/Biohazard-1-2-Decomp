/* FILE 2 ONLY | include > enemy_type_41_doors_f2.h */
#ifndef ENEMY_TYPE_41_DOORS_F2_H
#define ENEMY_TYPE_41_DOORS_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "effect.h"
#include "enemy_brain_steps_f2.h"

/* How a character goes through a door. */
typedef struct {
    u8 unk0[3];
    u8 door;            /* 0x03 */
    f32 pos[3];         /* 0x04 */
    s32 heading;        /* 0x10 */
    f32 walkOn;         /* 0x14 */
    u32 unk18;
} WalkThroughDoor;

/* A character, as far as the door it goes through. */
typedef struct {
    u8 unk0[0xAB8];
    WalkThroughDoor walk;
} DoorUser;

extern u8 D_0071F5D3[];
extern u8 D_0071F5D4[];
extern u8 D_0071F5D5[];
extern double D_00249108;
extern u8 gFrameStep;
extern u8 D_0024B2B0;
extern u8 D_0024B2D8;
extern f32 D_0024B2BC;
extern f32 D_0024B2B8;
extern f32 D_0024B2B4;
extern f32 D_0024B2E4;
extern f32 D_0024B2E0;
extern f32 D_0024B2DC;
extern EnemyRowShort D_0071A0A4[];
extern EnemyRowByte D_0071A054[];

Obj250L *Effect_Spawn();
void Effect_UpdateStandard(Obj250L *e);
void Effect_UpdateSimple();
void func_0055FC40();
s32 Enemy_TestViewAndHeadingA();
s32 Enemy_TestViewAndHeadingB();
s32 Npc_IsInSpecialMotion();
s32 Npc_IsInSpecialMotion2();
/* match: declared here with a short result, as the original's caller saw it. */
s16 step_actor_heading_to_point();
f32 Math_SafeSqrt(f32 x);
void func_00701F10(Thing *, s32, u8, f32, f32);
void func_00708360(Thing *, s32, u8, f32, f32);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate();
void choose_scene_program_from_resource_type_and_descriptor_first_byte_candidate();
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate();
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate();
void Actor_StartDoorModelProgram();
void func_00707740();
void Enemy41_GlideToDoorB();
void clear_active_byte_zero_for_both_actor_animation_track_banks();
void activate_actor_animation_track_banks();
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 func_00707E90();
void or_primary_animation_track_flags_82();
void Enemy_ResetShapesAndDecide();
void Enemy_ForgetTargets();

void Effect_SpawnSpill(ActorF2 *o, Vec3 *at, s32 kind);
void Enemy41_StepGoToSpot(ActorF2 *o);
void Enemy41_StepGoToDoorSpot(ActorF2 *o);
void Enemy41_StepGoToSpotB(ActorF2 *o);
void Enemy41_StepGoToDoorSpotB(ActorF2 *o);
void Enemy41_StepOpenDoorB(ActorF2 *o);
void Enemy41_StepComeThroughDoorB(ActorF2 *o);

#endif
