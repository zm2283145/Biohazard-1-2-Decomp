/* BOTH GAMES | include > game_weapons_decls.h */
#ifndef GAME_WEAPONS_DECLS_H
#define GAME_WEAPONS_DECLS_H

#include "common.h"
#include "game_types.h"

extern u8 D_006E5945[];
extern s16 D_006F17B8[][16]; /* per hold style: its motions, by the next four names' columns */
extern s16 D_006F17B2[][16];
extern u16 D_006F17C0[][16]; /* [0] turning one way, [1] the other */
extern s16 D_006F17C4[][16];
extern s16 D_006F17CE[][16];
extern void *D_006F1710[][2]; /* per character kind and model: the two-handed weapon's part curve */
extern s16 D_006F17B0[][16]; /* per hold style: [8] the motion turning one way, [9] the other */
extern SetSlotByte D_0071A031[]; /* an enemy set slot's thing */
extern u16 D_0023ACC8; /* frames between the volleys of a held shot */
extern u8 D_006DC478[];
extern s32 D_00389660[];
extern u8 D_006DC468[];
extern u8 D_006DC4D8[];
extern s16 D_006F17BA[][16];
extern s16 D_006F1878[];
extern s16 D_006F1884[]; /* by the aim's height */
extern u8 D_006DC4B8[];
extern u8 D_006DC4C0[];
extern u8 D_006DC4C8[];
extern s32 D_00389664[];
extern s32 D_00389658[];
#ifdef VERSION_F2
extern u8 D_0071DF78[];         /* the fists' closing motion */
extern u8 D_006DC440[];
#endif
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 sound);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
f32 Char_GetMotionLoopFrame(DrawObjFull *o, s32 id, u16 which);
s16 Char_GetTurnSpeed(DrawObjFull *o);
s16 Char_GetHeldWeaponKind(DrawObjFull *o);

#ifdef VERSION_F2
extern void (*jtbl_0071FFB0[])();
extern void *D_007326E0[][2];
#else
extern void (*jtbl_006DF100[])();
extern void *D_006F16F0[][2];
void func_00346DE0();
#endif

#endif
