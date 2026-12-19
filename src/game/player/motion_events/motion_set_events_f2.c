/* FILE 2 ONLY | game > player > motion events > motion_set_events_f2.c */
/* File 2's motion events for the characters' motion sets 0 and 1: the sounds, attacks and effects that go with each
   motion a character plays.

   dispatch_actor_ce_effect (motion_events.c) calls Char_PlayMotionSet0Events for set 0 and Char_PlayMotionSet1Events
   for set 1 (the set is the character's motionSourceArg). Each looks at the motion number playing on layer 0, then
   on layer 1, and for each listed motion makes calls like (frame, character, what, extra, speed). A call acts only
   on the frame the animation crosses: Actor_SoundAtFrame is a footstep or sound on layer 1's animation,
   func_0056AC10 the same on layer 0's, func_0056AD50 plays a sound or one of n from a base sound, MotEvent_Attack is
   the hit of an attack, MotEvent_Effect an effect. After the cases both end with the pass for the motions the two
   sets share (MotionEvents_005755B0).

   The two functions are about 1,200 lines of switch cases each and nothing else. The numbers are motion ids, frames
   and sound ids from the game's own data; no table of them is known, so they stay numbers. File 1's versions are in
   motion_events.c.

   Reading a case. The comment over each case says what its calls do, counted from the calls; "Same events as motion
   X" marks a case whose calls match an earlier case of the same switch; "No events of its own" is a motion that only
   gets the shared pass. Frames are animation frames in hex.
   - Actor_SoundAtFrame(frame, t, kind, bone, speed): the step sound. Kind 0 picks sound 0 or 1 at random, kind 1
     picks 2 or 3, kind 2 plays 4, kind 3 plays 5, kind 4 picks 6 or 7 (a player character's own offset is added);
     bone 0 is the character's position, else the number of the model bone the sound comes from (6, 8 or 9 here).
     func_0056AC10 is the same on layer 0's animation.
   - MotEvent_Sound(frame, t, n, base, speed): sound `base`, or one of n from it at random. The 52 cases that test
     `t->unk2 == 0` (the actor's type; 0 is a player character) play MotEvent_Sound for those, and the fixed sound
     of bank 13 through func_0056AD50 for every other type.
   - MotEvent_Attack(frame, t, what, 0, speed): what 1 is the weapon's hit, 2 fires a shot, 3 sets the hit flag.
   - MotEvent_Effect(frame, t, kind, b, c, speed): an effect of that kind (3 to 6 appear here); b and c are its
     arguments (kind 6 takes b 0x41, 0x42, 0x81 or 0x82). */

#include "common.h"
#include "motionbank.h"

/* Motion events of the characters' motion set 0: the footsteps, sounds, attacks and effects of layer 0's motion,
   then of layer 1's, then the events sets 0 and 1 share.
   File 2 only. */
