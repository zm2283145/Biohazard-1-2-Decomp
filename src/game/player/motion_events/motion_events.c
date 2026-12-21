/* BOTH GAMES | game > player > motion events > motion_events.c */
/* Sounds, attacks and effects that go with each character motion. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "zonerec.h"
#include "relation.h"

/* (weapon flags, gWeapons: 0x20 ...) */
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} MotWeapon;

extern MotWeapon gWeapons[];
void Char_PlayMotionSet0Events(DrawObjFull *o, f32 speed);
void Char_PlayMotionSet1Events(DrawObjFull *o, f32 speed);
void MotionEvents_Set2(DrawObjFull *o, f32 speed);
void dispatch_ce_three_motion_indexed_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_four_motion_indexed_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_five_motion_events(DrawObjFull *o, f32 speed);
void dispatch_ce_six_primary(DrawObjFull *o, f32 speed);
void MotionEvents_Set7(DrawObjFull *o, f32 speed);
void dispatch_ce_eight_motion_surface(DrawObjFull *o, f32 speed);
void dispatch_ce_nine_motion_indexed_surface(DrawObjFull *o, f32 speed);
void MotionEvents_00570310(DrawObjFull *o, f32 speed);
void dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers(DrawObjFull *o, f32 speed);

/* Item motions' timed events (sounds and effects at frames), by the motion (unk212) and the
   second motion (unk1F2). */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);

void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void emit_actor_1b8c70_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep0(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void create_actor_effect_callback_after_resource_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 unused, f32 speed);
void emit_alternate_actor_audio_range_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void emit_model_node_audio_selector_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void emit_position_audio_event_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void dispatch_actor_6b4420_control_on_frame_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, s32 unused, f32 speed);
void dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(DrawObjFull *o, f32 speed);
void alternate_motion3_35_node14_effect_profile1_at_frame1a_candidate(DrawObjFull *o);
void dispatch_eighteen_paired_motion_audio_node_effect_schedules_candidate(DrawObjFull *o, f32 speed);
void dispatch_five_paired_motion_node15(DrawObjFull *o, f32 speed);
void dispatch_four_paired_motion_kind2_audio(DrawObjFull *o, f32 speed);
void dispatch_four_paired_motion_node14(DrawObjFull *o, f32 speed);
void dispatch_long_paired_motion_node_audio_and_effect41_schedules_candidate(DrawObjFull *o, f32 speed);
void dispatch_six_paired_motion_node_audio(DrawObjFull *o, f32 speed);
void dispatch_three_paired_motion_node(DrawObjFull *o, f32 speed);
void motion12_44_node14_effect_profile1_at_frame12_candidate(DrawObjFull *o);
void motion1_2_kind2_audio_at_variant_frame(DrawObjFull *o, f32 speed);
void motion1_2_paired_kind2_audio(DrawObjFull *o, f32 speed);
void motion1_4_node_effect_profile1_schedules(DrawObjFull *o, f32 speed);
void motion3_35_node14_effect_profile1_at_frame1a_candidate(DrawObjFull *o);
void motion_event_callback_59fca0_no_op(void);
void motion_event_callback_5a04e0_no_op(void);
void spawn_node41_effect_on_bank_one_animation_crossing_candidate(s32 frame, DrawObjFull *o, s32 a, f32 speed);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
void Task_MoveItemAlongKeyCurves(void);

/* The position of bone 15 of o's model. */
#define BONE_15_POS(o) (((Mat44 **)((u8 *)(o)->model + 0x820))[15]->m[3])
extern u8 D_00472F10[];
void request_bank1_sound_no_owner(void *p, s32 a);

/* A character's own step for its current motion's set (another character's: dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers).
   Both games. */
void dispatch_actor_ce_effect(DrawObjFull *o, f32 speed) {
    switch (o->motionSource) {
    case 0:
        break;
    case 0xFF:
        dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers(o, speed);
        return;
    }
    switch (o->motionSourceArg) {
    case 0:
        Char_PlayMotionSet0Events(o, speed);
        break;
    case 1:
        Char_PlayMotionSet1Events(o, speed);
        break;
    case 2:
        MotionEvents_Set2(o, speed);
        break;
    case 3:
        dispatch_ce_three_motion_indexed_surface(o, speed);
        break;
    case 4:
        dispatch_ce_four_motion_indexed_surface(o, speed);
        break;
    case 5:
        dispatch_ce_five_motion_events(o, speed);
        break;
    case 6:
        dispatch_ce_six_primary(o, speed);
        break;
    case 7:
        MotionEvents_Set7(o, speed);
        break;
    case 8:
        dispatch_ce_eight_motion_surface(o, speed);
        break;
    case 9:
        dispatch_ce_nine_motion_indexed_surface(o, speed);
        break;
    case 10:
        MotionEvents_00570310(o, speed);
        break;
    }
}
#ifndef VERSION_F2 /* File 2 has its own copy of this function */

/* Runs the motion event handler of the motion set a character uses (unkCE1).
   File 1 only. */
void dispatch_extended_actor_ce_effect_sparse_types_to_fifteen_handlers(DrawObjFull *o, f32 speed) {
    switch (o->motionSourceArg) {
    case 0:
        motion3_35_node14_effect_profile1_at_frame1a_candidate(o);
        break;
    case 1:
        dispatch_eighteen_paired_motion_audio_node_effect_schedules_candidate(o, speed);
        break;
    case 2:
        dispatch_three_paired_motion_node(o, speed);
        break;
    case 5:
        motion_event_callback_59fca0_no_op();
        break;
    case 0xC:
        motion12_44_node14_effect_profile1_at_frame12_candidate(o);
        break;
    case 0x10:
        motion1_4_node_effect_profile1_schedules(o, speed);
        break;
    case 0x12:
        dispatch_five_paired_motion_node15(o, speed);
        break;
    case 0x14:
        alternate_motion3_35_node14_effect_profile1_at_frame1a_candidate(o);
        break;
    case 0x16:
        dispatch_long_paired_motion_node_audio_and_effect41_schedules_candidate(o, speed);
        break;
    case 0x1A:
        motion1_2_kind2_audio_at_variant_frame(o, speed);
        break;
    case 0x1B:
        dispatch_six_paired_motion_node_audio(o, speed);
        break;
    case 0x1D:
        motion1_2_paired_kind2_audio(o, speed);
        break;
    case 0x23:
        motion_event_callback_5a04e0_no_op();
        break;
    case 0x24:
        dispatch_four_paired_motion_node14(o, speed);
        break;
    case 0x2B:
        dispatch_four_paired_motion_kind2_audio(o, speed);
        break;
    }
}
#endif

/* For class 2 actors, starts a callback task when an animation event crosses the given frame.
   Both games. */
void create_class_two_actor_callback(s32 frame, DrawObjFull *o, f32 speed) {
    if (o->character == 2) {
        if (animation_event_crosses_frame_candidate_00543460(o, 1, (f32)frame, speed)) {
            create_callback_task(o, Task_MoveItemAlongKeyCurves);
        }
    }
}

#ifdef VERSION_F2
s32 func_00543FD0(u8 a, u8 b);

/* Plays the sound for what a door does (kind 0 or 1) and its model, at its bone 15.
   File 2 only. */
void emit_model_node_audio_selected_by_kind_and_surface_table_candidate(DrawObjFull *o, s32 kind) {
    request_bank1_sound_no_owner(BONE_15_POS(o), func_00543FD0((u8)o->doorModel, kind));
}
#else
/* Plays the sound for what a door does (kind 0 or 1) and its model (8 higher for those D_00472F10 says), at its
   bone 15.
   File 1 only. */
void emit_model_node_audio_selected_by_kind_and_surface_table_candidate(DrawObjFull *o, u16 kind) {
    s32 snd = 0;

    switch (kind) {
    case 0:
        snd = 0xB;
        break;
    case 1:
        snd = 0xD;
        break;
    }
    switch (D_00472F10[(u8)o->doorModel]) {
    case 0:
        break;
    case 1:
        snd += 8;
        break;
    }
    if (snd != 0) {
        request_bank1_sound_no_owner(BONE_15_POS(o), snd);
    }
}
#endif

/* NOT USED BY FILE 2: its own is in game/player/motion_events/motion_set_events_f2.c. */
/* Requests the sounds, effects and footsteps of the player character's motions as their listed frames pass: first by the motion of layer 0
   (unk1F2), then by the motion of layer 1 (unk212), then the common motion event pass.
   File 1 only. */
