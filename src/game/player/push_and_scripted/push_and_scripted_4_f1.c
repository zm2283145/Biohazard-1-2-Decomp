/* FILE 1 ONLY | game > player > push and scripted > push_and_scripted_4_f1.c */
/* GAME.BIN: the players' action states that play one or two set motions: at a door, at a fixed spot, with another
   character, and dying. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"

typedef struct EventBank {
    struct {
        f32 frame;
        f32 unk4[5];
    } e[4];
} EventBank;
extern u8 D_006DC4A0[];
extern s32 D_00389660[];
extern s16 D_006E77E0[];
extern EventBank D_006E76F0[];
extern u8 D_006DC270[];

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
s32 is_locally_controlled_actor(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 id, f32 start, f32 blend);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, s32 layer, f32 frame, f32 speed);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void request_bank1_sound_no_owner(f32 *pos, s32 id);
void emit_model_node_audio_selected_by_kind_and_surface_table_candidate(DrawObjFull *o, s32 a);

/* Plays the motion D_006DC4A0 names and goes on to step 0x10 when it ends; entered at sub-step 5, it goes on to step
   0xF at frame 40.
   File 1 only. */
void actor_action_two_state17_frame40(DrawObjFull *o) {
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
        if (is_locally_controlled_actor(o) == 1) {
            D_00389660[0]++;
        }
    case 1:
        o->act[2]++;
        o->unk31[1] = 0xFF;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, 0.0f, 10.0f, D_006DC4A0);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        o->unk31[1] = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->unk1E4 < 40.0f)) {
            o->act[2]++;
        }
        break;
    case 3:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 4:
        o->act[0] = 2;
        o->act[1] = 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 5:
        o->unk31[1] = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->unk1E4 < 40.0f)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

/* Walks to a spot and heading, waits there for a set number of frames, then walks on for a set distance and stands.
   File 1 only. */
void align_scripted_target_wait_then_move(DrawObjFull *o) {
    o->moveFlags |= 0xD;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[3] = 0;
    }
    switch (o->act[3]) {
    case 0:
        o->act[3]++;
        o->motionKind = 0x38;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        o->act[2] = 0;
        Char_StepToDoorSpot(o, 0);
        break;
    case 1:
        if (Char_StepToDoorSpot(o, 0)) {
            o->act[3] = 2;
            o->motionKind = 0x40;
        }
        break;
    case 2:
        o->motionKind = 0x40;
        *(Vec3 *)o->pos = *(Vec3 *)o->moveStart;
        o->unk92 = o->moveHeading;
        o->motionSpeed = 1.0f;
        or_primary_animation_track_flags_82(o);
        o->act[2] = 0;
        o->moveSum[2] = o->walkOn;
        o->timer0 = FIELD(o, s16, 0xAEA);
        if (o->timer0 == 0) {
            o->act[3] = 4;
            break;
        }
        o->act[3]++;
        Char_StartMotion(o, 0x2051, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 3:
        if (o->timer0 == 0) {
            o->act[3]++;
        } else {
            o->timer0--;
        }
        tick_actor_animation_tracks_candidate(o, o->motionSpeed);
        break;
    case 4:
        Char_StepWalk(o);
        o->moveSum[2] -= o->rootMove[2];
        if (o->moveSum[2] <= 0.0f) {
            o->motionKind = 0;
            o->unk548 &= ~1;
            o->act[0] = 1;
            o->act[1] = 0;
            o->act[2] = 1;
            o->act[3] = 0;
            Char_SaveStart(o);
            Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(o);
        }
        break;
    }
}

/* Plays the motion D_006E77E0 names, with sound 0x28 at the frame given for the character's motion set and
   condition, then stands.
   File 1 only. */
void play_visual3f_motion2034_and_emit_sound(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x3F;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotion(o, D_006E77E0[0], 0.0f, 10.0f);
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(
                o, 0, D_006E76F0[(u8)o->motionGroup].e[o->condition].frame, 1.0f)) {
            request_bank1_sound_no_owner(o->pos, 0x28);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}

/* Plays the motion that ends an interaction (steps 0x92 to 0x95, another one when in danger), then stands; the first
   two also make a sound and log event 0x12 for our player.
   File 1 only. */
void play_visual33_exit_descriptors(DrawObjFull *o) {
    u16 v;

    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        switch (o->act[1]) {
        case 0x92:
            v = 2;
            emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, 0);
            if (is_locally_controlled_actor(o) == 1 && o->doorAction != 0x2C) {
                Log_EventRecordWithValues(0x12, 0, 0);
            }
            break;
        case 0x93:
            v = 7;
            emit_model_node_audio_selected_by_kind_and_surface_table_candidate(o, 0);
            if (is_locally_controlled_actor(o) == 1 && o->doorAction != 0x2C) {
                Log_EventRecordWithValues(0x12, 0, 0);
            }
            break;
        case 0x94:
            v = 2;
            break;
        case 0x95:
            v = 7;
            break;
        }
        v += o->condition == 2 ? 2 : 0;
        Char_StartMotionRef(o, 0.0f, 20.0f, D_006DC270 + v * 8);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
}
