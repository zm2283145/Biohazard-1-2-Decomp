// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > player > char_falls_and_wall_steps_f2.c */
#define UPSTREAM_F2_PORT 1
/* File 2's characters: falling to a hit, collapsing of the virus, turning along a wall, going to a door's spot, and
   starting to pick an item up. */

#include "common.h"
#include "enums/actor_type.h"
#include "char_falls_and_wall_steps_f2.h"

f32 D_00728E70[4] = {
    35.0f, 90.0f, 130.0f, 185.0f,
};

/* Starts a step of an action.
   File 2 only. */
static inline void start_step(DrawObjFull *o, s32 action, s32 step) {
    o->act[0] = action;
    o->act[1] = step;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
}

/* Collapses when the virus is at its end: healed for a time in which it can only crawl, knocked down forward or back,
   or left standing. Offline it is the end.
   Runs when Char_StepCollapse and Player_UpdateVirus call it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void Char_EnterDownOrDead(DrawObjFull *o, s32 how) {
    o->status &= ~0x48;
    o->status |= 0x20;
    o->deathWait = gOptionsHalfRate[0] != 0 ? 0x4650 : 0x8CA0;
    restore_actor_by_mode(o, 5);
    if (is_locally_controlled_actor(o) == 1) {
        clear_gameplay_ui_owner_gate_and_close_candidate();
    }
    if (is_session_offline() == 1) {
        o->status &= ~0x20;
        o->status |= 0x10000;
        Char_DropHeldItems(o, 0);
        o->motionKind = 0xA0;
        start_step(o, 4, 0);
        serialize_actor_state_message_candidate(o, 1);
        Char_DropHeldItems(o, 0);
        return;
    }
    refresh_actor_b9b_class_from_flags_and_percentage_candidate(o);
    ((ActorF2 *)o)->unkBB3 = 2;
    switch ((u8)how) {
    case 0:
        start_step(o, 3, 0x11);
        break;
    case 1:
        start_step(o, 3, 0x10);
        break;
    case 2:
    default:
        o->motionKind = 0;
        ((ActorF2 *)o)->unk544 &= ~1;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        Char_StartMotion(o, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(o);
        break;
    }
    serialize_actor_state_message_candidate(o, 1);
    set_actor_flag400_and_reset_motion_candidate(o);
}
#endif

/* Motion kind 0x33: goes to the spot of a door or thing and plays the motion of the action, the second set for a
   condition of 2.
   Runs as entries 142 and 143 of the table that Char_RunKindStep reads.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
#if 0
void actor_action_one_state56_align_mode0(DrawObjFull *c) {
    ActorF2 *o = (ActorF2 *)c;
    u16 row;

    o->moveFlags |= 0x1F;
    if (Char_TakeMotionChange(o) != 0) {
        o->act[2] = 0;
    }
    switch (o->act[2]) {
    case 0:
        o->motionKind = 0x33;
        o->unkD14 = 1;
        Char_SaveStart(o);
        o->rootMove[0] = 0.0f;
        o->rootMove[1] = 0.0f;
        o->rootMove[2] = 0.0f;
        c->moveStart[0] = o->standPos[0];
        c->moveStart[2] = o->standPos[2];
        c->moveStart[1] = o->pos[1];
        c->moveHeading = o->standHeading;
        Char_StepToDoorSpot(o, 1);
    default:
        if (Char_StepToDoorSpot(o, 1) != 0) {
            o->act[2] = 1;
        }
        break;
    case 1:
        o->act[2]++;
        or_primary_animation_track_flags_82(o);
        row = o->act[1] == 0x8E ? 0 : 5;
        row += (u16)(o->unkBB2 == 2 ? 3 : 0);
        Char_StartMotionRef(c, 0.0f, 20.0f, &D_006DC270[row]);
        activate_actor_animation_track_banks(o);
        break;
    case 2:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) == 1) {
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

/* Starts picking an item up, by hand height or from another's hands. Returns 1 when it cannot.
   No caller found yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   File 2 only. */
s32 Char_StartPickUpItem(DrawObjFull *o, s32 item) {
    f32 y;
    u32 i;
    ItemPlace *m;

    if (gRoomItems[(u8)item].active == 0) {
        return 1;
    }
    if (test_actor_substate_blocks_resource_action_with_auxiliary_mode_exception_candidate(o, item) != 0) {
        return 1;
    }
    o->motionKind = 9;
    start_step(o, 1, 0x16);
    o->pickUpItem = item;
    if (D_003967F8[(u8)item].v != 0) {
        o->pickUpHeight = 2;
    } else {
        m = D_003967EC[(u8)item].v;
        if (m != NULL && m->unk220 == 0) {
            y = m->y - o->pos[1];
        } else {
            y = gRoomItems[(u8)item].pos[1] +
                (D_006EF0A0[(s8)gRoomItems[(u8)item].unk2C].b + D_006EF0A0[(s8)gRoomItems[(u8)item].unk2C].a) / 2 -
                o->pos[1];
        }
        if ((((ActorF2 *)o)->unkBB8 & 8) && y > D_00728E70[0]) {
            return 1;
        }
        for (i = 0; i < 4; i++) {
            if (y < D_00728E70[i]) {
                break;
            }
        }
        o->pickUpHeight = i;
    }
    return 0;
}