void Char_PlayMotionSet0Events(DrawObjFull *o, f32 speed) {
    switch (o->unk1F2) {
    case 0xA0:
        MotEvent_Footstep0(0xE, o, 0, speed);
        MotEvent_Footstep0(0x2E, o, 0, speed);
        break;
    case 0xA1:
        MotEvent_Footstep0(0xE, o, 0, speed);
        MotEvent_Footstep0(0x2E, o, 0, speed);
        break;
    case 0xA2:
        MotEvent_Footstep0(0x18, o, 0, speed);
        MotEvent_Footstep0(0x34, o, 0, speed);
        break;
    case 0xA3:
        MotEvent_Footstep0(0x18, o, 0, speed);
        MotEvent_Footstep0(0x34, o, 0, speed);
        break;
    case 0xA4:
        MotEvent_Footstep0(0x12, o, 0, speed);
        MotEvent_Footstep0(0x32, o, 0, speed);
        break;
    case 0xA5:
        MotEvent_Footstep0(0x28, o, 0, speed);
        MotEvent_Footstep0(0x46, o, 0, speed);
        break;
    case 0xA6:
        MotEvent_Footstep0(0x1E, o, 0, speed);
        MotEvent_Footstep0(0x3E, o, 0, speed);
        break;
    case 0xA7:
        MotEvent_Footstep0(0x24, o, 0, speed);
        MotEvent_Footstep0(0x40, o, 0, speed);
        break;
    case 0xAF:
        MotEvent_Footstep0(1, o, 0, speed);
        MotEvent_Footstep0(0x1F, o, 0, speed);
        break;
    case 0xB0:
        MotEvent_Footstep0(0x19, o, 0, speed);
        MotEvent_Footstep0(0x41, o, 0, speed);
        break;
    case 0x17A:
        MotEvent_Footstep0(0x12, o, 0, speed);
        MotEvent_Footstep0(0x24, o, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep0(4, o, 0, speed);
        MotEvent_Footstep0(0xA, o, 0, speed);
        break;
    }
    {
        switch (o->unk212) {
        case 0x65:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            MotEvent_Footstep(0x74, o, 0, speed);
            MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x46, o, 6, 0x82, 0, speed);
            MotEvent_Effect(0x74, o, 6, 0x81, 0, speed);
            break;
        case 0x66:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            MotEvent_Footstep(0x72, o, 0, speed);
            MotEvent_Footstep(0xA0, o, 0, speed);
            MotEvent_Effect(0x1C, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0x46, o, 6, 0x42, 0, speed);
            MotEvent_Effect(0x72, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0xA0, o, 6, 0x42, 0, speed);
            break;
        case 0x67:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            MotEvent_Footstep(0x82, o, 0, speed);
            if (o->type == 0) {
                MotEvent_Sound(0x58, o, 2, 8, speed);
            } else {
                emit_alternate_actor_audio_range_on_frame_crossing_candidate(0x58, o, 0, 5, speed);
            }
            MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x3C, o, 6, 0x82, 0, speed);
            MotEvent_Effect(0x60, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x82, o, 6, 0x82, 0, speed);
            break;
        case 0x68:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            break;
        case 0x7C:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x56, o, 0, speed);
            MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x56, o, 6, 0x82, 0, speed);
            break;
        case 0x7D:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
            MotEvent_Effect(0x32, o, 6, 0x82, 0, speed);
            break;
        case 0x7E:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x96, o, 0, speed);
            MotEvent_Effect(0x10, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0x3C, o, 6, 0x42, 0, speed);
            MotEvent_Effect(0x66, o, 6, 0x41, 0, speed);
            MotEvent_Effect(0x96, o, 6, 0x42, 0, speed);
            break;
        case 0x7F:
            MotEvent_Footstep(0, o, 0, speed);
            MotEvent_Footstep(0x14, o, 0, speed);
            break;
        case 0x83:
            MotEvent_Sound(0x40, o, 2, 0xA, speed);
            break;
        case 0x84:
            MotEvent_Sound(0x1C, o, 2, 0xA, speed);
            break;
        case 0x85:
            MotEvent_Footstep(0xA, o, 0, speed);
            break;
        case 0x86:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        case 0x87:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x52, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 3, speed);
            MotEvent_Sound(0x5C, o, 2, 0xA, speed);
            MotEvent_Footstep(0x68, o, 3, speed);
            break;
        case 0x88:
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x2C, o, 3, speed);
            MotEvent_Sound(0x70, o, 2, 0xA, speed);
            break;
        case 0x89:
            MotEvent_Footstep(0x30, o, 0, speed);
            MotEvent_Footstep(0x4C, o, 0, speed);
            MotEvent_Footstep(0x6C, o, 0, speed);
            MotEvent_Footstep(0x58, o, 3, speed);
            MotEvent_Sound(0x7E, o, 2, 8, speed);
            break;
        case 0x8A:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Sound(0x32, o, 2, 0xA, speed);
            break;
        case 0x8B:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Sound(0x32, o, 2, 0xA, speed);
            break;
        case 0x92:
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x4C, o, 0, speed);
            break;
        case 0x8D:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        case 0x8E:
            MotEvent_Footstep(0x50, o, 3, speed);
            MotEvent_Sound(0x36, o, 2, 0xA, speed);
            break;
        case 0x8F:
            MotEvent_Footstep(8, o, 3, speed);
            MotEvent_Sound(0xA, o, 2, 0xA, speed);
            break;
        case 0x95:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        case 0x99:
            MotEvent_Footstep(0x5C, o, 2, speed);
            MotEvent_Footstep(0xBA, o, 2, speed);
            break;
        case 0x9A:
            MotEvent_Effect(0x7E, o, 2, 0, 0, speed);
            MotEvent_Footstep(0x30, o, 2, speed);
            MotEvent_Footstep(0x5E, o, 2, speed);
            MotEvent_Footstep(0x7E, o, 0, speed);
            break;
        case 0x9C:
            break;
        case 0x9F:
            break;
        case 0xA9:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x62, o, 0, speed);
            MotEvent_Footstep(0x7E, o, 0, speed);
            break;
        case 0xAC:
            MotEvent_Footstep(0x1D, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        case 0xAD:
            MotEvent_Footstep(0x27, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            MotEvent_Footstep(0x71, o, 0, speed);
            MotEvent_Footstep(0x96, o, 0, speed);
            break;
        case 0xAE:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x8D, o, 0, speed);
            break;
        case 0xB1:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x7A, o, 0, speed);
            MotEvent_Footstep(0x8C, o, 0, speed);
            break;
        case 0xB9:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        case 0xBC:
            MotEvent_Footstep(0x2C, o, 0, speed);
            break;
        case 0xBD:
            MotEvent_Footstep(6, o, 0, speed);
            MotEvent_Footstep(0x33, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            break;
        case 0xBE:
            MotEvent_Footstep(0x37, o, 0, speed);
            MotEvent_Footstep(0x52, o, 0, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            MotEvent_Footstep(0xA3, o, 0, speed);
            break;
        case 0xBF:
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        case 0xC0:
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        case 0xC1:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x5E, o, 0, speed);
            break;
        case 0xC2:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            break;
        case 0xD5:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        case 0xD7:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Attack(0x12, o, 1, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, o, 0, 0, speed);
            break;
        case 0xFC:
            MotEvent_Attack(0x12, o, 1, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, o, 0, 0, speed);
            break;
        case 0xFD:
            MotEvent_Attack(0x12, o, 1, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, o, 0, 0, speed);
            break;
        case 0xE3:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        case 0xE7:
            MotEvent_Footstep(2, o, 0, speed);
            MotEvent_Footstep(0x29, o, 0, speed);
            MotEvent_Footstep(0x49, o, 0, speed);
            MotEvent_Footstep(0x74, o, 0, speed);
            MotEvent_Footstep(0xBE, o, 0, speed);
            break;
        case 0xE8:
            MotEvent_Footstep(0, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x85, o, 0, speed);
            MotEvent_Footstep(0xA5, o, 0, speed);
            MotEvent_Footstep(0xC4, o, 0, speed);
            break;
        case 0xE9:
            MotEvent_Sound(0xA, o, 2, 3, speed);
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Attack(0xA, o, 1, 0, speed);
            MotEvent_Attack(0x18, o, 3, 0, speed);
            break;
        case 0xED:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x11E:
            MotEvent_Footstep(0x3A, o, 0, speed);
            MotEvent_Sound(0x12, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 0, 0x7E, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        case 0x154:
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x7A, o, 0, speed);
            break;
        case 0x155:
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x6A, o, 0, speed);
            MotEvent_Footstep(0x8A, o, 0, speed);
            break;
        case 0x156:
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x6E, o, 0, speed);
            MotEvent_Footstep(0x8A, o, 0, speed);
            MotEvent_Footstep(0xB2, o, 0, speed);
            break;
        case 0x157:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Footstep(0x5C, o, 0, speed);
            MotEvent_Footstep(0x70, o, 0, speed);
            MotEvent_Footstep(0x84, o, 0, speed);
            MotEvent_Footstep(0x9E, o, 0, speed);
            MotEvent_Footstep(0xB8, o, 0, speed);
            break;
        case 0x158:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
            break;
        case 0x159:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
            break;
        case 0x15A:
        case 0x15B:
            if (o->motionKind == 0x39) {
                MotEvent_Attack(1, o, 0, 0xC8, speed);
                MotEvent_Attack(0x64, o, 3, 0, speed);
            }
            break;
        case 0x15C:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
            break;
        case 0x15D:
            emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
            break;
        case 0x160:
            MotEvent_Footstep(0x12, o, 0, speed);
            break;
        case 0x165:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        case 0x169:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x172:
            MotEvent_Footstep(8, o, 0, speed);
            break;
        case 0x174:
            MotEvent_Footstep(0x10, o, 0, speed);
            break;
        case 0x17D:
            MotEvent_Footstep(8, o, 0, speed);
            break;
        case 0x19A:
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        case 0x19C:
        case 0x19F:
        case 0x1A1:
            MotEvent_Effect(0x28, o, 4, 0, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x28, o, 0, 6, speed);
            break;
        case 0x19D:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x1C, o, 0, speed);
            break;
        case 0x1A2:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x30, o, 0, speed);
            break;
        case 0x1A3:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1A4:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            break;
        case 0x1A5:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        case 0x1A6:
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 2, speed);
            break;
        case 0x1A7:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 6, speed);
            break;
        case 0x1A9:
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        case 0x1AC:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x1C, o, 0, speed);
            break;
        case 0x1B1:
            MotEvent_Footstep(0x22, o, 0, speed);
            break;
        case 0x1B2:
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1B3:
            MotEvent_Footstep(0xE, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            break;
        case 0x1B4:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x44, o, 0, speed);
            break;
        case 0x1C1:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        case 0x1C4:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x1C, o, 0, speed);
            break;
        case 0x1C9:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        case 0x1CA:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1CB:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        case 0x1CC:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        case 0x1D0:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x18, o, 0, speed);
            break;
        case 0x1D2:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        case 0x1D3:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1D5:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        case 0x1D7:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            break;
        case 0x1D8:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1D9:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x1DB:
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
            MotEvent_Effect(0, o, 5, 0x1D, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 2, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x38, o, 0, 3, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x62, o, 0, 0x18, speed);
            break;
        case 0x1DC:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            break;
        case 0x1DD:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        case 0xEB:
            MotEvent_Footstep(0xD, o, 0, speed);
            MotEvent_Footstep(0x1F, o, 0, speed);
            break;
        case 0xEC:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            break;
        case 0x108:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        case 0x109:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        case 0x10A:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x16, o, 3, 0, speed);
            break;
        case 0x10C:
            MotEvent_Footstep(0x16, o, 0, speed);
            break;
        case 0x10D:
            MotEvent_Footstep(0xC, o, 0, speed);
            break;
        case 0x10E:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
            break;
        case 0x10F:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
            break;
        case 0x110:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
            break;
        case 0x115:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x12, o, 3, 0, speed);
            break;
        case 0x116:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 2, 0, speed);
            MotEvent_Attack(0x14, o, 3, 0, speed);
            break;
        case 0x117:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
            MotEvent_Sound(0xE, o, 2, 3, speed);
            MotEvent_Attack(0xE, o, 2, 0, speed);
            MotEvent_Attack(0x12, o, 3, 0, speed);
            break;
        case 0x119:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        case 0x11A:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x30, o, 0, speed);
            break;
        case 0x346:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            break;
        case 0x348:
            MotEvent_Footstep(0x28, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        case 0x349:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x34E:
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Footstep(0x28, o, 0, speed);
            break;
        case 0x350:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        case 0x351:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x1F9:
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            MotEvent_Footstep(0x5A, o, 0, speed);
            break;
        case 0x1FB:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        case 0x1FF:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x32, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        case 0x200:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            MotEvent_Footstep(0x38, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        case 0x201:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x54, o, 2, speed);
            MotEvent_Footstep(0x130, o, 0, speed);
            MotEvent_Footstep(0x172, o, 0, speed);
            break;
        case 0x205:
            MotEvent_Footstep(4, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        case 0x206:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        case 0x207:
            MotEvent_Footstep(0x10, o, 1, speed);
            MotEvent_Sound(0x22, o, 2, 8, speed);
            MotEvent_Footstep(0x24, o, 1, speed);
            break;
        case 0x208:
            MotEvent_Footstep(0xA, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        case 0x209:
            MotEvent_Footstep(0x10, o, 0, speed);
            MotEvent_Footstep(0x4C, o, 0, speed);
            break;
        case 0x20A:
            MotEvent_Footstep(6, o, 1, speed);
            MotEvent_Sound(0x1A, o, 2, 8, speed);
            MotEvent_Footstep(0x1C, o, 1, speed);
            break;
        case 0x20B:
            MotEvent_Sound(0xC, o, 2, 0xA, speed);
            MotEvent_Footstep(0xE, o, 0, speed);
            MotEvent_Footstep(0x4E, o, 0, speed);
            break;
        case 0x20C:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Sound(0x20, o, 2, 0xA, speed);
            MotEvent_Footstep(0x4E, o, 0, speed);
            break;
        case 0x20D:
            MotEvent_Footstep(0xB, o, 1, speed);
            MotEvent_Sound(0x10, o, 2, 8, speed);
            MotEvent_Footstep(0x28, o, 1, speed);
            break;
        case 0x20E:
            MotEvent_Footstep(2, o, 0, speed);
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Sound(0x14, o, 2, 0xA, speed);
            break;
        case 0x20F:
            MotEvent_Footstep(0xE, o, 0, speed);
            MotEvent_Sound(0x14, o, 2, 0xA, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        case 0x210:
            MotEvent_Footstep(0, o, 1, speed);
            MotEvent_Footstep(0xA, o, 1, speed);
            MotEvent_Sound(0xE, o, 2, 8, speed);
            break;
        case 0x211:
            MotEvent_Footstep(0x2C, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            break;
        case 0x212:
            MotEvent_Footstep(2, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        case 0x213:
            MotEvent_Footstep(0xE, o, 1, speed);
            MotEvent_Sound(0x1E, o, 2, 8, speed);
            MotEvent_Footstep(0x20, o, 1, speed);
            break;
        case 0x214:
            MotEvent_Footstep(6, o, 0, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            break;
        case 0x215:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        case 0x216:
            MotEvent_Footstep(6, o, 1, speed);
            MotEvent_Sound(0x18, o, 2, 8, speed);
            MotEvent_Footstep(0x1A, o, 1, speed);
            break;
        case 0x21A:
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            break;
        case 0x21B:
            MotEvent_Footstep(0x2F, o, 0, speed);
            MotEvent_Footstep(0x6A, o, 0, speed);
            break;
        case 0x21C:
            MotEvent_Footstep(7, o, 0, speed);
            MotEvent_Footstep(0x11, o, 0, speed);
            break;
        case 0x21D:
            MotEvent_Footstep(0x23, o, 0, speed);
            MotEvent_Footstep(0x2A, o, 0, speed);
            break;
        case 0x21E:
            MotEvent_Footstep(0x71, o, 0, speed);
            MotEvent_Footstep(0x99, o, 0, speed);
            break;
        case 0x222:
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x84, o, 0, speed);
            MotEvent_Sound(0x36, o, 0, 6, speed);
            break;
        case 0x223:
            MotEvent_Footstep(0x5E, o, 0, speed);
            MotEvent_Footstep(0x5F, o, 0, speed);
            break;
        case 0x229:
            MotEvent_Footstep(0x5C, o, 0, speed);
            break;
        case 0x22A:
            MotEvent_Footstep(0xD, o, 0, speed);
            break;
        case 0x22E:
            MotEvent_Footstep(0x42, o, 0, speed);
            break;
        case 0x234:
            MotEvent_Sound(0x22, o, 2, 8, speed);
            MotEvent_Sound(0x96, o, 0, 6, speed);
            MotEvent_Sound(0x96, o, 2, 0xC, speed);
            MotEvent_Sound(0xE0, o, 2, 0xC, speed);
            MotEvent_Sound(0x11A, o, 2, 0xC, speed);
            MotEvent_Sound(0x1A8, o, 2, 0xC, speed);
            MotEvent_Sound(0x1CC, o, 2, 0xC, speed);
            MotEvent_Footstep(0x1B4, o, 4, speed);
            MotEvent_Footstep(0x1D8, o, 4, speed);
            break;
        case 0x235:
            MotEvent_Footstep(0x10B, o, 0, speed);
            MotEvent_Footstep(8, o, 4, speed);
            MotEvent_Footstep(0x3A, o, 4, speed);
            break;
        case 0x236:
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        case 0x237:
            MotEvent_Sound(0x1E, o, 2, 8, speed);
            MotEvent_Sound(0x96, o, 0, 6, speed);
            MotEvent_Sound(0x96, o, 2, 0xC, speed);
            MotEvent_Sound(0xE0, o, 2, 0xC, speed);
            MotEvent_Sound(0x11A, o, 2, 0xC, speed);
            MotEvent_Footstep(0x1A8, o, 0, speed);
            break;
        case 0x2E1:
            MotEvent_Footstep(0x18, o, 3, speed);
            MotEvent_Footstep(0x40, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            break;
        case 0x246:
            MotEvent_Footstep(0x24, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            break;
        case 0x247:
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x7C, o, 3, speed);
            MotEvent_Footstep(0xA2, o, 0, speed);
            break;
        case 0x248:
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Footstep(0x3E, o, 0, speed);
            break;
        case 0x249:
            MotEvent_Footstep(0x20, o, 0, speed);
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x84, o, 0, speed);
            MotEvent_Footstep(0xAC, o, 0, speed);
            MotEvent_Footstep(0xCA, o, 0, speed);
            break;
        case 0x24A:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            break;
        case 0x24B:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            break;
        case 0x24D:
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Sound(0x72, o, 2, 0xC, speed);
            MotEvent_Sound(0xB2, o, 2, 0xC, speed);
            MotEvent_Sound(0xEA, o, 2, 0xC, speed);
            MotEvent_Sound(0x112, o, 2, 0xC, speed);
            break;
        case 0x24E:
            MotEvent_Footstep(2, o, 4, speed);
            MotEvent_Footstep(0x38, o, 4, speed);
            MotEvent_Sound(0x6E, o, 2, 0xC, speed);
            MotEvent_Sound(0x94, o, 2, 0xC, speed);
            MotEvent_Footstep(0xCC, o, 0, speed);
            MotEvent_Footstep(0xF2, o, 0, speed);
            MotEvent_Footstep(0x120, o, 0, speed);
            MotEvent_Footstep(0x13C, o, 0, speed);
            break;
        case 0x254:
            MotEvent_Footstep(0x10, o, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 1, speed);
            MotEvent_Sound(0x10, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 2, 0, speed);
            MotEvent_Attack(0x1E, o, 3, 0, speed);
            break;
        case 0x255:
            MotEvent_Footstep(0x10, o, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 1, speed);
            MotEvent_Sound(0x10, o, 2, 3, speed);
            MotEvent_Attack(0x10, o, 2, 0, speed);
            MotEvent_Attack(0x1C, o, 3, 0, speed);
            break;
        case 0x256:
            MotEvent_Footstep(0x14, o, 0, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x16, o, 0, 1, speed);
            MotEvent_Sound(0x16, o, 2, 3, speed);
            MotEvent_Effect(0x18, o, 3, 0x12, 0, speed);
            MotEvent_Attack(0x16, o, 2, 0, speed);
            MotEvent_Attack(0x1E, o, 3, 0, speed);
            break;
        case 0x258:
            MotEvent_Footstep(0, o, 0, speed);
            MotEvent_Footstep(0x12, o, 0, speed);
            break;
        case 0x259:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x20, o, 0, speed);
            break;
        case 0x25A:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, o, 0, 1, speed);
            MotEvent_Sound(0x1E, o, 2, 3, speed);
            MotEvent_Attack(0x20, o, 2, 0, speed);
            MotEvent_Attack(0x28, o, 3, 0, speed);
            MotEvent_Footstep(0x65, o, 0, speed);
            break;
        case 0x25B:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, o, 0, 1, speed);
            MotEvent_Sound(0x1E, o, 2, 3, speed);
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Attack(0x26, o, 2, 0, speed);
            MotEvent_Attack(0x2C, o, 3, 0, speed);
            break;
        case 0x25C:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x24, o, 0, 1, speed);
            MotEvent_Sound(0x24, o, 2, 3, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Attack(0x28, o, 2, 0, speed);
            MotEvent_Attack(0x2E, o, 3, 0, speed);
            break;
        case 0x25D:
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x3D, o, 0, speed);
            break;
        case 0x25E:
            MotEvent_Footstep(0x34, o, 0, speed);
            MotEvent_Footstep(0x69, o, 0, speed);
            break;
        case 0x25F:
            MotEvent_Footstep(0x18, o, 0, speed);
            MotEvent_Footstep(0x4A, o, 0, speed);
            break;
        case 0x263:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x266:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            break;
        case 0x268:
            MotEvent_Footstep(0x1E, o, 0, speed);
            break;
        case 0x269:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x3E, o, 0, speed);
            break;
        case 0x26B:
            MotEvent_Footstep(0x3A, o, 0, speed);
            break;
        case 0x2D5:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x5E, o, 0, speed);
            break;
        case 0x2D6:
            MotEvent_Footstep(0x22, o, 0, speed);
            break;
        case 0x2D7:
            MotEvent_Footstep(0x30, o, 0, speed);
            MotEvent_Footstep(0x54, o, 0, speed);
            MotEvent_Footstep(0x66, o, 0, speed);
            MotEvent_Footstep(0x7B, o, 0, speed);
            break;
        case 0x2D8:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x5A, o, 4, speed);
            MotEvent_Footstep(0x74, o, 4, speed);
            MotEvent_Footstep(0x8A, o, 4, speed);
            MotEvent_Footstep(0xB4, o, 4, speed);
            break;
        case 0x2D9:
            MotEvent_Footstep(0x14, o, 4, speed);
            MotEvent_Footstep(0x32, o, 4, speed);
            MotEvent_Footstep(0x54, o, 4, speed);
            MotEvent_Footstep(0x76, o, 4, speed);
            break;
        case 0x2DD:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x36, o, 0, speed);
            MotEvent_Footstep(0x48, o, 0, speed);
            break;
        case 0x2DE:
            MotEvent_Footstep(0x22, o, 4, speed);
            MotEvent_Footstep(0x48, o, 4, speed);
            break;
        case 0x2DF:
            MotEvent_Footstep(0x24, o, 4, speed);
            MotEvent_Footstep(0x4C, o, 4, speed);
            break;
        case 0x302:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        case 0x303:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x46, o, 0, speed);
            break;
        case 0x305:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        case 0x306:
            MotEvent_Footstep(0x1A, o, 0, speed);
            MotEvent_Footstep(0x34, o, 0, speed);
            MotEvent_Footstep(0x50, o, 0, speed);
            break;
        case 0x307:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        case 0x308:
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x60, o, 0, speed);
            break;
        case 0x309:
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x8A, o, 0, speed);
            MotEvent_Footstep(0xAC, o, 0, speed);
            break;
        case 0x30A:
            MotEvent_Footstep(0x22, o, 0, speed);
            MotEvent_Footstep(0x42, o, 0, speed);
            MotEvent_Footstep(0x68, o, 0, speed);
            MotEvent_Footstep(0x88, o, 0, speed);
            MotEvent_Footstep(0xAC, o, 0, speed);
            break;
        case 0x30B:
            MotEvent_Footstep(0x24, o, 0, speed);
            break;
        case 0x30E:
            MotEvent_Footstep(0x14E, o, 0, speed);
            MotEvent_Footstep(0x178, o, 0, speed);
            MotEvent_Sound(0x3E, o, 0, 6, speed);
            break;
        case 0x364:
            MotEvent_Footstep(8, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Footstep(0x90, o, 0, speed);
            MotEvent_Footstep(0xA2, o, 0, speed);
            MotEvent_Footstep(0xD0, o, 0, speed);
            MotEvent_Footstep(0xE2, o, 0, speed);
            MotEvent_Footstep(0xF4, o, 0, speed);
            MotEvent_Footstep(0x19A, o, 0, speed);
            MotEvent_Footstep(0x1BC, o, 0, speed);
            break;
        case 0x379:
            MotEvent_Footstep(0x1E, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            MotEvent_Footstep(0x3C, o, 0, speed);
            MotEvent_Footstep(0x6C, o, 0, speed);
            MotEvent_Footstep(0x78, o, 0, speed);
            MotEvent_Footstep(0x9E, o, 0, speed);
            MotEvent_Footstep(0xB0, o, 0, speed);
            break;
        case 0x37A:
            MotEvent_Footstep(0x1C, o, 0, speed);
            MotEvent_Footstep(0x26, o, 0, speed);
            MotEvent_Sound(0, o, 2, 3, speed);
            MotEvent_Footstep(0x86, o, 0, speed);
            MotEvent_Footstep(0xBC, o, 0, speed);
            break;
        case 0x37B:
            MotEvent_Sound(0, o, 2, 3, speed);
            break;
        case 0x37F:
            MotEvent_Sound(0, o, 2, 1, speed);
            break;
        case 0x380:
            MotEvent_Footstep(0x154, o, 0, speed);
            MotEvent_Footstep(0x180, o, 0, speed);
            MotEvent_Sound(0x4A, o, 0, 6, speed);
            break;
        case 0x381:
            MotEvent_Footstep(0xD7, o, 0, speed);
            MotEvent_Footstep(0xEE, o, 0, speed);
            MotEvent_Footstep(0x129, o, 0, speed);
            MotEvent_Footstep(0x139, o, 0, speed);
            break;
        case 0x382:
            MotEvent_Footstep(0xD, o, 0, speed);
            MotEvent_Footstep(0x7F, o, 0, speed);
            MotEvent_Footstep(0x150, o, 0, speed);
            break;
        case 0x383:
            MotEvent_Sound(0, o, 0, 5, speed);
            break;
        case 0x386:
            MotEvent_Footstep(0xC, o, 0, speed);
            MotEvent_Footstep(0x16, o, 0, speed);
            MotEvent_Sound(0x24, o, 2, 3, speed);
            MotEvent_Footstep(0x4A, o, 0, speed);
            MotEvent_Footstep(0x4E, o, 0, speed);
            break;
        case 0x97:
            MotEvent_Footstep(0x4C, o, 0, speed);
            MotEvent_Footstep(0x80, o, 0, speed);
            MotEvent_Footstep(0x97, o, 0, speed);
            break;
        case 0xAA:
            MotEvent_Footstep(0x12, o, 0, speed);
            MotEvent_Footstep(0x30, o, 0, speed);
            MotEvent_Footstep(0x9C, o, 0, speed);
            MotEvent_Footstep(0xA8, o, 0, speed);
            break;
        case 0xB2:
            MotEvent_Footstep(0x14, o, 0, speed);
            MotEvent_Footstep(0x2E, o, 0, speed);
            MotEvent_Footstep(0x98, o, 0, speed);
            MotEvent_Footstep(0xAA, o, 0, speed);
            break;
        case 0xBA:
            MotEvent_Footstep(0xC8, o, 0, speed);
            MotEvent_Footstep(0xF8, o, 0, speed);
            break;
        case 0x399:
            MotEvent_Sound(0xE, o, 2, 8, speed);
            break;
        case 0x39A:
            MotEvent_Sound(0xA, o, 2, 8, speed);
            MotEvent_Sound(0x26, o, 2, 0xC, speed);
            break;
        case 0x39B:
            MotEvent_Sound(0xA, o, 2, 8, speed);
            MotEvent_Sound(0x26, o, 2, 0xC, speed);
            break;
        case 0x39E:
            MotEvent_Footstep(4, o, 0, speed);
            break;
        case 0x18D:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, o, 0, 4, speed);
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, o, 0, 4, speed);
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
            break;
        case 0x18E:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 2, speed);
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 3, 0, speed);
            break;
        case 0x190:
            break;
        case 0x191:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 0x19, speed);
            break;
        case 0x192:
            create_actor_effect_callback_after_resource_frame_crossing_candidate(0, o, 0, speed);
            if (gWeapons[(u16)o->weaponKind].flags & 0x20) {
                emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 7, speed);
                emit_actor_1b8c70_event_on_frame_crossing_candidate(0x32, o, 0, 2, speed);
            }
            break;
        case 0x193:
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 0x18, speed);
            dispatch_actor_6b4420_control_on_frame_crossing_candidate(0x22, o, 5, 0, speed);
            break;
        }
    }
    dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(o, speed);
}