void Char_PlayMotionSet0Events(BankMotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    /* 2 step sounds on layer 0's animation. */
    case 0xA0:
        func_0056AC10(0xE, t, 0, 0, speed);
        func_0056AC10(0x2E, t, 0, 0, speed);
        break;
    /* Same events as motion 0xA0. */
    case 0xA1:
        func_0056AC10(0xE, t, 0, 0, speed);
        func_0056AC10(0x2E, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xA2:
        func_0056AC10(0x18, t, 0, 0, speed);
        func_0056AC10(0x34, t, 0, 0, speed);
        break;
    /* Same events as motion 0xA2. */
    case 0xA3:
        func_0056AC10(0x18, t, 0, 0, speed);
        func_0056AC10(0x34, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xA4:
        func_0056AC10(0x12, t, 0, 0, speed);
        func_0056AC10(0x32, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xA5:
        func_0056AC10(0x28, t, 0, 0, speed);
        func_0056AC10(0x46, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xA6:
        func_0056AC10(0x1E, t, 0, 0, speed);
        func_0056AC10(0x3E, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xA7:
        func_0056AC10(0x24, t, 0, 0, speed);
        func_0056AC10(0x40, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xAF:
        func_0056AC10(1, t, 0, 0, speed);
        func_0056AC10(0x1F, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xB0:
        func_0056AC10(0x19, t, 0, 0, speed);
        func_0056AC10(0x41, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x11F:
        func_0056AC10(0xE, t, 0, 0, speed);
        func_0056AC10(0x48, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x120:
        func_0056AC10(0x2C, t, 0, 0, speed);
        func_0056AC10(0x50, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x121:
        func_0056AC10(0x2C, t, 0, 0, speed);
        func_0056AC10(0x5E, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x122:
        func_0056AC10(0x32, t, 0, 0, speed);
        func_0056AC10(0x5C, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x17A:
        func_0056AC10(0x12, t, 0, 0, speed);
        func_0056AC10(0x24, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x17B:
        func_0056AC10(4, t, 0, 0, speed);
        func_0056AC10(0xA, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x1A2:
        func_0056AC10(0x20, t, 0, 0, speed);
        func_0056AC10(0x30, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x1A3:
        func_0056AC10(0x12, t, 0, 0, speed);
        func_0056AC10(0x20, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x260:
        func_0056AC10(0x24, t, 0, 0, speed);
        func_0056AC10(0x54, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x261:
        func_0056AC10(0x38, t, 0, 0, speed);
        func_0056AC10(0x70, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x262:
        func_0056AC10(0x1A, t, 0, 0, speed);
        func_0056AC10(0x52, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x26C:
        func_0056AC10(0x1E, t, 0, 0, speed);
        func_0056AC10(0x50, t, 0, 0, speed);
        break;
    }

    switch ((u16)t->layers[1].motion) {
    /* 3 step sounds, 3 effects of kind 6. */
    case 0x65:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x46, t, 0, 0, speed);
        Actor_SoundAtFrame(0x74, t, 0, 0, speed);
        MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x74, t, 6, 0x81, 0, speed);
        break;
    /* 4 step sounds, 4 effects of kind 6. */
    case 0x66:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x46, t, 0, 0, speed);
        Actor_SoundAtFrame(0x72, t, 0, 0, speed);
        Actor_SoundAtFrame(0xA0, t, 0, 0, speed);
        MotEvent_Effect(0x1C, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, t, 6, 0x42, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound, 2 effects of kind 6. */
    case 0x67:
        Actor_SoundAtFrame(0x1E, t, 1, 0, speed);
        Actor_SoundAtFrame(0x36, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x2A, t, 2, 8, speed);
        } else {
            func_0056AD50(0x2A, t, 0, 2, speed);
        }
        MotEvent_Effect(0x1E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, t, 6, 0x82, 0, speed);
        break;
    /* 2 step sounds (kind 1). */
    case 0x68:
        Actor_SoundAtFrame(8, t, 1, 0, speed);
        Actor_SoundAtFrame(0x18, t, 1, 0, speed);
        break;
    /* 2 step sounds, 2 effects of kind 6. */
    case 0x7C:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x56, t, 0, 0, speed);
        MotEvent_Effect(0x1C, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x56, t, 6, 0x82, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound, 2 effects of kind 6. */
    case 0x7D:
        Actor_SoundAtFrame(0x1A, t, 1, 0, speed);
        Actor_SoundAtFrame(0x32, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 2, speed);
        }
        MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, t, 6, 0x82, 0, speed);
        break;
    /* 4 step sounds, 4 effects of kind 6. */
    case 0x7E:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x66, t, 0, 0, speed);
        Actor_SoundAtFrame(0x96, t, 0, 0, speed);
        MotEvent_Effect(0x10, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x3C, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x66, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x96, t, 6, 0x42, 0, speed);
        break;
    /* 2 step sounds (kind 1). */
    case 0x7F:
        Actor_SoundAtFrame(0, t, 1, 0, speed);
        Actor_SoundAtFrame(0x14, t, 1, 0, speed);
        break;
    /* 1 random-pick sound. */
    case 0x83:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x40, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x40, t, 0, 3, speed);
        }
        break;
    /* 1 random-pick sound. */
    case 0x84:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1C, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x1C, t, 0, 3, speed);
        }
        break;
    /* 1 step sound. */
    case 0x85:
        Actor_SoundAtFrame(0xA, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x86:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        break;
    /* 4 step sounds (kind 0/3), 1 random-pick sound. */
    case 0x87:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x52, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3C, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x5C, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x5C, t, 0, 3, speed);
        }
        Actor_SoundAtFrame(0x68, t, 3, 0, speed);
        break;
    /* 2 step sounds (kind 0/3), 1 random-pick sound. */
    case 0x88:
        Actor_SoundAtFrame(0x2A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2C, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x70, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x70, t, 0, 3, speed);
        }
        break;
    /* 4 step sounds (kind 0/3), 1 random-pick sound. */
    case 0x89:
        Actor_SoundAtFrame(0x30, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x6C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x58, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x7E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x7E, t, 0, 2, speed);
        }
        break;
    /* 1 step sound, 1 random-pick sound. */
    case 0x8A:
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x32, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x32, t, 0, 3, speed);
        }
        break;
    /* Same events as motion 0x8A. */
    case 0x8B:
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x32, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x32, t, 0, 3, speed);
        }
        break;
    /* 2 step sounds. */
    case 0x92:
        Actor_SoundAtFrame(0x2A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4C, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x8D:
        Actor_SoundAtFrame(0xA, t, 0, 0, speed);
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        break;
    /* 1 step sound (kind 3), 1 random-pick sound. */
    case 0x8E:
        Actor_SoundAtFrame(0x50, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x36, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x36, t, 0, 3, speed);
        }
        break;
    /* 1 step sound (kind 3), 1 random-pick sound. */
    case 0x8F:
        Actor_SoundAtFrame(8, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0xA, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0xA, t, 0, 3, speed);
        }
        break;
    /* 2 step sounds. */
    case 0x95:
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        Actor_SoundAtFrame(0x32, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 2). */
    case 0x99:
        Actor_SoundAtFrame(0x5C, t, 2, 0, speed);
        Actor_SoundAtFrame(0xBA, t, 2, 0, speed);
        break;
    /* 3 step sounds (kind 0/2). */
    case 0x9A:
        Actor_SoundAtFrame(0x30, t, 2, 0, speed);
        Actor_SoundAtFrame(0x5E, t, 2, 0, speed);
        Actor_SoundAtFrame(0x7E, t, 0, 0, speed);
        break;
    /* No events of its own. */
    case 0x9C:
        break;
    /* No events of its own. */
    case 0x9F:
        break;
    /* 2 step sounds. */
    case 0xC1:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x5E, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0xC2:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x86, t, 0, 0, speed);
        break;
    /* Same events as motion 0x86. */
    case 0xD5:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        break;
    /* 1 step sound, 3 weapon hits, 2 hit flag sets, 1 sound by id. */
    case 0xD7:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 0, speed);
        MotEvent_Attack(0x12, t, 1, 0, speed);
        MotEvent_Attack(0x28, t, 3, 0, speed);
        MotEvent_Attack(0x2A, t, 1, 0, speed);
        MotEvent_Attack(0x40, t, 3, 0, speed);
        MotEvent_Attack(0x42, t, 1, 0, speed);
        break;
    /* 3 weapon hits, 2 hit flag sets, 1 sound by id. */
    case 0xFC:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 0, speed);
        MotEvent_Attack(0x12, t, 1, 0, speed);
        MotEvent_Attack(0x28, t, 3, 0, speed);
        MotEvent_Attack(0x2A, t, 1, 0, speed);
        MotEvent_Attack(0x40, t, 3, 0, speed);
        MotEvent_Attack(0x42, t, 1, 0, speed);
        break;
    /* Same events as motion 0xFC. */
    case 0xFD:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 0, speed);
        MotEvent_Attack(0x12, t, 1, 0, speed);
        MotEvent_Attack(0x28, t, 3, 0, speed);
        MotEvent_Attack(0x2A, t, 1, 0, speed);
        MotEvent_Attack(0x40, t, 3, 0, speed);
        MotEvent_Attack(0x42, t, 1, 0, speed);
        break;
    /* Same events as motion 0x86. */
    case 0xE3:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        break;
    /* 5 step sounds. */
    case 0xE7:
        Actor_SoundAtFrame(2, t, 0, 0, speed);
        Actor_SoundAtFrame(0x29, t, 0, 0, speed);
        Actor_SoundAtFrame(0x49, t, 0, 0, speed);
        Actor_SoundAtFrame(0x74, t, 0, 0, speed);
        Actor_SoundAtFrame(0xBE, t, 0, 0, speed);
        break;
    /* 6 step sounds. */
    case 0xE8:
        Actor_SoundAtFrame(0, t, 0, 0, speed);
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        Actor_SoundAtFrame(0x68, t, 0, 0, speed);
        Actor_SoundAtFrame(0x85, t, 0, 0, speed);
        Actor_SoundAtFrame(0xA5, t, 0, 0, speed);
        Actor_SoundAtFrame(0xC4, t, 0, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound, 1 weapon hit, 1 hit flag set. */
    case 0xE9:
        MotEvent_Sound(0xA, t, 2, 3, speed);
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2A, t, 0, 0, speed);
        MotEvent_Attack(0xA, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        break;
    /* 3 step sounds. */
    case 0xED:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        break;
    /* 1 step sound, 1 random-pick sound, 1 hit, 1 hit flag set. */
    case 0x11E:
        Actor_SoundAtFrame(0x3A, t, 0, 0, speed);
        MotEvent_Sound(0x12, t, 2, 3, speed);
        MotEvent_Attack(0x10, t, 0, 0x7E, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    /* 2 step sounds (bone 6/9). */
    case 0x154:
        Actor_SoundAtFrame(0x1E, t, 0, 6, speed);
        Actor_SoundAtFrame(0x44, t, 0, 9, speed);
        break;
    /* 5 step sounds (bone 6/9). */
    case 0x155:
        Actor_SoundAtFrame(0x18, t, 0, 6, speed);
        Actor_SoundAtFrame(0x30, t, 0, 9, speed);
        Actor_SoundAtFrame(0x46, t, 0, 6, speed);
        Actor_SoundAtFrame(0x60, t, 0, 9, speed);
        Actor_SoundAtFrame(0x7E, t, 0, 6, speed);
        break;
    /* 3 step sounds (bone 6/9). */
    case 0x156:
        Actor_SoundAtFrame(0x18, t, 0, 9, speed);
        Actor_SoundAtFrame(0x54, t, 0, 9, speed);
        Actor_SoundAtFrame(0x72, t, 0, 6, speed);
        break;
    /* 6 step sounds (bone 6/9). */
    case 0x157:
        Actor_SoundAtFrame(8, t, 0, 6, speed);
        Actor_SoundAtFrame(0x1A, t, 0, 9, speed);
        Actor_SoundAtFrame(0x56, t, 0, 9, speed);
        Actor_SoundAtFrame(0x6A, t, 0, 6, speed);
        Actor_SoundAtFrame(0x84, t, 0, 9, speed);
        Actor_SoundAtFrame(0xA0, t, 0, 6, speed);
        break;
    /* 1 surface sound at a model node. */
    case 0x158:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    /* Same events as motion 0x158. */
    case 0x159:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    /* 1 hit, 1 hit flag set, some only under a condition. */
    case 0x15A:
    case 0x15B:
        if (t->unk54B == 0x39) {
            MotEvent_Attack(1, t, 0, 0xC8, speed);
            MotEvent_Attack(0x64, t, 3, 0, speed);
        }
        break;
    /* Same events as motion 0x158. */
    case 0x15C:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    /* Same events as motion 0x158. */
    case 0x15D:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    /* 1 step sound. */
    case 0x160:
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x165:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x169:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x172:
        Actor_SoundAtFrame(8, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x174:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        break;
    /* Same events as motion 0x172. */
    case 0x17D:
        Actor_SoundAtFrame(8, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x19A:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        break;
    /* 1 effect of kind 4, 1 sound by id. */
    case 0x19C:
    case 0x19F:
    case 0x1A1:
        MotEvent_Effect(0x28, t, 4, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x28, t, 0, 6, speed);
        break;
    /* 2 step sounds. */
    case 0x19D:
        Actor_SoundAtFrame(8, t, 0, 0, speed);
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1A4:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1A5:
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x46, t, 0, 0, speed);
        break;
    /* 1 sound by id. */
    case 0x1A6:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 2, speed);
        break;
    /* 1 sound by id, a weapon channel change. */
    case 0x1A7:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        break;
    /* 1 sound by id, some only under a condition. */
    case 0x1F2:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, t, 0, 2, speed);
        if (t->layers[1].frame >= 4.0f) {
            t->unkCBD = 2;
        }
        break;
    /* 1 sound by id, a weapon channel change, some only under a condition. */
    case 0x1F3:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        if (t->layers[1].frame < 10.0f) {
            t->unkCBD = 2;
        }
        break;
    /* Same events as motion 0x19A. */
    case 0x1A9:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1AC:
        Actor_SoundAtFrame(0xA, t, 0, 0, speed);
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x1B1:
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x1B2:
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1B3:
        Actor_SoundAtFrame(0xE, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1B4:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x44, t, 0, 0, speed);
        break;
    /* 3 weapon hits, 2 hit flag sets, 1 sound by id. */
    case 0x115:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        break;
    /* Same events as motion 0x115. */
    case 0x113:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        break;
    /* Same events as motion 0x115. */
    case 0x117:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        break;
    /* 1 hit flag set. */
    case 0x116:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    /* Same events as motion 0x116. */
    case 0x114:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    /* Same events as motion 0x116. */
    case 0x118:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1D0:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1D2:
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1D3:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        break;
    /* Same events as motion 0x1D2. */
    case 0x1D5:
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        break;
    /* Same events as motion 0x1D2. */
    case 0x1D7:
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1D8:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        break;
    /* Same events as motion 0x1D8. */
    case 0x1D9:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        break;
    /* 1 effect of kind 5, 3 sounds by id, a weapon channel change. */
    case 0x1DB:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 2, 0, speed);
        MotEvent_Effect(0, t, 5, 0x1D, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 2, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x38, t, 0, 3, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x62, t, 0, 0x18, speed);
        break;
    /* Same events as motion 0x1A4. */
    case 0x1DC:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1DD:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x48, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0xEB:
        Actor_SoundAtFrame(0xE, t, 0, 0, speed);
        break;
    /* No events of its own. */
    case 0xEC:
        break;
    /* 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x108:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 2, 0, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    /* Same events as motion 0x108. */
    case 0x109:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 2, 0, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    /* Same events as motion 0x108. */
    case 0x10A:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 2, 0, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    /* Same events as motion 0x19A. */
    case 0x10C:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        break;
    /* Same events as motion 0x86. */
    case 0x10D:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        break;
    /* 1 sound by id. */
    case 0x10E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    /* Same events as motion 0x10E. */
    case 0x10F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    /* Same events as motion 0x10E. */
    case 0x110:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    /* 2 step sounds. */
    case 0x346:
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x32, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x348:
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        Actor_SoundAtFrame(0x40, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x349:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x34E:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x350:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2A, t, 0, 0, speed);
        break;
    /* Same events as motion 0x349. */
    case 0x351:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x1F9:
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x5A, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x1FB:
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        Actor_SoundAtFrame(0x32, t, 0, 0, speed);
        Actor_SoundAtFrame(0x60, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x1FF:
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        Actor_SoundAtFrame(0x32, t, 0, 0, speed);
        Actor_SoundAtFrame(0x46, t, 0, 0, speed);
        break;
    /* 4 step sounds. */
    case 0x200:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x38, t, 0, 0, speed);
        Actor_SoundAtFrame(0x50, t, 0, 0, speed);
        break;
    /* 4 step sounds (kind 0/2). */
    case 0x201:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x54, t, 2, 0, speed);
        Actor_SoundAtFrame(0x130, t, 0, 0, speed);
        Actor_SoundAtFrame(0x172, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x205:
        Actor_SoundAtFrame(4, t, 0, 0, speed);
        Actor_SoundAtFrame(0x40, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x206:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x50, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound. */
    case 0x207:
        Actor_SoundAtFrame(0x10, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x22, t, 2, 8, speed);
        } else {
            func_0056AD50(0x22, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x24, t, 1, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x208:
        Actor_SoundAtFrame(0xA, t, 0, 0, speed);
        Actor_SoundAtFrame(0x40, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x209:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4C, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound. */
    case 0x20A:
        Actor_SoundAtFrame(6, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1A, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1A, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x1C, t, 1, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound. */
    case 0x20B:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xC, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0xC, t, 0, 3, speed);
        }
        Actor_SoundAtFrame(0xE, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4E, t, 0, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound. */
    case 0x20C:
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x20, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x20, t, 0, 3, speed);
        }
        Actor_SoundAtFrame(0x4E, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound. */
    case 0x20D:
        Actor_SoundAtFrame(0xB, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x10, t, 2, 8, speed);
        } else {
            func_0056AD50(0x10, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x28, t, 1, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound. */
    case 0x20E:
        Actor_SoundAtFrame(2, t, 0, 0, speed);
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x14, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x14, t, 0, 3, speed);
        }
        break;
    /* 2 step sounds, 1 random-pick sound. */
    case 0x20F:
        Actor_SoundAtFrame(0xE, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x14, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x14, t, 0, 3, speed);
        }
        Actor_SoundAtFrame(0x50, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound. */
    case 0x210:
        Actor_SoundAtFrame(0, t, 1, 0, speed);
        Actor_SoundAtFrame(0xA, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0xE, t, 2, 8, speed);
        } else {
            func_0056AD50(0xE, t, 0, 2, speed);
        }
        break;
    /* 2 step sounds. */
    case 0x211:
        Actor_SoundAtFrame(0x2C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x68, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x212:
        Actor_SoundAtFrame(2, t, 0, 0, speed);
        Actor_SoundAtFrame(0x48, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound. */
    case 0x213:
        Actor_SoundAtFrame(0xE, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x20, t, 1, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x214:
        Actor_SoundAtFrame(6, t, 0, 0, speed);
        Actor_SoundAtFrame(0x40, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x215:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x46, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound. */
    case 0x216:
        Actor_SoundAtFrame(6, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x18, t, 2, 8, speed);
        } else {
            func_0056AD50(0x18, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x1A, t, 1, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x21A:
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x21B:
        Actor_SoundAtFrame(0x2F, t, 0, 0, speed);
        Actor_SoundAtFrame(0x6A, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x21C:
        Actor_SoundAtFrame(7, t, 0, 0, speed);
        Actor_SoundAtFrame(0x11, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x21D:
        Actor_SoundAtFrame(0x23, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2A, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x21E:
        Actor_SoundAtFrame(0x71, t, 0, 0, speed);
        Actor_SoundAtFrame(0x99, t, 0, 0, speed);
        break;
    /* 2 step sounds, 1 sound. */
    case 0x222:
        Actor_SoundAtFrame(0x66, t, 0, 0, speed);
        Actor_SoundAtFrame(0x84, t, 0, 0, speed);
        MotEvent_Sound(0x36, t, 0, 6, speed);
        break;
    /* 2 step sounds. */
    case 0x223:
        Actor_SoundAtFrame(0x5E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x5F, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x229:
        Actor_SoundAtFrame(0x5C, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x22A:
        Actor_SoundAtFrame(0xD, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x22E:
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 4), 6 random-pick sounds, 1 sound. */
    case 0x234:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x22, t, 2, 8, speed);
        } else {
            func_0056AD50(0x22, t, 0, 2, speed);
        }
        MotEvent_Sound(0x96, t, 0, 6, speed);
        MotEvent_Sound(0x96, t, 2, 0xC, speed);
        MotEvent_Sound(0xE0, t, 2, 0xC, speed);
        MotEvent_Sound(0x11A, t, 2, 0xC, speed);
        MotEvent_Sound(0x1A8, t, 2, 0xC, speed);
        MotEvent_Sound(0x1CC, t, 2, 0xC, speed);
        Actor_SoundAtFrame(0x1B4, t, 4, 0, speed);
        Actor_SoundAtFrame(0x1D8, t, 4, 0, speed);
        break;
    /* 3 step sounds (kind 0/4). */
    case 0x235:
        Actor_SoundAtFrame(0x10B, t, 0, 0, speed);
        Actor_SoundAtFrame(8, t, 4, 0, speed);
        Actor_SoundAtFrame(0x3A, t, 4, 0, speed);
        break;
    /* 1 step sound. */
    case 0x236:
        Actor_SoundAtFrame(0x60, t, 0, 0, speed);
        break;
    /* 1 step sound, 4 random-pick sounds, 1 sound. */
    case 0x237:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 2, speed);
        }
        MotEvent_Sound(0x96, t, 0, 6, speed);
        MotEvent_Sound(0x96, t, 2, 0xC, speed);
        MotEvent_Sound(0xE0, t, 2, 0xC, speed);
        MotEvent_Sound(0x11A, t, 2, 0xC, speed);
        Actor_SoundAtFrame(0x1A8, t, 0, 0, speed);
        break;
    /* 3 step sounds (kind 0/3). */
    case 0x2E1:
        Actor_SoundAtFrame(0x18, t, 3, 0, speed);
        Actor_SoundAtFrame(0x40, t, 0, 0, speed);
        Actor_SoundAtFrame(0x54, t, 0, 0, speed);
        break;
    /* 1 effect of kind 4, 1 sound by id, some only under a condition. */
    case 0x1CD:
    case 0x1CE:
    case 0x1CF:
        MotEvent_Effect(0x3E, t, 4, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x3E, t, 0, 6, speed);
        if (t->layers[1].frame >= 30.0f && t->layers[1].frame < 86.0f) {
            t->unkCBD = 1;
        }
        break;
    /* 1 sound by id, a weapon channel change, some only under a condition. */
    case 0x1DF:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 3, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x36, t, 0, 2, speed);
        if (t->layers[1].frame >= 4.0f) {
            t->unkCBD = 1;
        }
        break;
    /* 1 sound by id, a weapon channel change, some only under a condition. */
    case 0x1E0:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        if (t->layers[1].frame < 34.0f) {
            t->unkCBD = 1;
        }
        break;
    /* 2 step sounds (bone 6/9). */
    case 0x246:
        Actor_SoundAtFrame(0x24, t, 0, 6, speed);
        Actor_SoundAtFrame(0x3C, t, 0, 9, speed);
        break;
    /* 4 step sounds (kind 0/3, bone 6/8/9). */
    case 0x247:
        Actor_SoundAtFrame(0x36, t, 0, 9, speed);
        Actor_SoundAtFrame(0x54, t, 0, 6, speed);
        Actor_SoundAtFrame(0x7C, t, 3, 8, speed);
        Actor_SoundAtFrame(0xA2, t, 0, 6, speed);
        break;
    /* 2 step sounds (bone 6/9). */
    case 0x248:
        Actor_SoundAtFrame(0x16, t, 0, 9, speed);
        Actor_SoundAtFrame(0x3E, t, 0, 6, speed);
        break;
    /* 5 step sounds (bone 6/9). */
    case 0x249:
        Actor_SoundAtFrame(0x20, t, 0, 9, speed);
        Actor_SoundAtFrame(0x66, t, 0, 6, speed);
        Actor_SoundAtFrame(0x84, t, 0, 9, speed);
        Actor_SoundAtFrame(0xAC, t, 0, 6, speed);
        Actor_SoundAtFrame(0xCA, t, 0, 9, speed);
        break;
    /* 2 step sounds (bone 6/9). */
    case 0x24A:
        Actor_SoundAtFrame(0x1C, t, 0, 9, speed);
        Actor_SoundAtFrame(0x34, t, 0, 6, speed);
        break;
    /* 2 step sounds (bone 6/9). */
    case 0x24B:
        Actor_SoundAtFrame(0x1C, t, 0, 6, speed);
        Actor_SoundAtFrame(0x34, t, 0, 9, speed);
        break;
    /* 1 step sound (bone 9), 4 random-pick sounds. */
    case 0x24D:
        Actor_SoundAtFrame(0x36, t, 0, 9, speed);
        MotEvent_Sound(0x72, t, 2, 0xC, speed);
        MotEvent_Sound(0xB2, t, 2, 0xC, speed);
        MotEvent_Sound(0xEA, t, 2, 0xC, speed);
        MotEvent_Sound(0x112, t, 2, 0xC, speed);
        break;
    /* 6 step sounds (kind 0/4, bone 6/9), 2 random-pick sounds. */
    case 0x24E:
        Actor_SoundAtFrame(2, t, 4, 0, speed);
        Actor_SoundAtFrame(0x38, t, 4, 0, speed);
        MotEvent_Sound(0x6E, t, 2, 0xC, speed);
        MotEvent_Sound(0x94, t, 2, 0xC, speed);
        Actor_SoundAtFrame(0xCC, t, 0, 6, speed);
        Actor_SoundAtFrame(0xF2, t, 0, 9, speed);
        Actor_SoundAtFrame(0x120, t, 0, 6, speed);
        Actor_SoundAtFrame(0x13C, t, 0, 9, speed);
        break;
    /* 1 random-pick sound. */
    case 0x24F:
        MotEvent_Sound(0, t, 2, 1, speed);
        break;
    /* 1 step sound, 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x254:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 1, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        MotEvent_Attack(0x10, t, 2, 0, speed);
        MotEvent_Attack(0x1E, t, 3, 0, speed);
        break;
    /* 1 step sound, 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x255:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 1, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        MotEvent_Attack(0x10, t, 2, 0, speed);
        MotEvent_Attack(0x1C, t, 3, 0, speed);
        break;
    /* 1 step sound, 1 random-pick sound, 1 effect of kind 3, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x256:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x16, t, 0, 1, speed);
        MotEvent_Sound(0x16, t, 2, 3, speed);
        MotEvent_Effect(0x18, t, 3, 0x12, 0, speed);
        MotEvent_Attack(0x16, t, 2, 0, speed);
        MotEvent_Attack(0x1E, t, 3, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x258:
        Actor_SoundAtFrame(0, t, 0, 0, speed);
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x259:
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        break;
    /* 1 step sound, 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x25A:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, t, 0, 1, speed);
        MotEvent_Sound(0x1E, t, 2, 3, speed);
        MotEvent_Attack(0x20, t, 2, 0, speed);
        MotEvent_Attack(0x28, t, 3, 0, speed);
        Actor_SoundAtFrame(0x65, t, 0, 0, speed);
        break;
    /* 1 step sound, 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x25B:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, t, 0, 1, speed);
        MotEvent_Sound(0x1E, t, 2, 3, speed);
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        MotEvent_Attack(0x26, t, 2, 0, speed);
        MotEvent_Attack(0x2C, t, 3, 0, speed);
        break;
    /* 1 step sound, 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x25C:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x24, t, 0, 1, speed);
        MotEvent_Sound(0x24, t, 2, 3, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        MotEvent_Attack(0x28, t, 2, 0, speed);
        MotEvent_Attack(0x2E, t, 3, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x25D:
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3D, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x25E:
        Actor_SoundAtFrame(0x34, t, 0, 0, speed);
        Actor_SoundAtFrame(0x69, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x25F:
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4A, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x263:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        break;
    /* Same events as motion 0x263. */
    case 0x266:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x268:
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x269:
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3E, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x26B:
        Actor_SoundAtFrame(0x3A, t, 0, 0, speed);
        break;
    /* 3 step sounds (bone 6/9). */
    case 0x2D5:
        Actor_SoundAtFrame(0x1A, t, 0, 6, speed);
        Actor_SoundAtFrame(0x36, t, 0, 9, speed);
        Actor_SoundAtFrame(0x5E, t, 0, 6, speed);
        break;
    /* 1 step sound (bone 6). */
    case 0x2D6:
        Actor_SoundAtFrame(0x22, t, 0, 6, speed);
        break;
    /* 2 step sounds (bone 6). */
    case 0x2D7:
        Actor_SoundAtFrame(0x30, t, 0, 6, speed);
        Actor_SoundAtFrame(0x54, t, 0, 6, speed);
        break;
    /* 6 step sounds (kind 0/4). */
    case 0x2D8:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x5A, t, 4, 0, speed);
        Actor_SoundAtFrame(0x74, t, 4, 0, speed);
        Actor_SoundAtFrame(0x8A, t, 4, 0, speed);
        Actor_SoundAtFrame(0xB4, t, 4, 0, speed);
        break;
    /* 4 step sounds (kind 4). */
    case 0x2D9:
        Actor_SoundAtFrame(0x14, t, 4, 0, speed);
        Actor_SoundAtFrame(0x32, t, 4, 0, speed);
        Actor_SoundAtFrame(0x54, t, 4, 0, speed);
        Actor_SoundAtFrame(0x76, t, 4, 0, speed);
        break;
    /* 3 step sounds (kind 0/3). */
    case 0x2DD:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 3, 0, speed);
        Actor_SoundAtFrame(0x48, t, 3, 0, speed);
        break;
    /* 2 step sounds (kind 4). */
    case 0x2DE:
        Actor_SoundAtFrame(0x22, t, 4, 0, speed);
        Actor_SoundAtFrame(0x48, t, 4, 0, speed);
        break;
    /* 2 step sounds (kind 4). */
    case 0x2DF:
        Actor_SoundAtFrame(0x24, t, 4, 0, speed);
        Actor_SoundAtFrame(0x4C, t, 4, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x302:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x46, t, 0, 0, speed);
        break;
    /* Same events as motion 0x302. */
    case 0x303:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x46, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x305:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x34, t, 0, 0, speed);
        Actor_SoundAtFrame(0x50, t, 0, 0, speed);
        break;
    /* Same events as motion 0x305. */
    case 0x306:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x34, t, 0, 0, speed);
        Actor_SoundAtFrame(0x50, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x307:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        Actor_SoundAtFrame(0x60, t, 0, 0, speed);
        break;
    /* Same events as motion 0x307. */
    case 0x308:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        Actor_SoundAtFrame(0x60, t, 0, 0, speed);
        break;
    /* 5 step sounds. */
    case 0x309:
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        Actor_SoundAtFrame(0x68, t, 0, 0, speed);
        Actor_SoundAtFrame(0x8A, t, 0, 0, speed);
        Actor_SoundAtFrame(0xAC, t, 0, 0, speed);
        break;
    /* 5 step sounds. */
    case 0x30A:
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        Actor_SoundAtFrame(0x68, t, 0, 0, speed);
        Actor_SoundAtFrame(0x88, t, 0, 0, speed);
        Actor_SoundAtFrame(0xAC, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x30B:
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        break;
    /* 2 step sounds, 1 sound. */
    case 0x30E:
        Actor_SoundAtFrame(0x14E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x178, t, 0, 0, speed);
        MotEvent_Sound(0x3E, t, 0, 6, speed);
        break;
    /* 9 step sounds. */
    case 0x364:
        Actor_SoundAtFrame(8, t, 0, 0, speed);
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x90, t, 0, 0, speed);
        Actor_SoundAtFrame(0xA2, t, 0, 0, speed);
        Actor_SoundAtFrame(0xD0, t, 0, 0, speed);
        Actor_SoundAtFrame(0xE2, t, 0, 0, speed);
        Actor_SoundAtFrame(0xF4, t, 0, 0, speed);
        Actor_SoundAtFrame(0x19A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x1BC, t, 0, 0, speed);
        break;
    /* 4 step sounds, 1 random-pick sound, some only under a condition. */
    case 0x2FB:
        MotEvent_Sound(0x36, t, 2, 3, speed);
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        if (t->unkBBC != 0x10000) {
            Actor_SoundAtFrame(0x6E, t, 0, 0, speed);
            Actor_SoundAtFrame(0x72, t, 0, 0, speed);
        }
        break;
    /* 2 step sounds. */
    case 0x310:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2A, t, 0, 0, speed);
        break;
    /* 7 step sounds. */
    case 0x379:
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x6C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x78, t, 0, 0, speed);
        Actor_SoundAtFrame(0x9E, t, 0, 0, speed);
        Actor_SoundAtFrame(0xB0, t, 0, 0, speed);
        break;
    /* 4 step sounds, 1 random-pick sound. */
    case 0x37A:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        MotEvent_Sound(0, t, 2, 3, speed);
        Actor_SoundAtFrame(0x86, t, 0, 0, speed);
        Actor_SoundAtFrame(0xBC, t, 0, 0, speed);
        break;
    /* 1 random-pick sound. */
    case 0x37B:
        MotEvent_Sound(0, t, 2, 3, speed);
        break;
    /* Same events as motion 0x24F. */
    case 0x37F:
        MotEvent_Sound(0, t, 2, 1, speed);
        break;
    /* 2 step sounds, 1 sound. */
    case 0x380:
        Actor_SoundAtFrame(0x154, t, 0, 0, speed);
        Actor_SoundAtFrame(0x180, t, 0, 0, speed);
        MotEvent_Sound(0x4A, t, 0, 6, speed);
        break;
    /* 4 step sounds. */
    case 0x381:
        Actor_SoundAtFrame(0xD7, t, 0, 0, speed);
        Actor_SoundAtFrame(0xEE, t, 0, 0, speed);
        Actor_SoundAtFrame(0x129, t, 0, 0, speed);
        Actor_SoundAtFrame(0x139, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x382:
        Actor_SoundAtFrame(0xD, t, 0, 0, speed);
        Actor_SoundAtFrame(0x7F, t, 0, 0, speed);
        Actor_SoundAtFrame(0x150, t, 0, 0, speed);
        break;
    /* 1 sound. */
    case 0x383:
        MotEvent_Sound(0, t, 0, 5, speed);
        break;
    /* 4 step sounds, 1 random-pick sound. */
    case 0x386:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        MotEvent_Sound(0x24, t, 2, 3, speed);
        Actor_SoundAtFrame(0x4A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4E, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x97:
        Actor_SoundAtFrame(0x4C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x80, t, 0, 0, speed);
        Actor_SoundAtFrame(0x97, t, 0, 0, speed);
        break;
    /* 4 step sounds. */
    case 0xAA:
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        Actor_SoundAtFrame(0x30, t, 0, 0, speed);
        Actor_SoundAtFrame(0x9C, t, 0, 0, speed);
        Actor_SoundAtFrame(0xA8, t, 0, 0, speed);
        break;
    /* 4 step sounds. */
    case 0xB2:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x98, t, 0, 0, speed);
        Actor_SoundAtFrame(0xAA, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0xBA:
        Actor_SoundAtFrame(0xC8, t, 0, 0, speed);
        Actor_SoundAtFrame(0xF8, t, 0, 0, speed);
        break;
    /* 1 random-pick sound. */
    case 0x399:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xE, t, 2, 8, speed);
        } else {
            func_0056AD50(0xE, t, 0, 2, speed);
        }
        break;
    /* 2 random-pick sounds. */
    case 0x39A:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xA, t, 2, 8, speed);
        } else {
            func_0056AD50(0xA, t, 0, 2, speed);
        }
        MotEvent_Sound(0x26, t, 2, 0xC, speed);
        break;
    /* Same events as motion 0x39A. */
    case 0x39B:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xA, t, 2, 8, speed);
        } else {
            func_0056AD50(0xA, t, 0, 2, speed);
        }
        MotEvent_Sound(0x26, t, 2, 0xC, speed);
        break;
    /* 1 step sound. */
    case 0x39E:
        Actor_SoundAtFrame(4, t, 0, 0, speed);
        break;
    /* 2 sounds by id, a weapon channel change. */
    case 0x18D:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, t, 0, 4, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, t, 0, 4, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 2, 0, speed);
        break;
    /* 1 sound by id, a weapon channel change. */
    case 0x18E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 2, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 3, 0, speed);
        break;
    /* No events of its own. */
    case 0x190:
        break;
    /* 1 sound by id. */
    case 0x191:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 0x19, speed);
        break;
    /* 2 sounds by id, a hand item effect, some only under a condition. */
    case 0x192:
        create_actor_effect_callback_after_resource_frame_crossing_candidate(0, t, 0, speed);
        if (gWeapons[t->unkCB8][0] & 0x20) {
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 7, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x32, t, 0, 2, speed);
        }
        break;
    /* 1 sound by id, a weapon channel change. */
    case 0x193:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 0x18, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0x22, t, 5, 0, speed);
        break;
    }
    MotionEvents_005755B0(t, speed);
}

