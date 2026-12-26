// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > zombie > type_45_motion_events_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's enemy type 45: the sounds that go with the frames of its motions. */

#include "common.h"
#include "type_45_motion_events_f2.h"

/* Plays the steps and sounds of motions 0x64 to 0x73 on their frames; what it calls out in motion 0x69 goes by
   what it is doing.
   Runs as entry 45 of the table that Enemy_RunMotionEvents reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
void Enemy45_PlayMotionEvents(Thing *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        Enemy_PlaySoundAtFrame(0x30, t, 0x36, 0, speed);
        Enemy_PlaySoundAtFrame(0x84, t, 0x36, 0, speed);
        break;
    case 0x65:
        Actor_PlayFootstepAtFrame(0x18, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x40, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x66, (ActorD *)t, 0, speed);
        break;
    case 0x66:
        Actor_PlayFootstepAtFrame(0x18, (ActorD *)t, 0x1, speed);
        Actor_PlayFootstepAtFrame(0x2A, (ActorD *)t, 0x1, speed);
        Actor_PlayFootstepAtFrame(0x3C, (ActorD *)t, 0x1, speed);
        Enemy_PlaySoundAtFrame(0x6, t, 0x38, 0, speed);
        Enemy_PlaySoundAtFrame(0x36, t, 0x35, 0, speed);
        break;
    case 0x67:
        Enemy_PlaySoundAtFrame(0x12, t, 0x38, 0, speed);
        Enemy_PlaySoundAtFrame(0x16, t, 0x6, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x14, t, 0, 0xBA, speed);
        break;
    case 0x68:
        Actor_PlayFootstepAtFrame(0x2, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x18, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x3C, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x5E, (ActorD *)t, 0, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x22, t, 0x33, 0x2, speed);
        Actor_PlayFootstepAtFrame(0x52, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x6E, (ActorD *)t, 0, speed);
        if (t->act[0] == ZOMBIE_ACT_RUN_GRAB) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x2A, t, 0, 0xA8, speed);
        } else if (t->act[0] == ZOMBIE_ACT_USE_DOOR || t->act[0] == ZOMBIE_ACT_DOWNED) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x2A, t, 0, 0xAD, speed);
        } else if (t->act[0] == ZOMBIE_ACT_MOVE && t->act[1] == 6) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x2A, t, 0, 0xAD, speed);
        }
        break;
    case 0x6A:
        Enemy_PlaySoundAtFrame(0x18, t, 0x33, 0x2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0x6, 0, speed);
        Actor_PlayFootstepAtFrame(0x2E, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x4C, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x8E, (ActorD *)t, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 0, 0xA9, speed);
        break;
    case 0x6B:
        Enemy_PlaySoundAtFrame(0x8, t, 0x33, 0x2, speed);
        Enemy_PlaySoundAtFrame(0xC, t, 0x7, 0, speed);
        Actor_PlayFootstepAtFrame(0xC, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x30, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x4C, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x5A, (ActorD *)t, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xA, t, 0, 0xAA, speed);
        break;
    case 0x6C:
        Enemy_PlaySoundAtFrame(0x28, t, 0x37, 0, speed);
        Enemy_PlaySoundAtFrame(0xA0, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0xA6, t, 0x7, 0, speed);
        Enemy_PlaySoundAtFrame(0xB0, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0xCE, t, 0x36, 0, speed);
        Enemy_PlaySoundAtFrame(0xF6, t, 0xC, 0, speed);
        Enemy_PlaySoundAtFrame(0xF8, t, 0x33, 0x2, speed);
        Actor_PlayFootstepAtFrame(0xA6, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x12E, (ActorD *)t, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0xA4, t, 0, 0xAB, speed);
        break;
    case 0x6D:
        Enemy_PlaySoundAtFrame(0xC0, t, 0x37, 0, speed);
        Enemy_PlaySoundAtFrame(0x126, t, 0x7, 0, speed);
        Enemy_PlaySoundAtFrame(0x134, t, 0xB, 0, speed);
        Enemy_PlaySoundAtFrame(0x17E, t, 0xC, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x134, t, 0, 0xAC, speed);
        break;
    case 0x6E:
        Enemy_PlaySoundAtFrame(0x2, t, 0x30, 0x2, speed);
        break;
    case 0x6F:
        Enemy_PlaySoundAtFrame(0x2, t, 0x30, 0x2, speed);
        Actor_PlayFootstepAtFrame(0x1E, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x30, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x4C, (ActorD *)t, 0, speed);
        break;
    case 0x70:
        Enemy_PlaySoundAtFrame(0x2, t, 0x30, 0x2, speed);
        Actor_PlayFootstepAtFrame(0x1C, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x2E, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x54, (ActorD *)t, 0, speed);
        break;
    case 0x71:
        Enemy_PlaySoundAtFrame(0x2, t, 0x36, 0, speed);
        Enemy_PlaySoundAtFrame(0x70, t, 0x36, 0, speed);
        Enemy_PlaySoundAtFrame(0xCE, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x12C, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x16C, t, 0x34, 0, speed);
        Actor_PlayFootstepAtFrame(0x184, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x25C, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x294, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x2DA, (ActorD *)t, 0, speed);
        break;
    case 0x72:
        Actor_PlayFootstepAtFrame(0x18, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x24, (ActorD *)t, 0, speed);
        break;
    case 0x73:
        Enemy_PlaySoundAtFrame(0x1A, t, 0x33, 0x2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0x6, 0, speed);
        Actor_PlayFootstepAtFrame(0x20, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x36, (ActorD *)t, 0, speed);
        Actor_PlayFootstepAtFrame(0x68, (ActorD *)t, 0, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1C, t, 0, 0xC7, speed);
        break;
    }
}