/* NOT USED BY FILE 2: its own is in game/player/motion_events/motion_set_events_f2.c. */
/* Player motions' timed events (sounds and effects at frames), by the second motion (unk1F2)
   and the motion (unk212); then dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate's.
   File 1 only. */
void Char_PlayMotionSet1Events(DrawObjFull *o, f32 speed) {
    switch (o->unk1F2) {
    case 0xA0:
        MotEvent_Footstep0(0x26, o, 0, speed);
        break;
    case 0xA1:
        MotEvent_Footstep0(0x28, o, 0, speed);
        break;
    case 0xA2:
        MotEvent_Footstep0(0x22, o, 0, speed);
        break;
    case 0xA3:
        MotEvent_Footstep0(0x28, o, 0, speed);
        break;
    case 0xA4:
        MotEvent_Footstep0(0x16, o, 0, speed);
        MotEvent_Footstep0(0x44, o, 0, speed);
        break;
    case 0xA5:
        MotEvent_Footstep0(0x22, o, 0, speed);
        break;
    case 0xA6:
        MotEvent_Footstep0(0x1E, o, 0, speed);
        MotEvent_Footstep0(0x42, o, 0, speed);
        break;
    case 0xA7:
        MotEvent_Footstep0(0x16, o, 0, speed);
        MotEvent_Footstep0(0x3E, o, 0, speed);
        break;
    case 0xAF:
        MotEvent_Footstep0(1, o, 0, speed);
        MotEvent_Footstep0(0x1F, o, 0, speed);
        break;
    case 0xB0:
        MotEvent_Footstep0(0x19, o, 0, speed);
        MotEvent_Footstep0(0x43, o, 0, speed);
        break;
    case 0xBF:
        MotEvent_Footstep0(0x2C, o, 0, speed);
        break;
    case 0xC0:
        MotEvent_Footstep0(0x2E, o, 0, speed);
        break;
    case 0x17A:
        MotEvent_Footstep0(0x14, o, 0, speed);
        MotEvent_Footstep0(0x20, o, 0, speed);
        break;
    case 0x17B:
        MotEvent_Footstep0(0x12, o, 0, speed);
        MotEvent_Footstep0(0x26, o, 0, speed);
        break;
    }
    switch (o->unk212) {
    case 0x65:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x3A, o, 0, speed);
        MotEvent_Effect(0x18, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x3A, o, 6, 0x82, 0, speed);
        break;
    case 0x66:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Effect(0x16, o, 6, 0x41, 0, speed);
        MotEvent_Effect(0x36, o, 6, 0x42, 0, speed);
        break;
    case 0x67:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Sound(0x32, o, 2, 8, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Effect(0x1C, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x34, o, 6, 0x82, 0, speed);
        break;
    case 0x68:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x7C:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x4C, o, 0, speed);
        MotEvent_Effect(0x1A, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x4C, o, 6, 0x82, 0, speed);
        break;
    case 0x7D:
        MotEvent_Footstep(0x1E, o, 1, speed);
        MotEvent_Footstep(0x36, o, 1, speed);
        MotEvent_Effect(0x1E, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x36, o, 6, 0x82, 0, speed);
        break;
    case 0x7E:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x74, o, 0, speed);
        MotEvent_Footstep(0xA4, o, 0, speed);
        MotEvent_Effect(0x10, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0x44, o, 6, 0x82, 0, speed);
        MotEvent_Effect(0x74, o, 6, 0x81, 0, speed);
        MotEvent_Effect(0xA4, o, 6, 0x82, 0, speed);
        break;
    case 0x7F:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x83:
        MotEvent_Sound(0x20, o, 2, 0xA, speed);
        break;
    case 0x84:
        MotEvent_Sound(0x46, o, 2, 0xA, speed);
        break;
    case 0x85:
        MotEvent_Footstep(0xC, o, 0, speed);
        break;
    case 0x86:
        MotEvent_Footstep(8, o, 0, speed);
        break;
    case 0x87:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 3, speed);
        MotEvent_Sound(0x2E, o, 2, 0xA, speed);
        MotEvent_Footstep(0x68, o, 3, speed);
        break;
    case 0x88:
        MotEvent_Sound(0x38, o, 2, 0xA, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x2C, o, 3, speed);
        break;
    case 0x89:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x72, o, 0, speed);
        MotEvent_Sound(0x72, o, 2, 8, speed);
        MotEvent_Footstep(0x5C, o, 3, speed);
        break;
    case 0x8A:
        MotEvent_Sound(0x16, o, 2, 0xA, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    case 0x8B:
        MotEvent_Sound(0x16, o, 2, 0xA, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    case 0x8D:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x12, o, 0, speed);
        break;
    case 0x8E:
        MotEvent_Footstep(0x4A, o, 3, speed);
        MotEvent_Sound(0x22, o, 2, 0xA, speed);
        break;
    case 0x8F:
        MotEvent_Footstep(0x12, o, 3, speed);
        MotEvent_Footstep(0x44, o, 3, speed);
        MotEvent_Sound(0x3C, o, 2, 0xA, speed);
        break;
    case 0x92:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        break;
    case 0x95:
        MotEvent_Footstep(2, o, 0, speed);
        break;
    case 0x99:
        MotEvent_Footstep(0x56, o, 2, speed);
        MotEvent_Footstep(0xB0, o, 2, speed);
        break;
    case 0x9A:
        MotEvent_Effect(0x5C, o, 2, 0, 0, speed);
        MotEvent_Footstep(0x10, o, 2, speed);
        MotEvent_Footstep(0x4A, o, 2, speed);
        MotEvent_Footstep(0x5C, o, 0, speed);
        break;
    case 0x9C:
        break;
    case 0x9F:
        break;
    case 0xA8:
        break;
    case 0xA9:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x76, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        break;
    case 0xAC:
        MotEvent_Footstep(0x34, o, 0, speed);
        break;
    case 0xAD:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x74, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        break;
    case 0xAE:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x8D, o, 0, speed);
        break;
    case 0xB1:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x29, o, 0, speed);
        MotEvent_Footstep(0x45, o, 0, speed);
        MotEvent_Footstep(0x7A, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        break;
    case 0xB9:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x2A, o, 0, speed);
        break;
    case 0xBC:
        MotEvent_Footstep(0x17, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    case 0xBD:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        MotEvent_Footstep(0x87, o, 0, speed);
        break;
    case 0xBE:
        MotEvent_Footstep(0x3A, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        MotEvent_Footstep(0x82, o, 0, speed);
        MotEvent_Footstep(0xA0, o, 0, speed);
        break;
    case 0xBF:
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    case 0xC0:
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    case 0xD5:
        MotEvent_Footstep(0xE, o, 0, speed);
        break;
    case 0xD7:
        MotEvent_Attack(0x14, o, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 0, speed);
        break;
    case 0xFC:
        MotEvent_Attack(0x14, o, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 0, speed);
        break;
    case 0xFD:
        MotEvent_Attack(0x14, o, 1, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 0, speed);
        break;
    case 0xE3:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0xE7:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x29, o, 0, speed);
        MotEvent_Footstep(0x49, o, 0, speed);
        MotEvent_Footstep(0x74, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        MotEvent_Footstep(0xBE, o, 0, speed);
        break;
    case 0xE8:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        MotEvent_Footstep(0x6E, o, 0, speed);
        MotEvent_Footstep(0xA5, o, 0, speed);
        MotEvent_Footstep(0xC4, o, 0, speed);
        break;
    case 0xE9:
        MotEvent_Sound(0xA, o, 2, 3, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Attack(0xA, o, 1, 0, speed);
        MotEvent_Attack(0x18, o, 3, 0, speed);
        break;
    case 0xED:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        break;
    case 0x11E:
        MotEvent_Footstep(0x3A, o, 0, speed);
        MotEvent_Sound(0x12, o, 2, 3, speed);
        MotEvent_Attack(0x10, o, 0, 0x7E, speed);
        MotEvent_Attack(0x16, o, 3, 0, speed);
        break;
    case 0x154:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        MotEvent_Footstep(0x6A, o, 0, speed);
        break;
    case 0x155:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        MotEvent_Footstep(0x7E, o, 0, speed);
        MotEvent_Footstep(0x94, o, 0, speed);
        break;
    case 0x156:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x88, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        break;
    case 0x157:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x62, o, 0, speed);
        MotEvent_Footstep(0x80, o, 0, speed);
        MotEvent_Footstep(0x94, o, 0, speed);
        MotEvent_Footstep(0xCC, o, 0, speed);
        break;
    case 0x158:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
        break;
    case 0x159:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
        break;
    case 0x15A:
    case 0x15B:
        if (o->motionKind == 0x39) {
            MotEvent_Attack(1, o, 0, 0xC8, speed);
            MotEvent_Attack(0x64, o, 3, 0, speed);
        }
        break;
    case 0x15C:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
        break;
    case 0x15D:
        emit_model_node_audio_selector_on_frame_crossing_candidate(0x24, o, 0, speed);
        break;
    case 0x160:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    case 0x164:
        MotEvent_Footstep(0xE, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    case 0x165:
        MotEvent_Footstep(0x30, o, 0, speed);
        break;
    case 0x169:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        break;
    case 0x36B:
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    case 0x36C:
        break;
    case 0x36D:
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x370:
        MotEvent_Footstep(0x25, o, 0, speed);
        MotEvent_Footstep(0x3E, o, 0, speed);
        break;
    case 0x371:
        break;
    case 0x372:
        MotEvent_Footstep(0x41, o, 0, speed);
        MotEvent_Footstep(0x57, o, 0, speed);
        break;
    case 0x375:
        MotEvent_Footstep(0x15, o, 0, speed);
        MotEvent_Footstep(0x3A, o, 0, speed);
        break;
    case 0x376:
        MotEvent_Footstep(0x40, o, 0, speed);
        MotEvent_Footstep(0x5C, o, 0, speed);
        break;
    case 0x377:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x378:
        MotEvent_Footstep(0x41, o, 0, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        break;
    case 0x16D:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x106, o, 0, speed);
        MotEvent_Footstep(0x120, o, 0, speed);
        break;
    case 0x16E:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x104, o, 0, speed);
        MotEvent_Footstep(0x122, o, 0, speed);
        break;
    case 0x172:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    case 0x174:
        MotEvent_Footstep(2, o, 0, speed);
        break;
    case 0x19A:
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    case 0x19C:
    case 0x19F:
    case 0x1A1:
        MotEvent_Effect(0x28, o, 4, 0, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x28, o, 0, 6, speed);
        break;
    case 0x19D:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        break;
    case 0x1A2:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x2D, o, 0, speed);
        break;
    case 0x1A3:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x2D, o, 0, speed);
        break;
    case 0x1A4:
        MotEvent_Footstep(0x12, o, 0, speed);
        break;
    case 0x1A5:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    case 0x1A6:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 2, speed);
        break;
    case 0x1A7:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 6, speed);
        break;
    case 0x1AC:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    case 0x1B1:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        break;
    case 0x1B2:
        MotEvent_Footstep(0x1D, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    case 0x1B4:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x1B5:
        break;
    case 0x1B8:
        break;
    case 0x1BD:
        break;
    case 0x1BE:
        break;
    case 0x1D0:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    case 0x1D2:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    case 0x1D3:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        break;
    case 0x1D5:
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Footstep(0x38, o, 0, speed);
        break;
    case 0x1D7:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3A, o, 0, speed);
        break;
    case 0x1D8:
        MotEvent_Footstep(2, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x1D9:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x2A, o, 0, speed);
        break;
    case 0x1DB:
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
        MotEvent_Effect(0, o, 5, 0x19, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 2, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x48, o, 0, 3, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x70, o, 0, 0x18, speed);
        break;
    case 0x1DC:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x2A, o, 0, speed);
        break;
    case 0x1DD:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x3A3:
        emit_position_audio_event_on_frame_crossing_candidate(0x6E, o, 0xB7, speed);
        break;
    case 0xEB:
        MotEvent_Footstep(0x16, o, 0, speed);
        break;
    case 0xEC:
        MotEvent_Footstep(0xC, o, 0, speed);
        break;
    case 0x108:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x12, o, 0, 1, speed);
        MotEvent_Sound(0x12, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x1C, o, 3, 0, speed);
        break;
    case 0x109:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 1, speed);
        MotEvent_Sound(0x10, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x1C, o, 3, 0, speed);
        break;
    case 0x10A:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 1, speed);
        MotEvent_Sound(0x14, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x1C, o, 3, 0, speed);
        break;
    case 0x10C:
        MotEvent_Footstep(0x1A, o, 0, speed);
        break;
    case 0x10D:
        MotEvent_Footstep(0x1A, o, 0, speed);
        break;
    case 0x10E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
        break;
    case 0x10F:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
        break;
    case 0x110:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0, o, 0, 0x11, speed);
        break;
    case 0x115:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
        MotEvent_Sound(0xE, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    case 0x116:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
        MotEvent_Sound(0xE, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    case 0x117:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xE, o, 0, 1, speed);
        MotEvent_Sound(0xE, o, 2, 3, speed);
        MotEvent_Attack(0xE, o, 2, 0, speed);
        MotEvent_Attack(0x14, o, 3, 0, speed);
        break;
    case 0x119:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    case 0x11A:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    case 0x346:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        break;
    case 0x348:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x40, o, 0, speed);
        break;
    case 0x349:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        break;
    case 0x350:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x1F9:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        break;
    case 0x1FB:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x1FF:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        break;
    case 0x200:
        MotEvent_Footstep(4, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    case 0x201:
        MotEvent_Footstep(0x130, o, 0, speed);
        break;
    case 0x205:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    case 0x206:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    case 0x207:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Sound(0x1E, o, 2, 8, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x208:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x209:
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    case 0x20A:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Sound(0x1C, o, 2, 8, speed);
        MotEvent_Footstep(0x1E, o, 0, speed);
        break;
    case 0x20B:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Sound(0x1E, o, 2, 0xA, speed);
        break;
    case 0x20C:
        MotEvent_Sound(0x1E, o, 2, 0xA, speed);
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x62, o, 0, speed);
        break;
    case 0x20D:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Sound(0x12, o, 2, 8, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    case 0x20E:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Sound(0x20, o, 2, 0xA, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    case 0x20F:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Sound(0x12, o, 2, 0xA, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        break;
    case 0x210:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Sound(0xC, o, 2, 8, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    case 0x211:
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x56, o, 0, speed);
        break;
    case 0x212:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x5A, o, 0, speed);
        break;
    case 0x213:
        MotEvent_Footstep(0xE, o, 0, speed);
        MotEvent_Sound(0x1E, o, 2, 8, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x214:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x215:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    case 0x216:
        MotEvent_Footstep(0xE, o, 0, speed);
        MotEvent_Sound(0x20, o, 2, 8, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        break;
    case 0x21A:
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    case 0x21B:
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x78, o, 0, speed);
        break;
    case 0x21C:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        break;
    case 0x21D:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    case 0x21E:
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        break;
    case 0x222:
        MotEvent_Footstep(0x64, o, 0, speed);
        MotEvent_Sound(0x2C, o, 0, 6, speed);
        break;
    case 0x223:
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    case 0x229:
        MotEvent_Footstep(0x64, o, 0, speed);
        break;
    case 0x22A:
        MotEvent_Footstep(0xC, o, 0, speed);
        break;
    case 0x22E:
        MotEvent_Footstep(0x40, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        break;
    case 0x234:
        MotEvent_Sound(0x1A, o, 2, 8, speed);
        MotEvent_Sound(0x94, o, 0, 6, speed);
        MotEvent_Sound(0x94, o, 2, 0xC, speed);
        MotEvent_Sound(0xE8, o, 2, 0xC, speed);
        MotEvent_Sound(0x136, o, 2, 0xC, speed);
        MotEvent_Sound(0x162, o, 2, 0xC, speed);
        MotEvent_Sound(0x1A8, o, 2, 0xC, speed);
        MotEvent_Sound(0x1DA, o, 2, 0xC, speed);
        MotEvent_Footstep(0x1F6, o, 4, speed);
        MotEvent_Footstep(0x23A, o, 4, speed);
        break;
    case 0x235:
        MotEvent_Footstep(0x12A, o, 0, speed);
        MotEvent_Footstep(0xA, o, 4, speed);
        MotEvent_Footstep(0x3E, o, 4, speed);
        break;
    case 0x236:
        MotEvent_Footstep(0x5C, o, 0, speed);
        break;
    case 0x237:
        MotEvent_Sound(0x1E, o, 2, 8, speed);
        MotEvent_Sound(0x94, o, 0, 6, speed);
        MotEvent_Sound(0x94, o, 2, 0xC, speed);
        MotEvent_Sound(0xD8, o, 2, 0xC, speed);
        MotEvent_Sound(0x112, o, 2, 0xC, speed);
        MotEvent_Footstep(0x1A6, o, 0, speed);
        break;
    case 0x246:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    case 0x247:
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        MotEvent_Footstep(0x7C, o, 3, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        break;
    case 0x248:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x3E, o, 0, speed);
        break;
    case 0x249:
        MotEvent_Footstep(0x20, o, 0, speed);
        MotEvent_Footstep(0x64, o, 0, speed);
        MotEvent_Footstep(0x84, o, 0, speed);
        MotEvent_Footstep(0xAE, o, 0, speed);
        MotEvent_Footstep(0xCC, o, 0, speed);
        break;
    case 0x24A:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        break;
    case 0x24B:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        break;
    case 0x24D:
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Sound(0x72, o, 2, 0xC, speed);
        MotEvent_Sound(0xB2, o, 2, 0xC, speed);
        MotEvent_Sound(0xEA, o, 2, 0xC, speed);
        MotEvent_Sound(0x112, o, 2, 0xC, speed);
        break;
    case 0x24E:
        MotEvent_Footstep(2, o, 4, speed);
        MotEvent_Footstep(0x38, o, 4, speed);
        MotEvent_Sound(0x6E, o, 2, 0xC, speed);
        MotEvent_Sound(0x94, o, 2, 0xC, speed);
        MotEvent_Footstep(0xCC, o, 0, speed);
        MotEvent_Footstep(0xF2, o, 0, speed);
        MotEvent_Footstep(0x12A, o, 0, speed);
        MotEvent_Footstep(0x146, o, 0, speed);
        break;
    case 0x253:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x13, o, 0, speed);
        break;
    case 0x254:
        MotEvent_Footstep(0x10, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 1, speed);
        MotEvent_Sound(0x14, o, 2, 3, speed);
        MotEvent_Attack(0x12, o, 2, 0, speed);
        MotEvent_Attack(0x22, o, 3, 0, speed);
        break;
    case 0x255:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x14, o, 0, 1, speed);
        MotEvent_Sound(0x14, o, 2, 3, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Attack(0x14, o, 2, 0, speed);
        MotEvent_Attack(0x20, o, 3, 0, speed);
        break;
    case 0x256:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x18, o, 0, 1, speed);
        MotEvent_Sound(0x18, o, 2, 3, speed);
        MotEvent_Effect(0x1E, o, 3, 0x12, 0, speed);
        MotEvent_Attack(0x1A, o, 2, 0, speed);
        MotEvent_Attack(0x26, o, 3, 0, speed);
        break;
    case 0x257:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0x258:
        MotEvent_Footstep0(0x10, o, 0, speed);
        MotEvent_Footstep0(0x26, o, 0, speed);
        break;
    case 0x259:
        MotEvent_Footstep0(0x14, o, 0, speed);
        MotEvent_Footstep0(0x28, o, 0, speed);
        break;
    case 0x25A:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x22, o, 0, 1, speed);
        MotEvent_Sound(0x22, o, 2, 3, speed);
        MotEvent_Attack(0x24, o, 2, 0, speed);
        MotEvent_Attack(0x2A, o, 3, 0, speed);
        break;
    case 0x25B:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x24, o, 0, 1, speed);
        MotEvent_Sound(0x24, o, 2, 3, speed);
        MotEvent_Attack(0x26, o, 2, 0, speed);
        MotEvent_Attack(0x2C, o, 3, 0, speed);
        break;
    case 0x25C:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x5E, o, 0, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x22, o, 0, 1, speed);
        MotEvent_Sound(0x22, o, 2, 3, speed);
        MotEvent_Attack(0x24, o, 2, 0, speed);
        MotEvent_Attack(0x2A, o, 3, 0, speed);
        break;
    case 0x25D:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x2C, o, 0, speed);
        break;
    case 0x25E:
        MotEvent_Footstep(0x23, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    case 0x25F:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x263:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    case 0x266:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    case 0x268:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        break;
    case 0x269:
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x2B, o, 0, speed);
        break;
    case 0x26B:
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    case 0x2D5:
        MotEvent_Footstep(0x23, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    case 0x2D6:
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    case 0x2D7:
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0x54, o, 0, speed);
        MotEvent_Footstep(0x66, o, 0, speed);
        MotEvent_Footstep(0x7A, o, 0, speed);
        break;
    case 0x2D8:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x8A, o, 3, speed);
        MotEvent_Footstep(0xC4, o, 3, speed);
        break;
    case 0x2D9:
        MotEvent_Footstep(0x18, o, 3, speed);
        MotEvent_Footstep(0x6E, o, 3, speed);
        break;
    case 0x2E1:
        MotEvent_Footstep(0x18, o, 3, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        break;
    case 0x2DD:
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x4B, o, 0, speed);
        break;
    case 0x2DE:
        MotEvent_Footstep(2, o, 4, speed);
        MotEvent_Footstep(0x4C, o, 4, speed);
        break;
    case 0x2DF:
        MotEvent_Footstep(0x18, o, 4, speed);
        break;
    case 0x2E3:
        MotEvent_Footstep(0x3A, o, 0, speed);
        break;
    case 0x2F8:
        MotEvent_Footstep(0xF, o, 0, speed);
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    case 0x302:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x303:
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0x305:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        break;
    case 0x306:
        MotEvent_Footstep(0x1A, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        break;
    case 0x307:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x308:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        break;
    case 0x309:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x8A, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    case 0x30A:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        MotEvent_Footstep(0x68, o, 0, speed);
        MotEvent_Footstep(0x88, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    case 0x30B:
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    case 0x30E:
        MotEvent_Footstep(0x14E, o, 0, speed);
        MotEvent_Footstep(0x178, o, 0, speed);
        MotEvent_Sound(0x3E, o, 0, 6, speed);
        break;
    case 0x318:
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        MotEvent_Footstep(0x7D, o, 0, speed);
        break;
    case 0x319:
        MotEvent_Footstep(0x3C, o, 0, speed);
        MotEvent_Footstep(0x3F, o, 0, speed);
        break;
    case 0x355:
        MotEvent_Footstep(0x19, o, 0, speed);
        break;
    case 0x357:
        MotEvent_Footstep(0x19, o, 0, speed);
        break;
    case 0x358:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    case 0x35A:
        MotEvent_Footstep(0x54, o, 0, speed);
        break;
    case 0x364:
        MotEvent_Footstep(0x14, o, 0, speed);
        MotEvent_Footstep(0x32, o, 0, speed);
        MotEvent_Footstep(0xA, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xAA, o, 0, speed);
        MotEvent_Footstep(0xD5, o, 0, speed);
        MotEvent_Footstep(0xE4, o, 0, speed);
        MotEvent_Footstep(0xFD, o, 0, speed);
        MotEvent_Footstep(0x195, o, 0, speed);
        MotEvent_Footstep(0x1B5, o, 0, speed);
        break;
    case 0x379:
        MotEvent_Footstep(0x1E, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        MotEvent_Footstep(0x6C, o, 0, speed);
        MotEvent_Footstep(0x78, o, 0, speed);
        MotEvent_Footstep(0x9E, o, 0, speed);
        MotEvent_Footstep(0xB0, o, 0, speed);
        break;
    case 0x37A:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x26, o, 0, speed);
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Footstep(0x86, o, 0, speed);
        MotEvent_Footstep(0xBC, o, 0, speed);
        break;
    case 0x37B:
        MotEvent_Sound(0, o, 2, 3, speed);
        break;
    case 0x37F:
        MotEvent_Sound(0, o, 2, 1, speed);
        break;
    case 0x380:
        MotEvent_Footstep(0x154, o, 0, speed);
        MotEvent_Footstep(0x180, o, 0, speed);
        MotEvent_Sound(0x4A, o, 0, 6, speed);
        break;
    case 0x381:
        MotEvent_Footstep(0xD7, o, 0, speed);
        MotEvent_Footstep(0xEE, o, 0, speed);
        MotEvent_Footstep(0x129, o, 0, speed);
        MotEvent_Footstep(0x139, o, 0, speed);
        break;
    case 0x382:
        MotEvent_Footstep(0xD, o, 0, speed);
        MotEvent_Footstep(0x7F, o, 0, speed);
        MotEvent_Footstep(0x150, o, 0, speed);
        break;
    case 0x383:
        MotEvent_Sound(0, o, 0, 5, speed);
        break;
    case 0x385:
        MotEvent_Footstep(0x26, o, 0, speed);
        break;
    case 0x386:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Sound(0x24, o, 2, 3, speed);
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x4C, o, 0, speed);
        break;
    case 0x38E:
        MotEvent_Footstep(0x1C, o, 0, speed);
        break;
    case 0x97:
        MotEvent_Footstep(0x4C, o, 0, speed);
        MotEvent_Footstep(0x86, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        break;
    case 0xAA:
        MotEvent_Footstep(0x19, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    case 0xB2:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x34, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    case 0xBA:
        MotEvent_Footstep(0xBC, o, 0, speed);
        MotEvent_Footstep(0xFC, o, 0, speed);
        break;
    case 0x399:
        MotEvent_Sound(0xE, o, 2, 8, speed);
        break;
    case 0x39A:
        MotEvent_Sound(0xA, o, 2, 8, speed);
        MotEvent_Sound(0x26, o, 2, 0xC, speed);
        break;
    case 0x39B:
        MotEvent_Sound(0xA, o, 2, 8, speed);
        MotEvent_Sound(0x26, o, 2, 0xC, speed);
        break;
    case 0x39E:
        MotEvent_Footstep(4, o, 0, speed);
        break;
    case 0x18D:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x1E, o, 0, 4, speed);
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x20, o, 0, 4, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 2, 0, speed);
        break;
    case 0x18E:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 2, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0, o, 3, 0, speed);
        break;
    case 0x190:
        break;
    case 0x191:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0x10, o, 0, 0x19, speed);
        break;
    case 0x192:
        create_actor_effect_callback_after_resource_frame_crossing_candidate(0, o, 0, speed);
        if (gWeapons[(u16)o->weaponKind].flags & 0x20) {
            emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 7, speed);
        }
        break;
    case 0x193:
        emit_actor_1b8c70_event_on_frame_crossing_candidate(0xA, o, 0, 0x18, speed);
        dispatch_actor_6b4420_control_on_frame_crossing_candidate(0x22, o, 5, 0, speed);
        break;
    }
    dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(o, speed);
}

