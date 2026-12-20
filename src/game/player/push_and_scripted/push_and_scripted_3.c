/* BOTH GAMES | game > player > push and scripted > push_and_scripted_3.c */
/* GAME.BIN: character action-state handlers (standing, tilting and door-alignment states). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "options.h"
#include "vu0.h"
#include "thing.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
void activate_actor_animation_track_banks(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

extern u8 D_006DC480[];
extern u8 D_006DC488[];
extern u8 D_006DC490[];
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void spawn_effect41_at_actor_node_xz_and_actor_height_candidate(DrawObjFull *o);

/* Tilts the character to the ground over the length of a motion, holds the pose, then tilts it back up.
   Both games; File 2 moved one status bit and sets unk31[1] only in steps 0 to 2. */
void Char_StepTilt(DrawObjFull *o) {
    o->flags &= ~0x100;
#ifndef VERSION_F2
    o->unk31[1] = 0xFF;   /* File 2 sets it in steps 0 to 2 instead */
#endif
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
#ifdef VERSION_F2
        o->unk31[1] = 0xFF;
#endif
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++;
#ifdef VERSION_F2
        o->unk31[1] = 0xFF;
#endif
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC480, 0.0f, 10.0f);
        o->unk548 |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        break;
    case 2:
#ifdef VERSION_F2
        if (o->unk1E4 < 30.0f) {
            o->unk31[1] = 0xFF;
        }
#endif
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 32.0f, 1.0f)) {
            spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->unk548 & 1)) {
            o->unk548 |= 1;
            o->tilt = 0.0f;
            o->tiltStep = 1.0f / (gOptions.halfRate ? 16.0f : 32.0f);
        }
        break;
    case 3:
        o->act[2]++;
        o->status |= VER(0x20000000, 0x800);
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC488, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        o->status |= VER(0x20000000, 0x800);
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xFF:
        o->act[2] = 5;
        o->status |= VER(0x20000000, 0x800);
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC490, 0.0f, 10.0f);
        o->unk548 |= 1;
        o->tilt = 1.0f;
        o->tiltStep = -1.0f * (1.0f / (gOptions.halfRate ? 20.0f : 40.0f));
        break;
    case 5:
        o->status |= VER(0x20000000, 0x800);
        o->unk31[1] = 0;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->status |= VER(0x20000000, 0x800);
        o->unk31[1] = 0;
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

extern u8 D_006DC4E0[];
extern u8 D_006DC4E8[];
extern u8 D_006DC4F0[];

typedef struct {
    u8 pad00[0x1E8];
    f32 motionLength; /* 0x1E8: frames of the current motion */
} MotionLengthView;

/* Tilts like Char_StepTilt, but turns the character half way round first and times the tilt against half the motion.
   File 1 only. */
void Char_StepTiltTurn(DrawObjFull *o) {
    MotionLengthView *v = (MotionLengthView *)o;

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
        o->motionKind = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->aimPitch = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC4E0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        o->unk548 |= 1;
        o->tilt = 0.0f;
        o->tiltStep = 1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->unk1E4 < v->motionLength / 2.0f)) {
            o->unk31[1] = 0xFF;
        }
        break;
    case 3:
        o->act[2]++;
        o->unk92 += -0x8000;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC4E8, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        o->unk31[1] = 0xFF;
        break;
    case 4:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        o->unk31[1] = 0xFF;
        break;
    case 0xFF:
        o->act[2] = 5;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC4F0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        o->unk31[1] = gOptions.halfRate ? 0xF : 0x1E;
        o->unk548 |= 1;
        o->tilt = 1.0f;
        o->tiltStep = -1.0f * (1.0f / (gOptions.halfRate ? v->motionLength / 2.0f : v->motionLength));
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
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
#ifndef VERSION_F2   /* File 2's copy is in SLPM_656.92/game/m_more4.c */
extern u8 D_006DC188[];
s16 Char_GetTurnSpeed(DrawObjFull *o);
/* Steers the character left or right while it plays the turn-in-place motion.
   File 1 only. */
void steer_by_state_75_76(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return;
    }
    switch (o->act[1]) {
    case 0x75:
        o->unk92 -= Char_GetTurnSpeed(o);
        break;
    case 0x76:
        o->unk92 += Char_GetTurnSpeed(o);
        break;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        /* match: the float zero is shared with the motion calls below. */
        *(f32 *)&o->unk4E4[2] = 0.0f;
        if (o->motion != 0x2DE) {
            switch (o->act[1]) {
            case 0x75:
                Char_StartMotionRef(o, D_006DC188, 0.0f, 20.0f);
                break;
            case 0x76:
                Char_StartMotionRef(o, D_006DC188, 0.0f, 20.0f);
                break;
            }
            activate_actor_animation_track_banks(o);
        }
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
#endif
#ifdef NON_MATCHING   /* 7 words: the order of the motion call's argument loads */
extern u8 D_006DC270[];
/* Walks to the door spot, then plays the motion for the alignment and starts the next state.
   File 1 only. */
void align_states8e_8f(DrawObjFull *o) {
    u16 base;
    u16 extra;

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
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->moveStart[0] = o->standPos[0];
        o->moveStart[2] = o->standPos[2];
        o->moveStart[1] = o->pos[1];
        o->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
    default:
        if (Char_StepToDoorSpot(o, 1)) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        base = o->act[1] == 0x8E ? 0 : 5;
        extra = o->condition == 2 ? 3 : 0;
        base += extra;
        Char_StartMotionRef(o, D_006DC270 + base * 8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 3:
        o->act[0] = 1;
        o->act[1] = o->act[1] == 0x8E ? 0x90 : 0x91;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}
#endif
s16 Char_GetTurnSpeed(DrawObjFull *o);
