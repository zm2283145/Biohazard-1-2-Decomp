// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > type_45_go_through_door_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 45: going through a door. */

#include "common.h"
#include "type_45_go_through_door_f2.h"

/* Turns to the door, opens it and leaves the room by it.
   Runs as entry 1 of the table that dispatch_step_5E7790 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy45_GoThroughDoor(ActorF2 *o) {
    f32 at[3];
    f32 ahead[3];
    Vec3 keep;
    u8 there;
    u8 node;
    u8 third;

    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 1;
        Enemy45_GoOnWithMotion(o, 0, 0);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (Enemy_TurnYawLimited((Actor *)o, o->standHeading - o->rot[1], 0x100)) {
            o->act[2]++;
            *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
        }
        tick_actor_animation_tracks_candidate(o, 1.0f);
        move_actor_by_rotated_offset((Actor *)o, 5.0f, o->standPos, &D_0071CD50.x);
        break;
    case 2:
        at[2] = 50.0f;
        at[0] = 0.0f;
        at[1] = 0.0f;
        Thing_RotateVector(o, at, ahead);
        func_003404F0(at, o->pos, ahead);
        o->doorPending = 0;
        o->doorAction = 0;
        keep = *(Vec3 *)o->standPos;
        Zone_Trigger(50.0f, at, (DrawObjFull *)o, 8);
        *(Vec3 *)o->standPos = keep;
        if (o->doorPending != 0) {
            switch (o->doorAction) {
            case 7:
                o->act[2]++;
                break;
            default:
                Enemy45_SetStep(o, 1, 0);
                break;
            }
        } else {
            move_actor_by_rotated_offset((Actor *)o, 5.0f, o->standPos, &D_0071CD50.x);
        }
    case 3:
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->enemyFlags |= 0x201;
        o->act[2]++;
        o->timer1 = 0x28;
        Enemy45_GoOnWithMotion(o, 1, 0);
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        o->moveFlags = 0xF;
        o->noHitTimer = 0xFF;
        o->enemyFlags |= 0x201;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (--o->timer1 <= 0) {
            if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(o->doorId + 0x10, &there, &node, &third) == 0) {
                Enemy45_SetStep(o, 5, 1);
            } else if (there == 0) {
                Enemy45_GoIdle(o);
            } else {
                Enemy45_MoveThroughDoor(o, node, (u8)(o->doorId + 0x10));
            }
        }
        break;
    }
}