/* Runs the footsteps, sounds, attack and effect events of the second layer's other motions as their listed frames
   pass.
   File 1 only. */
void dispatch_additional_bank_one_motion_audio_and_effect_schedules_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0xF2:
        MotEvent_Effect(0x1A, o, 0, 0xC, 1, speed);
        break;
    case 0xF3:
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Attack(0xA, o, 0, 0x7A, speed);
        break;
    case 0xD8:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0xD9:
        MotEvent_Footstep(0x17, o, 0, speed);
        break;
    case 0xF5:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x42, o, 0, speed);
        break;
    case 0xF6:
        MotEvent_Footstep(0x24, o, 0, speed);
        MotEvent_Footstep(0x4A, o, 0, speed);
        MotEvent_Footstep(0x6E, o, 0, speed);
        MotEvent_Footstep(0xA2, o, 0, speed);
        MotEvent_Sound(0x14, o, 0, 0x15, speed);
        MotEvent_Attack(0x14, o, 0, 0xC9, speed);
        MotEvent_Sound(0x2A, o, 0, 0x15, speed);
        MotEvent_Attack(0x2A, o, 0, 0xCA, speed);
        break;
    case 0x160:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        break;
    case 0x161:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        break;
    case 0x162:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    case 0x164:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x12, o, 0, speed);
        MotEvent_Footstep(0x21, o, 0, speed);
        break;
    case 0x169:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x52, o, 0, speed);
        break;
    case 0x16D:
        MotEvent_Footstep(0x23, o, 0, speed);
        MotEvent_Footstep(0x120, o, 0, speed);
        break;
    case 0x16E:
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0xE6, o, 0, speed);
        break;
    case 0x185:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    case 0x186:
        MotEvent_Footstep(0x18, o, 0, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        break;
    case 0x1B5:
        MotEvent_Footstep(8, o, 0, speed);
        MotEvent_Footstep(0x17, o, 0, speed);
        break;
    case 0x1B8:
        MotEvent_Footstep(0xC, o, 0, speed);
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x1BD:
        MotEvent_Footstep(0x20, o, 0, speed);
        MotEvent_Footstep(0x2E, o, 0, speed);
        break;
    case 0x1BE:
        MotEvent_Footstep(0x10, o, 0, speed);
        MotEvent_Footstep(0x24, o, 0, speed);
        break;
    case 0x1F4:
        MotEvent_Footstep(2, o, 2, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x25, o, 0, speed);
        break;
    case 0x34B:
        MotEvent_Footstep(0, o, 2, speed);
        break;
    case 0x2E6:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x22, o, 0, speed);
        MotEvent_Footstep(0x58, o, 2, speed);
        break;
    case 0x2E7:
        MotEvent_Footstep(0x1C, o, 0, speed);
        MotEvent_Footstep(0x30, o, 0, speed);
        break;
    case 0x2E8:
        MotEvent_Footstep(0x15, o, 0, speed);
        break;
    case 0x2E9:
        MotEvent_Footstep(0xDA, o, 0, speed);
        MotEvent_Sound(0x60, o, 0, 6, speed);
        break;
    case 0x2EA:
        MotEvent_Footstep(0x3E, o, 0, speed);
        MotEvent_Footstep(0x9B, o, 0, speed);
        break;
    case 0x2EB:
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Footstep(0xA6, o, 0, speed);
        break;
    case 0x2EC:
        MotEvent_Footstep(0x56, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        break;
    case 0x2ED:
        MotEvent_Footstep(0x46, o, 0, speed);
        MotEvent_Footstep(0x96, o, 0, speed);
        break;
    case 0x2EE:
        MotEvent_Footstep(0, o, 0, speed);
        MotEvent_Footstep(0x41, o, 0, speed);
        MotEvent_Footstep(0x8C, o, 0, speed);
        break;
    case 0x2EF:
        MotEvent_Footstep(0x5A, o, 0, speed);
        break;
    case 0x2F0:
        MotEvent_Footstep(0x20, o, 0, speed);
        break;
    case 0x2F1:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0x2F2:
        MotEvent_Footstep(0x1A, o, 0, speed);
        break;
    case 0x2F3:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    case 0x2F5:
        MotEvent_Footstep(0x4E, o, 0, speed);
        MotEvent_Footstep(0x88, o, 0, speed);
        break;
    case 0x2F6:
        MotEvent_Footstep(0x12, o, 0, speed);
        break;
    case 0x2F7:
        MotEvent_Footstep(0x10, o, 0, speed);
        break;
    case 0x2F9:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0x2FA:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0x2F8:
        MotEvent_Footstep(0xF, o, 0, speed);
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    case 0x2FE:
        MotEvent_Footstep(0x36, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        break;
    case 0x2FF:
        MotEvent_Sound(0x82, o, 0, 6, speed);
        break;
    case 0x318:
        MotEvent_Footstep(0x48, o, 0, speed);
        MotEvent_Footstep(0x60, o, 0, speed);
        MotEvent_Footstep(0x7D, o, 0, speed);
        break;
    case 0x319:
        MotEvent_Footstep(0x3C, o, 0, speed);
        MotEvent_Footstep(0x3F, o, 0, speed);
        break;
    case 0x352:
        emit_position_audio_event_on_frame_crossing_candidate(0x20, o, 0x41, speed);
        break;
    case 0x355:
        MotEvent_Footstep(0x19, o, 0, speed);
        break;
    case 0x357:
        MotEvent_Footstep(0x19, o, 0, speed);
        break;
    case 0x358:
        MotEvent_Footstep(0x14, o, 0, speed);
        break;
    case 0x35B:
        MotEvent_Footstep(0x1C, o, 0, speed);
        break;
    case 0x35F:
        MotEvent_Footstep(0xA, o, 0, speed);
        break;
    case 0x395:
        emit_position_audio_event_on_frame_crossing_candidate(0, o, 0x3D, speed);
        break;
    case 0x39E:
        MotEvent_Footstep(6, o, 0, speed);
        break;
    }
}

