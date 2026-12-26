#ifdef UPSTREAM_F2_PORT_2
/* FILE 2 ONLY | include > zone_trigger_f2.h */
#ifndef ZONE_TRIGGER_F2_H
#define ZONE_TRIGGER_F2_H

#include "actor_f2.h"
#include "door_damage_and_zone_test_f2.h"
#include "common.h"
#include "zone.h"

/* Someone in a room, as far as what a zone asks for. */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02 */
    u8 kind;            /* 0x03 */
    u8 unk4[0xBB8-4];
    s32 status;         /* 0xBB8 */
    u8 unkBBC[0xC92-0xBBC];
    u8 usedSlot;        /* 0xC92 */
} ZoneStarter;

/* An item of the room, as far as its number. */
typedef struct {
    u8 unk0[6];
    u16 itemId;         /* 0x06 */
    u8 unk8[0x34];
} ZoneRoomItem;

extern ZoneRoomItem gRoomItems[];
extern Zone *gZoneList;

s32 Zone_ContainsCharacter(ActorF2 *, DoorZoneModels *, Vec3 *, f32);
void Zone_RunKindCallback();

void Zone_Trigger(f32 r, f32 *pos, ZoneStarter *o, s32 kind);

#endif
#endif
