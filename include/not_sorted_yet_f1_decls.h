/* BOTH GAMES | include > not_sorted_yet_f1_decls.h */
#ifndef NOT_SORTED_YET_F1_DECLS_H
#define NOT_SORTED_YET_F1_DECLS_H

#include "common.h"
#include "room_model_keys.h"

extern u8 D_0048BFC4[];
extern f32 D_006D76C0[][3];
extern f32 D_006D5700[];
s32 Char_PickAimTarget(DrawObjFull *o);
extern s16 *D_00707390[]; /* per attacker kind: its table by hit code and distance band (value, class) */
extern s16 D_007074B0[];
void construct_type1a_effect_copying_parent_matrix_candidate(DrawObjFull *o);
extern f32 D_006D7740[][3];
extern f32 D_006D7760[][3];
extern u8 D_006DC780[];
s32 is_session_submode_1_or_2();
extern MoveKey *D_0023B328[2]; /* by move index */
void CodeEntry_WriteGlyphs(Thing *j);
extern MoveKey *D_0023B334; /* the radian yaw keys */
extern u32 D_0048ADCC[];

#endif
