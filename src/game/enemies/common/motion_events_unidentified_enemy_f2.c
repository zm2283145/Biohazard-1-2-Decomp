/* FILE 2 ONLY | game > enemies > common > motion_events_unidentified_enemy_f2.c */
/* The sounds, attacks and camera shakes of enemy type 32 (not identified yet), one list per motion. The enemy's
   motion step reaches it through its type's row of the motion-event table (see motion_events.c). */

#include "common.h"
#include "ver.h"
#include "motionm.h"
#include "gamedecl.h"

void Actor_TriggerOnMotionFrame(s32 frame, void *t, s32 bit, f32 speed);

/* Plays the sounds, attacks and camera shakes of enemy type 32's motions as the listed frames of each pass. Enemy
 * type 32 has no name yet. File 2 only.
 * File 2 only. */
void Enemy32_PlayMotionEvents(MotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    case 0x64:
        if (t->unk4 != 1) {
            Enemy_PlaySoundAtFrame(0x36, t, 0x35, 3, speed);
            Enemy_PlaySoundAtFrame(0x9A, t, 0x35, 3, speed);
        }
        break;
    case 0x65:
        Enemy_PlaySoundAtFrame(0x48, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 0, 2, speed);
        break;
    case 0x68:
        Enemy_PlaySoundAtFrame(0x12, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x14, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x9D, t, 0, 2, speed);
        break;
    case 0x69:
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA8, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x1A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x38, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x74, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x7A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xA8, t, 0, speed);
        break;
    case 0x6A:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        break;
    case 0x6B:
        Enemy_PlaySoundAtFrame(0x2C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC2, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(1, t, 0, speed);
        break;
    case 0x96:
        Enemy_PlaySoundAtFrame(0x10, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xAC, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xBC, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x10, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x3E, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x4C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x6E, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x82, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xAC, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xBC, t, 0, speed);
        break;
    case 0x97:
        Enemy_PlaySoundAtFrame(4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(4, t, 1, speed);
        Actor_TriggerOnMotionFrame(0xE, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x1E, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x28, t, 1, speed);
        break;
    case 0x98:
        Enemy_PlaySoundAtFrame(0xE, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0x35, 3, speed);
        Actor_TriggerOnMotionFrame(0xE, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x18, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x20, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x2E, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x46, t, 1, speed);
        Actor_TriggerOnMotionFrame(0x5E, t, 1, speed);
        break;
    case 0x99:
    case 0x9A:
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x78, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x8C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0x35, 3, speed);
        Actor_TriggerOnMotionFrame(0x1E, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x2A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x3C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x4A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x60, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x78, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x8C, t, 0, speed);
        break;
    case 0x9B:
        Enemy_PlaySoundAtFrame(0x36, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x96, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xEA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xF6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x126, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x13A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x168, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x178, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x192, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x19A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A8, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x28, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x60, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0xC0, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x150, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x19E, t, 0x35, 3, speed);
        Actor_TriggerOnMotionFrame(0x126, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x19E, t, 0, speed);
        break;
    case 0x9D:
    case 0x9E:
        Enemy_PlaySoundAtFrame(0x18, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x56, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x7E, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x18, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x26, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x3A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x3C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x56, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x5E, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x7C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x7E, t, 0, speed);
        break;
    case 0xC9:
        Enemy_PlaySoundAtFrame(0x26, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x1E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xC2, t, 0, 2, speed);
        break;
    case 0xCA:
        Enemy_PlaySoundAtFrame(0x28, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x74, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xBA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xD0, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x28, t, 2, speed);
        Actor_TriggerOnMotionFrame(0x34, t, 2, speed);
        Actor_TriggerOnMotionFrame(0x4A, t, 2, speed);
        Actor_TriggerOnMotionFrame(0x5A, t, 2, speed);
        Actor_TriggerOnMotionFrame(0x74, t, 2, speed);
        Actor_TriggerOnMotionFrame(0x9C, t, 2, speed);
        Actor_TriggerOnMotionFrame(0xBA, t, 2, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x1C, t, 0, 0xBC, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x26, t, 0, 0xBE, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x3A, t, 0, 0xBB, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x48, t, 0, 0xBD, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x62, t, 0, 0xBC, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x68, t, 0, 0xBE, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x88, t, 0, 0xBB, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(0x92, t, 0, 0xBD, speed);
        break;
    case 0xCD:
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x32, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x64, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x82, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x5E, t, 2, speed);
        break;
    case 0xCE:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x62, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x70, t, 2, 0, speed);
        if (t->unk4 == 1) {
            Actor_TriggerOnMotionFrame(0x70, t, 3, speed);
        } else {
            Actor_TriggerOnMotionFrame(0x70, t, 2, speed);
        }
        break;
    case 0xCF:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0x33, 0, speed);
        Enemy_PlaySoundAtFrame(0x38, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x48, t, 2, 0, speed);
        Actor_TriggerOnMotionFrame(0x48, t, 2, speed);
        break;
    case 0xDC:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x9A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xDC, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x12, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x1C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x2A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x34, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x9A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xB2, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xDC, t, 0, speed);
        break;
    case 0xDD:
        Enemy_PlaySoundAtFrame(1, t, 0x30, 2, speed);
        Enemy_PlaySoundAtFrame(0x1A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x20, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x46, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x58, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(2, t, 1, speed);
        break;
    case 0xDE:
        Enemy_PlaySoundAtFrame(0x12, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x1C, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x34, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB2, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB8, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0xCA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xEA, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x104, t, 0, 2, speed);
        Actor_TriggerOnMotionFrame(0x12, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x1C, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x2A, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x34, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xB2, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xCA, t, 0, speed);
        Actor_TriggerOnMotionFrame(0xEA, t, 0, speed);
        Actor_TriggerOnMotionFrame(0x104, t, 0, speed);
        break;
    case 0xE0:
        Enemy_PlaySoundAtFrame(1, t, 0x30, 2, speed);
        Enemy_PlaySoundAtFrame(0x58, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x70, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0x96, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xA6, t, 0, 2, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 0, 2, speed);
        break;
    case 0x133:
        Enemy_PlaySoundAtFrame(0x3C, t, 0x32, 0, speed);
        Enemy_PlaySoundAtFrame(0x9E, t, 4, 0, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, 4, 0, speed);
        Actor_TriggerOnMotionFrame(0x9E, t, 2, speed);
        break;
    case 0x134:
        Enemy_PlaySoundAtFrame(0x32, t, 0x35, 3, speed);
        Enemy_PlaySoundAtFrame(0x8A, t, 0x35, 3, speed);
        break;
    }
}
