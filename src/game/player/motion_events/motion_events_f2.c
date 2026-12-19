// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > player > motion events > motion_events_f2.c */
/* Sounds, attacks and effects that go with each character motion. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "item.h"

void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void emit_position_audio_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void Actor_SoundAtFrame(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void func_0056B5B0(s32 frame, DrawObjFull *o, s32 a, f32 *pos, s32 b, f32 scale, f32 speed);
void spawn_node41_effect_on_bank_one_animation_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void func_0056AD50(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void update_held_item(DrawObjFull *o);

/* Plays the footsteps, sounds, attacks and effects of the largest group of motions (0xA9 to 0x39E).
   File 2 only. */
void MotionEvents_005755B0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0xA9:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(98, o, 0, 0, speed);
        Actor_SoundAtFrame(126, o, 0, 0, speed);
        break;
    case 0xAC:
        Actor_SoundAtFrame(29, o, 0, 0, speed);
        Actor_SoundAtFrame(50, o, 0, 0, speed);
        break;
    case 0xAD:
        Actor_SoundAtFrame(39, o, 0, 0, speed);
        Actor_SoundAtFrame(72, o, 0, 0, speed);
        Actor_SoundAtFrame(113, o, 0, 0, speed);
        Actor_SoundAtFrame(150, o, 0, 0, speed);
        break;
    case 0xAE:
        Actor_SoundAtFrame(12, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(104, o, 0, 0, speed);
        Actor_SoundAtFrame(141, o, 0, 0, speed);
        break;
    case 0xB9:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        Actor_SoundAtFrame(42, o, 0, 0, speed);
        break;
    case 0xBC:
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        break;
    case 0xBD:
        Actor_SoundAtFrame(6, o, 0, 0, speed);
        Actor_SoundAtFrame(51, o, 0, 0, speed);
        Actor_SoundAtFrame(84, o, 0, 0, speed);
        Actor_SoundAtFrame(134, o, 0, 0, speed);
        break;
    case 0xBE:
        Actor_SoundAtFrame(55, o, 0, 0, speed);
        Actor_SoundAtFrame(82, o, 0, 0, speed);
        Actor_SoundAtFrame(134, o, 0, 0, speed);
        Actor_SoundAtFrame(163, o, 0, 0, speed);
        break;
    case 0xF2:
        MotEvent_Effect(26, o, 0, 12, 1, speed);
        break;
    case 0xF3:
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Attack(10, o, 0, 122, speed);
        break;
    case 0xD8:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        break;
    case 0xD9:
        Actor_SoundAtFrame(23, o, 0, 0, speed);
        break;
    case 0xF5:
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(66, o, 0, 0, speed);
        break;
    case 0xF6:
        Actor_SoundAtFrame(36, o, 0, 0, speed);
        Actor_SoundAtFrame(74, o, 0, 0, speed);
        Actor_SoundAtFrame(110, o, 0, 0, speed);
        Actor_SoundAtFrame(162, o, 0, 0, speed);
        MotEvent_Sound(20, o, 0, 21, speed);
        MotEvent_Attack(20, o, 0, 201, speed);
        MotEvent_Sound(42, o, 0, 21, speed);
        MotEvent_Attack(42, o, 0, 202, speed);
        break;
    case 0x160:
        Actor_SoundAtFrame(22, o, 0, 0, speed);
        Actor_SoundAtFrame(54, o, 0, 0, speed);
        break;
    case 0x161:
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        Actor_SoundAtFrame(140, o, 0, 0, speed);
        break;
    case 0x162:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        break;
    case 0x164:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(18, o, 0, 0, speed);
        Actor_SoundAtFrame(33, o, 0, 0, speed);
        break;
    case 0x169:
        Actor_SoundAtFrame(22, o, 0, 0, speed);
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(54, o, 0, 0, speed);
        Actor_SoundAtFrame(82, o, 0, 0, speed);
        break;
    case 0x16D:
        Actor_SoundAtFrame(35, o, 0, 0, speed);
        Actor_SoundAtFrame(288, o, 0, 0, speed);
        break;
    case 0x16E:
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(230, o, 0, 0, speed);
        break;
    case 0x185:
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        Actor_SoundAtFrame(36, o, 0, 0, speed);
        break;
    case 0x186:
        Actor_SoundAtFrame(24, o, 0, 0, speed);
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        break;
    case 0x18D:
        MotEvent_Effect(20, o, 8, 0, 0, speed);
        break;
    case 0x1B5:
        Actor_SoundAtFrame(8, o, 0, 0, speed);
        Actor_SoundAtFrame(23, o, 0, 0, speed);
        break;
    case 0x1B8:
        Actor_SoundAtFrame(12, o, 0, 0, speed);
        Actor_SoundAtFrame(32, o, 0, 0, speed);
        break;
    case 0x1BD:
        Actor_SoundAtFrame(32, o, 0, 0, speed);
        Actor_SoundAtFrame(46, o, 0, 0, speed);
        break;
    case 0x1BE:
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        Actor_SoundAtFrame(36, o, 0, 0, speed);
        break;
    case 0x1F4:
        Actor_SoundAtFrame(2, o, 2, 0, speed);
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(37, o, 0, 0, speed);
        break;
    case 0x34B:
        Actor_SoundAtFrame(0, o, 2, 0, speed);
        break;
    case 0x2E6:
        Actor_SoundAtFrame(22, o, 0, 0, speed);
        Actor_SoundAtFrame(34, o, 0, 0, speed);
        Actor_SoundAtFrame(88, o, 2, 0, speed);
        break;
    case 0x2E7:
        Actor_SoundAtFrame(28, o, 0, 0, speed);
        Actor_SoundAtFrame(48, o, 0, 0, speed);
        break;
    case 0x2E8:
        Actor_SoundAtFrame(21, o, 0, 0, speed);
        break;
    case 0x2E9:
        Actor_SoundAtFrame(218, o, 0, 0, speed);
        MotEvent_Sound(96, o, 0, 6, speed);
        break;
    case 0x2EA:
        Actor_SoundAtFrame(62, o, 0, 0, speed);
        Actor_SoundAtFrame(155, o, 0, 0, speed);
        break;
    case 0x2EB:
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(166, o, 0, 0, speed);
        break;
    case 0x2EC:
        Actor_SoundAtFrame(86, o, 0, 0, speed);
        Actor_SoundAtFrame(172, o, 0, 0, speed);
        break;
    case 0x2ED:
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        Actor_SoundAtFrame(150, o, 0, 0, speed);
        break;
    case 0x2EE:
        Actor_SoundAtFrame(0, o, 0, 0, speed);
        Actor_SoundAtFrame(65, o, 0, 0, speed);
        Actor_SoundAtFrame(140, o, 0, 0, speed);
        break;
    case 0x2EF:
        Actor_SoundAtFrame(90, o, 0, 0, speed);
        break;
    case 0x2F0:
        Actor_SoundAtFrame(32, o, 0, 0, speed);
        break;
    case 0x2F1:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        break;
    case 0x2F2:
        Actor_SoundAtFrame(26, o, 0, 0, speed);
        break;
    case 0x2F3:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        break;
    case 0x2F5:
        Actor_SoundAtFrame(78, o, 0, 0, speed);
        Actor_SoundAtFrame(136, o, 0, 0, speed);
        break;
    case 0x2F6:
        Actor_SoundAtFrame(18, o, 0, 0, speed);
        break;
    case 0x2F7:
        Actor_SoundAtFrame(16, o, 0, 0, speed);
        break;
    case 0x2F9:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        break;
    case 0x2FA:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        break;
    case 0x2F8:
        Actor_SoundAtFrame(14, o, 0, 0, speed);
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        Actor_SoundAtFrame(30, o, 0, 0, speed);
        break;
    case 0x2FE:
        Actor_SoundAtFrame(54, o, 0, 0, speed);
        Actor_SoundAtFrame(60, o, 0, 0, speed);
        break;
    case 0x2FF:
        MotEvent_Sound(130, o, 0, 6, speed);
        break;
    case 0x318:
        Actor_SoundAtFrame(72, o, 0, 0, speed);
        Actor_SoundAtFrame(96, o, 0, 0, speed);
        Actor_SoundAtFrame(125, o, 0, 0, speed);
        break;
    case 0x319:
        Actor_SoundAtFrame(60, o, 0, 0, speed);
        Actor_SoundAtFrame(63, o, 0, 0, speed);
        break;
    case 0x352:
        emit_position_audio_event_on_frame_crossing_candidate(32, o, 50, speed);
        break;
    case 0x355:
        Actor_SoundAtFrame(25, o, 0, 0, speed);
        break;
    case 0x357:
        Actor_SoundAtFrame(25, o, 0, 0, speed);
        break;
    case 0x358:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        break;
    case 0x35B:
        Actor_SoundAtFrame(28, o, 0, 0, speed);
        break;
    case 0x35F:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        break;
    case 0x394:
        emit_position_audio_event_on_frame_crossing_candidate(68, o, 63, speed);
        break;
    case 0x395:
        emit_position_audio_event_on_frame_crossing_candidate(0, o, 63, speed);
        break;
    case 0x39E:
        Actor_SoundAtFrame(6, o, 0, 0, speed);
        break;
    }
}

