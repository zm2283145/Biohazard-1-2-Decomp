// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > rooms > objects > objects_15_f2.c */
#include "common.h"
#include "actor_f2.h"

extern RoomObjRec gRoomObjects[16];

/* Returns the room object with the given id, or NULL.
   File 2 only. */
RoomObjRec *RoomObj_FindById(s8 id) {
    RoomObjRec *s;
    s32 i;

    if (id < 0) {
        return NULL;
    }
    for (s = gRoomObjects, i = 0; i < 16; i++, s++) {
        if (s->unk2 == id) {
            return s;
        }
    }
    return NULL;
}
