/* BOTH GAMES | include > game_enemies_thanatos_decls.h */
#ifndef GAME_ENEMIES_THANATOS_DECLS_H
#define GAME_ENEMIES_THANATOS_DECLS_H

#include "common.h"
#include "game_enemies_thanatos_file_types.h"
#include "thing.h"

extern s16 D_0023B2F0[4];
extern u8 D_0023BFE0;
extern f32 D_0023BFE4;
extern f32 D_0023BFE8;
extern f32 D_0023BFEC;
extern u8 D_0023BFF8;
extern s16 D_00707EBE[];

extern void (*jtbl_00707B20[])(Thing *);
extern u8 D_0023B2E8[8];
extern u8 D_0023B2D8[8];
extern u8 D_0023B2E0[8];
extern s16 gSharedLoopCounter;          /* (a shared loop counter) */
extern u8 D_00707B88[][5];      /* per variation: each layer's motion bank */
extern s8 D_0023BFFC;
s32 Thanatos_CompareFloorWithDoor(Thing *t);
s32 Thanatos_ShouldLeaveForTarget(Thing *t);
extern void (*D_00707B10[])(Thing *t);
extern void (*D_0023B288[2])(Thing *);
void Thanatos_PickSpottedAction(Thing *t);
extern void (*D_0023B298[2])(Thing *t);
extern void (*D_0023B2A0[2])(Thing *t);
extern void (*jtbl_00707B38[])(Thing *t);
extern void (*jtbl_00707AE0[])(Thing *t);
extern s16 D_0023B2F8[4];
extern s16 D_0070950A[];
extern void (*D_00707AB0[])(Thing *t);
s16 count_frames_in_same_cell(Thing *t);
void Thanatos_CountTargetApartFrames(Thing *t, u8 slot);
void send_once_actor_event_from_four_scenario_tables_candidate(Thing *t, s32 a);
void func_006C4B00(Thing *t);
void Thanatos_TurnHeadToTarget(Thing *t, u8 mode);
void Thanatos_Hide(Thing *t);
void Thanatos_UpdateScripted();
extern void *D_00707D70[];
extern void *D_0023B318[];
extern Vec4f **D_006F4D2C[];
void Thanatos_PickCalmAction(Thing *t);
s32 Thanatos_WaitIfNotRoomOwner(Thing *t);
void EnemySet_MoveThroughLinkAndTell(Thing *t, void *b, s32 c, s16 d);
extern u8 D_00707BA0[][4];
extern u8 D_00707BE0[][4];
extern u8 D_00707BE3[];
extern u8 D_00707C20[][4];
extern u8 D_00707C23[];
s8 Thanatos_FindPlayerBehind(Thing *t);
extern void (*D_0023B290[2])(Thing *);
extern void (*D_00707AF8[])(Thing *);
extern s8 D_0023B2EE[8];
extern s8 D_0023B310[8];
s32 test_actor_6f18a0_target_class_is_one(Thing *t);
extern s16 D_00707EE8[];
void *Effect_SpawnWithCounter(s32 id, void *m, f32 *ofs, s32 counter);
extern u16 D_00707B48[];
extern u16 D_00707B58[];
extern s16 D_00707EA6[];

extern ThanatosMotionRow D_00707E90[];
extern ThanatosMotionRow D_00709500[];

#endif
