/* BOTH GAMES | game > player > player_13.c */
/* GAME.BIN: changing an enemy's motion, with the blend time that suits the change. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "motion_layout_decls.h"

/* Where bone slot off of t's model is (its world translation). */
#define BONE(t, off) ((f32 *)(FIELD((t)->model, u8 *, off) + 0x30))
extern u16 D_006D7330[][0x50];
extern Thing *D_0023BE58;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);   /* > 0: the motion has ended */
void request_auxiliary_actor_animation_sound_schedule_by_primary_motion(Thing *t, f32 speed);
s32 Thing_PickTarget(Thing *t, s32 a);
void *mflRetrieve(s32 handle);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(Thing *t, s32 motion, f32 start, f32 blend);
/* Starts motion from frame start: blend -5 (action 1 step 11) or 5 (action 1) per game frame,
   none otherwise. */
#ifdef NON_MATCHING   /* 7 words: the original also loads 5 for a last act[0] test that does nothing */
#pragma opt_propagation off
#pragma opt_propagation reset
#endif
void Enemy_PlaySoundAtFrame(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void Enemy_FireShotAtFrame(s32 frame, Thing *t, f32 speed);
s32 crossing_gated_collision_flag_and_descriptor_update_candidate(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
void Enemy_SelectDoorModelAtFrame(s32 frame, Thing *t, f32 speed);
void crossing_gated_descriptor_update_excluding_actions3_and4_candidate(s32 frame, Thing *t, s32 sound, f32 speed);
void Enemy_PlaySoundAtPointAtFrame(s32 frame, Thing *t, f32 *pos, s32 sound, s32 range, f32 speed);
/* Kind 1's sounds (steps and the like) on frames of its motions; 0xD7D picks the other set.
   File 1 only. */
#ifdef NON_MATCHING   /* first draft: scheduling around the calls of case 0x85 and later */
void request_auxiliary_actor_animation_sound_schedule_by_primary_motion(Thing *t, f32 speed) {
    s32 snd;
    s32 snd2;
    s32 snd1;
    s32 range;
    s32 n;

    if (FIELD(t, u8, CHR(0xD7D)) != 0) {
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
        Enemy_PlaySoundAtFrame(0x10, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x7C, t, snd, range, speed);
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
        Enemy_PlaySoundAtFrame(0x14, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x38, t, snd, range, speed);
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
        Enemy_PlaySoundAtFrame(0x38, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x68, t, snd, range, speed);
        break;
    case 0x7B:
        Enemy_PlaySoundAtFrame(0x2C, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x58, t, snd, range, speed);
        break;
    case 0x7C:
        Enemy_PlaySoundAtFrame(0x36, t, snd1, 0, speed);
        Enemy_PlaySoundAtFrame(0x68, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x74, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0xA0, t, snd2, 0, speed);
        break;
    case 0x82:
        if (t->act[0] == 1 && t->act[1] == 0x12) {
            Enemy_PlaySoundAtFrame(0x12, t, 8, 0, speed);
        } else if (t->act[0] == 1 && t->act[1] == 0x1D) {
            Enemy_PlaySoundAtFrame(0x12, t, 8, 0, speed);
        } else if (t->act[0] == 5 && t->act[1] == 0x18) {
            Enemy_PlaySoundAtPointAtFrame(0x12, t, BONE(t, 0x86C), 0x37, 2, speed);
        } else if (t->act[0] == 5 && (t->act[1] == 0x24 || t->act[1] == 0xB || t->act[1] == 0x1C)) {
            switch (t->params[6]) {
            case 1:
                Enemy_PlaySoundAtPointAtFrame(0x12, t, BONE(t, 0x86C), 0x37, 2, speed);
                break;
            case 2:
                Enemy_PlaySoundAtPointAtFrame(0x12, t, BONE(t, 0x86C), 0x8D, 2, speed);
                break;
            }
        }
        break;
    case 0x83:
        if (t->act[0] == 1 && t->act[1] == 0x12) {
            Enemy_PlaySoundAtFrame(0x18, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x5E, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x82, t, 8, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x16, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 2, 0, speed);
        } else if (t->act[0] == 1 && t->act[1] == 0x1D) {
            Enemy_PlaySoundAtFrame(0x18, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x5E, t, 8, 0, speed);
            Enemy_PlaySoundAtFrame(0x82, t, 8, 0, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x16, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 2, 0, speed);
        } else if (t->act[0] == 5 && t->act[1] == 0x18) {
            Enemy_PlaySoundAtPointAtFrame(0x18, t, BONE(t, 0x86C), 0x37, 2, speed);
            Enemy_PlaySoundAtPointAtFrame(0x5E, t, BONE(t, 0x86C), 0x37, 2, speed);
            Enemy_PlaySoundAtPointAtFrame(0x82, t, BONE(t, 0x85C), 0x37, 2, speed);
        } else if (t->act[0] == 5 && (t->act[1] == 0x24 || t->act[1] == 0xB || t->act[1] == 0x1C)) {
            switch (t->params[6]) {
            case 1:
                Enemy_PlaySoundAtPointAtFrame(0x18, t, BONE(t, 0x86C), 0x37, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x5E, t, BONE(t, 0x86C), 0x37, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x82, t, BONE(t, 0x85C), 0x37, 2, speed);
                break;
            case 2:
                Enemy_PlaySoundAtPointAtFrame(0x18, t, BONE(t, 0x86C), 0x8D, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x5E, t, BONE(t, 0x86C), 0x8D, 2, speed);
                Enemy_PlaySoundAtPointAtFrame(0x82, t, BONE(t, 0x85C), 0x8D, 2, speed);
                break;
            }
        } else {
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x18, t, 0, 0x16, speed);
            crossing_gated_collision_flag_and_descriptor_update_candidate(0x1A, t, 2, 0, speed);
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
        if (is_session_offline() == 1) {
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
        Enemy_PlaySoundAtFrame(0x6E, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x106, t, snd, range, speed);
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
        break;
    case 0x13A:
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        Enemy_PlaySoundAtFrame(0x10, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x2A, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x3A, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x7A, t, snd, range, speed);
        break;
    case 0x13B:
        Enemy_PlaySoundAtFrame(2, t, 0x38, 8, speed);
        Enemy_PlaySoundAtFrame(0x20, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x36, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x68, t, snd, range, speed);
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
        Enemy_PlaySoundAtFrame(0x34, t, snd1, 0, speed);
        Enemy_PlaySoundAtFrame(0x6C, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x86, t, snd2, 0, speed);
        break;
    case 0x140:
        Enemy_PlaySoundAtFrame(2, t, 0x40, 8, speed);
        Enemy_PlaySoundAtFrame(0x26, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x42, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x58, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x8A, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x92, t, snd2, 0, speed);
        break;
    case 0x141:
        Enemy_PlaySoundAtFrame(2, t, 0x40, 8, speed);
        Enemy_PlaySoundAtFrame(0x18, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x2E, t, 3, 0, speed);
        Enemy_PlaySoundAtFrame(0x6A, t, snd2, 0, speed);
        Enemy_PlaySoundAtFrame(0x84, t, snd2, 0, speed);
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
        Enemy_PlaySoundAtFrame(0x70, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0x98, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xB4, t, snd, range, speed);
        Enemy_PlaySoundAtFrame(0xC6, t, snd, range, speed);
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
                n = (t->unkB9B & 1) ? 0x73 : 0x71;
            } else {
                n = (t->unkB9B & 1) ? 0x56 : 1;
            }
            crossing_gated_descriptor_update_excluding_actions3_and4_candidate(0xA, t, n, speed);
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
            n = (t->unkB9B & 1) ? 0x74 : 0x72;
        } else {
            n = (t->unkB9B & 1) ? 0x57 : 2;
        }
        crossing_gated_descriptor_update_excluding_actions3_and4_candidate(0x13, t, n, speed);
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

#ifdef VERSION_F2
#define DISTANCE_LEFT f2unkC50
#else
#define DISTANCE_LEFT unkC40
#endif

/* Counts t's distance left down by its speed (unk4E4); at 0 the speed is cleared and act[2] becomes
   step.
   Both games. */
void consume_motion_x_distance_budget_and_set_phase_when_nonpositive(Thing *t, s32 step) {
    t->DISTANCE_LEFT -= flAbs(t->rootMove[0]);
    if (t->DISTANCE_LEFT <= 0.0f) {
        t->act[2] = step;
        t->rootMove[0] = 0.0f;
        t->rootMove[1] = 0.0f;
        t->rootMove[2] = 0.0f;
    }
}

/* Gives each part of t's model (0x24, or 0x49 with unk54D at 1) its word from D_006D7330.
   Both games. */
static void restore_model_node_track_ids_from_kind_table(Thing *t) {
    u32 i;
    u32 n = 0x24;
    void **parts;
    void *p;

    if (t->form == 1) {
        n = 0x49;
    }
    parts = (void **)((u8 *)t->model + 0x820);
    for (i = 0; i < n; i++) {
        p = parts[i];
        if (p != NULL) {
            FIELD(p, u16, 0xC6) = D_006D7330[t->form][i];
        }
    }
}

/* Clears the word at 0xC6 of the model parts that motion n (set n / 100, number n % 100 of
   t's motion file) lists.
   Both games. */
void func_005A1680(Thing *t, s64 n64) {
    s16 n = n64;
    u8 *m = t->motions[0];
    s32 k = ((n / 100) * 200 + (n % 100) * m[1] - m[0]) * 2;
    void *r = mflRetrieve(FIELD(k + (s32)m, u16, 4));
    u32 i;
    void **parts = (void **)((u8 *)t->model + 0x820);

    for (i = 0; i < FIELD(r, s16, 0x2); i++) {
        FIELD(parts[i], s16, 0xC6) = 0;
    }
}

#ifdef VERSION_F2
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(Thing *t, s32 motion, f32 start, f32 blend);
#endif
/* Keeps t in motion: starts it (blend 10, the old one noted in unk520) when layer 0 holds
   another, else advances the motion a frame.
   Both games. */
void blend_motion_when_requested_differs_but_write_current_id_to520_candidate(Thing *t, s32 motion) {
    if (motion != (u16)t->layers[0].motion) {
        t->motion = (u16)t->layers[0].motion;
#ifdef VERSION_F2
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(t, motion, 0.0f, 10.0f);
#else
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055BC70(t, motion, 0.0f, 10.0f);
#endif
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

/* A number for the motion D_0023BE58's first layer holds: 3, 4, 2 (0xD2 to 0xD4), 5 (0xCA),
   else 0.
   Both games. */
s32 func_0055F500(void) {
    s32 r;

    switch ((u16)D_0023BE58->layers[0].motion) {
    case 0xD2:
        r = 3;
        break;
    case 0xD3:
        r = 4;
        break;
    case 0xD4:
        r = 2;
        break;
    case 0xCA:
        r = 5;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}

/* Starts motion on o with blend frames: single-layer sets with a compatible node layout clear the motion's part ids,
   bind layer 0, restore the part ids and clamp loop start to 0; incompatible single-layer sets bind the whole model;
   multi-layer sets configure each layer in set[0]..set[0]+set[1]-1 and record its loop info.
   Both games. */
/* match: -O4 schedules the motion-bank index arithmetic and loop register assignment in the original order. */
#pragma push
#pragma optimization_level 4
void Motion_StartWithLayout(f32 blend, DrawObjFull *o, s64 motion) {
    u8 *set = o->motions[0];
    s16 m;
    u16 id;
    u8 i;

    if (o->flags & 2) {
        o->flags &= ~2;
        blend = 0.0f;
    }
    if (set[1] == 1) {
        if (Motion_IsLayoutCompatible((Thing *)o, motion)) {
            func_005A1680((Thing *)o, motion);
            configure_actor_animation_track_candidate(o, set, (s16)motion, 0, 0.0f, blend);
            restore_model_node_track_ids_from_kind_table((Thing *)o);
            m = (s16)motion;
            if (m & 0x8000) {
                id = *(u16 *)((u8 *)((((m & 0x7FFF) / 100) * 200 + (m & 0x7FFF) % 100) << 1) + (s32)set + sizeof(u32));
            } else {
                id = *(u16 *)((u8 *)(((m / 100) * 200 + (m % 100) * set[1] - set[0]) << 1) + (s32)set + sizeof(u32));
            }
            o->motionTracks[0].restart = flGetMotionSetLoopInfo(id, &o->motionTracks[0].unk8);
            if (o->motionTracks[0].unk8 < 0.0f) {
                o->motionTracks[0].unk8 = 0.0f;
            }
        } else {
            bind_primary_whole_model_motion_with_frame_blend_flags_and_initial_root_delta(
                o, ((MotionSetSlots *)set)->slots, (s16)motion, 0.0f, blend);
            return;
        }
    } else {
        for (i = 0; i < set[1]; i++) {
            configure_actor_animation_track_candidate(o, set, (s16)motion, set[0] + i, 0.0f, blend);
            if ((s16)motion & 0x8000) {
                id = *(u16 *)((s32)set + (((((s16)motion & 0x7FFF) / 100) * 200 + ((s16)motion & 0x7FFF) % 100) << 1) +
                              sizeof(u32));
            } else {
                id = *(u16 *)((s32)set + ((((s16)motion / 100) * 200 + ((s16)motion % 100) * set[1] + i) << 1) +
                              sizeof(u32));
            }
            o->motionTracks[set[0] + i].restart = flGetMotionSetLoopInfo(id, &o->motionTracks[set[0] + i].unk8);
            if (o->motionTracks[set[0] + i].unk8 < 0.0f) {
                o->motionTracks[set[0] + i].unk8 = 0.0f;
            }
        }
    }
}
#pragma pop

/* Steps o's motion by tick: single-layer sets with a compatible node layout advance layer 0 while its part track ids
   are cleared and restored; incompatible single-layer sets advance with root-motion wrap accumulation; multi-layer sets
   advance layers set[0]+1..set[0]+set[1]-1 and return layer set[0]'s result.
   Both games. */
s8 Motion_StepWithLayout(f32 tick, DrawObjFull *o) {
    u8 *set = o->motions[0];
    s8 done;
    u32 i;

    if (set[1] == 1) {
        if (Motion_IsLayoutCompatible((Thing *)o, (s16)o->motionTracks[0].motion)) {
            func_005A1680((Thing *)o, (s16)o->motionTracks[0].motion);
            done = advance_actor_animation_track_and_extract_motion_candidate(o, 0, tick);
            restore_model_node_track_ids_from_kind_table((Thing *)o);
            return done;
        }
        return tick_primary_animation_and_accumulate_root_motion_across_wrap_boundary(o, tick);
    }
    for (i = set[0] + 1; i < (u32)(set[0] + set[1]); i++) {
        advance_actor_animation_track_and_extract_motion_candidate(o, i, tick);
    }
    return advance_actor_animation_track_and_extract_motion_candidate(o, set[0], tick);
}
