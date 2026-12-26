/* BOTH GAMES | include > shots_and_room_part_tasks_decls.h */
#ifndef SHOTS_AND_ROOM_PART_TASKS_DECLS_H
#define SHOTS_AND_ROOM_PART_TASKS_DECLS_H

#include "common.h"
#include "motion_ref.h"
#include "shot.h"

s32 Zone_FindEnemyTargetPose(u8 id, DrawObjFull *o, f32 *pos, s32 *angle);
extern MotRef D_006F2780[]; /* the motions */
extern u16 D_006F26D0[]; /* ids 0x1nnn: one motion each */
extern u16 D_006F2250[][4]; /* ids 0x3nnn: four (by condition) each */
extern f32 D_0023A8E0;
void Char_OrMotionTrackEvents(DrawObjFull *o, s8 packed);
void PoseWork_TickThrownArc(Shot *s);
void func_005539F0(Shot *s);
extern u32 D_0048AC14[]; /* flags 0x20 and up of gWorldState */
extern u8 D_0023A820;
extern u8 D_0023A821;
extern u8 D_006D5CC0[][4];
extern u16 D_0048BE02[];
extern u8 D_00709CB0[];
void RoomPart_TurnXOnSignal();
void RoomPart_SlideZWithAcks();
void RoomCamera_ReleaseForced(void);
extern u8 D_006D7E00[];

#ifdef VERSION_F2
/* Each item's shot: its kind, a value for the shot's 0x30 and its sound (File 1's table has five bytes an
   entry, in effect_and_shot_tasks_f1_decls.h). */
extern s8 D_006D56A0[][4];
extern s8 D_006D56A1[][4];
extern s8 D_006D56A2[][4];
#endif

#endif
