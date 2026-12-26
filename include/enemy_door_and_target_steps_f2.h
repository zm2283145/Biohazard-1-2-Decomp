/* FILE 2 ONLY | include > enemy_door_and_target_steps_f2.h */
#ifndef ENEMY_DOOR_AND_TARGET_STEPS_F2_H
#define ENEMY_DOOR_AND_TARGET_STEPS_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"
#include "clearbytes.h"

/* Where it hangs on the target, by step. */
typedef struct {
    Vec3 v[2];
} ThreePoints;

/* A model, as far as two of its bones. */
typedef struct {
    u8 unk0[0x848];
    BonePlace *a;       /* 0x848 */
    BonePlace *b;       /* 0x84C */
} TwoBones;

extern u8 gFrameStep;
extern EnemyRowByte D_0071A069[];
extern EnemyRowByte D_00760670[];
extern Vec3 D_0071F738;
extern f32 D_0024928C;
extern ThreePoints D_00720280;
extern u8 gCaterpillarRandom;
extern ActorF2 *gCaterpillarTarget;
extern void (*D_249FB4[2])();
extern u8 D_0024B2B0;
extern f32 D_0024B2B4;
extern f32 D_0024B2B8;
extern f32 D_0024B2BC;
extern u8 D_0024B2D8;
extern f32 D_0024B2DC;
extern f32 D_0024B2E0;
extern f32 D_0024B2E4;

void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
f32 flArcTan2(f32 y, f32 x);
s32 Caterpillar_TryCloseAttack();
s32 Caterpillar_FindPlayerToCatch();
s32 Caterpillar_IsRoomOwner();
s32 Enemy_GetSideInView(ActorF2 *a, ActorF2 *p, s32 mask, s32 id, f32 range);
void func_00595390(s16 a, u8 b, f32 d, s16 c, s32 mode);
void func_006C4300(Thing *, s32, u8, f32, f32);
void func_006C4410();
u16 random_number(s32 n);
void Effect_StartPairAtPoint();
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy();
void reroll_actor_step();
void func_003404F0();
void EvFlag_PutAsOurs(s32 id, s32 on);
void Enemy_ForgetTargets();
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
f32 Math_SafeSqrt(f32 x);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);
void Enemy_EnterState();
s32 f2_func_00687AD0();
void Zombie_SetWait();
void Enemy_SetEventCode();
void Thing_RotateVector();
void Zone_Trigger(f32 r, f32 *pos, DrawObjFull *o, s32 mask);
s32 classify_interaction_status_from_room_masks_and_scene_slot_state_candidate();

void Zombie_SubstepTryDoor(ActorF2 *o);
void Zombie_ChooseWanderStep(ActorF2 *o);
void Scissortail_StepComeOut(ActorF2 *o);
void select_variant_for_step();
void func_006C3940(ActorF2 *o);
void Caterpillar_StepWatchForPrey(ActorF2 *o);
s32 Enemy18_PlaceOnTarget(ActorF2 *o);
void Enemy41_GlideToDoor(ActorF2 *o, Vec3 *to);
void Enemy41_GlideToDoorB(ActorF2 *o, Vec3 *to);

#endif
