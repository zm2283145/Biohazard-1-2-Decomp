/* FILE 2 ONLY | game > player > motion events > motion_events_6_f2.c */
/* Sounds, attacks and effects that go with each character motion. */

#include "common.h"
#include "motionbank.h"

/* Motion events of the characters' motion set 0: the footsteps, sounds, attacks and effects of layer 0's motion,
   then of layer 1's, then the events sets 0 and 1 share. */
void MotionEvents_005661C0(BankMotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0xA0:
        func_0056AC10(0xE, t, 0, 0, speed);
        func_0056AC10(0x2E, t, 0, 0, speed);
        break;
    case 0xA1:
        func_0056AC10(0xE, t, 0, 0, speed);
        func_0056AC10(0x2E, t, 0, 0, speed);
        break;
    case 0xA2:
        func_0056AC10(0x18, t, 0, 0, speed);
        func_0056AC10(0x34, t, 0, 0, speed);
        break;
    case 0xA3:
        func_0056AC10(0x18, t, 0, 0, speed);
        func_0056AC10(0x34, t, 0, 0, speed);
        break;
    case 0xA4:
        func_0056AC10(0x12, t, 0, 0, speed);
        func_0056AC10(0x32, t, 0, 0, speed);
        break;
    case 0xA5:
        func_0056AC10(0x28, t, 0, 0, speed);
        func_0056AC10(0x46, t, 0, 0, speed);
        break;
    case 0xA6:
        func_0056AC10(0x1E, t, 0, 0, speed);
        func_0056AC10(0x3E, t, 0, 0, speed);
        break;
    case 0xA7:
        func_0056AC10(0x24, t, 0, 0, speed);
        func_0056AC10(0x40, t, 0, 0, speed);
        break;
    case 0xAF:
        func_0056AC10(1, t, 0, 0, speed);
        func_0056AC10(0x1F, t, 0, 0, speed);
        break;
    case 0xB0:
        func_0056AC10(0x19, t, 0, 0, speed);
        func_0056AC10(0x41, t, 0, 0, speed);
        break;
    case 0x11F:
        func_0056AC10(0xE, t, 0, 0, speed);
        func_0056AC10(0x48, t, 0, 0, speed);
        break;
    case 0x120:
        func_0056AC10(0x2C, t, 0, 0, speed);
        func_0056AC10(0x50, t, 0, 0, speed);
        break;
    case 0x121:
        func_0056AC10(0x2C, t, 0, 0, speed);
        func_0056AC10(0x5E, t, 0, 0, speed);
        break;
    case 0x122:
        func_0056AC10(0x32, t, 0, 0, speed);
        func_0056AC10(0x5C, t, 0, 0, speed);
        break;
    case 0x17A:
        func_0056AC10(0x12, t, 0, 0, speed);
        func_0056AC10(0x24, t, 0, 0, speed);
        break;
    case 0x17B:
        func_0056AC10(4, t, 0, 0, speed);
        func_0056AC10(0xA, t, 0, 0, speed);
        break;
    case 0x1A2:
        func_0056AC10(0x20, t, 0, 0, speed);
        func_0056AC10(0x30, t, 0, 0, speed);
        break;
    case 0x1A3:
        func_0056AC10(0x12, t, 0, 0, speed);
        func_0056AC10(0x20, t, 0, 0, speed);
        break;
    case 0x260:
        func_0056AC10(0x24, t, 0, 0, speed);
        func_0056AC10(0x54, t, 0, 0, speed);
        break;
    case 0x261:
        func_0056AC10(0x38, t, 0, 0, speed);
        func_0056AC10(0x70, t, 0, 0, speed);
        break;
    case 0x262:
        func_0056AC10(0x1A, t, 0, 0, speed);
        func_0056AC10(0x52, t, 0, 0, speed);
        break;
    case 0x26C:
        func_0056AC10(0x1E, t, 0, 0, speed);
        func_0056AC10(0x50, t, 0, 0, speed);
        break;
    }

    switch ((u16)t->layers[1].frame) {
    case 0x65:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x46, t, 0, 0, speed);
        func_0056AB70(0x74, t, 0, 0, speed);
        MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x74, t, 6, 0x81, 0, speed);
        break;
    case 0x66:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x46, t, 0, 0, speed);
        func_0056AB70(0x72, t, 0, 0, speed);
        func_0056AB70(0xA0, t, 0, 0, speed);
        MotEvent_Effect(0x1C, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x46, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x72, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0xA0, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_0056AB70(0x1E, t, 1, 0, speed);
        func_0056AB70(0x36, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x2A, t, 2, 8, speed);
        } else {
            func_0056AD50(0x2A, t, 0, 2, speed);
        }
        MotEvent_Effect(0x1E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, t, 1, 0, speed);
        func_0056AB70(0x18, t, 1, 0, speed);
        break;
    case 0x7C:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x56, t, 0, 0, speed);
        MotEvent_Effect(0x1C, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x56, t, 6, 0x82, 0, speed);
        break;
    case 0x7D:
        func_0056AB70(0x1A, t, 1, 0, speed);
        func_0056AB70(0x32, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 2, speed);
        }
        MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x32, t, 6, 0x82, 0, speed);
        break;
    case 0x7E:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x3C, t, 0, 0, speed);
        func_0056AB70(0x66, t, 0, 0, speed);
        func_0056AB70(0x96, t, 0, 0, speed);
        MotEvent_Effect(0x10, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x3C, t, 6, 0x42, 0, speed);
        MotEvent_Effect(0x66, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x96, t, 6, 0x42, 0, speed);
        break;
    case 0x7F:
        func_0056AB70(0, t, 1, 0, speed);
        func_0056AB70(0x14, t, 1, 0, speed);
        break;
    case 0x83:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x40, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x40, t, 0, 3, speed);
        }
        break;
    case 0x84:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1C, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x1C, t, 0, 3, speed);
        }
        break;
    case 0x85:
        func_0056AB70(0xA, t, 0, 0, speed);
        break;
    case 0x86:
        func_0056AB70(0xC, t, 0, 0, speed);
        break;
    case 0x87:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x52, t, 0, 0, speed);
        func_0056AB70(0x3C, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x5C, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x5C, t, 0, 3, speed);
        }
        func_0056AB70(0x68, t, 3, 0, speed);
        break;
    case 0x88:
        func_0056AB70(0x2A, t, 0, 0, speed);
        func_0056AB70(0x2C, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x70, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x70, t, 0, 3, speed);
        }
        break;
    case 0x89:
        func_0056AB70(0x30, t, 0, 0, speed);
        func_0056AB70(0x4C, t, 0, 0, speed);
        func_0056AB70(0x6C, t, 0, 0, speed);
        func_0056AB70(0x58, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x7E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x7E, t, 0, 2, speed);
        }
        break;
    case 0x8A:
        func_0056AB70(0x28, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x32, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x32, t, 0, 3, speed);
        }
        break;
    case 0x8B:
        func_0056AB70(0x28, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x32, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x32, t, 0, 3, speed);
        }
        break;
    case 0x92:
        func_0056AB70(0x2A, t, 0, 0, speed);
        func_0056AB70(0x4C, t, 0, 0, speed);
        break;
    case 0x8D:
        func_0056AB70(0xA, t, 0, 0, speed);
        func_0056AB70(0x16, t, 0, 0, speed);
        break;
    case 0x8E:
        func_0056AB70(0x50, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x36, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x36, t, 0, 3, speed);
        }
        break;
    case 0x8F:
        func_0056AB70(8, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0xA, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0xA, t, 0, 3, speed);
        }
        break;
    case 0x95:
        func_0056AB70(0x20, t, 0, 0, speed);
        func_0056AB70(0x32, t, 0, 0, speed);
        break;
    case 0x99:
        func_0056AB70(0x5C, t, 2, 0, speed);
        func_0056AB70(0xBA, t, 2, 0, speed);
        break;
    case 0x9A:
        func_0056AB70(0x30, t, 2, 0, speed);
        func_0056AB70(0x5E, t, 2, 0, speed);
        func_0056AB70(0x7E, t, 0, 0, speed);
        break;
    case 0x9C:
        break;
    case 0x9F:
        break;
    case 0xC1:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x5E, t, 0, 0, speed);
        break;
    case 0xC2:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x86, t, 0, 0, speed);
        break;
    case 0xD5:
        func_0056AB70(0xC, t, 0, 0, speed);
        break;
    case 0xD7:
        func_0056AB70(0xC, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 0, speed);
        MotEvent_Attack(0x12, t, 1, 0, speed);
        MotEvent_Attack(0x28, t, 3, 0, speed);
        MotEvent_Attack(0x2A, t, 1, 0, speed);
        MotEvent_Attack(0x40, t, 3, 0, speed);
        MotEvent_Attack(0x42, t, 1, 0, speed);
        break;
    case 0xFC:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 0, speed);
        MotEvent_Attack(0x12, t, 1, 0, speed);
        MotEvent_Attack(0x28, t, 3, 0, speed);
        MotEvent_Attack(0x2A, t, 1, 0, speed);
        MotEvent_Attack(0x40, t, 3, 0, speed);
        MotEvent_Attack(0x42, t, 1, 0, speed);
        break;
    case 0xFD:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 0, speed);
        MotEvent_Attack(0x12, t, 1, 0, speed);
        MotEvent_Attack(0x28, t, 3, 0, speed);
        MotEvent_Attack(0x2A, t, 1, 0, speed);
        MotEvent_Attack(0x40, t, 3, 0, speed);
        MotEvent_Attack(0x42, t, 1, 0, speed);
        break;
    case 0xE3:
        func_0056AB70(0xC, t, 0, 0, speed);
        break;
    case 0xE7:
        func_0056AB70(2, t, 0, 0, speed);
        func_0056AB70(0x29, t, 0, 0, speed);
        func_0056AB70(0x49, t, 0, 0, speed);
        func_0056AB70(0x74, t, 0, 0, speed);
        func_0056AB70(0xBE, t, 0, 0, speed);
        break;
    case 0xE8:
        func_0056AB70(0, t, 0, 0, speed);
        func_0056AB70(0x18, t, 0, 0, speed);
        func_0056AB70(0x68, t, 0, 0, speed);
        func_0056AB70(0x85, t, 0, 0, speed);
        func_0056AB70(0xA5, t, 0, 0, speed);
        func_0056AB70(0xC4, t, 0, 0, speed);
        break;
    case 0xE9:
        MotEvent_Sound(0xA, t, 2, 3, speed);
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x2A, t, 0, 0, speed);
        MotEvent_Attack(0xA, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        break;
    case 0xED:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x1E, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        break;
    case 0x11E:
        func_0056AB70(0x3A, t, 0, 0, speed);
        MotEvent_Sound(0x12, t, 2, 3, speed);
        MotEvent_Attack(0x10, t, 0, 0x7E, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    case 0x154:
        func_0056AB70(0x1E, t, 0, 6, speed);
        func_0056AB70(0x44, t, 0, 9, speed);
        break;
    case 0x155:
        func_0056AB70(0x18, t, 0, 6, speed);
        func_0056AB70(0x30, t, 0, 9, speed);
        func_0056AB70(0x46, t, 0, 6, speed);
        func_0056AB70(0x60, t, 0, 9, speed);
        func_0056AB70(0x7E, t, 0, 6, speed);
        break;
    case 0x156:
        func_0056AB70(0x18, t, 0, 9, speed);
        func_0056AB70(0x54, t, 0, 9, speed);
        func_0056AB70(0x72, t, 0, 6, speed);
        break;
    case 0x157:
        func_0056AB70(8, t, 0, 6, speed);
        func_0056AB70(0x1A, t, 0, 9, speed);
        func_0056AB70(0x56, t, 0, 9, speed);
        func_0056AB70(0x6A, t, 0, 6, speed);
        func_0056AB70(0x84, t, 0, 9, speed);
        func_0056AB70(0xA0, t, 0, 6, speed);
        break;
    case 0x158:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    case 0x159:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    case 0x15A:
    case 0x15B:
        if (t->unk54B == 0x39) {
            MotEvent_Attack(1, t, 0, 0xC8, speed);
            MotEvent_Attack(0x64, t, 3, 0, speed);
        }
        break;
    case 0x15C:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    case 0x15D:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    case 0x160:
        func_0056AB70(0x12, t, 0, 0, speed);
        break;
    case 0x165:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x24, t, 0, 0, speed);
        break;
    case 0x169:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x20, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        break;
    case 0x172:
        func_0056AB70(8, t, 0, 0, speed);
        break;
    case 0x174:
        func_0056AB70(0x10, t, 0, 0, speed);
        break;
    case 0x17D:
        func_0056AB70(8, t, 0, 0, speed);
        break;
    case 0x19A:
        func_0056AB70(0x16, t, 0, 0, speed);
        break;
    case 0x19C:
    case 0x19F:
    case 0x1A1:
        MotEvent_Effect(0x28, t, 4, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x28, t, 0, 6, speed);
        break;
    case 0x19D:
        func_0056AB70(8, t, 0, 0, speed);
        func_0056AB70(0x1C, t, 0, 0, speed);
        break;
    case 0x1A4:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        break;
    case 0x1A5:
        func_0056AB70(0x1E, t, 0, 0, speed);
        func_0056AB70(0x46, t, 0, 0, speed);
        break;
    case 0x1A6:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 2, speed);
        break;
    case 0x1A7:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        break;
    case 0x1F2:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, t, 0, 2, speed);
        if (t->layers[1].unk0 >= 4.0f) {
            t->unkCBD = 2;
        }
        break;
    case 0x1F3:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        if (t->layers[1].unk0 < 10.0f) {
            t->unkCBD = 2;
        }
        break;
    case 0x1A9:
        func_0056AB70(0x16, t, 0, 0, speed);
        break;
    case 0x1AC:
        func_0056AB70(0xA, t, 0, 0, speed);
        func_0056AB70(0x1C, t, 0, 0, speed);
        break;
    case 0x1B1:
        func_0056AB70(0x22, t, 0, 0, speed);
        break;
    case 0x1B2:
        func_0056AB70(0x20, t, 0, 0, speed);
        break;
    case 0x1B3:
        func_0056AB70(0xE, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        break;
    case 0x1B4:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x44, t, 0, 0, speed);
        break;
    case 0x115:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        break;
    case 0x113:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        break;
    case 0x117:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        break;
    case 0x116:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    case 0x114:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    case 0x118:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    case 0x1D0:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x18, t, 0, 0, speed);
        break;
    case 0x1D2:
        func_0056AB70(0x20, t, 0, 0, speed);
        func_0056AB70(0x2E, t, 0, 0, speed);
        break;
    case 0x1D3:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x20, t, 0, 0, speed);
        break;
    case 0x1D5:
        func_0056AB70(0x20, t, 0, 0, speed);
        func_0056AB70(0x2E, t, 0, 0, speed);
        break;
    case 0x1D7:
        func_0056AB70(0x20, t, 0, 0, speed);
        func_0056AB70(0x2E, t, 0, 0, speed);
        break;
    case 0x1D8:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x20, t, 0, 0, speed);
        break;
    case 0x1D9:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x20, t, 0, 0, speed);
        break;
    case 0x1DB:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 2, 0, speed);
        MotEvent_Effect(0, t, 5, 0x1D, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 2, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x38, t, 0, 3, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x62, t, 0, 0x18, speed);
        break;
    case 0x1DC:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        break;
    case 0x1DD:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x48, t, 0, 0, speed);
        break;
    case 0xEB:
        func_0056AB70(0xE, t, 0, 0, speed);
        break;
    case 0xEC:
        break;
    case 0x108:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 2, 0, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    case 0x109:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 2, 0, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    case 0x10A:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 1, speed);
        MotEvent_Sound(0xE, t, 2, 3, speed);
        MotEvent_Attack(0xE, t, 2, 0, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    case 0x10C:
        func_0056AB70(0x16, t, 0, 0, speed);
        break;
    case 0x10D:
        func_0056AB70(0xC, t, 0, 0, speed);
        break;
    case 0x10E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    case 0x10F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    case 0x110:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    case 0x346:
        func_0056AB70(0x1E, t, 0, 0, speed);
        func_0056AB70(0x32, t, 0, 0, speed);
        break;
    case 0x348:
        func_0056AB70(0x28, t, 0, 0, speed);
        func_0056AB70(0x40, t, 0, 0, speed);
        break;
    case 0x349:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x22, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        break;
    case 0x34E:
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x28, t, 0, 0, speed);
        break;
    case 0x350:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x2A, t, 0, 0, speed);
        break;
    case 0x351:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x22, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        break;
    case 0x1F9:
        func_0056AB70(0x18, t, 0, 0, speed);
        func_0056AB70(0x2E, t, 0, 0, speed);
        func_0056AB70(0x5A, t, 0, 0, speed);
        break;
    case 0x1FB:
        func_0056AB70(0x20, t, 0, 0, speed);
        func_0056AB70(0x32, t, 0, 0, speed);
        func_0056AB70(0x60, t, 0, 0, speed);
        break;
    case 0x1FF:
        func_0056AB70(0x20, t, 0, 0, speed);
        func_0056AB70(0x32, t, 0, 0, speed);
        func_0056AB70(0x46, t, 0, 0, speed);
        break;
    case 0x200:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x2A, t, 0, 0, speed);
        func_0056AB70(0x38, t, 0, 0, speed);
        func_0056AB70(0x50, t, 0, 0, speed);
        break;
    case 0x201:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x54, t, 2, 0, speed);
        func_0056AB70(0x130, t, 0, 0, speed);
        func_0056AB70(0x172, t, 0, 0, speed);
        break;
    case 0x205:
        func_0056AB70(4, t, 0, 0, speed);
        func_0056AB70(0x40, t, 0, 0, speed);
        break;
    case 0x206:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x50, t, 0, 0, speed);
        break;
    case 0x207:
        func_0056AB70(0x10, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x22, t, 2, 8, speed);
        } else {
            func_0056AD50(0x22, t, 0, 2, speed);
        }
        func_0056AB70(0x24, t, 1, 0, speed);
        break;
    case 0x208:
        func_0056AB70(0xA, t, 0, 0, speed);
        func_0056AB70(0x40, t, 0, 0, speed);
        break;
    case 0x209:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x4C, t, 0, 0, speed);
        break;
    case 0x20A:
        func_0056AB70(6, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1A, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1A, t, 0, 2, speed);
        }
        func_0056AB70(0x1C, t, 1, 0, speed);
        break;
    case 0x20B:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xC, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0xC, t, 0, 3, speed);
        }
        func_0056AB70(0xE, t, 0, 0, speed);
        func_0056AB70(0x4E, t, 0, 0, speed);
        break;
    case 0x20C:
        func_0056AB70(0x12, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x20, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x20, t, 0, 3, speed);
        }
        func_0056AB70(0x4E, t, 0, 0, speed);
        break;
    case 0x20D:
        func_0056AB70(0xB, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x10, t, 2, 8, speed);
        } else {
            func_0056AD50(0x10, t, 0, 2, speed);
        }
        func_0056AB70(0x28, t, 1, 0, speed);
        break;
    case 0x20E:
        func_0056AB70(2, t, 0, 0, speed);
        func_0056AB70(0xC, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x14, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x14, t, 0, 3, speed);
        }
        break;
    case 0x20F:
        func_0056AB70(0xE, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x14, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x14, t, 0, 3, speed);
        }
        func_0056AB70(0x50, t, 0, 0, speed);
        break;
    case 0x210:
        func_0056AB70(0, t, 1, 0, speed);
        func_0056AB70(0xA, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0xE, t, 2, 8, speed);
        } else {
            func_0056AD50(0xE, t, 0, 2, speed);
        }
        break;
    case 0x211:
        func_0056AB70(0x2C, t, 0, 0, speed);
        func_0056AB70(0x68, t, 0, 0, speed);
        break;
    case 0x212:
        func_0056AB70(2, t, 0, 0, speed);
        func_0056AB70(0x48, t, 0, 0, speed);
        break;
    case 0x213:
        func_0056AB70(0xE, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 2, speed);
        }
        func_0056AB70(0x20, t, 1, 0, speed);
        break;
    case 0x214:
        func_0056AB70(6, t, 0, 0, speed);
        func_0056AB70(0x40, t, 0, 0, speed);
        break;
    case 0x215:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x46, t, 0, 0, speed);
        break;
    case 0x216:
        func_0056AB70(6, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x18, t, 2, 8, speed);
        } else {
            func_0056AD50(0x18, t, 0, 2, speed);
        }
        func_0056AB70(0x1A, t, 1, 0, speed);
        break;
    case 0x21A:
        func_0056AB70(0x36, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        break;
    case 0x21B:
        func_0056AB70(0x2F, t, 0, 0, speed);
        func_0056AB70(0x6A, t, 0, 0, speed);
        break;
    case 0x21C:
        func_0056AB70(7, t, 0, 0, speed);
        func_0056AB70(0x11, t, 0, 0, speed);
        break;
    case 0x21D:
        func_0056AB70(0x23, t, 0, 0, speed);
        func_0056AB70(0x2A, t, 0, 0, speed);
        break;
    case 0x21E:
        func_0056AB70(0x71, t, 0, 0, speed);
        func_0056AB70(0x99, t, 0, 0, speed);
        break;
    case 0x222:
        func_0056AB70(0x66, t, 0, 0, speed);
        func_0056AB70(0x84, t, 0, 0, speed);
        MotEvent_Sound(0x36, t, 0, 6, speed);
        break;
    case 0x223:
        func_0056AB70(0x5E, t, 0, 0, speed);
        func_0056AB70(0x5F, t, 0, 0, speed);
        break;
    case 0x229:
        func_0056AB70(0x5C, t, 0, 0, speed);
        break;
    case 0x22A:
        func_0056AB70(0xD, t, 0, 0, speed);
        break;
    case 0x22E:
        func_0056AB70(0x42, t, 0, 0, speed);
        break;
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
        func_0056AB70(0x1B4, t, 4, 0, speed);
        func_0056AB70(0x1D8, t, 4, 0, speed);
        break;
    case 0x235:
        func_0056AB70(0x10B, t, 0, 0, speed);
        func_0056AB70(8, t, 4, 0, speed);
        func_0056AB70(0x3A, t, 4, 0, speed);
        break;
    case 0x236:
        func_0056AB70(0x60, t, 0, 0, speed);
        break;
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
        func_0056AB70(0x1A8, t, 0, 0, speed);
        break;
    case 0x2E1:
        func_0056AB70(0x18, t, 3, 0, speed);
        func_0056AB70(0x40, t, 0, 0, speed);
        func_0056AB70(0x54, t, 0, 0, speed);
        break;
    case 0x1CD:
    case 0x1CE:
    case 0x1CF:
        MotEvent_Effect(0x3E, t, 4, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x3E, t, 0, 6, speed);
        if (t->layers[1].unk0 >= 30.0f && t->layers[1].unk0 < 86.0f) {
            t->unkCBD = 1;
        }
        break;
    case 0x1DF:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 3, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x36, t, 0, 2, speed);
        if (t->layers[1].unk0 >= 4.0f) {
            t->unkCBD = 1;
        }
        break;
    case 0x1E0:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        if (t->layers[1].unk0 < 34.0f) {
            t->unkCBD = 1;
        }
        break;
    case 0x246:
        func_0056AB70(0x24, t, 0, 6, speed);
        func_0056AB70(0x3C, t, 0, 9, speed);
        break;
    case 0x247:
        func_0056AB70(0x36, t, 0, 9, speed);
        func_0056AB70(0x54, t, 0, 6, speed);
        func_0056AB70(0x7C, t, 3, 8, speed);
        func_0056AB70(0xA2, t, 0, 6, speed);
        break;
    case 0x248:
        func_0056AB70(0x16, t, 0, 9, speed);
        func_0056AB70(0x3E, t, 0, 6, speed);
        break;
    case 0x249:
        func_0056AB70(0x20, t, 0, 9, speed);
        func_0056AB70(0x66, t, 0, 6, speed);
        func_0056AB70(0x84, t, 0, 9, speed);
        func_0056AB70(0xAC, t, 0, 6, speed);
        func_0056AB70(0xCA, t, 0, 9, speed);
        break;
    case 0x24A:
        func_0056AB70(0x1C, t, 0, 9, speed);
        func_0056AB70(0x34, t, 0, 6, speed);
        break;
    case 0x24B:
        func_0056AB70(0x1C, t, 0, 6, speed);
        func_0056AB70(0x34, t, 0, 9, speed);
        break;
    case 0x24D:
        func_0056AB70(0x36, t, 0, 9, speed);
        MotEvent_Sound(0x72, t, 2, 0xC, speed);
        MotEvent_Sound(0xB2, t, 2, 0xC, speed);
        MotEvent_Sound(0xEA, t, 2, 0xC, speed);
        MotEvent_Sound(0x112, t, 2, 0xC, speed);
        break;
    case 0x24E:
        func_0056AB70(2, t, 4, 0, speed);
        func_0056AB70(0x38, t, 4, 0, speed);
        MotEvent_Sound(0x6E, t, 2, 0xC, speed);
        MotEvent_Sound(0x94, t, 2, 0xC, speed);
        func_0056AB70(0xCC, t, 0, 6, speed);
        func_0056AB70(0xF2, t, 0, 9, speed);
        func_0056AB70(0x120, t, 0, 6, speed);
        func_0056AB70(0x13C, t, 0, 9, speed);
        break;
    case 0x24F:
        MotEvent_Sound(0, t, 2, 1, speed);
        break;
    case 0x254:
        func_0056AB70(0x10, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 1, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        MotEvent_Attack(0x10, t, 2, 0, speed);
        MotEvent_Attack(0x1E, t, 3, 0, speed);
        break;
    case 0x255:
        func_0056AB70(0x10, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 1, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        MotEvent_Attack(0x10, t, 2, 0, speed);
        MotEvent_Attack(0x1C, t, 3, 0, speed);
        break;
    case 0x256:
        func_0056AB70(0x14, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x16, t, 0, 1, speed);
        MotEvent_Sound(0x16, t, 2, 3, speed);
        MotEvent_Effect(0x18, t, 3, 0x12, 0, speed);
        MotEvent_Attack(0x16, t, 2, 0, speed);
        MotEvent_Attack(0x1E, t, 3, 0, speed);
        break;
    case 0x258:
        func_0056AB70(0, t, 0, 0, speed);
        func_0056AB70(0x12, t, 0, 0, speed);
        break;
    case 0x259:
        func_0056AB70(0x12, t, 0, 0, speed);
        func_0056AB70(0x20, t, 0, 0, speed);
        break;
    case 0x25A:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, t, 0, 1, speed);
        MotEvent_Sound(0x1E, t, 2, 3, speed);
        MotEvent_Attack(0x20, t, 2, 0, speed);
        MotEvent_Attack(0x28, t, 3, 0, speed);
        func_0056AB70(0x65, t, 0, 0, speed);
        break;
    case 0x25B:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, t, 0, 1, speed);
        MotEvent_Sound(0x1E, t, 2, 3, speed);
        func_0056AB70(0x1E, t, 0, 0, speed);
        MotEvent_Attack(0x26, t, 2, 0, speed);
        MotEvent_Attack(0x2C, t, 3, 0, speed);
        break;
    case 0x25C:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x24, t, 0, 1, speed);
        MotEvent_Sound(0x24, t, 2, 3, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        MotEvent_Attack(0x28, t, 2, 0, speed);
        MotEvent_Attack(0x2E, t, 3, 0, speed);
        break;
    case 0x25D:
        func_0056AB70(0x22, t, 0, 0, speed);
        func_0056AB70(0x3D, t, 0, 0, speed);
        break;
    case 0x25E:
        func_0056AB70(0x34, t, 0, 0, speed);
        func_0056AB70(0x69, t, 0, 0, speed);
        break;
    case 0x25F:
        func_0056AB70(0x18, t, 0, 0, speed);
        func_0056AB70(0x4A, t, 0, 0, speed);
        break;
    case 0x263:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        break;
    case 0x266:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        break;
    case 0x268:
        func_0056AB70(0x1E, t, 0, 0, speed);
        break;
    case 0x269:
        func_0056AB70(0x12, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x3E, t, 0, 0, speed);
        break;
    case 0x26B:
        func_0056AB70(0x3A, t, 0, 0, speed);
        break;
    case 0x2D5:
        func_0056AB70(0x1A, t, 0, 6, speed);
        func_0056AB70(0x36, t, 0, 9, speed);
        func_0056AB70(0x5E, t, 0, 6, speed);
        break;
    case 0x2D6:
        func_0056AB70(0x22, t, 0, 6, speed);
        break;
    case 0x2D7:
        func_0056AB70(0x30, t, 0, 6, speed);
        func_0056AB70(0x54, t, 0, 6, speed);
        break;
    case 0x2D8:
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x3C, t, 0, 0, speed);
        func_0056AB70(0x5A, t, 4, 0, speed);
        func_0056AB70(0x74, t, 4, 0, speed);
        func_0056AB70(0x8A, t, 4, 0, speed);
        func_0056AB70(0xB4, t, 4, 0, speed);
        break;
    case 0x2D9:
        func_0056AB70(0x14, t, 4, 0, speed);
        func_0056AB70(0x32, t, 4, 0, speed);
        func_0056AB70(0x54, t, 4, 0, speed);
        func_0056AB70(0x76, t, 4, 0, speed);
        break;
    case 0x2DD:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x36, t, 3, 0, speed);
        func_0056AB70(0x48, t, 3, 0, speed);
        break;
    case 0x2DE:
        func_0056AB70(0x22, t, 4, 0, speed);
        func_0056AB70(0x48, t, 4, 0, speed);
        break;
    case 0x2DF:
        func_0056AB70(0x24, t, 4, 0, speed);
        func_0056AB70(0x4C, t, 4, 0, speed);
        break;
    case 0x302:
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x46, t, 0, 0, speed);
        break;
    case 0x303:
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x46, t, 0, 0, speed);
        break;
    case 0x305:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x34, t, 0, 0, speed);
        func_0056AB70(0x50, t, 0, 0, speed);
        break;
    case 0x306:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x34, t, 0, 0, speed);
        func_0056AB70(0x50, t, 0, 0, speed);
        break;
    case 0x307:
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        func_0056AB70(0x60, t, 0, 0, speed);
        break;
    case 0x308:
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        func_0056AB70(0x60, t, 0, 0, speed);
        break;
    case 0x309:
        func_0056AB70(0x22, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        func_0056AB70(0x68, t, 0, 0, speed);
        func_0056AB70(0x8A, t, 0, 0, speed);
        func_0056AB70(0xAC, t, 0, 0, speed);
        break;
    case 0x30A:
        func_0056AB70(0x22, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        func_0056AB70(0x68, t, 0, 0, speed);
        func_0056AB70(0x88, t, 0, 0, speed);
        func_0056AB70(0xAC, t, 0, 0, speed);
        break;
    case 0x30B:
        func_0056AB70(0x24, t, 0, 0, speed);
        break;
    case 0x30E:
        func_0056AB70(0x14E, t, 0, 0, speed);
        func_0056AB70(0x178, t, 0, 0, speed);
        MotEvent_Sound(0x3E, t, 0, 6, speed);
        break;
    case 0x364:
        func_0056AB70(8, t, 0, 0, speed);
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x90, t, 0, 0, speed);
        func_0056AB70(0xA2, t, 0, 0, speed);
        func_0056AB70(0xD0, t, 0, 0, speed);
        func_0056AB70(0xE2, t, 0, 0, speed);
        func_0056AB70(0xF4, t, 0, 0, speed);
        func_0056AB70(0x19A, t, 0, 0, speed);
        func_0056AB70(0x1BC, t, 0, 0, speed);
        break;
    case 0x2FB:
        MotEvent_Sound(0x36, t, 2, 3, speed);
        func_0056AB70(0x18, t, 0, 0, speed);
        func_0056AB70(0x22, t, 0, 0, speed);
        if (t->unkBBC != 0x10000) {
            func_0056AB70(0x6E, t, 0, 0, speed);
            func_0056AB70(0x72, t, 0, 0, speed);
        }
        break;
    case 0x310:
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x2A, t, 0, 0, speed);
        break;
    case 0x379:
        func_0056AB70(0x1E, t, 0, 0, speed);
        func_0056AB70(0x2E, t, 0, 0, speed);
        func_0056AB70(0x3C, t, 0, 0, speed);
        func_0056AB70(0x6C, t, 0, 0, speed);
        func_0056AB70(0x78, t, 0, 0, speed);
        func_0056AB70(0x9E, t, 0, 0, speed);
        func_0056AB70(0xB0, t, 0, 0, speed);
        break;
    case 0x37A:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        MotEvent_Sound(0, t, 2, 3, speed);
        func_0056AB70(0x86, t, 0, 0, speed);
        func_0056AB70(0xBC, t, 0, 0, speed);
        break;
    case 0x37B:
        MotEvent_Sound(0, t, 2, 3, speed);
        break;
    case 0x37F:
        MotEvent_Sound(0, t, 2, 1, speed);
        break;
    case 0x380:
        func_0056AB70(0x154, t, 0, 0, speed);
        func_0056AB70(0x180, t, 0, 0, speed);
        MotEvent_Sound(0x4A, t, 0, 6, speed);
        break;
    case 0x381:
        func_0056AB70(0xD7, t, 0, 0, speed);
        func_0056AB70(0xEE, t, 0, 0, speed);
        func_0056AB70(0x129, t, 0, 0, speed);
        func_0056AB70(0x139, t, 0, 0, speed);
        break;
    case 0x382:
        func_0056AB70(0xD, t, 0, 0, speed);
        func_0056AB70(0x7F, t, 0, 0, speed);
        func_0056AB70(0x150, t, 0, 0, speed);
        break;
    case 0x383:
        MotEvent_Sound(0, t, 0, 5, speed);
        break;
    case 0x386:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x16, t, 0, 0, speed);
        MotEvent_Sound(0x24, t, 2, 3, speed);
        func_0056AB70(0x4A, t, 0, 0, speed);
        func_0056AB70(0x4E, t, 0, 0, speed);
        break;
    case 0x97:
        func_0056AB70(0x4C, t, 0, 0, speed);
        func_0056AB70(0x80, t, 0, 0, speed);
        func_0056AB70(0x97, t, 0, 0, speed);
        break;
    case 0xAA:
        func_0056AB70(0x12, t, 0, 0, speed);
        func_0056AB70(0x30, t, 0, 0, speed);
        func_0056AB70(0x9C, t, 0, 0, speed);
        func_0056AB70(0xA8, t, 0, 0, speed);
        break;
    case 0xB2:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x2E, t, 0, 0, speed);
        func_0056AB70(0x98, t, 0, 0, speed);
        func_0056AB70(0xAA, t, 0, 0, speed);
        break;
    case 0xBA:
        func_0056AB70(0xC8, t, 0, 0, speed);
        func_0056AB70(0xF8, t, 0, 0, speed);
        break;
    case 0x399:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xE, t, 2, 8, speed);
        } else {
            func_0056AD50(0xE, t, 0, 2, speed);
        }
        break;
    case 0x39A:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xA, t, 2, 8, speed);
        } else {
            func_0056AD50(0xA, t, 0, 2, speed);
        }
        MotEvent_Sound(0x26, t, 2, 0xC, speed);
        break;
    case 0x39B:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xA, t, 2, 8, speed);
        } else {
            func_0056AD50(0xA, t, 0, 2, speed);
        }
        MotEvent_Sound(0x26, t, 2, 0xC, speed);
        break;
    case 0x39E:
        func_0056AB70(4, t, 0, 0, speed);
        break;
    case 0x18D:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, t, 0, 4, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, t, 0, 4, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 2, 0, speed);
        break;
    case 0x18E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 2, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 3, 0, speed);
        break;
    case 0x190:
        break;
    case 0x191:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 0x19, speed);
        break;
    case 0x192:
        create_actor_effect_callback_after_resource_frame_crossing_candidate(0, t, 0, speed);
        if (D_006E5940[t->unkCB8][0] & 0x20) {
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 7, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x32, t, 0, 2, speed);
        }
        break;
    case 0x193:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 0x18, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0x22, t, 5, 0, speed);
        break;
    }
    MotionEvents_005755B0(t, speed);
}

