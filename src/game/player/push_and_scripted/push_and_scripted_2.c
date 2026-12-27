/* BOTH GAMES | game > player > push and scripted > push_and_scripted_2.c */
/* GAME.BIN: the confirmation prompt jobs (message, notification, event flag, player flag outcome), the related-actor
   request states and the played motions of action one. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "job.h"
extern f32 D_00239DDC;
extern u8 D_006DC128[];
extern u8 D_006DC138[];
extern u8 D_006DC170[];
extern u8 D_006DC198[];
extern u8 D_006DC1A0[];
extern u8 D_006DC1C8[];
extern u8 D_006DC3C0[];
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
s32 Char_TakeMotionChange(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
void Player_StartYawModelTask(DrawObjFull *o, u8 a, s32 b);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void set_resource_instance_high_flag(u8 a, s32 b);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

#ifndef VERSION_F2
u8 D_006DC1A0[48] = {
    0x10, 0, 0, 0, 0xE1, 2, 0xE1, 2, 0x10, 0, 0, 0, 0xDD, 2, 0xDD, 2, 0x10, 0, 0, 0, 0xE1, 2, 0xE1, 2,
    0x10, 0, 0, 0, 0x4D, 2, 0x4D, 2, 0x10, 0, 0, 0, 0x49, 2, 0x49, 2, 0x10, 0, 0, 0, 0xE3, 2, 0xE3, 2,
};

u8 D_006DC3C0[16] = {
    0x10, 0, 0, 0, 0xF6, 0, 0xF6, 0, 0x10, 0, 0, 0, 0xF4, 0, 0xF4, 0,
};
#endif

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Plays the motion D_006DC198 of action 0x2D, then puts the actor in action 1, substate 0x74.
   File 1 only. */
void play_descriptor_2dd_then_state_74(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC198, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[0] = 1;
            o->act[1] = 0x74;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Plays the motion D_006DC1A0 of action 0x2D, then puts the actor back in action 1, standing (motion 0x2050).
   File 1 only. */
void play_descriptor_2e1_then_return(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC1A0, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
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

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Plays the motion D_006DC1C8 of action 0x2D, then turns the actor half a circle and puts it in action 1, substate
   0x74.
   File 1 only. */
void play_descriptor2e3_turn_half_circle(DrawObjFull *o) {
    o->moveFlags |= 0x14;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2D;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC1C8, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
            o->act[2] = 0xFF;
        }
        break;
    case 0xFF:
        o->unk92 += -0x8000;
        Char_StartMotionRef(o, D_006DC170, 0.0f, 0.0f);
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Plays the motion D_006DC3C0 of action 0x37 at speed D_00239DDC, then puts the actor back in action 1, standing
   (motion 0x2050); a pending motion change puts it back at once.
   File 1 only. */
void play_visual37_descriptorf6(DrawObjFull *o) {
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
    } else {
        switch (o->act[2]) {
        case 0:
            o->motionKind = 0x37;
            o->unkD10[0] = 1;
            Char_SaveStart(o);
            o->act[2]++;
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
        case 1:
            o->act[2]++;
            or_primary_animation_track_flags_82(o);
            Char_StartMotionRef(o, D_006DC3C0, 0.0f, 10.0f);
            break;
        case 2:
            if (tick_actor_animation_tracks_candidate(o, D_00239DDC) == 1) {
                o->act[2]++;
            }
            break;
        case 3:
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
}

/* NOT USED BY FILE 2: its own is in game/player/push_and_scripted/push_and_scripted_f2.c. */
/* Plays the motion D_006DC128 of action 0x2B, with the task that holds the room model unkABB, then puts the actor back
   in action 1, standing (motion 0x2050).
   File 1 only. */
void play_descriptor_2d6_with_task(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC128, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        Player_StartYawModelTask(o, o->doorModel, 3);
        break;
    case 2:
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

/* Clears the top flag of the object in hand, then plays the motion D_006DC138 of action 0x2B and stays in it.
   File 1 only. */
void initialize_resource_flag(DrawObjFull *o) {
    o->moveFlags |= 0x1F;
    o->flags |= 0x40;
    o->unk31[1] = 0xFF;
    o->castsShadow = 0;
    o->status |= 0x20000000;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x2B;
        o->unkD10[0] = 1;
        Char_SaveStart(o);
        o->act[2]++;
        o->unk4E4[0] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[2] = 0;
        set_resource_instance_high_flag(o->handItem, 0);
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        Char_StartMotionRef(o, D_006DC138, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
