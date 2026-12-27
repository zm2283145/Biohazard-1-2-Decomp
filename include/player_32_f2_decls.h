/* BOTH GAMES | include > player_32_f2_decls.h */
#ifndef PLAYER_32_F2_DECLS_H
#define PLAYER_32_F2_DECLS_H

#include "common.h"
#include "item.h"
#include "job.h"

extern u8 gEnemyPool[][0xDB0]; /* the room's things, as large as File 2 has them */
extern u8 gClaimHolders[0x10];
extern u8 gClaimTimes[0x10];
extern u8 D_0048AE50[0x10];
extern u8 gClaimCounts[0x10];
void build_up_alignment_quaternion_for_one_or_two_modes_candidate(f32 *q, f32 *v, s8 mode);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start,
f32 blend);
void Char_StartMotionIfNew(DrawObjFull *o, s32 id, f32 blend);
s32 get_first_room_owner(s32 room);
extern f32 D_24928C;
void Scissortail_SetAction();
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
ItemInfo *ItemSlot_GetInfo(u8 i);
void func_006F4DE0(Thing *t);
void func_006F4E50(Thing *t);
void Enemy_StartDiveAtTarget();
void Enemy_CheckDiveEnd();
void Enemy_PickNextIdleStep(Thing *t);
void Enemy_InitStepTimer(Thing *t);
extern u8 D_00491192[];
void Job_Clear(Job *t);
void Enemy_PickRoutePoint(void *out, s32 node, s32 scen);
void EnemySet_MoveThroughLinkAndTell(Thing *t, void *b, s32 c, s16 d);
extern f32 D_00239D80;
extern f32 D_2492C8;
extern f32 D_00239D7C;
s32 get_first_room_owner(s32);
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void select_actor_target_response_then_adjust_approach_turn_and_restore_phase(Thing *a);
typedef struct WeaponRow {
    u32 flags;
    u8 pad4[0x40];
} WeaponRow;
extern WeaponRow gWeapons[];

extern ThingVec4 D_007202E0; /* f2_func_0065B660's first colour */
extern ThingVec4 D_007202F0; /* and its second, copied whole */
extern f32 D_249148;         /* 0.9 */
extern Material gMaterials[];

#endif
