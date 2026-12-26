#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_game_flow_messages_decls.h */
#ifndef GAME_GAME_FLOW_MESSAGES_DECLS_H
#define GAME_GAME_FLOW_MESSAGES_DECLS_H

#include "common.h"
#include "message.h"
#include "message_cue.h"
#include "effect.h"

void Msg_AttachActor(MsgThing *t, s32 to, MsgThingMove *m, s32 n);
s32 Msg_LoadEventFile(void);
extern MsgMove *D_003613B0[][2];
extern MsgThingMove *D_00360AE0[16][7];
extern MsgLightMove *D_003612A0[][2];
extern MsgCut *D_0023BE8C;
void Msg_ApplyActorCommand(CueActor *id, CueCommand *m);
void Room_StartEffectSet(s32 n);
Obj250L *Effect_StartFromTable();
void RoomCamera_ClearOverrides(void);
void CutWork_Clear(void);
void func_0064A670(void);
void Msg_PlaceCast(void);
void load_room_lighting(void);
void Char_LoadFaceMotion(DrawObjFull *o, u16 a, u16 b, u16 c);
void load_effect_texture_list_2(void);
void load_file_list_screen_model(void);
void init_sixteen_model_work_records(DrawObjFull *o);
void release_asset_key_range_from_pair_table(s32 a);
void release_all_char_motion_families(void);
s32 Movie_IsRunning(void);
void Movie_Destroy(void);
void Msg_ShowNext(); /* (s16, unused: one call passes nothing) */
void Movie_PlayMessageMovies(void);
void Movie_StopPlayback(void);

#endif
#else
/* BOTH GAMES | include > game_game_flow_messages_decls.h */
#ifndef GAME_GAME_FLOW_MESSAGES_DECLS_H
#define GAME_GAME_FLOW_MESSAGES_DECLS_H

#include "common.h"
#include "message.h"
#include "message_cue.h"

void Msg_AttachActor(MsgThing *t, s32 to, MsgThingMove *m, s32 n);
s32 Msg_LoadEventFile(void);
extern MsgMove *D_003613B0[][2];
extern MsgThingMove *D_00360AE0[16][7];
extern MsgLightMove *D_003612A0[][2];
extern MsgCut *D_0023BE8C;
void Msg_ApplyActorCommand(CueActor *id, CueCommand *m);
void func_005479C0(s32 n);
void instantiate_table_driven_render_effect_or_delayed_effect_spawner(s32 id, s32 on, f32 *pos, s16 *rot);
void RoomCamera_ClearOverrides(void);
void CutWork_Clear(void);
void func_0064A670(void);
void func_005BF950(void);
void load_room_lighting(void);
void Char_LoadFaceMotion(DrawObjFull *o, u16 a, u16 b, u16 c);
void load_effect_texture_list_2(void);
void load_file_list_screen_model(void);
void initialize_sixteen_category_ten_model_work_records_when_session_gate_enabled(DrawObjFull *o);
void release_asset_key_range_from_pair_table(s32 a);
void release_all_char_motion_families(void);
s32 Movie_IsRunning(void);
void Movie_Destroy(void);
void Msg_ShowNext(); /* (s16, unused: one call passes nothing) */
void Movie_PlayMessageMovies(void);
void Movie_StopPlayback(void);

#endif
#endif
