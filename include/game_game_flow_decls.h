#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_game_flow_decls.h */
#ifndef GAME_GAME_FLOW_DECLS_H
#define GAME_GAME_FLOW_DECLS_H

#include "common.h"
#include "recordlog.h"

extern s8 gRecordDropLevel;
extern RoomEvent *D_00359AF0[][2];
extern u8 D_00360000[];
extern u8 D_00360001[];
extern char D_00751F90[];
void Records_ClearForScenario(void);
void func_0034B260(void);
void func_005BC7D0(void);
extern u8 gMsgPlayerAcks[];
void trigger_scenario_event(s32 op);
extern RecordNode D_0035D470[RECORD_POOL_SIZE];
extern u8 D_003896A4[]; /* (inside gScoreRecords) kinds of item in the scenario */
extern s8 D_00359AC0[]; /* by scenario: which lists */
extern u8 gEventFlagOwners[]; /* per item: who has it (player + 1) */
extern s8 D_00359350[]; /* per event: its level */
extern u32 D_00389698[]; /* events done */
extern s32 D_003896A0[]; /* [0]: points */
extern u16 gOptionsRoom[];
s32 is_session_offline(void);

#endif
#else
/* BOTH GAMES | include > game_game_flow_decls.h */
#ifndef GAME_GAME_FLOW_DECLS_H
#define GAME_GAME_FLOW_DECLS_H

#include "common.h"
#include "recordlog.h"

extern s8 D_0023BD2C;
extern RoomEvent *D_00359AF0[][2];
extern u8 D_00360000[];
extern u8 D_00360001[];
extern char D_00751F90[];
void Records_ClearForScenario(void);
void func_0034B260(void);
void func_005BC7D0(void);
extern u8 gMsgPlayerAcks[];
void trigger_scenario_event(s32 op);
extern RecordNode D_0035D470[RECORD_POOL_SIZE];
extern u8 D_003896A4[]; /* (inside gScoreRecords) kinds of item in the scenario */
extern s8 D_00359AC0[]; /* by scenario: which lists */
extern u8 gEventFlagOwners[]; /* per item: who has it (player + 1) */
extern s8 D_00359350[]; /* per event: its level */
extern u32 D_00389698[]; /* events done */
extern s32 D_003896A0[]; /* [0]: points */
extern u16 gOptionsRoom[];
s32 is_session_offline(void);

#endif
#endif