/* Motion events of the characters' motion set 1: the footsteps, sounds, attacks and effects of layer 0's motion,
   then of layer 1's, then the events sets 0 and 1 share. */
void MotionEvents_0056A440(BankMotionActor *t, f32 speed) {
    switch ((u16)t->layers[0].frame) {
    case 0xA0:
        func_0056AC10(0x26, t, 0, 0, speed);
        break;
    case 0xA1:
        func_0056AC10(0x28, t, 0, 0, speed);
        break;
    case 0xA2:
        func_0056AC10(0x22, t, 0, 0, speed);
        break;
    case 0xA3:
        func_0056AC10(0x28, t, 0, 0, speed);
        break;
    case 0xA4:
        func_0056AC10(0x16, t, 0, 0, speed);
        func_0056AC10(0x44, t, 0, 0, speed);
        break;
    case 0xA5:
        func_0056AC10(0x22, t, 0, 0, speed);
        break;
    case 0xA6:
        func_0056AC10(0x1E, t, 0, 0, speed);
        func_0056AC10(0x42, t, 0, 0, speed);
        break;
    case 0xA7:
        func_0056AC10(0x16, t, 0, 0, speed);
        func_0056AC10(0x3E, t, 0, 0, speed);
        break;
    case 0xAF:
        func_0056AC10(1, t, 0, 0, speed);
        func_0056AC10(0x1F, t, 0, 0, speed);
        break;
    case 0xB0:
        func_0056AC10(0x19, t, 0, 0, speed);
        func_0056AC10(0x43, t, 0, 0, speed);
        break;
    case 0xBF:
        func_0056AC10(0x2C, t, 0, 0, speed);
        break;
    case 0xC0:
        func_0056AC10(0x2E, t, 0, 0, speed);
        break;
    case 0x11F:
        func_0056AC10(0xE, t, 0, 0, speed);
        func_0056AC10(0x46, t, 0, 0, speed);
        break;
    case 0x120:
        func_0056AC10(0x2C, t, 0, 0, speed);
        func_0056AC10(0x50, t, 0, 0, speed);
        break;
    case 0x121:
        func_0056AC10(0x2E, t, 0, 0, speed);
        func_0056AC10(0x60, t, 0, 0, speed);
        break;
    case 0x122:
        func_0056AC10(0x1A, t, 0, 0, speed);
        func_0056AC10(0x50, t, 0, 0, speed);
        func_0056AC10(0x7A, t, 0, 0, speed);
        func_0056AC10(0xAE, t, 0, 0, speed);
        break;
    case 0x17A:
        func_0056AC10(0x14, t, 0, 0, speed);
        func_0056AC10(0x20, t, 0, 0, speed);
        break;
    case 0x17B:
        func_0056AC10(0x12, t, 0, 0, speed);
        func_0056AC10(0x26, t, 0, 0, speed);
        break;
    case 0x1A2:
        func_0056AC10(0x14, t, 0, 0, speed);
        func_0056AC10(0x2D, t, 0, 0, speed);
        break;
    case 0x1A3:
        func_0056AC10(0x14, t, 0, 0, speed);
        func_0056AC10(0x2D, t, 0, 0, speed);
        break;
    case 0x260:
        func_0056AC10(0x24, t, 0, 0, speed);
        func_0056AC10(0x54, t, 0, 0, speed);
        break;
    case 0x261:
        func_0056AC10(0x38, t, 0, 0, speed);
        func_0056AC10(0x70, t, 0, 0, speed);
        break;
    case 0x262:
        func_0056AC10(0x1A, t, 0, 0, speed);
        func_0056AC10(0x52, t, 0, 0, speed);
        break;
    case 0x26C:
        func_0056AC10(0x1E, t, 0, 0, speed);
        func_0056AC10(0x50, t, 0, 0, speed);
        break;
    }

    switch ((u16)t->layers[1].frame) {
    case 0x65:
        func_0056AB70(0x18, t, 0, 0, speed);
        func_0056AB70(0x3A, t, 0, 0, speed);
        MotEvent_Effect(0x18, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x3A, t, 6, 0x82, 0, speed);
        break;
    case 0x66:
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        MotEvent_Effect(0x16, t, 6, 0x41, 0, speed);
        MotEvent_Effect(0x36, t, 6, 0x42, 0, speed);
        break;
    case 0x67:
        func_0056AB70(0x1C, t, 1, 0, speed);
        func_0056AB70(0x34, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x3A, t, 2, 8, speed);
        } else {
            func_0056AD50(0x3A, t, 0, 2, speed);
        }
        MotEvent_Effect(0x1C, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x34, t, 6, 0x82, 0, speed);
        break;
    case 0x68:
        func_0056AB70(8, t, 1, 0, speed);
        func_0056AB70(0x18, t, 1, 0, speed);
        break;
    case 0x7C:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x4C, t, 0, 0, speed);
        MotEvent_Effect(0x1A, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x4C, t, 6, 0x82, 0, speed);
        break;
    case 0x7D:
        func_0056AB70(0x1E, t, 1, 0, speed);
        func_0056AB70(0x36, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x22, t, 2, 8, speed);
        } else {
            func_0056AD50(0x22, t, 0, 2, speed);
        }
        MotEvent_Effect(0x1E, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, t, 6, 0x82, 0, speed);
        break;
    case 0x7E:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x44, t, 0, 0, speed);
        func_0056AB70(0x74, t, 0, 0, speed);
        func_0056AB70(0xA4, t, 0, 0, speed);
        MotEvent_Effect(0x10, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0x44, t, 6, 0x82, 0, speed);
        MotEvent_Effect(0x74, t, 6, 0x81, 0, speed);
        MotEvent_Effect(0xA4, t, 6, 0x82, 0, speed);
        break;
    case 0x7F:
        func_0056AB70(0xC, t, 1, 0, speed);
        func_0056AB70(0x18, t, 1, 0, speed);
        break;
    case 0x83:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x20, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x20, t, 0, 3, speed);
        }
        break;
    case 0x84:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x46, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x46, t, 0, 3, speed);
        }
        break;
    case 0x85:
        func_0056AB70(0xC, t, 0, 0, speed);
        break;
    case 0x86:
        func_0056AB70(8, t, 0, 0, speed);
        break;
    case 0x87:
        func_0056AB70(0x28, t, 0, 0, speed);
        func_0056AB70(0x3C, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x2E, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x2E, t, 0, 3, speed);
        }
        func_0056AB70(0x68, t, 3, 0, speed);
        break;
    case 0x88:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x38, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x38, t, 0, 3, speed);
        }
        func_0056AB70(0x34, t, 0, 0, speed);
        func_0056AB70(0x2C, t, 3, 0, speed);
        break;
    case 0x89:
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x44, t, 0, 0, speed);
        func_0056AB70(0x72, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x72, t, 2, 8, speed);
        } else {
            func_0056AD50(0x72, t, 0, 2, speed);
        }
        func_0056AB70(0x5C, t, 3, 0, speed);
        break;
    case 0x8A:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x16, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x16, t, 0, 3, speed);
        }
        func_0056AB70(0x22, t, 0, 0, speed);
        func_0056AB70(0x38, t, 0, 0, speed);
        break;
    case 0x8B:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x16, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x16, t, 0, 3, speed);
        }
        func_0056AB70(0x22, t, 0, 0, speed);
        func_0056AB70(0x38, t, 0, 0, speed);
        break;
    case 0x8D:
        func_0056AB70(2, t, 0, 0, speed);
        func_0056AB70(0x12, t, 0, 0, speed);
        break;
    case 0x8E:
        func_0056AB70(0x4A, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x22, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x22, t, 0, 3, speed);
        }
        break;
    case 0x8F:
        func_0056AB70(0x12, t, 3, 0, speed);
        func_0056AB70(0x44, t, 3, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x3C, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x3C, t, 0, 3, speed);
        }
        break;
    case 0x92:
        func_0056AB70(0x28, t, 0, 0, speed);
        func_0056AB70(0x50, t, 0, 0, speed);
        break;
    case 0x95:
        func_0056AB70(2, t, 0, 0, speed);
        break;
    case 0x99:
        func_0056AB70(0x56, t, 2, 0, speed);
        func_0056AB70(0xB0, t, 2, 0, speed);
        break;
    case 0x9A:
        func_0056AB70(0x10, t, 2, 0, speed);
        func_0056AB70(0x4A, t, 2, 0, speed);
        func_0056AB70(0x5C, t, 0, 0, speed);
        break;
    case 0x9C:
        break;
    case 0x9F:
        break;
    case 0xA8:
        break;
    case 0xD5:
        func_0056AB70(0xE, t, 0, 0, speed);
        break;
    case 0xD7:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x2A, t, 3, 0, speed);
        MotEvent_Attack(0x2C, t, 1, 0, speed);
        MotEvent_Attack(0x42, t, 3, 0, speed);
        MotEvent_Attack(0x44, t, 1, 0, speed);
        break;
    case 0xFC:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x2A, t, 3, 0, speed);
        MotEvent_Attack(0x2C, t, 1, 0, speed);
        MotEvent_Attack(0x42, t, 3, 0, speed);
        MotEvent_Attack(0x44, t, 1, 0, speed);
        break;
    case 0xFD:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 0, speed);
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x2A, t, 3, 0, speed);
        MotEvent_Attack(0x2C, t, 1, 0, speed);
        MotEvent_Attack(0x42, t, 3, 0, speed);
        MotEvent_Attack(0x44, t, 1, 0, speed);
        break;
    case 0xE3:
        func_0056AB70(0xA, t, 0, 0, speed);
        break;
    case 0xE7:
        func_0056AB70(2, t, 0, 0, speed);
        func_0056AB70(0x29, t, 0, 0, speed);
        func_0056AB70(0x49, t, 0, 0, speed);
        func_0056AB70(0x74, t, 0, 0, speed);
        func_0056AB70(0x8C, t, 0, 0, speed);
        func_0056AB70(0xBE, t, 0, 0, speed);
        break;
    case 0xE8:
        func_0056AB70(2, t, 0, 0, speed);
        func_0056AB70(0x18, t, 0, 0, speed);
        func_0056AB70(0x4A, t, 0, 0, speed);
        func_0056AB70(0x6E, t, 0, 0, speed);
        func_0056AB70(0xA5, t, 0, 0, speed);
        func_0056AB70(0xC4, t, 0, 0, speed);
        break;
    case 0xE9:
        MotEvent_Sound(0xA, t, 2, 3, speed);
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        MotEvent_Attack(0xA, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        break;
    case 0xED:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x24, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        break;
    case 0x11E:
        func_0056AB70(0x3A, t, 0, 0, speed);
        MotEvent_Sound(0x12, t, 2, 3, speed);
        MotEvent_Attack(0x10, t, 0, 0x7E, speed);
        MotEvent_Attack(0x16, t, 3, 0, speed);
        break;
    case 0x154:
        func_0056AB70(0x16, t, 0, 6, speed);
        func_0056AB70(0x3A, t, 0, 9, speed);
        func_0056AB70(0x54, t, 0, 6, speed);
        func_0056AB70(0x6A, t, 0, 9, speed);
        break;
    case 0x155:
        func_0056AB70(0xA, t, 0, 6, speed);
        func_0056AB70(0x28, t, 0, 9, speed);
        func_0056AB70(0x46, t, 0, 6, speed);
        func_0056AB70(0x64, t, 0, 9, speed);
        func_0056AB70(0x78, t, 0, 6, speed);
        break;
    case 0x156:
        func_0056AB70(0xE, t, 0, 9, speed);
        func_0056AB70(0x22, t, 0, 6, speed);
        func_0056AB70(0x52, t, 0, 6, speed);
        func_0056AB70(0x70, t, 0, 9, speed);
        func_0056AB70(0x8A, t, 0, 6, speed);
        break;
    case 0x157:
        func_0056AB70(8, t, 0, 6, speed);
        func_0056AB70(0x22, t, 0, 9, speed);
        func_0056AB70(0x4A, t, 0, 6, speed);
        func_0056AB70(0x64, t, 0, 9, speed);
        func_0056AB70(0x7C, t, 0, 6, speed);
        func_0056AB70(0x96, t, 0, 9, speed);
        func_0056AB70(0xB0, t, 0, 6, speed);
        break;
    case 0x158:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    case 0x159:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    case 0x15A:
    case 0x15B:
        if (t->unk54B == 0x39) {
            MotEvent_Attack(1, t, 0, 0xC8, speed);
            MotEvent_Attack(0x64, t, 3, 0, speed);
        }
        break;
    case 0x15C:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    case 0x15D:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, t, 3, speed);
        break;
    case 0x160:
        func_0056AB70(0x14, t, 0, 0, speed);
        break;
    case 0x164:
        func_0056AB70(0xE, t, 0, 0, speed);
        func_0056AB70(0x18, t, 0, 0, speed);
        func_0056AB70(0x24, t, 0, 0, speed);
        break;
    case 0x165:
        func_0056AB70(0x30, t, 0, 0, speed);
        break;
    case 0x169:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x24, t, 0, 0, speed);
        func_0056AB70(0x56, t, 0, 0, speed);
        break;
    case 0x36B:
        func_0056AB70(0x38, t, 0, 0, speed);
        break;
    case 0x36C:
        break;
    case 0x36D:
        func_0056AB70(0x42, t, 0, 0, speed);
        break;
    case 0x370:
        func_0056AB70(0x25, t, 0, 0, speed);
        func_0056AB70(0x3E, t, 0, 0, speed);
        break;
    case 0x371:
        break;
    case 0x372:
        func_0056AB70(0x41, t, 0, 0, speed);
        func_0056AB70(0x57, t, 0, 0, speed);
        break;
    case 0x375:
        func_0056AB70(0x15, t, 0, 0, speed);
        func_0056AB70(0x3A, t, 0, 0, speed);
        break;
    case 0x376:
        func_0056AB70(0x40, t, 0, 0, speed);
        func_0056AB70(0x5C, t, 0, 0, speed);
        break;
    case 0x377:
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        break;
    case 0x378:
        func_0056AB70(0x41, t, 0, 0, speed);
        func_0056AB70(0x5A, t, 0, 0, speed);
        break;
    case 0x16D:
        func_0056AB70(0x22, t, 0, 0, speed);
        func_0056AB70(0x106, t, 0, 0, speed);
        func_0056AB70(0x120, t, 0, 0, speed);
        break;
    case 0x16E:
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x104, t, 0, 0, speed);
        func_0056AB70(0x122, t, 0, 0, speed);
        break;
    case 0x172:
        func_0056AB70(0x10, t, 0, 0, speed);
        break;
    case 0x174:
        func_0056AB70(2, t, 0, 0, speed);
        break;
    case 0x19A:
        func_0056AB70(0x28, t, 0, 0, speed);
        break;
    case 0x19C:
    case 0x19F:
    case 0x1A1:
        MotEvent_Effect(0x28, t, 4, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x28, t, 0, 6, speed);
        break;
    case 0x19D:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        break;
    case 0x1A4:
        func_0056AB70(0x12, t, 0, 0, speed);
        break;
    case 0x1A5:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x46, t, 0, 0, speed);
        break;
    case 0x1A6:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, t, 0, 2, speed);
        break;
    case 0x1A7:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        break;
    case 0x1F2:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, t, 0, 2, speed);
        if (t->layers[1].unk0 >= 4.0f) {
            t->unkCBD = 2;
        }
        break;
    case 0x1F3:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        if (t->layers[1].unk0 < 10.0f) {
            t->unkCBD = 2;
        }
        break;
    case 0x1AC:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x24, t, 0, 0, speed);
        break;
    case 0x1B1:
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x30, t, 0, 0, speed);
        break;
    case 0x1B2:
        func_0056AB70(0x1D, t, 0, 0, speed);
        func_0056AB70(0x2E, t, 0, 0, speed);
        break;
    case 0x1B4:
        func_0056AB70(0x1E, t, 0, 0, speed);
        func_0056AB70(0x44, t, 0, 0, speed);
        break;
    case 0x115:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x16, t, 0, 0, speed);
        break;
    case 0x113:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x16, t, 0, 0, speed);
        break;
    case 0x117:
        MotEvent_Attack(0x14, t, 1, 0, speed);
        MotEvent_Attack(0x18, t, 3, 0, speed);
        MotEvent_Attack(0x1A, t, 1, 0, speed);
        MotEvent_Attack(0x36, t, 3, 0, speed);
        MotEvent_Attack(0x38, t, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x16, t, 0, 0, speed);
        break;
    case 0x116:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    case 0x114:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    case 0x118:
        MotEvent_Attack(0, t, 3, 0, speed);
        break;
    case 0x1D0:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x28, t, 0, 0, speed);
        break;
    case 0x1D2:
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x38, t, 0, 0, speed);
        break;
    case 0x1D3:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        break;
    case 0x1D5:
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x38, t, 0, 0, speed);
        break;
    case 0x1D7:
        func_0056AB70(0x28, t, 0, 0, speed);
        func_0056AB70(0x3A, t, 0, 0, speed);
        break;
    case 0x1D8:
        func_0056AB70(2, t, 0, 0, speed);
        func_0056AB70(0x20, t, 0, 0, speed);
        break;
    case 0x1D9:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x2A, t, 0, 0, speed);
        break;
    case 0x1DB:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 2, 0, speed);
        MotEvent_Effect(0, t, 5, 0x19, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 2, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x48, t, 0, 3, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x70, t, 0, 0x18, speed);
        break;
    case 0x1DC:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x2A, t, 0, 0, speed);
        break;
    case 0x1DD:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x44, t, 0, 0, speed);
        break;
    case 0x3A3:
        emit_position_audio_event_on_frame_crossing_candidate(0x6E, t, 0x186, speed);
        break;
    case 0xEB:
        func_0056AB70(0x12, t, 0, 0, speed);
        break;
    case 0xEC:
        break;
    case 0x108:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, t, 0, 1, speed);
        MotEvent_Sound(0x12, t, 2, 3, speed);
        MotEvent_Attack(0x12, t, 2, 0, speed);
        MotEvent_Attack(0x1C, t, 3, 0, speed);
        break;
    case 0x109:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 1, speed);
        MotEvent_Sound(0x10, t, 2, 3, speed);
        MotEvent_Attack(0x12, t, 2, 0, speed);
        MotEvent_Attack(0x1C, t, 3, 0, speed);
        break;
    case 0x10A:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 1, speed);
        MotEvent_Sound(0x14, t, 2, 3, speed);
        MotEvent_Attack(0x12, t, 2, 0, speed);
        MotEvent_Attack(0x1C, t, 3, 0, speed);
        break;
    case 0x10C:
        func_0056AB70(0x1A, t, 0, 0, speed);
        break;
    case 0x10D:
        func_0056AB70(0x1A, t, 0, 0, speed);
        break;
    case 0x10E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    case 0x10F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    case 0x110:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, t, 0, 0x11, speed);
        break;
    case 0x346:
        func_0056AB70(0x1E, t, 0, 0, speed);
        func_0056AB70(0x32, t, 0, 0, speed);
        break;
    case 0x348:
        func_0056AB70(0x28, t, 0, 0, speed);
        func_0056AB70(0x40, t, 0, 0, speed);
        break;
    case 0x349:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x18, t, 0, 0, speed);
        break;
    case 0x350:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x32, t, 0, 0, speed);
        func_0056AB70(0x44, t, 0, 0, speed);
        break;
    case 0x1F9:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        break;
    case 0x1FB:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x18, t, 0, 0, speed);
        func_0056AB70(0x30, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        break;
    case 0x1FF:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x28, t, 0, 0, speed);
        func_0056AB70(0x56, t, 0, 0, speed);
        break;
    case 0x200:
        func_0056AB70(4, t, 0, 0, speed);
        func_0056AB70(0x24, t, 0, 0, speed);
        func_0056AB70(0x46, t, 0, 0, speed);
        break;
    case 0x201:
        func_0056AB70(0x130, t, 0, 0, speed);
        break;
    case 0x205:
        func_0056AB70(0x1E, t, 0, 0, speed);
        func_0056AB70(0x54, t, 0, 0, speed);
        break;
    case 0x206:
        func_0056AB70(0x1E, t, 0, 0, speed);
        func_0056AB70(0x54, t, 0, 0, speed);
        break;
    case 0x207:
        func_0056AB70(0xC, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 2, speed);
        }
        func_0056AB70(0x20, t, 1, 0, speed);
        break;
    case 0x208:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        break;
    case 0x209:
        func_0056AB70(0x12, t, 0, 0, speed);
        func_0056AB70(0x4A, t, 0, 0, speed);
        break;
    case 0x20A:
        func_0056AB70(0xA, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1C, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1C, t, 0, 2, speed);
        }
        func_0056AB70(0x1E, t, 1, 0, speed);
        break;
    case 0x20B:
        func_0056AB70(0x18, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 3, speed);
        }
        break;
    case 0x20C:
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 3, speed);
        }
        func_0056AB70(0x1E, t, 0, 0, speed);
        func_0056AB70(0x62, t, 0, 0, speed);
        break;
    case 0x20D:
        func_0056AB70(0x10, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x12, t, 2, 8, speed);
        } else {
            func_0056AD50(0x12, t, 0, 2, speed);
        }
        func_0056AB70(0x2E, t, 0, 0, speed);
        break;
    case 0x20E:
        func_0056AB70(0x10, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x20, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x20, t, 0, 3, speed);
        }
        func_0056AB70(0x46, t, 0, 0, speed);
        break;
    case 0x20F:
        func_0056AB70(0xC, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x12, t, 2, 0xA, speed);
        } else {
            func_0056AD50(0x12, t, 0, 3, speed);
        }
        func_0056AB70(0x5A, t, 0, 0, speed);
        break;
    case 0x210:
        func_0056AB70(8, t, 0, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0xC, t, 2, 8, speed);
        } else {
            func_0056AD50(0xC, t, 0, 2, speed);
        }
        func_0056AB70(0x28, t, 0, 0, speed);
        break;
    case 0x211:
        func_0056AB70(0x28, t, 0, 0, speed);
        func_0056AB70(0x56, t, 0, 0, speed);
        break;
    case 0x212:
        func_0056AB70(0x18, t, 0, 0, speed);
        func_0056AB70(0x5A, t, 0, 0, speed);
        break;
    case 0x213:
        func_0056AB70(0xE, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x1E, t, 2, 8, speed);
        } else {
            func_0056AD50(0x1E, t, 0, 2, speed);
        }
        func_0056AB70(0x20, t, 1, 0, speed);
        break;
    case 0x214:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x44, t, 0, 0, speed);
        break;
    case 0x215:
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x4A, t, 0, 0, speed);
        break;
    case 0x216:
        func_0056AB70(0xE, t, 1, 0, speed);
        if (t->unk2 == 0) {
            MotEvent_Sound(0x20, t, 2, 8, speed);
        } else {
            func_0056AD50(0x20, t, 0, 2, speed);
        }
        func_0056AB70(0x22, t, 1, 0, speed);
        break;
    case 0x21A:
        func_0056AB70(0x36, t, 0, 0, speed);
        func_0056AB70(0x4A, t, 0, 0, speed);
        break;
    case 0x21B:
        func_0056AB70(0x44, t, 0, 0, speed);
        func_0056AB70(0x78, t, 0, 0, speed);
        break;
    case 0x21C:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x22, t, 0, 0, speed);
        break;
    case 0x21D:
        func_0056AB70(0x18, t, 0, 0, speed);
        func_0056AB70(0x28, t, 0, 0, speed);
        break;
    case 0x21E:
        func_0056AB70(0x96, t, 0, 0, speed);
        func_0056AB70(0xA2, t, 0, 0, speed);
        break;
    case 0x222:
        func_0056AB70(0x64, t, 0, 0, speed);
        MotEvent_Sound(0x2C, t, 0, 6, speed);
        break;
    case 0x223:
        func_0056AB70(0x54, t, 0, 0, speed);
        break;
    case 0x229:
        func_0056AB70(0x64, t, 0, 0, speed);
        break;
    case 0x22A:
        func_0056AB70(0xC, t, 0, 0, speed);
        break;
    case 0x22E:
        func_0056AB70(0x40, t, 0, 0, speed);
        func_0056AB70(0x60, t, 0, 0, speed);
        break;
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
        func_0056AB70(0x1F6, t, 4, 0, speed);
        func_0056AB70(0x23A, t, 4, 0, speed);
        break;
    case 0x235:
        func_0056AB70(0x12A, t, 0, 0, speed);
        func_0056AB70(0xA, t, 4, 0, speed);
        func_0056AB70(0x3E, t, 4, 0, speed);
        break;
    case 0x236:
        func_0056AB70(0x5C, t, 0, 0, speed);
        break;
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
        func_0056AB70(0x1A6, t, 0, 0, speed);
        break;
    case 0x1CD:
    case 0x1CE:
    case 0x1CF:
        MotEvent_Effect(0x3E, t, 4, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x3E, t, 0, 6, speed);
        if (t->layers[1].unk0 >= 30.0f && t->layers[1].unk0 < 86.0f) {
            t->unkCBD = 1;
        }
        break;
    case 0x1DF:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 3, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x36, t, 0, 2, speed);
        if (t->layers[1].unk0 >= 4.0f) {
            t->unkCBD = 1;
        }
        break;
    case 0x1E0:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 4, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 6, speed);
        if (t->layers[1].unk0 < 34.0f) {
            t->unkCBD = 1;
        }
        break;
    case 0x246:
        func_0056AB70(0x24, t, 0, 6, speed);
        func_0056AB70(0x3C, t, 0, 9, speed);
        break;
    case 0x247:
        func_0056AB70(0x36, t, 0, 9, speed);
        func_0056AB70(0x54, t, 0, 6, speed);
        func_0056AB70(0x7C, t, 3, 8, speed);
        func_0056AB70(0xA2, t, 0, 6, speed);
        break;
    case 0x248:
        func_0056AB70(0x16, t, 0, 9, speed);
        func_0056AB70(0x3E, t, 0, 6, speed);
        break;
    case 0x249:
        func_0056AB70(0x20, t, 0, 9, speed);
        func_0056AB70(0x64, t, 0, 6, speed);
        func_0056AB70(0x84, t, 0, 9, speed);
        func_0056AB70(0xAE, t, 0, 6, speed);
        func_0056AB70(0xCC, t, 0, 9, speed);
        break;
    case 0x24A:
        func_0056AB70(0x1C, t, 0, 9, speed);
        func_0056AB70(0x34, t, 0, 6, speed);
        break;
    case 0x24B:
        func_0056AB70(0x1C, t, 0, 6, speed);
        func_0056AB70(0x34, t, 0, 9, speed);
        break;
    case 0x24D:
        func_0056AB70(0x36, t, 0, 9, speed);
        MotEvent_Sound(0x72, t, 2, 0xC, speed);
        MotEvent_Sound(0xB2, t, 2, 0xC, speed);
        MotEvent_Sound(0xEA, t, 2, 0xC, speed);
        MotEvent_Sound(0x112, t, 2, 0xC, speed);
        break;
    case 0x24E:
        func_0056AB70(2, t, 4, 0, speed);
        func_0056AB70(0x38, t, 4, 0, speed);
        MotEvent_Sound(0x6E, t, 2, 0xC, speed);
        MotEvent_Sound(0x94, t, 2, 0xC, speed);
        func_0056AB70(0xCC, t, 0, 6, speed);
        func_0056AB70(0xF2, t, 0, 9, speed);
        func_0056AB70(0x12A, t, 0, 6, speed);
        func_0056AB70(0x146, t, 0, 9, speed);
        break;
    case 0x24F:
        MotEvent_Sound(0, t, 2, 1, speed);
        break;
    case 0x253:
        func_0056AB70(8, t, 0, 0, speed);
        func_0056AB70(0x13, t, 0, 0, speed);
        break;
    case 0x254:
        func_0056AB70(0x10, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 1, speed);
        MotEvent_Sound(0x14, t, 2, 3, speed);
        MotEvent_Attack(0x12, t, 2, 0, speed);
        MotEvent_Attack(0x22, t, 3, 0, speed);
        break;
    case 0x255:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, t, 0, 1, speed);
        MotEvent_Sound(0x14, t, 2, 3, speed);
        func_0056AB70(0x24, t, 0, 0, speed);
        MotEvent_Attack(0x14, t, 2, 0, speed);
        MotEvent_Attack(0x20, t, 3, 0, speed);
        break;
    case 0x256:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x5E, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x18, t, 0, 1, speed);
        MotEvent_Sound(0x18, t, 2, 3, speed);
        MotEvent_Effect(0x1E, t, 3, 0x12, 0, speed);
        MotEvent_Attack(0x1A, t, 2, 0, speed);
        MotEvent_Attack(0x26, t, 3, 0, speed);
        break;
    case 0x257:
        func_0056AB70(0xA, t, 0, 0, speed);
        break;
    case 0x258:
        func_0056AC10(0x10, t, 0, 0, speed);
        func_0056AC10(0x26, t, 0, 0, speed);
        break;
    case 0x259:
        func_0056AC10(0x14, t, 0, 0, speed);
        func_0056AC10(0x28, t, 0, 0, speed);
        break;
    case 0x25A:
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x5E, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x22, t, 0, 1, speed);
        MotEvent_Sound(0x22, t, 2, 3, speed);
        MotEvent_Attack(0x24, t, 2, 0, speed);
        MotEvent_Attack(0x2A, t, 3, 0, speed);
        break;
    case 0x25B:
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x5E, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x24, t, 0, 1, speed);
        MotEvent_Sound(0x24, t, 2, 3, speed);
        MotEvent_Attack(0x26, t, 2, 0, speed);
        MotEvent_Attack(0x2C, t, 3, 0, speed);
        break;
    case 0x25C:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x5E, t, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x22, t, 0, 1, speed);
        MotEvent_Sound(0x22, t, 2, 3, speed);
        MotEvent_Attack(0x24, t, 2, 0, speed);
        MotEvent_Attack(0x2A, t, 3, 0, speed);
        break;
    case 0x25D:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x2C, t, 0, 0, speed);
        break;
    case 0x25E:
        func_0056AB70(0x23, t, 0, 0, speed);
        func_0056AB70(0x46, t, 0, 0, speed);
        break;
    case 0x25F:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x44, t, 0, 0, speed);
        break;
    case 0x263:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x28, t, 0, 0, speed);
        func_0056AB70(0x3C, t, 0, 0, speed);
        break;
    case 0x266:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x28, t, 0, 0, speed);
        func_0056AB70(0x3C, t, 0, 0, speed);
        break;
    case 0x268:
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x22, t, 0, 0, speed);
        break;
    case 0x269:
        func_0056AB70(0x12, t, 0, 0, speed);
        func_0056AB70(0x2B, t, 0, 0, speed);
        break;
    case 0x26B:
        func_0056AB70(0x24, t, 0, 0, speed);
        break;
    case 0x2D5:
        func_0056AB70(0x22, t, 0, 6, speed);
        func_0056AB70(0x3C, t, 0, 9, speed);
        break;
    case 0x2D6:
        func_0056AB70(0x2E, t, 0, 6, speed);
        break;
    case 0x2D7:
        func_0056AB70(0x32, t, 0, 6, speed);
        func_0056AB70(0x54, t, 0, 6, speed);
        break;
    case 0x2D8:
        func_0056AB70(0x16, t, 0, 0, speed);
        func_0056AB70(0x8A, t, 3, 0, speed);
        func_0056AB70(0xC4, t, 3, 0, speed);
        break;
    case 0x2D9:
        func_0056AB70(0x18, t, 3, 0, speed);
        func_0056AB70(0x6E, t, 3, 0, speed);
        break;
    case 0x2E1:
        func_0056AB70(0x18, t, 3, 0, speed);
        func_0056AB70(0x34, t, 0, 0, speed);
        func_0056AB70(0x4A, t, 0, 0, speed);
        break;
    case 0x2DD:
        func_0056AB70(0x30, t, 0, 0, speed);
        func_0056AB70(0x4B, t, 3, 0, speed);
        break;
    case 0x2DE:
        func_0056AB70(2, t, 4, 0, speed);
        func_0056AB70(0x4C, t, 4, 0, speed);
        break;
    case 0x2DF:
        func_0056AB70(0x18, t, 4, 0, speed);
        break;
    case 0x2E3:
        func_0056AB70(0x3A, t, 0, 0, speed);
        break;
    case 0x2F8:
        func_0056AB70(0xE, t, 0, 0, speed);
        func_0056AB70(0x14, t, 0, 0, speed);
        break;
    case 0x302:
        func_0056AB70(0xA, t, 0, 0, speed);
        func_0056AB70(0x20, t, 0, 0, speed);
        func_0056AB70(0x30, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        break;
    case 0x303:
        func_0056AB70(0xA, t, 0, 0, speed);
        func_0056AB70(0x20, t, 0, 0, speed);
        func_0056AB70(0x30, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        break;
    case 0x305:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x34, t, 0, 0, speed);
        func_0056AB70(0x50, t, 0, 0, speed);
        break;
    case 0x306:
        func_0056AB70(0x1A, t, 0, 0, speed);
        func_0056AB70(0x34, t, 0, 0, speed);
        func_0056AB70(0x50, t, 0, 0, speed);
        break;
    case 0x307:
        func_0056AB70(0x24, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        func_0056AB70(0x44, t, 0, 0, speed);
        break;
    case 0x308:
        func_0056AB70(0x24, t, 0, 0, speed);
        func_0056AB70(0x36, t, 0, 0, speed);
        func_0056AB70(0x44, t, 0, 0, speed);
        break;
    case 0x309:
        func_0056AB70(0x22, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        func_0056AB70(0x68, t, 0, 0, speed);
        func_0056AB70(0x8A, t, 0, 0, speed);
        func_0056AB70(0xAC, t, 0, 0, speed);
        break;
    case 0x30A:
        func_0056AB70(0x22, t, 0, 0, speed);
        func_0056AB70(0x42, t, 0, 0, speed);
        func_0056AB70(0x68, t, 0, 0, speed);
        func_0056AB70(0x88, t, 0, 0, speed);
        func_0056AB70(0xAC, t, 0, 0, speed);
        break;
    case 0x30B:
        func_0056AB70(0x24, t, 0, 0, speed);
        break;
    case 0x30E:
        func_0056AB70(0x14E, t, 0, 0, speed);
        func_0056AB70(0x178, t, 0, 0, speed);
        MotEvent_Sound(0x3E, t, 0, 6, speed);
        break;
    case 0x318:
        func_0056AB70(0x48, t, 0, 0, speed);
        func_0056AB70(0x60, t, 0, 0, speed);
        func_0056AB70(0x7D, t, 0, 0, speed);
        break;
    case 0x319:
        func_0056AB70(0x3C, t, 0, 0, speed);
        func_0056AB70(0x3F, t, 0, 0, speed);
        break;
    case 0x355:
        func_0056AB70(0x19, t, 0, 0, speed);
        break;
    case 0x357:
        func_0056AB70(0x19, t, 0, 0, speed);
        break;
    case 0x358:
        func_0056AB70(0x14, t, 0, 0, speed);
        break;
    case 0x35A:
        func_0056AB70(0x54, t, 0, 0, speed);
        break;
    case 0x364:
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x32, t, 0, 0, speed);
        func_0056AB70(0xA, t, 0, 0, speed);
        func_0056AB70(0x96, t, 0, 0, speed);
        func_0056AB70(0xAA, t, 0, 0, speed);
        func_0056AB70(0xD5, t, 0, 0, speed);
        func_0056AB70(0xE4, t, 0, 0, speed);
        func_0056AB70(0xFD, t, 0, 0, speed);
        func_0056AB70(0x195, t, 0, 0, speed);
        func_0056AB70(0x1B5, t, 0, 0, speed);
        break;
    case 0x2FB:
        MotEvent_Sound(0x36, t, 2, 3, speed);
        func_0056AB70(0x14, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        if (t->unkBBC != 0x10000) {
            func_0056AB70(0x6E, t, 0, 0, speed);
            func_0056AB70(0x72, t, 0, 0, speed);
        }
        break;
    case 0x310:
        func_0056AB70(0x26, t, 0, 0, speed);
        func_0056AB70(0x2A, t, 0, 0, speed);
        break;
    case 0x379:
        func_0056AB70(0x1E, t, 0, 0, speed);
        func_0056AB70(0x2E, t, 0, 0, speed);
        func_0056AB70(0x3C, t, 0, 0, speed);
        func_0056AB70(0x6C, t, 0, 0, speed);
        func_0056AB70(0x78, t, 0, 0, speed);
        func_0056AB70(0x9E, t, 0, 0, speed);
        func_0056AB70(0xB0, t, 0, 0, speed);
        break;
    case 0x37A:
        func_0056AB70(0x1C, t, 0, 0, speed);
        func_0056AB70(0x26, t, 0, 0, speed);
        MotEvent_Sound(0, t, 2, 3, speed);
        func_0056AB70(0x86, t, 0, 0, speed);
        func_0056AB70(0xBC, t, 0, 0, speed);
        break;
    case 0x37B:
        MotEvent_Sound(0, t, 2, 3, speed);
        break;
    case 0x37F:
        MotEvent_Sound(0, t, 2, 1, speed);
        break;
    case 0x380:
        func_0056AB70(0x154, t, 0, 0, speed);
        func_0056AB70(0x180, t, 0, 0, speed);
        MotEvent_Sound(0x4A, t, 0, 6, speed);
        break;
    case 0x381:
        func_0056AB70(0xD7, t, 0, 0, speed);
        func_0056AB70(0xEE, t, 0, 0, speed);
        func_0056AB70(0x129, t, 0, 0, speed);
        func_0056AB70(0x139, t, 0, 0, speed);
        break;
    case 0x382:
        func_0056AB70(0xD, t, 0, 0, speed);
        func_0056AB70(0x7F, t, 0, 0, speed);
        func_0056AB70(0x150, t, 0, 0, speed);
        break;
    case 0x383:
        MotEvent_Sound(0, t, 0, 5, speed);
        break;
    case 0x385:
        func_0056AB70(0x26, t, 0, 0, speed);
        break;
    case 0x386:
        func_0056AB70(0xC, t, 0, 0, speed);
        func_0056AB70(0x16, t, 0, 0, speed);
        MotEvent_Sound(0x24, t, 2, 3, speed);
        func_0056AB70(0x48, t, 0, 0, speed);
        func_0056AB70(0x4C, t, 0, 0, speed);
        break;
    case 0x38E:
        func_0056AB70(0x1C, t, 0, 0, speed);
        break;
    case 0x97:
        func_0056AB70(0x4C, t, 0, 0, speed);
        func_0056AB70(0x86, t, 0, 0, speed);
        func_0056AB70(0x96, t, 0, 0, speed);
        break;
    case 0xAA:
        func_0056AB70(0x19, t, 0, 0, speed);
        func_0056AB70(0x2E, t, 0, 0, speed);
        func_0056AB70(0x96, t, 0, 0, speed);
        func_0056AB70(0xAC, t, 0, 0, speed);
        break;
    case 0xB2:
        func_0056AB70(0x10, t, 0, 0, speed);
        func_0056AB70(0x34, t, 0, 0, speed);
        func_0056AB70(0x96, t, 0, 0, speed);
        func_0056AB70(0xAC, t, 0, 0, speed);
        break;
    case 0xBA:
        func_0056AB70(0xBC, t, 0, 0, speed);
        func_0056AB70(0xFC, t, 0, 0, speed);
        break;
    case 0x399:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xE, t, 2, 8, speed);
        } else {
            func_0056AD50(0xE, t, 0, 2, speed);
        }
        break;
    case 0x39A:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xA, t, 2, 8, speed);
        } else {
            func_0056AD50(0xA, t, 0, 2, speed);
        }
        MotEvent_Sound(0x26, t, 2, 0xC, speed);
        break;
    case 0x39B:
        if (t->unk2 == 0) {
            MotEvent_Sound(0xA, t, 2, 8, speed);
        } else {
            func_0056AD50(0xA, t, 0, 2, speed);
        }
        MotEvent_Sound(0x26, t, 2, 0xC, speed);
        break;
    case 0x39E:
        func_0056AB70(4, t, 0, 0, speed);
        break;
    case 0x18D:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, t, 0, 4, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, t, 0, 4, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 2, 0, speed);
        break;
    case 0x18E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 2, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, t, 3, 0, speed);
        break;
    case 0x190:
        break;
    case 0x191:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, t, 0, 0x19, speed);
        break;
    case 0x192:
        create_actor_effect_callback_after_resource_frame_crossing_candidate(0, t, 0, speed);
        if (D_006E5940[t->unkCB8][0] & 0x20) {
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 7, speed);
        }
        break;
    case 0x193:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, t, 0, 0x18, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0x22, t, 5, 0, speed);
        break;
    }
    MotionEvents_005755B0(t, speed);
}
