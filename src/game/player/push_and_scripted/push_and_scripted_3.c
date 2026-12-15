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

/* Tilts the character to the ground over the length of a motion, holds the pose, then tilts it back up. */
void Char_StepTilt(DrawObjFull *o) {
    o->unkBA4 &= ~0x100;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->unk54F = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC480, 0.0f, 10.0f);
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        o->unkB94 = 1.0f / (D_00306590.unkC ? 16.0f : 32.0f);
        break;
    case 2:
        if (animation_event_crosses_frame_candidate_00543460(o, 0, 32.0f, 1.0f)) {
            spawn_effect41_at_actor_node_xz_and_actor_height_candidate(o);
        }
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        if (!(o->unk548 & 1)) {
            o->unk548 |= 1;
            o->unkB90 = 0.0f;
            o->unkB94 = 1.0f / (D_00306590.unkC ? 16.0f : 32.0f);
        }
        break;
    case 3:
        o->act[2]++;
        o->unkBA0 |= 0x20000000;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC488, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 4:
        o->unkBA0 |= 0x20000000;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    case 0xFF:
        o->act[2] = 5;
        o->unkBA0 |= 0x20000000;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC490, 0.0f, 10.0f);
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        o->unkB94 = -1.0f * (1.0f / (D_00306590.unkC ? 20.0f : 40.0f));
        break;
    case 5:
        o->unkBA0 |= 0x20000000;
        o->unk31[1] = 0;
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->unkBA0 |= 0x20000000;
        o->unk31[1] = 0;
        o->unk54F = 0;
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

/* Tilts like Char_StepTilt, but turns the character half way round first and times the tilt against half the motion. */
void Char_StepTiltTurn(DrawObjFull *o) {
    MotionLengthView *v = (MotionLengthView *)o;

    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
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
        o->unk54F = 0x41;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkBC8 = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC4E0, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        o->unk548 |= 1;
        o->unkB90 = 0.0f;
        o->unkB94 = 1.0f / (D_00306590.unkC ? v->motionLength / 2.0f : v->motionLength);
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
        o->unk31[1] = D_00306590.unkC ? 0xF : 0x1E;
        o->unk548 |= 1;
        o->unkB90 = 1.0f;
        o->unkB94 = -1.0f * (1.0f / (D_00306590.unkC ? v->motionLength / 2.0f : v->motionLength));
        break;
    case 5:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2]++;
        }
        break;
    case 6:
        o->unk54F = 0;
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
/* Steers the character left or right while it plays the turn-in-place motion. */
void steer_by_state_75_76(DrawObjFull *o) {
    o->unk54A |= 0x14;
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
        o->unk54F = 0x2D;
        o->unkD10[0] = 1;
        Char_ClearStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        /* match: the float zero is shared with the motion calls below. */
        *(f32 *)&o->unk4E4[2] = 0.0f;
        if (o->unk520 != 0x2DE) {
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
/* Walks to the door spot, then plays the motion for the alignment and starts the next state. */
void align_states8e_8f(DrawObjFull *o) {
    u16 base;
    u16 extra;

    o->unk54A |= 0x1F;
    if (Char_TakeMotionChange(o)) {
        o->unk54F = 0;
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
        o->unk54F = 0x33;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        o->unkC34[0] = o->unkABC[0];
        o->unkC34[2] = o->unkABC[2];
        o->unkC34[1] = o->unk38[1];
        o->unkC4C = o->unkAC8;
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
        extra = o->unkB9B == 2 ? 3 : 0;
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
