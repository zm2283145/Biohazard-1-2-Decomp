// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_place_at_door_f2.c */
#define UPSTREAM_F2_PORT 1
/* Where File 2 places a character at a door. */

#include "common.h"
#include "char_place_at_door_f2.h"

/* Places a character at door `door` of the room, with the action that fits the door; `how` 5 is walking on through it.
   Runs when Actor_PlaceFromRoomData calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Char_PlaceAtDoor(DrawObjFull *o, u8 door, u8 how) {
    f32 v[4];
    s32 bits;
    DoorSpotZone *z;
    DoorSpotZone *found;

    if (gFreeZoneCount != 0x80) {
        found = NULL;
        z = gZoneList;
        while (z != NULL) {
            if (z->kind != 0) {
                z = z->next;
                continue;
            }
            if (z->id != door) {
                z = z->next;
                continue;
            }
            found = z;
            z = z->next;
        }
        if (found != NULL) {
            flmatGetTrans(o->pos, &D_00470090.at[found->bone]);
            o->doorModel = found->bone;
            switch (found->way) {
            case 0:
                bits = D_0048AFB4[gOptionsRoom[0]].broken;
                if (bits & (1 << found->id)) {
                    o->walkOn = 140.0f;
                    o->doorAction = D_0023A8F0[found->side] + 0x1F;
                } else if (how == 5) {
                    o->walkOn = 140.0f;
                    o->doorAction = D_0023A8F0[found->side] + 0x1F;
                } else {
                    o->doorAction = D_0023A8F0[found->side] + 1;
                }
                break;
            case 1:
                if (how == 5) {
                    o->walkOn = 140.0f;
                    o->doorAction = 0x2F;
                } else {
                    o->walkOn = 140.0f;
                    o->doorAction = 0x1A;
                }
                break;
            case 2:
                break;
            case 3:
                if (how == 5) {
                    o->walkOn = 140.0f;
                    o->doorAction = 0x30;
                } else {
                    o->walkOn = 140.0f;
                    o->doorAction = 0x29;
                }
                break;
            }
            if (o->doorAction == 0x1A || o->doorAction == 0x29) {
                flvecApplyMat33(v, &D_006D7630[found->side], &D_00470090.at[found->bone]);
            } else {
                flvecApplyMat33(v, &D_006D7600[found->side], &D_00470090.at[found->bone]);
            }
            func_003404F0(o->pos, o->pos, v);
            o->rot[1] = o->standHeading = found->heading;
            *(Vec3 *)o->standPos = *(Vec3 *)o->pos;
            o->doorPending = 1;
        }
    }
}
