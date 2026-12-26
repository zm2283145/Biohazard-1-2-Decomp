/* BOTH GAMES | include > char_motion_and_held_item_f1_decls.h */
#ifndef CHAR_MOTION_AND_HELD_ITEM_F1_DECLS_H
#define CHAR_MOTION_AND_HELD_ITEM_F1_DECLS_H

#include "common.h"

extern f32 D_006D79F0[][3];
extern u8 D_003AEF74[];
extern u8 D_4747C1[];
extern s16 D_0023B378[4];
extern Vec3 D_00708420[];
void Task_SlideModelSlotKeyframes();
s32 Char_CountItem(DrawObjFull *o, u16 code);
s32 Player_ActiveWithFlag1000(void);
extern u8 gPlayers[];

#endif