/* For three pairs of motions, plays the attack, effect and sound events that go with each.
   Both games. */
void dispatch_three_paired_motion_node(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 2:
    case 0x34:
        MotEvent_Sound(0x32, o, 2, 3, speed);
        MotEvent_Attack(0x32, o, 0, 0x7A, speed);
        break;
    case 5:
    case 0x37:
        MotEvent_Effect(0x4E, o, 1, 0, 0, speed);
        MotEvent_Attack(0x4E, o, 0, 0x7A, speed);
        break;
    case 8:
    case 0x3A:
        MotEvent_Effect(0x4E, o, 0, 0xF, 1, speed);
        MotEvent_Effect(0x78, o, 0, 0xF, 1, speed);
        MotEvent_Sound(0x4E, o, 2, 1, speed);
        MotEvent_Sound(0x78, o, 2, 1, speed);
        break;
    }
}

/* Empty function.
   File 1 only. */
void motion_event_callback_59fca0_no_op(void) {
}

/* For motions 1 and 4 (and their paired motions), schedules an effect on a node.
   File 1 only. */
void motion1_4_node_effect_profile1_schedules(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        MotEvent_Effect(0x4C, o, 0, 0xA, 1, speed);
        break;
    case 4:
    case 0x36:
        MotEvent_Effect(0x80, o, 0, 0xA, 1, speed);
        break;
    }
}

