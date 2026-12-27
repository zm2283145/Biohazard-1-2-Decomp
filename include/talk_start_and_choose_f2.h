/* FILE 2 ONLY | include > talk_start_and_choose_f2.h */
#ifndef TALK_START_AND_CHOOSE_F2_H
#define TALK_START_AND_CHOOSE_F2_H

#include "common.h"
#include "speech_types.h"
#include "npc_table_and_talk_f2.h"
#include "game.h"
#include "options.h"
#include "enums/actor_type.h"

/* Where the parts of the room's speech data begin, and how big a character's are. */
enum {
    CHAR_TALK_ENTRIES = 0x6000,
    CHAR_TALK_SIZE = 0x12800,
    ROOM_TALK_ENTRIES = 0x50000,
    CHAR_TALK_LINES = 0x5C000,
    CHAR_LINES_SIZE = 0x8000,
    ROOM_TALK_LINES = 0x7C000
};

extern s32 *D_007604DC[];
extern s32 *D_007604C8[];
extern s32 *D_007604CC[];
extern s32 *D_007604B8[];
extern u8 D_007604F4[];
extern TalkWork gTalkWork;
extern DrawObjFull gPlayers[];
extern u32 D_0023BE14;
extern s8 D_0048BF88[];
extern u8 D_00730710[];
extern const char D_00753BA8[];
extern const char D_00753BB0[];
extern u8 D_249F68[8];
extern u8 D_249F70[8];

Speech *Speech_Alloc();
u8 *func_001C18D0();
void set_or_clear_auxiliary_spk_bit(s32 n, s32 on);
s32 Talk_PickReactionSound();
f32 Char_GetDistance();
f32 flAbs(f32);
s32 sprintf(char *, const char *, ...);
s32 get_open_file_page(void);
s32 func_006BBCB0();
s32 func_006AC490();
s32 is_session_offline();
void Talk_FindListener();
s32 Talk_AnswerOrStart();
s32 Talk_AnswerLast();
void copy_selected_spk_history_key_into_pending_category_three_candidate(void);
void increment_selected_spk_history_counter(void);

static TalkRef *Talk_GetEntryF2(s32 kind, s32 index, s32 second);
s32 Talk_StartSpeech(DrawObjFull *p);
s32 Talk_CheckInput(DrawObjFull *p);
void Talk_UpdateChar(DrawObjFull *p);
s32 Talk_ChooseSpeechF2(DrawObjFull *p);

#endif
