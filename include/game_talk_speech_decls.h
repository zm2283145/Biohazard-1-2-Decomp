/* BOTH GAMES | include > game_talk_speech_decls.h */
#ifndef GAME_TALK_SPEECH_DECLS_H
#define GAME_TALK_SPEECH_DECLS_H

#include "common.h"

void * Talk_FindTalker(s32 a, s32 model, s32 which);
s32 Talk_IsSpeaker(s32 by, s32 id);
void unbind_model_slot_and_clear_external_pose_pointer(u8 n);
extern s16 D_006EF7B0[];
extern u8 D_0023AFA8[8];
extern u8 D_0023AFB0[8];
extern DrawObjFull *D_00719578[]; /* the player talking */
extern DrawObjFull *D_00719574[]; /* the NPC talking */
extern s16 D_0071956A[]; /* (1-based) a talk entry asked for */
extern s16 D_0023BF7A;
extern char D_0070BF08[];
extern char D_0070BF10[];
extern u8 *D_0023AFB8; /* the letter shown for a garbled one (two bytes) */
s16 TalkCond_Check(u8 *cond, DrawObjFull *p);
void choose_speech_history_key(s32 a);
void copy_selected_spk_history_key_into_pending_category_three_candidate(void);
void increment_selected_spk_history_counter(void);
s32 request_actor_voice_stream(DrawObjFull *who, s32 a, s32 b);
void remove_text_bank_messages(s32 kind, s32 entry);
void adapt_text_bank_layout_parameters_then_apply_auxiliary_flags_candidate(
s32 kind, s32 entry, s32 c, s32 d, s32 frames, s32 f);
extern s32 D_007195A4[];
void zero_scene_auxiliary_sixteen_record_pool(void);
extern u8 *D_0030660C[];
extern u8 *D_00306608[];
extern u8 D_0048BF9A[];
char *get_interaction_prompt_string(s32 id);
extern s32 D_0023BF74;
extern s32 D_0023BF70;
extern s32 D_00719590[];

#endif