/* For five pairs of motions, starts the effects that go with each: on node 0x15 for three, kind 1 for the other two.
   Both games. */
void dispatch_five_paired_motion_node15(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        MotEvent_Effect(0x38, o, 0, 0x15, 1, speed);
        break;
    case 4:
    case 0x36:
        MotEvent_Effect(0x60, o, 1, 0, 0, speed);
        break;
    case 0xC:
    case 0x3E:
        MotEvent_Effect(0x2E, o, 0, 0x15, 1, speed);
        break;
    case 0xF:
    case 0x41:
        MotEvent_Effect(0x50, o, 1, 0, 0, speed);
        break;
    case 0x16:
    case 0x48:
        MotEvent_Effect(0x20, o, 0, 0x15, 1, speed);
        MotEvent_Effect(0x88, o, 0, 0x15, 1, speed);
        break;
    }
}

/* Runs the footsteps and node effects of two long paired motions (1 and 2, or 0x33 and 0x34) as their listed frames
   pass.
   File 1 only. */
void dispatch_long_paired_motion_node_audio_and_effect41_schedules_candidate(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        MotEvent_Effect(0, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0xA, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0x14, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x28, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0x3C, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x50, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x64, o, 0, 0xB, 1, speed);
        MotEvent_Footstep(0x28, o, 0, speed);
        MotEvent_Footstep(0x3C, o, 0, speed);
        MotEvent_Footstep(0x50, o, 0, speed);
        MotEvent_Footstep(0xD8, o, 2, speed);
        MotEvent_Footstep(0x104, o, 2, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0xD8, o, 0, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Effect(0, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0xA, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0x14, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x28, o, 0, 0xB, 1, speed);
        MotEvent_Effect(0x3C, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x50, o, 0, 0xA, 1, speed);
        MotEvent_Effect(0x64, o, 0, 0xB, 1, speed);
        MotEvent_Footstep(0x2C, o, 0, speed);
        MotEvent_Footstep(0x44, o, 0, speed);
        MotEvent_Footstep(0x58, o, 0, speed);
        MotEvent_Footstep(0xD4, o, 2, speed);
        MotEvent_Footstep(0xFE, o, 2, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0xD4, o, 0, speed);
        break;
    }
}

