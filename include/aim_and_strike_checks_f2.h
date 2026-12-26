/* FILE 2 ONLY | include > aim_and_strike_checks_f2.h */
#ifndef AIM_AND_STRIKE_CHECKS_F2_H
#define AIM_AND_STRIKE_CHECKS_F2_H

#include "common.h"
#include "options.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"

typedef struct {
    f32 from;           /* 0x00 */
    f32 to;             /* 0x04 */
    f32 from2;          /* 0x08 */
    f32 to2;            /* 0x0C */
    f32 from3;          /* 0x10 */
    f32 to3;            /* 0x14 */
} ComboTimes;

extern ComboTimes *D_007293F8[];    /* by weapon stance */
extern WeaponFlags gWeapons[];
extern s8 gRoomItems[][0x3C];     /* byte 0: whether it is there */
extern s16 gRoomItemCount[][0x1E];
extern WeaponRowKind D_006E5945[];

s32 Char_CheckZonesAndIdle();
s32 Char_StepReadyWeapon();
void Char_SaveStart();
s32 Char_CheckWalkWithWeapon();
s32 enter_character_specific_secondary_action_fourteen_to_twentyseven();
s32 Char_PickAimTarget();

s32 Char_CheckReadyWeapon(DrawObjFull *o);
s32 Char_CheckAimTurnLeft(DrawObjFull *o);
s32 Char_CheckAimTurnRight(DrawObjFull *o);
s32 Char_CheckNextStrike(DrawObjFull *o);

extern f32 D_00717600[];

s32 f2_func_00557EC0();
s16 Char_GetHeldWeaponKind(DrawObjFull *o);
s16 Player_GetStickHeading();
void *Actor_FindByNumber(u8 id);
s32 Char_TakeOutItem();
void update_local_actor_resource_pose_pitch_candidate();
s32 Item_SelectUseAction();
void func_00631CE0();
void serialize_actor_state_message_candidate();
s16 func_00346C50();
void Angle_Ease(s16 *, s16 *, s16 *, f32, f32);
s32 Char_StepReadyWeapon(DrawObjFull *o);
s32 Char_CheckWalkWithWeapon(DrawObjFull *o);

#endif