/* Plays the footsteps, sounds, attacks and effects of the motions 4 to 0x20 and their second set, 0x32 higher.
   File 2 only. */
void MotionEvents_005764C0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x4:
    case 0x36:
        MotEvent_Sound(26, o, 2, 3, speed);
        MotEvent_Attack(28, o, 0, 122, speed);
        break;
    case 0x5:
    case 0x37:
        MotEvent_Effect(142, o, 1, 0, 0, speed);
        MotEvent_Attack(144, o, 0, 122, speed);
        break;
    case 0x6:
    case 0x38:
        Actor_SoundAtFrame(76, o, 2, 0, speed);
        break;
    case 0x7:
    case 0x39:
        MotEvent_Sound(60, o, 2, 3, speed);
        MotEvent_Attack(70, o, 0, 124, speed);
        break;
    case 0x8:
    case 0x3A:
        MotEvent_Effect(100, o, 1, 0, 0, speed);
        MotEvent_Attack(102, o, 0, 124, speed);
        break;
    case 0x9:
    case 0x3B:
        MotEvent_Effect(66, o, 0, 17, 3, speed);
        break;
    case 0xB:
    case 0x3D:
        MotEvent_Sound(38, o, 2, 3, speed);
        MotEvent_Attack(40, o, 0, 123, speed);
        break;
    case 0xC:
    case 0x3E:
        MotEvent_Effect(142, o, 1, 0, 0, speed);
        MotEvent_Attack(144, o, 0, 123, speed);
        break;
    case 0xD:
    case 0x3F:
        Actor_SoundAtFrame(86, o, 2, 0, speed);
        break;
    case 0x10:
    case 0x42:
        MotEvent_Sound(60, o, 2, 3, speed);
        break;
    case 0x11:
    case 0x43:
        MotEvent_Sound(70, o, 2, 3, speed);
        break;
    case 0x12:
    case 0x44:
        MotEvent_Effect(26, o, 0, 12, 1, speed);
        break;
    case 0x13:
    case 0x45:
        MotEvent_Effect(26, o, 0, 16, 1, speed);
        break;
    case 0x14:
    case 0x46:
        MotEvent_Effect(38, o, 0, 12, 2, speed);
        break;
    case 0x15:
    case 0x47:
        MotEvent_Effect(38, o, 0, 16, 2, speed);
        break;
    case 0x1A:
    case 0x4C:
        MotEvent_Effect(21, o, 0, 5, 4, speed);
        MotEvent_Effect(37, o, 0, 5, 4, speed);
        MotEvent_Effect(52, o, 0, 5, 4, speed);
        MotEvent_Effect(69, o, 0, 5, 4, speed);
        break;
    case 0x1E:
    case 0x50:
        MotEvent_Effect(38, o, 0, 12, 2, speed);
        break;
    case 0x20:
    case 0x52:
        MotEvent_Effect(26, o, 0, 12, 1, speed);
        break;
    }
}