/* For motions 1 and 2 (and their paired motions), plays a footstep sound.
   File 1 only. */
void motion1_2_kind2_audio_at_variant_frame(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        MotEvent_Footstep(0x24, o, 2, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Footstep(0x28, o, 2, speed);
        break;
    }
}

/* For six pairs of motions, plays the sound, attack and effect events that go with each.
   Both games. */
void dispatch_six_paired_motion_node_audio(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 4:
    case 0x36:
        MotEvent_Sound(0, o, 2, 3, speed);
        MotEvent_Attack(0xA, o, 0, 0x7A, speed);
        break;
    case 8:
    case 0x3A:
        MotEvent_Sound(0x2E, o, 2, 3, speed);
        MotEvent_Attack(0x28, o, 0, 0x7B, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Effect(0x1A, o, 0, 0x10, 1, speed);
        break;
    case 3:
    case 0x35:
        MotEvent_Effect(0x1A, o, 0, 0xC, 1, speed);
        break;
    case 6:
    case 0x38:
        MotEvent_Effect(0x26, o, 0, 0xC, 2, speed);
        break;
    case 7:
    case 0x39:
        MotEvent_Effect(0x26, o, 0, 0x10, 2, speed);
        break;
    }
}

/* For motions 1 and 2 and their paired motions, plays a footstep sound and starts a node effect.
   File 1 only. */
