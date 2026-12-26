#ifdef UPSTREAM_F2_PORT_2
/* BOTH GAMES | include > prompt_jobs_and_helpers_decls.h */
#ifndef PROMPT_JOBS_AND_HELPERS_DECLS_H
#define PROMPT_JOBS_AND_HELPERS_DECLS_H

#include "common.h"
#include "game_not_sorted_yet_types.h"
#include "hit_sweep_f1.h"

u8 Char_FindItemPlaceByCount(DrawObjFull *o, u8 mode, u16 id);
extern Vec3 D_006D54A0;
extern s16 D_473160[]; /* two countdowns the room script runs */
extern u32 D_48ACD0[];
s32 Actor_HasItem(void *o, s32 id);
void Camera_StopAndCancelInteraction(u8 n);
extern u8 D_0023A868[8];
extern s8 D_0023A870[8];
extern u8 D_006D6690[16][4];

void Prompt_ShowMessageAndConfirm(s32 msg, u16 color);

#define MSG_ARG(j) VER((j)->args[1], (j)->args[2])   /* File 2 keeps the message in args[2] */

#endif
#else
/* BOTH GAMES | include > prompt_jobs_and_helpers_decls.h */
#ifndef PROMPT_JOBS_AND_HELPERS_DECLS_H
#define PROMPT_JOBS_AND_HELPERS_DECLS_H

#include "common.h"
#include "game_not_sorted_yet_types.h"
#include "hit_sweep_f1.h"

u8 select_actor_inventory_slot_by_type_and_positive_quantity_candidate(DrawObjFull *o, u8 mode, u16 id);
extern Vec3 D_006D54A0;
extern s16 D_473160[]; /* two countdowns the room script runs */
extern u32 D_48ACD0[];
s32 test_inventory_resource_ID_low_byte(void *o, s32 id);
void Camera_StopAndCancelInteraction(u8 n);
extern u8 D_0023A868[8];
extern s8 D_0023A870[8];
extern u8 D_006D6690[16][4];

void display_indexed_task_message_and_two_confirmation_strings_candidate(s32 msg, u16 color);

#define MSG_ARG(j) VER((j)->args[1], (j)->args[2])   /* File 2 keeps the message in args[2] */

#endif
#endif
