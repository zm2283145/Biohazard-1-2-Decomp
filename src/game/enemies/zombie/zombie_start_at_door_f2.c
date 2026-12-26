// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > zombie_start_at_door_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How a zombie of File 2 comes in by a door. */

#include "common.h"
#include "zombie_start_at_door_f2.h"

/* Lets a zombie come in by the door of its set, and picks the step that opens it, breaks it or walks through.
   File 2 only. */
void Zombie_StartAtDoor(Thing *t) {
    u8 kind;
    u8 room;
    u8 bit;
    Vec3 off;
    Vec3 back;
    Vec3 way;
    u8 door;
    s32 place;

    t->visible = 1;
    Actor_StartFollowEffect(t, 3);
    t->castsShadow = 0;
    t->timer0 = random_number(1) & 7;
    if (gEnemySetsDead[t->set].v & 8) {
        create_three_model_works(t, 3);
    }
    t->doorPending = 0;
    t->doorAction = 0;
    place = door = D_0071A054[t->set].v;
    if (read_zone_link_endpoint(door, &kind, &room, &bit) == 0) {
        return;
    }
    if (kind != 0) {
        Char_StartDoorOrPose(1, place, (DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
    } else {
        if (Char_FindPosePlace(place, (DrawObjFull *)t, (Vec3 *)t->standPos, &t->standHeading, 0) == 0) {
            return;
        }
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        back.x = 0.0f;
        back.y = 0.0f;
        back.z = 70.0f;
        Actor_RotateVector(t, (f32 *)&back, (f32 *)&way);
        Vec3_Add((f32 *)&back, t->pos, (f32 *)&way);
        Zone_Trigger(50.0f, (f32 *)&back, (DrawObjFull *)t, 4);
    }
    off.x = (f32)(random_number(1) % 50 - 25);
    off.z = 0.0f;
    off.y = 0.0f;
    flvecRotY(&off, 6.2831855f * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] += off.x;
    t->pos[2] += off.z;
    ((DoorComer *)t)->cameInAt = *(Vec3 *)t->pos;
    if (t->doorPending != 0) {
        switch (t->doorAction) {
        default:
            return;
        case 0:
            break;
        case 7:
            t->act[2] = 0xB;
            break;
        case 0x1A:
        case 0x29:
            switch (Switch_GetStatus((u8)door)) {
            case 1:
            case 6:
                t->act[2] = 0xB;
                break;
            case 5:
                t->act[2] = 3;
                break;
            case 4:
                t->act[2] = 5;
                break;
            default:
                t->act[2] = 7;
                break;
            }
            break;
        case 1:
        case 3:
        case 2:
        case 4:
        case 5:
        case 6:
        case 0x27:
        case 0x28:
            t->act[2] = 7;
            break;
        }
    }
}