void motion1_2_paired_kind2_audio(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 2:
        MotEvent_Footstep(0x16, o, 2, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x16, o, 0, speed);
        break;
    case 0x33:
    case 0x34:
        MotEvent_Footstep(0x18, o, 2, speed);
        spawn_node41_effect_on_bank_one_animation_crossing_candidate(0x18, o, 0, speed);
        break;
    }
}

/* Empty function.
   File 1 only. */
void motion_event_callback_5a04e0_no_op(void) {
}

/* For four pairs of motions, starts the effect (on node 0x14 for two of them) or sound that goes with each.
   Both games. */
void dispatch_four_paired_motion_node14(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        MotEvent_Effect(0xA, o, 0, 0x14, 1, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Sound(0x3C, o, 2, 3, speed);
        break;
    case 6:
    case 0x38:
        MotEvent_Effect(0x64, o, 1, 0, 0, speed);
        break;
    case 3:
    case 0x35:
        MotEvent_Effect(0x42, o, 0, 0x14, 3, speed);
        break;
    }
}

/* For four pairs of motions, plays the footstep sounds that go with each.
   File 1 only. */
void dispatch_four_paired_motion_kind2_audio(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 1:
    case 0x33:
        MotEvent_Footstep(0x106, o, 2, speed);
        MotEvent_Footstep(0x13E, o, 2, speed);
        break;
    case 2:
    case 0x34:
        MotEvent_Footstep(0xF2, o, 2, speed);
        MotEvent_Footstep(0x154, o, 2, speed);
        break;
    case 3:
    case 0x35:
        MotEvent_Footstep(0x16, o, 2, speed);
        break;
    case 4:
    case 0x36:
        MotEvent_Footstep(0x16, o, 2, speed);
        break;
    }
}

/* Empty function.
   Both games. */
void motion_event_callback_5a0920_no_op(void) {
}

/* While motion 0x640 plays, plays sound 0x34 (0x103 in File 2) at the actor's position when the animation crosses
   frame 60.
   Both games. */
void scenario_one_motion640_position_audio34(DrawObjFull *o, f32 speed) {
    /* match: a one-case switch gives the original's beq-over-jump layout; an if gives a short branch. */
    switch (o->unk212) {
    case 0x640:
        if (animation_event_crosses_frame_candidate_00543460(o, 1, 60.0f, speed)) {
            request_bank2_sound_remapped(o->pos, VER(0x34, 0x103));
        }
        break;
    }
}

/* Empty function.
   Both games. */
void motion_event_callback_5a0990_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a09a0_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a09b0_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a09c0_no_op(void) {
}

/* NOT USED BY FILE 2: its own is in game/player/motion_events/motion_events_f2.c. */
/* Empty function.
   File 1 only. */
void motion_event_callback_5a09d0_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a09e0_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a09f0_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a0a00_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a0a10_no_op(void) {
}

/* NOT USED BY FILE 2: its own is in game/player/motion_events/motion_events_f2.c. */
/* Empty function.
   File 1 only. */
void motion_event_callback_5a0a20_no_op(void) {
}

/* NOT USED BY FILE 2: its own is in game/player/motion_events/scenario_footsteps_f2.c. */
/* In scenario 0x1C, plays the footstep sounds of motions 0x64A and 0x64B.
   File 1 only. */
void Char_PlayMotion64A64BFootsteps(DrawObjFull *o, f32 speed) {
    switch (o->unk212) {
    case 0:
        break;
    case 0x64A:
        MotEvent_Footstep(0x16, o, 0, speed);
        MotEvent_Footstep(0x27, o, 0, speed);
        MotEvent_Footstep(0x46, o, 0, speed);
        break;
    case 0x64B:
        MotEvent_Footstep(0x5D, o, 0, speed);
        MotEvent_Footstep(0x7F, o, 0, speed);
        MotEvent_Footstep(0xAC, o, 0, speed);
        MotEvent_Footstep(0xC5, o, 0, speed);
        MotEvent_Footstep(0xDC, o, 0, speed);
        break;
    }
}

/* Empty function.
   Both games. */
void motion_event_callback_5a0b30_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a0b40_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a0b50_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a0b60_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a0b70_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a0b80_no_op(void) {
}

/* Empty function.
   Both games. */
void motion_event_callback_5a0b90_no_op(void) {
}
