#ifdef UPSTREAM_F2_PORT
/* BOTH GAMES | include > thanatos_door.h */
#ifndef THANATOS_DOOR_H
#define THANATOS_DOOR_H

#include "thanatos.h"

typedef struct {
    u8 v;
    u8 pad[0x5F];
} ThanatosSetPlaceRow;

extern u8 gFrameStep;
extern ThanatosSetPlaceRow D_0071A054[];

/* match: empty parameter list passes s32 mode/door without u8 narrowing while agreeing with other callers. */
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate();
void Enemy_ForgetTargets(Thing *t);
/* match: empty parameter list passes s32 door without u8 mask in caller while agreeing with thanatos_f1.c. */
s32 Thanatos_PlaceAtRoomEntry();
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

#endif

#else
#ifndef THANATOS_DOOR_H
#define THANATOS_DOOR_H

#include "thanatos.h"

typedef struct {
    u8 v;
    u8 pad[0x5F];
} ThanatosSetPlaceRow;

extern u8 gFrameStep;
extern ThanatosSetPlaceRow D_0071A054[];

/* match: empty parameter list passes s32 mode/door without u8 narrowing while agreeing with other callers. */
void dispatch_interaction_update_mode_zero_through_five_adapter_candidate();
void Enemy_ForgetTargets(Thing *t);
/* match: empty parameter list passes s32 door without u8 mask in caller while agreeing with thanatos_f1.c. */
s32 Thanatos_PlaceAtRoomEntry();
void func_006C4300(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_006C4410(Thing *t);
void PlayerFlag_Put(u32 n, s32 on, u8 player);
s32 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

#endif

#endif
