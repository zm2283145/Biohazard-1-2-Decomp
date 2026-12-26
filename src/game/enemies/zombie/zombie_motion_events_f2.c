/* FILE 2 ONLY | game > enemies > zombie > zombie_motion_events_f2.c */
#include "common.h"
/* Zombie: the sounds and shots that go with the frames of its motions. */

#ifdef VERSION_F2
#include "zombie_motion_events_f2.h"

#define BONE_POS(t, i) (((FlBone **)((Slot1468 *)(t)->model)->blockTable)[i]->world[3])

/* Plays the zombie's sounds (steps and the like) on the frames of its motions, and starts its shots there; standing in
   water picks the other set.
   File 2 only. */
void Zombie_PlayMotionEvents(Thing *t, f32 speed) {
    s32 snd;
    s32 snd2;
    s32 snd1;
    s32 range;
    s32 n;
    s32 bone;

    if (t->standsInWater != 0) {
        snd2 = 0x10;
        snd = 0xF;
        snd1 = 0x10;
        range = 0;
    } else {
        snd = 0;
        snd2 = 4;
        snd1 = 9;
        range = 2;
    }
    switch (t->motionTracks[0].motion) {
    case 0x64:
    case 0x65:
    case 0x66:
        if (Thing_PickTarget(t, 0xFA0) != 0 && !(random_number(1) & 0xFFFF & 3)) {
            Enemy_PlaySoundAtFrame(0, t, 0x48, 0x10, speed);
        }
        break;
    case 0x6E:
        Enemy_PlaySoundAtFrame(0x12, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x48, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x82, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xB0, t, snd, range, speed);
        break;
    case 0x6F:
        Enemy_PlaySoundAtFrame(0x62, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xA4, t, snd, range, speed);
        break;
    case 0x70:
        Enemy_PlaySoundAtFrame(0xC, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x50, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, snd, range, speed);
        break;
    case 0x71:
        if (t->act[0] == 5 && t->act[1] == 0x17) {
            break;
        }
        Enemy_PlaySoundAtFrame(0x24, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x52, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xAC, t, snd, range, speed);
        break;
    case 0x72:
        Enemy_PlaySoundAtFrame(0x14, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x38, t, snd, range, speed);
        break;
    case 0x73:
        Enemy_PlaySoundAtFrame(0x1C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x32, t, snd, range, speed);
        break;
    case 0x74:
        Enemy_PlaySoundAtFrame(0x52, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0xA6, t, 3, 0, speed);
        break;
    case 0x75:
        Enemy_PlaySoundAtFrame(0x22, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x58, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xB8, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xEE, t, snd, range, speed);
        break;
    case 0x76:
        Enemy_PlaySoundAtFrame(0x18, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x62, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x84, t, snd, range, speed);
        break;
    case 0x77:
        Enemy_PlaySoundAtFrame(0x16, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x9C, t, snd, range, speed);
        break;
    case 0x78:
        Enemy_PlaySoundAtFrame(0x1C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x38, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x5E, t, snd, range, speed);
        break;
    case 0x79:
        Enemy_PlaySoundAtFrame(0x7A, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x90, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0xB6, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0xD4, t, 3, 0, speed);
        break;
    case 0x7A:
        Enemy_PlaySoundAtFrame(0x22, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, snd, range, speed);
        break;
    case 0x7B:
        Enemy_PlaySoundAtFrame(0x22, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, snd, range, speed);
        break;
    case 0x7C:
        Enemy_PlaySoundAtFrame(0x36, t, snd1, 0, speed);
        Enemy_PlaySoundAtFrame(0x68, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0xA0, t, snd2, 0, speed);
        break;
    case 0x82:
        bone = (t->unkB9B & 1) ? 13 : 19;
        if (t->act[0] == 1 && (t->act[1] == 0x12 || t->act[1] == 0x1D)) {
            Enemy_PlaySoundAtFrame(0x12, t, 8, 0, speed);
        } else if (t->act[0] == 5 && t->act[1] == 0x18) {
            Enemy_PlaySoundAtPointAtFrame(0x12, t, BONE_POS(t, bone), 0x106, 2, speed);
        } else if (t->act[0] == 5 &&
                (t->act[1] == 0x24 || t->act[1] == 0xB || t->act[1] == 0x1C)) {
            switch (t->params[6]) {
            case 1:
                Enemy_PlaySoundAtPointAtFrame(0x12, t, BONE_POS(t, bone), 0x106, 2, speed);
                break;
            case 2:
                Enemy_PlaySoundAtPointAtFrame(0x12, t, BONE_POS(t, bone), 0x15C, 2, speed);
                break;
            }
        }
        break;
    case 0x83:
        /* match: the bones go into snd and range, which this motion does not play from; with locals of their own the
           first bone and act[0] swap registers */
        if (t->unkB9B & 1) {
            snd = 13;
            range = 11;
        } else {
            snd = 19;
            range = 15;
        }
        if (t->act[0] == 1 && t->act[1] == 0x12) {
            Enemy_PlaySoundAtFrame(0x18, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x5E, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x82, t, 8, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x16, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x16, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x60, t, 2, 0, speed);
        } else if (t->act[0] == 1 && t->act[1] == 0x1D) {
            Enemy_PlaySoundAtFrame(0x18, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x5E, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x82, t, 8, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x16, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x16, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x60, t, 2, 0, speed);
        } else if (t->act[0] == 5 && t->act[1] == 0x18) {
            Enemy_PlaySoundAtPointAtFrame(0x18, t, BONE_POS(t, snd), 0x106, 2, speed);
            Enemy_PlaySoundAtPointAtFrame(0x5E, t, BONE_POS(t, snd), 0x106, 2, speed);
            Enemy_PlaySoundAtPointAtFrame(0x82, t, BONE_POS(t, range), 0x106, 2, speed);
        } else if (t->act[0] == 5 &&
                (t->act[1] == 0x24 || t->act[1] == 0xB || t->act[1] == 0x1C)) {
            switch (t->params[6]) {
            case 1:
                Enemy_PlaySoundAtPointAtFrame(0x18, t, BONE_POS(t, snd), 0x106, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x5E, t, BONE_POS(t, snd), 0x106, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x82, t, BONE_POS(t, range), 0x106, 2, speed);
                break;
            case 2:
                Enemy_PlaySoundAtPointAtFrame(0x18, t, BONE_POS(t, snd), 0x15C, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x5E, t, BONE_POS(t, snd), 0x15C, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x82, t, BONE_POS(t, range), 0x15C, 2, speed);
                break;
            }
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x16, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x5E, t, 0, 0x16, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x60, t, 2, 0, speed);
        }
        break;
    case 0x84:
        Enemy_PlaySoundAtFrame(0x28, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3C, t, snd, range, speed);
        break;
    case 0x85:
        Enemy_PlaySoundAtFrame(0x20, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x48, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xA2, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(4, t, 0x48, 0x10, speed);
        if (t->act[0] == 7) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1C, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x94, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x38, t, 2, 0, speed);
        } else if (is_session_offline() == 1) {
            if (t->unkB9B & 1) {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, 0x77, speed);
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x1C, t, 2, 0, speed);
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x78, speed);
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x38, t, 2, 0, speed);
            } else {
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, 0x75, speed);
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x1C, t, 2, 0, speed);
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x76, speed);
                crossing_gated_collision_flag_and_descriptor_update_candidate(0x38, t, 2, 0, speed);
            }
        } else if (t->unkB9B & 1) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, 0x5C, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1C, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x5D, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x38, t, 2, 0, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 0, 0x5A, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1C, t, 2, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x32, t, 0, 0x5B, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x38, t, 2, 0, speed);
        }
        break;
    case 0x86:
        Enemy_PlaySoundAtFrame(0x3A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x56, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(4, t, 0x48, 0x10, speed);
        if (t->unkB9B & 1) {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xE, t, 0, 0x38, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 2, 0, speed);
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0xE, t, 0, 0x29, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x16, t, 2, 0, speed);
        }
        break;
    case 0x87:
        Enemy_PlaySoundAtFrame(0x1C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x40, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x56, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x92, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xBA, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xD2, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x10C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x124, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x144, t, snd, range, speed);
        Enemy_SelectDoorModelAtFrame(0x88, t, speed);
        break;
    case 0x88:
        Enemy_PlaySoundAtFrame(0x56, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x66, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x84, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0xAA, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0xCC, t, 3, 0, speed);
        break;
    case 0x89:
        Enemy_PlaySoundAtFrame(0xA, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x7E, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0xDC, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x14A, t, snd, 0, speed);
        Enemy_PlaySoundAtFrame(0x192, t, snd, 0, speed);
        break;
    case 0x8C:
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x80, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x9A, t, snd, range, speed);
        break;
    case 0x8D:
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0xA4, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xB8, t, snd, range, speed);
        break;
    case 0x8E:
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0xD6, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x10C, t, snd, range, speed);
        break;
    case 0x8F:
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0xA2, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xD8, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xE6, t, snd, range, speed);
        break;
    case 0x90:
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0x56, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x78, t, snd, range, speed);
        break;
    case 0x91:
        Enemy_PlaySoundAtFrame(2, t, 5, 0, speed);
        Enemy_PlaySoundAtFrame(0xA0, t, snd, range, speed);
        break;
    case 0x92:
        Enemy_PlaySoundAtFrame(0x12, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x48, t, snd1, 0, speed);
        Enemy_PlaySoundAtFrame(0x82, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x9E, t, snd2, 0, speed);
        break;
    case 0xC8:
        Enemy_PlaySoundAtFrame(5, t, 6, 0, speed);
        Enemy_FireShotAtFrame(0x32, t, speed);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
    case 0x131:
    case 0x132:
    case 0x133:
    case 0x134:
    case 0x135:
    case 0x136:
    case 0x137:
    case 0x138:
    case 0x139:
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        func_00666F60(2, t, speed);
        break;
    case 0x13A:
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        Enemy_PlaySoundAtFrame(0x10, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x7A, t, snd, range, speed);
        func_00666F60(2, t, speed);
        break;
    case 0x13B:
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        Enemy_PlaySoundAtFrame(0x20, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x36, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x68, t, snd, range, speed);
        func_00666F60(2, t, speed);
        break;
    case 0x13C:
        if (t->act[0] == 2 && t->act[1] == 0xA) {
            break;
        }
        if (t->act[0] == 5 && t->act[1] == 0x20) {
            break;
        }
        Enemy_PlaySoundAtFrame(2, t, 0x40, 8, speed);
        Enemy_PlaySoundAtFrame(0x32, t, snd2, 0, speed);
        break;
    case 0x13D:
        Enemy_PlaySoundAtFrame(2, t, 0x40, 8, speed);
        Enemy_PlaySoundAtFrame(0x40, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, snd2, 0, speed);
        break;
    case 0x13E:
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        Enemy_PlaySoundAtFrame(0x32, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x92, t, snd2, 0, speed);
        break;
    case 0x13F:
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        Enemy_PlaySoundAtFrame(0x20, t, snd1, 0, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, t, snd2, 0, speed);
        break;
    case 0x140:
        Enemy_PlaySoundAtFrame(0x22, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x48, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x60, t, snd2, 0, speed);
        func_00666F60(2, t, speed);
        break;
    case 0x141:
        Enemy_PlaySoundAtFrame(2, t, 0x40, 8, speed);
        Enemy_PlaySoundAtFrame(0x26, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x3E, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, snd2, 0, speed);
        if (t->act[0] == 5 && t->act[1] == 0x28) {
            break;
        }
        func_00666F60(2, t, speed);
        break;
    case 0x142:
        Enemy_PlaySoundAtFrame(2, t, 0x40, 8, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x42, t, snd2, 0, speed);
        break;
    case 0x143:
    case 0x144:
        Enemy_PlaySoundAtFrame(0x22, t, snd1, 0, speed);
        Enemy_PlaySoundAtFrame(0x50, t, snd2, 0, speed);
        break;
    case 0x14B:
        Enemy_PlaySoundAtFrame(0x30, t, snd2, 0, speed);
        break;
    case 0x14F:
        Enemy_PlaySoundAtFrame(0x15, t, snd, range, speed);
        break;
    case 0x150:
        Enemy_PlaySoundAtFrame(0x12, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x6E, t, snd2, 0, speed);
        break;
    case 0x151:
        Enemy_PlaySoundAtFrame(0x38, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x46, t, snd, range, speed);
        break;
    case 0x152:
        Enemy_PlaySoundAtFrame(0x46, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x56, t, snd2, 0, speed);
        break;
    case 0x153:
        Enemy_PlaySoundAtFrame(0x24, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x68, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x72, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x80, t, snd2, 0, speed);
        break;
    case 0x154:
        Enemy_PlaySoundAtFrame(0x22, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, snd2, 0, speed);
        break;
    case 0x155:
        Enemy_PlaySoundAtFrame(2, t, 0x12, 0, speed);
        break;
    case 0x156:
        Enemy_PlaySoundAtFrame(0x16, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x52, t, 0x12, 0, speed);
        break;
    case 0x157:
        Enemy_PlaySoundAtFrame(0x22, t, 0x40, 8, speed);
        break;
    case 0x158:
        Enemy_PlaySoundAtFrame(0x14, t, 0x12, 0, speed);
        Enemy_PlaySoundAtFrame(0x50, t, 0x12, 0, speed);
        break;
    case 0x159:
        Enemy_PlaySoundAtFrame(0x20, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x52, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x70, t, snd, range, speed);
        break;
    case 0x15A:
        Enemy_PlaySoundAtFrame(0x16, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x24, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xD0, t, snd, range, speed);
        break;
    case 0x190:
        Enemy_PlaySoundAtFrame(0x40, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x4E, t, snd2, 0, speed);
        break;
    case 0x191:
        Enemy_PlaySoundAtFrame(0xC, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x14, t, snd, range, speed);
        break;
    case 0x193:
        Enemy_PlaySoundAtFrame(0x12, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x2C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x4A, t, snd, range, speed);
        break;
    case 0x194:
        Enemy_PlaySoundAtFrame(0xD0, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xF0, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x108, t, snd, range, speed);
        break;
    case 0x196:
        Enemy_PlaySoundAtFrame(0x5A, t, snd1, 0, speed);
        break;
    case 0x197:
        Enemy_PlaySoundAtFrame(0x66, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x80, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x90, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xAE, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x100, t, snd, range, speed);
        break;
    case 0x198:
        Enemy_PlaySoundAtFrame(0x74, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x8E, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xBE, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0xD4, t, snd2, 0, speed);
        break;
    case 0x199:
        Enemy_PlaySoundAtFrame(0x3E, t, 0x30, 0, speed);
        break;
    case 0x19B:
        Enemy_PlaySoundAtFrame(0x30, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x46, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x70, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x92, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xAC, t, snd, range, speed);
        break;
    case 0x19C:
        Enemy_PlaySoundAtFrame(0x16, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x20, t, snd, range, speed);
        break;
    case 0x19D:
        Enemy_PlaySoundAtFrame(0x1C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x36, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x4C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(2, t, 0x48, 0x10, speed);
        if (t->unk4 != 6) {
            if (is_session_offline() == 1) {
                if (t->unkB9B & 1) {
                    n = 0x73;
                } else {
                    n = 0x71;
                }
            } else {
                if (t->unkB9B & 1) {
                    n = 0x56;
                } else {
                    n = 1;
                }
            }
            crossing_gated_descriptor_update_excluding_actions3_and4_candidate(0xA, t, (u8)n, speed);
        }
        break;
    case 0x19F:
        Enemy_PlaySoundAtFrame(0x40, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x5A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xBE, t, snd, range, speed);
        break;
    case 0x1A0:
        Enemy_PlaySoundAtFrame(0x92, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xB8, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xE0, t, snd, range, speed);
        break;
    case 0x1A1:
        Enemy_PlaySoundAtFrame(0x66, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xA2, t, snd1, 0, speed);
        break;
    case 0x1A2:
        Enemy_PlaySoundAtFrame(0x24, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x5C, t, 3, 0, speed);
        break;
    case 0x1A3:
        if (is_session_offline() == 1) {
            if (t->unkB9B & 1) {
                n = 0x74;
            } else {
                n = 0x72;
            }
        } else {
            if (t->unkB9B & 1) {
                n = 0x57;
            } else {
                n = 2;
            }
        }
        crossing_gated_descriptor_update_excluding_actions3_and4_candidate(0x13, t, (u8)n, speed);
        break;
    case 0x1A6:
        Enemy_PlaySoundAtFrame(0x3E, t, 0xC, 0, speed);
        break;
    case 0x1A7:
        Enemy_PlaySoundAtFrame(0x4C, t, snd2, 0, speed);
        break;
    case 0x1C2:
        crossing_gated_collision_flag_and_descriptor_update_candidate(4, t, 0, 0x28, speed);
        crossing_gated_collision_flag_and_descriptor_update_candidate(2, t, 2, 0, speed);
        break;
    case 0x1C4:
        Enemy_PlaySoundAtFrame(2, t, 0x48, 0x10, speed);
        break;
    case 0x1C5:
        Enemy_PlaySoundAtFrame(0x16, t, 0x30, 0, speed);
        break;
    case 0x1F4:
        Enemy_PlaySoundAtFrame(0x18, t, 0x30, 0, speed);
        break;
    case 0x1F5:
        Enemy_PlaySoundAtFrame(0x28, t, 0x30, 0, speed);
        break;
    case 0x1F6:
        Enemy_PlaySoundAtFrame(0x22, t, 0x30, 0, speed);
        break;
    case 0x1F7:
        Enemy_PlaySoundAtFrame(0x16, t, 0x30, 0, speed);
        break;
    case 0x1FA:
        Enemy_PlaySoundAtFrame(0x1A, t, 0x31, 0, speed);
        break;
    case 0x1FB:
        Enemy_PlaySoundAtFrame(0x1A, t, 0x31, 0, speed);
        break;
    case 0x1FC:
        Enemy_PlaySoundAtFrame(0xE, t, 0x30, 0, speed);
        break;
    }
}

#endif
