/* FILE 2 ONLY | include > climb_and_push_steps_f2.h */
#ifndef CLIMB_AND_PUSH_STEPS_F2_H
#define CLIMB_AND_PUSH_STEPS_F2_H

#include "char_step_helpers_f2.h"
#include "row_views_f2.h"

extern MotRef D_0071DF10[];
extern MotRef D_0071DF18[];
extern MotRef D_0071DF20[];
extern MotRef D_0071DF28[];
extern MotRef D_0071DF30[];
extern MotRef D_0071DEB0[];
extern MotRef D_0071DF40[];
extern MotRef D_0071DF48[];
extern DrawObjFull gPlayers[];
extern RoomObjRec gRoomObjects[];
extern u32 D_0023BE14;
extern f32 D_00729410[];
extern const char D_00752B48[];
extern const char D_00752B58[];
extern const char D_00752EB0[];
extern const char D_00752EE0[];
extern const char D_00752F10[];
extern MotRef D_0071DCF8[];
extern s16 D_006E77E0[];
extern f32 D_006E76F0[][4][6];

void Grid_AddStander();
void func_0068AA90();
s32 is_session_submode_1_or_2();
s32 is_session_up();
s32 Char_IsAheadClear();
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *, u8, f32, f32);
f32 func_0068B270();
void func_0068BF70();
s32 printf(const char *fmt, ...);
void Char_ClearStart();
void Grid_StartPush();
void Grid_ReleasePusher();
void Grid_MarkFlag80(u8);
s32 is_locally_controlled_actor();
s32 refresh_actor_b9b_class_from_flags_and_percentage_candidate();
s16 func_00346C50();
f32 flAbs(f32);

void Char_StepClimbOnto(DrawObjFull *o);
void Char_StepClimbDown(DrawObjFull *o);
void Char_StepClimbOntoRoomModel(DrawObjFull *o);
void Char_StepPushRoomModel(DrawObjFull *o);
void Char_StepLeaveLadder(DrawObjFull *o);
void Char_StepLieThenGetUp(DrawObjFull *o);
void Char_StepHoldMotionUntilTold(DrawObjFull *o);

#endif
