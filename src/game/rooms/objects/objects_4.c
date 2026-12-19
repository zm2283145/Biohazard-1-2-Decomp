/* BOTH GAMES | game > rooms > objects > objects_4.c */
/* GAME.BIN: small functions of the room objects, the actors and the item message window: a few stores, one test or
   one call. */

#include "common.h"
#include "ver.h"
#include "gamedecl.h"
#include "thing.h"

/* One of the room's extra object slots (gRoomObjects[32]; roomslot.h has File 1's members). */
typedef struct {
    u8 unk0[VER(0x3C, 0x40)];
} RoomExtraSlot;

extern RoomExtraSlot gRoomObjects[32];

#ifdef VERSION_F2
#define RoomObj_UpdatePos func_00688950
#endif
void RoomObj_UpdatePos(RoomExtraSlot *s);

/* Updates a room grid object's position record.
   Both games. */
void publish_room_grid_object_center(u8 slot) {
    RoomObj_UpdatePos(&gRoomObjects[slot & 0x1F]);
}
