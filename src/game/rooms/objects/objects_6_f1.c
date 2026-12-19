/* FILE 1 ONLY | game > rooms > objects > objects_6_f1.c */
/* GAME.BIN (File 1 only): the grid object reset that republishes the geometry. */

#include "common.h"
#include "options.h"

/* One of the room's extra object slots (gRoomObjects[32], 0x3C bytes): the grid objects. */
typedef struct {
    s8 active;
    u8 room;
    u8 unk2[2];
    u16 type;
    u8 unk6[0x14];
    u8 dirMask;
    s8 count;
    s8 request;
    u8 direction;
    u8 unk1E;
    u8 unk1F[5];
    s32 flags;
    s32 unk28;
    u8 unk2C[0x10];
} GridObject;

extern GridObject gRoomObjects[32];

void RoomObj_UpdatePos(GridObject *g);
void RoomObj_AddAllCollision(void);

/* Clears a room grid object's request and direction, updates its position when it is in the current room and
   rebuilds the collision.
   File 1 only. */
void reset_room_grid_object_request_state(u8 id) {
    GridObject *g = &gRoomObjects[id];

    if (g->active != 0) {
        g->flags &= ~2;
        g->request = 0;
        g->direction = 0;
        g->unk1E = 0;
        if ((g->flags & 1) && g->room == gOptions.room) {
            RoomObj_UpdatePos(g);
        }
        RoomObj_AddAllCollision();
    }
}
