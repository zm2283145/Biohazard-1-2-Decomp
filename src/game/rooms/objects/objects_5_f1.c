/* FILE 1 ONLY | game > rooms > objects > objects_5_f1.c */
/* GAME.BIN: small functions of the actors, the script ops and the room grid objects: a few stores, one test or one
   call. */

#include "common.h"
#include "gamedecl.h"
#include "object.h"
#include "thing.h"

typedef struct { s8 unk0; u8 unk1[0x1D]; u8 unk1E; u8 unk1F[0x3C - 0x1F]; } RoomExtraSlot;
extern RoomExtraSlot D_00395720[32];

/* Clears an active room grid slot's secondary direction claim. */
void clear_room_grid_object_secondary(u8 slot) {
    RoomExtraSlot *s = &D_00395720[slot & 0x1F];

    if (s->unk0 != 0) {
        s->unk1E = 0;
    }
}
