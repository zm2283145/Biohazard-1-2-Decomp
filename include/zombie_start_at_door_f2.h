#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > zombie_start_at_door_f2.h */
#ifndef ZOMBIE_START_AT_DOOR_F2_H
#define ZOMBIE_START_AT_DOOR_F2_H

#include "common.h"
#include "type_45_come_through_door_f2.h"

/* An enemy that came in by a door: where that was. */
typedef struct {
    u8 unk0[0xD60];
    Vec3 cameInAt;
} DoorComer;

extern struct { u8 v; u8 pad[0x5F]; } gEnemySetsDead[];

void create_three_model_works();
void Actor_StartFollowEffect();
u16 random_number(s32 n);

void Zombie_StartAtDoor(Thing *t);

#endif
#endif
