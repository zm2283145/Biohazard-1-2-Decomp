// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > zombie_probe_ahead_f2.c */
#define UPSTREAM_F2_PORT_2 1
#include "common.h"
/* How File 2's zombie walks to a door. */

#include "common.h"
#include "zombie_probe_ahead_f2.h"

/* Walks on and looks for a door before it. It goes on to its next step at the door or when the door is open, and ends
   when there is nothing.
   File 2 only. */
void Zombie_ProbeAhead(ProbingZombie *a) {
    Vec3 probe;
    Vec3 hit;
    s32 status;

    a->moveFlags = 5;
    a->unkC9E = 1;
    Actor_AdvanceMotionTracks((DrawObjFull *)a, 1.0f);
    status = Switch_GetStatus(a->doorId);
    if (status == 1 || status == 6 || status == 5) {
        a->act[2]++;
        a->contactFlags |= 1;
        Zombie_SetMotionBlend(a, 0x34, 0);
        return;
    }
    ((f32 *)&probe)[0] = 0.0f;
    ((f32 *)&probe)[1] = 0.0f;
    ((f32 *)&probe)[2] = 25.0f;
    Actor_RotateVector(a, (f32 *)&probe, (f32 *)&hit);
    Vec3_Add((f32 *)&probe, a->pos, (f32 *)&hit);
    a->doorPending = 0;
    a->doorAction = 0;
    Zone_Trigger(50.0f, (f32 *)&probe, (DrawObjFull *)a, 4);
    if (a->doorPending != 0) {
        switch (a->doorAction) {
        case 7:
            a->act[2]++;
            a->contactFlags |= 1;
            Zombie_SetMotionBlend(a, 0x34, 0);
            break;
        }
    } else {
        Enemy_EndAction(a);
    }
    probe = a->ahead;
    ((f32 *)&probe)[0] += a->accel[0];
    ((f32 *)&probe)[2] += a->accel[2];
    move_actor_by_rotated_offset((Actor *)a, 5.0f, (f32 *)&probe, D_007267C8);
}