/* Motion events of the characters' motion set 1: the footsteps, sounds, attacks and effects of layer 0's motion,
   then of layer 1's, then the events sets 0 and 1 share.
   File 2 only. */
void Char_PlayMotionSet1Events(BankMotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].motion) {
    /* 1 step sound on layer 0's animation. */
    case 0xA0:
        func_0056AC10(0x26, t, 0, 0, speed);
        break;
    /* 1 step sound on layer 0's animation. */
    case 0xA1:
        func_0056AC10(0x28, t, 0, 0, speed);
        break;
    /* 1 step sound on layer 0's animation. */
    case 0xA2:
        func_0056AC10(0x22, t, 0, 0, speed);
        break;
    /* Same events as motion 0xA1. */
    case 0xA3:
        func_0056AC10(0x28, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xA4:
        func_0056AC10(0x16, t, 0, 0, speed);
        func_0056AC10(0x44, t, 0, 0, speed);
        break;
    /* Same events as motion 0xA2. */
    case 0xA5:
        func_0056AC10(0x22, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xA6:
        func_0056AC10(0x1E, t, 0, 0, speed);
        func_0056AC10(0x42, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xA7:
        func_0056AC10(0x16, t, 0, 0, speed);
        func_0056AC10(0x3E, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xAF:
        func_0056AC10(1, t, 0, 0, speed);
        func_0056AC10(0x1F, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0xB0:
        func_0056AC10(0x19, t, 0, 0, speed);
        func_0056AC10(0x43, t, 0, 0, speed);
        break;
    /* 1 step sound on layer 0's animation. */
    case 0xBF:
        func_0056AC10(0x2C, t, 0, 0, speed);
        break;
    /* 1 step sound on layer 0's animation. */
    case 0xC0:
        func_0056AC10(0x2E, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x11F:
        func_0056AC10(0xE, t, 0, 0, speed);
        func_0056AC10(0x46, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x120:
        func_0056AC10(0x2C, t, 0, 0, speed);
        func_0056AC10(0x50, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x121:
        func_0056AC10(0x2E, t, 0, 0, speed);
        func_0056AC10(0x60, t, 0, 0, speed);
        break;
    /* 4 step sounds on layer 0's animation. */
    case 0x122:
        func_0056AC10(0x1A, t, 0, 0, speed);
        func_0056AC10(0x50, t, 0, 0, speed);
        func_0056AC10(0x7A, t, 0, 0, speed);
        func_0056AC10(0xAE, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x17A:
        func_0056AC10(0x14, t, 0, 0, speed);
        func_0056AC10(0x20, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x17B:
        func_0056AC10(0x12, t, 0, 0, speed);
        func_0056AC10(0x26, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x1A2:
        func_0056AC10(0x14, t, 0, 0, speed);
        func_0056AC10(0x2D, t, 0, 0, speed);
        break;
    /* Same events as motion 0x1A2. */
    case 0x1A3:
        func_0056AC10(0x14, t, 0, 0, speed);
        func_0056AC10(0x2D, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x260:
        func_0056AC10(0x24, t, 0, 0, speed);
        func_0056AC10(0x54, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x261:
        func_0056AC10(0x38, t, 0, 0, speed);
        func_0056AC10(0x70, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x262:
        func_0056AC10(0x1A, t, 0, 0, speed);
        func_0056AC10(0x52, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x26C:
        func_0056AC10(0x1E, t, 0, 0, speed);
        func_0056AC10(0x50, t, 0, 0, speed);
        break;
    }

    switch ((u16)t->layers[1].motion) {
    /* 2 step sounds, 2 effects of kind 6. */
    case 0x65:
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3A, t, 0, 0, speed);
        MotEvent_Effect(0x18, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x3A, t, 6, 0x82, 0, speed);
        break;
    /* 2 step sounds, 2 effects of kind 6. */
    case 0x66:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        MotEvent_Effect(0x16, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x36, t, 6, 0x42, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound, 2 effects of kind 6. */
    case 0x67:
        Actor_SoundAtFrame(0x1C, t, 1, 0, speed);
        Actor_SoundAtFrame(0x34, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x3A, t, 2, 8, speed);
        } else {
            func_0056AD50(0x3A, t, 0, 2, speed);
        }
        MotEvent_Effect(0x1C, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x34, t, 6, 0x82, 0, speed);
        break;
    /* 2 step sounds (kind 1). */
    case 0x68:
        Actor_SoundAtFrame(8, t, 1, 0, speed);
        Actor_SoundAtFrame(0x18, t, 1, 0, speed);
        break;
    /* 2 step sounds, 2 effects of kind 6. */
    case 0x7C:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4C, t, 0, 0, speed);
        MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x4C, t, 6, 0x82, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound, 2 effects of kind 6. */
    case 0x7D:
        Actor_SoundAtFrame(0x1E, t, 1, 0, speed);
        Actor_SoundAtFrame(0x36, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x22, t, 2, 8, speed);
        } else {
            func_0056AD50(0x22, t, 0, 2, speed);
        }
        MotEvent_Effect(0x1E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, t, 6, 0x82, 0, speed);
        break;
    /* 4 step sounds, 4 effects of kind 6. */
    case 0x7E:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x44, t, 0, 0, speed);
        Actor_SoundAtFrame(0x74, t, 0, 0, speed);
        Actor_SoundAtFrame(0xA4, t, 0, 0, speed);
        MotEvent_Effect(0x10, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x44, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x74, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0xA4, t, 6, 0x82, 0, speed);
        break;
    /* 2 step sounds (kind 1). */
    case 0x7F:
        Actor_SoundAtFrame(0xC, t, 1, 0, speed);
        Actor_SoundAtFrame(0x18, t, 1, 0, speed);
        break;
    /* 1 random-pick sound. */
    case 0x83:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x20, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x20, t, 0, 3, speed);
        }
        break;
    /* 1 random-pick sound. */
    case 0x84:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x46, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x46, t, 0, 3, speed);
        }
        break;
    /* 1 step sound. */
    case 0x85:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x86:
        Actor_SoundAtFrame(8, t, 0, 0, speed);
        break;
    /* 3 step sounds (kind 0/3), 1 random-pick sound. */
    case 0x87:
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3C, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x2E, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x2E, t, 0, 3, speed);
        }
        Actor_SoundAtFrame(0x68, t, 3, 0, speed);
        break;
    /* 2 step sounds (kind 0/3), 1 random-pick sound. */
    case 0x88:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x38, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x38, t, 0, 3, speed);
        }
        Actor_SoundAtFrame(0x34, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2C, t, 3, 0, speed);
        break;
    /* 4 step sounds (kind 0/3), 1 random-pick sound. */
    case 0x89:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x44, t, 0, 0, speed);
        Actor_SoundAtFrame(0x72, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x72, t, 2, 8, speed);
        } else {
            func_0056AD50(0x72, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x5C, t, 3, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound. */
    case 0x8A:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x16, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x16, t, 0, 3, speed);
        }
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        Actor_SoundAtFrame(0x38, t, 0, 0, speed);
        break;
    /* Same events as motion 0x8A. */
    case 0x8B:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x16, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x16, t, 0, 3, speed);
        }
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        Actor_SoundAtFrame(0x38, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x8D:
        Actor_SoundAtFrame(2, t, 0, 0, speed);
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        break;
    /* 1 step sound (kind 3), 1 random-pick sound. */
    case 0x8E:
        Actor_SoundAtFrame(0x4A, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x22, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x22, t, 0, 3, speed);
        }
        break;
    /* 2 step sounds (kind 3), 1 random-pick sound. */
    case 0x8F:
        Actor_SoundAtFrame(0x12, t, 3, 0, speed);
        Actor_SoundAtFrame(0x44, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x3C, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x3C, t, 0, 3, speed);
        }
        break;
    /* 2 step sounds. */
    case 0x92:
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        Actor_SoundAtFrame(0x50, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x95:
        Actor_SoundAtFrame(2, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 2). */
    case 0x99:
        Actor_SoundAtFrame(0x56, t, 2, 0, speed);
        Actor_SoundAtFrame(0xB0, t, 2, 0, speed);
        break;
    /* 3 step sounds (kind 0/2). */
    case 0x9A:
        Actor_SoundAtFrame(0x10, t, 2, 0, speed);
        Actor_SoundAtFrame(0x4A, t, 2, 0, speed);
        Actor_SoundAtFrame(0x5C, t, 0, 0, speed);
        break;
    /* No events of its own. */
    case 0x9C:
        break;
    /* No events of its own. */
    case 0x9F:
        break;
    /* No events of its own. */
    case 0xA8:
        break;
    /* 1 step sound. */
    case 0xD5:
        Actor_SoundAtFrame(0xE, t, 0, 0, speed);
        break;
    /* 3 weapon hits, 2 hit flag sets, 1 sound by id. */
    case 0xD7:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x2A, t, 3, 0, speed);
        MotEvent_Attack(0x2C, t, 1, 0, speed);
        MotEvent_Attack(0x42, t, 3, 0, speed);
        MotEvent_Attack(0x44, t, 1, 0, speed);
        break;
    /* Same events as motion 0xD7. */
    case 0xFC:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x2A, t, 3, 0, speed);
        MotEvent_Attack(0x2C, t, 1, 0, speed);
        MotEvent_Attack(0x42, t, 3, 0, speed);
        MotEvent_Attack(0x44, t, 1, 0, speed);
        break;
    /* Same events as motion 0xD7. */
    case 0xFD:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x2A, t, 3, 0, speed);
        MotEvent_Attack(0x2C, t, 1, 0, speed);
        MotEvent_Attack(0x42, t, 3, 0, speed);
        MotEvent_Attack(0x44, t, 1, 0, speed);
        break;
    /* 1 step sound. */
    case 0xE3:
        Actor_SoundAtFrame(0xA, t, 0, 0, speed);
        break;
    /* 6 step sounds. */
    case 0xE7:
        Actor_SoundAtFrame(2, t, 0, 0, speed);
        Actor_SoundAtFrame(0x29, t, 0, 0, speed);
        Actor_SoundAtFrame(0x49, t, 0, 0, speed);
        Actor_SoundAtFrame(0x74, t, 0, 0, speed);
        Actor_SoundAtFrame(0x8C, t, 0, 0, speed);
        Actor_SoundAtFrame(0xBE, t, 0, 0, speed);
        break;
    /* 6 step sounds. */
    case 0xE8:
        Actor_SoundAtFrame(2, t, 0, 0, speed);
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x6E, t, 0, 0, speed);
        Actor_SoundAtFrame(0xA5, t, 0, 0, speed);
        Actor_SoundAtFrame(0xC4, t, 0, 0, speed);
        break;
    /* 3 step sounds, 1 random-pick sound, 1 weapon hit, 1 hit flag set. */
    case 0xE9:
        MotEvent_Sound(0xA, t, 2, 3, speed);
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        MotEvent_Attack(0xA, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        break;
    /* 3 step sounds. */
    case 0xED:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        break;
    /* 1 step sound, 1 random-pick sound, 1 hit, 1 hit flag set. */
    case 0x11E:
        Actor_SoundAtFrame(0x3A, t, 0, 0, speed);
        MotEvent_Sound(0x12, t, 2, 3, speed);
        MotEvent_Attack(0x10, t, 0, 0x7E, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    /* 4 step sounds (bone 6/9). */
    case 0x154:
        Actor_SoundAtFrame(0x16, t, 0, 6, speed);
        Actor_SoundAtFrame(0x3A, t, 0, 9, speed);
        Actor_SoundAtFrame(0x54, t, 0, 6, speed);
        Actor_SoundAtFrame(0x6A, t, 0, 9, speed);
        break;
    /* 5 step sounds (bone 6/9). */
    case 0x155:
        Actor_SoundAtFrame(0xA, t, 0, 6, speed);
        Actor_SoundAtFrame(0x28, t, 0, 9, speed);
        Actor_SoundAtFrame(0x46, t, 0, 6, speed);
        Actor_SoundAtFrame(0x64, t, 0, 9, speed);
        Actor_SoundAtFrame(0x78, t, 0, 6, speed);
        break;
    /* 5 step sounds (bone 6/9). */
    case 0x156:
        Actor_SoundAtFrame(0xE, t, 0, 9, speed);
        Actor_SoundAtFrame(0x22, t, 0, 6, speed);
        Actor_SoundAtFrame(0x52, t, 0, 6, speed);
        Actor_SoundAtFrame(0x70, t, 0, 9, speed);
        Actor_SoundAtFrame(0x8A, t, 0, 6, speed);
        break;
    /* 7 step sounds (bone 6/9). */
    case 0x157:
        Actor_SoundAtFrame(8, t, 0, 6, speed);
        Actor_SoundAtFrame(0x22, t, 0, 9, speed);
        Actor_SoundAtFrame(0x4A, t, 0, 6, speed);
        Actor_SoundAtFrame(0x64, t, 0, 9, speed);
        Actor_SoundAtFrame(0x7C, t, 0, 6, speed);
        Actor_SoundAtFrame(0x96, t, 0, 9, speed);
        Actor_SoundAtFrame(0xB0, t, 0, 6, speed);
        break;
    /* 1 surface sound at a model node. */
    case 0x158:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    /* Same events as motion 0x158. */
    case 0x159:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    /* 1 hit, 1 hit flag set, some only under a condition. */
    case 0x15A:
    case 0x15B:
        if (t->unk54B == 0x39) {
            MotEvent_Attack(1, t, 0, 0xC8, speed);
            MotEvent_Attack(0x64, t, 3, 0, speed);
        }
        break;
    /* Same events as motion 0x158. */
    case 0x15C:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    /* Same events as motion 0x158. */
    case 0x15D:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    /* 1 step sound. */
    case 0x160:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x164:
        Actor_SoundAtFrame(0xE, t, 0, 0, speed);
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x165:
        Actor_SoundAtFrame(0x30, t, 0, 0, speed);
        break;
    /* 4 step sounds. */
    case 0x169:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        Actor_SoundAtFrame(0x56, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x36B:
        Actor_SoundAtFrame(0x38, t, 0, 0, speed);
        break;
    /* No events of its own. */
    case 0x36C:
        break;
    /* 1 step sound. */
    case 0x36D:
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x370:
        Actor_SoundAtFrame(0x25, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3E, t, 0, 0, speed);
        break;
    /* No events of its own. */
    case 0x371:
        break;
    /* 2 step sounds. */
    case 0x372:
        Actor_SoundAtFrame(0x41, t, 0, 0, speed);
        Actor_SoundAtFrame(0x57, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x375:
        Actor_SoundAtFrame(0x15, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3A, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x376:
        Actor_SoundAtFrame(0x40, t, 0, 0, speed);
        Actor_SoundAtFrame(0x5C, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x377:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x378:
        Actor_SoundAtFrame(0x41, t, 0, 0, speed);
        Actor_SoundAtFrame(0x5A, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x16D:
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        Actor_SoundAtFrame(0x106, t, 0, 0, speed);
        Actor_SoundAtFrame(0x120, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x16E:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x104, t, 0, 0, speed);
        Actor_SoundAtFrame(0x122, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x172:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        break;
    /* Same events as motion 0x95. */
    case 0x174:
        Actor_SoundAtFrame(2, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x19A:
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        break;
    /* 1 effect of kind 4, 1 sound by id. */
    case 0x19C:
    case 0x19F:
    case 0x1A1:
        MotEvent_Effect(0x28, t, 4, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x28, t, 0, 6, speed);
        break;
    /* 2 step sounds. */
    case 0x19D:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x1A4:
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1A5:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x46, t, 0, 0, speed);
        break;
    /* 1 sound by id. */
    case 0x1A6:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 2, speed);
        break;
    /* 1 sound by id, a weapon channel change. */
    case 0x1A7:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        break;
    /* 1 sound by id, some only under a condition. */
    case 0x1F2:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, t, 0, 2, speed);
        if (t->layers[1].frame >= 4.0f) {
            t->unkCBD = 2;
        }
        break;
    /* 1 sound by id, a weapon channel change, some only under a condition. */
    case 0x1F3:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        if (t->layers[1].frame < 10.0f) {
            t->unkCBD = 2;
        }
        break;
    /* 2 step sounds. */
    case 0x1AC:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1B1:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x30, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1B2:
        Actor_SoundAtFrame(0x1D, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1B4:
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x44, t, 0, 0, speed);
        break;
    /* 3 weapon hits, 2 hit flag sets, 1 sound by id. */
    case 0x115:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x16, t, 0, 0, speed);
        break;
    /* Same events as motion 0x115. */
    case 0x113:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x16, t, 0, 0, speed);
        break;
    /* Same events as motion 0x115. */
    case 0x117:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x16, t, 0, 0, speed);
        break;
    /* 1 hit flag set. */
    case 0x116:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    /* Same events as motion 0x116. */
    case 0x114:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    /* Same events as motion 0x116. */
    case 0x118:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1D0:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1D2:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x38, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1D3:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        break;
    /* Same events as motion 0x1D2. */
    case 0x1D5:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x38, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1D7:
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3A, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1D8:
        Actor_SoundAtFrame(2, t, 0, 0, speed);
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1D9:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2A, t, 0, 0, speed);
        break;
    /* 1 effect of kind 5, 3 sounds by id, a weapon channel change. */
    case 0x1DB:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 2, 0, speed);
        MotEvent_Effect(0, t, 5, 0x19, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 2, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x48, t, 0, 3, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x70, t, 0, 0x18, speed);
        break;
    /* Same events as motion 0x1D9. */
    case 0x1DC:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2A, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1DD:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x44, t, 0, 0, speed);
        break;
    /* A sound at the character's position. */
    case 0x3A3:
        emit_position_audio_event_on_frame_crossing_candidate(0x6E, t, 0x186, speed);
        break;
    /* Same events as motion 0x1A4. */
    case 0xEB:
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        break;
    /* No events of its own. */
    case 0xEC:
        break;
    /* 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x108:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 1, speed);
        MotEvent_Sound(0x12, t, 2, 3, speed);
        MotEvent_Attack(0x12, t, 2, 0, speed);
        MotEvent_Attack(0x1C, t, 3, 0, speed);
        break;
    /* 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x109:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 1, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        MotEvent_Attack(0x12, t, 2, 0, speed);
        MotEvent_Attack(0x1C, t, 3, 0, speed);
        break;
    /* 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x10A:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 1, speed);
        MotEvent_Sound(0x14, t, 2, 3, speed);
        MotEvent_Attack(0x12, t, 2, 0, speed);
        MotEvent_Attack(0x1C, t, 3, 0, speed);
        break;
    /* 1 step sound. */
    case 0x10C:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        break;
    /* Same events as motion 0x10C. */
    case 0x10D:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        break;
    /* 1 sound by id. */
    case 0x10E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    /* Same events as motion 0x10E. */
    case 0x10F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    /* Same events as motion 0x10E. */
    case 0x110:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    /* 2 step sounds. */
    case 0x346:
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x32, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x348:
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        Actor_SoundAtFrame(0x40, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x349:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        break;
    /* 4 step sounds. */
    case 0x350:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x32, t, 0, 0, speed);
        Actor_SoundAtFrame(0x44, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x1F9:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        break;
    /* 4 step sounds. */
    case 0x1FB:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        Actor_SoundAtFrame(0x30, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x1FF:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        Actor_SoundAtFrame(0x56, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x200:
        Actor_SoundAtFrame(4, t, 0, 0, speed);
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        Actor_SoundAtFrame(0x46, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x201:
        Actor_SoundAtFrame(0x130, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x205:
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x54, t, 0, 0, speed);
        break;
    /* Same events as motion 0x205. */
    case 0x206:
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x54, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound. */
    case 0x207:
        Actor_SoundAtFrame(0xC, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x20, t, 1, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x208:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x209:
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4A, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound. */
    case 0x20A:
        Actor_SoundAtFrame(0xA, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1C, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1C, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x1E, t, 1, 0, speed);
        break;
    /* 1 step sound, 1 random-pick sound. */
    case 0x20B:
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 3, speed);
        }
        break;
    /* 2 step sounds, 1 random-pick sound. */
    case 0x20C:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 3, speed);
        }
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x62, t, 0, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound. */
    case 0x20D:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x12, t, 2, 8, speed);
        } else {
            func_0056AD50(0x12, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound. */
    case 0x20E:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x20, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x20, t, 0, 3, speed);
        }
        Actor_SoundAtFrame(0x46, t, 0, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound. */
    case 0x20F:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x12, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x12, t, 0, 3, speed);
        }
        Actor_SoundAtFrame(0x5A, t, 0, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound. */
    case 0x210:
        Actor_SoundAtFrame(8, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0xC, t, 2, 8, speed);
        } else {
            func_0056AD50(0xC, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x211:
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        Actor_SoundAtFrame(0x56, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x212:
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        Actor_SoundAtFrame(0x5A, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound. */
    case 0x213:
        Actor_SoundAtFrame(0xE, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x20, t, 1, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x214:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x44, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x215:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4A, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 1), 1 random-pick sound. */
    case 0x216:
        Actor_SoundAtFrame(0xE, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x20, t, 2, 8, speed);
        } else {
            func_0056AD50(0x20, t, 0, 2, speed);
        }
        Actor_SoundAtFrame(0x22, t, 1, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x21A:
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4A, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x21B:
        Actor_SoundAtFrame(0x44, t, 0, 0, speed);
        Actor_SoundAtFrame(0x78, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x21C:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x21D:
        Actor_SoundAtFrame(0x18, t, 0, 0, speed);
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x21E:
        Actor_SoundAtFrame(0x96, t, 0, 0, speed);
        Actor_SoundAtFrame(0xA2, t, 0, 0, speed);
        break;
    /* 1 step sound, 1 sound. */
    case 0x222:
        Actor_SoundAtFrame(0x64, t, 0, 0, speed);
        MotEvent_Sound(0x2C, t, 0, 6, speed);
        break;
    /* 1 step sound. */
    case 0x223:
        Actor_SoundAtFrame(0x54, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x229:
        Actor_SoundAtFrame(0x64, t, 0, 0, speed);
        break;
    /* Same events as motion 0x85. */
    case 0x22A:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x22E:
        Actor_SoundAtFrame(0x40, t, 0, 0, speed);
        Actor_SoundAtFrame(0x60, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 4), 7 random-pick sounds, 1 sound. */
    case 0x234:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1A, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1A, t, 0, 2, speed);
        }
        MotEvent_Sound(0x94, t, 0, 6, speed);
        MotEvent_Sound(0x94, t, 2, 0xC, speed);
        MotEvent_Sound(0xE8, t, 2, 0xC, speed);
        MotEvent_Sound(0x136, t, 2, 0xC, speed);
        MotEvent_Sound(0x162, t, 2, 0xC, speed);
        MotEvent_Sound(0x1A8, t, 2, 0xC, speed);
        MotEvent_Sound(0x1DA, t, 2, 0xC, speed);
        Actor_SoundAtFrame(0x1F6, t, 4, 0, speed);
        Actor_SoundAtFrame(0x23A, t, 4, 0, speed);
        break;
    /* 3 step sounds (kind 0/4). */
    case 0x235:
        Actor_SoundAtFrame(0x12A, t, 0, 0, speed);
        Actor_SoundAtFrame(0xA, t, 4, 0, speed);
        Actor_SoundAtFrame(0x3E, t, 4, 0, speed);
        break;
    /* 1 step sound. */
    case 0x236:
        Actor_SoundAtFrame(0x5C, t, 0, 0, speed);
        break;
    /* 1 step sound, 4 random-pick sounds, 1 sound. */
    case 0x237:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 2, speed);
        }
        MotEvent_Sound(0x94, t, 0, 6, speed);
        MotEvent_Sound(0x94, t, 2, 0xC, speed);
        MotEvent_Sound(0xD8, t, 2, 0xC, speed);
        MotEvent_Sound(0x112, t, 2, 0xC, speed);
        Actor_SoundAtFrame(0x1A6, t, 0, 0, speed);
        break;
    /* 1 effect of kind 4, 1 sound by id, some only under a condition. */
    case 0x1CD:
    case 0x1CE:
    case 0x1CF:
        MotEvent_Effect(0x3E, t, 4, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x3E, t, 0, 6, speed);
        if (t->layers[1].frame >= 30.0f && t->layers[1].frame < 86.0f) {
            t->unkCBD = 1;
        }
        break;
    /* 1 sound by id, a weapon channel change, some only under a condition. */
    case 0x1DF:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 3, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x36, t, 0, 2, speed);
        if (t->layers[1].frame >= 4.0f) {
            t->unkCBD = 1;
        }
        break;
    /* 1 sound by id, a weapon channel change, some only under a condition. */
    case 0x1E0:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        if (t->layers[1].frame < 34.0f) {
            t->unkCBD = 1;
        }
        break;
    /* 2 step sounds (bone 6/9). */
    case 0x246:
        Actor_SoundAtFrame(0x24, t, 0, 6, speed);
        Actor_SoundAtFrame(0x3C, t, 0, 9, speed);
        break;
    /* 4 step sounds (kind 0/3, bone 6/8/9). */
    case 0x247:
        Actor_SoundAtFrame(0x36, t, 0, 9, speed);
        Actor_SoundAtFrame(0x54, t, 0, 6, speed);
        Actor_SoundAtFrame(0x7C, t, 3, 8, speed);
        Actor_SoundAtFrame(0xA2, t, 0, 6, speed);
        break;
    /* 2 step sounds (bone 6/9). */
    case 0x248:
        Actor_SoundAtFrame(0x16, t, 0, 9, speed);
        Actor_SoundAtFrame(0x3E, t, 0, 6, speed);
        break;
    /* 5 step sounds (bone 6/9). */
    case 0x249:
        Actor_SoundAtFrame(0x20, t, 0, 9, speed);
        Actor_SoundAtFrame(0x64, t, 0, 6, speed);
        Actor_SoundAtFrame(0x84, t, 0, 9, speed);
        Actor_SoundAtFrame(0xAE, t, 0, 6, speed);
        Actor_SoundAtFrame(0xCC, t, 0, 9, speed);
        break;
    /* 2 step sounds (bone 6/9). */
    case 0x24A:
        Actor_SoundAtFrame(0x1C, t, 0, 9, speed);
        Actor_SoundAtFrame(0x34, t, 0, 6, speed);
        break;
    /* 2 step sounds (bone 6/9). */
    case 0x24B:
        Actor_SoundAtFrame(0x1C, t, 0, 6, speed);
        Actor_SoundAtFrame(0x34, t, 0, 9, speed);
        break;
    /* 1 step sound (bone 9), 4 random-pick sounds. */
    case 0x24D:
        Actor_SoundAtFrame(0x36, t, 0, 9, speed);
        MotEvent_Sound(0x72, t, 2, 0xC, speed);
        MotEvent_Sound(0xB2, t, 2, 0xC, speed);
        MotEvent_Sound(0xEA, t, 2, 0xC, speed);
        MotEvent_Sound(0x112, t, 2, 0xC, speed);
        break;
    /* 6 step sounds (kind 0/4, bone 6/9), 2 random-pick sounds. */
    case 0x24E:
        Actor_SoundAtFrame(2, t, 4, 0, speed);
        Actor_SoundAtFrame(0x38, t, 4, 0, speed);
        MotEvent_Sound(0x6E, t, 2, 0xC, speed);
        MotEvent_Sound(0x94, t, 2, 0xC, speed);
        Actor_SoundAtFrame(0xCC, t, 0, 6, speed);
        Actor_SoundAtFrame(0xF2, t, 0, 9, speed);
        Actor_SoundAtFrame(0x12A, t, 0, 6, speed);
        Actor_SoundAtFrame(0x146, t, 0, 9, speed);
        break;
    /* 1 random-pick sound. */
    case 0x24F:
        MotEvent_Sound(0, t, 2, 1, speed);
        break;
    /* 2 step sounds. */
    case 0x253:
        Actor_SoundAtFrame(8, t, 0, 0, speed);
        Actor_SoundAtFrame(0x13, t, 0, 0, speed);
        break;
    /* 1 step sound, 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x254:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 1, speed);
        MotEvent_Sound(0x14, t, 2, 3, speed);
        MotEvent_Attack(0x12, t, 2, 0, speed);
        MotEvent_Attack(0x22, t, 3, 0, speed);
        break;
    /* 1 step sound, 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x255:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 1, speed);
        MotEvent_Sound(0x14, t, 2, 3, speed);
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        MotEvent_Attack(0x14, t, 2, 0, speed);
        MotEvent_Attack(0x20, t, 3, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound, 1 effect of kind 3, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x256:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x5E, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x18, t, 0, 1, speed);
        MotEvent_Sound(0x18, t, 2, 3, speed);
        MotEvent_Effect(0x1E, t, 3, 0x12, 0, speed);
        MotEvent_Attack(0x1A, t, 2, 0, speed);
        MotEvent_Attack(0x26, t, 3, 0, speed);
        break;
    /* Same events as motion 0xE3. */
    case 0x257:
        Actor_SoundAtFrame(0xA, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x258:
        func_0056AC10(0x10, t, 0, 0, speed);
        func_0056AC10(0x26, t, 0, 0, speed);
        break;
    /* 2 step sounds on layer 0's animation. */
    case 0x259:
        func_0056AC10(0x14, t, 0, 0, speed);
        func_0056AC10(0x28, t, 0, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x25A:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x5E, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x22, t, 0, 1, speed);
        MotEvent_Sound(0x22, t, 2, 3, speed);
        MotEvent_Attack(0x24, t, 2, 0, speed);
        MotEvent_Attack(0x2A, t, 3, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x25B:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x5E, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x24, t, 0, 1, speed);
        MotEvent_Sound(0x24, t, 2, 3, speed);
        MotEvent_Attack(0x26, t, 2, 0, speed);
        MotEvent_Attack(0x2C, t, 3, 0, speed);
        break;
    /* 2 step sounds, 1 random-pick sound, 1 shot fired, 1 hit flag set, 1 sound by id. */
    case 0x25C:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x5E, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x22, t, 0, 1, speed);
        MotEvent_Sound(0x22, t, 2, 3, speed);
        MotEvent_Attack(0x24, t, 2, 0, speed);
        MotEvent_Attack(0x2A, t, 3, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x25D:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2C, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x25E:
        Actor_SoundAtFrame(0x23, t, 0, 0, speed);
        Actor_SoundAtFrame(0x46, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x25F:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x44, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x263:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3C, t, 0, 0, speed);
        break;
    /* Same events as motion 0x263. */
    case 0x266:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x28, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3C, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x268:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x269:
        Actor_SoundAtFrame(0x12, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2B, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x26B:
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        break;
    /* 2 step sounds (bone 6/9). */
    case 0x2D5:
        Actor_SoundAtFrame(0x22, t, 0, 6, speed);
        Actor_SoundAtFrame(0x3C, t, 0, 9, speed);
        break;
    /* 1 step sound (bone 6). */
    case 0x2D6:
        Actor_SoundAtFrame(0x2E, t, 0, 6, speed);
        break;
    /* 2 step sounds (bone 6). */
    case 0x2D7:
        Actor_SoundAtFrame(0x32, t, 0, 6, speed);
        Actor_SoundAtFrame(0x54, t, 0, 6, speed);
        break;
    /* 3 step sounds (kind 0/3). */
    case 0x2D8:
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        Actor_SoundAtFrame(0x8A, t, 3, 0, speed);
        Actor_SoundAtFrame(0xC4, t, 3, 0, speed);
        break;
    /* 2 step sounds (kind 3). */
    case 0x2D9:
        Actor_SoundAtFrame(0x18, t, 3, 0, speed);
        Actor_SoundAtFrame(0x6E, t, 3, 0, speed);
        break;
    /* 3 step sounds (kind 0/3). */
    case 0x2E1:
        Actor_SoundAtFrame(0x18, t, 3, 0, speed);
        Actor_SoundAtFrame(0x34, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4A, t, 0, 0, speed);
        break;
    /* 2 step sounds (kind 0/3). */
    case 0x2DD:
        Actor_SoundAtFrame(0x30, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4B, t, 3, 0, speed);
        break;
    /* 2 step sounds (kind 4). */
    case 0x2DE:
        Actor_SoundAtFrame(2, t, 4, 0, speed);
        Actor_SoundAtFrame(0x4C, t, 4, 0, speed);
        break;
    /* 1 step sound (kind 4). */
    case 0x2DF:
        Actor_SoundAtFrame(0x18, t, 4, 0, speed);
        break;
    /* 1 step sound. */
    case 0x2E3:
        Actor_SoundAtFrame(0x3A, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x2F8:
        Actor_SoundAtFrame(0xE, t, 0, 0, speed);
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        break;
    /* 4 step sounds. */
    case 0x302:
        Actor_SoundAtFrame(0xA, t, 0, 0, speed);
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        Actor_SoundAtFrame(0x30, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        break;
    /* Same events as motion 0x302. */
    case 0x303:
        Actor_SoundAtFrame(0xA, t, 0, 0, speed);
        Actor_SoundAtFrame(0x20, t, 0, 0, speed);
        Actor_SoundAtFrame(0x30, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x305:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x34, t, 0, 0, speed);
        Actor_SoundAtFrame(0x50, t, 0, 0, speed);
        break;
    /* Same events as motion 0x305. */
    case 0x306:
        Actor_SoundAtFrame(0x1A, t, 0, 0, speed);
        Actor_SoundAtFrame(0x34, t, 0, 0, speed);
        Actor_SoundAtFrame(0x50, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x307:
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        Actor_SoundAtFrame(0x44, t, 0, 0, speed);
        break;
    /* Same events as motion 0x307. */
    case 0x308:
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        Actor_SoundAtFrame(0x36, t, 0, 0, speed);
        Actor_SoundAtFrame(0x44, t, 0, 0, speed);
        break;
    /* 5 step sounds. */
    case 0x309:
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        Actor_SoundAtFrame(0x68, t, 0, 0, speed);
        Actor_SoundAtFrame(0x8A, t, 0, 0, speed);
        Actor_SoundAtFrame(0xAC, t, 0, 0, speed);
        break;
    /* 5 step sounds. */
    case 0x30A:
        Actor_SoundAtFrame(0x22, t, 0, 0, speed);
        Actor_SoundAtFrame(0x42, t, 0, 0, speed);
        Actor_SoundAtFrame(0x68, t, 0, 0, speed);
        Actor_SoundAtFrame(0x88, t, 0, 0, speed);
        Actor_SoundAtFrame(0xAC, t, 0, 0, speed);
        break;
    /* Same events as motion 0x26B. */
    case 0x30B:
        Actor_SoundAtFrame(0x24, t, 0, 0, speed);
        break;
    /* 2 step sounds, 1 sound. */
    case 0x30E:
        Actor_SoundAtFrame(0x14E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x178, t, 0, 0, speed);
        MotEvent_Sound(0x3E, t, 0, 6, speed);
        break;
    /* 3 step sounds. */
    case 0x318:
        Actor_SoundAtFrame(0x48, t, 0, 0, speed);
        Actor_SoundAtFrame(0x60, t, 0, 0, speed);
        Actor_SoundAtFrame(0x7D, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0x319:
        Actor_SoundAtFrame(0x3C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3F, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x355:
        Actor_SoundAtFrame(0x19, t, 0, 0, speed);
        break;
    /* Same events as motion 0x355. */
    case 0x357:
        Actor_SoundAtFrame(0x19, t, 0, 0, speed);
        break;
    /* Same events as motion 0x160. */
    case 0x358:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        break;
    /* Same events as motion 0x223. */
    case 0x35A:
        Actor_SoundAtFrame(0x54, t, 0, 0, speed);
        break;
    /* 10 step sounds. */
    case 0x364:
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x32, t, 0, 0, speed);
        Actor_SoundAtFrame(0xA, t, 0, 0, speed);
        Actor_SoundAtFrame(0x96, t, 0, 0, speed);
        Actor_SoundAtFrame(0xAA, t, 0, 0, speed);
        Actor_SoundAtFrame(0xD5, t, 0, 0, speed);
        Actor_SoundAtFrame(0xE4, t, 0, 0, speed);
        Actor_SoundAtFrame(0xFD, t, 0, 0, speed);
        Actor_SoundAtFrame(0x195, t, 0, 0, speed);
        Actor_SoundAtFrame(0x1B5, t, 0, 0, speed);
        break;
    /* 4 step sounds, 1 random-pick sound, some only under a condition. */
    case 0x2FB:
        MotEvent_Sound(0x36, t, 2, 3, speed);
        Actor_SoundAtFrame(0x14, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        if (t->unkBBC != 0x10000) {
            Actor_SoundAtFrame(0x6E, t, 0, 0, speed);
            Actor_SoundAtFrame(0x72, t, 0, 0, speed);
        }
        break;
    /* 2 step sounds. */
    case 0x310:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2A, t, 0, 0, speed);
        break;
    /* 7 step sounds. */
    case 0x379:
        Actor_SoundAtFrame(0x1E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x3C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x6C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x78, t, 0, 0, speed);
        Actor_SoundAtFrame(0x9E, t, 0, 0, speed);
        Actor_SoundAtFrame(0xB0, t, 0, 0, speed);
        break;
    /* 4 step sounds, 1 random-pick sound. */
    case 0x37A:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        MotEvent_Sound(0, t, 2, 3, speed);
        Actor_SoundAtFrame(0x86, t, 0, 0, speed);
        Actor_SoundAtFrame(0xBC, t, 0, 0, speed);
        break;
    /* 1 random-pick sound. */
    case 0x37B:
        MotEvent_Sound(0, t, 2, 3, speed);
        break;
    /* Same events as motion 0x24F. */
    case 0x37F:
        MotEvent_Sound(0, t, 2, 1, speed);
        break;
    /* 2 step sounds, 1 sound. */
    case 0x380:
        Actor_SoundAtFrame(0x154, t, 0, 0, speed);
        Actor_SoundAtFrame(0x180, t, 0, 0, speed);
        MotEvent_Sound(0x4A, t, 0, 6, speed);
        break;
    /* 4 step sounds. */
    case 0x381:
        Actor_SoundAtFrame(0xD7, t, 0, 0, speed);
        Actor_SoundAtFrame(0xEE, t, 0, 0, speed);
        Actor_SoundAtFrame(0x129, t, 0, 0, speed);
        Actor_SoundAtFrame(0x139, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x382:
        Actor_SoundAtFrame(0xD, t, 0, 0, speed);
        Actor_SoundAtFrame(0x7F, t, 0, 0, speed);
        Actor_SoundAtFrame(0x150, t, 0, 0, speed);
        break;
    /* 1 sound. */
    case 0x383:
        MotEvent_Sound(0, t, 0, 5, speed);
        break;
    /* 1 step sound. */
    case 0x385:
        Actor_SoundAtFrame(0x26, t, 0, 0, speed);
        break;
    /* 4 step sounds, 1 random-pick sound. */
    case 0x386:
        Actor_SoundAtFrame(0xC, t, 0, 0, speed);
        Actor_SoundAtFrame(0x16, t, 0, 0, speed);
        MotEvent_Sound(0x24, t, 2, 3, speed);
        Actor_SoundAtFrame(0x48, t, 0, 0, speed);
        Actor_SoundAtFrame(0x4C, t, 0, 0, speed);
        break;
    /* 1 step sound. */
    case 0x38E:
        Actor_SoundAtFrame(0x1C, t, 0, 0, speed);
        break;
    /* 3 step sounds. */
    case 0x97:
        Actor_SoundAtFrame(0x4C, t, 0, 0, speed);
        Actor_SoundAtFrame(0x86, t, 0, 0, speed);
        Actor_SoundAtFrame(0x96, t, 0, 0, speed);
        break;
    /* 4 step sounds. */
    case 0xAA:
        Actor_SoundAtFrame(0x19, t, 0, 0, speed);
        Actor_SoundAtFrame(0x2E, t, 0, 0, speed);
        Actor_SoundAtFrame(0x96, t, 0, 0, speed);
        Actor_SoundAtFrame(0xAC, t, 0, 0, speed);
        break;
    /* 4 step sounds. */
    case 0xB2:
        Actor_SoundAtFrame(0x10, t, 0, 0, speed);
        Actor_SoundAtFrame(0x34, t, 0, 0, speed);
        Actor_SoundAtFrame(0x96, t, 0, 0, speed);
        Actor_SoundAtFrame(0xAC, t, 0, 0, speed);
        break;
    /* 2 step sounds. */
    case 0xBA:
        Actor_SoundAtFrame(0xBC, t, 0, 0, speed);
        Actor_SoundAtFrame(0xFC, t, 0, 0, speed);
        break;
    /* 1 random-pick sound. */
    case 0x399:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xE, t, 2, 8, speed);
        } else {
            func_0056AD50(0xE, t, 0, 2, speed);
        }
        break;
    /* 2 random-pick sounds. */
    case 0x39A:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xA, t, 2, 8, speed);
        } else {
            func_0056AD50(0xA, t, 0, 2, speed);
        }
        MotEvent_Sound(0x26, t, 2, 0xC, speed);
        break;
    /* Same events as motion 0x39A. */
    case 0x39B:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xA, t, 2, 8, speed);
        } else {
            func_0056AD50(0xA, t, 0, 2, speed);
        }
        MotEvent_Sound(0x26, t, 2, 0xC, speed);
        break;
    /* 1 step sound. */
    case 0x39E:
        Actor_SoundAtFrame(4, t, 0, 0, speed);
        break;
    /* 2 sounds by id, a weapon channel change. */
    case 0x18D:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, t, 0, 4, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, t, 0, 4, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 2, 0, speed);
        break;
    /* 1 sound by id, a weapon channel change. */
    case 0x18E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 2, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 3, 0, speed);
        break;
    /* No events of its own. */
    case 0x190:
        break;
    /* 1 sound by id. */
    case 0x191:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 0x19, speed);
        break;
    /* 1 sound by id, a hand item effect, some only under a condition. */
    case 0x192:
        create_actor_effect_callback_after_resource_frame_crossing_candidate(0, t, 0, speed);
        if (gWeapons[t->unkCB8][0] & 0x20) {
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 7, speed);
        }
        break;
    /* 1 sound by id, a weapon channel change. */
    case 0x193:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 0x18, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0x22, t, 5, 0, speed);
        break;
    }
    MotionEvents_005755B0(t, speed);
}
