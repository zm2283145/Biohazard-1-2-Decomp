/* FILE 2 ONLY | game > player > push and scripted > push_and_scripted_9_f2.c */
/* Pushing objects, holding and releasing others, scripted walking. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "actor_f2.h"
#include "job.h"

s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);
extern u8 D_006DC170[];

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotionRef(DrawObjFull *o, void *ref, f32 start, f32 blend);
void or_primary_animation_track_flags_82(DrawObjFull *o);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00604AC0(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00604B00(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00604B40(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00604CA0(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00604E00(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Ends a held action once button 0x10, or both buttons of 0x440, are let go: step 2 goes on to step 5 and tells the
   others, step 3 goes to action 2, substate 0xF.
   File 2 only. */
s32 route_actor_phase2_3_request_release(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        f = o->ctrl.cur;
        if (!(f & 0x10) || !(f & 0x440)) {
            o->act[2] = 5;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 3:
        f = o->ctrl.cur;
        if (!(f & 0x10) || !(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 0xF;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00605130(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00605170(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* For a player (type 0), runs the zone and idle checks; returns 1 when they start an action.
   File 2 only. */
s32 func_00605220(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    return 0;
}

/* Ends a held action once button 0x20, or both buttons of 0x440, are let go: step 2 goes on to step 5 and tells the
   others, step 3 goes to action 2, substate 0x13.
   File 2 only. */
s32 func_00605260(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    switch (o->act[2]) {
    case 2:
        f = o->ctrl.cur;
        if (!(f & 0x20) || !(f & 0x440)) {
            o->act[2] = 5;
            serialize_actor_state_message_candidate(o, 1);
        }
        break;
    case 3:
        f = o->ctrl.cur;
        if (!(f & 0x20) || !(f & 0x440)) {
            o->act[0] = 2;
            o->act[1] = 0x13;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
        }
        break;
    }
    return 0;
}

/* Plays the looping motion of action 0x2D and ticks its animation.
   File 2 only. */
void func_00606390(DrawObjFull *o) {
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
        Char_StartMotionRef(o, D_006DC170, 0.0f, 20.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}
