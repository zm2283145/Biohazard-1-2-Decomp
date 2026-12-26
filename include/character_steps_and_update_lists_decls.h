/* BOTH GAMES | include > character_steps_and_update_lists_decls.h */
#ifndef CHARACTER_STEPS_AND_UPDATE_LISTS_DECLS_H
#define CHARACTER_STEPS_AND_UPDATE_LISTS_DECLS_H

#include "common.h"
#include "game_not_sorted_yet_types.h"

extern Tbl8 D_006D79D0;
extern Mat44 D_00470BB0[];
extern u8 *D_006ED840[]; /* the switch animations */
extern u16 D_0048AFB6[][6]; /* (column 3) */
extern u8 D_004747C0[][0x60];
extern f32 D_00239DCC;
s32 FlagBank_Test(u32 n);
extern u8 D_006D54B0[];
extern u8 D_006D54B8[];
void create_class_two_actor_callback(s32 frame, DrawObjFull *o, f32 speed);
/* The character's two arm chains (obj + 0x560 and + 0x620), when its skeleton is loaded. */
extern f32 D_00239E00;
extern f32 D_00239E04;
extern f32 D_006D7560[]; /* per character: its feet's height above the floor */
extern f32 D_006D7580[]; /* (in danger) */
extern f32 D_0023BE78; /* the feet's height this frame */
extern f32 D_0023BE74;
extern Vec3 D_006D7550; /* (1, 1, 1) */

#endif
