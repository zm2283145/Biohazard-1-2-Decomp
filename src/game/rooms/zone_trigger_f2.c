// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > rooms > zone_trigger_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2 finds the zone someone sets off. */

#include "common.h"
#include "zone_trigger_f2.h"

/* Looks for the zones of the room that someone standing at a place sets off in the given way, and starts the first in
   order of them. Someone who lies on the floor sets off none but those of kind 0x80.
   File 2 only. */
void Zone_Trigger(f32 r, f32 *pos, ZoneStarter *o, s32 kind) {
    Zone *z = gZoneList;
    u8 k = kind;
    f32 y;
    Zone *best = NULL;
    s32 hit;
    f32 top;

    while (z != NULL) {
        if (z->on == 0) {
            z = z->next;
            continue;
        }
        if (z->unk3D != 0) {
            z = z->next;
            continue;
        }
        switch (z->unk31) {
        case 4:
            if (((((u8 *)o)[2] == 0 || ((u8 *)o)[2] == 1) && (((s32 *)o)[0xBB8 / 4] & 8))) {
                z = z->next;
                continue;
            }
            switch (k) {
            case 4:
            case 6:
            case 5:
            case 2:
            case 0:
                break;
            default:
                {
                    z = z->next;
                    continue;
                }
            }
            break;
        case 2:
            if (((((u8 *)o)[2] == 0 || ((u8 *)o)[2] == 1) && (((s32 *)o)[0xBB8 / 4] & 8))) {
                z = z->next;
                continue;
            }
            if (z->unk31 != k) {
                z = z->next;
                continue;
            }
            if (z->unk48 != gRoomItems[((u8 *)o)[0xC92]].itemId) {
                z = z->next;
                continue;
            }
            break;
        case 6:
            if (((((u8 *)o)[2] == 0 || ((u8 *)o)[2] == 1) && (((s32 *)o)[0xBB8 / 4] & 8))) {
                z = z->next;
                continue;
            }
            switch (k) {
            case 6:
            case 2:
                break;
            default:
                {
                    z = z->next;
                    continue;
                }
            }
            if (gRoomItems[((u8 *)o)[0xC92]].itemId >= 0x19E && gRoomItems[((u8 *)o)[0xC92]].itemId <= 0x1A1) {
                break;
            }
            {
                z = z->next;
                continue;
            }
        case 0:
            if (((((u8 *)o)[2] == 0 || ((u8 *)o)[2] == 1) && (((s32 *)o)[0xBB8 / 4] & 8)) && z->kind != 0x80) {
                z = z->next;
                continue;
            }
            if (k != 0) {
                z = z->next;
                continue;
            }
            break;
        case 1:
            if (k == 8) {
                switch (z->kind) {
                case 1:
                case 6:
                case 0x84:
                    break;
                default:
                    {
                        z = z->next;
                        continue;
                    }
                }
                break;
            }
            switch (z->kind) {
            case 1:
            case 6:
            case 0x84:
                {
                    z = z->next;
                    continue;
                }
            }
            if (z->unk31 != k) {
                z = z->next;
                continue;
            }
            break;
        default:
            if (z->unk31 != k) {
                z = z->next;
                continue;
            }
            break;
        }
        if (Zone_ContainsCharacter((ActorF2 *)o, (DoorZoneModels *)z, (Vec3 *)pos, r) != 1) {
            z = z->next;
            continue;
        }
        top = z->top;
        y = pos[1];
        hit = 0;
        if (!(top <= y)) {
            if (top <= y + 200.0f) {
                hit = 1;
            }
        } else if (top < y) {
            if (!(z->bottom < y)) {
                hit = 1;
            }
        } else {
            hit = 1;
        }
        if (hit) {
            if (best != NULL) {
                if (best->unk32 > z->unk32) {
                    best = z;
                }
            } else {
                best = z;
            }
        }
        z = z->next;
    }
    if (best != NULL) {
        best->who = o;
        best->unk3E = kind;
        Zone_RunKindCallback(best);
    }
}
