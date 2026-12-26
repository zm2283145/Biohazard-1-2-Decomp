#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > game_flow_flags_and_messages_decls.h */
#ifndef GAME_FLOW_FLAGS_AND_MESSAGES_DECLS_H
#define GAME_FLOW_FLAGS_AND_MESSAGES_DECLS_H

#include "common.h"

s32 Door_ChooseSoundCode(u8 sel, u8 slot);
void Door_EndInteractionAdapter(void *o);
void Door_SetLockedAndBindPose(u8 room, u8 bit, s32 on);
void Door_SetLockedTold(u8 row, u8 bit, s32 on);
void EvFlag_Clear(u32 n);
void EvFlag_PutAsScenario(s32 id, s32 on);
void FlagBank_Set(u32 n);
s32 FlagBank_Test(u32 n);
void FlagWord_Clear(s32 row, s32 bit, s32 col);
void FlagWord_Set(s32 row, s32 bit, s32 col);
void Map_ShowLevel(u32 n);
void Switch_PlayByFlag(u8 room, s32 chan);
void TimedText_Request(s16 text, u8 mode, s16 delay, s16 life, u8 prio);
void TimedText_ShowMode0Delayed(s32 text, s32 delay, s32 life, s32 prio);
void TimedText_ShowMode0WithPriority(s32 text, s32 life, s32 prio);
void TimedText_ShowMode2WithPriority(s32 text, s32 life, s32 prio);
void Door_ReleaseForPlayer(u8 *o);
void Net_SendFlagWord(s32 row, s32 bit, s32 on, s32 col);
void *Zone_FindDoor(u8 id);
void Overlay_EmptyStub(void);
void task_swing_door_slot();

#endif
#else
/* BOTH GAMES | include > game_flow_flags_and_messages_decls.h */
#ifndef GAME_FLOW_FLAGS_AND_MESSAGES_DECLS_H
#define GAME_FLOW_FLAGS_AND_MESSAGES_DECLS_H

#include "common.h"

s32 Door_ChooseSoundCode(u8 sel, u8 slot);
void Door_EndInteractionAdapter(void *o);
void Door_SetLockedAndBindPose(u8 room, u8 bit, s32 on);
void Door_SetLockedTold(u8 row, u8 bit, s32 on);
void EvFlag_Clear(u32 n);
void EvFlag_PutAsScenario(s32 id, s32 on);
void FlagBank_Set(u32 n);
s32 FlagBank_Test(u32 n);
void FlagWord_Clear(s32 row, s32 bit, s32 col);
void FlagWord_Set(s32 row, s32 bit, s32 col);
void Map_ShowLevel(u32 n);
void Switch_PlayByFlag(u8 room, s32 chan);
void TimedText_Request(s16 text, u8 mode, s16 delay, s16 life, u8 prio);
void TimedText_ShowMode0Delayed(s32 text, s32 delay, s32 life, s32 prio);
void TimedText_ShowMode0WithPriority(s32 text, s32 life, s32 prio);
void TimedText_ShowMode2WithPriority(s32 text, s32 life, s32 prio);
void func_00540750(u8 *o);
void Net_SendFlagWord(s32 row, s32 bit, s32 on, s32 col);
void *Zone_FindDoor(u8 id);
void Overlay_EmptyStub(void);
void task_swing_door_slot();

#endif
#endif