/* Plays the footsteps, sounds and effects of the motions 2 to 6 and their second set, 0x32 higher.
   File 2 only. */
void MotionEvents_00576BA0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        break;
    case 0x2:
    case 0x34:
        Actor_SoundAtFrame(10, o, 0, 0, speed);
        MotEvent_Effect(10, o, 7, 0, 0, speed);
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        Actor_SoundAtFrame(70, o, 0, 0, speed);
        MotEvent_Effect(70, o, 7, 0, 0, speed);
        Actor_SoundAtFrame(100, o, 0, 0, speed);
        Actor_SoundAtFrame(140, o, 0, 0, speed);
        MotEvent_Sound(32, o, 2, 1, speed);
        break;
    case 0x3:
    case 0x35:
        Actor_SoundAtFrame(30, o, 0, 0, speed);
        MotEvent_Effect(30, o, 7, 0, 0, speed);
        break;
    case 0x4:
    case 0x36:
        MotEvent_Effect(21, o, 0, 5, 4, speed);
        MotEvent_Effect(37, o, 0, 5, 4, speed);
        MotEvent_Effect(52, o, 0, 5, 4, speed);
        MotEvent_Effect(69, o, 0, 5, 4, speed);
        break;
    case 0x5:
    case 0x37:
        MotEvent_Sound(0, o, 2, 1, speed);
        break;
    case 0x6:
    case 0x38:
        MotEvent_Sound(60, o, 2, 3, speed);
        break;
    }
}

