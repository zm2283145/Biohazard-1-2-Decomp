/* FILE 2 ONLY | game > rooms > objects > objects_7_f2.c */
/* GAME.BIN, File 2: script conditions, the talk state and the room objects' free sides. */
#include "common.h"
#include "actor_f2.h"
#include "object.h"
#include "script.h"
#include "gamedecl.h"
extern RoomObjRec gRoomObjects[];
s8 func_0068B420(RoomObjRec *r);
s8 f2_func_0068B4E0(RoomObjRec *r);
s8 func_0068B590(RoomObjRec *r);
s8 func_0068B650(RoomObjRec *r);
void func_00689A90(void);

/* Tests the grid edge next to a room object in the direction the mask picks (1, 2, 4 or 8, of the sides the object
   allows): 1 when the object can go there, 0 when not, when it is not in use, is flagged 0x10, has someone on it (0x19)
   or has nothing at 0x25.
   File 2 only. */
s8 func_0068B2E0(s32 id, s32 sides) {
    s8 free;
    RoomObjRec *r;
    s32 mask;

    free = 0;
    r = &gRoomObjects[(u8)id & 0x1F];
    if (r->used == 0 || (mask = sides & 0xFF) == 0) {
        return 0;
    }
    if (r->flags & 0x10) {
        return 0;
    }
    if (r->unk19 != 0) {
        return 0;
    }
    if (r->unk25 <= 0) {
        return 0;
    }
    func_00689A90();
    switch (r->unk18 & mask) {
    case 1:
        free = func_0068B590(r);
        break;
    case 2:
        free = func_0068B420(r);
        break;
    case 4:
        free = func_0068B650(r);
        break;
    case 8:
        free = f2_func_0068B4E0(r);
        break;
    }
    return free;
}
