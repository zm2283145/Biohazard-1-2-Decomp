/* BOTH GAMES | include > player_13_decls.h */
#ifndef PLAYER_13_DECLS_H
#define PLAYER_13_DECLS_H

#include "common.h"

extern u16 D_006D7330[][0x50];
extern Thing *D_0023BE58;
s32 Thing_PickTarget(Thing *t, s32 a);
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void Enemy_SelectDoorModelAtFrame(s32 frame, Thing *t, f32 speed);

#endif