/* Plays the footsteps and effects of the motions 1 and 2 and their second set, 0x32 higher. MotionEvents_005777D0 and
   MotionEvents_00578530 play the same schedule.
   File 2 only. */
void MotionEvents_00576FC0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        Actor_SoundAtFrame(60, o, 0, 0, speed);
        Actor_SoundAtFrame(80, o, 0, 0, speed);
        Actor_SoundAtFrame(216, o, 2, 0, speed);
        Actor_SoundAtFrame(260, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(216, o, 0, speed);
        break;
    case 0x2:
    case 0x34:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        Actor_SoundAtFrame(68, o, 0, 0, speed);
        Actor_SoundAtFrame(88, o, 0, 0, speed);
        Actor_SoundAtFrame(212, o, 2, 0, speed);
        Actor_SoundAtFrame(254, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(212, o, 0, speed);
        break;
    }
}

/* Plays the footsteps, sounds and effects of the motions 1 to 6 and their second set, 0x32 higher; motion 3 also drops
   an effect at the character's position.
   File 2 only. */
void MotionEvents_005775B0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        Actor_SoundAtFrame(6, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(6, o, 0, speed);
        break;
    case 0x2:
    case 0x34:
        Actor_SoundAtFrame(6, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(6, o, 0, speed);
        break;
    case 0x3:
    case 0x35:
        Actor_SoundAtFrame(158, o, 2, 0, speed);
        func_0056B5B0(152, o, 146, o->pos, 0, 1.0f, speed);
        MotEvent_Sound(40, o, 0, 5, speed);
        MotEvent_Effect(154, o, 0, 21, 0, speed);
        MotEvent_Effect(156, o, 0, 24, 0, speed);
        MotEvent_Effect(158, o, 0, 26, 0, speed);
        break;
    case 0x5:
    case 0x6:
        Actor_SoundAtFrame(22, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(22, o, 0, speed);
        break;
    case 0x37:
    case 0x38:
        Actor_SoundAtFrame(24, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(24, o, 0, speed);
        break;
    }
}

/* Plays the footsteps and effects of the motions 1 and 2 and their second set, 0x32 higher. MotionEvents_00576FC0 and
   MotionEvents_00578530 play the same schedule.
   File 2 only. */
void MotionEvents_005777D0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        Actor_SoundAtFrame(60, o, 0, 0, speed);
        Actor_SoundAtFrame(80, o, 0, 0, speed);
        Actor_SoundAtFrame(216, o, 2, 0, speed);
        Actor_SoundAtFrame(260, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(216, o, 0, speed);
        break;
    case 0x2:
    case 0x34:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        Actor_SoundAtFrame(68, o, 0, 0, speed);
        Actor_SoundAtFrame(88, o, 0, 0, speed);
        Actor_SoundAtFrame(212, o, 2, 0, speed);
        Actor_SoundAtFrame(254, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(212, o, 0, speed);
        break;
    }
}

/* Plays the footsteps and effects of the motions 1 to 3 and their second set, 0x32 higher.
   File 2 only. */
void MotionEvents_00577C20(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 10, 1, speed);
        MotEvent_Effect(60, o, 0, 11, 1, speed);
        MotEvent_Effect(70, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        MotEvent_Effect(110, o, 0, 10, 1, speed);
        MotEvent_Effect(170, o, 0, 11, 1, speed);
        MotEvent_Effect(180, o, 0, 10, 1, speed);
        MotEvent_Effect(210, o, 0, 11, 1, speed);
        MotEvent_Effect(220, o, 0, 10, 1, speed);
        MotEvent_Effect(270, o, 0, 11, 1, speed);
        MotEvent_Effect(280, o, 0, 11, 1, speed);
        MotEvent_Effect(290, o, 0, 10, 1, speed);
        MotEvent_Effect(300, o, 0, 11, 1, speed);
        MotEvent_Effect(310, o, 0, 10, 1, speed);
        MotEvent_Effect(320, o, 0, 10, 1, speed);
        MotEvent_Effect(330, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(50, o, 0, 0, speed);
        Actor_SoundAtFrame(94, o, 0, 0, speed);
        Actor_SoundAtFrame(158, o, 0, 0, speed);
        Actor_SoundAtFrame(202, o, 0, 0, speed);
        Actor_SoundAtFrame(326, o, 2, 0, speed);
        Actor_SoundAtFrame(360, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(326, o, 0, speed);
        break;
    case 0x2:
        Actor_SoundAtFrame(14, o, 0, 0, speed);
        Actor_SoundAtFrame(38, o, 0, 0, speed);
        break;
    case 0x3:
        Actor_SoundAtFrame(14, o, 0, 0, speed);
        Actor_SoundAtFrame(38, o, 0, 0, speed);
        break;
    case 0x33:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 10, 1, speed);
        MotEvent_Effect(60, o, 0, 11, 1, speed);
        MotEvent_Effect(70, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        MotEvent_Effect(110, o, 0, 10, 1, speed);
        MotEvent_Effect(170, o, 0, 11, 1, speed);
        MotEvent_Effect(180, o, 0, 10, 1, speed);
        MotEvent_Effect(210, o, 0, 11, 1, speed);
        MotEvent_Effect(220, o, 0, 10, 1, speed);
        MotEvent_Effect(270, o, 0, 11, 1, speed);
        MotEvent_Effect(280, o, 0, 11, 1, speed);
        MotEvent_Effect(290, o, 0, 10, 1, speed);
        MotEvent_Effect(300, o, 0, 11, 1, speed);
        MotEvent_Effect(310, o, 0, 10, 1, speed);
        MotEvent_Effect(320, o, 0, 10, 1, speed);
        MotEvent_Effect(330, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        Actor_SoundAtFrame(122, o, 0, 0, speed);
        Actor_SoundAtFrame(212, o, 0, 0, speed);
        Actor_SoundAtFrame(262, o, 0, 0, speed);
        Actor_SoundAtFrame(278, o, 0, 0, speed);
        Actor_SoundAtFrame(336, o, 2, 0, speed);
        Actor_SoundAtFrame(354, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(336, o, 0, speed);
        break;
    case 0x34:
        Actor_SoundAtFrame(20, o, 0, 0, speed);
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        break;
    case 0x35:
        Actor_SoundAtFrame(18, o, 0, 0, speed);
        Actor_SoundAtFrame(32, o, 0, 0, speed);
        break;
    }
}

/* Plays the footstep schedule of the four paired motions 1/0x33, 2/0x34, 3/0x35 and 4/0x36.
   File 2 only. */
void MotionEvents_00578280(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        Actor_SoundAtFrame(262, o, 2, 0, speed);
        Actor_SoundAtFrame(318, o, 2, 0, speed);
        break;
    case 0x2:
    case 0x34:
        Actor_SoundAtFrame(242, o, 2, 0, speed);
        Actor_SoundAtFrame(340, o, 2, 0, speed);
        break;
    case 0x3:
    case 0x35:
        Actor_SoundAtFrame(22, o, 2, 0, speed);
        break;
    case 0x4:
    case 0x36:
        Actor_SoundAtFrame(22, o, 2, 0, speed);
        break;
    }
}

/* Plays the footsteps, sounds and effects of the motions 1, 7, 9 and 0xA and their second set, 0x32 higher.
   File 2 only. */
void MotionEvents_005783B0(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        MotEvent_Sound(0, o, 2, 1, speed);
        Actor_SoundAtFrame(6, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(6, o, 0, speed);
        break;
    case 0x5:
    case 0x37:
    case 0x6:
    case 0x38:
        break;
    case 0x7:
    case 0x39:
        MotEvent_Sound(60, o, 2, 3, speed);
        break;
    case 0x9:
    case 0xA:
        Actor_SoundAtFrame(22, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(22, o, 0, speed);
        break;
    case 0x3B:
    case 0x3C:
        Actor_SoundAtFrame(24, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(24, o, 0, speed);
        break;
    }
}

/* Plays the footsteps and effects of the motions 1 and 2 and their second set, 0x32 higher. MotionEvents_00576FC0 and
   MotionEvents_005777D0 play the same schedule.
   File 2 only. */
void MotionEvents_00578530(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x1:
    case 0x33:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(40, o, 0, 0, speed);
        Actor_SoundAtFrame(60, o, 0, 0, speed);
        Actor_SoundAtFrame(80, o, 0, 0, speed);
        Actor_SoundAtFrame(216, o, 2, 0, speed);
        Actor_SoundAtFrame(260, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(216, o, 0, speed);
        break;
    case 0x2:
    case 0x34:
        MotEvent_Effect(0, o, 0, 11, 1, speed);
        MotEvent_Effect(10, o, 0, 11, 1, speed);
        MotEvent_Effect(20, o, 0, 10, 1, speed);
        MotEvent_Effect(40, o, 0, 11, 1, speed);
        MotEvent_Effect(60, o, 0, 10, 1, speed);
        MotEvent_Effect(80, o, 0, 10, 1, speed);
        MotEvent_Effect(100, o, 0, 11, 1, speed);
        Actor_SoundAtFrame(44, o, 0, 0, speed);
        Actor_SoundAtFrame(68, o, 0, 0, speed);
        Actor_SoundAtFrame(88, o, 0, 0, speed);
        Actor_SoundAtFrame(212, o, 2, 0, speed);
        Actor_SoundAtFrame(254, o, 2, 0, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(212, o, 0, speed);
        break;
    }
}

/* Motion 0x65B: does the held item's work at frame 174.
   File 2 only. */
void motion_event_callback_5a09d0_no_op(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0x65B:
        if (animation_event_crosses_frame_candidate_00543460(o, 1, 174.0f, speed) != 0) {
            update_held_item(o);
        }
        break;
    case 0:
        break;
    }
}

/* Motion 0x660, at frame 0x1A: a player character plays sound 0xA or 0xB, any other character sound 3 of bank 13.
   File 2 only. */
void motion_event_callback_5a0a20_no_op(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0:
        break;
    case 0x660:
        if (o->type == 0) {
            MotEvent_Sound(0x1A, o, 2, 0xA, speed);
        } else {
            func_0056AD50(0x1A, o, 0, 3, speed);
        }
        break;
    }
}
