/* BOTH GAMES | game > player > char_enter_down_or_dead.c */
/* Player. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "effect.h"
#include "camera.h"
#include "job.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "doormot.h"
#include "shot.h"
#include "model.h"
#include "batch_gameplay_step.h"

void Char_SaveStart(DrawObjFull *o);

void Char_DropHeldItems(DrawObjFull *o, s32 a);
void serialize_actor_state_message_candidate(DrawObjFull *o, s32 a);

void activate_actor_animation_track_banks(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
#ifdef VERSION_F2
void restore_actor_by_mode(DrawObjFull *o, s32 mode);
#endif

/* Enters downed state (or action 4 death when idle) after clearing poison/bleed and setting the down timer.
   File 2 keeps it down five times as long, clears other status bits and only heals mode 5.
   Both games. */
void Char_EnterDownOrDead(DrawObjFull *actor, u8 kind) {
    DownActorView *o = (DownActorView *)actor;

    o->status &= ~VER(0x38, 0x48);
    o->status |= VER(0x80, 0x20);
    o->downTimer = gOptions.halfRate ? VER(3600, 18000) : VER(7200, 36000);
#ifdef VERSION_F2
    restore_actor_by_mode(actor, 5);
#else
    Char_Recover(actor, 5);
    Char_Recover(actor, 8);
#endif
    if (is_locally_controlled_actor(actor) == 1) {
        clear_gameplay_ui_owner_gate_and_close_candidate();
    }
    if (is_session_offline() == 1) {
        o->status &= ~VER(0x80, 0x20);
        o->status |= VER(0x40000000, 0x10000);
        Char_DropHeldItems(actor, 0);
        o->motionKind = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        serialize_actor_state_message_candidate(actor, 1);
        Char_DropHeldItems(actor, 0);
        return;
    }
    refresh_actor_b9b_class_from_flags_and_percentage_candidate(actor);
    o->lifeState = 2;
    switch (kind) {
    case 0:
        o->act[0] = 3;
        o->act[1] = 0x11;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        break;
    case 1:
        o->act[0] = 3;
        o->act[1] = 0x10;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(actor);
        break;
    case 2:
    default:
        o->motionKind = 0;
        o->unk548 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(actor);
        Char_StartMotion(actor, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(actor);
        break;
    }
    serialize_actor_state_message_candidate(actor, 1);
    set_actor_flag400_and_reset_motion_candidate(actor);
}
