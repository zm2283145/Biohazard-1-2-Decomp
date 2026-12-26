// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > type_45_walk_to_door_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 45: walking to a door and coming in through one. */

#include "common.h"
#include "type_45_walk_to_door_f2.h"

/* Turns to the door, walks up to it, and goes on to the step that opens it, or gives up.
   Runs as entry 2 of the table that dispatch_step_5E68A0 reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy45_StepWalkUpToDoor(ActorF2 *o) {
    Vec3 at;
    Vec3 out;
    Vec3 goal;

    o->moveFlags = 15;
    o->noHitTimer = 0xFF;
    o->enemyFlags |= 0x200;
    o->noFloor = 0;
    o->visible = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        Enemy45_GoOnWithMotion(o, 0, 0);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        if (Enemy_TurnYawLimited(o, (s16)(o->standHeading - o->rot[1]), 0x100)) {
            o->act[2]++;
            *(Vec3 *)o->pos = *(Vec3 *)o->standPos;
        }
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        move_actor_by_rotated_offset((Actor *)o, 5.0f, o->standPos, (f32 *)&D_0071CD50);
        break;
    case 2:
        at.z = 120.0f;
        at.x = 0.0f;
        at.y = 0.0f;
        Thing_RotateVector(o, &at, &out);
        func_003404F0(&at, o->pos, &out);
        o->doorPending = 0;
        o->doorAction = 0;
        goal = *(Vec3 *)o->standPos;
        Zone_Trigger(50.0f, (f32 *)&at, (DrawObjFull *)o, 8);
        *(Vec3 *)o->standPos = goal;
        if (o->doorPending != 0) {
            switch (o->doorAction) {
            case 7:
                o->act[2]++;
                break;
            default:
                if (Zombie_IsDeadToRespawnF2(o) != 0) {
                    Enemy45_SetStep(o, 4, 4);
                } else {
                    Enemy45_SetStep(o, 4, 5);
                }
                break;
            }
        } else {
            move_actor_by_rotated_offset((Actor *)o, 5.0f, o->standPos, (f32 *)&D_0071CD50);
            if (Enemy_IsPointWithinRange(o->standPos, o->pos, 5.0f) != 0) {
                if (Zombie_IsDeadToRespawnF2(o) != 0) {
                    Enemy45_SetStep(o, 4, 4);
                } else {
                    Enemy45_SetStep(o, 4, 5);
                }
            }
        }
        break;
    case 3:
        o->moveFlags = 15;
        o->noHitTimer = 0xFF;
        o->enemyFlags |= 0x201;
        o->act[2]++;
        o->timer1 = 40;
        Enemy45_GoOnWithMotion(o, 1, 0);
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        o->moveFlags = 15;
        o->noHitTimer = 0xFF;
        o->enemyFlags |= 0x201;
        tick_actor_animation_tracks_candidate((DrawObjFull *)o, 1.0f);
        if (--o->timer1 <= 0) {
            if (Zombie_IsDeadToRespawnF2(o) != 0) {
                Enemy45_SetStep(o, 4, 4);
            } else {
                Enemy45_SetStep(o, 4, 5);
            }
        }
        break;
    }
}
