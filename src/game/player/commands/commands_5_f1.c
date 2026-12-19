/* FILE 1 ONLY | game > player > commands > commands_5_f1.c */
/* GAME.BIN: small actor and effect routines (effect set-up, target picking, timers, state starts). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "item.h"
#include "vu0.h"
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
void serialize_actor_state_message_candidate(DrawObjFull *o, u8 kind);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Char_TouchZones(DrawObjFull *o, s32 a, s32 b);
void activate_actor_animation_track_banks(DrawObjFull *o);

/* Runs a zone action and tells the other players, starts standing on control bit 0x10, or on bit 0x20 takes the
   remembered item and sets off the zones at the player.
   File 1 only. */
s32 route_control_request(DrawObjFull *o) {
    if (Char_DoZoneAction(o, 0)) {
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    if (o->ctrl.pressed & 0x10) {
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        return 1;
    }
    if (o->ctrl.pressed & 0x20) {
        o->usedSlot = o->useItem;
        Char_TouchZones(o, 1, 6);
        o->act[2] = 1;
    }
    return 0;
}
