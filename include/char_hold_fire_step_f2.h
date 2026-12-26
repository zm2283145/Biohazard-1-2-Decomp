/* FILE 2 ONLY | include > char_hold_fire_step_f2.h */
#ifndef CHAR_HOLD_FIRE_STEP_F2_H
#define CHAR_HOLD_FIRE_STEP_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "thing.h"
#include "actor_f2.h"
#include "options.h"
#include "relation.h"

/* A character, as far as the item in its hand. */
typedef struct {
    u8 unk0[0xC8C];
    u8 held;
} ItemHolder;

extern u16 gOptionsRoom[];
extern u16 gOptionsScenario[];
extern u8 D_006E5945[];
extern s16 gRoomItemCount[][0x1E];
extern u16 gRoomItemId[][30];
extern u32 gEventFlags[];
extern Thing gEnemyPool[];

s32 Char_CheckZonesAndIdle();
void serialize_actor_state_message_candidate();
s32 is_locally_controlled_actor();
void request_actor_sound_or_class1_remap();
void EvFlag_PutAsOurs();
s32 Char_StepReadyWeapon();

s32 Char_StepHoldFire(ActorF2 *o);

#endif
