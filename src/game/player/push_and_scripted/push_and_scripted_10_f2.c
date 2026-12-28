/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_10_f2.c */
#include "common.h"
#include "object.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, void *ref);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
extern u8 D_0071E088[];
extern s32 D_00389660[];
s32 is_locally_controlled_actor(DrawObjFull *o);
void or_primary_animation_track_flags_82(DrawObjFull *o);

u8 D_0071E010[16] = {
    0x20, 0, 0, 0, 0x2C, 1, 0x2C, 1, 0x20, 0, 0, 0, 0x2D, 1, 0x2D, 1,
};

/* Plays the motion D_0071E010 to its end and goes on to action 2, substate 0x10; from step 5 it goes to substate 0xF as
   soon as frame 40 is past. Counts the action in D_00389660 for our own character.
   File 2 only. */
void func_0060D7E0(DrawObjFull *o) {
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E010);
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

/* Plays the motion D_0071E088 to its end and goes on to action 2, substate 0x14; from step 5 it goes to substate 0x13
   as soon as frame 40 is past. Counts the action in D_00389660 for our own character.
   File 2 only. */
void func_0060E340(DrawObjFull *o) {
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
        Char_StartMotionRef(o, 0.0f, 10.0f, D_0071E088);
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
        o->act[1] = 0x14;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    case 5:
        o->unk31[1] = 0xFF;
        tick_actor_animation_tracks_candidate(o, 1.0f);
        if (!(o->unk1E4 < 40.0f)) {
            o->act[0] = 2;
            o->act[1] = 0x13;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

/* match: these come after the code. With their sizes known before it, the compiler reaches them through $gp, which the
   original does not. */

u8 D_0071E088[8] = {
    0x20, 0, 0, 0, 0x2F, 1, 0x2F, 1,
};
